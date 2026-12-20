// melee-beat-smooth.cpp - the smooth:windup and smooth:align halves of the
// melee beat queue (port of the matching sections of tools/ext/melee_beat.c).
//
// melee-beat.cpp owns the record, the queue and the resolution; this TU only
// shapes the windup playback rate and agrees the pair's alignment point.
// Log "smooth:".

#include "gameplay/melee/duel/melee-beat-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/math.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/object.hpp"
#include "log.hpp"
#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "net/online/session/net-session.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::melee_beat {

    using namespace detail;

    namespace detail {

        // smooth:windup rate band (ext BQ_WU_*)
        inline constexpr float kWuSlowI = 0.8f, kWuFastI = 1.25f, kWuMinI = 0.6f;

    // ---- smooth:windup -----------------------------------------------------------
    void WuSpeed(float rel, const char* why)
    {
        (void)why;   // logged only
        if (!g.wuOn) return;
        melee_dodge::MstagSpeed(g.wuClip, g.wuBase * rel);
        if (g.wuN++ < 12)
            TO1_LOG("smooth: windup speed x%.2f (clip %.0f of %.0f ms done, %s)",
                static_cast<double>(g.wuBase * rel), static_cast<double>(g.wuProg),
                static_cast<double>(g.wuTce), why);
        g.wuRel = rel;
    }

    void WuEnd(const char* why)
    {
        (void)why;   // logged only
        if (!g.wuOn) return;
        melee_dodge::MstagSpeed(g.wuClip, 1.0f);
        TO1_LOG("smooth: windup stretch ends (%s): clip at %.0f of %.0f ms, speed back to x1.00",
            why, static_cast<double>(g.wuProg), static_cast<double>(g.wuTce));
        g.wuOn = 0;
    }

    void WuBegin(int tce, uint64_t now)
    {
        WuEnd("new swing");
        if (engine::flag::Present("t2r-smooth-windup-off.txt") || tce < 120) return;
        uint64_t clip = 0;   // mstag_clip_of(g_mdu_sw_move) native seam
        if (!clip) return;
        g.wuOn = 1; g.wuClip = clip; g.wuLast = now;
        g.wuBase = MduSwClip() == clip ? MduSwSp() : 1.0f;
        g.wuRel = 1.0f; g.wuProg = 0.0f; g.wuTce = static_cast<float>(tce); g.wuN = 0;
    }

    void WuTick(uint64_t now)
    {
        if (!g.wuOn) return;
        if (!g.swPending || g.swT0 != MduSwT0() || !MduSwOn()) { WuEnd("swing over"); return; }
        g.wuProg += static_cast<float>(now - g.wuLast) * g.wuRel;
        g.wuLast = now;
        float want = 1.0f;
        const char* why = "clip's first half";
        if (g.cr == kNoneR) {
            if (g.wuProg >= 0.5f * g.wuTce) { want = kWuSlowI; why = "contact waits for the RESULT"; }
        } else if (g.cr == kHitR || g.cr == kDodgedR || g.cr == kPairR) {
            const uint64_t tgt = g.cr == kPairR ? g.parryAt : g.goAt;
            const float R = g.wuTce - g.wuProg;
            const int64_t W = static_cast<int64_t>(tgt) - static_cast<int64_t>(now);
            why = "RESULT: contact retimed to PLAY_AT";
            if (R > 5.0f && W > 5) {
                want = R / static_cast<float>(W);
                if (want > kWuFastI) want = kWuFastI;
                if (want < kWuMinI) want = kWuMinI;
            } else why = "RESULT: contact frame reached / PLAY_AT due";
        }
        if (want - g.wuRel > 0.04f || g.wuRel - want > 0.04f) WuSpeed(want, why);
    }


    // ---- smooth:align -----------------------------------------------------------
    bool LocXz0(int slot, float* x, float* z)
    {
        // native locator seam: world position of the slot's entity.
        float out[8] = {};
        uint64_t ent = slot == net::session::MySlot() ? SID("player") : 0;
        if (!engine::object::EntityWorld(static_cast<StringId64>(ent), out)) return false;
        *x = out[0]; *z = out[2];
        return true;
    }

    bool AlignPick0(int a, int o, float* x, float* z, float* yaw)
    {
        if (engine::flag::Present("t2r-smooth-align-off.txt")) return false;
        float ax = 0, az = 0, vx = 0, vz = 0;
        if (!LocXz0(a, &ax, &az) || !LocXz0(o, &vx, &vz)) return false;
        const float d[3] = { ax - vx, 0.0f, az - vz };
        const float d2 = ::engine::math::SqHLength(d);
        if (d2 < 0.09f || d2 > 25.0f) return false;
        const float y = ::engine::math::WrapRadians(std::atan2(d[0], d[2]));
        *x = vx; *z = vz; *yaw = y;
        return true;
    }

    void AlignArm(int a, int o, float x, float z, float yaw, uint64_t until)
    {
        g.al.valid = 1; g.al.att = a; g.al.vic = o;
        g.al.x = x; g.al.z = z; g.al.yaw = yaw; g.al.until = until; g.al.logged = 0;
        TO1_LOG("smooth: align point agreed for slot %d -> slot %d: x %.2f z %.2f, bearing %.0f deg",
            a, o, static_cast<double>(x), static_cast<double>(z), static_cast<double>(yaw * ::engine::math::kRadToDeg));
    }

    bool AlignFit(int vicSlot, const float* vl, const float* me, float* vlOut, float* meOut)
    {
        if (!g.valid || !g.al.valid || !vl || !me) return false;
        if (Ms() > g.al.until) { g.al.valid = 0; return false; }
        if (g.al.att != net::session::MySlot() || g.al.vic != vicSlot ||
            engine::flag::Present("t2r-smooth-align-off.txt")) return false;
        const float dx = me[0] - vl[0], dz = me[2] - vl[2];
        const float dv[3] = { dx, 0.0f, dz };
        const float d = ::engine::math::Clamp(::engine::math::HLength(dv), 0.7f, 1.6f);
        std::memcpy(vlOut, vl, 8 * sizeof(float));
        std::memcpy(meOut, me, 8 * sizeof(float));
        vlOut[0] = g.al.x; vlOut[2] = g.al.z;
        meOut[0] = g.al.x + d * std::sin(g.al.yaw);
        meOut[2] = g.al.z + d * std::cos(g.al.yaw);
        if (!g.al.logged) {
            g.al.logged = 1;
            const float diff[3] = { vl[0] - vlOut[0], 0.0f, vl[2] - vlOut[2] };
            const float view = std::atan2(dx, dz);
            (void)diff; (void)view;   // logged only
            TO1_LOG("smooth: align - the pair is placed on the agreed point: victim spot moved %.2f m from our view of it, attacker bearing %+.0f deg from ours",
                static_cast<double>(::engine::math::HLength(diff)),
                static_cast<double>((view - (g.al.yaw - view)) * ::engine::math::kRadToDeg));
        }
        return true;
    }

    bool AlignVic(int attSlot)
    {
        if (!g.valid || !g.al.valid || engine::flag::Present("t2r-smooth-align-off.txt")) return false;
        if (Ms() > g.al.until) { g.al.valid = 0; return false; }
        if (g.al.vic != net::session::MySlot() || g.al.att != attSlot) return false;
        g.al.valid = 0;
        TO1_LOG("smooth: align - the pair on us keeps the agreed ap (no refit on our own view of the two bodies)");
        return true;
    }


    } // namespace detail

} // namespace gameplay::melee_beat
