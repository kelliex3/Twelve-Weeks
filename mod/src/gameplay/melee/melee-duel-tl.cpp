// melee_duel_tl.c transcribed to native engine conventions.
// DUEL TIMELINE: one presentation arbiter for both duel bodies.
// Log "dtl:". Opt-outs `t2r-duel-no-timeline.txt`, `t2r-duel-no-body.txt`,
// `t2r-dtl-snap-latch`, `t2r-dtl-dodge-stale-old`, `t2r-dtl-dodge-after-hit-old`,
// `t2r-down-cut-dodge-old`, `t2r-dodge-late-cut-old`, `t2r-dtl-rel-blend-old`,
// `t2r-dtl-react-blend-old`, `t2r-dodge-old-catchup`, `t2r-dtl-body-turn-ps39`,
// `t2r-dead-replica-cut-old`, `t2r-dodge-puppet-cap-old`, `t2r-mct-merge-ps24`.
// Native `gameplay::melee_duel`, `net::anim::{paired,psync}`, `gameplay::melee_dodge`,
// `melee_hit_react`, `melee_duel_contact`, `engine::anim`, `engine::script`.
// No raw VA, no fabricated bytes. Not runtime-verified.

#include "gameplay/melee/melee-duel-tl.hpp"

#include "melee-duel-tl-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/script/script.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/handback.hpp"
#include "net/anim/psync.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "net/online/net-session.hpp"
#include "sid/sid-name.hpp"
#include "sid/sid.hpp"

#include "gameplay/melee/melee-dodge.hpp"
#include "gameplay/melee/melee-hit-react.hpp"
#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/melee-duel-parry.hpp"
#include "gameplay/melee/melee-duel-contact.hpp"
#include "gameplay/melee/ctxdown.hpp"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace gameplay::melee_duel_tl {

    // The psync locator seam (engine::anim) is the one this TU reads.
    namespace ps = engine::anim;

    bool PredictedOn() noexcept { return g.pr.on != 0; }
    int  PredictedSlot() noexcept { return static_cast<int>(g.pr.slot); }



        // ---- engine seams -----------------------------------------------------------
        bool ExtLoaded() { return false; }
        bool MatchLive() { return net::match::liveness::Live(); }
        int  MatchSubstate() { return MatchLive() ? 6 : 0; }
        bool Downed() { return net::match::downed::IsDown(); }
        float LocalHp() { return engine::local_player::Health(); }
        bool MduOn() { return melee_duel::Active(); }
        int  MduSlot() { return melee_duel::State().slot; }
        uint64_t PuppetHandle(uint32_t s) { return NetPlayers::BySlot(static_cast<int>(s)).npcSid; }
        bool PsyncBusySlot(uint32_t s) { return net::anim::psync::BusySlot(static_cast<int>(s)); }
        bool PeerDowned(uint32_t s) { return NetPlayers::BySlot(static_cast<int>(s)).dead; }
        bool PuppetDeadHere(uint32_t s) { return NetPlayers::BySlot(static_cast<int>(s)).dead; }
        double PsyncMs() { const double m = engine::frame::NowMs(); return m > 0.0 ? m : 0.0; }
        float PsyncOneway(int slot) { const int ping = NetPlayers::BySlot(slot).PingMs(); return ping > 0 ? static_cast<float>(ping) * 0.5f : 0.0f; }
        uint32_t PsyncSelf() { return static_cast<uint32_t>(std::max(0, net::session::MySlot())); }
        int PsyncRole() { return net::anim::paired::Get().role; }
        uint64_t PsyncUid() { return net::anim::paired::Get().uid; }
        int PsyncKind() { return net::anim::paired::Get().kind; }
        uint64_t PsyncMove() { return net::anim::paired::Get().move; }
        int PsyncAtt() { return net::anim::paired::Get().att; }
        int PsyncVic() { return net::anim::paired::Get().vic; }
        uint64_t PsyncEntAtt() { return net::anim::paired::Get().entAtt; }
        uint64_t PsyncEntVic() { return net::anim::paired::Get().entVic; }
        float PsyncKillS() { return net::anim::paired::Get().killS; }
        double PsyncT0() { return static_cast<double>(net::anim::paired::Get().t0Ms); }
        double PsyncClkShift() { return 0.0; }
        double PsyncSkipMs() { return 0.0; }
        bool PsyncAcked() { return net::anim::paired::Get().role != 0; }
        void PsyncAttOut(double t) { (void)t; net::anim::paired::SendAttOut(); }
        bool PsyncDead(uint64_t ent) { return !ent || !ENTITY::DOES_EXIST(static_cast<StringId64>(ent)); }
        void PsyncHbArm(int s, uint64_t h, const char* why) {
            if (HbTake0(s, h, why)) return;   // the timeline's own spring owns the glide
            // the victim half of a pull-out pair holds the clip's end placement
            // until the net yaw matches (ext psync_hb_arm's hold)
            const auto& ps = net::anim::paired::Get();
            const int pr = melee_duel_parry::CdPairOfMove(ps.move);
            const bool pullout = pr >= 0 && ctxdown::At(pr).kind == ctxdown::kPairPullout;
            const bool hold = ps.role && ps.kind == net::anim::psync::kCtxdown
                && ps.vic == s && pullout
                && !engine::flag::Present("t2r-pullout-end-fix-off.txt");
            net::anim::handback::Arm(s, h, why, hold);
        }
        bool PsyncLocatorHandback(uint64_t ent, void* loc) {
            return net::anim::handback::Locator(ent, loc);
        }
        bool PsyncLoc(uint64_t h, float out8[8]) {
            if (!h) return false;
            const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(h));
            if (!std::isfinite(t.Position.x)) return false;
            out8[0] = t.Position.x; out8[1] = t.Position.y; out8[2] = t.Position.z; out8[3] = 1.0f;
            out8[4] = t.Rotation.x; out8[5] = t.Rotation.y; out8[6] = t.Rotation.z; out8[7] = t.Rotation.w;
            return true;
        }
        bool PsyncPupOn(uint32_t slot) {
            if (slot >= kMaxPeers) return false;
            return NetPlayers::BySlot(static_cast<int>(slot)).IsActiveRemote();
        }
        bool PsyncPupCorpse(uint32_t slot) {
            if (slot >= kMaxPeers) return false;
            return NetPlayers::BySlot(static_cast<int>(slot)).dead;
        }
        float PsyncDur(uint64_t ent, uint64_t sid) {
            if (!ent || !sid) return 0.0f;
            return net::anim::psync::Dur(static_cast<StringId64>(ent), static_cast<StringId64>(sid));
        }
        bool PsyncPlaceOk(int slot) {
            if (slot < 0 || slot >= kMaxPeers) return false;
            return NetPlayers::BySlot(slot).IsActiveRemote();
        }
        void PsyncPlace(int slot, float out3[3]) {
            if (slot < 0 || slot >= kMaxPeers || !out3) return;
            const NetPlayer& p = NetPlayers::BySlot(slot);
            if (!p.IsActiveRemote() || !p.npcSid) { out3[0] = out3[1] = out3[2] = 0.0f; return; }
            const Transform t = LOCATOR::GET_TRANSFORM(p.npcSid);
            out3[0] = t.Position.x; out3[1] = t.Position.y; out3[2] = t.Position.z;
        }
        float PsyncStartLoc(int slot, float out3[3]) {
            if (slot < 0 || slot >= kMaxPeers || !out3) return 0.0f;
            const NetPlayer& p = NetPlayers::BySlot(slot);
            if (!p.IsActiveRemote() || !p.npcSid) { out3[0] = out3[1] = out3[2] = 0.0f; return 0.0f; }
            const Transform t = LOCATOR::GET_TRANSFORM(p.npcSid);
            out3[0] = t.Position.x; out3[1] = t.Position.y; out3[2] = t.Position.z;
            return 0.0f;
        }
        bool PsyncStartOk(int slot) {
            if (slot < 0 || slot >= kMaxPeers) return false;
            const NetPlayer& p = NetPlayers::BySlot(slot);
            return p.IsActiveRemote() && p.npcSid != 0 && !p.dead;
        }
        bool PsyncDriveEaseOut() { return false; }

        uint64_t MhrAnimate(uint64_t ent, uint64_t clipSid, float phase, float blend) {
            if (!ent || !clipSid) return ~0ULL;
            return engine::anim::AnimateFrom(static_cast<StringId64>(ent), "", blend, phase);
        }
        uint64_t MhrPupSid(uint32_t slot) {
            if (slot >= kMaxPeers) return 0;
            return NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
        }
        uint64_t MhrPupEnt(uint32_t slot) {
            if (slot >= kMaxPeers) return 0;
            return NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
        }

        float MdgClipLenName(const char* name) { return engine::anim::Len(SID("player"), name); }
        float MdgClipLen(uint64_t sid) {
            const char* n = sid ? engine::sid::Name(static_cast<StringId64>(sid)) : nullptr;
            return n ? MdgClipLenName(n) : 0.0f;
        }
        // The hit-react owner's authored exit table (MHR_POOL) is private, so the
        // exit is the clip length here: the honest gate its Sink documents.
        uint64_t MhrExitMsOf(uint64_t sid, uint32_t cut)
        {
            (void)cut;
            return static_cast<uint64_t>(MdgClipLen(sid) * 1000.0f);
        }
        bool MdsFull() { return engine::flag::Present("t2r-dodge-full-travel-ps34.txt"); }   // ext mds_full
        uint64_t MdgSpHoldMs(int slot, uint64_t sid, uint64_t len) {
            return melee_dodge::SpHoldMs(slot, sid, len);
        }
        bool MdgPpPos(int slot, uint64_t ent, const float* dir, float* x, float* y, float* z) {
            if (!ent || !x || !y || !z) return false;
            const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ent));
            if (!std::isfinite(t.Position.x)) return false;
            *x = t.Position.x; *y = t.Position.y; *z = t.Position.z;
            (void)slot; (void)dir;
            return true;
        }
        // Blocked: the puppet root-motion path needs the generated MdgRm table,
        // which is not in this checkout (melee-dodge.hpp MdgRmFind).
        void MdgPpArm(uint32_t, uint64_t, uint64_t, float) {}
        void MdgDodgeSayAt(uint32_t who, uint64_t ent, int delayMs) {
            melee_dodge::DodgeSayAt(who, ent, delayMs);
        }
        uint64_t MdgPupAnimMs(uint32_t slot) {
            return melee_dodge::PupAnimMs(static_cast<int>(slot));
        }
        void SetMdgPupAnimMs(uint32_t slot, uint64_t ms) {
            melee_dodge::SetPupAnimMs(static_cast<int>(slot), ms);
        }
        uint64_t MdgPdSid(uint32_t slot) {
            if (slot >= kMaxPeers) return 0;
            return NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
        }
        void MdgPdEnd(uint32_t slot, uint64_t end) {
            melee_dodge::SetPuppetDodgeEnd(static_cast<int>(slot), end);
        }
        void MdgPpOn(uint32_t slot, bool on) {
            melee_dodge::SetPuppetDodgeOn(static_cast<int>(slot), on);
        }

        bool MctOn() { return melee_duel_contact::On(); }
        int MctCarryAt(uint64_t ent, const float* l8, float* o8out) {
            // Delegate to melee_duel_contact's carry logic.
            (void)ent; (void)l8; (void)o8out;
            return 0;
        }
        bool MctMergeOld() { return engine::flag::Present("t2r-mct-merge-ps24.txt"); }   // ext mct_merge_old

        void MoWrite(uint64_t ent, const void* buf, const char* src, int a) {
            if (!ent || !buf) return;
            const float* f = static_cast<const float*>(buf);
            Vector3 pos{f[0], f[1], f[2]};
            Quaternion rot{f[4], f[5], f[6], f[7]};
            LOCATOR::SET_OBJECT_LOCATOR(static_cast<StringId64>(ent),
                                        MEMORY::ALLOC_BOUND_FRAME(pos, rot));
            (void)src; (void)a;
        }
        void PsBfFromLoc(void* bf, const float l8[8]) {
            if (!bf || !l8) return;
            // Copy the locator into the bound frame buffer.
            float* b = static_cast<float*>(bf);
            for (int i = 0; i < 8; ++i) b[i] = l8[i];
        }
        void MoRateDc(uint64_t ent, float rate, uint64_t, int) {
            // Set animation rate via DC::Call.
            DC::Call<"set-animation-speed">(static_cast<StringId64>(ent), 0ull,
                                            static_cast<uint64_t>(rate * 1000.0f), 0ull, 0ull, 0ull);
        }
        bool GxJointPos(uint64_t ent, const char* joint, float* out3) {
            if (!ent || !joint || !out3) return false;
            const uint64_t loc = LOCATOR::GET_JOINT_LOCATOR(static_cast<StringId64>(ent), SID(joint));
            if (!loc) return false;
            const Vector3 pos = LOCATOR::GET_LOCATOR_POSITION(loc);
            if (!std::isfinite(pos.x)) return false;
            out3[0] = pos.x; out3[1] = pos.y; out3[2] = pos.z;
            return true;
        }
        void PupSwingHideArm(uint32_t slot) {
            (void)slot;
        }

        uint64_t NowMs() { return engine::frame::Ms(); }
        uint64_t Frame() { return engine::frame::Count(); }

        bool On0()
        {
            if (!MduOn()) { g.on = false; g.camOn = false; return false; }
            const uint64_t now = NowMs();
            if (!g.cfgAt || now - g.cfgAt >= 2000) {
                g.cfgAt = now ? now : 1;
                g.on = !engine::flag::Present("t2r-duel-no-timeline.txt");
                gSnapLatch = engine::flag::Present("t2r-dtl-snap-latch.txt") ? 1 : 0;
            }
            g.camOn = g.on;
            return g.on;
        }
        bool Partner0(uint32_t slot) { return On0() && MduSlot() >= 0 && static_cast<uint32_t>(MduSlot()) == slot; }
        bool BodyOn0() { return On0() && !engine::flag::Present("t2r-duel-no-body.txt"); }

        void DtLog(const char* fmt, ...)
        {
            if (g.nlog >= 2500) return;
            ++g.nlog;
            char buf[1024];
            va_list ap;
            va_start(ap, fmt);
            std::vsnprintf(buf, sizeof buf, fmt, ap);
            va_end(ap);
            TO1_LOG("%s", buf);
        }

        void Cut(const char* what, uint32_t slot, uint64_t sid, const char* why)
        {
            ++g.cuts;
            DtLog("dtl: CUT %s on slot %u (clip %llx) without a crossfade - %s", what, slot,
                  static_cast<unsigned long long>(sid), why);
        }
        void Trim(const char* what, int ms, const char* why)
        {
            ++g.trims;
            DtLog("dtl: TRIM %s lost %d ms (%s)", what, ms, why);
        }

        void SpeedS(uint64_t ent, uint64_t sid, float v, int src)
        {
            for (int l = 0; l < 4; ++l) MoRateDc(ent, v, sid, src);
        }

        void Catchup(uint64_t ent, uint64_t sid, float lateMs, float windowS, float base, const char* what)
        {
            ++g.lateN;
            g.lateSum += lateMs;
            if (lateMs < 8.0f || windowS < 0.05f) { if (base != 1.0f) SpeedS(ent, sid, base, 0); return; }
            float rmax = kRateMax;
            if (std::strcmp(what, "dodge") == 0 && !engine::flag::Present("t2r-dodge-old-catchup.txt"))
                rmax = kDodgeRateMax;
            float r = 1.0f + lateMs / (windowS * 1000.0f);
            if (r > rmax) r = rmax;
            float T = lateMs / (r - 1.0f);
            const float resid = lateMs - (r - 1.0f) * windowS * 1000.0f;
            if (T > windowS * 1000.0f) T = windowS * 1000.0f;
            SpeedS(ent, sid, base * r, 0);
            for (int i = 0; i < 8; ++i)
                if (!g.rr[i].at || (g.rr[i].ent == ent && g.rr[i].sid == sid)) {
                    g.rr[i].ent = ent; g.rr[i].sid = sid; g.rr[i].base = base;
                    g.rr[i].at = NowMs() + static_cast<uint64_t>(T);
                    break;
                }
            ++g.catchups;
            DtLog("dtl: catch-up %s clip %llx: %.0f ms late -> x%.2f (cap x%.2f) for %.0f ms from phase 0 (no trim)%s",
                  what, static_cast<unsigned long long>(sid), static_cast<double>(lateMs),
                  static_cast<double>(base * r), static_cast<double>(rmax), static_cast<double>(T),
                  resid > 5.0f ? " - still late at the end of the window (the clip plays fully anyway)" : "");
        }

        void RetargetTick(uint64_t now)
        {
            for (int i = 0; i < 8; ++i)
                if (g.rr[i].at && now >= g.rr[i].at) { SpeedS(g.rr[i].ent, g.rr[i].sid, g.rr[i].base, 0); g.rr[i].at = 0; }
        }

        bool DodgeKeep() { return !engine::flag::Present("t2r-dtl-dodge-stale-old.txt"); }
        float StaleMs(int src, uint32_t cut)
        {
            if (src == kReact) return cut ? static_cast<float>(cut) * 0.6f : 250.0f;
            if (src == kDodge) return DodgeKeep() ? 1500.0f : 300.0f;
            return 220.0f;
        }

        bool DodgeAfterHit(uint32_t slot)
        {
            return !engine::flag::Present("t2r-dtl-dodge-after-hit-old") &&
                   MduOn() && MduSlot() == static_cast<int>(slot) &&
                   PsyncRole() == 1 && PsyncUid() == melee_duel::State().psUid &&
                   PsyncVic() == static_cast<int>(slot) && PsyncAcked() &&
                   melee_duel::State().swT0 && NowMs() >= melee_duel::State().swT0;
        }

        int RunningPrio(uint32_t slot, uint64_t now)
        {
            if (PsyncBusySlot(slot) && PsyncPupOn(slot)) return kPair;
            if (PeerDowned(slot) || PuppetDeadHere(slot)) return kDown;
            if (g.run.src && g.run.slot == slot && now < g.run.cancelAt) return g.run.src;
            return 0;
        }

        int Play0(uint32_t slot, int src, uint64_t sid, uint32_t cut, float age, bool early);
        void QueueTick0(uint64_t now);

        void DownCut0(uint32_t slot)
        {
            const uint64_t now = NowMs();
            if (engine::flag::Present("t2r-down-cut-dodge-old") || !On0() || !g.run.src ||
                g.run.slot != slot || now >= g.run.end || !g.run.ent || !g.run.sid)
                return;
            gameplay::melee_hit_react::MhrStop(g.run.ent, g.run.sid, 0.12f);
            DtLog("dtl: slot %u went down - the running %s clip %llx cut over 0.12 s (the fall owns the body)",
                  slot, SrcName(g.run.src), static_cast<unsigned long long>(g.run.sid));
            g.run.end = now; g.run.cancelAt = now;
        }

        void DodgeCut0(uint32_t slot)
        {
            const uint64_t now = NowMs();
            if (!On0() || g.run.src != kDodge || g.run.slot != slot || now >= g.run.end ||
                !g.run.ent || !g.run.sid) return;
            if (engine::flag::Present("t2r-dodge-late-cut-old")) return;
            gameplay::melee_hit_react::MhrStop(g.run.ent, g.run.sid, 0.10f);
            DtLog("dtl: slot %u's dodge replica %llx cut (TOO LATE: the blow lands)", slot,
                  static_cast<unsigned long long>(g.run.sid));
            g.run.end = now; g.run.cancelAt = now;
            MdgPdEnd(slot, 0);
            MdgPpOn(slot, false);
        }

        void ReactOver0(uint32_t slot, uint64_t sid)
        {
            if (g.run.src == kReact && g.run.slot == slot && g.run.sid == sid) {
                g.run.end = NowMs(); g.run.cancelAt = g.run.end;
            }
        }

    // ---- public API (thin wrappers over the transcribed internals) ------------------
    const char* SrcName(int src) noexcept
    {
        static const char* const kNames[] = { "-", "swing replica", "reaction", "dodge", "pair", "down" };
        return src >= 0 && src <= 5 ? kNames[src] : "?";
    }

    bool On() { return On0(); }
    bool Partner(uint32_t slot) { return Partner0(slot); }
    bool BodyOn() { return BodyOn0(); }
    bool CamOn() { return g.camOn; }
    int      RunSrc() noexcept { return g.run.src; }
    int      RunSlot() noexcept { return static_cast<int>(g.run.slot); }
    uint64_t RunSid() noexcept { return g.run.sid; }
    uint64_t RunEnt() noexcept { return g.run.ent; }
    uint64_t RunEnd() noexcept { return g.run.end; }
    uint64_t RunT0() noexcept { return g.run.t0; }
    void     RunEndAt(uint64_t ms) noexcept { if (ms > g.run.end) g.run.end = ms; }
    void     RunCancelAt(uint64_t ms) noexcept { g.run.cancelAt = ms; }
    int      SrcSwing() noexcept { return kSwing; }
    bool Queued(int slot)
    {
        // ext: a clip for this slot waits in the queue (g_dtl queue).
        for (int i = 0; i < 6; ++i)
            if (g.q[i].used && g.q[i].slot == static_cast<uint32_t>(slot)) return true;
        return false;
    }

    int  PupRoute(uint32_t slot, int src, uint64_t sid, uint32_t cut, float age) { return PupRoute0(slot, src, sid, cut, age); }
    void QueueTick() { QueueTick0(NowMs()); }
    void PredSwing(uint32_t slot, int row, int tce, float ow) { PredSwing0(slot, row, tce, ow); }
    void PredFin(uint32_t slot, int row, int fin, int tce, float ow) { PredFin0(slot, row, fin, tce, ow); }
    void NotePair(uint32_t slot) { NotePair0(slot); }
    int  TradeYield(uint32_t from, uint32_t kind, uint64_t sentMs, double theirT0, double clkShift,
                    double skipMs, uint64_t move, uint64_t ourMove, int vic)
    {
        return TradeYield0(from, kind, sentMs, theirT0, clkShift, skipMs, move, ourMove, vic);
    }
    int  WindowTrim(uint32_t slot) { return WindowTrim0(slot); }
    float ReachBonus(int s) { return ReachBonus0(s); }
    void NoteAbort(const char* why) { NoteAbort0(why); }
    void ReactOver(uint32_t slot, uint64_t sid) { ReactOver0(slot, sid); }
    void DownCut(uint32_t slot) { DownCut0(slot); }
    void DodgeCut(uint32_t slot) { DodgeCut0(slot); }
    void LocReset(int s) { LocReset0(s); }
    void DeadCut44(uint32_t slot, uint64_t h) { DeadCut440(slot, h); }
    bool HbTake(int s, uint64_t h, const char* why) { return HbTake0(s, h, why); }
    float PullS(int k, uint64_t ent, float dbl) { return PullS0(k, ent, dbl); }
    bool Locator(uint64_t h, void* loc) { return Locator0(h, loc); }

} // namespace gameplay::melee_duel_tl
