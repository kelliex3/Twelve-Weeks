// melee-camcont-clg.cpp - the lens guard (port of clg_filter in
// tools/ext/melee_camcont.c): the LAST camera stage pulls the lens in front of
// any surface between our head and it.
//
// Ray fan radius 0.20 m, eased in 60 ms / out 1 m/s; the pair partner is never a
// wall.

#include "melee-camcont-internal.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "engine/script/world/raycast.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::melee_camcont {

    // Distance from p to the segment a-b.
    float SegDist(const float p[3], const float a[3], const float b[3])
    {
        const float ab[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
        const float ap[3] = { p[0] - a[0], p[1] - a[1], p[2] - a[2] };
        const float den = ab[0] * ab[0] + ab[1] * ab[1] + ab[2] * ab[2];
        float t = den > 1e-6f
            ? (ap[0] * ab[0] + ap[1] * ab[1] + ap[2] * ab[2]) / den
            : 0.0f;
        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        const float q[3] = { a[0] + ab[0] * t, a[1] + ab[1] * t, a[2] + ab[2] * t };
        const float d[3] = { p[0] - q[0], p[1] - q[1], p[2] - q[2] };
        return ::sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    }

    // The lens guard's corrected position (or U unchanged when nothing applies).
    void ClgFrame(float U[3], const float rootRaw[3], float dt)
    {
        const uint64_t now = engine::frame::Ms();
        if (g_clg.off)
            return;
        const float P[3] = { rootRaw[0], rootRaw[1] + 1.45f, rootRaw[2] };
        const float d[3] = { U[0] - P[0], U[1] - P[1], U[2] - P[2] };
        const float D = engine::math::Length(d);
        if (!(D > 0.05f) || D > 20.0f)
            return;
        std::memcpy(g_clg.in, U, 12);
        ++g_clg.inSeq;

        // drain the fan of the previous frame
        if (g_clg.njob) {
            float cl = 9.0f;
            int got = 0;
            for (int i = 0; i < g_clg.njob; ++i) {
                const float t = engine::raycast::RayT(g_clg.job[i]);
                g_clg.job[i] = 0;
                if (t == -2.0f)
                    continue;
                ++got;
                if (t >= 0.0f && t < 1.0f) {
                    const float along = kClgStart
                        + (g_clg.ce[i][0] - g_clg.cs[i][0]) * g_clg.dir[0]
                        + (g_clg.ce[i][1] - g_clg.cs[i][1]) * g_clg.dir[1]
                        + (g_clg.ce[i][2] - g_clg.cs[i][2]) * g_clg.dir[2];
                    const float a = along - kClgR;
                    if (a < cl)
                        cl = a;
                }
            }
            g_clg.njob = 0;
            if (got) {
                g_clg.clear = cl;
                g_clg.clearMs = now;
            }
        }

        // kick the fan for the lens position of this frame
        if (g_clg.inSeq != g_clg.kickSeq) {
            g_clg.kickSeq = g_clg.inSeq;
            if (D > 0.6f && D < 12.0f) {
                for (int i = 0; i < 3; ++i)
                    g_clg.dir[i] = d[i] / D;
                float u[3] = { g_clg.dir[2], 0.0f, -g_clg.dir[0] };
                const float ul = ::sqrtf(u[0] * u[0] + u[2] * u[2]);
                if (ul > 0.05f) {
                    u[0] /= ul;
                    u[2] /= ul;
                } else {
                    u[0] = 1.0f;
                    u[2] = 0.0f;
                }
                const float vv[3] = {
                    u[1] * g_clg.dir[2] - u[2] * g_clg.dir[1],
                    u[2] * g_clg.dir[0] - u[0] * g_clg.dir[2],
                    u[0] * g_clg.dir[1] - u[1] * g_clg.dir[0],
                };
                // the fan: centre + 4 offsets at 0.7 of the radius
                static const float so[kClgNr][2] = {
                    { 0, 0 }, { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 },
                };
                for (int i = 0; i < kClgNr; ++i) {
                    const float ox = so[i][0] * 0.7f * kClgR;
                    const float oy = so[i][1] * 0.7f * kClgR;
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
        if (redT < 0.0f)
            redT = 0.0f;
        if (redT > g_clg.red) {
            g_clg.red += (redT - g_clg.red) * (1.0f - ::expf(-dt / kClgTauIn));
        } else {
            g_clg.red -= kClgOutMps * dt;
            if (g_clg.red < redT)
                g_clg.red = redT;
        }
        const float maxred = D > kClgMin ? D - kClgMin : 0.0f;
        if (g_clg.red > maxred)
            g_clg.red = maxred;
        const float f = (D - g_clg.red) / D;
        const float L[3] = { P[0] + d[0] * f, P[1] + d[1] * f, P[2] + d[2] * f };

        // own body: the capsules root -> pelvis -> chest -> head
        float boT = 0.0f;
        if (g_clg.bg && g_clg.bodOk) {
            const float room = (cfresh ? clear : D + kClgBodyExt) - (D - g_clg.red);
            const float bmx = room > kClgBodyMax ? kClgBodyMax : room;
            const float od[3] = { d[0] / D, d[1] / D, d[2] / D };
            const float* b0 = g_clg.bod[0];
            const float* b1 = g_clg.bod[1];
            const float* b2 = g_clg.bod[2];
            const float* b3 = g_clg.bod[3];
            const float top[3] = { b3[0], b3[1] + 0.12f, b3[2] };
            for (float t = 0.0f; t <= bmx + 1e-3f; t += 0.03f) {
                const float Q[3] = { L[0] + od[0] * t, L[1] + od[1] * t, L[2] + od[2] * t };
                if (SegDist(Q, b3, top) < kClgHeadR || SegDist(Q, b2, b3) < kClgBodyR
                    || SegDist(Q, b1, b2) < kClgBodyR || SegDist(Q, b0, b1) < kClgBodyR)
                    continue;
                boT = t;
                break;
            }
        }
        if (boT > g_clg.bo) {
            g_clg.bo += (boT - g_clg.bo) * (1.0f - ::expf(-dt / kClgTauIn));
        } else {
            g_clg.bo -= kClgOutMps * dt;
            if (g_clg.bo < boT)
                g_clg.bo = boT;
        }
        if (!(g_clg.bo > 0.0f))
            g_clg.bo = 0.0f;
        if (g_clg.red < 0.002f && g_clg.bo < 0.002f)
            return;
        const float od[3] = { d[0] / D, d[1] / D, d[2] / D };
        for (int i = 0; i < 3; ++i)
            U[i] = L[i] + od[i] * g_clg.bo;
    }

    // Our body's capsule joints (root, pelvis, chest, head), read each tick.
    void ClgBodies()
    {
        static const char* const J[4] = { "root", "pelvis", "spinec", "headb" };
        for (int i = 0; i < 4; ++i) {
            const uint64_t loc = LOCATOR::GET_JOINT_LOCATOR(SID("player"), SID(J[i]));
            if (!loc) {
                g_clg.bodOk = false;
                return;
            }
            const Vector3 p = LOCATOR::GET_LOCATOR_POSITION(loc);
            if (!std::isfinite(p.x)) {
                g_clg.bodOk = false;
                return;
            }
            g_clg.bod[i][0] = p.x;
            g_clg.bod[i][1] = p.y;
            g_clg.bod[i][2] = p.z;
        }
        g_clg.bodOk = true;
    }

} // namespace gameplay::melee_camcont
