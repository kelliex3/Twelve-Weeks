// ported from tools/ext/paired.c (the g_ps surface bloodbuild reads; the wire / placement are
// not ported -- the mod's own execution system drives the halves)

#include "paired.hpp"
#include "net/anim/paired-internal.hpp"
#include "engine/types/anim-layer.hpp"
#include "engine/core/vtable.hpp"
#include "engine/types/vtables.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/world/raycast.hpp"
#include "net/match/net-player.hpp"
#include "engine/script/anim/anim-prims.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/config/flag.hpp"
#include "net/match/net-player.hpp"
#include "net/anim/psync.hpp"
#include <cstring>
#include <windows.h>

namespace net::anim::paired {

    State g_ps;   // ext g_ps (the subset above), shared by the paired TUs

    namespace {

        uint32_t g_counter;     // ext g_psCounter

        AbortFn g_abortFn;      // ext paired.c: psync_abort -> the consumer's cancel (BbCancelPair)

        // ext g_ps.t0 / g_frame at the move's start. Both clocks are advanced by
        // boot::FrameTick before any producer below runs.
        void StampStart(State& s)
        {
            s.t0Ms = Ms();
            // ext: the shared clock - our move clock starts one one-way from now
            // (the victim's START arrival). Below 15 ms it is left alone.
            {
                const int partner = s.role == 2 ? s.att : s.vic;
                const int ping = partner >= 0
                    ? ::NetPlayers::BySlot(partner).PingMs() : 0;
                const float ow = ping > 0 ? static_cast<float>(ping) * 0.5f : 0.0f;
                s.clkShift = 0.0f;
                if (ow >= 15.0f) {
                    s.t0Ms += ow;
                    s.clkShift = ow;
                }
            }
            s.playMs = s.t0Ms;
            s.startFrame = engine::frame::Count();
            s.shotI = 0;
            // the receiver starts advanced; the sender has no skip
            s.skipMs = static_cast<int>(net::anim::psync::SkipFrames()) * 1000 / 60;
            // smooth:noskip - a late START plays from frame 0 and the halves
            // absorb the lateness at up to x1.15; only the remainder is skipped
            // (t2r-smooth-noskip-off.txt = skip all of it). The ext also limits
            // this to ctxdown moves it can name; net/anim cannot read the row.
            {
                constexpr float kCatchMaxLagMs = 90.0f;   // PS_CATCH_MAXLAG_MS
                if ((s.role == 2 || s.role == 3) && s.skipMs > 1
                    && !engine::flag::Present("t2r-smooth-noskip-off.txt")) {
                    const float tot = static_cast<float>(s.skipMs);
                    s.catchMs = tot < kCatchMaxLagMs ? tot : kCatchMaxLagMs;
                    s.skipMs = static_cast<int>(tot - s.catchMs);
                    ++s.catchN;
                    // the clock keeps the shared time: it starts catch_ms earlier
                    s.t0Ms -= static_cast<double>(s.catchMs);
                }
            }
            s.startMs = static_cast<uint64_t>(s.t0Ms);
            s.chainShift = 0.0;
            // ext g_ps.start_loc / start_ok: each body before the start
            for (int k = 0; k < 2; ++k) {
                const uint64_t ent = k ? s.entVic : s.entAtt;
                s.startOk[k] = ent && engine::object::EntityWorld(static_cast<StringId64>(ent), s.startLoc[k]);
                if (!s.startOk[k]) s.startLoc[k][0] = s.startLoc[k][1] = s.startLoc[k][2] = 0.0f;
            }
        }

        void CopyShots(State& s, const uint16_t* shots, const uint8_t* aim, int nshot)
        {
            s.nshot = 0;
            s.shotI = 0;
            if (!shots || !aim)
                return;
            if (nshot < 0)
                nshot = 0;
            if (nshot > 6)
                nshot = 6;
            for (int i = 0; i < nshot; ++i) {
                s.shots[i] = shots[i];
                s.aim[i] = aim[i];
            }
            s.nshot = nshot;
        }

    }

    const State& Get()
    {
        return g_ps;
    }

    double Ms()
    {
        return engine::frame::NowMs();
    }

    bool Active()
    {
        return g_ps.role != 0;
    }

    uint32_t NextUidSeed() noexcept
    {
        return ++g_counter;
    }

    void SetKind(int kind) noexcept { g_ps.kind = kind; }
    void SetSegments(int nseg) noexcept { g_ps.nseg = nseg > 0 ? nseg : 0; }
    void SetVholdSeg(bool on) noexcept { g_ps.vholdSeg = on; }
    void SetVlag(float s) noexcept { g_ps.vlag = s > 0.0f ? s : 0.0f; }

    // ext psync_half_speed: set-animation-speed on one half's clip.
    void SetHalfSpeed(int half, float rate) noexcept
    {
        const uint64_t ent = half ? g_ps.entVic : g_ps.entAtt;
        const uint64_t sid = half ? g_ps.vicSid : g_ps.attSid;
        if (!ent || !sid)
            return;
        if (g_ps.rate[half] != rate) { g_ps.rate[half] = rate; ++g_ps.rateN[half]; }
        DC::Call<"set-animation-speed">(ent, sid,
            static_cast<uint64_t>(rate * 1000.0f), 0ull, 0ull, 0ull);
    }

    void SetSentMs(uint32_t ms) noexcept { g_ps.sentMs = ms; }
    void SetCurSeg(int seg) noexcept { g_ps.curSeg = seg >= 0 ? seg : 0; }
    void SetSegLen(int seg, float seconds) noexcept
    {
        if (seg >= 0 && seg < 8)
            g_ps.segLen[seg] = seconds > 0.0f ? seconds : 0.0f;
    }

    // The per-frame chain check: when the running segment has played its length,
    // hand the chain to the next one (the ext's segment end).

    // ext psync_tick's hold block, as one unit.
    float DriveWeight(float w) noexcept;   // the drive's curve (defined below)

    // ext psync_drive: ease our attacker body onto the half's placement for the
    // fade, at the drive's blend and curve, until its deadline.
    // ext: the current wall shift D(t) from the stored key profile (Catmull-Rom
    // over the 6 keys), while the profile is dynamic and the chain is one segment.
    // ext psync_phase: a half's clip phase (0..1), -1 when the layer is gone.
    // ext: slope grounding of a puppet half - the placement's y follows the floor
    // under the half's x / z (kicked now, read next frame), smoothed and clamped.



    // ext psync_att_out: the attacker half is fading out - tell the other screens
    // with two END copies carrying kPsEndAttOut.
    void AttOut()
    {
        if (g_ps.role != 1 || g_ps.outDone[0]) return;
        g_ps.outDone[0] = true;
        // the attacker half's clip is stopped over the fade
        if (g_ps.attSid)
            ANIMATION::STOP_ANIMATING(g_ps.entAtt, 2, 0.25f, g_ps.attSid, 0u);
        net::anim::psync::Wire w{};
        w.op = net::anim::psync::kOpEnd;
        w.ver = net::anim::psync::kVer;
        w.kind = static_cast<uint8_t>(g_ps.kind);
        w.att = static_cast<uint8_t>(std::max(0, g_ps.att));
        w.vic = static_cast<uint8_t>(std::max(0, g_ps.vic));
        w.pair = g_ps.pair;
        w.uid = g_ps.uid;
        w.flags = kPsEndAttOut;
        w.sentMs = static_cast<uint32_t>(Ms());
        net::anim::psync::SendEndCopies(w);
    }


    // Nothing through walls: the driven victim body moves on its clip with no
    // collider. An async static-world ray from where it was put last frame to
    // 0.35 m beyond the new target, 0.35 m above the ground: a hit holds the
    // body's x / z where it was (y and rotation follow the clip) until clear.

    // ext psync_pr_tick: the victim's power ragdoll - the engine's keyframed-
    // till-first-collision ragdoll takes the body near the kill moment.

    // "victim root:" every 250 ms of move time: the authored half spot (ap space)
    // vs where the body is, and how far apart they are.
    // ext psync_pup_probe: every layer of the victim puppet's anim control.




    void SetDrive(float blendS, bool easeOut) noexcept
    {
        g_ps.driveBl = blendS > 0.0f ? blendS : 0.0f;
        g_ps.driveEaseout = easeOut;
    }
    void SetAhold(float sec) noexcept { g_ps.ahold = sec > 0.0f ? sec : 0.0f; }
    void SetVRate(float rate) noexcept { g_ps.vrate = rate > 1.001f ? rate : 0.0f; }
    void SetSegSpd(int seg, float spd) noexcept
    {
        if (seg >= 0 && seg < 8)
            g_ps.segSpd[seg] = spd > 0.0f ? spd : 1.0f;
    }

    void SetAp(const float ap7[7]) noexcept
    {
        if (!ap7) return;
        for (int i = 0; i < 7; ++i) g_ps.ap[i] = ap7[i];
        g_ps.apOk = true;
    }

    void SetDurS(float seconds) noexcept { g_ps.durS = seconds > 0.0f ? seconds : 0.0f; }
    void SetPairId(uint8_t id) noexcept { g_ps.pair = id; }
    void SetAcked() noexcept { g_ps.acked = true; }

    void SetVicThroat(bool on) noexcept { g_ps.vicThroat = on; }

    void NoteErr(int half, float err, double tMs, bool dead) noexcept
    {
        if (half < 0 || half > 1 || !(err >= 0.0f))
            return;
        constexpr double kPsBlendMs = 300.0;   // the blend-in window
        if (tMs < kPsBlendMs) {                 // during the blend-in
            if (err > g_ps.maxErrBl[half]) g_ps.maxErrBl[half] = err;
            return;
        }
        if (dead && err > g_ps.maxErrDead[half]) g_ps.maxErrDead[half] = err;
        ++g_ps.nErr[half];
        g_ps.sumErr[half] += err;
        if (err > g_ps.maxErr[half]) g_ps.maxErr[half] = err;
    }
    void SetChar(int half, uintptr_t proc) noexcept
    {
        if (half == 0) { g_ps.cAtt = proc; g_ps.cAttOk = proc != 0; }
        else if (half == 1) { g_ps.cVic = proc; g_ps.cVicOk = proc != 0; }
    }

    void SetShiftProfile(bool dyn, float tend, const float S[6][2]) noexcept
    {
        g_ps.wshOk = true;
        g_ps.wshDyn = static_cast<uint8_t>(dyn ? 1 : 0);
        g_ps.wtend = tend;
        for (int k = 0; k < 6; ++k)
            for (int c = 0; c < 2; ++c)
                g_ps.wS[k][c] = S[k][c];
    }
    void SetPull(float seconds) noexcept { g_ps.pullS = seconds > 0.0f ? seconds : 0.0f; }

    void NotePut(bool ok, uint64_t nowMs, uint32_t nJumps, int half) noexcept
    {
        ++g_ps.put;
        if (ok) {
            ++g_ps.putOk;
            g_ps.lastPutOk = true;
            g_ps.lastPutMs = nowMs;
        }
        if (half >= 0 && half < 2)
            g_ps.jumps[half] = nJumps;
    }

    void SetSegCut(int seg, float seconds) noexcept
    {
        if (seg >= 0 && seg < 8)
            g_ps.segCut[seg] = seconds > 0.0f ? seconds : 0.0f;
    }

    void ApplySegSpeed() noexcept
    {
        g_ps.speed = g_ps.nseg > 0 ? g_ps.segSpd[0] : 1.0f;
        if (g_ps.speed > 1.001f) {
            g_ps.attDur /= g_ps.speed;
            g_ps.vicDur /= g_ps.speed;
        }
    }

    // ext: the start glide eases the attacker body onto its half spot over the
    // pull, at the drive's own curve. Opt-in (t2r-paired-drive.txt) until the
    // timeline's placement is handed over.
    void ArmStartDrive() noexcept
    {
        if (!g_ps.placeOk[0] || !(g_ps.pullS > 0.0f))
            return;
        g_ps.driveBl = g_ps.pullS;
        g_ps.driveT0 = static_cast<uint64_t>(g_ps.t0Ms);
        g_ps.attDriveUntil = g_ps.driveT0 + static_cast<uint64_t>(g_ps.pullS * 1000.0f);
    }

    void SetPlace(int half, const float loc8[8]) noexcept
    {
        if (half < 0 || half > 1 || !loc8)
            return;
        for (int i = 0; i < 8; ++i) g_ps.place[half][i] = loc8[i];
        g_ps.placeOk[half] = true;
    }

    void NoteStartAudit(int half, float yawDeg) noexcept
    {
        if (half < 0 || half > 1)
            return;
        g_ps.halfYaw[half] = yawDeg;
        g_ps.halfYawOk[half] = true;
    }
    void SetAttLast(const float loc8[8]) noexcept
    {
        if (!loc8) { g_ps.attLastOk = false; return; }
        for (int i = 0; i < 8; ++i) g_ps.attLast[i] = loc8[i];
        g_ps.attLastOk = true;
    }
    void NoteAholdArmed() noexcept { g_ps.aholdOn = g_ps.ahold > 0.0f; }
    void SetSegClip(int seg, uint64_t attSid, uint64_t vicSid) noexcept
    {
        if (seg < 0 || seg >= 8)
            return;
        g_ps.segAtt[seg] = attSid;
        g_ps.segVic[seg] = vicSid;
    }
    void SetIRate(float r) noexcept { g_ps.irate = r; }
    void SetILate(float ms) noexcept { g_ps.ilate = ms; }

    void SetHsRate(float rate) noexcept
    {
        g_ps.hsRate = rate;
    }

    // ext psync drive weight: the quadratic ease-out or the smoothstep of w.
    float DriveWeight(float w) noexcept
    {
        w = engine::math::Clamp(w, 0.0f, 1.0f);
        return g_ps.driveEaseout ? 1.0f - (1.0f - w) * (1.0f - w)
                                : engine::math::SmoothStep(w);
    }

    void StartHalves() noexcept
    {
        if (const float* ap7 = net::anim::psync::Ap())
            SetAp(ap7);
        // ext vic_own_lethal
        g_ps.vicOwnLethal = g_ps.entVic == SID("player")
            && (g_ps.flags & kFLethal)
            && (g_ps.kind == kGunExec || g_ps.kind == kMeleeExec);
        g_ps.rootBucket = -1;
        if (!g_ps.role || !(g_ps.attDur > 0.0f) || !(g_ps.vicDur > 0.0f))
            return;
        const float skipS = static_cast<float>(g_ps.skipMs) / 1000.0f;
        float phA = skipS / g_ps.attDur;
        float phV = std::fmax(0.0f, skipS - g_ps.vlag) / g_ps.vicDur;
        if (phA > 0.95f) phA = 0.95f;
        if (phV > 0.95f) phV = 0.95f;
        {
            // the apReference frames the halves start on (ext bf_att / bf_vic)
            float a8[8], c[8], w8[8];
            engine::anim::ApToLoc8(g_ps.ap, a8);
            if (g_ps.attSid && engine::anim::PsyncExpected(g_ps.entAtt, g_ps.attSid, phA, c)) {
                engine::anim::PsCompose(a8, c, w8);
                engine::types::BfMakeUnbound(g_ps.bfAtt, w8);
                g_ps.bfAttOk = true;
            }
            if (g_ps.vicSid && engine::anim::PsyncExpected(g_ps.entVic, g_ps.vicSid, phV, c)) {
                engine::anim::PsCompose(a8, c, w8);
                engine::types::BfMakeUnbound(g_ps.bfVic, w8);
                g_ps.bfVicOk = true;
            }
        }
        if (g_ps.attSid)
            g_ps.rAtt = engine::anim::AnimateFromSid(static_cast<StringId64>(g_ps.entAtt),
                static_cast<StringId64>(g_ps.attSid), kHalfStartBlend, phA);
        if (g_ps.vicSid && !g_ps.vicThroat)
            g_ps.rVic = g_ps.vdefer ? 1
                : engine::anim::AnimateFromSid(static_cast<StringId64>(g_ps.entVic),
                      static_cast<StringId64>(g_ps.vicSid), kHalfStartBlend, phV);
        // the ext's holds
        if (g_ps.vdefer) {
            g_ps.vlagHold = true;
        } else if (g_ps.vholdSeg && g_ps.rVic && g_ps.rVic != ~uint64_t{ 0 }) {
            SetHalfSpeed(1, 0.0f);     // held on its first frame through segment 1
            g_ps.vlagHold = true;
        } else if (g_ps.vlag > 0.0f && skipS < g_ps.vlag
                   && g_ps.rVic && g_ps.rVic != ~uint64_t{ 0 }) {
            SetHalfSpeed(1, g_ps.hsRate);   // both halves slowed to the impact frame
            g_ps.vlagHold = true;
        }
    }

    void SetHalfSids(uint64_t attSid, uint64_t vicSid) noexcept
    {
        g_ps.attSid = attSid;
        g_ps.vicSid = vicSid;
    }

    void ComputeVictimHold() noexcept
    {
        // ext vdefer: a held segment defers the victim half to the chain switch.
        // (t2r-dc-vic-snap.txt = the old start + freeze.)
        g_ps.vdefer = g_ps.vholdSeg && !engine::flag::Present("t2r-dc-vic-snap.txt");
        // ext vlag_hold: deferred, or held through segment 1 / a positive lag.
        // The lag branch also needs skip_ms and the animate answer, which the
        // start interior owns - so only the first two are decided here.
        g_ps.vlagHold = g_ps.vdefer || (g_ps.vholdSeg && g_ps.vlag > 0.0f);
    }

    void BeginAttacker(int attSlot, int vicSlot, uint64_t vicSid, uint64_t weapon, uint64_t move, float killS)
    {
        g_ps = State{};
        g_ps.role = 1;
        g_ps.kind = kMeleeExec;
        g_ps.uid = ++g_counter;
        g_ps.att = attSlot;             // our own slot (ext g_ps.att)
        g_ps.vic = vicSlot;
        g_ps.entAtt = SID("player");
        g_ps.entVic = vicSid;
        g_ps.flags = kFLethal;          // the mod's execution kills the victim
        g_ps.weapon = weapon;
        g_ps.move = move;
        g_ps.killS = killS;
        StampStart(g_ps);
    }

    void BeginRevive(int attSlot, int vicSlot, uint64_t vicSid, uint64_t move, float killS)
    {
        g_ps = State{};
        g_ps.role = 1;
        g_ps.kind = kRevive;
        g_ps.uid = ++g_counter;
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;
        g_ps.entAtt = SID("player");
        g_ps.entVic = vicSid;
        g_ps.flags = 0;                 // revive is not lethal
        g_ps.move = move;
        g_ps.killS = killS;
        StampStart(g_ps);
    }

    void BeginVictim(int attSlot, int vicSlot, uint64_t attSid, uint64_t move, float killS)
    {
        g_ps = State{};
        g_ps.role = 2;
        g_ps.kind = kMeleeExec;
        g_ps.uid = ++g_counter;
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;             // our own slot (ext g_ps.vic)
        g_ps.entAtt = attSid;
        g_ps.entVic = SID("player");
        g_ps.flags = kFLethal;          // we are being executed: the attacker's half kills us
        g_ps.weapon = 0;                // not carried on the sync event
        g_ps.move = move;
        g_ps.killS = killS;
        StampStart(g_ps);
    }

    void BeginPulloutAttacker(int attSlot, int vicSlot, uint64_t vicSid,
                              uint64_t uid, uint64_t move)
    {
        g_ps = State{};
        g_ps.role = 1;
        g_ps.kind = kCtxdown;
        g_ps.uid = static_cast<uint32_t>(uid ? uid : ++g_counter);
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;
        g_ps.entAtt = SID("player");
        g_ps.entVic = vicSid;
        g_ps.flags = 0;                 // the counter, not a lethal execution
        g_ps.move = move;
        StampStart(g_ps);
    }

    void BeginPulloutVictim(int attSlot, int vicSlot, uint64_t attSid,
                            uint64_t uid, uint64_t move)
    {
        g_ps = State{};
        g_ps.role = 2;
        g_ps.kind = kCtxdown;
        g_ps.uid = static_cast<uint32_t>(uid ? uid : ++g_counter);
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;
        g_ps.entAtt = attSid;
        g_ps.entVic = SID("player");
        g_ps.flags = 0;
        g_ps.move = move;
        StampStart(g_ps);
    }

    void BeginCtxdown(int attSlot, int vicSlot, uint64_t vicSid, uint64_t move, float killS)
    {
        BeginAttacker(attSlot, vicSlot, vicSid, 0, move, killS);
        g_ps.kind = kCtxdown;
    }

    void BeginBodyShieldAttacker(int attSlot, int vicSlot, uint64_t vicSid,
                                 uint32_t uid, uint64_t move)
    {
        g_ps = State{};
        g_ps.role = 1;
        g_ps.kind = kBodyShield;
        g_ps.uid = uid ? uid : ++g_counter;
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;
        g_ps.entAtt = SID("player");
        g_ps.entVic = vicSid;
        g_ps.flags = 0;
        g_ps.move = move;
        StampStart(g_ps);
    }

    void BeginBodyShieldVictim(int attSlot, int vicSlot, uint64_t attSid,
                               uint32_t uid, uint64_t move)
    {
        g_ps = State{};
        g_ps.role = 2;
        g_ps.kind = kBodyShield;
        g_ps.uid = uid ? uid : ++g_counter;
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;
        g_ps.entAtt = attSid;
        g_ps.entVic = SID("player");
        g_ps.flags = 0;
        g_ps.move = move;
        StampStart(g_ps);
    }

    void BeginGunExec(int attSlot, int vicSlot, uint64_t vicSid, uint64_t weapon,
                      uint64_t move, float killS,
                      const uint16_t* shots, const uint8_t* aim, int nshot)
    {
        BeginAttacker(attSlot, vicSlot, vicSid, weapon, move, killS);
        g_ps.kind = kGunExec;
        CopyShots(g_ps, shots, aim, nshot);
    }

    void BeginGunExecVictim(int attSlot, int vicSlot, uint64_t attSid, uint64_t move,
                            float killS,
                            const uint16_t* shots, const uint8_t* aim, int nshot)
    {
        BeginVictim(attSlot, vicSlot, attSid, move, killS);
        g_ps.kind = kGunExec;
        CopyShots(g_ps, shots, aim, nshot);
    }

    void SetDurations(float attDur, float vicDur) noexcept
    {
        g_ps.attDur = attDur > 0.0f ? attDur : 0.0f;
        g_ps.vicDur = vicDur > 0.0f ? vicDur : 0.0f;
    }

    void SetShotSchedule(const uint16_t* shots, const uint8_t* aim, int nshot)
    {
        CopyShots(g_ps, shots, aim, nshot);
    }

    int NextShot()
    {
        if (g_ps.role == 0 || g_ps.nshot <= 0)
            return -1;
        if (g_ps.shotI < 0)
            g_ps.shotI = 0;
        for (int i = g_ps.shotI; i < g_ps.nshot && i < 6; ++i) {
            if (g_ps.shots[i] & 0x8000)
                continue;
            g_ps.shotI = i + 1;
            return i;
        }
        g_ps.shotI = g_ps.nshot;
        return -1;
    }

    void End(bool aborted)
    {
        if (aborted && g_abortFn)
            g_abortFn(g_ps.att, g_ps.vic);
        g_ps.lastEndMs = Ms();
        g_ps.lastEndVicEnt = g_ps.entVic;
        g_ps.ended = true;
        g_ps.role = 0;
        g_ps.kind = 0;
        g_ps.att = -1;
        g_ps.vic = -1;
        g_ps.entAtt = 0;
        g_ps.entVic = 0;
        g_ps.flags = 0;
        g_ps.weapon = 0;
        g_ps.move = 0;
        g_ps.killS = 0.0f;
        g_ps.t0Ms = 0.0;
        g_ps.startFrame = 0;
        g_ps.attDur = 0.0f;
        g_ps.vicDur = 0.0f;
        g_ps.nshot = 0;
        g_ps.shotI = 0;
        for (int i = 0; i < 6; ++i) {
            g_ps.shots[i] = 0;
            g_ps.aim[i] = 0;
        }
        // uid is kept: a consumer dedupes on it and a cleared uid must not re-fire the same
        // move. The next Begin* bumps it.
    }

    void SetAbortHandler(AbortFn fn)
    {
        g_abortFn = fn;
    }

    void Reset()
    {
        g_ps = State{};
        g_counter = 0;
    }

    namespace { uint64_t g_pupTakeMs[kMaxNetPlayers]{}; uint32_t g_pupTakeMsCur=0; }

    bool HandoffYawOld() {
        return engine::flag::Present("t2r-handoff-yaw-old.txt");
    }
    void KeepShownFacing(const float l0[8], float tgt[8]) {
        if(!l0||!tgt||HandoffYawOld())
            return;
        std::memcpy(tgt + 4, l0 + 4, 4 * sizeof(float));
    }
    void NotePupTake(int slot) {
        if (slot < 0 || slot >= kMaxNetPlayers) return;
        g_pupTakeMs[slot] = engine::frame::Ms();
    }
    uint64_t PupTakeMs(int slot) {
        return slot >= 0 && slot < kMaxNetPlayers ? g_pupTakeMs[slot] : 0;
    }
    void OnAttOut(uint32_t uid,uint32_t from) {
        net::anim::psync::OnAttOut(uid,from);
    }
    void AttOut(double) { AttOut(); }   // `psync_att_out`: the pair owns the half's blend-out

}
