// melee-camcont-src.cpp - the camera source seams of the continuity filter
// (port of the ccg_src / xcam half of tools/ext/melee_camcont.c).
//
// What the camera is showing this frame: the exec / takedown camera, the SP
// melee framing, the pin camera, the down camera, the hand-back, the debug free
// camera. melee-camcont.cpp turns these into residuals.

#include "engine/core/math.hpp"
#include "gameplay/melee/camera/melee-camcont-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/render/camera/free-camera.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "gameplay/melee/camera/melee-spcam.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/melee/melee-pullout-bridge.hpp"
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
        gSd = ::engine::math::Len2(dx, dz);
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
        return ::engine::math::IsFinite(p[0] + p[1] + p[2]);
    }

    // Under the 2013 execution cameras the image tilted 20-45 deg: clamp the shown
    // execution camera's roll (its right axis out of the horizontal, about the view
    // axis) to +-kS41RollMax (ext s41_roll).
    void RollClamp(float q[4])
    {
        Quaternion qv{ q[0], q[1], q[2], q[3] };
        if (!::engine::math::QNormalize(&qv.x, 0.5f, 2.0f)) return;
        static const Vector3 Z{ 0, 0, 1 }, X{ 1, 0, 0 };
        Vector3 f, rg;
        ::engine::math::QRotate(&qv.x, &Z.x, &f.x);
        ::engine::math::QRotate(&qv.x, &X.x, &rg.x);
        const float hl = ::engine::math::Len2(f.x, f.z);
        if (!(hl > 0.43f)) return;                       // steeper than ~65 deg: no horizon to hold
        Vector3 r0{ f.z / hl, 0.0f, -f.x / hl };
        if (r0.x * rg.x + r0.z * rg.z < 0.0f) { r0.x = -r0.x; r0.z = -r0.z; }
        const Vector3 cx{ r0.y * rg.z - r0.z * rg.y, r0.z * rg.x - r0.x * rg.z, r0.x * rg.y - r0.y * rg.x };
        const float ph = std::atan2(::engine::math::Dot(&cx.x, &f.x),
                                    ::engine::math::Dot(&r0.x, &rg.x));
        if (!(ph == ph) || ::engine::math::Abs(ph) <= kS41RollMax) return;
        const float ex = ph - (ph > 0.0f ? kS41RollMax : -kS41RollMax);
        Quaternion best = qv;
        float bd = 1e9f;
        for (int s = -1; s <= 1; s += 2) {               // both senses tried, the one on the limit kept
            const float hh = 0.5f * ex * static_cast<float>(s);
            const float sn = std::sin(hh);
            const Quaternion qr{ f.x * sn, f.y * sn, f.z * sn, std::cos(hh) };
            Quaternion o = qr * qv;
            if (!::engine::math::QNormalize(&o.x, 0.5f, 2.0f)) continue;
            Vector3 g2;
            ::engine::math::QRotate(&o.x, &X.x, &g2.x);
            const Vector3 c2{ r0.y * g2.z - r0.z * g2.y, r0.z * g2.x - r0.x * g2.z, r0.x * g2.y - r0.y * g2.x };
            const float p2 = std::atan2(::engine::math::Dot(&c2.x, &f.x),
                                        ::engine::math::Dot(&r0.x, &g2.x));
            const float d = ::engine::math::Abs(::engine::math::Abs(p2) - kS41RollMax);
            if (d < bd) { bd = d; best = o; }
        }
        if (bd > 0.05f) return;
        q[0] = best.x; q[1] = best.y; q[2] = best.z; q[3] = best.w;
    }

    bool ExecShown()
    {
        if (!net::anim::paired::Active()) return false;
        const int k = net::anim::paired::Get().kind;
        return k == net::anim::paired::kGunExec || k == net::anim::paired::kMeleeExec ||
               k == net::anim::paired::kFinisher;
    }

} // namespace gameplay::melee_camcont
