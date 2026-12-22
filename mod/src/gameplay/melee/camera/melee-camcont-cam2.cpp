// melee-camcont-cam2.cpp - the one duel camera: a state switch of the shown
// camera is blended over SP's time (port of cam2_filter in
// tools/ext/melee_camcont.c).
//
// Classifies the camera state, and when it changes while the shown camera would
// step, blends the last shown camera (relative to our head) into the new state's
// live camera with a smootherstep; a duel engine jump inside one state blends
// over kCam2EngS; a >90 deg flip is taken back into a held correction.

#include "engine/core/math.hpp"
#include "gameplay/melee/camera/melee-camcont-internal.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/match/downed/downed-state.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace gameplay::melee_camcont {

    // ==== v5-cam2: ONE duel camera - a state switch is blended over SP's time ====
    // cam2_filter's core (tools/ext/melee_camcont.c): classify the camera state,
    // and when it changes while the shown camera would step, blend the last shown
    // camera (relative to our head) into the new state's live camera with a
    // smootherstep; a duel engine jump inside one state blends over kCam2EngS; a
    // >90 deg flip is taken back into a held correction. The ext's per-source
    // weights come from the native camera owners; its event ring is replaced by a
    // direct 30 s summary on the game thread.
    enum Cam2State : int { kCam2G, kCam2F, kCam2P, kCam2X, kCam2H, kCam2D, kCam2NS };
    inline constexpr float kCam2EngM   = 0.25f; // CAM2_ENG_M
    inline constexpr float kCam2EngS   = 0.45f; // CAM2_ENG_S

    // blend time (s) of a switch from state a to state b (SP numbers)
    float Cam2T(int a, int b)
    {
        if (b == kCam2X) return 0.45f;                 // into a synced / takedown camera
        if (a == kCam2X || a == kCam2H) return 0.70f;  // out of it: SP release ~0.6-0.75 s
        if (b == kCam2D) return 0.45f;
        if (a == kCam2D) return 0.60f;
        if (b == kCam2P) return 0.45f;
        if (a == kCam2P) return 0.60f;
        if (a == kCam2G && b == kCam2F) return 0.30f;  // melee camera on: fov in ~265 ms
        if (b == kCam2G) return 0.60f;                 // melee camera off: ~450-750 ms
        return 0.45f;
    }

    const char* const kCam2Sn[kCam2NS] = { "game", "duel framing", "pin camera", "takedown/finisher/exec camera", "hand-back", "down camera" };

    // per-source metrics (ext g_cam2 counters): blends by from -> to, engine blends,
    // inward clamps, frames, the max shown step. A 30 s summary line.
    struct Cam2Metrics {
        uint32_t nBlend[kCam2NS][kCam2NS] = {};
        uint32_t nEngine = 0, nFrames = 0, nInward = 0, nFlip = 0;
        float    maxDeg = 0.0f, maxM = 0.0f;
        uint64_t sumAt = 0;
    };
    Cam2Metrics g_c2m;

    void Cam2Summary(uint64_t nowMs)
    {
        if (!g_c2m.sumAt) { g_c2m.sumAt = nowMs ? nowMs : 1; return; }
        if (nowMs - g_c2m.sumAt < 30000) return;
        g_c2m.sumAt = nowMs;
        if (!g_c2m.nFrames && !g_c2m.nEngine) return;
        char b[512];
        int o = std::snprintf(b, sizeof b, "cam2: 30 s summary - max shown step %.1f deg / %.2f m per frame over %u frame(s); engine blends %u, state blends",
            static_cast<double>(g_c2m.maxDeg), static_cast<double>(g_c2m.maxM), g_c2m.nFrames, g_c2m.nEngine);
        for (int a = 0; a < kCam2NS; ++a)
            for (int bb = 0; bb < kCam2NS; ++bb)
                if (g_c2m.nBlend[a][bb] && o < static_cast<int>(sizeof b) - 64)
                    o += std::snprintf(b + o, sizeof b - o, " %s->%s %u", kCam2Sn[a], kCam2Sn[bb], g_c2m.nBlend[a][bb]);
        if (o < static_cast<int>(sizeof b) - 64)
            o += std::snprintf(b + o, sizeof b - o, "; inward clamps %u, flips taken back %u", g_c2m.nInward, g_c2m.nFlip);
        TO1_LOG("%s", b);
        const uint64_t keep = g_c2m.sumAt;
        g_c2m = Cam2Metrics{};
        g_c2m.sumAt = keep;
    }

    int Cam2State()
    {
        if (net::anim::paired::Active()) {
            const int k = net::anim::paired::Get().kind;
            if (k == net::anim::paired::kGunExec || k == net::anim::paired::kMeleeExec ||
                k == net::anim::paired::kFinisher || k == net::anim::paired::kCtxdown)
                return kCam2X;
        }
        if (net::match::downed::IsDown()) return kCam2D;
        if (melee_duel_pin::Active()) return kCam2P;
        if (melee_duel::Active()) return kCam2F;
        return kCam2G;
    }

    float Cam2QDiff(const Quaternion& a, const Quaternion& b)
    {
        return ::engine::math::QuatAngleBetween(&a.x, &b.x);
    }
    void Cam2Slerp(const Quaternion& a, const Quaternion& b, float s, Quaternion& o)
    {
        ::engine::math::QSlerp(&a.x, &b.x, s, &o.x);
    }

    void Cam2Frame(float Up[3], float Uq[4], const float root[3], bool rok, float dt)
    {
        struct V {
            bool ok = false, bl = false, lok = false;
            int  st = kCam2G;
            double t = 0.0;
            float T = 0.0f, bt = 0.0f;
            Vector3    Fp, Dp, Lp, root, Lw;
            Quaternion Fq{ 0, 0, 0, 1 }, Dq{ 0, 0, 0, 1 }, Lq{ 0, 0, 0, 1 };
            // the flip correction (v5-cam3): a held world-yaw / lens-turn correction
            bool  fok = false;
            float ly = 0.0f, lpa = 0.0f, lhl = 0.0f;
            float yc = 0.0f, pc = 0.0f;
            bool  wok = false;
        };
        static V S;
        const int st = Cam2State();
        Vector3 Upv{ Up[0], Up[1], Up[2] };
        Quaternion Uqv{ Uq[0], Uq[1], Uq[2], Uq[3] };
        const Vector3 rootv{ root[0], root[1], root[2] };
        Vector3 Ur = Upv - rootv;
        const Vector3 rstep = rootv - S.root;
        const bool reset = !S.ok || dt > 0.25f || dt < 0.0f
            || (rok && ::engine::math::Length(&rstep.x) > 2.0f);
        if (reset) {
            S.ok = true; S.st = st; S.bl = false;
            S.Dp = Ur; S.Dq = Uqv;
            S.Lp = Ur; S.Lq = Uqv;
            S.lok = true;
            S.root = rootv;
            return;
        }
        if (dt < 0.0005f) {
            Upv = rootv + S.Dp;
            Uqv = S.Dq;
            Up[0] = Upv.x; Up[1] = Upv.y; Up[2] = Upv.z;
            Uq[0] = Uqv.x; Uq[1] = Uqv.y; Uq[2] = Uqv.z; Uq[3] = Uqv.w;
            return;
        }
        const float n60 = dt * 60.0f > 1.0f ? dt * 60.0f : 1.0f;
        // ---- flip correction (v5-cam3): a duel camera never flips. A yaw step > 90 deg
        // in one frame (or a lens swing round our head > 90 deg) is taken back into a
        // held world-yaw (yc) / lens-turn (pc) correction; it releases with the state blend.
        {
            const bool keep = (st == kCam2F || st == kCam2G) && !engine::local_player::IsAiming();
            float fwd[2];
            ::engine::math::QForwardXZ(&Uqv.x, fwd);
            const float ya = std::atan2(fwd[0], fwd[1]);
            const float hl = ::engine::math::Len2(Ur.x, Ur.z);
            const float pa = std::atan2(Ur.x, Ur.z);
            if (keep && S.fok) {
                const float sy = std::remainder(ya - S.ly, ::engine::math::kTwoPi);
                const float sp = hl > 0.6f && S.lhl > 0.6f ? std::remainder(pa - S.lpa, ::engine::math::kTwoPi) : 0.0f;
                int ry = ::engine::math::Abs(sy) > ::engine::math::kPi * 0.5f, rp = ::engine::math::Abs(sp) > ::engine::math::kPi * 0.5f;
                if (ry || rp) {   // not when the live lens itself jumped (a teleport)
                    const Vector3 jw = Upv - S.Lw;
                    if (S.wok && ::engine::math::Length(&jw.x) > 2.0f) ry = rp = 0;
                }
                if (ry) { S.yc = std::remainder(S.yc - (sy > 0.0f ? ::engine::math::kPi : -::engine::math::kPi), ::engine::math::kTwoPi); if (::engine::math::Abs(S.yc) < 1e-3f) S.yc = 0.0f; ++g_c2m.nFlip; }
                if (rp) { S.pc = std::remainder(S.pc - sp, ::engine::math::kTwoPi); ++g_c2m.nFlip; }
            } else if (!keep && (S.yc != 0.0f || S.pc != 0.0f)) {
                // release with a 0.6 s blend, never cut
                S.yc = S.pc = 0.0f;
                S.Fp = S.Dp; S.Fq = S.Dq;
                S.T = 0.6f; S.bt = 0.0f; S.bl = true;
            }
            S.ly = ya; S.lpa = pa; S.lhl = hl; S.fok = true;
            S.Lw = Upv; S.wok = true;
        }
        if (S.yc != 0.0f) {
            const float sn = std::sin(S.yc * 0.5f), cs = std::cos(S.yc * 0.5f);
            const Quaternion ry{ 0.0f, sn, 0.0f, cs };
            Quaternion o = ry * Uqv;
            ::engine::math::QNormalize(&o.x, 0.5f, 2.0f);
            Uqv = o;
        }
        if (S.pc != 0.0f) {
            const float sn = std::sin(S.pc), cs = std::cos(S.pc), x = Ur.x, z = Ur.z;
            Ur.x = x * cs + z * sn;
            Ur.z = -x * sn + z * cs;
        }
        const Vector3 dv = Ur - S.Dp;
        const float sm = ::engine::math::Length(&dv.x), sd = Cam2QDiff(S.Dq, Uqv) * ::engine::math::kRadToDeg;
        const float dl = ::engine::math::Length(&Ur.x), dd = ::engine::math::Length(&S.Dp.x);
        const bool inward = dl < dd - 0.05f && sd < kCamSwDeg;
        float jsd = sd, jsm = sm;
        bool jin = inward;
        {
            const Vector3 lv = Ur - S.Lp;
            if (S.lok) { jsm = ::engine::math::Length(&lv.x); jsd = Cam2QDiff(S.Lq, Uqv) * ::engine::math::kRadToDeg; jin = dl < ::engine::math::Length(&S.Lp.x) - 0.05f && jsd < kCamSwDeg; }
            S.Lp = Ur; S.Lq = Uqv; S.lok = true;
        }
        int trig = 0, eng = 0;
        if (st != S.st) {
            if (!inward && (sd > kCamSwDeg || sm > kCamSwM)) trig = 1;
        } else if (!jin && (jsd > kCamEngDeg * n60 || jsm > kCam2EngM * n60)) {
            trig = 1; eng = 1;
        }
        // a running jump blend already follows the live camera
        if (eng && trig && S.bl && S.T > 0.0f && S.bt < 0.6f * S.T) trig = 0;
        if (trig) {
            float T = eng ? kCam2EngS : Cam2T(S.st, st);
            { const float Tm = std::fmax(1.875f * sm / 6.0f, 1.875f * sd / 336.0f);
              const float Tc = Tm > 1.2f ? 1.2f : Tm; if (Tc > T) T = Tc; }
            S.Fp = S.Dp; S.Fq = S.Dq;
            S.T = T; S.bt = 0.0f; S.bl = true;
            if (eng) ++g_c2m.nEngine;
            else if (S.st >= 0 && S.st < kCam2NS && st >= 0 && st < kCam2NS) ++g_c2m.nBlend[S.st][st];
        }
        S.st = st;
        Vector3 Op;
        Quaternion Oq;
        if (S.bl) {
            S.bt += dt;
            const float x = S.T > 0.0f ? S.bt / S.T : 1.0f;
            if (x >= 1.0f) { S.bl = false; Op = Ur; Oq = Uqv; }
            else {
                const float s = ::engine::math::SmootherStep(x);
                Op = S.Fp + (Ur - S.Fp) * s;
                Cam2Slerp(S.Fq, Uqv, s, Oq);
                const float ol = ::engine::math::Length(&Op.x);
                if (dl < ol - 0.02f && ol > 1e-3f) { Op = Op * (dl / ol); ++g_c2m.nInward; }   // never farther out than the live camera
            }
        } else { Op = Ur; Oq = Uqv; }
        // per-source metrics: the shown step relative to our body, then the 30 s summary
        {
            const float ed = Cam2QDiff(S.Dq, Oq) * ::engine::math::kRadToDeg / n60;
            const Vector3 ev = Op - S.Dp;
            const float em = ::engine::math::Length(&ev.x) / n60;
            if (ed > g_c2m.maxDeg) g_c2m.maxDeg = ed;
            if (em > g_c2m.maxM) g_c2m.maxM = em;
            ++g_c2m.nFrames;
        }
        S.Dp = Op; S.Dq = Oq;
        Cam2Summary(static_cast<uint64_t>(NowS() * 1000.0));
        const Vector3 shown = rootv + Op;
        Up[0] = shown.x; Up[1] = shown.y; Up[2] = shown.z;
        Uq[0] = Oq.x; Uq[1] = Oq.y; Uq[2] = Oq.z; Uq[3] = Oq.w;
    }

    void Cam2Reset()
    {
        g_c2m = Cam2Metrics{};
    }

} // namespace gameplay::melee_camcont
