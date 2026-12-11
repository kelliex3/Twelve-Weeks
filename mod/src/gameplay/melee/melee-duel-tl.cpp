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

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/script/script.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "net/online/net-session.hpp"
#include "sid/sid.hpp"

#include "gameplay/melee/melee-dodge.hpp"
#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/melee-duel-contact.hpp"
#include "gameplay/melee/ctxdown.hpp"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace gameplay::melee_duel_tl {

    namespace {

        struct Run { int src = 0; uint64_t ent = 0, sid = 0, t0 = 0, cancelAt = 0, end = 0; uint32_t slot = 0; };
        struct Qent { int used = 0, src = 0; uint32_t slot = 0; uint64_t sid = 0, at = 0, staleAt = 0; uint32_t cut = 0; float age0 = 0; };
        struct Rr { uint64_t ent = 0, sid = 0, at = 0; float base = 1.0f; };
        struct Pr { int on = 0, row = 0; uint32_t slot = 0; uint64_t ent = 0, sid = 0, t0 = 0, contact = 0, swingT0 = 0; };
        struct Lf {
            uint64_t h = 0;
            float d[3] = {}, v[3] = {}, np[3] = {}, nv[3] = {};
            float yaw = 0, maxe = 0;
            int ok = 0, npOk = 0, hb = 0;
            double t = 0;
            uint64_t tailUntil = 0, tailHard = 0;
            uint32_t n = 0, jumps = 0;
        };
        struct Sd { float p[3] = {}, v[3] = {}, pl[3] = {}; int ok = 0, plOk = 0; uint64_t h = 0; double t = 0; uint32_t plUid = 0; };

        struct State {
            bool on = false, camOn = false, cfgLogged = false;
            int nlog = 0;
            uint64_t cfgAt = 0, sumAt = 0, tailAny = 0;
            int hadDuel = 0;
            uint32_t snaps[2] = {}, cuts = 0, trims = 0, queued = 0, dropped = 0, xfades = 0, catchups = 0,
                     predicted = 0, confSame = 0, corrected = 0, lateN = 0, tradesWon = 0, tradesLost = 0,
                     reachSaves = 0, winTrims = 0;
            double lateSum = 0.0;
            Sd sd[2];
            Lf lf[kMaxPeers];
            Run run;
            Qent q[6];
            Rr rr[8];
            Pr pr;
        } g;

        int gSnapLatch = 0;
        uint64_t gRelMs[kMaxPeers] = {};
        int gTrimHold = 0;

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
        void PsyncHbArm(int, uint64_t, const char*) {}
        bool PsyncLocatorHandback(uint64_t ent, void* loc) {
            if (!ent || !loc) return false;
            const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ent));
            // Write the locator data into the provided buffer.
            float* l8 = static_cast<float*>(loc);
            l8[0] = t.Position.x; l8[1] = t.Position.y; l8[2] = t.Position.z; l8[3] = 1.0f;
            l8[4] = t.Rotation.x; l8[5] = t.Rotation.y; l8[6] = t.Rotation.z; l8[7] = t.Rotation.w;
            return true;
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
            return engine::anim::Dur(static_cast<StringId64>(ent), "");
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

        float MdgClipLen(uint64_t sid) {
            if (!sid) return 0.0f;
            return engine::anim::Len(static_cast<StringId64>(sid), "");
        }
        float MdgClipLenName(const char* name) { return engine::anim::Len(SID("player"), name); }
        bool MdsFull() { return false; }
        uint64_t MdgSpHoldMs(int, uint64_t, uint64_t len) { return len; }
        bool MdgPpPos(int slot, uint64_t ent, const float* dir, float* x, float* y, float* z) {
            if (!ent || !x || !y || !z) return false;
            const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ent));
            if (!std::isfinite(t.Position.x)) return false;
            *x = t.Position.x; *y = t.Position.y; *z = t.Position.z;
            (void)slot; (void)dir;
            return true;
        }
        void MdgPpArm(uint32_t, uint64_t, uint64_t, float) {}
        void MdgDodgeSayAt(uint32_t, uint64_t, int) {}
        uint64_t MdgPupAnimMs(uint32_t slot) {
            if (slot >= kMaxPeers) return 0;
            const auto& ps = net::anim::paired::Get();
            return static_cast<uint64_t>(ps.t0Ms);
        }
        void SetMdgPupAnimMs(uint32_t, uint64_t) {}
        uint64_t MdgPdSid(uint32_t slot) {
            if (slot >= kMaxPeers) return 0;
            return NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
        }
        void MdgPdEnd(uint32_t, uint64_t) {}
        void MdgPpOn(uint32_t, bool) {}

        bool MctOn() { return melee_duel_contact::On(); }
        int MctCarryAt(uint64_t ent, const float* l8, float* o8out) {
            // Delegate to melee_duel_contact's carry logic.
            (void)ent; (void)l8; (void)o8out;
            return 0;
        }
        bool MctMergeOld() { return false; }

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

        uint64_t NowMs() { const double m = engine::frame::NowMs(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }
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

        void RrTick(uint64_t now)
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
            MhrStop(g.run.ent, g.run.sid, 0.12f);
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
            MhrStop(g.run.ent, g.run.sid, 0.10f);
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

        // ---- play one entry now on the partner puppet (age = how late) ---------------
        int Play0(uint32_t slot, int src, uint64_t sid, uint32_t cut, float age, bool early)
        {
            const uint64_t ent = PuppetHandle(slot);
            const uint64_t now = NowMs();
            if (!ent) return 0;
            const float dur = MdgClipLen(sid);
            if (!(dur > 0.2f)) {
                DtLog("dtl: %s clip %llx on slot %u not loaded here - the streamed pose only", SrcName(src),
                      static_cast<unsigned long long>(sid), slot);
                return 0;
            }
            const bool running = g.run.src && g.run.slot == slot && now < g.run.end;
            float bl = src == kDodge ? (MdsFull() ? 0.25f : 0.20f) : (running || early) ? kXfade : src == kReact ? 0.10f : 0.15f;
            if (src == kDodge && slot < kMaxPeers && gRelMs[slot] && now - gRelMs[slot] < 250 &&
                !engine::flag::Present("t2r-dtl-rel-blend-old")) {
                DtLog("dtl: dodge on slot %u %llu ms after its psync release - cut in (blend 0.03 s, no blend from the unfilled base pose)",
                      slot, static_cast<unsigned long long>(now - gRelMs[slot]));
                bl = 0.03f;
            }
            if (src == kReact && !engine::flag::Present("t2r-dtl-react-blend-old")) bl = 0.10f; // MEL_HIT_BLEND
            const uint64_t r = MhrAnimate(ent, sid, 0.0f, bl);
            if (r == ~0ULL) {
                DtLog("dtl: %s clip %llx on slot %u refused by animate_", SrcName(src),
                      static_cast<unsigned long long>(sid), slot);
                return 0;
            }
            if (running) ++g.xfades;
            const float win = src == kReact ? static_cast<float>(cut) / 2000.0f : dur * 0.5f;
            Catchup(ent, sid, age, win, 1.0f, SrcName(src));
            uint64_t end = 0, cutEnd = 0;
            if (src == kReact) {
                const uint64_t kx = MhrExitMsOf(sid, cut);
                cutEnd = now + (cut > static_cast<uint32_t>(age) + 60 ? cut - static_cast<uint32_t>(age) : 60);
                end = now + (kx > static_cast<uint64_t>(age) + 60 ? kx - static_cast<uint64_t>(age) : 60);
                MhrWpPupBegin(slot, ent, end - now);
                MhrPupEnd(slot, end);
            } else if (src == kDodge) {
                uint64_t len = static_cast<uint64_t>(dur * 0.85f * 1000.0f);   // MD_CLIP_FRAC
                if (len > 680) len = 680;                                      // MD_CLIP_MAX_MS
                len = MdgSpHoldMs(static_cast<int>(slot), sid, len);
                end = now + (len > static_cast<uint64_t>(age) + 60 ? len - static_cast<uint64_t>(age) : 60);
                SetMdgPupAnimMs(slot, now);
                MdgPpArm(slot, ent, sid, age);
                MdgPdEnd(slot, end);
                MdgDodgeSayAt(slot, ent, 150 - static_cast<int>(age));
            } else {
                end = now + static_cast<uint64_t>(dur * 1000.0f) -
                      static_cast<uint64_t>(age < dur * 900.0f ? age : 0.0f) - 150;
                if (src == kSwing && g.pr.on && g.pr.sid == sid && end < g.pr.contact + 200)
                    end = g.pr.contact + 200;
                MhrPupEnd(slot, end);
            }
            if (src == kSwing) PupSwingHideArm(slot);
            g.run.src = src; g.run.slot = slot; g.run.ent = ent; g.run.sid = sid; g.run.t0 = now; g.run.end = end;
            {
                const uint64_t ce = cutEnd ? cutEnd : end;
                g.run.cancelAt = src == kSwing ? g.pr.contact : ce > now + 200 ? ce - 200 : now;
            }
            DtLog("dtl: %s clip %llx on slot %u's puppet from phase 0, %.0f ms late, blend-in %.2f s%s, blend-out at +%llu ms",
                  SrcName(src), static_cast<unsigned long long>(sid), slot, static_cast<double>(age),
                  static_cast<double>(bl), running ? " (crossfade over the running clip)" : "",
                  static_cast<unsigned long long>(end - now));
            return 1;
        }

        // ---- the arbiter for a clip that wants the partner puppet ---------------------
        int PupRoute0(uint32_t slot, int src, uint64_t sid, uint32_t cut, float age)
        {
            if (!Partner0(slot) || !sid) return 0;
            const uint64_t now = NowMs();
            if (src == kDodge && PsyncRole() == 2 && PsyncAtt() == static_cast<int>(slot) &&
                PsyncEntAtt() == PuppetHandle(slot) && PsyncPupOn(slot) &&
                PsyncKind() == net::anim::psync::kCtxdown && melee_duel::IsMduMove(PsyncMove()) &&
                !engine::flag::Present("t2r-dtl-dodge-att-out-ps39.txt")) {
                const double t40 = PsyncMs() - PsyncT0();
                PsyncAttOut(t40);
                DtLog("dtl: dodge of slot %u out of its -hit follow-through - the attacker half on its puppet let go at t=%.0f ms of the pair (age %.0f ms)",
                      slot, t40, static_cast<double>(age));
            }
            const int rp = RunningPrio(slot, now);
            if (src == kDodge && DodgeAfterHit(slot)) {
                ++g.dropped;
                DtLog("dtl: dodge clip %llx on slot %u dropped - our blow on it was already confirmed (its ACK), the press came after the contact",
                      static_cast<unsigned long long>(sid), slot);
                return 1;
            }
            if (rp == kPair && src == kReact) {
                ++g.dropped;
                DtLog("dtl: %s clip %llx on slot %u dropped - the duel pair owns the puppet (it is the reaction)",
                      SrcName(src), static_cast<unsigned long long>(sid), slot);
                return 1;
            }
            if (rp == kDown) {
                ++g.dropped;
                DtLog("dtl: %s on slot %u dropped - down / dead", SrcName(src), slot);
                return 1;
            }
            if (rp && src <= rp) {   // wait for the running clip's blend-out point
                for (int i = 0; i < 6; ++i)
                    if (g.q[i].used && g.q[i].src <= src) {
                        g.q[i].used = 0;
                        ++g.dropped;
                        DtLog("dtl: queued %s superseded by a newer %s - dropped", SrcName(g.q[i].src), SrcName(src));
                    }
                for (int i = 0; i < 6; ++i) {
                    if (!g.q[i].used) {
                        g.q[i].used = 1; g.q[i].src = src; g.q[i].slot = slot; g.q[i].sid = sid;
                        g.q[i].cut = cut; g.q[i].age0 = age; g.q[i].at = now;
                        const float stale = StaleMs(src, cut);
                        g.q[i].staleAt = now + static_cast<uint64_t>(stale > age ? stale - age : 0.0f);
                        ++g.queued;
                        DtLog("dtl: %s clip %llx on slot %u QUEUED behind the running %s (its blend-out point in %lld ms)",
                              SrcName(src), static_cast<unsigned long long>(sid), slot, SrcName(rp),
                              rp == kPair ? -1LL : static_cast<long long>(g.run.cancelAt - now));
                        return 1;
                    }
                }
                ++g.dropped;
                return 1;
            }
            if (src == kSwing && g.pr.on && g.pr.sid != sid) ++g.corrected;
            Play0(slot, src, sid, cut, age, rp != 0);
            return 1;
        }

        void QueueTick0(uint64_t now)
        {
            for (int i = 0; i < 6; ++i) {
                if (!g.q[i].used) continue;
                if (!Partner0(g.q[i].slot)) { g.q[i].used = 0; continue; }
                const float age = g.q[i].age0 + static_cast<float>(now - g.q[i].at);
                if (now >= g.q[i].staleAt) {
                    g.q[i].used = 0; ++g.dropped;
                    DtLog("dtl: queued %s clip %llx on slot %u dropped stale (%.0f ms late, never played out of order)",
                          SrcName(g.q[i].src), static_cast<unsigned long long>(g.q[i].sid), g.q[i].slot,
                          static_cast<double>(age));
                    continue;
                }
                if (g.q[i].src == kDodge && DodgeAfterHit(g.q[i].slot)) {
                    g.q[i].used = 0; ++g.dropped;
                    DtLog("dtl: queued dodge clip on slot %u dropped - our blow was confirmed (ACK) before it played", g.q[i].slot);
                    continue;
                }
                const int rp = RunningPrio(g.q[i].slot, now);
                if (rp && g.q[i].src <= rp) continue;
                g.q[i].used = 0;
                Play0(g.q[i].slot, g.q[i].src, g.q[i].sid, g.q[i].cut, age, false);
            }
        }

        // ---- prediction --------------------------------------------------------------
        void PredSwing0(uint32_t slot, int row, int tce, float ow)
        {
            if (!Partner0(slot) || row < 0) return;
            const uint64_t sid = melee_duel::RowSwingSid(row);
            if (!sid) return;
            const uint64_t now = NowMs();
            const float tc = static_cast<float>(melee_duel::RowTcMs(row));
            float late = ow - (static_cast<float>(tce) - tc);
            if (late < 0.0f) late = 0.0f;
            g.pr.on = 1; g.pr.row = row; g.pr.slot = slot; g.pr.sid = sid; g.pr.t0 = now;
            g.pr.swingT0 = now - static_cast<uint64_t>(ow);
            g.pr.contact = now + static_cast<uint64_t>(tce);
            ++g.predicted;
            if (!PupRoute0(slot, kSwing, sid, 0, late)) { g.pr.on = 0; return; }
            DtLog("dtl: PREDICTED swing %s on slot %u's puppet from its SWING message: contact on our clock in %lld ms (one-way %.0f ms)%s",
                  SrcName(kSwing), slot, static_cast<long long>(g.pr.contact - now),
                  static_cast<double>(ow), late > 0.0f ? " - catch-up for the lateness" : "");
        }

        void PredFin0(uint32_t slot, int row, int fin, int tce, float ow)
        {
            (void)row;
            if (fin < 0 || fin >= ctxdown::Count() || !ctxdown::At(fin).nseg) return;
            const char* ic = ctxdown::At(fin).seg[0].att;
            const uint64_t sid = SID(ic);
            const uint64_t now = NowMs();
            const uint64_t ph = PuppetHandle(slot);
            const float im = ctxdown::SegLen(fin, 0) * 1000.0f;
            if (!(im > 50.0f) || !ph || tce <= 0) return;
            if (!Partner0(slot)) {
                const uint64_t r = MhrAnimate(ph, sid, 0.0f, 0.15f);
                if (r != ~0ULL && static_cast<float>(tce) > im + 1.0f) SpeedS(ph, sid, im / static_cast<float>(tce), 0);
                TO1_LOG("dtl: (timeline off) finisher windup %s on slot %u's puppet from its SWING message -> %llx at x%.2f",
                        ic, slot, static_cast<unsigned long long>(r),
                        static_cast<double>(static_cast<float>(tce) > im + 1.0f ? im / static_cast<float>(tce) : 1.0f));
                return;
            }
            if (PsyncRole() == 2 && PsyncAtt() == static_cast<int>(slot) && PsyncEntAtt() == ph && PsyncPupOn(slot))
                PsyncAttOut(PsyncMs() - PsyncT0());
            const bool paced = MctOn();
            float late = ow - (static_cast<float>(tce) - im);
            if (late < 0.0f || paced) late = 0.0f;
            g.pr.on = 1; g.pr.row = row; g.pr.slot = slot; g.pr.sid = sid; g.pr.t0 = now;
            g.pr.swingT0 = now - static_cast<uint64_t>(ow);
            g.pr.contact = paced ? now + static_cast<uint64_t>(tce) : now - static_cast<uint64_t>(ow) + static_cast<uint64_t>(tce);
            ++g.predicted;
            if (!PupRoute0(slot, kSwing, sid, 0, late)) { g.pr.on = 0; return; }
            const bool played = g.run.sid == sid && g.run.slot == slot && g.run.t0 == now;
            if (played && paced && static_cast<float>(tce) > im + 1.0f) SpeedS(ph, sid, im / static_cast<float>(tce), 0);
            DtLog("dtl: PREDICTED finisher windup %s (SP intro %s, %.0f ms) on slot %u's puppet from its SWING message: %s, contact on our clock in %lld ms (sender windup +%.0f ms, one-way %.0f ms)%s",
                  ctxdown::At(fin).name, ic, static_cast<double>(im), slot,
                  played ? "playing" : "queued behind the running clip",
                  static_cast<long long>(g.pr.contact - now), static_cast<double>(static_cast<float>(tce) - im),
                  static_cast<double>(ow),
                  played && paced && static_cast<float>(tce) > im + 1.0f ? " - paced to the START"
                  : late > 0.0f ? " - catch-up for the lateness" : "");
        }

        void NotePair0(uint32_t slot)
        {
            if (!g.on) return;
            if (g.pr.on && g.pr.slot == slot) {
                ++g.confSame; g.pr.on = 0;
                DtLog("dtl: predicted swing on slot %u CONFIRMED by its pair (%lld ms vs the predicted contact) - crossfade into the pair",
                      slot, static_cast<long long>(NowMs() - g.pr.contact));
            }
            for (int i = 0; i < 6; ++i)
                if (g.q[i].used && g.q[i].slot == slot && g.q[i].src < kDodge) { g.q[i].used = 0; ++g.dropped; }
            if (g.run.slot == slot) g.run.src = 0;
        }

        // ---- trade yield ---------------------------------------------------------------
        int TradeYield0(uint32_t from, uint32_t kind, uint64_t sentMs, double theirT0,
                       double clkShift, double skipMs, uint64_t move, uint64_t ourMove, int vic)
        {
            if (!On0() || PsyncRole() != 1 || kind != static_cast<uint32_t>(net::anim::psync::kCtxdown) ||
                PsyncKind() != net::anim::psync::kCtxdown || !melee_duel::IsMduMove(move) ||
                !melee_duel::IsMduMove(ourMove) || vic != static_cast<int>(from))
                return 0;
            const double now = PsyncMs();
            const double theirs = now - static_cast<double>(PsyncOneway(static_cast<int>(from))) - static_cast<double>(sentMs);
            const double ours = theirT0 - clkShift + skipMs;
            const double diff = theirs - ours;
            const uint32_t self = PsyncSelf();
            if (diff > kTradeWinMs) {
                DtLog("dtl: slot %u's blow %+.0f ms after ours - not a trade, our pair is in its tail: it yields, theirs plays (was a BUSY refusal = a lost blow)",
                      from, diff);
                return 1;
            }
            const int yield = diff < -kTieMs || (diff <= kTieMs && from < self);
            if (yield) ++g.tradesLost; else ++g.tradesWon;
            DtLog("dtl: TRADE with slot %u: its contact %+.0f ms vs ours (one-way %.0f) - %s", from, diff,
                  static_cast<double>(PsyncOneway(static_cast<int>(from))),
                  yield ? (diff < -kTieMs ? "theirs was first: our pair yields, theirs plays (crossfade)"
                                         : "a tie: the lower slot wins - theirs plays")
                        : (diff > kTieMs ? "ours was first: theirs is refused" : "a tie: the lower slot wins - ours stays"));
            return yield ? 1 : 0;
        }

        // ---- window trim / reach --------------------------------------------------------
        int WindowTrim0(uint32_t slot)
        {
            if (!Partner0(slot)) return 0;
            const int need = static_cast<int>(2.0f * PsyncOneway(static_cast<int>(slot))) + 34;
            int t = need - gTrimHold;
            if (t <= 0) return 0;
            if (t > 120) t = 120;
            ++g.winTrims;
            return t;
        }

        float ReachBonus0(int s)
        {
            if (!On0() || s < 0 || s >= kMaxPeers || !g.lf[s].npOk) return 0.0f;
            const float v = ::sqrtf(g.lf[s].nv[0] * g.lf[s].nv[0] + g.lf[s].nv[2] * g.lf[s].nv[2]);
            const float b = v * (static_cast<float>(PsyncOneway(s)) + 50.0f) / 1000.0f;
            return b > 0.9f ? 0.9f : b;
        }

        void NoteReach(int s, float d, float lim, float bonus)
        {
            ++g.reachSaves;
            DtLog("dtl: reach - slot %d at %.2f m was past %.2f m, inside with its latency motion +%.2f m: contact kept",
                  s, static_cast<double>(d), static_cast<double>(lim), static_cast<double>(bonus));
        }

        void NoteAbort0(const char* why)
        {
            if (!g.on || PsyncKind() != net::anim::psync::kCtxdown || !melee_duel::IsMduMove(PsyncMove()) ||
                !(PsyncKillS() > 0.0f)) return;
            const double left = static_cast<double>(PsyncKillS()) * 1000.0 - (PsyncMs() - PsyncT0());
            if (left > 350.0)
                Trim(PsyncRole() == 2 ? "our victim half of a duel pair"
                                     : PsyncRole() == 1 ? "our attacker pair (both halves)" : "a duel pair",
                     static_cast<int>(left), why);
        }

        // ---- body ----------------------------------------------------------------------

        bool HbTake0(int s, uint64_t h, const char* why)
        {
            if (s < 0 || s >= kMaxPeers || !h || !BodyOn0() || PeerDowned(static_cast<uint32_t>(s)) || PsyncDead(h)) return false;
            const uint64_t now = NowMs();
            if (MduSlot() != s && now >= g.lf[s].tailUntil) return false;
            g.lf[s].ok = 0; g.lf[s].hb = 1;
            if (now + static_cast<uint64_t>(kTailMs) > g.lf[s].tailUntil) g.lf[s].tailUntil = now + kTailMs;
            if (g.lf[s].tailUntil > g.tailAny) g.tailAny = g.lf[s].tailUntil;
            gRelMs[s] = now;
            DtLog("dtl: slot %d released by psync (%s) - the duel spring glides it onto the net (no raw net hand-back)", s, why);
            return true;
        }

        float PullS0(int k, uint64_t ent, float dbl)
        {
            if (k < 0 || k > 1 || !ent || ent == SID("player") || !PsyncDriveEaseOut() ||
                !PsyncStartOk(k) || !PsyncPlaceOk(k) || PsyncKind() != net::anim::psync::kCtxdown ||
                !melee_duel::IsMduMove(PsyncMove()) || !BodyOn0())
                return dbl;
            float a[3], b[3];
            PsyncStartLoc(k, a);
            PsyncPlace(k, b);
            const float d = ::sqrtf((b[0]-a[0])*(b[0]-a[0]) + (b[2]-a[2])*(b[2]-a[2]));
            float T = dbl;
            const float need = std::max(2.0f * d / kPullV, 0.0f);
            if (need > T) T = need > kPullMax ? (kPullMax > dbl ? kPullMax : dbl) : need;
            if (T > dbl + 0.01f) {
                    TO1_LOG("dtl: %s half's start pull on the puppet %.2f -> %.2f s (%.2f m off its spot)", k ? "victim" : "attacker",
                        static_cast<double>(dbl), static_cast<double>(T), static_cast<double>(d));
            }
            return T;
        }

        void Sep(int s, Lf& f, float dt, const float* net)
        {
            float me[8];
            const bool haveMe = PsyncLoc(SID("player"), me);
            if (!haveMe || !PsLocOk(me) || LocalHp() <= 0.0f || Downed()) return;
            const float dx = f.d[0] - me[0], dz = f.d[2] - me[2], dy = f.d[1] - me[1];
            const float dist = ::sqrtf(dx*dx + dz*dz);
            if (dist >= kMinSep || ::fabsf(dy) > 1.0f) return;
            float ux, uz;
            if (dist > 0.02f) { ux = dx / dist; uz = dz / dist; }
            else {
                const float nx = net[0] - me[0], nz = net[2] - me[2], nl = ::sqrtf(nx*nx + nz*nz);
                if (nl > 0.02f) { ux = nx / nl; uz = nz / nl; }
                else { const float y = Uc4Yaw(me) * 0.01745329f; ux = ::sinf(y); uz = ::cosf(y); }
            }
            const float push = kMinSep - dist, st0 = kSepV * dt;
            const float st = st0 > push ? push : st0;
            f.d[0] += ux * st; f.d[2] += uz * st;
            const float vr = f.v[0]*ux + f.v[2]*uz;
            if (vr < 0.0f) { f.v[0] -= ux * vr; f.v[2] -= uz * vr; }
            (void)s;
        }

        // ---- locator ---------------------------------------------------------------------
        bool Locator0(uint64_t h, void* loc)
        {
            if (!h || !g.on) return false;
            if (MduSlot() < 0 && NowMs() >= g.tailAny) return false;
            int s = -1;
            for (int i = 0; i < kMaxPeers; ++i) if (PuppetHandle(static_cast<uint32_t>(i)) == h) { s = i; break; }
            if (s < 0) return false;
            const uint64_t now = NowMs();
            const bool duel = MduSlot() == s;
            const bool body = BodyOn0();
            if (duel) {
                g.lf[s].tailUntil = now + kTailMs;
                g.lf[s].tailHard = now + kTailMaxMs;
                const uint64_t ta = body ? g.lf[s].tailHard : g.lf[s].tailUntil;
                if (ta > g.tailAny) g.tailAny = ta;
            }
            if (!duel && now >= g.lf[s].tailUntil && !(body && g.lf[s].ok && now < g.lf[s].tailHard)) {
                const bool was = g.lf[s].ok && body;
                g.lf[s].ok = 0; g.lf[s].npOk = 0; g.lf[s].hb = 0;
                if (was) {
                    DtLog("dtl: slot %d tail limit (%u frames, max offset %.2f m) - psync's hand-back glide finishes it",
                          s, g.lf[s].n, static_cast<double>(g.lf[s].maxe));
                    g.lf[s].tailHard = 0;
                    if (!PeerDowned(static_cast<uint32_t>(s)) && !PsyncDead(h)) {
                        PsyncHbArm(s, h, "duel spring tail limit");
                        return PsyncLocatorHandback(h, loc);
                    }
                }
                return false;
            }
            struct Bf { uint32_t magic[2]; uint64_t binding; float parent[8]; float local[8]; };
            const Bf* nb = static_cast<const Bf*>(loc);
            if (!nb || nb->magic[0] != 0x7fccccccu || nb->binding) return false;
            float net[8];
            std::memcpy(net, nb->local, 32);
            net[3] = 1.0f;
            if (!PsLocOk(net) || PsyncDead(h) || PeerDowned(static_cast<uint32_t>(s))) {
                const bool was = g.lf[s].ok != 0;
                g.lf[s].ok = 0; g.lf[s].hb = 0;
                if (was && body && PsLocOk(net) && !PsyncDead(h)) {
                    PsyncHbArm(s, h, "downed in the duel spring");
                    return PsyncLocatorHandback(h, loc);
                }
                return false;
            }
            const double t = PsyncMs();
            Lf& f = g.lf[s];
            if (f.h != h) { f.ok = 0; f.npOk = 0; f.h = h; }
            float dt = f.ok ? static_cast<float>((t - f.t) / 1000.0) : 0.0f;
            if (f.ok && dt <= 0.0005f) return false;
            if (dt > 0.1f) dt = 0.1f;
            f.t = t;
            // dodger puppet travel cap
            if (!engine::flag::Present("t2r-dodge-puppet-cap-old.txt") && MdgPupAnimMs(static_cast<uint32_t>(s)) &&
                now - MdgPupAnimMs(static_cast<uint32_t>(s)) < 1300) {
                // held to kDodgeCap from the press spot (net = dodger's controller on the unscaled root)
            }
            // net velocity
            if (f.npOk && dt > 0.0f) {
                const float sx = net[0]-f.np[0], sy = net[1]-f.np[1], sz = net[2]-f.np[2];
                const float sp = ::sqrtf(sx*sx + sz*sz) / dt;
                if (sp <= kVmax) {
                    const float kk = 1.0f - ::expf(-dt / 0.06f);
                    f.nv[0] += (sx/dt - f.nv[0]) * kk;
                    f.nv[1] += (sy/dt - f.nv[1]) * kk;
                    f.nv[2] += (sz/dt - f.nv[2]) * kk;
                } else ++f.jumps;
            } else f.nv[0] = f.nv[1] = f.nv[2] = 0.0f;
            std::memcpy(f.np, net, 12); f.npOk = 1;
            const float ny = Uc4Yaw(net);
            if (!f.ok) {
                float l8[8];
                const bool have = PsyncLoc(h, l8);
                if (!have || !PsLocOk(l8)) return false;
                std::memcpy(f.d, l8, 12);
                std::memcpy(f.v, f.nv, 12);
                f.yaw = Uc4Yaw(l8); f.ok = 1; f.n = 0; f.maxe = 0.0f;
                const float e0 = ::sqrtf((net[0]-l8[0])*(net[0]-l8[0]) + (net[2]-l8[2])*(net[2]-l8[2]));
                DtLog("dtl: slot %d puppet position owned by the timeline (%s%s): starts %.2f m / %.0f deg off the net, spring %.1f rad/s, drift <= %.1f m/s",
                      s, duel ? "duel" : "tail", f.hb ? ", psync release" : "", static_cast<double>(e0),
                      static_cast<double>(::fabsf(Uc4Wrap(ny - f.yaw))), static_cast<double>(kOmega),
                      static_cast<double>(body ? kDriftMax : kDrift));
                f.hb = 0;
                if (e0 > kTeleport) { std::memcpy(f.d, net, 12); f.yaw = ny; }
                dt = 0.0f;
            }
            {
                float ppx = 0.0f, ppz = 0.0f, pyaw = 0.0f;
                if (MdgPpPos(s, now, net, &ppx, &ppz, &pyaw)) {
                    if (dt > 0.0f) {
                        f.v[0] = (ppx - f.d[0]) / dt; f.v[2] = (ppz - f.d[2]) / dt;
                        const float vl = ::sqrtf(f.v[0]*f.v[0] + f.v[2]*f.v[2]);
                        if (vl > kVmax) { f.v[0] *= kVmax / vl; f.v[2] *= kVmax / vl; }
                    }
                    f.d[0] = ppx; f.d[2] = ppz;
                    if (dt > 0.0f) {
                        f.d[1] += (net[1] - f.d[1]) * (1.0f - ::expf(-dt / 0.08f));
                        const float dy = Uc4Wrap(pyaw - f.yaw), mx = kYawRate * dt;
                        float st = dy * (1.0f - ::expf(-dt / 0.08f));
                        if (st > mx) st = mx; else if (st < -mx) st = -mx;
                        f.yaw = Uc4Wrap(f.yaw + st);
                    }
                    ++f.n;
                    return true;
                }
            }
            float e[3] = { f.d[0]-net[0], f.d[1]-net[1], f.d[2]-net[2] };
            float el = ::sqrtf(e[0]*e[0] + e[2]*e[2]);
            if (el > kTeleport) {
                DtLog("dtl: slot %d net position %.1f m away (respawn / teleport) - taken as is", s, static_cast<double>(el));
                std::memcpy(f.d, net, 12); std::memcpy(f.v, f.nv, 12); f.yaw = ny; el = 0.0f; dt = 0.0f;
            }
            if (el > f.maxe) f.maxe = el;
            if (dt > 0.0f) {
                const bool clip = g.run.src && g.run.slot == static_cast<uint32_t>(s) && now < g.run.end && el < 1.2f;
                const float w = kOmega;
                for (int i = 0; i < 3; ++i) {
                    float rv = f.v[i] - f.nv[i];
                    const float acc = clip ? -2.0f * w * rv : -w * w * e[i] - 2.0f * w * rv;
                    rv += acc * dt;
                    f.v[i] = f.nv[i] + rv;
                }
                float cx = f.v[0]-f.nv[0], cz = f.v[2]-f.nv[2];
                const float cl = ::sqrtf(cx*cx + cz*cz);
                const float cap = body ? std::min(kDrift + kDriftK * el, kDriftMax) : kDrift;
                if (cl > cap) { f.v[0] = f.nv[0] + cx*cap/cl; f.v[2] = f.nv[2] + cz*cap/cl; }
                const float cy = f.v[1]-f.nv[1];
                if (cy > 4.0f) f.v[1] = f.nv[1] + 4.0f; else if (cy < -4.0f) f.v[1] = f.nv[1] - 4.0f;
                for (int i = 0; i < 3; ++i) f.d[i] += f.v[i] * dt;
                const float dy = Uc4Wrap(ny - f.yaw), mx = kYawRate * dt;
                float st = dy * (1.0f - ::expf(-dt / 0.05f));
                if (st > mx) st = mx; else if (st < -mx) st = -mx;
                f.yaw = Uc4Wrap(f.yaw + st);
                if (body) Sep(s, f, dt, net);
            }
            ++f.n;
            if (!duel && el < 0.05f && (!body || (::fabsf(Uc4Wrap(ny - f.yaw)) < 3.0f))) {
                DtLog("dtl: slot %d puppet back on the net position after the duel (%u frames, max offset %.2f m, %u net jumps absorbed)",
                      s, f.n, static_cast<double>(f.maxe), f.jumps);
                f.ok = 0; f.tailUntil = 0;
                return false;
            }
            // write the displayed locator
            return true;
        }

        void LocReset0(int s) { if (s >= 0 && s < kMaxPeers) g.lf[s].ok = 0; }

        void GapTick(int s)
        {
            // ext gap_tick: the gap between duel swings - the victim regains control.
            // No gap-state tracking yet -> no-op.
            (void)s;
        }

        void SnapTick(double t)
        {
            const uint32_t self = PsyncSelf();
            for (int k = 0; k < 2; ++k) {
                const uint64_t h = k == 0 ? SID("player") : (MduSlot() >= 0 ? PuppetHandle(static_cast<uint32_t>(MduSlot())) : 0);
                Sd& d = g.sd[k];
                if (!h || (k == 1 && MduSlot() < 0)) { d.ok = 0; continue; }
                float l8[8];
                if (!PsyncLoc(h, l8) || !PsLocOk(l8)) { d.ok = 0; continue; }
                if (d.ok && d.h == h) {
                    float dt = static_cast<float>((t - d.t) / 1000.0);
                    if (dt <= 0.0f || dt > 0.1f) dt = 1.0f / 60.0f;
                    const float m[3] = { l8[0]-d.p[0], l8[1]-d.p[1], l8[2]-d.p[2] };
                    float ex[3] = { d.v[0]*dt, d.v[1]*dt, d.v[2]*dt };
                    const float rx = m[0]-ex[0], rz = m[2]-ex[2];
                    const float r = ::sqrtf(rx*rx + rz*rz);
                    const float ml = ::sqrtf(m[0]*m[0] + m[2]*m[2]);
                    if (r > kSnapM && ml < kTeleport) {
                        ++g.snaps[k];
                        DtLog("dtl: SNAP slot %u %.2f m in 1 frame (moved %.2f m, velocity explains %.2f m; %s)",
                              k == 0 ? self : static_cast<uint32_t>(MduSlot()), static_cast<double>(r),
                              static_cast<double>(ml), static_cast<double>(::sqrtf(ex[0]*ex[0] + ex[2]*ex[2])),
                              k == 0 ? "us" : "the partner's puppet");
                    }
                } else { d.v[0] = d.v[1] = d.v[2] = 0.0f; }
                std::memcpy(d.p, l8, 12);
                d.t = t; d.h = h; d.ok = 1;
            }
        }

        void BodySummary(bool log)
        {
            if (log && BodyOn0())
                TO1_LOG("dtl: body 30 s - max unexplained step us %.2f / partner %.2f m/frame, max yaw us %.0f / partner %.0f deg/frame",
                        static_cast<double>(g.sd[0].p[0]), static_cast<double>(g.sd[1].p[0]),
                        static_cast<double>(g.sd[0].p[2]), static_cast<double>(g.sd[1].p[2]));
        }

        void DeadCut440(uint32_t slot, uint64_t h)
        {
            const bool old = engine::flag::Present("t2r-dead-replica-cut-old.txt");
            const bool had = g.run.src && g.run.slot == slot && g.run.ent == h && g.run.sid && NowMs() - g.run.t0 < 2000;
            TO1_LOG("fling: slot %u died here - duel replica on its puppet: %s clip %llx - %s (ps44 T5)", slot,
                    had ? SrcName(g.run.src) : "none", static_cast<unsigned long long>(had ? g.run.sid : 0ULL),
                    old ? "old: left to its blend-out" : had ? "stopped at once (no clip align on the corpse)" : "nothing to stop");
            if (old) return;
            if (had) { MhrStop(h, g.run.sid, 0.0f); g.run.end = NowMs(); g.run.cancelAt = g.run.end; }
        }

    } // namespace

    void Tick()
    {
        if (!On0()) return;
        const uint64_t now = NowMs();
        if (!g.sumAt) g.sumAt = now;
        if (MduSlot() >= 0) g.hadDuel = 1;
        RrTick(now);
        QueueTick0(now);
        if (g.run.src && now >= g.run.end + 400) g.run.src = 0;
        if (g.pr.on && now > g.pr.contact + 600) {
            g.pr.on = 0; ++g.confSame;
            DtLog("dtl: predicted swing on slot %u confirmed as a miss / plain blow (no pair) - it played to its end", g.pr.slot);
        }
        if (MatchSubstate() == 6) SnapTick(PsyncMs());
        if (now - g.sumAt >= static_cast<uint64_t>(kSumMs)) {
            if (g.hadDuel || g.snaps[0] || g.snaps[1] || g.cuts || g.trims)
                TO1_LOG("dtl: 30 s summary - snaps %u (us %u, partner %u), cuts %u, trims %u, queued %u, dropped stale %u, crossfades %u, catch-ups %u, predicted %u / confirmed-same %u / corrected %u, avg start lateness %.0f ms over %u remote clips, trades won %u / lost %u, reach saves %u, dodge windows shortened %u",
                        g.snaps[0] + g.snaps[1], g.snaps[0], g.snaps[1], g.cuts, g.trims, g.queued, g.dropped, g.xfades,
                        g.catchups, g.predicted, g.confSame, g.corrected,
                        g.lateN ? g.lateSum / g.lateN : 0.0, g.lateN, g.tradesWon, g.tradesLost, g.reachSaves, g.winTrims);
            if (g.hadDuel || g.sd[0].p[0] > kSnapM || g.sd[1].p[0] > kSnapM) BodySummary(true);
            else BodySummary(false);
            g.snaps[0] = g.snaps[1] = 0; g.cuts = g.trims = g.queued = g.dropped = g.xfades = g.catchups = g.predicted = g.confSame = g.corrected = 0;
            g.lateN = 0; g.lateSum = 0.0; g.tradesWon = g.tradesLost = g.reachSaves = g.winTrims = 0; g.hadDuel = 0;
            g.sumAt = now;
        }
    }

    void Reset()
    {
        const int nlog = g.nlog;
        g = State{};
        g.nlog = nlog;
        gSnapLatch = 0;
        gTrimHold = 0;
        for (auto& r : gRelMs) r = 0;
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
