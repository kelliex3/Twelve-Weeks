#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

// Pure rules for the paired-move anti-wall shift ("pws", tools/ext/pairshift.c).
//
// Both halves' authored root paths are sampled at kKeys key times; a ring of
// kRays rays is kicked round each unique path point; hits become world-fixed
// obstacle points; a dynamic program over a kStep grid (disc of kMax, or a line
// along the wall for wall pairs) picks a per-key shift S_k that keeps both
// halves >= kRPlan from every hit while minimising |S_k| + 2|S_k - S_{k-1}|;
// verification re-reads shifted rings (up to kRounds) and applies kRVer; the
// published profile rides alongside the paired START (ap + S_0; dynamic
// D(t)=S(t)-S_0 is Catmull-Rom over the keys, t = move time / tend).
//
// Engine-free and unit-testable. The owner feeds key points and obstacle points
// (from engine::raycast) and reads a verified shift profile.

namespace net::anim::pairshift::core {

    inline constexpr int   kKeys   = 6;     // PWS_NK
    inline constexpr int   kPoints = 10;    // PWS_NP
    inline constexpr int   kRays   = 8;     // PWS_RAYS
    inline constexpr int   kHits   = 256;   // PWS_NH
    inline constexpr float kRPlan  = 0.40f; // PWS_R_PLAN
    inline constexpr float kRVer   = 0.32f; // PWS_R_VER
    inline constexpr float kMax    = 1.0f;  // PWS_MAX
    inline constexpr float kReach  = 0.95f; // PWS_REACH
    inline constexpr float kStep   = 0.10f; // PWS_STEP
    inline constexpr int   kRounds = 3;     // verification rounds
    inline constexpr int   kGrid   = 10;    // DP half-grid G
    inline constexpr int   kSlots  = 8;

    // `pws_key`: att/vic clip name hash pair.
    inline uint64_t Fnv64(const char* s) noexcept
    {
        uint64_t h = 14695981039346656037ull;
        for (; s && *s; ++s) { h ^= static_cast<unsigned char>(*s); h *= 1099511628211ull; }
        return h;
    }

    inline uint64_t Key(const char* att, const char* vic) noexcept
    {
        return Fnv64(att) * 31ull + Fnv64(vic);
    }

    struct Points {
        int   n = 0;
        float p[kPoints][3] = {};
        int   idx[kKeys][2] = {};   // per key, per half -> point index, -1 absent
    };

    // `pws_add`: dedupe (0.25 m horizontal, 0.6 m vertical), append, or merge into nearest.
    inline int Add(Points& q, const float* p) noexcept
    {
        for (int i = 0; i < q.n; ++i) {
            const float dx = q.p[i][0] - p[0], dz = q.p[i][2] - p[2];
            if (dx * dx + dz * dz < 0.25f * 0.25f && std::fabs(q.p[i][1] - p[1]) < 0.6f) return i;
        }
        if (q.n < kPoints) {
            std::memcpy(q.p[q.n], p, 12);
            return q.n++;
        }
        int best = 0; float bd = 1e9f;
        for (int i = 0; i < q.n; ++i) {
            const float dx = q.p[i][0] - p[0], dz = q.p[i][2] - p[2], d = dx * dx + dz * dz;
            if (d < bd) { bd = d; best = i; }
        }
        return best;
    }

    // `pws_shifted`: shifted copy of K for verification.
    inline Points Shifted(const Points& k, const float S[kKeys][2]) noexcept
    {
        Points v;
        for (int kk = 0; kk < kKeys; ++kk) for (int h = 0; h < 2; ++h) {
            v.idx[kk][h] = -1;
            if (k.idx[kk][h] < 0) continue;
            float p[3];
            std::memcpy(p, k.p[k.idx[kk][h]], 12);
            p[0] += S[kk][0]; p[2] += S[kk][1];
            v.idx[kk][h] = Add(v, p);
        }
        return v;
    }

    struct Hits {
        float h[kHits][2] = {};
        int   n = 0;
    };

    // `pws_clear`: worst clearance of key k's points (shifted by s) against all hits.
    inline float Clear(const Points& k, const Hits& hits, int kk, const float s[2]) noexcept
    {
        float m = 9.0f;
        for (int h = 0; h < 2; ++h) {
            if (k.idx[kk][h] < 0) continue;
            const float* p = k.p[k.idx[kk][h]];
            for (int i = 0; i < hits.n; ++i) {
                const float dx = p[0] + s[0] - hits.h[i][0], dz = p[2] + s[1] - hits.h[i][1];
                const float d = std::sqrt(dx * dx + dz * dz);
                if (d < m) m = d;
            }
        }
        return m;
    }

    // `pws_violates`: first violated key +1, or 0.
    inline int Violates(const Points& k, const Hits& hits, const float S[kKeys][2], float r = kRVer) noexcept
    {
        for (int kk = 0; kk < kKeys; ++kk)
            if (Clear(k, hits, kk, S[kk]) < r) return kk + 1;
        return 0;
    }

    struct Shift {
        bool  solved = false;
        float S[kKeys][2] = {};
    };

    // `pws_solve`: the DP. `wall` restricts shifts to a line along `tan`; else a disc of kMax.
    inline Shift Solve(const Points& k, const Hits& hits, bool wall, const float tan[2] = nullptr) noexcept
    {
        constexpr int kNC = (2 * kGrid + 1) * (2 * kGrid + 1);
        float cs[kNC][2];
        float cost[kKeys][kNC];
        short from[kKeys][kNC];
        bool  ok[kKeys][kNC];
        int nc = 0;
        if (wall) {
            const float tx = tan ? tan[0] : 0.0f, tz = tan ? tan[1] : 0.0f;
            for (int i = -kGrid; i <= kGrid; ++i) {
                cs[nc][0] = tx * i * kStep; cs[nc][1] = tz * i * kStep; ++nc;
            }
        }
        else {
            for (int i = -kGrid; i <= kGrid; ++i) {
                for (int j = -kGrid; j <= kGrid; ++j) {
                    const float x = i * kStep, z = j * kStep;
                    if (x * x + z * z <= kMax * kMax + 1e-4f) {
                        cs[nc][0] = x; cs[nc][1] = z; ++nc;
                    }
                }
        }
        }
        for (int kk = 0; kk < kKeys; ++kk) for (int c = 0; c < nc; ++c) {
            ok[kk][c] = Clear(k, hits, kk, cs[c]) >= kRPlan;
            const float mag = std::sqrt(cs[c][0] * cs[c][0] + cs[c][1] * cs[c][1]);
            cost[kk][c] = 1e9f; from[kk][c] = -1;
            if (!ok[kk][c])
                continue;
            if (kk == 0) {
                cost[kk][c] = mag; continue;
            }
            for (int c2 = 0; c2 < nc; ++c2) {
                if (cost[kk - 1][c2] >= 1e8f) continue;
                const float dx = cs[c][0] - cs[c2][0], dz = cs[c][1] - cs[c2][1];
                const float v = cost[kk - 1][c2] + 2.0f * std::sqrt(dx * dx + dz * dz) + mag;
                if (v < cost[kk][c]) {
                    cost[kk][c] = v; from[kk][c] = static_cast<short>(c2);
                }
            }
        }
        int best = -1;
        for (int c = 0; c < nc; ++c)
            if (cost[kKeys - 1][c] < 1e8f && 
                (best < 0 || cost[kKeys - 1][c] < cost[kKeys - 1][best])
            )
                best = c;
        Shift out;
        if (best < 0) return out;
        for (int kk = kKeys - 1; kk >= 0; --kk) {
            out.S[kk][0] = cs[best][0]; out.S[kk][1] = cs[best][1];
            best = from[kk][best];
            if (best < 0 && kk > 0) return Shift{};
        }
        out.solved = true;
        return out;
    }

    // Catmull-Rom through the 6 keys at t in [0,1]; D(t)=S(t)-S0 is applied per frame.
    inline void Sample(const float S[kKeys][2], float t, float out[2]) noexcept
    {
        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        const float x = t * (kKeys - 1);
        const int i = std::min(static_cast<int>(x), kKeys - 2);
        const float f = x - i;
        auto pt = [&](int idx) -> const float* {
            static const float zero[2] = { 0.0f, 0.0f };
            if (idx < 0) return S[0];
            if (idx >= kKeys) return S[kKeys - 1];
            (void)zero;
            return S[idx];
        };
        const float* p0 = pt(i - 1); const float* p1 = pt(i);
        const float* p2 = pt(i + 1); const float* p3 = pt(i + 2);
        const float f2 = f * f, f3 = f2 * f;
        for (int c = 0; c < 2; ++c) {
            out[c] = 0.5f * ((2.0f * p1[c]) +
                             (-p0[c] + p2[c]) * f +
                             (2.0f * p0[c] - 5.0f * p1[c] + 4.0f * p2[c] - p3[c]) * f2 +
                             (-p0[c] + 3.0f * p1[c] - 3.0f * p2[c] + p3[c]) * f3);
        }
    }

    // `dyn`: any key differs from S_0 by > 0.02 m -> the profile rides the wire.
    inline bool Dynamic(const float S[kKeys][2]) noexcept
    {
        for (int kk = 1; kk < kKeys; ++kk)
            if (std::fabs(S[kk][0] - S[0][0]) + std::fabs(S[kk][1] - S[0][1]) > 0.02f) return true;
        return false;
    }

    // a wall pair: any half named *wall*; a near-vertical ap forward still counts.
    inline bool WallPair(const char* att, const char* vic) noexcept
    {
        auto hasWall = [](const char* s) {
            return s && std::strstr(s, "wall") != nullptr;
        };
        return hasWall(att) || hasWall(vic);
    }

    // ap forward from the ap7 quaternion (x,y,z,w); false = too small -> wall off.
    inline bool WallForward(const float q[4], float fwd[2], float tan[2]) noexcept
    {
        const float fx = 2.0f * (q[0] * q[2] + q[3] * q[1]);
        const float fz = 1.0f - 2.0f * (q[0] * q[0] + q[1] * q[1]);
        const float n = std::sqrt(fx * fx + fz * fz);
        if (n < 0.3f) return false;
        fwd[0] = fx / n; fwd[1] = fz / n;
        tan[0] = fwd[1]; tan[1] = -fwd[0];
        return true;
    }

} // namespace net::anim::pairshift::core
