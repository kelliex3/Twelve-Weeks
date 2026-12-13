// melee-camcont-cam2.cpp - the one duel camera: a state switch of the shown
// camera is blended over SP's time (port of cam2_filter in
// tools/ext/melee_camcont.c).
//
// Classifies the camera state, and when it changes while the shown camera would
// step, blends the last shown camera (relative to our head) into the new state's
// live camera with a smootherstep; a duel engine jump inside one state blends
// over kCam2EngS; a >90 deg flip is taken back into a held correction.

#include "melee-camcont-internal.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/melee-duel-pin.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/match/downed-state.hpp"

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

    float Cam2QDiff(const float* a, const float* b)
    {
        return engine::math::QuatAngleBetween(a, b);
    }
    void Cam2Slerp(const float* a, const float* b, float s, float* o)
    {
        engine::math::QSlerp(a, b, s, o);
    }

    void Cam2Frame(float Up[3], float Uq[4], const float root[3], bool rok, float dt)
    {
        struct V {
            bool ok = false, bl = false, lok = false;
            int  st = kCam2G;
            double t = 0.0;
            float T = 0.0f, bt = 0.0f;
            float Fp[3] = {}, Fq[4] = {0, 0, 0, 1};
            float Dp[3] = {}, Dq[4] = {0, 0, 0, 1};
            float Lp[3] = {}, Lq[4] = {0, 0, 0, 1};
            float root[3] = {};
            // the flip correction (v5-cam3): a held world-yaw / lens-turn correction
            bool  fok = false;
            float ly = 0.0f, lpa = 0.0f, lhl = 0.0f;
            float yc = 0.0f, pc = 0.0f;
            float Lw[3] = {};
            bool  wok = false;
        };
        static V S;
        const int st = Cam2State();
        float Ur[3] = { Up[0] - root[0], Up[1] - root[1], Up[2] - root[2] };
        const float rstep[3] = { root[0] - S.root[0], root[1] - S.root[1], root[2] - S.root[2] };
        const bool reset = !S.ok || dt > 0.25f || dt < 0.0f ||
            (rok && engine::math::Length(rstep) > 2.0f);
        if (reset) {
            S.ok = true; S.st = st; S.bl = false;
            std::memcpy(S.Dp, Ur, sizeof S.Dp); std::memcpy(S.Dq, Uq, sizeof S.Dq);
            std::memcpy(S.Lp, Ur, sizeof S.Lp); std::memcpy(S.Lq, Uq, sizeof S.Lq);
            S.lok = true;
            std::memcpy(S.root, root, sizeof S.root);
            return;
        }
        if (dt < 0.0005f) {
            const float p[3] = { root[0] + S.Dp[0], root[1] + S.Dp[1], root[2] + S.Dp[2] };
            std::memcpy(Up, p, 12);
            std::memcpy(Uq, S.Dq, 16);
            return;
        }
        const float n60 = dt * 60.0f > 1.0f ? dt * 60.0f : 1.0f;
        // ---- flip correction (v5-cam3): a duel camera never flips. A yaw step > 90 deg
        // in one frame (or a lens swing round our head > 90 deg) is taken back into a
        // held world-yaw (yc) / lens-turn (pc) correction; it releases with the state blend.
        {
            const bool keep = (st == kCam2F || st == kCam2G) && !engine::local_player::IsAiming();
            const float fx = 2.0f * (Uq[0] * Uq[2] + Uq[3] * Uq[1]);
            const float fz = 1.0f - 2.0f * (Uq[0] * Uq[0] + Uq[1] * Uq[1]);
            const float ya = ::atan2f(fx, fz);
            const float hl = ::sqrtf(Ur[0] * Ur[0] + Ur[2] * Ur[2]);
            const float pa = ::atan2f(Ur[0], Ur[2]);
            if (keep && S.fok) {
                const float sy = ::remainderf(ya - S.ly, engine::math::kTwoPi);
                const float sp = hl > 0.6f && S.lhl > 0.6f ? ::remainderf(pa - S.lpa, engine::math::kTwoPi) : 0.0f;
                int ry = ::fabsf(sy) > (engine::math::kPi * 0.5f), rp = ::fabsf(sp) > (engine::math::kPi * 0.5f);
                if (ry || rp) {   // not when the live lens itself jumped (a teleport)
                    const float jw[3] = { Up[0] - S.Lw[0], Up[1] - S.Lw[1], Up[2] - S.Lw[2] };
                    if (S.wok && engine::math::Length(jw) > 2.0f) ry = rp = 0;
                }
                if (ry) { S.yc = ::remainderf(S.yc - (sy > 0.0f ? engine::math::kPi : -engine::math::kPi), engine::math::kTwoPi); if (::fabsf(S.yc) < 1e-3f) S.yc = 0.0f; ++g_c2m.nFlip; }
                if (rp) { S.pc = ::remainderf(S.pc - sp, engine::math::kTwoPi); ++g_c2m.nFlip; }
            } else if (!keep && (S.yc != 0.0f || S.pc != 0.0f)) {
                // release with a 0.6 s blend, never cut
                S.yc = S.pc = 0.0f;
                std::memcpy(S.Fp, S.Dp, sizeof S.Fp); std::memcpy(S.Fq, S.Dq, sizeof S.Fq);
                S.T = 0.6f; S.bt = 0.0f; S.bl = true;
            }
            S.ly = ya; S.lpa = pa; S.lhl = hl; S.fok = true;
            std::memcpy(S.Lw, Up, sizeof S.Lw); S.wok = true;
        }
        if (S.yc != 0.0f) {
            const float sn = ::sinf(S.yc * 0.5f), cs = ::cosf(S.yc * 0.5f);
            const float ry[4] = { 0.0f, sn, 0.0f, cs };
            float o[4];
            engine::math::QMul(ry, Uq, o);
            engine::math::QNormalize(o, 0.5f, 2.0f);
            std::memcpy(Uq, o, sizeof o);
        }
        if (S.pc != 0.0f) {
            const float sn = ::sinf(S.pc), cs = ::cosf(S.pc), x = Ur[0], z = Ur[2];
            Ur[0] = x * cs + z * sn;
            Ur[2] = -x * sn + z * cs;
        }
        const float dv[3] = { Ur[0] - S.Dp[0], Ur[1] - S.Dp[1], Ur[2] - S.Dp[2] };
        const float sm = engine::math::Length(dv), sd = Cam2QDiff(S.Dq, Uq) * engine::math::kRadToDeg;
        const float dl = engine::math::Length(Ur), dd = engine::math::Length(S.Dp);
        const bool inward = dl < dd - 0.05f && sd < kCamSwDeg;
        float jsd = sd, jsm = sm;
        bool jin = inward;
        {
            const float lv[3] = { Ur[0] - S.Lp[0], Ur[1] - S.Lp[1], Ur[2] - S.Lp[2] };
            if (S.lok) { jsm = engine::math::Length(lv); jsd = Cam2QDiff(S.Lq, Uq) * engine::math::kRadToDeg; jin = dl < engine::math::Length(S.Lp) - 0.05f && jsd < kCamSwDeg; }
            std::memcpy(S.Lp, Ur, sizeof S.Lp); std::memcpy(S.Lq, Uq, sizeof S.Lq); S.lok = true;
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
            { const float Tm = ::fmaxf(1.875f * sm / 6.0f, 1.875f * sd / 336.0f);
              const float Tc = Tm > 1.2f ? 1.2f : Tm; if (Tc > T) T = Tc; }
            std::memcpy(S.Fp, S.Dp, sizeof S.Fp); std::memcpy(S.Fq, S.Dq, sizeof S.Fq);
            S.T = T; S.bt = 0.0f; S.bl = true;
            if (eng) ++g_c2m.nEngine;
            else if (S.st >= 0 && S.st < kCam2NS && st >= 0 && st < kCam2NS) ++g_c2m.nBlend[S.st][st];
        }
        S.st = st;
        float Op[3], Oq[4];
        if (S.bl) {
            S.bt += dt;
            const float x = S.T > 0.0f ? S.bt / S.T : 1.0f;
            if (x >= 1.0f) { S.bl = false; std::memcpy(Op, Ur, sizeof Op); std::memcpy(Oq, Uq, sizeof Oq); }
            else {
                const float s = x * x * x * (x * (x * 6.0f - 15.0f) + 10.0f);   // smootherstep
                for (int i = 0; i < 3; ++i) Op[i] = S.Fp[i] + (Ur[i] - S.Fp[i]) * s;
                Cam2Slerp(S.Fq, Uq, s, Oq);
                const float ol = engine::math::Length(Op);
                if (dl < ol - 0.02f && ol > 1e-3f) { for (int i = 0; i < 3; ++i) Op[i] *= dl / ol; ++g_c2m.nInward; }   // never farther out than the live camera
            }
        } else { std::memcpy(Op, Ur, sizeof Op); std::memcpy(Oq, Uq, sizeof Oq); }
        // per-source metrics: the shown step relative to our body, then the 30 s summary
        {
            const float ed = Cam2QDiff(S.Dq, Oq) * engine::math::kRadToDeg / n60;
            float ev[3] = { Op[0] - S.Dp[0], Op[1] - S.Dp[1], Op[2] - S.Dp[2] };
            const float em = engine::math::Length(ev) / n60;
            if (ed > g_c2m.maxDeg) g_c2m.maxDeg = ed;
            if (em > g_c2m.maxM) g_c2m.maxM = em;
            ++g_c2m.nFrames;
        }
        std::memcpy(S.Dp, Op, sizeof Op); std::memcpy(S.Dq, Oq, sizeof Oq);
        Cam2Summary(static_cast<uint64_t>(NowS() * 1000.0));
        const float shown[3] = { root[0] + Op[0], root[1] + Op[1], root[2] + Op[2] };
        std::memcpy(Up, shown, 12);
        std::memcpy(Uq, Oq, 16);
    }

    void Cam2Reset()
    {
        g_c2m = Cam2Metrics{};
    }

} // namespace gameplay::melee_camcont
