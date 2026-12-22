// paired-drive.cpp - the pair's per-frame drive: the chain's segment advance,
// the hold loop, the placement drive and its probes, and the wall guard.
//
// Part of the paired port (tools/ext/paired.c). Split from paired.cpp; the
// shared state is in paired.hpp / paired-internal.hpp.

#include "engine/core/math.hpp"
#include "paired.hpp"
#include "net/anim/paired-internal.hpp"
#include "engine/types/anim-layer.hpp"
#include "engine/core/vtable.hpp"
#include "engine/types/process.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/world/raycast.hpp"
#include "net/match/player/net-player.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/config/flag.hpp"
#include "net/match/player/net-player.hpp"
#include "net/protocol/features/psync.hpp"
#include <cstring>
#include <windows.h>

namespace net::anim::paired {

    void TickSegment() noexcept
    {
        if (!g_ps.role || g_ps.curSeg + 1 >= g_ps.nseg)
            return;
        // seg_cut > 0 is where the chain switches regardless of the halves
        const float cutS = g_ps.segCut[g_ps.curSeg];
        const float segS = cutS > 0.0f ? cutS : g_ps.segLen[g_ps.curSeg];
        if (!(segS > 0.0f) || !g_ps.playMs)
            return;
        if ((Ms() - g_ps.playMs) / 1000.0 >= static_cast<double>(segS))
            SegNext();
    }

    void GroundTick(int k, float t8[8], bool own) noexcept
    {
        if (own || !engine::anim::PsLocOk(t8) || !g_ps.apOk
            || engine::flag::Present("t2r-no-ground.txt")
            || engine::flag::Present("t2r-no-ground-rays.txt"))
            return;
        const float* ap = g_ps.ap;
        float dtg = g_ps.tickDt > 0.0f ? g_ps.tickDt / 1000.0f : 1.0f / 60.0f;
        if (dtg > 0.1f) dtg = 0.1f;
        if (g_ps.grJob[k][0]) {
            float rt = engine::raycast::RayT(g_ps.grJob[k][0]);
            float rt2 = g_ps.grJob[k][1] ? engine::raycast::RayT(g_ps.grJob[k][1]) : -1.0f;
            float rt3 = g_ps.grJob[k][2] ? engine::raycast::RayT(g_ps.grJob[k][2]) : -1.0f;
            g_ps.grJob[k][0] = g_ps.grJob[k][1] = g_ps.grJob[k][2] = 0;
            // a hit at t = 0 started inside a collider, not on a floor
            if (rt  >= 0.0f && rt  < 0.01f) rt  = -1.0f;
            if (rt2 >= 0.0f && rt2 < 0.01f) rt2 = -1.0f;
            if (rt3 >= 0.0f && rt3 < 0.01f) rt3 = -1.0f;
            // the lowest floor of the three wins
            if (rt2 >= 0.0f && rt2 <= 1.0f && (rt < 0.0f || rt > 1.0f || rt2 > rt)) rt = rt2;
            if (rt3 >= 0.0f && rt3 <= 1.0f && (rt < 0.0f || rt > 1.0f || rt3 > rt)) rt = rt3;
            if (rt >= 0.0f && rt <= 1.0f) {
                const float dh = ::engine::math::Len2(g_ps.grA[k][0] - ap[0], g_ps.grA[k][2] - ap[2]);
                const float rise = g_ps.grA[k][1] - rt * 2.0f - ap[1], lim = 0.6f * dh + 0.15f;
                const float wantc = g_ps.grA[k][1] - rt * 2.0f - ap[1];
                const bool cont = !engine::flag::Present("t2r-no-ground-cont.txt")
                    && g_ps.grOk[k] && ::engine::math::Abs(wantc - g_ps.grDy[k]) <= 0.30f;
                if (!cont && ::engine::math::Abs(rise) > lim) {
                    if (g_ps.grRej++ < 12)
                        TO1_LOG("psync ground: u%08x %s half floor %.2f under %.2f %.2f vs the ap's %.2f: y %+.2f REJECTED (%.2f m from the ap, walkable <= %.2f) - kept %+.2f\n",
                            g_ps.uid, k ? "victim" : "attacker", g_ps.grA[k][1] - rt * 2.0f,
                            g_ps.grA[k][0], g_ps.grA[k][2], ap[1], rise, dh, lim, g_ps.grDy[k]);
                    rt = -1.0f;
                }
            }
            if (rt >= 0.0f && rt <= 1.0f) {
                float want = ::engine::math::Clamp(g_ps.grA[k][1] - rt * 2.0f - ap[1], -0.8f, 0.8f);
                if (!g_ps.grOk[k]) g_ps.grDy[k] = want;   // first reading: no ramp-in
                g_ps.grDy[k] += (want - g_ps.grDy[k]) * (1.0f - std::exp(-dtg / 0.08f));
                g_ps.grOk[k] = true;
                if (::engine::math::Abs(want) > 0.08f && g_ps.grN++ < 24)
                    TO1_LOG("psync ground: u%08x %s half floor %.2f under %.2f %.2f vs the ap's %.2f: y %+.2f (applied %+.2f)\n",
                        g_ps.uid, k ? "victim" : "attacker", g_ps.grA[k][1] - rt * 2.0f,
                        g_ps.grA[k][0], g_ps.grA[k][2], ap[1], want, g_ps.grDy[k]);
            }
        }
        const Vector3 ga{ t8[0], t8[1] + 0.6f, t8[2] };
        const Vector3 gb{ t8[0], t8[1] - 1.4f, t8[2] };
        const uint64_t ent = k ? g_ps.entVic : g_ps.entAtt;
        const uint64_t other = k ? g_ps.entAtt : g_ps.entVic;
        g_ps.grJob[k][0] = engine::raycast::KickWorldRay(ga, gb, engine::raycast::kMaskStaticWorld, ent);
        g_ps.grJob[k][1] = other && other != ent
            ? engine::raycast::KickWorldRay(ga, gb, engine::raycast::kMaskStaticWorld, other) : 0;
        g_ps.grJob[k][2] = engine::raycast::KickWorldRay(ga, gb, engine::raycast::kMaskShot, ent);
        g_ps.grA[k][0] = ga.x; g_ps.grA[k][1] = ga.y; g_ps.grA[k][2] = ga.z;
        t8[1] += g_ps.grDy[k];
    }

    void ShiftTick() noexcept
    {
        if (!g_ps.wshOk || !g_ps.wshDyn || g_ps.wtend < 0.05f || g_ps.nseg > 1 || !g_ps.t0Ms)
            return;
        float u = static_cast<float>((Ms() - g_ps.t0Ms) / 1000.0 / static_cast<double>(g_ps.wtend));
        u = ::engine::math::Clamp(u, 0.0f, 1.0f);
        const float x = u * 5.0f;                       // kPwsNk - 1
        int i = static_cast<int>(x);
        if (i > 4) i = 4;
        const float f = x - static_cast<float>(i);
        for (int c = 0; c < 2; ++c) {
            const float p0 = g_ps.wS[i > 0 ? i - 1 : 0][c];
            const float p1 = g_ps.wS[i][c];
            const float p2 = g_ps.wS[i + 1][c];
            const float p3 = g_ps.wS[i + 2 < 6 ? i + 2 : 5][c];
            const float v = ::engine::math::CatmullRom(p0, p1, p2, p3, f);
            g_ps.wD[c] = v - g_ps.wS[0][c];
        }
    }

    void DriveTick() noexcept
    {
        if (!g_ps.attDriveUntil || !g_ps.placeOk[0] || !(g_ps.driveBl > 0.0f))
            return;
        const uint64_t now = static_cast<uint64_t>(Ms());
        if (now >= g_ps.attDriveUntil) {
            g_ps.attDriveUntil = 0;
            g_ps.ownDrv = false;
            g_ps.drvOk[0] = false;
            return;
        }
        float me8[8];
        if (!engine::object::EntityWorld(SID("player"), me8))
            return;
        const float u = g_ps.driveT0 && now > g_ps.driveT0
            ? static_cast<float>(now - g_ps.driveT0) / (g_ps.driveBl * 1000.0f) : 0.0f;
        const float w = DriveWeight(u);
        float out[8];
        // the target is the half's spot plus the current wall shift
        const float* base = g_ps.liveOk[0] ? g_ps.livePos[0] : g_ps.place[0];
        const float tgt[3] = {
            base[0] + (g_ps.wshOk ? g_ps.wD[0] : 0.0f),
            base[1],
            base[2] + (g_ps.wshOk ? g_ps.wD[1] : 0.0f),
        };
        const float rawD = ::engine::math::HDistance(me8, tgt);
        // a large placement jump is absorbed and decays (~PS_JUMP_TAU)
        constexpr float kJumpTau = 0.14f;                  // PS_JUMP_TAU
        const float dtS = static_cast<float>(g_ps.tickDt) / 1000.0f;
        if (g_ps.drvOk[0]) {
            const float* pv = g_ps.drvRaw[0];
            const float dv3[3] = { tgt[0] - pv[0], tgt[1] - pv[1], tgt[2] - pv[2] };
            const float d3 = ::engine::math::Length(dv3);
            float pc[4], dq[4];
            ::engine::math::QConj(pv + 4, pc);
            ::engine::math::QMul(pv + 4, pc, dq);   // (the same composed rotation)
            ::engine::math::QNormalize(dq);
            const float ang = ::engine::math::QuatAngle(dq) * ::engine::math::kRadToDeg;
            if (d3 > 0.06f + 5.0f * dtS || ang > 10.0f + 360.0f * dtS) {
                for (int i = 0; i < 3; ++i) g_ps.offP[0][i] += pv[i] - tgt[i];
                float nq[4];
                ::engine::math::QMul(g_ps.offQ[0], dq, nq);
                ::engine::math::QNormalize(nq);
                for (int i = 0; i < 4; ++i) g_ps.offQ[0][i] = nq[i];
                if (g_ps.jumps[0]++ < 12)
                    TO1_LOG("psync: u%08x drive slot 0 attacker half - placement jumped %.2f m / %.0f deg in one frame - absorbed, decays over ~%.2f s\n",
                        g_ps.uid, static_cast<double>(d3), static_cast<double>(ang), static_cast<double>(kJumpTau * 3.0f));
            }
            const float f = std::exp(-dtS / kJumpTau);
            for (int i = 0; i < 3; ++i) g_ps.offP[0][i] *= f;
            float rv[3];
            ::engine::math::QuatToRotVec(g_ps.offQ[0], rv);
            for (int i = 0; i < 3; ++i) rv[i] *= f;
            ::engine::math::RotVecToQuat(rv, g_ps.offQ[0]);
        } else {
            g_ps.offP[0][0] = g_ps.offP[0][1] = g_ps.offP[0][2] = 0.0f;
            g_ps.offQ[0][0] = g_ps.offQ[0][1] = g_ps.offQ[0][2] = 0.0f;
            g_ps.offQ[0][3] = 1.0f;
        }
        for (int i = 0; i < 8; ++i)
            g_ps.drvRaw[0][i] = i < 3 ? tgt[i] : (i == 3 ? 1.0f : g_ps.place[0][i]);
        g_ps.drvOk[0] = w > 0.0f && rawD > 1e-3f;
        g_ps.ownDrv = true;
        ++g_ps.ownDrvN;
        // the absorbed discontinuity stays on top of the target
        const float etgt[3] = {
            tgt[0] + g_ps.offP[0][0], tgt[1] + g_ps.offP[0][1], tgt[2] + g_ps.offP[0][2],
        };
        for (int i = 0; i < 3; ++i)
            out[i] = me8[i] + (etgt[i] - me8[i]) * w;
        out[3] = 1.0f;
        float qtgt[4];
        ::engine::math::QMul(g_ps.offQ[0], g_ps.place[0] + 4, qtgt);
        ::engine::math::QNormalize(qtgt);
        ::engine::math::QSlerp(me8 + 4, qtgt, w, out + 4);
        ::engine::math::QNormalize(out + 4);
        engine::object::SetLocator(SID("player"), out, out + 4);
    }

    void WallGuard(float t8[8], bool armed) noexcept
    {
        if (!armed || !g_ps.lastPutOk) {
            g_ps.wall.hold = false;
            if (g_ps.wall.job) { (void)engine::raycast::RayT(g_ps.wall.job); g_ps.wall.job = 0; }
            return;
        }
        static float wa[3], wb[3];       // the pending ray's ends
        if (g_ps.wall.job) {
            float rt = engine::raycast::RayT(g_ps.wall.job);
            g_ps.wall.job = 0;
            if (rt >= 0.0f && rt < 0.95f) {   // a hit on the attacker's capsule is no wall
                float hp[3];
                for (int i = 0; i < 3; ++i) hp[i] = wa[i] + (wb[i] - wa[i]) * rt;
                const Transform at = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(g_ps.entAtt));
                const float dx = hp[0] - at.Position.x, dz = hp[2] - at.Position.z;
                if (dx * dx + dz * dz < 0.5f * 0.5f) rt = 1.0f;
            }
            if (rt >= 0.0f && rt < 0.95f) {
                if (!g_ps.wall.hold) {
                    g_ps.wall.hold = true;
                    for (int i = 0; i < 3; ++i) g_ps.wall.pos[i] = g_ps.attLast[i];
                    ++g_ps.wall.hits;
                }
            } else if (rt >= 0.95f && g_ps.wall.hold) {
                g_ps.wall.hold = false;
            }
        }
        const float* from = g_ps.wall.hold ? g_ps.wall.pos : g_ps.attLast;
        const float dx = t8[0] - from[0], dz = t8[2] - from[2];
        const float d = ::engine::math::Len2(dx, dz);
        if (d > 0.005f && d < 4.0f) {
            const Vector3 a{ from[0], from[1] + 0.35f, from[2] };
            const Vector3 b{ t8[0] + dx / d * 0.35f, t8[1] + 0.35f, t8[2] + dz / d * 0.35f };
            g_ps.wall.job = engine::raycast::KickWorldRay(
                a, b, engine::raycast::kMaskStaticWorld, SID("player"));
            wa[0] = a.x; wa[1] = a.y; wa[2] = a.z;
            wb[0] = b.x; wb[1] = b.y; wb[2] = b.z;
        }
        if (g_ps.wall.hold) { t8[0] = from[0]; t8[2] = from[2]; }
    }

    void TickHold() noexcept
    {
        if (!g_ps.role)
            return;
        // a body that changed (disconnect / respawn) ends the move here (ext)
        for (int k = 0; k < 2; ++k) {
            const int slot = k ? g_ps.vic : g_ps.att;
            const uint64_t ent = k ? g_ps.entVic : g_ps.entAtt;
            if (slot < 0 || slot >= static_cast<int>(kMaxNetPlayers) || !ent
                || ent == SID("player"))
                continue;
            if (::NetPlayers::BySlot(slot).npcSid != ent) {
                net::anim::psync::Abort("the body changed", false, net::anim::psync::kAbGone);
                return;
            }
        }
        const uint64_t now = static_cast<uint64_t>(Ms());
        const double t = g_ps.t0Ms > 0.0 ? (Ms() - g_ps.t0Ms) / 1000.0 : 0.0;
        // ext psync_tick: the rates are re-applied for a few frames (a speed set
        // on the frame a layer is created does not stick).
        g_ps.tickDt = g_ps.prevTick > 0 ? static_cast<float>(now - g_ps.prevTick) : 0.0f;
        if (g_ps.tickDt > 100.0f)
            g_ps.tickDt = 100.0f;
        // ext psync_rate: the absorbed lateness plays at up to 1 + PS_CATCH_RATE
        if (g_ps.catchMs > 0.0f) {
            constexpr float kCatchRate = 1.15f;   // 1 + PS_CATCH_RATE
            SetHalfSpeed(0, kCatchRate);
            SetHalfSpeed(1, kCatchRate);
            if (t >= static_cast<double>(g_ps.catchMs))
                g_ps.catchMs = 0.0f;               // the lateness is absorbed
        }
        if (g_ps.irate > 1.0f && g_ps.curSeg == 0 && g_ps.irateN < 8) {
            SetHalfSpeed(0, g_ps.irate);
            ++g_ps.irateN;
        }
        if (g_ps.vrate > 1.001f && g_ps.vrateN < 8 && g_ps.rVic && g_ps.rVic != ~uint64_t{ 0 }) {
            SetHalfSpeed(1, g_ps.vrate);
            ++g_ps.vrateN;
        }
        g_ps.prevTick = now;
        // slope grounding of both halves, on their live composed spots
        if (g_ps.apOk) for (int k = 0; k < 2; ++k) {
            const uint64_t ent = k ? g_ps.entVic : g_ps.entAtt;
            const uint64_t sid = k ? g_ps.vicSid : g_ps.attSid;
            const float ph = HalfPhase(k);
            if (!ent || !sid || ph < 0.0f) continue;
            float a8[8], c[8], wq[8];
            engine::anim::ApToLoc8(g_ps.ap, a8);
            if (!engine::anim::PsyncExpected(ent, sid, ph, c)) continue;
            engine::anim::PsCompose(a8, c, wq);
            GroundTick(k, wq, ent == SID("player"));
            if (k == 1) WallGuard(wq, true);   // the driven victim body never crosses a wall
            if (k == 1) VicRootLog((Ms() - g_ps.t0Ms), ph);
            for (int i = 0; i < 8; ++i) g_ps.livePos[k][i] = wq[i];
            g_ps.liveOk[k] = true;
        }
        {
            const bool kp = net::anim::psync::KeepVictim();
            if (kp && !g_ps.vicKeep) ++g_ps.keepN;   // ext keep_n
            g_ps.vicKeep = kp;
        }
        DriveTick();
        PowerRagdollTick();
        ShiftTick();
        // the chain switch releases a held victim half
        if (g_ps.vlagHold && g_ps.vholdSeg && g_ps.curSeg > 0)
            g_ps.vlagHold = false;
        // the attacker's hit-stop
        if (g_ps.aholdOn && t >= static_cast<double>(g_ps.ahold)) {
            g_ps.aholdOn = false;
            SetHalfSpeed(0, 1.0f);
        } else if (g_ps.aholdOn && g_ps.hsRate > 0.0f) {
            SetHalfSpeed(0, g_ps.hsRate);   // slowed, not frozen
        } else if (g_ps.aholdOn && HalfPhase(0) > 0.0005f) {
            // held on its first frame (re-pinned, like the held victim half)
            if (g_ps.attSid) ANIMATION::SET_PHASE(g_ps.entAtt, 2, 0.0f, g_ps.attSid);
            SetHalfSpeed(0, 0.0f);
        }
        // each half's phase by the shared move time, and whether its layer is gone
        for (int k = 0; k < 2; ++k) {
            const float durS = k ? g_ps.vicDur : g_ps.attDur;
            g_ps.mt[k] = durS > 0.0f ? static_cast<float>(t) / (durS * 1000.0f) : 0.0f;
            const float ph = HalfPhase(k);
            if (ph <= 0.0f && t > 250.0 && g_ps.mt[k] > 0.1f) {
                g_ps.lost[k] = 1;
                ++g_ps.lostN[k];
            } else {
                g_ps.lost[k] = 0;
            }
        }
        // the attacker half blends out over its last PS_OUT s (not mid-chain)
        {
            constexpr float kPsOut = 0.25f;              // PS_OUT
            constexpr float kDriveMaxM = 0.30f;          // PS_OUT_DRIVE_MAX_M
            if (g_ps.attDur > 2.0f * kPsOut
                && t >= static_cast<double>(g_ps.attDur) - static_cast<double>(kPsOut)
                && !(g_ps.nseg > 1 && g_ps.curSeg < g_ps.nseg - 1)
                && !g_ps.outDone[0]) {
                AttOut();   // marks out_done and stops the half
                // the fade's drive pulls the body onto the half's placement, unless
                // the body was never on that clip
                bool driveOk = true;
                float me8[8];
                if (g_ps.placeOk[0] && engine::object::EntityWorld(SID("player"), me8)
                    && ::engine::math::HDistance(me8, g_ps.place[0]) > kDriveMaxM)
                    driveOk = false;
                g_ps.attDriveUntil = driveOk
                    ? static_cast<uint64_t>(Ms()) + 250u + 120u : 0u;
                g_ps.driveBl = kPsOut;                 // the fade's length is the drive's blend
                g_ps.driveT0 = static_cast<uint64_t>(Ms());
            }
        }
        // the victim half stops over its last PS_OUT s (the ext's psync_stop)
        {
            constexpr float kPsOut = 0.25f;
            constexpr std::uint64_t kAnimLayer = 2;
            if (!g_ps.outDone[1] && g_ps.vicDur > 2.0f * kPsOut && g_ps.vicSid
                && t >= static_cast<double>(g_ps.vicDur) - static_cast<double>(kPsOut)) {
                g_ps.outDone[1] = true;
                ANIMATION::STOP_ANIMATING(g_ps.entVic, kAnimLayer, kPsOut, g_ps.vicSid, 0u);
            }
        }
        // the victim half
        if (g_ps.vlagHold && !g_ps.vholdSeg && t >= static_cast<double>(g_ps.vlag)) {
            g_ps.vlagHold = false;
            SetHalfSpeed(1, 1.0f);
        } else if (g_ps.vlagHold && g_ps.hsRate > 0.0f && !g_ps.vholdSeg) {
            SetHalfSpeed(1, g_ps.hsRate);   // the hit-confirm wait, with our half
        } else if (g_ps.vlagHold && HalfPhase(1) > 0.0005f) {
            // a speed set on the creating frame does not stick: re-pin each frame
            ++g_ps.vlagPins;
            g_ps.keepLast = now;   // the last re-apply of a dropped victim half
            SetHalfSpeed(1, 0.0f);
        }
    }

    void SegNext() noexcept
    {
        if (!g_ps.role || g_ps.nseg <= 0)
            return;
        if (g_ps.curSeg + 1 >= g_ps.nseg)
            return;                             // the last segment
        g_ps.chainShift += static_cast<double>(g_ps.segLen[g_ps.curSeg]);
        ++g_ps.curSeg;
        ++g_ps.rvLoops;   // ext: the switch count of the chain
        if (g_ps.segAtt[g_ps.curSeg])
            g_ps.attSid = g_ps.segAtt[g_ps.curSeg];
        if (g_ps.segVic[g_ps.curSeg])
            g_ps.vicSid = g_ps.segVic[g_ps.curSeg];
        // the new segment's own speed takes over (the durations were scaled
        // once at the start; a switch only publishes the running speed)
        g_ps.speed = g_ps.segSpd[g_ps.curSeg] > 0.0f ? g_ps.segSpd[g_ps.curSeg] : 1.0f;
        // the deferred victim half starts at the chain switch (contact)
        if (g_ps.vdefer && g_ps.vicSid && !g_ps.vicThroat) {
            g_ps.vdefer = false;
            g_ps.vicEarly = true;   // started already, the switch keeps it
            g_ps.vicEarlyT = static_cast<double>(g_ps.segLen[0]) * 1000.0;
            g_ps.rVic = engine::anim::AnimateFromSid(
                static_cast<StringId64>(g_ps.entVic), static_cast<StringId64>(g_ps.vicSid),
                kHalfStartBlend, 0.0f);
        }
        // the ext restarts both halves at phase 0 with the chain switch blend
        g_ps.skipMs = 0;
        g_ps.vlag = 0.0f;
        g_ps.vholdSeg = false;
        g_ps.rAtt = g_ps.attSid
            ? engine::anim::AnimateFromSid(g_ps.entAtt, g_ps.attSid, kHalfStartBlend, 0.0f) : 0;
        g_ps.rVic = g_ps.vicSid
            ? engine::anim::AnimateFromSid(g_ps.entVic, g_ps.vicSid, kHalfStartBlend, 0.0f) : 0;
        // the -sync pair is the chain's last segment: the finisher hand-off
        g_ps.rvFin = g_ps.curSeg == g_ps.nseg - 1;
        if (g_ps.rvFin)
            g_ps.rvFinMs = static_cast<double>(Ms());
    }

} // namespace net::anim::paired
