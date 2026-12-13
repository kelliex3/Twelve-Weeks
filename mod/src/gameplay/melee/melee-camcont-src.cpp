// melee-camcont-src.cpp - the camera source seams of the continuity filter
// (port of the ccg_src / xcam half of tools/ext/melee_camcont.c).
//
// What the camera is showing this frame: the exec / takedown camera, the SP
// melee framing, the pin camera, the down camera, the hand-back, the debug free
// camera. melee-camcont.cpp turns these into residuals.

#include "melee-camcont-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/render/camera/free-camera.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/melee-duel-pin.hpp"
#include "gameplay/melee/melee-spcam.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/melee-pullout-bridge.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::melee_camcont {

    // ---- engine source seams (native camera owners) -----------------------------
    bool XcamOn()
    {
        // the exec / takedown camera: a paired execution, or the pull-out's SP camera
        if (net::match::melee_pullout_bridge::CameraActive()) return true;
        if (net::anim::paired::Active()) {
            const int k = net::anim::paired::Get().kind;
            if (k == net::anim::paired::kGunExec || k == net::anim::paired::kMeleeExec ||
                k == net::anim::paired::kFinisher || k == net::anim::paired::kCtxdown) return true;
        }
        return false;
    }
    bool XcamAuthored()
    {
        // the pull-out camera replays SP's recorded shot: that one is authored
        return net::match::melee_pullout_bridge::CameraActive();
    }
    bool SpmHandover() { return XcamOn() && melee_spcam::Weight() > 0.02f; }    // framing -> takedown camera
    bool DownCamOn() { return net::match::downed::IsDown(); }     // the down camera runs on a downed body
    bool XcamOut();
    bool EhbOn() { return XcamOut(); }                            // the hand-back is the way out
    bool SpmOk() { return gameplay::melee_spcam::On(); }          // duel framing opt-in
    bool XcamOut()
    {
        if (net::match::melee_pullout_bridge::CameraActive()) {
            // the lease's way out: its weight is falling
            static float last = 1.0f;
            const float w = net::match::melee_pullout_bridge::CameraWeight();
            const bool out = w < last;
            last = w;
            return out;
        }
        if (net::anim::paired::Active()) {
            const auto& ps = net::anim::paired::Get();
            if (ps.killS > 0.0f && ps.t0Ms > 0.0)
                return net::anim::paired::Ms() - ps.t0Ms >= static_cast<double>(ps.killS) * 1000.0;
        }
        return false;
    }
    float XcamW()
    {
        float w = net::match::melee_pullout_bridge::CameraWeight();
        if (net::anim::paired::Active()) {
            const auto& ps = net::anim::paired::Get();
            if (ps.t0Ms > 0.0) {
                const float in = static_cast<float>((net::anim::paired::Ms() - ps.t0Ms) / 450.0);
                if (in > w) w = in > 1.0f ? 1.0f : in;
            } else w = 1.0f;
        }
        return w;
    }
    float SpmW() { return gameplay::melee_spcam::Weight(); }
    float SpmYw() { return gameplay::melee_spcam::LookWeight(); }
    float PcamW() { return melee_duel_pin::Active() ? 1.0f : 0.0f; }
    bool FcamOn() { return engine::free_camera::Active(); }   // the debug free camera
    bool SpmPivot(float* x, float* z)
    {
        // native seam: the SP melee camera's pivot (head height above our root).
        // Use the live render camera position as the pivot proxy.
        float pos[3], fwd[3];
        if (!engine::render_camera::Get(pos, fwd)) return false;
        *x = pos[0]; *z = pos[2];
        return true;
    }
    float SpmBmax() { return -1.0f; }

    void Snap(Src& s, const float* loc, const void* r)
    {
        s.path = r == static_cast<const void*>(loc) ? 0 : XcamOn() ? 1 : FcamOn() ? 2 : 4;
        s.xon = XcamOn() ? 1 : 0;
        s.auth = XcamAuthored() ? 1 : 0;
        s.ho = SpmHandover() ? 1 : 0;
        s.gdn = DownCamOn() ? 1 : 0;
        s.ehb = EhbOn() ? 1 : 0;
        s.spok = SpmOk() ? 1 : 0;
        s.out = XcamOut() ? 1 : 0;
        s.xw = XcamW(); s.sw = SpmW(); s.yw = SpmYw(); s.pw = PcamW();
    }

    float gSd = 0.0f;
    int gClr = 0;

    bool LensClear(const float* w)
    {
        float px = 0.0f, pz = 0.0f;
        if (!SpmPivot(&px, &pz)) return false;   // no framing pivot: the ray is unavailable
        const float dx = w[0] - px, dz = w[2] - pz;
        gSd = ::sqrtf(dx*dx + dz*dz);
        gClr = -1;
        const float bmax = SpmBmax();
        if (!SpmOk() || !(bmax > 0.0f)) return false;
        gClr = gSd <= bmax + 0.5f * 0.20f ? 1 : 0;   // SPM_CAM_MARGIN seam
        return gClr != 0;
    }

    // our root (head pivot at +1.5 m).
    bool RootPos(float p[3])
    {
        const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
        p[0] = t.Position.x; p[1] = t.Position.y; p[2] = t.Position.z;
        return std::isfinite(p[0] + p[1] + p[2]);
    }

    // Under the 2013 execution cameras the image tilted 20-45 deg: clamp the shown
    // execution camera's roll (its right axis out of the horizontal, about the view
    // axis) to +-kS41RollMax (ext s41_roll).
    void RollClamp(float q[4])
    {
        if (!engine::math::QNormalize(q, 0.5f, 2.0f)) return;
        static const float Z[3] = { 0, 0, 1 }, X[3] = { 1, 0, 0 };
        float f[3], rg[3];
        engine::math::QRotate(q, Z, f);
        engine::math::QRotate(q, X, rg);
        const float hl = ::sqrtf(f[0] * f[0] + f[2] * f[2]);
        if (!(hl > 0.43f)) return;                       // steeper than ~65 deg: no horizon to hold
        float r0[3] = { f[2] / hl, 0.0f, -f[0] / hl };
        if (r0[0] * rg[0] + r0[2] * rg[2] < 0.0f) { r0[0] = -r0[0]; r0[2] = -r0[2]; }
        const float cx[3] = { r0[1] * rg[2] - r0[2] * rg[1], r0[2] * rg[0] - r0[0] * rg[2], r0[0] * rg[1] - r0[1] * rg[0] };
        const float ph = ::atan2f(cx[0] * f[0] + cx[1] * f[1] + cx[2] * f[2],
                                 r0[0] * rg[0] + r0[1] * rg[1] + r0[2] * rg[2]);
        if (!(ph == ph) || ::fabsf(ph) <= kS41RollMax) return;
        const float ex = ph - (ph > 0.0f ? kS41RollMax : -kS41RollMax);
        float best[4] = { q[0], q[1], q[2], q[3] }, bd = 1e9f;
        for (int s = -1; s <= 1; s += 2) {               // both senses tried, the one on the limit kept
            const float hh = 0.5f * ex * static_cast<float>(s);
            const float sn = ::sinf(hh);
            const float qr[4] = { f[0] * sn, f[1] * sn, f[2] * sn, ::cosf(hh) };
            float o[4], g2[3];
            engine::math::QMul(qr, q, o);
            if (!engine::math::QNormalize(o, 0.5f, 2.0f)) continue;
            engine::math::QRotate(o, X, g2);
            const float c2[3] = { r0[1] * g2[2] - r0[2] * g2[1], r0[2] * g2[0] - r0[0] * g2[2], r0[0] * g2[1] - r0[1] * g2[0] };
            const float p2 = ::atan2f(c2[0] * f[0] + c2[1] * f[1] + c2[2] * f[2],
                                     r0[0] * g2[0] + r0[1] * g2[1] + r0[2] * g2[2]);
            const float d = ::fabsf(::fabsf(p2) - kS41RollMax);
            if (d < bd) { bd = d; std::memcpy(best, o, sizeof best); }
        }
        if (bd > 0.05f) return;
        std::memcpy(q, best, 4 * sizeof(float));
    }

    bool ExecShown()
    {
        if (!net::anim::paired::Active()) return false;
        const int k = net::anim::paired::Get().kind;
        return k == net::anim::paired::kGunExec || k == net::anim::paired::kMeleeExec ||
               k == net::anim::paired::kFinisher;
    }

} // namespace gameplay::melee_camcont
