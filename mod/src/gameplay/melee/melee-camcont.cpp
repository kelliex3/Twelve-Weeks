// melee_camcont.c v5 transcribed to native engine conventions.
// CAMERA CONTINUITY: one filter on the final render camera. A source switch
// (ours or the engine's) is moved into a critically-damped residual spring
// (~0.4-0.6 s ease) instead of a one-frame cut. Opt-out `t2r-v5-no-cam.txt`
// (measure only), `t2r-cam-tp-old.txt`.
// Native `engine::render_camera` observer feeds the camera; camera-source
// globals (xcam / framing / pin / down / hand-back / hand-over) are seams.
// No raw VA, no fabricated bytes. Not runtime-verified.

#include "gameplay/melee/melee-camcont.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/melee-pullout-bridge.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/render/camera/free-camera.hpp"
#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/melee-duel-pin.hpp"
#include "gameplay/melee/melee-spcam.hpp"
#include "sid/sid.hpp"

#include <atomic>
#include <cmath>
#include <cstring>

namespace gameplay::melee_camcont {

    namespace {

        // ---- event kinds (ext CCG_E_*) ------------------------------------------------
        enum EvKind {
            kEvOurRot = 1, kEvOurPos, kEvEngRot, kEvEngPos, kEvInPass, kEvCutPass, kEvExcur,
            kEvDisp, kEvReset, kEvInEase, kEvWall,
        };

        // ---- math --------------------------------------------------------------------
        void QMul(const float* a, const float* b, float* o)
        {
            const float r[4] = {
                a[3]*b[0] + a[0]*b[3] + a[1]*b[2] - a[2]*b[1],
                a[3]*b[1] - a[0]*b[2] + a[1]*b[3] + a[2]*b[0],
                a[3]*b[2] + a[0]*b[1] - a[1]*b[0] + a[2]*b[3],
                a[3]*b[3] - a[0]*b[0] - a[1]*b[1] - a[2]*b[2]};
            std::memcpy(o, r, sizeof r);
        }
        void QConj(const float* a, float* o) { o[0] = -a[0]; o[1] = -a[1]; o[2] = -a[2]; o[3] = a[3]; }
        bool QNorm(float* q)
        {
            const float l = ::sqrtf(q[0]*q[0] + q[1]*q[1] + q[2]*q[2] + q[3]*q[3]);
            if (!(l > 0.5f) || !(l < 2.0f)) return false;
            for (int i = 0; i < 4; ++i) q[i] /= l;
            return true;
        }
        float QAng(const float* q)
        {
            const float v = ::sqrtf(q[0]*q[0] + q[1]*q[1] + q[2]*q[2]);
            const float w = ::fabsf(q[3]);
            return 2.0f * ::atan2f(v, w);
        }
        void Q2Rv(const float* q0, float* rv)
        {
            float q[4] = { q0[0], q0[1], q0[2], q0[3] };
            if (q[3] < 0.0f) for (int i = 0; i < 4; ++i) q[i] = -q[i];
            const float v = ::sqrtf(q[0]*q[0] + q[1]*q[1] + q[2]*q[2]);
            if (v < 1e-7f) { rv[0] = rv[1] = rv[2] = 0.0f; return; }
            const float a = 2.0f * ::atan2f(v, q[3]) / v;
            rv[0] = q[0]*a; rv[1] = q[1]*a; rv[2] = q[2]*a;
        }
        void Rv2Q(const float* rv, float* q)
        {
            const float a = ::sqrtf(rv[0]*rv[0] + rv[1]*rv[1] + rv[2]*rv[2]);
            if (a < 1e-7f) {
                q[0] = rv[0]*0.5f; q[1] = rv[1]*0.5f; q[2] = rv[2]*0.5f; q[3] = 1.0f;
                QNorm(q);
                return;
            }
            const float s = ::sinf(a*0.5f) / a;
            q[0] = rv[0]*s; q[1] = rv[1]*s; q[2] = rv[2]*s; q[3] = ::cosf(a*0.5f);
        }
        float Len3(const float* v) { return ::sqrtf(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]); }
        void QRot(const float* q, const float* v, float* o)
        {
            const float t[3] = { 2.0f*(q[1]*v[2]-q[2]*v[1]), 2.0f*(q[2]*v[0]-q[0]*v[2]), 2.0f*(q[0]*v[1]-q[1]*v[0]) };
            o[0] = v[0] + q[3]*t[0] + (q[1]*t[2] - q[2]*t[1]);
            o[1] = v[1] + q[3]*t[1] + (q[2]*t[0] - q[0]*t[2]);
            o[2] = v[2] + q[3]*t[2] + (q[0]*t[1] - q[1]*t[0]);
        }

        void Spring(float* x, float* v, float dt, float vmax)
        {
            int n = static_cast<int>(dt * 120.0f) + 1;
            if (n > 32) n = 32;
            const float h = dt / static_cast<float>(n);
            for (int s = 0; s < n; ++s) {
                for (int i = 0; i < 3; ++i)
                    v[i] += (-2.0f * kOmega * v[i] - kOmega * kOmega * x[i]) * h;
                const float vl = Len3(v);
                if (vl > vmax) for (int i = 0; i < 3; ++i) v[i] *= vmax / vl;
                for (int i = 0; i < 3; ++i) x[i] += v[i] * h;
            }
        }

        // ---- camera sources (ext ccg_src): what changed on this frame ---------------
        struct Src {
            uint8_t path = 0, xon = 0, auth = 0, ho = 0, gdn = 0, ehb = 0, spok = 0, out = 0;
            float xw = 0, sw = 0, yw = 0, pw = 0;
        };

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
        bool SpmHandover() { return XcamOn() && SpmW() > 0.02f; }    // framing -> takedown camera
        bool DownCamOn() { return net::match::downed::IsDown(); }     // the down camera runs on a downed body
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
        bool FcamOn() { return false; }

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

        // ---- per-view state ---------------------------------------------------------
        struct View {
            int ok = 0, hold = 0, exc = 0, excN = 0, tpn = 0;
            double t = 0.0;
            float ep[3] = {}, eq[4] = {0,0,0,1}, tp[3] = {}, tq[4] = {0,0,0,1}, up[3] = {}, uq[4] = {0,0,0,1};
            float root[3] = {}, rp[3] = {}, vp[3] = {}, rr[3] = {}, vr[3] = {};
            float dp[3] = {}, dq[4] = {0,0,0,1}, exp_[3] = {}, exq[4] = {0,0,0,1}, exroot[3] = {};
            float tpd[3] = {}, rin[3] = {};
            int32_t tpseq = 0;
            Src src;
        };
        View gS[2];

        // 30 s metrics (render thread accumulates; tearing is harmless).
        std::atomic<float> gDispDeg{0}, gDispM{0}, gRawDeg{0}, gRawM{0}, gResDeg{0}, gResM{0};
        std::atomic<uint32_t> gNFrames{0}, gNDisp{0}, gNRaw{0}, gNOurR{0}, gNOurP{0}, gNEngR{0}, gNEngP{0},
            gNIn{0}, gNCut{0}, gNExc{0}, gNHold{0}, gNInEase{0}, gNWall{0};
        uint64_t gSumAt = 0;

        // cam-tp: the own-body teleport the camera must follow smoothly.
        float gTp[3] = {};
        std::atomic<int32_t> gTpSeq{0};
        std::atomic<uint32_t> gTpN{0};
        bool gTpOff = false;

        double NowS() { const double m = engine::frame::NowMs(); return m > 0.0 ? m / 1000.0 : 0.0; }

        // our root (head pivot at +1.5 m).
        bool RootPos(float p[3])
        {
            const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
            p[0] = t.Position.x; p[1] = t.Position.y; p[2] = t.Position.z;
            return std::isfinite(p[0] + p[1] + p[2]);
        }

    } // namespace

    bool Enabled() { return !engine::flag::Present("t2r-v5-no-cam.txt"); }

    namespace {
        // Under the 2013 execution cameras the image tilted 20-45 deg: clamp the shown
        // execution camera's roll (its right axis out of the horizontal, about the view
        // axis) to +-kS41RollMax (ext s41_roll).
        void RollClamp(float q[4])
        {
            if (!QNorm(q)) return;
            static const float Z[3] = { 0, 0, 1 }, X[3] = { 1, 0, 0 };
            float f[3], rg[3];
            QRot(q, Z, f);
            QRot(q, X, rg);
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
                const float qr[4] = { f[0] * sn, f[1] * sn, f[2] * sn, ::cosf(hh) }, o[4], g2[3];
                QMul(qr, q, o);
                if (!QNorm(o)) continue;
                QRot(o, X, g2);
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

        // ==== v5-cam2: ONE duel camera - a state switch is blended over SP's time ====
        // cam2_filter's core (tools/ext/melee_camcont.c): classify the camera state,
        // and when it changes while the shown camera would step, blend the last shown
        // camera (relative to our head) into the new state's live camera with a
        // smootherstep; a duel engine jump inside one state blends over kCam2EngS; a
        // >90 deg flip is taken back into a held correction. The ext's per-source
        // weights come from the native camera owners; its event ring is replaced by a
        // direct 30 s summary on the game thread.
        enum Cam2State : int { kCam2G, kCam2F, kCam2P, kCam2X, kCam2H, kCam2D, kCam2NS };
        inline constexpr float kCam2SwDeg = 3.0f;   // CAM2_SW_DEG
        inline constexpr float kCam2SwM   = 0.08f;  // CAM2_SW_M
        inline constexpr float kCam2EngDeg = 10.0f; // CAM2_ENG_DEG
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
            float d = ::fabsf(a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3]);
            d = d > 1.0f ? 1.0f : d;
            return 2.0f * ::acosf(d);
        }
        void Cam2Slerp(const float* a, const float* b, float s, float* o)
        {
            float ac[4], d[4], rv[3];
            QConj(a, ac);
            QMul(b, ac, d);
            QNorm(d);
            Q2Rv(d, rv);
            for (int i = 0; i < 3; ++i) rv[i] *= s;
            Rv2Q(rv, d);
            QMul(d, a, o);
            QNorm(o);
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
                (rok && Len3(rstep) > 2.0f);
            if (reset) {
                S.ok = true; S.st = st; S.bl = false;
                std::memcpy(S.Dp, Ur, sizeof Ur); std::memcpy(S.Dq, Uq, sizeof Uq);
                std::memcpy(S.Lp, Ur, sizeof Ur); std::memcpy(S.Lq, Uq, sizeof Uq);
                S.lok = true;
                std::memcpy(S.root, root, sizeof root);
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
                    const float sy = ::remainderf(ya - S.ly, 6.2831853f);
                    const float sp = hl > 0.6f && S.lhl > 0.6f ? ::remainderf(pa - S.lpa, 6.2831853f) : 0.0f;
                    int ry = ::fabsf(sy) > 1.5707963f, rp = ::fabsf(sp) > 1.5707963f;
                    if (ry || rp) {   // not when the live lens itself jumped (a teleport)
                        const float jw[3] = { Up[0] - S.Lw[0], Up[1] - S.Lw[1], Up[2] - S.Lw[2] };
                        if (S.wok && Len3(jw) > 2.0f) ry = rp = 0;
                    }
                    if (ry) { S.yc = ::remainderf(S.yc - (sy > 0.0f ? 3.14159265f : -3.14159265f), 6.2831853f); if (::fabsf(S.yc) < 1e-3f) S.yc = 0.0f; ++g_c2m.nFlip; }
                    if (rp) { S.pc = ::remainderf(S.pc - sp, 6.2831853f); ++g_c2m.nFlip; }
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
                QMul(ry, Uq, o);
                QNorm(o);
                std::memcpy(Uq, o, sizeof o);
            }
            if (S.pc != 0.0f) {
                const float sn = ::sinf(S.pc), cs = ::cosf(S.pc), x = Ur[0], z = Ur[2];
                Ur[0] = x * cs + z * sn;
                Ur[2] = -x * sn + z * cs;
            }
            const float dv[3] = { Ur[0] - S.Dp[0], Ur[1] - S.Dp[1], Ur[2] - S.Dp[2] };
            const float sm = Len3(dv), sd = Cam2QDiff(S.Dq, Uq) * 57.29578f;
            const float dl = Len3(Ur), dd = Len3(S.Dp);
            const bool inward = dl < dd - 0.05f && sd < kCam2SwDeg;
            float jsd = sd, jsm = sm;
            bool jin = inward;
            {
                const float lv[3] = { Ur[0] - S.Lp[0], Ur[1] - S.Lp[1], Ur[2] - S.Lp[2] };
                if (S.lok) { jsm = Len3(lv); jsd = Cam2QDiff(S.Lq, Uq) * 57.29578f; jin = dl < Len3(S.Lp) - 0.05f && jsd < kCam2SwDeg; }
                std::memcpy(S.Lp, Ur, sizeof Ur); std::memcpy(S.Lq, Uq, sizeof Uq); S.lok = true;
            }
            int trig = 0, eng = 0;
            if (st != S.st) {
                if (!inward && (sd > kCam2SwDeg || sm > kCam2SwM)) trig = 1;
            } else if (!jin && (jsd > kCam2EngDeg * n60 || jsm > kCam2EngM * n60)) {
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
                    const float ol = Len3(Op);
                    if (dl < ol - 0.02f && ol > 1e-3f) { for (int i = 0; i < 3; ++i) Op[i] *= dl / ol; ++g_c2m.nInward; }   // never farther out than the live camera
                }
            } else { std::memcpy(Op, Ur, sizeof Op); std::memcpy(Oq, Uq, sizeof Oq); }
            // per-source metrics: the shown step relative to our body, then the 30 s summary
            {
                const float ed = Cam2QDiff(S.Dq, Oq) * 57.29578f / n60;
                float ev[3] = { Op[0] - S.Dp[0], Op[1] - S.Dp[1], Op[2] - S.Dp[2] };
                const float em = Len3(ev) / n60;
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

        // ==== v5 lens guard (clg_filter): the LAST camera stage pulls the lens in
        // front of any surface between our head and it. Ray fan radius 0.20 m,
        // eased in 60 ms / out 1 m/s; the pair partner is never a wall. ====
        inline constexpr float kClgR = 0.20f, kClgStart = 0.30f, kClgMin = 0.35f;
        inline constexpr float kClgTauIn = 0.06f, kClgOutMps = 1.0f;
        inline constexpr float kClgBodyExt = 0.45f, kClgBodyMax = 0.45f;
        inline constexpr float kClgBodyR = 0.37f, kClgHeadR = 0.29f;
        inline constexpr int   kClgNr = 5;

        struct Clg {
            bool     on = false, off = false, bg = true, pok = false;
            float    clear = 9.0f;
            uint64_t clearMs = 0;
            float    px = 0, py = 0, pz = 0;
            float    red = 0, sh = 0, bo = 0, sdir[2] = { 1, 0 };
            uint64_t job[kClgNr] = {};
            float    cs[kClgNr][3] = {}, ce[kClgNr][3] = {}, dir[3] = {};
            int      njob = 0;
            float    in[3] = {};
            uint64_t inSeq = 0, kickSeq = 0;
            bool     bodOk = false;
            float    bod[4][3] = {};   // root, pelvis, chest, head of our body
        };
        Clg g_clg;

        float SegDist(const float p[3], const float a[3], const float b[3])
        {
            float ab[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
            float ap[3] = { p[0] - a[0], p[1] - a[1], p[2] - a[2] };
            const float den = ab[0]*ab[0] + ab[1]*ab[1] + ab[2]*ab[2];
            float t = den > 1e-6f ? (ap[0]*ab[0] + ap[1]*ab[1] + ap[2]*ab[2]) / den : 0.0f;
            t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
            const float q[3] = { a[0] + ab[0]*t, a[1] + ab[1]*t, a[2] + ab[2]*t };
            const float d[3] = { p[0]-q[0], p[1]-q[1], p[2]-q[2] };
            return ::sqrtf(d[0]*d[0] + d[1]*d[1] + d[2]*d[2]);
        }

        // the lens guard's corrected position (or U unchanged when nothing applies)
        void ClgFrame(float U[3], const float rootRaw[3], float dt)
        {
            const uint64_t now = NowMs();
            if (g_clg.off) return;
            const float P[3] = { rootRaw[0], rootRaw[1] + 1.45f, rootRaw[2] };
            const float d[3] = { U[0] - P[0], U[1] - P[1], U[2] - P[2] };
            const float D = Len3(d);
            if (!(D > 0.05f) || D > 20.0f) return;
            std::memcpy(g_clg.in, U, 12);
            ++g_clg.inSeq;

            // drain the fan of the previous frame
            if (g_clg.njob) {
                float cl = 9.0f;
                int got = 0;
                for (int i = 0; i < g_clg.njob; ++i) {
                    const float t = engine::raycast::RayT(g_clg.job[i]);
                    g_clg.job[i] = 0;
                    if (t == -2.0f) continue;
                    ++got;
                    if (t >= 0.0f && t < 1.0f) {
                        const float along = kClgStart + (g_clg.ce[i][0]-g_clg.cs[i][0]) * g_clg.dir[0]
                                          + (g_clg.ce[i][1]-g_clg.cs[i][1]) * g_clg.dir[1]
                                          + (g_clg.ce[i][2]-g_clg.cs[i][2]) * g_clg.dir[2];
                        const float a = along - kClgR;
                        if (a < cl) cl = a;
                    }
                }
                g_clg.njob = 0;
                if (got) { g_clg.clear = cl; g_clg.clearMs = now; }
            }
            // kick the fan for the lens position of this frame
            if (g_clg.inSeq != g_clg.kickSeq) {
                g_clg.kickSeq = g_clg.inSeq;
                if (D > 0.6f && D < 12.0f) {
                    for (int i = 0; i < 3; ++i) g_clg.dir[i] = d[i] / D;
                    float u[3] = { g_clg.dir[2], 0.0f, -g_clg.dir[0] };
                    const float ul = ::sqrtf(u[0]*u[0] + u[2]*u[2]);
                    if (ul > 0.05f) { u[0] /= ul; u[2] /= ul; } else { u[0] = 1.0f; u[2] = 0.0f; }
                    const float vv[3] = { u[1]*g_clg.dir[2] - u[2]*g_clg.dir[1], u[2]*g_clg.dir[0] - u[0]*g_clg.dir[2], u[0]*g_clg.dir[1] - u[1]*g_clg.dir[0] };
                    static const float so[kClgNr][2] = { {0,0}, {1,0}, {-1,0}, {0,1}, {0,-1} };
                    for (int i = 0; i < kClgNr; ++i) {
                        const float ox = so[i][0] * 0.7f * kClgR, oy = so[i][1] * 0.7f * kClgR;
                        for (int c = 0; c < 3; ++c) {
                            const float off = u[c] * ox + vv[c] * oy;
                            g_clg.cs[i][c] = P[c] + g_clg.dir[c] * kClgStart + off;
                            g_clg.ce[i][c] = U[c] + g_clg.dir[c] * (kClgR + kClgBodyExt) + off;
                        }
                        g_clg.job[i] = engine::raycast::KickWorldRay(
                            Vector3{ g_clg.cs[i][0], g_clg.cs[i][1], g_clg.cs[i][2] },
                            Vector3{ g_clg.ce[i][0], g_clg.ce[i][1], g_clg.ce[i][2] },
                            engine::raycast::kMaskShot, SID("player"));
                    }
                    g_clg.njob = kClgNr;
                }
            }
            const bool cfresh = now - g_clg.clearMs < 250;
            const float clear = cfresh ? g_clg.clear : 9.0f;
            float redT = D - (clear > kClgMin ? clear : kClgMin);
            if (redT < 0.0f) redT = 0.0f;
            if (redT > g_clg.red) g_clg.red += (redT - g_clg.red) * (1.0f - ::expf(-dt / kClgTauIn));
            else { g_clg.red -= kClgOutMps * dt; if (g_clg.red < redT) g_clg.red = redT; }
            const float maxred = D > kClgMin ? D - kClgMin : 0.0f;
            if (g_clg.red > maxred) g_clg.red = maxred;
            const float f = (D - g_clg.red) / D;
            float L[3] = { P[0] + d[0]*f, P[1] + d[1]*f, P[2] + d[2]*f };
            // own body: the capsules root -> pelvis -> chest -> head
            float boT = 0.0f;
            if (g_clg.bg && g_clg.bodOk) {
                const float room = (cfresh ? clear : D + kClgBodyExt) - (D - g_clg.red);
                const float bmx = room > kClgBodyMax ? kClgBodyMax : room;
                const float od[3] = { d[0]/D, d[1]/D, d[2]/D };
                const float* b0 = g_clg.bod[0]; const float* b1 = g_clg.bod[1];
                const float* b2 = g_clg.bod[2]; const float* b3 = g_clg.bod[3];
                const float top[3] = { b3[0], b3[1] + 0.12f, b3[2] };
                for (float t = 0.0f; t <= bmx + 1e-3f; t += 0.03f) {
                    const float Q[3] = { L[0] + od[0]*t, L[1] + od[1]*t, L[2] + od[2]*t };
                    if (SegDist(Q, b3, top) < kClgHeadR || SegDist(Q, b2, b3) < kClgBodyR ||
                        SegDist(Q, b1, b2) < kClgBodyR || SegDist(Q, b0, b1) < kClgBodyR) continue;
                    boT = t; break;
                }
            }
            if (boT > g_clg.bo) g_clg.bo += (boT - g_clg.bo) * (1.0f - ::expf(-dt / kClgTauIn));
            else { g_clg.bo -= kClgOutMps * dt; if (g_clg.bo < boT) g_clg.bo = boT; }
            if (!(g_clg.bo > 0.0f)) g_clg.bo = 0.0f;
            if (g_clg.red < 0.002f && g_clg.bo < 0.002f) return;
            const float od[3] = { d[0]/D, d[1]/D, d[2]/D };
            for (int i = 0; i < 3; ++i) U[i] = L[i] + od[i] * g_clg.bo;
        }

        // our body's capsule joints (root, pelvis, chest, head), read each tick
        void ClgBodies()
        {
            static const char* const J[4] = { "root", "pelvis", "spinec", "headb" };
            for (int i = 0; i < 4; ++i) {
                const uint64_t loc = LOCATOR::GET_JOINT_LOCATOR(SID("player"), SID(J[i]));
                if (!loc) { g_clg.bodOk = false; return; }
                const Vector3 p = LOCATOR::GET_LOCATOR_POSITION(loc);
                if (!std::isfinite(p.x)) { g_clg.bodOk = false; return; }
                g_clg.bod[i][0] = p.x; g_clg.bod[i][1] = p.y; g_clg.bod[i][2] = p.z;
            }
            g_clg.bodOk = true;
        }
    } // namespace

    void Filter(const float outQuat[4], const float outPos[3],
                float dt, bool inDuel, float resPos[3], float resRot[3])
    {
        resPos[0] = resPos[1] = resPos[2] = 0.0f;
        resRot[0] = resRot[1] = resRot[2] = 0.0f;
        if (!outQuat || !outPos) return;
        // the debug free camera owns the lens: every filter stands aside
        if (engine::free_camera::Active()) return;
        gTpOff = engine::flag::Present("t2r-cam-tp-old.txt");
        const bool absorb = Enabled();

        View& S = gS[0];
        float Ep[3] = { outPos[0], outPos[1], outPos[2] };
        float Eq[4] = { outQuat[0], outQuat[1], outQuat[2], outQuat[3] };
        float Up[3] = { outPos[0], outPos[1], outPos[2] };
        float Uq[4] = { outQuat[0], outQuat[1], outQuat[2], outQuat[3] };
        if (!QNorm(Eq) || !QNorm(Uq)) return;
        if (ExecShown()) RollClamp(Uq);

        float root[3] = {0, 0, 0};
        const bool rok = RootPos(root);
        const float rawRoot[3] = { root[0], root[1], root[2] };
        root[1] += 1.5f;

        // v5-cam2: one duel camera - blend a state switch of the shown camera over SP's time
        Cam2Frame(Up, Uq, root, rok, dt);

        float rin[3] = { root[0], root[1], root[2] };
        {
            float qx = 0.0f, qz = 0.0f;
            if (SpmPivot(&qx, &qz) && qx == qx && qz == qz &&
                (qx - root[0]) * (qx - root[0]) + (qz - root[2]) * (qz - root[2]) < 1.0f) {
                rin[0] = qx; rin[2] = qz;
            }
        }

        // our offset this frame
        float dp[3] = { Up[0] - Ep[0], Up[1] - Ep[1], Up[2] - Ep[2] };
        float eqc[4], dq[4];
        QConj(Eq, eqc);
        QMul(Uq, eqc, dq);
        QNorm(dq);

        const double now = NowS();
        const float fdt = S.ok ? static_cast<float>(now - S.t) : 0.0f;
        Src cs;
        Snap(cs, outPos, outPos);

        bool reset = !S.ok || fdt > 0.25f || fdt < 0.0f;
        if (!reset && rok) {
            const float rd[3] = { root[0]-S.root[0], root[1]-S.root[1], root[2]-S.root[2] };
            if (Len3(rd) > 2.0f) reset = true;
        }
        if (reset) {
            S = View{};
            S.ok = 1; S.t = now;
            std::memcpy(S.ep, Ep, 12); std::memcpy(S.eq, Eq, 16);
            std::memcpy(S.tp, dp, 12); std::memcpy(S.tq, dq, 16);
            std::memcpy(S.root, root, 12); S.src = cs;
            std::memcpy(S.dp, Up, 12); std::memcpy(S.dq, Uq, 16);
            std::memcpy(S.up, Up, 12); std::memcpy(S.uq, Uq, 16);
            std::memcpy(S.rin, rin, 12);
            return;
        }
        if (fdt < 0.0005f) return;   // another copy of the same frame's camera
        S.t = now;

        const bool duel = inDuel;
        const bool authored = XcamOn() && XcamAuthored() && !duel;
        const float f60 = fdt * 60.0f < 1.0f ? 1.0f : fdt * 60.0f;
        const float limOd = std::max(kOurDeg, kOurRate * fdt);
        const float limOm = std::max(kOurM, kOurMps * fdt);
        const float limEd = duel ? std::max(kEngDeg, kEngRate * fdt) : kGlitchDeg * f60;
        const float limEm = duel ? std::max(kEngM, kEngMps * fdt) : kGlitchM * f60;

        // ---- attribution: the step of OUR offset this frame --------------------------
        if (dq[0]*S.tq[0] + dq[1]*S.tq[1] + dq[2]*S.tq[2] + dq[3]*S.tq[3] < 0.0f)
            for (int i = 0; i < 4; ++i) dq[i] = -dq[i];
        float tqc[4], so[4];
        QConj(S.tq, tqc);
        QMul(dq, tqc, so);
        const float aO = QAng(so) * 57.2957795f;

        // ---- the engine camera's step ----------------------------------------------
        float epc[4], se[4];
        QConj(S.eq, epc);
        QMul(Eq, epc, se);
        QNorm(se);
        const float aE = QAng(se) * 57.2957795f;
        float off0[3] = { S.ep[0]-S.root[0], S.ep[1]-S.root[1], S.ep[2]-S.root[2] }, offr[3];
        QRot(se, off0, offr);
        float ue[3], de[3], rdl[3];
        for (int i = 0; i < 3; ++i) {
            ue[i] = Ep[i] - (root[i] + offr[i]);
            de[i] = Ep[i] - S.ep[i];
            rdl[i] = rok ? root[i] - S.root[i] : 0.0f;
        }
        const float mE = rok ? Len3(ue) : 0.0f;
        bool inwardE;
        {
            float c[3], e[3];
            for (int i = 0; i < 3; ++i) { c[i] = S.ep[i] - S.root[i]; e[i] = Ep[i] - root[i]; }
            inwardE = rok && Len3(e) < Len3(c) - 0.10f;
        }
        const bool inExc = S.exc > 0;
        bool engROk = aE <= limEd;
        bool engPOk = mE <= limEm || (inwardE && mE < kInwardMax && !inExc);
        bool engInEase = false;
        if (duel && absorb && engROk && engPOk && mE > limEm && inwardE) {
            float sh[3];
            for (int i = 0; i < 3; ++i) sh[i] = S.dp[i] + (rok ? root[i] - S.root[i] : 0.0f);
            if (LensClear(sh)) { engPOk = false; engInEase = true; }
        }
        if (!engROk) engPOk = false;
        const bool engJump = !engROk || !engPOk;
        const bool glitch = engJump && !duel;

        float sa[4] = { 0, 0, 0, 1 }, ma[3];
        if (engROk) std::memcpy(sa, se, 16);
        for (int i = 0; i < 3; ++i) ma[i] = engPOk ? de[i] : rdl[i];

        // ---- the raw output's step beyond the allowed motion -----------------------
        float uq[4] = { Uq[0], Uq[1], Uq[2], Uq[3] };
        if (uq[0]*S.uq[0] + uq[1]*S.uq[1] + uq[2]*S.uq[2] + uq[3]*S.uq[3] < 0.0f)
            for (int i = 0; i < 4; ++i) uq[i] = -uq[i];
        float upc[4], su[4], sac[4], sx[4], mX[3], mX2[3];
        QConj(S.uq, upc);
        QMul(uq, upc, su);
        QConj(sa, sac);
        QMul(su, sac, sx);
        float aX = QAng(sx) * 57.2957795f;
        const float aS = QAng(su) * 57.2957795f;
        if (aS < aX) { aX = aS; sa[0] = sa[1] = sa[2] = 0.0f; sa[3] = 1.0f; QConj(sa, sac); }
        for (int i = 0; i < 3; ++i) {
            mX[i] = (Up[i] - S.up[i]) - ma[i];
            mX2[i] = (Up[i] - S.up[i]) - rdl[i];
        }
        float mXl = Len3(mX);
        if (Len3(mX2) < mXl) { mXl = Len3(mX2); std::memcpy(mX, mX2, 12); std::memcpy(ma, rdl, 12); }
        {
            const float mX3[3] = { Up[0]-S.up[0], Up[1]-S.up[1], Up[2]-S.up[2] };
            if (Len3(mX3) < mXl) {
                mXl = Len3(mX3);
                std::memcpy(mX, mX3, 12);
                std::memset(ma, 0, 12);
            }
        }
        bool absR = aX > limOd, absP = mXl > limOm;

        if (authored) absR = absP = false;
        else if (absP && !engJump && !inExc && mXl < kInwardMax) {
            float a[3], b[3];
            for (int i = 0; i < 3; ++i) { a[i] = S.up[i] + ma[i] - root[i]; b[i] = Up[i] - root[i]; }
            const float al = Len3(a);
            const float along = al > 0.05f ? -(mX[0]*a[0] + mX[1]*a[1] + mX[2]*a[2]) / al : 0.0f;
            float shw[3];
            for (int i = 0; i < 3; ++i) shw[i] = S.dp[i] + ma[i];
            const bool clear = duel && absorb && aX <= 20.0f && LensClear(shw);
            if (clear && rok && Len3(b) < al - 0.10f && along > 0.7f * mXl) {
                engInEase = true;
            } else if (rok && Len3(b) < al - 0.10f && along > 0.7f * mXl) {
                absP = false;
                if (aX > 20.0f) absR = false;
            }
        }

        // excursion watch
        if (S.exc > 0) {
            ++S.excN;
            float bq[4], sb[4];
            QConj(S.exq, bq);
            QMul(Eq, bq, sb);
            QNorm(sb);
            float back[3];
            for (int i = 0; i < 3; ++i) back[i] = Ep[i] - S.exp_[i] - (root[i] - S.exroot[i]);
            if (QAng(sb) * 57.2957795f < 15.0f && Len3(back) < 0.5f) S.exc = 0;
            else if (--S.exc <= 0) S.exc = 0;
        }
        if (glitch && !S.exc) {
            std::memcpy(S.exp_, S.ep, 12); std::memcpy(S.exq, S.eq, 16); std::memcpy(S.exroot, S.root, 12);
            S.exc = 8; S.excN = 0;
        }

        if (absR || absP) {
            if (absorb) {
                if (absR) {
                    float R[4], t1[4], t2[4], ucq[4], Rn[4];
                    Rv2Q(S.rr, R);
                    QMul(sa, R, t1); QMul(t1, S.uq, t2);
                    QConj(uq, ucq); QMul(t2, ucq, Rn);
                    QNorm(Rn);
                    Q2Rv(Rn, S.rr);
                }
                if (absP) for (int i = 0; i < 3; ++i) S.rp[i] -= mX[i];
                if (glitch) S.hold = kHoldFrames;
                if (Len3(S.rp) > 4.0f) { std::memset(S.rp, 0, 12); std::memset(S.vp, 0, 12); }
            }
        }

        // cam-tp
        if (duel && absorb && !gTpOff) {
            const int32_t sq = gTpSeq.load();
            if (sq != S.tpseq) {
                S.tpseq = sq;
                for (int i = 0; i < 3; ++i) S.tpd[i] += gTp[i];
                S.tpn = 8;
            }
            if (S.tpn > 0) {
                --S.tpn;
                const float dl2 = S.tpd[0]*S.tpd[0] + S.tpd[1]*S.tpd[1] + S.tpd[2]*S.tpd[2];
                if (dl2 > 1e-6f) {
                    const float os[3] = { Up[0]-S.up[0], Up[1]-S.up[1], Up[2]-S.up[2] };
                    float f = (os[0]*S.tpd[0] + os[1]*S.tpd[1] + os[2]*S.tpd[2]) / dl2;
                    f = f < 0.0f ? 0.0f : f > 1.0f ? 1.0f : f;
                    if (f > 0.02f) for (int i = 0; i < 3; ++i) { const float a = S.tpd[i] * f; S.rp[i] -= a; S.tpd[i] -= a; }
                } else S.tpn = 0;
            } else std::memset(S.tpd, 0, 12);
        }

        // the residual eases back
        if (S.hold > 0) {
            --S.hold;
            std::memset(S.vp, 0, 12); std::memset(S.vr, 0, 12);
        } else {
            Spring(S.rr, S.vr, fdt, kResRate);
            Spring(S.rp, S.vp, fdt, kResMps);
        }
        if (!absorb) { std::memset(S.rr, 0, 12); std::memset(S.vr, 0, 12); std::memset(S.rp, 0, 12); std::memset(S.vp, 0, 12); }

        // final inward limit in a duel
        if (duel && rok && absorb) {
            float a[3], b[3], pw[3];
            for (int i = 0; i < 3; ++i) { a[i] = Up[i] + S.rp[i] - rin[i]; b[i] = S.dp[i] - S.rin[i]; pw[i] = rin[i] + b[i]; }
            const float la = Len3(a), lb = Len3(b);
            float lim = 6.0f * fdt;
            if (lim < 0.10f) lim = 0.10f;
            if (lb > 0.2f && la > 0.05f && la < lb - lim) {
                if (LensClear(pw)) {
                    const float f = (lb - lim) / la;
                    for (int i = 0; i < 3; ++i) S.rp[i] += a[i] * (f - 1.0f);
                }
            }
        }

        // publish the residual
        resPos[0] = S.rp[0]; resPos[1] = S.rp[1]; resPos[2] = S.rp[2];
        resRot[0] = S.rr[0]; resRot[1] = S.rr[1]; resRot[2] = S.rr[2];

        // the lens guard is the LAST stage: its correction is part of the displayed
        // position, so it is folded into the residual boot applies (shown = pos - residual).
        if (!g_clg.off && rok && inDuel) {
            ClgBodies();
            float U2[3] = { Up[0], Up[1], Up[2] };
            ClgFrame(U2, rawRoot, fdt > 0.0f ? fdt : 1.0f / 60.0f);
            for (int i = 0; i < 3; ++i) resPos[i] += Up[i] - U2[i];
        }

        // update the previous camera
        std::memcpy(S.ep, Ep, 12); std::memcpy(S.eq, Eq, 16);
        std::memcpy(S.tp, dp, 12); std::memcpy(S.tq, dq, 16);
        std::memcpy(S.root, root, 12);
        std::memcpy(S.up, Up, 12); std::memcpy(S.uq, Uq, 16);
        std::memcpy(S.dp, Up, 12); std::memcpy(S.dq, Uq, 16);
        std::memcpy(S.rin, rin, 12);
        S.src = cs;

        if (duel) gSumAt = static_cast<uint64_t>(now * 1000.0);
    }

    void Reset()
    {
        for (auto& v : gS) v = View{};
        gTp[0] = gTp[1] = gTp[2] = 0;
        gTpSeq = 0; gTpN = 0;
        gSumAt = 0;
    }

} // namespace gameplay::melee_camcont
