// melee_aimkeep.c: the player's aim survives a paired move - camera azimuth is
// restored at hand-back.
//
// Ported from tools/ext/melee_aimkeep.c (the camera-aim-override path):
//  * every free frame keeps the live aim (camera-get-dir-through-reticle: yaw + pitch);
//  * when a paired move takes the camera, that aim is the player's;
//  * at the hand-back (pair over, we stand) the live engine camera is turned onto
//    it with camera-aim-override-direction(-yaw, pitch), then camera-cancel-aim-override.
//    With a cinematic camera shown the turn is not seen; with the live camera shown it
//    is eased (<= AIMK_STEP_DEG a frame). Ends within AIMK_TOL_DEG or after AIMK_MAX_MS.
// The ext's v2 look-state calibration needs its exe look-update hook; this checkout
// has no native look-state producer, so the override path (the A/B-proven v1) runs.
// t2r-aimkeep-old.txt = measure only; t2r-aimkeep-nopitch.txt = yaw only.

#include "engine/core/math.hpp"
#include "gameplay/melee/drop/melee-aimkeep.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace gameplay::melee_aimkeep {

    namespace {

        inline constexpr uint64_t kFreshMs = 250;   // AIMK_FRESH_MS
        inline constexpr uint64_t kMaxMs   = 600;   // AIMK_MAX_MS
        inline constexpr uint64_t kHoldMs  = 3000;  // AIMK_HOLD_MS
        inline constexpr float    kTolDeg  = 2.0f;  // AIMK_TOL_DEG
        inline constexpr float    kStepDeg = 18.0f; // AIMK_STEP_DEG

        uint64_t Ms() { const double m = engine::frame::Ms(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }
        float Wrap(float a) { while (a > 180.0f) a -= 360.0f; while (a < -180.0f) a += 360.0f; return a; }

        bool Old()    { return engine::flag::Present("t2r-aimkeep-old.txt"); }
        bool NoPitch(){ return engine::flag::Present("t2r-aimkeep-nopitch.txt"); }

        struct AimK {
            float    fy = 0.0f, fp = 0.0f;
            uint64_t fms = 0;
            int      busy = 0;
            int      pend = 0;
            float    y0 = 0.0f, p0 = 0.0f;
            uint64_t t0 = 0;
            char     what[56] = {};
            int      run = 0;
            uint64_t rt0 = 0;
            float    e0 = 0.0f, y1 = 0.0f, p1 = 0.0f;
            int      frames = 0, ovr = 0;
            uint32_t n = 0, nfix = 0, nold = 0;
            int      cam = 0, duel = 0;
            uint64_t postAt = 0;
            float    postE0 = 0.0f;
            float    fyD = 0.0f;
            int      slot = -1;
        };
        AimK g;

        // ext aimk_dir: the aim through the reticle (the shown lens).
        bool Dir(float* yaw, float* pit)
        {
            const Vector3* d = CAMERA::GET_DIR_THROUGH_RETICLE();
            if (!d || !engine::ptr::Readable(d, 12)) return false;
            const float c[3] = { d->x, d->y, d->z };
            const float h = ::engine::math::Len2(c[0], c[2]);
            if (!::engine::math::IsFinite(c[0] + c[1] + c[2]) || h + ::engine::math::Abs(c[1]) < 0.5f) return false;
            *yaw = std::atan2(c[0], c[2]) * 57.29578f;
            *pit = std::atan2(c[1], h > 1e-3f ? h : 1e-3f) * 57.29578f;
            return true;
        }

        // ext aimk_eng: the ENGINE camera's forward (the lens icam_filter receives) - here
        // the final render camera captured by engine::render_camera.
        bool Eng(float* yaw, float* pit)
        {
            float pos[3], fwd[3];
            if (!engine::render_camera::Get(pos, fwd)) return false;
            const float h = ::engine::math::Len2(fwd[0], fwd[2]);
            *yaw = std::atan2(fwd[0], fwd[2]) * 57.29578f;
            *pit = std::atan2(fwd[1], h > 1e-3f ? h : 1e-3f) * 57.29578f;
            return true;
        }

        void Cancel()
        {
            if (!g.ovr) return;
            CAMERA::CANCEL_AIM_OVERRIDE();
            g.ovr = 0;
        }

        void Finish(const char* why)
        {
            float y = 0.0f, p = 0.0f;
            const bool ok = Dir(&y, &p);
            Cancel();
            TO1_LOG("aimkeep: %s - restore %s after %d frames / %llu ms: live camera now yaw %.0f pitch %.0f, %.1f deg from the aim before (was %.0f deg off at the hand-back) [%u restored, %u measured only, %u moves]",
                g.what, why, g.frames, static_cast<unsigned long long>(Ms() - g.rt0),
                ok ? static_cast<double>(y) : 0.0, ok ? static_cast<double>(p) : 0.0,
                ok ? static_cast<double>(::engine::math::Abs(Wrap(y - g.y0))) : -1.0, static_cast<double>(g.e0),
                g.nfix, g.nold, g.n);
            g.run = 0;
            g.postAt = Ms() + 250;
            g.postE0 = g.e0;
        }

    } // namespace

    bool On() noexcept { return true; }

    void Tick()
    {
        const uint64_t now = Ms();
        const bool dead = !net::match::liveness::Live() || net::match::downed::IsDown() ||
                          engine::local_player::Health() <= 0.0f;
        const bool cam = false;   // no cinematic camera source state natively (documented)
        const bool busy = net::anim::paired::Active() || net::anim::psync::Active() || cam;

        if (dead) {
            if (g.run) Finish("dropped: we are down / dead / out of the match");
            g.pend = 0; g.busy = busy; return;
        }
        if (busy && !g.busy) {
            if (g.run) Finish("cut: the next move starts");
            if (g.fms && now - g.fms <= kFreshMs) {
                g.cam = 0;
                g.duel = melee_duel::Active() ? 1 : 0;
                g.pend = 1; g.y0 = g.fy; g.p0 = g.fp; g.t0 = now; ++g.n;
                g.slot = static_cast<int>(PairedOwnerSlot());
                std::snprintf(g.what, sizeof g.what, "%s", "paired move");
            }
        }
        g.busy = busy;
        if (g.pend && cam) g.cam = 1;

        if (!busy && !g.run) {
            float y = 0.0f, p = 0.0f;
            if (Dir(&y, &p)) {
                g.fyD = g.fms && now - g.fms < 100
                    ? ::engine::math::Abs(Wrap(y - g.fy)) + ::engine::math::Abs(p - g.fp) : 99.0f;
                g.fy = y; g.fp = p; g.fms = now;
            }
        }

        // the hand-back: the pair is over and we stand
        if (g.pend && !busy) {
            g.pend = 0;
            if (now - g.t0 > 30000) return;
            if (g.duel && !g.cam) {
                TO1_LOG("aimkeep: a duel pair with no cinematic camera - the aim is left to the duel's camera lock");
                return;
            }
            float y = 0.0f, p = 0.0f;
            if (!Dir(&y, &p)) return;
            const float sy0 = y, sp0 = p;
            const bool eng = Eng(&y, &p);
            g.y1 = y; g.p1 = p;
            float ey = Wrap(y - g.y0), ep = NoPitch() ? 0.0f : p - g.p0;
            TO1_LOG("aimkeep: %s - at the hand-back the shown lens is yaw %.0f pitch %.0f, the engine camera %s yaw %.0f pitch %.0f",
                g.what, static_cast<double>(sy0), static_cast<double>(sp0),
                eng ? "(measured)" : "(NOT readable - the shown lens is used)",
                static_cast<double>(y), static_cast<double>(p));
            g.e0 = ::engine::math::Len2(ey, ep);
            const bool old = Old();
            TO1_LOG("aimkeep: %s - aim before yaw %.0f pitch %.0f; at the hand-back (%llu ms after the start) the live camera yaw %.0f pitch %.0f = %.0f deg off (yaw %+.0f, pitch %+.0f) -> %s",
                g.what, static_cast<double>(g.y0), static_cast<double>(g.p0),
                static_cast<unsigned long long>(now - g.t0),
                static_cast<double>(y), static_cast<double>(p), static_cast<double>(g.e0),
                static_cast<double>(ey), static_cast<double>(ep),
                old ? "measured only (t2r-aimkeep-old.txt)"
                    : g.e0 <= kTolDeg ? "already there" : "turned back");
            if (old) { ++g.nold; return; }
            g.run = 1; g.rt0 = now; g.frames = 0; ++g.nfix;
        }

        if (g.postAt && now >= g.postAt) {
            g.postAt = 0;
            float y = 0.0f, p = 0.0f;
            if (Dir(&y, &p))
                TO1_LOG("aimkeep: %s - 250 ms after the override was let go the live camera is yaw %.0f pitch %.0f = %.1f deg from the aim before (was %.0f off at the hand-back)%s",
                    g.what, static_cast<double>(y), static_cast<double>(p),
                    static_cast<double>(::engine::math::Abs(Wrap(y - g.y0))), static_cast<double>(g.postE0),
                    ::engine::math::Abs(Wrap(y - g.y0)) > 10.0f ? " - NOT KEPT (the player turned it, or the cancel restored the old heading)" : "");
        }
        if (!g.run) return;
        if (busy && !cam) { Finish("cut: a paired move / animated camera took the camera"); return; }
        const bool hbCam = busy;

        float y = 0.0f, p = 0.0f;
        if (!Dir(&y, &p)) return;
        Eng(&y, &p);   // measure the engine camera's forward when readable

        const float ey = Wrap(g.y0 - y), ep = NoPitch() ? 0.0f : g.p0 - p;
        if (::engine::math::Abs(ey) <= kTolDeg && ::engine::math::Abs(ep) <= kTolDeg) {
            Cancel();
            if (!busy) { Finish("done"); return; }
            if (now - g.rt0 > kHoldMs) { Finish("done (the hand-back cameras outlasted the hold)"); return; }
            ++g.frames; return;
        }
        if (now - g.rt0 > (hbCam ? kHoldMs : kMaxMs)) { Finish(hbCam ? "timed out under the hand-back cameras" : "timed out"); return; }

        const int hid = 0;   // no cinematic camera source native: the live camera is shown, eased
        const float cap = hid ? 180.0f : kStepDeg;
        float sy = 0.5f * ey, sp = 0.5f * ep;
        if (hid) { sy = ey; sp = ep; }
        if (sy > cap) sy = cap; if (sy < -cap) sy = -cap;
        if (sp > cap) sp = cap; if (sp < -cap) sp = -cap;
        const float ty = Wrap(y + sy), tp = p + sp;
        const float a = -ty, b = tp;   // (-yaw, pitch): the A/B-proven argument order
        CAMERA::AIM_OVERRIDE_DIRECTION(a, b);
        g.ovr = 1;
        ++g.frames;
    }

    void Reset()
    {
        g = AimK{};
    }

    void SavedAim(uint32_t slot, float outYawPitch[2]) noexcept
    {
        if ((!g.pend && !g.run) || static_cast<int>(slot) != g.slot) {
            outYawPitch[0] = outYawPitch[1] = 0.0f;
            return;
        }
        outYawPitch[0] = g.y0;
        outYawPitch[1] = g.p0;
    }

    // ---- native seams (engine / pad / camera) --------------------------
    uint32_t PairedOwnerSlot() noexcept
    {
        if (!net::anim::paired::Active()) return 0xffffffffu;
        const auto& ps = net::anim::paired::Get();
        return (ps.role == 1) ? static_cast<uint32_t>(ps.att) : 0xffffffffu;
    }
    void GetAim(float out[2]) noexcept
    {
        float y = 0.0f, p = 0.0f;
        if (Dir(&y, &p)) { out[0] = y; out[1] = p; }
        else { out[0] = out[1] = 0.0f; }
    }
    void SetAim(float yaw, float pitch) noexcept
    {
        CAMERA::AIM_OVERRIDE_DIRECTION(-yaw, pitch);
        g.ovr = 1;
    }
    bool AimFree() noexcept
    {
        // our input owns the look when the engine reports no active look command override
        return PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("look-aim-mode-object")) == 0;
    }

} // namespace gameplay::melee_aimkeep
