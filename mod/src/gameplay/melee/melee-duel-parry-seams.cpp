// melee-duel-parry-seams.cpp - the native engine / duel / psync / dodge / parry seams.
// Part of the melee_duel_parry port (tools/ext/melee_duel_parry.c); the
// public surface is melee-duel-parry.hpp.

#include "melee-duel-parry-internal.hpp"
#include "gameplay/melee/melee-hit-react.hpp"
#include "net/audio/vox-effort.hpp"
#include "net/anim/pairshift.hpp"
#include "net/match/melee-pullout-bridge.hpp"
#include "net/match/skills.hpp"
#include "net/match/skill-sync-core.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/net-player.hpp"
#include "net/online/net-session.hpp"
#include "net/game/net-engine.hpp"
#include "net/protocol/net-protocol.hpp"
#include "engine/input/pad/padinject.hpp"
#include "sid/sid.hpp"
#include "gameplay/melee/melee-dodge.hpp"
#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/melee-duel-contact.hpp"
#include "gameplay/melee/melee-beat.hpp"
#include "gameplay/melee/melee-duel-pin.hpp"
#include "gameplay/melee/melee-duel-tl.hpp"
#include "gameplay/melee/dcounter.hpp"
#include "gameplay/melee/melee-hitfx.hpp"
#include "gameplay/melee/motion.hpp"
#include "gameplay/melee/ctxdown.hpp"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace gameplay::melee_duel_parry {

    void PendPair(int kind, int bset, int sw, int rel, uint64_t at) noexcept
    {
        g.pend = 1; g.pendKind = kind; g.pendBset = bset; g.pendSw = sw; g.pendRel = rel;
        g.pendAt = at; g.gateTries = 0; g.pendPr = -1;
    }


    // =====================================================================================
    // Native seams (engine / duel / ctxdown / psync / paired). Facts the ext read through
    // raw engine memory now come from native modules; where this checkout has no producer
    // the seam is conservative and says so - no fabricated bytes.
    // =====================================================================================

    int MduPartnerTc(int, int row) noexcept { return MduRowAt(row).tcMs; }
    int MduMyTc(int row) noexcept { return MduRowAt(row).tcMs; }
    int MduRowOf(uint64_t aname) noexcept { return melee_duel::RowOf(aname); }
    bool MduOn() noexcept { return melee_duel::Active(); }
    int MduSlot() noexcept { return melee_duel::State().slot; }
    bool MduSwOn() noexcept { return melee_duel::State().swOn; }
    bool MduSwDone() noexcept { return melee_duel::State().swDone; }
    int MduSwRow() noexcept
    {
        // Return the row index of the current swing move, or -1 if none.
        const auto& st = gameplay::melee_duel::State();
        if (!st.swOn || !st.move) return -1;
        return gameplay::melee_duel::RowOf(st.move);
    }
    uint64_t MduSwTc() noexcept
    {
        // the running swing's contact on our clock: its start + the row's SP contact time.
        const auto& st = gameplay::melee_duel::State();
        if (!st.swOn) return 0;
        return st.swT0 + static_cast<uint64_t>(gameplay::melee_duel::RowTcMs(gameplay::melee_duel::RowOf(st.move)));
    }
    uint64_t MduSwD() noexcept
    {
        // the swing's SP contact distance: the row's, or the duel's own override
        const auto& st = gameplay::melee_duel::State();
        if (st.swD > 0.0f) return static_cast<uint64_t>(st.swD);
        return static_cast<uint64_t>(gameplay::melee_duel::RowDist(gameplay::melee_duel::RowOf(st.move)));
    }
    void MduSetSwD(float d) noexcept { melee_duel::State().swD = d; }
    bool MduPairOn() noexcept { return gPairOn; }
    void MduSwingStop(const char* why) noexcept
    {
        (void)why;   // logged only
        // our swing record ends (its contact is over / it was cut)
        auto& st = melee_duel::State();
        if (!st.swOn) return;
        st.swOn = false; st.swDone = true;
        TO1_LOG("DUEL: our swing stopped (%s)", why ? why : "?");
    }
    void MduOwnSwingCancel(const char* why) noexcept
    {
        (void)why;   // logged only
        // the engine swing is cancelled but the record's contact still rules
        auto& st = melee_duel::State();
        st.swOn = false;
        TO1_LOG("DUEL: our own swing cancelled (%s)", why ? why : "?");
    }
    void MduSend(int op, const uint8_t* data, int len) noexcept
    {
        // ext mdu_send: family-5 header + up to 12 payload bytes, unicast to the
        // duel partner.
        const auto& st = melee_duel::State();
        if (st.slot < 0) return;
        MexHeader m{};
        m.family = kMexFamily;
        m.op = static_cast<uint8_t>(op);
        m.uid = st.uid;
        if (len > static_cast<int>(sizeof m.payload)) len = static_cast<int>(sizeof m.payload);
        if (len > 0 && data) std::memcpy(m.payload, data, static_cast<size_t>(len));
        net::session::SendEventRaw(static_cast<uint8_t>(NEVT_MEX),
                                   reinterpret_cast<const uint8_t*>(&m),
                                   static_cast<uint8_t>(offsetof(MexHeader, payload) + len),
                                   static_cast<uint8_t>(st.slot));
    }
    bool MduTurnLockOn() noexcept { return true; }
    bool MduTlCancelOld() noexcept { return Flag("t2r-turnlock-cancel-old.txt"); }

    int PsyncOneway(int slot) noexcept
    {
        const int ping = NetPlayers::BySlot(slot).PingMs();
        return ping > 0 ? ping / 2 : 0;
    }
    uint64_t PsyncMs() noexcept { return NowMs(); }
    float PsyncDur(uint64_t ent, uint64_t sid) noexcept
    {
        if (!ent || !sid) return 0.0f;
        return net::anim::psync::Dur(ent, sid);
    }
    bool PsyncStart(int kind, uint32_t vicSlot, const char* attClip, const char* vicClip,
                    const float ap7[7], float killS, int flags, int pair, uint64_t weapon,
                    uint64_t move) noexcept
    {
        return net::anim::psync::Start(kind, vicSlot, attClip, vicClip, ap7, killS, flags, pair, weapon, move);
    }
    int PsyncRole() noexcept { return net::anim::paired::Get().role; }
    int PsyncKind() noexcept { return net::anim::paired::Get().kind; }
    uint64_t PsyncUid() noexcept { return net::anim::paired::Get().uid; }
    float PsyncKillS() noexcept { return net::anim::paired::Get().killS; }

    int MexSelf() noexcept { return net::session::MySlot(); }
    bool MwStrict() noexcept { return Flag("t2r-melee-strict.txt"); }
    int Mw45ContactMs() noexcept { return 330; }   // ext mw45_contact_ms (t2r-windup-330-ps45-old.txt = 380)
    bool Md50Narrow() noexcept
    {
        // ps50: the dodger's priority is active (we stay locked to its contact)
        return !Flag("t2r-duel-turnlock-ps40.txt") &&
               gameplay::melee_duel::State().md50PriUntil > NowMs();
    }   // g_md50_narrow (dodger's priority)
    int Md50ParryWMs() noexcept { return 90; }      // MD50_PARRY_W_MS
    bool BqReady() noexcept { return gameplay::melee_beat::DuelActive(); }   // the beat is running for this duel
    bool SkSteady() noexcept { return net::match::skills::Skl(net::match::skill_sync::core::kSteady) > 0; }
    bool SkCounterLate() noexcept { return net::match::skills::Skl(net::match::skill_sync::core::kRiposte) >= 2; }
    bool Md56CounterFrom(uint32_t slot, uint64_t now) noexcept { return gameplay::melee_dodge::Md56CounterFrom(static_cast<int>(slot), now); }
    uint64_t Md56DodgedMs(uint32_t slot) noexcept { return gameplay::melee_dodge::Md56DodgedMs(static_cast<int>(slot)); }

    uint64_t PuppetHandle(uint32_t slot) noexcept { return NetPlayers::BySlot(static_cast<int>(slot)).npcSid; }
    bool PuppetLocator(uint64_t h, float out8[8]) noexcept
    {
        if (!h) return false;
        const Transform t = LOCATOR::GET_TRANSFORM(h);
        out8[0] = t.Position.x; out8[1] = t.Position.y; out8[2] = t.Position.z; out8[3] = 1.0f;
        out8[4] = t.Rotation.x; out8[5] = t.Rotation.y; out8[6] = t.Rotation.z; out8[7] = t.Rotation.w;
        return true;
    }
    bool MyLoc(float out8[8]) noexcept { return PlayerLocator(out8); }
    bool PlayerLocator(float out8[8]) noexcept
    {
        const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
        out8[0] = t.Position.x; out8[1] = t.Position.y; out8[2] = t.Position.z; out8[3] = 1.0f;
        out8[4] = t.Rotation.x; out8[5] = t.Rotation.y; out8[6] = t.Rotation.z; out8[7] = t.Rotation.w;
        return true;
    }
    bool PsLocOk(const float l8[8]) noexcept
    {
        for (int i = 0; i < 8; ++i) if (i != 3 && !std::isfinite(l8[i])) return false;
        const float n = l8[4]*l8[4] + l8[5]*l8[5] + l8[6]*l8[6] + l8[7]*l8[7];
        return n > 0.25f && n < 4.0f && std::fabs(l8[0]) < 1e5f && std::fabs(l8[1]) < 1e5f && std::fabs(l8[2]) < 1e5f;
    }

    int CdPairOfMove(uint64_t move) noexcept
    {
        for (int i = 0; i < ctxdown::Count(); ++i) {
            const char* n = ctxdown::At(i).name;
            if (n && Fnv64Rt(n) == move) return i;
        }
        return -1;
    }
    bool CdPairLoaded(int pr) noexcept { return pr >= 0 && pr < ctxdown::Count(); }
    const char* CdName(int pr) noexcept { return pr >= 0 && pr < ctxdown::Count() ? ctxdown::At(pr).name : "?"; }
    const char* CdAtt0(int pr) noexcept
    {
        if (pr < 0 || pr >= ctxdown::Count()) return "";
        const ctxdown::Pair& p = ctxdown::At(pr);
        return p.nseg > 0 ? p.seg[0].att : p.name;
    }
    const char* CdVic0(int pr) noexcept
    {
        if (pr < 0 || pr >= ctxdown::Count()) return "";
        const ctxdown::Pair& p = ctxdown::At(pr);
        return p.nseg > 0 ? p.seg[0].vic : p.name;
    }
    bool CdAnchor(int pr, uint64_t h, const float* vl, const float* me, float p0,
                  float ap7[7], float* da) noexcept
    {
        return CdAnchorAt(pr, h, vl, me, p0, ap7, da, nullptr);
    }
    bool CdAnchorAt(int pr, uint64_t h, const float* vl, const float* me, float p0,
                    float ap7[7], float* da, float saOut[3]) noexcept
    {
        // tools/ext/dcounter.c dc_anchor, on native cd_offset_at + ps_* math.
        if (pr < 0 || pr >= ctxdown::Count() || !vl || !me || !ap7) return false;
        float cv[8], ca[8], a8[8], sv[8], sa[8];
        const int subOff = engine::perf::SubReg("anchor.offset");
        const int64_t qOff = engine::perf::Qpc();
        if (!ctxdown::OffsetAt(h, CdVic0(pr), p0, cv)) return false;
        if (!ctxdown::OffsetAt(SID("player"), CdAtt0(pr), p0, ca)) return false;
        engine::perf::SubCost(subOff, engine::perf::Qpc() - qOff);
        const float dx = me[0] - vl[0], dz = me[2] - vl[2];
        if (dx*dx + dz*dz < 0.0025f) return false;
        const float want = ::atan2f(dx, dz);
        const float got0 = ::atan2f(ca[0] - cv[0], ca[2] - cv[2]);
        float yaw = 0.0f, best = 1e9f;
        const float cand[2] = { want - got0, got0 - want };
        for (int k = 0; k < 2; ++k) {
            const float ap0[7] = { 0, 0, 0, 0, ::sinf(cand[k] * 0.5f), 0, ::cosf(cand[k] * 0.5f) };
            engine::anim::ApToLoc8(ap0, a8);
            engine::anim::PsCompose(a8, cv, sv);
            engine::anim::PsCompose(a8, ca, sa);
            const float r = std::fabs(Wrap180((want - ::atan2f(sa[0]-sv[0], sa[2]-sv[2])) * 57.29578f));
            if (r < best) { best = r; yaw = cand[k]; }
        }
        if (best > 5.0f) return false;
        const float ap0[7] = { 0, 0, 0, 0, ::sinf(yaw * 0.5f), 0, ::cosf(yaw * 0.5f) };
        engine::anim::ApToLoc8(ap0, a8);
        engine::anim::PsCompose(a8, cv, sv);
        engine::anim::PsCompose(a8, ca, sa);
        ap7[0] = vl[0] - sv[0]; ap7[1] = vl[1] - sv[1]; ap7[2] = vl[2] - sv[2];
        ap7[3] = 0; ap7[4] = ::sinf(yaw * 0.5f); ap7[5] = 0; ap7[6] = ::cosf(yaw * 0.5f);
        engine::anim::ApToLoc8(ap7, a8);
        engine::anim::PsCompose(a8, ca, sa);
        if (da) *da = std::sqrt((sa[0]-me[0])*(sa[0]-me[0]) + (sa[2]-me[2])*(sa[2]-me[2]));
        if (saOut) { saOut[0] = sa[0]; saOut[1] = sa[1]; saOut[2] = sa[2]; }
        return true;
    }
    void CdHandsBegin(int) noexcept {}
    float MduAuthDist(int row, uint64_t) noexcept
    {
        // the row's authored contact distance (0 = the pair's own)
        return row >= 0 && row < melee_duel::RowCount()
            ? static_cast<float>(melee_duel::RowDist(row)) : 0.0f;
    }

    void MhrStop(uint64_t ent, uint64_t sid, float blend) noexcept { melee_hit_react::MhrStop(ent, sid, blend); }
    uint64_t MhrAnimate(uint64_t ent, uint64_t sid, float phase, float blend) noexcept
    {
        // ext mhr_animate: animate_ with a blend-in and a start phase.
        if (!ent || ent == ~0ULL || !sid || sid == ~0ULL) return ~0ULL;
        return engine::anim::AnimateFromSid(static_cast<StringId64>(ent), static_cast<StringId64>(sid), blend, phase);
    }
    void MhrPunchAt(uint64_t ent, int strength, const char* tag) noexcept
    {
        // Approximation of ext mhr_punch_at (whose ripped PCM punch waves are not
        // ported here): the effort line through the real `say` native,
        // [body][vox][2][0], with a female speaker's own take.
        if (!ent || ent == ~0ULL || !tag) return;
        const char* vox = strength >= 2 ? "vox-eff-gen-fight-give-wpn-med" : "vox-eff-gen-fight-give-med";
        uint64_t sid = SID(vox);
        const uint64_t fem = net::audio::effort::EffortSid(ent, net::audio::effort::core::Kind::kGive);
        if (fem) sid = fem;
        DC::Call<"say">(ent, sid, 2, 0);
    }
    bool EsfxPlay(const char* ev, uint64_t ent, const char* joint) noexcept
    {
        // ext esfx_play: the event at the body's joint.
        if (!ev || !ent || ent == ~0ULL) return false;
        const uint64_t r = AUDIO::PLAY_SOUND_AT_JOINT(SID(ev), ent, SID(joint ? joint : "spined"), 0, 0);
        return r != ~0ULL;
    }

    bool DtlOn() noexcept { return gameplay::melee_duel_tl::On(); }
    int DtlRunSrc() noexcept { return gameplay::melee_duel_tl::RunSrc(); }
    int DtlRunSlot() noexcept { return gameplay::melee_duel_tl::RunSlot(); }
    uint64_t DtlRunSid() noexcept { return gameplay::melee_duel_tl::RunSid(); }
    uint64_t DtlRunEnt() noexcept { return gameplay::melee_duel_tl::RunEnt(); }
    uint64_t DtlRunEnd() noexcept { return gameplay::melee_duel_tl::RunEnd(); }
    uint64_t DtlRunT0() noexcept { return gameplay::melee_duel_tl::RunT0(); }
    void DtlRunEndAt(uint64_t ms) noexcept { gameplay::melee_duel_tl::RunEndAt(ms); }
    void DtlRunCancelAt(uint64_t ms) noexcept { gameplay::melee_duel_tl::RunCancelAt(ms); }
    void DtlSpeed(uint64_t ent, uint64_t, float speed) noexcept { gameplay::motion::MoRateDc(ent, speed); }
    int DtlSrcSwing() noexcept { return gameplay::melee_duel_tl::SrcSwing(); }

    int MctCancelCarry44(uint32_t slot, const char* why) noexcept
    {
        return gameplay::melee_duel_contact::CancelCarry(slot, why);
    }

    bool PadInjBlock(const char* command, uint64_t until) noexcept
    {
        const uint64_t now = NowMs();
        if (until <= now) return false;
        return engine::padinject::PressHeld(command, until - now);
    }

    void FinposBegin(int, int, int, uint64_t, const char*) noexcept {}
    uint64_t S60(int ms) noexcept { return ms > 0 ? static_cast<uint64_t>(ms) * 60 / 1000 : 0; }

    void MoWrite(uint64_t ent, const void* buf, const char* src, int a) noexcept
    {
        // every melee body write goes through the one Motion funnel
        gameplay::motion::MoWrite(ent, buf, src, a);
    }
    void PsBfFromLoc(void* bf, const float* l8) noexcept
    {
        if (!bf || !l8) return;
        net::anim::psync::BfFromLoc(*static_cast<net::anim::psync::BoundFrame*>(bf), l8);
    }

    int PgGate(uint32_t slot, const char* att, const char* vic, const float ap7[7],
               const float pv[3], const float ml[3], int gun, const char* tag) noexcept
    {
        return net::anim::pairshift::PgGate(slot, att, vic, ap7, pv, ml, gun, tag);
    }
    void SetPgEndPh(float ph) noexcept { net::anim::pairshift::SetEndPh(ph); }

    uint64_t DcWeapon() noexcept { return net::engine::GetPlayerWeaponId(NetPlayers::LocalPtr()); }
    uint64_t CancelMeleeAction() noexcept { return DC::Call<"cancel-melee-action">(SID("player")); }

    bool PulAttActive() noexcept { return net::match::melee_pullout_bridge::CameraActive(); }
    bool MpnHoldAtt() noexcept { return gameplay::melee_duel_pin::HoldAttOn(); }
    bool DcArmedAt(uint64_t now) noexcept { return gameplay::dcounter::ArmedAt(now); }

    // the shown victim half's state (ext g_vis_vic_* / g_mpose_att_*): one record the
    // other melee owners read
    namespace {
        struct VisVic { const char* anim = nullptr; uint64_t puppet = 0, frame = 0; int poseAtt = 0; } g_vis;
    }
    void SetGVisVicAnim(const char* anim) noexcept { g_vis.anim = anim; }
    void SetGVisVicPuppet(uint64_t h) noexcept { g_vis.puppet = h; }
    void SetGVisVicFrame(uint64_t f) noexcept { g_vis.frame = f; }
    void SetGPoseAtt(int slot) noexcept { g_vis.poseAtt = slot; }
    const char* GVisVicAnim() noexcept { return g_vis.anim; }
    uint64_t GVisVicPuppet() noexcept { return g_vis.puppet; }
    uint64_t GVisVicFrame() noexcept { return g_vis.frame; }
    int GPoseAtt() noexcept { return g_vis.poseAtt; }

    uint64_t MduInitUntil() noexcept { return gInitUntil; }
    void SetMduInitUntil(uint64_t until) noexcept { gInitUntil = until; }
    void SetMduLockUntil(uint64_t until) noexcept { gLockUntil = until; }

} // namespace gameplay::melee_duel_parry

