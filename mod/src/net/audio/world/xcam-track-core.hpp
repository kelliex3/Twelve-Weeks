#pragma once

#include "engine/core/math.hpp"

#include <cmath>
#include <cstddef>
#include <cstring>

// Pure sampling of the 2013 authored execution cameras (ext xcam_tracks.h).
//
// A track is a list of keys in PAIRED-MOVE space: `t` seconds of move time,
// camera position, look-at point, fov and roll. The ext plays them as authored
// (no springs, no pitch clamp); this core only selects the track and
// interpolates it, so the render-camera owner can consume it when the private
// track header is present. With no tracks the caller keeps the procedural
// cameras, exactly like the ext's __has_include guards.
namespace net::audio::xcam_track::core {

    struct Key {
        float t = 0.0f;
        float cam[3]{};
        float look[3]{};
        float fov = 75.0f;
        float roll = 0.0f;
        float own[3]{};
    };

    struct Track {
        const char* move = nullptr;
        int         role = 0;   // 1 attacker, 2 victim
        int         n = 0;
        const Key*  k = nullptr;
        int         cam = 0;    // camera index (0 = 1)
        int         pref = 0;   // bit k set: camera k is in the move's preferred list
        float       blendIn = 0.0f, blendOut = 0.0f;
    };

    // The track for a move / role / camera: an exact camera first, then one
    // whose preferred list carries it, then the first move+role match.
    inline int FindTrack(const Track* tracks, int n, const char* move,
                         int role, int cam) noexcept
    {
        if (!tracks || !move || n <= 0) return -1;
        int first = -1, pref = -1;
        for (int i = 0; i < n; ++i) {
            const Track& t = tracks[i];
            if (!t.move || std::strcmp(t.move, move) != 0 || t.role != role
                || !t.k || t.n <= 0)
                continue;
            if (t.cam == cam) return i;
            if (first < 0) first = i;
            if (pref < 0 && cam >= 0 && cam < 32 && (t.pref & (1 << cam)))
                pref = i;
        }
        return pref >= 0 ? pref : first;
    }

    // Linear key interpolation, clamped outside the key range.
    inline bool Sample(const Track& tr, float moveSec, float outCam[3],
                       float outLook[3], float& outFov, float& outRoll) noexcept
    {
        if (!tr.k || tr.n <= 0) return false;
        const Key* a = &tr.k[0];
        const Key* b = a;
        for (int i = 0; i < tr.n; ++i) {
            if (tr.k[i].t <= moveSec) a = &tr.k[i];
            if (tr.k[i].t >= moveSec) { b = &tr.k[i]; break; }
            b = &tr.k[i];
        }
        float u = 0.0f;
        if (b != a && b->t > a->t)
            u = (moveSec - a->t) / (b->t - a->t);
        if (u < 0.0f) u = 0.0f;
        if (u > 1.0f) u = 1.0f;
        for (int i = 0; i < 3; ++i) {
            if (outCam)  outCam[i]  = a->cam[i]  + (b->cam[i]  - a->cam[i])  * u;
            if (outLook) outLook[i] = a->look[i] + (b->look[i] - a->look[i]) * u;
        }
        outFov  = a->fov  + (b->fov  - a->fov)  * u;
        outRoll = a->roll + (b->roll - a->roll) * u;
        return true;
    }

    // The blend weight at the track's ends (ext blend_in / blend_out, 0 = not given).
    inline float BlendWeight(const Track& tr, float moveSec, float durSec) noexcept
    {
        if (!(tr.blendIn > 0.0f) && !(tr.blendOut > 0.0f)) return 1.0f;
        if (moveSec < 0.0f) moveSec = 0.0f;
        if (durSec < 0.0f) durSec = 0.0f;
        float w = 1.0f;
        if (tr.blendIn > 0.0f && moveSec < tr.blendIn)
            w = moveSec / tr.blendIn;
        if (tr.blendOut > 0.0f && moveSec > durSec - tr.blendOut)
            w = (durSec - moveSec) / tr.blendOut;
        return w < 0.0f ? 0.0f : w > 1.0f ? 1.0f : w;
    }

    // The lens-guard pull-in state (ext ClgFilter's `red`, per camera view).
    struct LensState { float red = 0.0f; };

    // ext ClgFilter's pure pull-in: the lens is kept `clear` metres off the
    // pivot (our root + 1.45 m up) along its own line, never closer than
    // kMin. `bg` = the collision fan answered, `clear` its distance (9 m when
    // stale), dt in seconds. Writes camPos and returns true when it pulled.
    inline bool LensPull(float camPos[3], const float pivot[3], float clear,
                         bool bg, float dt, LensState& st) noexcept
    {
        if (!camPos || !pivot) return false;
        constexpr float kMin = 0.35f;     // CLG_MIN
        constexpr float kTauIn = 0.06f;   // CLG_TAU_IN
        constexpr float kOutMps = 1.0f;   // CLG_OUT_MPS
        if (dt < 0.0f || dt > 0.25f) {
            dt = 0.0f;
            st.red = 0.0f;
        }
        const float d[3] = { camPos[0] - pivot[0], camPos[1] - pivot[1],
                             camPos[2] - pivot[2] };
        const float D = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (!(D > 0.05f) || D > 20.0f) return false;
        const float clearUse = clear > kMin ? clear : kMin;
        float redT = D - clearUse;
        if (redT < 0.0f) redT = 0.0f;
        if (bg && D <= 0.6f) redT = 0.0f;   // a close lens is never pulled further in
        if (redT > st.red)
            st.red += (redT - st.red) * (1.0f - std::exp(-dt / kTauIn));
        else {
            st.red -= kOutMps * dt;
            if (st.red < redT) st.red = redT;
        }
        const float maxRed = D > kMin ? D - kMin : 0.0f;
        if (st.red > maxRed) st.red = maxRed;
        if (st.red < 0.0f) st.red = 0.0f;
        const float f = (D - st.red) / D;
        camPos[0] = pivot[0] + d[0] * f;
        camPos[1] = pivot[1] + d[1] * f;
        camPos[2] = pivot[2] + d[2] * f;
        return st.red > 0.0f;
    }

    // ---- 2013 T1 melee camera rest arc (T1CameraControlMelee) ----------------
    // The authored arc table from t2r-ext.c; p 0 = close, 0.5 = mid, 1 = far.
    inline constexpr float kT1MeleeArc[26] = {
        0.790000021f, 0.119999997f, -1.94000006f, 0.980000019f, 0.349999994f,
        -0.0199999996f, 0.0f, 0.0f,
        2.00999999f, 0.600000024f, 95.2600021f, 0.319999993f, 0.270000011f,
        0.280000001f, 0.0500000007f, 0.0f, 0.0f, 0.0f,
        0.75f, 1.00999999f, -167.089996f, 1.25f, 0.379999995f, 0.430000007f,
        -108.43f, 0.0500000007f
    };
    inline constexpr float kT1PivotY = 1.3f - 0.5f - 0.3f;
    inline constexpr float kT1Pitch  = 0.5f;
    inline constexpr float kT1Fov    = 75.0f;

    inline void T1ArcBezier(const float p0[2], const float p1[2], const float p2[2],
                            const float p3[2], float t, float o[2]) noexcept
    {
        const float u = 1.0f - t;
        for (int i = 0; i < 2; ++i)
            o[i] = p0[i] * u * u * u + 3.0f * p1[i] * t * u * u
                 + 3.0f * p2[i] * t * t * u + p3[i] * t * t * t;
    }

    // cam / tgt are (back, up) relative to the pivot.
    inline void T1ArcEval(const float a[26], float p, float cam[2], float tgt[2]) noexcept
    {
        if (!a || !cam || !tgt) return;
        constexpr float k = 0.0174532925f;
        float C[7][2], T[7][2];
        C[0][0] = a[0];  C[0][1] = a[1];
        C[1][0] = C[0][0] + a[3] * std::cos(a[2] * k);
        C[1][1] = C[0][1] + a[3] * std::sin(a[2] * k);
        C[3][0] = a[8];  C[3][1] = a[9];
        C[2][0] = C[3][0] - a[11] * std::cos(a[10] * k);
        C[2][1] = C[3][1] - a[11] * std::sin(a[10] * k);
        C[4][0] = C[3][0] + a[12] * std::cos(a[10] * k);
        C[4][1] = C[3][1] + a[12] * std::sin(a[10] * k);
        C[6][0] = a[18]; C[6][1] = a[19];
        C[5][0] = C[6][0] - a[21] * std::cos(a[20] * k);
        C[5][1] = C[6][1] - a[21] * std::sin(a[20] * k);
        T[0][0] = -a[5]; T[0][1] = a[4];
        T[1][0] = T[0][0] + a[7] * std::cos(a[6] * k);
        T[1][1] = T[0][1] + a[7] * std::sin(a[6] * k);
        T[3][0] = -a[14]; T[3][1] = a[13];
        T[2][0] = T[3][0] - a[16] * std::cos(a[15] * k);
        T[2][1] = T[3][1] - a[16] * std::sin(a[15] * k);
        T[4][0] = T[3][0] + a[17] * std::cos(a[15] * k);
        T[4][1] = T[3][1] + a[17] * std::sin(a[15] * k);
        T[6][0] = -a[23]; T[6][1] = a[22];
        T[5][0] = T[6][0] - a[25] * std::cos(a[24] * k);
        T[5][1] = T[6][1] - a[25] * std::sin(a[24] * k);
        p = p < 0.0f ? 0.0f : p > 1.0f ? 1.0f : p;
        const int s = p > 0.5f ? 3 : 0;
        const float t = p > 0.5f ? (p - 0.5f) * 2.0f : p * 2.0f;
        T1ArcBezier(C[s], C[s + 1], C[s + 2], C[s + 3], t, cam);
        T1ArcBezier(T[s], T[s + 1], T[s + 2], T[s + 3], t, tgt);
    }

    // ext IcamSmooth: clamped smoothstep.
    inline float IcamSmooth(float x) noexcept
    {
        x = x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x;
        return x * x * (3.0f - 2.0f * x);
    }

    // ext XcamBlend2: the 2013 camera blend curve (a raised sine eased into
    // smoothstep).
    inline float XcamBlend2(float u) noexcept
    {
        u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
        const float a = 0.19634954f, s0 = 0.19509032f, s1 = 0.98078528f;   // pi/16, sin, sin(7pi/16)
        float s = (std::sin(a + u * 6.0f * a) - s0) / (s1 - s0);
        s = s < 0.0f ? 0.0f : s > 1.0f ? 1.0f : s;
        return -2.0f * s * s * s + 3.0f * s * s;
    }

    // The camera's blend weight at `elapsedFrames` (1/60 s units): blend in from
    // the first shown frame (a cut when bin < 0.5), blend out over the tail.
    inline float BlendPhase(float elapsedFrames, float showFrames, float hitchFrames,
                            float binFrames, float boutFrames, float durFrames,
                            bool t2in, bool longBlend) noexcept
    {
        float in = 1.0f;
        if (binFrames > 0.5f) {
            const float u = (elapsedFrames - hitchFrames - showFrames) / binFrames;
            in = (t2in || longBlend) ? IcamSmooth(u) : XcamBlend2(u);
        }
        float out = 1.0f;
        const float remain = durFrames - elapsedFrames;
        if (boutFrames > 0.5f && remain < boutFrames)
            out = IcamSmooth(remain / boutFrames);
        if (out < 0.0f) out = 0.0f;
        return in < out ? in : out;
    }

    // The camera's phase across a move: starts once, blends in, ends after its
    // duration (the timing skeleton of XcamStart).
    struct PhaseState {
        bool     started = false;
        uint64_t startF = 0, showF = 0;
        float    hitchF = 0.0f;
        float    durF = 0.0f;
        float    binF = 18.0f, boutF = 90.0f;
        bool     t2in = false, longBlend = false;
    };
    struct PhaseOut {
        float weight = 0.0f;
        bool  active = false, ended = false;
    };

    inline PhaseOut PhaseStep(PhaseState& st, uint64_t frame, bool wantStart,
                              float durSec, bool t2in = false,
                              bool longBlend = false) noexcept
    {
        PhaseOut o;
        if (wantStart && !st.started) {
            st.started = true;
            st.startF = frame;
            st.showF = frame;
            st.durF = (durSec > 0.0f ? durSec : 3.0f) * 60.0f;
            st.t2in = t2in;
            st.longBlend = longBlend;
        }
        if (!st.started) return o;
        const float el = static_cast<float>(frame - st.startF);
        if (el > st.durF) {
            st = PhaseState{};
            o.ended = true;
            return o;
        }
        o.active = true;
        o.weight = BlendPhase(el, static_cast<float>(st.showF - st.startF),
                              st.hitchF, st.binF, st.boutF, st.durF,
                              st.t2in, st.longBlend);
        return o;
    }

    // ext XcamK: a frame-rate independent smoothing factor (f per 60 fps frame).
    inline float SmoothK(float f, float dt) noexcept
    {
        if (!(f > 0.0f) || !(dt > 0.0f)) return 0.0f;
        if (f >= 1.0f) return 1.0f;
        return 1.0f - std::pow(1.0f - f, dt * 60.0f);
    }

    // ext XvWrap: degrees into (-180, 180], rejection for NaN / huge input.
    inline float WrapDeg(float a) noexcept
    {
        if (!(a == a) || a > 1e6f || a < -1e6f) return 0.0f;
        if (a > 180.0f || a <= -180.0f) {
            a = std::fmod(a, 360.0f);
            if (a > 180.0f) a -= 360.0f;
            else if (a <= -180.0f) a += 360.0f;
        }
        return a;
    }

    // ext XcamSpring: one scalar spring step (implicit Euler with the
    // polynomial damping the framing uses).
    inline void CritSpring(float& x, float& v, float k, float dt) noexcept
    {
        const float kd = k * dt;
        const float e = 1.0f / (1.0f + kd + 0.48f * kd * kd + 0.235f * kd * kd * kd);
        const float f = (v + k * x) * dt;
        v = (v - k * f) * e;
        x = (x + f) * e;
    }

    // ---- procedural victim framing (ext XcamVictimFrame's geometry) ----------
    struct VictimFrame {
        float A[3]{}, V[3]{};      // smoothed attacker / victim chest points
        float u[2]{ 0.0f, 1.0f };  // the pair line, horizontal
        float yaw = 0.0f, yawVel = 0.0f, R = 2.2f;
        int   side = 1;
        bool  init = false;
    };
    struct VictimInput {
        float attChest[3]{}, vicChest[3]{}, attPelvis[3]{}, vicPelvis[3]{};
        float dt = 0.0f, t = 0.0f;
        float startYawDeg = 0.0f;
        float sideDeg = 30.0f;      // XV_SIDE_DEG
        float minY = -1.0e9f;       // owner's camera floor
    };
    struct VictimOut { float pos[3]{}, look[3]{}; float d = 0.0f; };

    inline void VictimFrameStep(VictimFrame& s, const VictimInput& in,
                                VictimOut& out) noexcept
    {
        const float ka = s.init ? SmoothK(0.2f, in.dt) : 1.0f;
        for (int i = 0; i < 3; ++i) {
            s.A[i] += (in.attChest[i] - s.A[i]) * ka;
            s.V[i] += (in.vicChest[i] - s.V[i]) * ka;
        }
        const float dx = s.V[0] - s.A[0], dz = s.V[2] - s.A[2];
        const float d = std::sqrt(dx * dx + dz * dz);
        const float px = in.vicPelvis[0] - in.attPelvis[0];
        const float pz = in.vicPelvis[2] - in.attPelvis[2];
        const float dp = std::sqrt(px * px + pz * pz);
        float trust = (dp - 0.35f) / 0.6f;
        trust = trust < 0.0f ? 0.0f : trust > 1.0f ? 1.0f : trust;
        if (!s.init) {
            if (dp > 0.35f) {
                s.u[0] = px / dp;
                s.u[1] = pz / dp;
            } else {
                const float y = in.startYawDeg * ::engine::math::kDegToRad;
                s.u[0] = std::sin(y);
                s.u[1] = std::cos(y);
            }
        } else if (trust > 0.0f && dp > 1e-4f) {
            const float kk = SmoothK(0.12f, in.dt) * trust;
            float nx = s.u[0] + (px / dp - s.u[0]) * kk;
            float nz = s.u[1] + (pz / dp - s.u[1]) * kk;
            const float nl = std::sqrt(nx * nx + nz * nz);
            if (nl > 1e-3f) { s.u[0] = nx / nl; s.u[1] = nz / nl; }
        }
        const float uyaw = std::atan2(s.u[0], s.u[1]) * ::engine::math::kRadToDeg;
        if (!s.init) {
            s.yaw = in.startYawDeg;
            s.yawVel = 0.0f;
            s.side = WrapDeg(in.startYawDeg - uyaw) >= 0.0f ? 1 : -1;
            s.R = 2.2f;
            s.init = true;
        }
        constexpr float kDeadband = 8.0f;   // XV_DEADBAND
        const float target = WrapDeg(uyaw + static_cast<float>(s.side) * in.sideDeg);
        {
            const float err = WrapDeg(target - s.yaw);
            const float ab = std::fabs(err);
            const float e2 = ab <= kDeadband ? 0.0f
                : err - (err > 0.0f ? kDeadband : -kDeadband);
            float x = -e2;
            CritSpring(x, s.yawVel, in.t < 0.5f ? 3.0f : 4.5f, in.dt);
            s.yaw = WrapDeg(s.yaw + e2 + x);
        }
        float rt = 2.0f + 0.4f * d;
        rt = rt < 2.2f ? 2.2f : rt > 3.2f ? 3.2f : rt;
        s.R += (rt - s.R) * SmoothK(0.08f, in.dt);

        out.d = d;
        const float F[3] = { (s.V[0] + s.A[0]) * 0.5f,
                             (s.V[1] + s.A[1]) * 0.5f,
                             (s.V[2] + s.A[2]) * 0.5f };
        const float yr = s.yaw * ::engine::math::kDegToRad;
        out.pos[0] = F[0] + std::sin(yr) * s.R;
        out.pos[1] = F[1] + 0.45f;
        if (out.pos[1] < in.minY) out.pos[1] = in.minY;
        out.pos[2] = F[2] + std::cos(yr) * s.R;
        out.look[0] = F[0];
        out.look[1] = F[1] - 0.1f;
        out.look[2] = F[2];
    }

    // ext CcgSpring: critically damped 3-vector spring to zero with a speed
    // cap, sub-stepped at <= 1/120 s. The camera cut guard's residual.
    inline constexpr float kResidualOmega = 9.0f;    // CCG_OMEGA rad/s
    inline constexpr float kResidualRate  = 4.36f;   // CCG_RES_RATE rad/s cap
    inline constexpr float kResidualMps   = 3.0f;    // CCG_RES_MPS m/s cap

    inline void ResidualSpring(float x[3], float v[3], float dt, float vmax,
                               float omega = kResidualOmega) noexcept
    {
        if (!x || !v || !(dt > 0.0f)) return;
        int n = static_cast<int>(dt * 120.0f) + 1;
        if (n > 32) n = 32;
        const float h = dt / static_cast<float>(n);
        for (int s = 0; s < n; ++s) {
            for (int i = 0; i < 3; ++i)
                v[i] += (-2.0f * omega * v[i] - omega * omega * x[i]) * h;
            const float vl = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
            if (vl > vmax)
                for (int i = 0; i < 3; ++i) v[i] *= vmax / vl;
            for (int i = 0; i < 3; ++i) x[i] += v[i] * h;
        }
    }

    // ext's settle test: zero both when the residual is tiny.
    inline bool ResidualSettled(float x[3], float v[3]) noexcept
    {
        if (!x || !v) return true;
        const float xl = std::sqrt(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);
        const float vl = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        if (xl < 0.0005f && vl < 0.01f) {
            for (int i = 0; i < 3; ++i) x[i] = v[i] = 0.0f;
            return true;
        }
        return false;
    }

    // The cut guard's per-frame limits (ext CCG_*), scaled by dt above 60 fps.
    struct CutGuardLimits {
        float ourDeg = 0, ourM = 0, engDeg = 0, engM = 0;
        float glitchDeg = 0, glitchM = 0, inwardMax = 0;
        bool  duel = false;
    };
    inline constexpr float kCcgOurDeg    = 8.0f;
    inline constexpr float kCcgOurRate   = 480.0f;
    inline constexpr float kCcgOurM      = 0.15f;
    inline constexpr float kCcgOurMps    = 4.0f;
    inline constexpr float kCcgEngDeg    = 10.0f;
    inline constexpr float kCcgEngRate   = 600.0f;
    inline constexpr float kCcgEngM      = 0.25f;
    inline constexpr float kCcgEngMps    = 4.0f;
    inline constexpr float kCcgGlitchDeg = 35.0f;
    inline constexpr float kCcgGlitchM   = 1.2f;
    inline constexpr float kCcgInwardMax = 1.2f;

    inline CutGuardLimits LimitsFor(float dt, bool duel) noexcept
    {
        CutGuardLimits l;
        l.duel = duel;
        const float f60 = dt * 60.0f < 1.0f ? 1.0f : dt * 60.0f;
        l.ourDeg = kCcgOurDeg > kCcgOurRate * dt ? kCcgOurDeg : kCcgOurRate * dt;
        l.ourM   = kCcgOurM   > kCcgOurMps * dt ? kCcgOurM   : kCcgOurMps * dt;
        l.engDeg = duel ? (kCcgEngDeg > kCcgEngRate * dt ? kCcgEngDeg : kCcgEngRate * dt)
                        : kCcgGlitchDeg * f60;
        l.engM   = duel ? (kCcgEngM > kCcgEngMps * dt ? kCcgEngM : kCcgEngMps * dt)
                        : kCcgGlitchM * f60;
        l.glitchDeg = kCcgGlitchDeg;
        l.glitchM = kCcgGlitchM;
        l.inwardMax = kCcgInwardMax;
        return l;
    }

    struct CutGuardClass {
        bool engRotOk = false, engPosOk = false, engJump = false, glitch = false;
    };

    // ext's attribution: the engine's step is allowed motion unless it is a
    // jump; an inward collision pull-in passes within the inward limit.
    inline CutGuardClass Classify(float engRotDeg, float engPosM, bool inward,
                                  bool inExcursion,
                                  const CutGuardLimits& l) noexcept
    {
        CutGuardClass c;
        c.engRotOk = engRotDeg <= l.engDeg;
        c.engPosOk = engPosM <= l.engM
            || (inward && engPosM < l.inwardMax && !inExcursion);
        if (!c.engRotOk) c.engPosOk = false;   // an engine cut: its position goes with it
        c.engJump = !c.engRotOk || !c.engPosOk;
        c.glitch = c.engJump && !l.duel;
        return c;
    }

    // ext's absorb of a rotation residual: R' * U == sa * R * Uprev, so the
    // shown camera keeps following the allowed engine step while the residual
    // is re-expressed in the new frame.
    inline void AbsorbRotation(float rr[3], const float allowedStep[4],
                               const float shownPrev[4], const float shown[4]) noexcept
    {
        if (!rr || !allowedStep || !shownPrev || !shown) return;
        float R[4], t1[4], t2[4], sc[4], Rn[4];
        ::engine::math::RotVecToQuat(rr, R);
        ::engine::math::QMul(allowedStep, R, t1);
        ::engine::math::QMul(t1, shownPrev, t2);
        ::engine::math::QConj(shown, sc);
        ::engine::math::QMul(t2, sc, Rn);
        if (!::engine::math::QNormalize(Rn)) return;
        ::engine::math::QuatToRotVec(Rn, rr);
    }

    // The displayed camera: the residual applied to the raw output.
    inline void ComposeDisplayed(const float rawPos[3], const float rawQuat[4],
                                 const float rp[3], const float rr[3],
                                 float outPos[3], float outQuat[4]) noexcept
    {
        static const float kZero[3] = { 0, 0, 0 };
        float R[4];
        ::engine::math::RotVecToQuat(rr ? rr : kZero, R);
        if (rawQuat) ::engine::math::QMul(R, rawQuat, outQuat);
        else if (outQuat) { outQuat[0] = outQuat[1] = outQuat[2] = 0; outQuat[3] = 1; }
        if (outQuat) ::engine::math::QNormalize(outQuat);
        if (outPos && rawPos)
            for (int i = 0; i < 3; ++i) outPos[i] = rawPos[i] + (rp ? rp[i] : 0.0f);
    }

    // ext v5-cam4 r3's final inward limit: in a duel the shown lens comes in
    // toward the pivot by at most ~0.10 m per 60 fps frame, unless the spot it
    // would stay on is no longer clear (then it must cut, not ease). Adjusts
    // the position residual and returns true when it eased.
    inline bool InwardLimit(float rp[3], const float shown[3],
                            const float shownPrev[3], const float pivot[3],
                            float dt, bool wantedClear) noexcept
    {
        if (!rp || !shown || !shownPrev || !pivot) return false;
        float a[3], b[3];
        for (int i = 0; i < 3; ++i) {
            a[i] = shown[i] + rp[i] - pivot[i];
            b[i] = shownPrev[i] - pivot[i];
        }
        const float la = std::sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
        const float lb = std::sqrt(b[0] * b[0] + b[1] * b[1] + b[2] * b[2]);
        float lim = 6.0f * dt;
        if (lim < 0.10f) lim = 0.10f;
        if (!(lb > 0.2f && la > 0.05f && la < lb - lim)) return false;
        if (!wantedClear) return false;   // inside a surface: cut instead
        const float f = (lb - lim) / la;
        for (int i = 0; i < 3; ++i) rp[i] += a[i] * (f - 1.0f);
        return true;
    }

    inline constexpr int kCutHoldFrames = 5;   // CCG_HOLD_FRAMES

    // One frame of the cut guard's residual: a glitch-size engine jump arms
    // the hold, during which the residual is frozen (velocity zeroed); after
    // it the spring eases the residual back.
    inline void ResidualStep(float x[3], float v[3], int& hold, float dt,
                             float vmax, bool glitch) noexcept
    {
        if (glitch) hold = kCutHoldFrames;
        if (hold > 0) {
            --hold;
            if (v) v[0] = v[1] = v[2] = 0.0f;
            return;
        }
        ResidualSpring(x, v, dt, vmax);
        ResidualSettled(x, v);
    }

    // ext S44hFilter (melee_spcam.c ps44 R7): keep the duel lens out of our
    // live head. `cam` is the camera locator {pos3, quat4, ...}, `head` the
    // live head position, `weight` the duel framing weight and `fresh` the
    // head-sample age gate. Writes position + orientation and returns true
    // when it moved the camera; other locator fields are left to the caller.
    inline bool HeadFloor(float cam[8], const float head[3], float weight,
                          bool fresh) noexcept
    {
        if (!fresh || !cam || !head || !(weight > 0.02f)) return false;
        constexpr float kMin = 0.75f;   // S44H_MIN
        const float rmin = kMin * (weight < 0.3f ? weight / 0.3f : 1.0f);
        float d[3] = { cam[0] - head[0], cam[1] - head[1], cam[2] - head[2] };
        const float dl = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (!(dl < rmin) || !(dl == dl)) return false;

        const float zAxis[3] = { 0, 0, -1 };   // the camera looks down -Z
        float f[3];
        ::engine::math::QRotate(cam + 4, zAxis, f);

        const float dep = rmin - dl;
        if (dl < 0.03f) {
            d[0] = -f[0];
            d[1] = 0.0f;
            d[2] = -f[2];
        } else {
            d[0] /= dl; d[1] /= dl; d[2] /= dl;
        }
        d[1] += dep / kMin * 1.2f;               // up and over: the deeper in, the higher
        const float ul = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (!(ul > 1e-3f)) return false;

        const float P[3] = { head[0] + d[0] / ul * rmin,
                             head[1] + d[1] / ul * rmin,
                             head[2] + d[2] / ul * rmin };
        for (int i = 0; i < 3; ++i)
            if (!(std::fabs(P[i]) < 1e6f)) return false;

        // re-aim at the point the lens looked at
        const float tg[3] = { cam[0] + f[0] * 3.0f, cam[1] + f[1] * 3.0f,
                              cam[2] + f[2] * 3.0f };
        const float fwdIn[3] = { tg[0] - P[0], tg[1] - P[1], tg[2] - P[2] };
        float fwd[3], up[3], right[3];
        ::engine::math::BasisFromForward(fwdIn, fwd, up, right);
        const float z[3] = { -fwd[0], -fwd[1], -fwd[2] };
        float q[4];
        ::engine::math::QuatFromBasis(right, up, z, q);

        cam[0] = P[0]; cam[1] = P[1]; cam[2] = P[2];
        cam[4] = q[0]; cam[5] = q[1]; cam[6] = q[2]; cam[7] = q[3];
        return true;
    }

} // namespace net::audio::xcam_track::core
