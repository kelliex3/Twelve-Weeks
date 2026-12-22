// melee-camcont-clg.cpp - the lens guard (port of clg_filter in
// tools/ext/melee_camcont.c): the LAST camera stage pulls the lens in front of
// any surface between our head and it.
//
// Ray fan radius 0.20 m, eased in 60 ms / out 1 m/s; the pair partner is never a
// wall.

#include "engine/core/math.hpp"
#include "gameplay/melee/camera/melee-camcont-internal.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "engine/script/world/raycast.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::melee_camcont {

    // Distance from p to the segment a-b.
    float SegDist(const Vector3& p, const Vector3& a, const Vector3& b)
    {
        const Vector3 ab = b - a;
        const Vector3 ap = p - a;
        const float den = ab.x * ab.x + ab.y * ab.y + ab.z * ab.z;
        float t = den > 1e-6f ? (ap.x * ab.x + ap.y * ab.y + ap.z * ab.z) / den : 0.0f;
        t = ::engine::math::Clamp(t, 0.0f, 1.0f);
        const Vector3 q = a + ab * t;
        const Vector3 d = p - q;
        return ::engine::math::Length(&d.x);
    }

    // The lens guard's corrected position (or U unchanged when nothing applies).
    void ClgFrame(float U[3], const float rootRaw[3], float dt)
    {
        const uint64_t now = engine::frame::Ms();
        if (g_clg.off)
            return;
        const Vector3 Uv{ U[0], U[1], U[2] };
        const Vector3 P{ rootRaw[0], rootRaw[1] + 1.45f, rootRaw[2] };
        const Vector3 d = Uv - P;
        const float D = ::engine::math::Length(&d.x);
        if (!(D > 0.05f) || D > 20.0f)
            return;
        g_clg.in = Uv;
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
                    const Vector3 seg = g_clg.ce[i] - g_clg.cs[i];
                    const float along = kClgStart
                        + seg.x * g_clg.dir.x + seg.y * g_clg.dir.y + seg.z * g_clg.dir.z;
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
                g_clg.dir = d * (1.0f / D);
                Vector3 u{ g_clg.dir.z, 0.0f, -g_clg.dir.x };
                const float ul = ::engine::math::Len2(u.x, u.z);
                if (ul > 0.05f) {
                    u.x /= ul;
                    u.z /= ul;
                } else {
                    u.x = 1.0f;
                    u.z = 0.0f;
                }
                const Vector3 vv{
                    u.y * g_clg.dir.z - u.z * g_clg.dir.y,
                    u.z * g_clg.dir.x - u.x * g_clg.dir.z,
                    u.x * g_clg.dir.y - u.y * g_clg.dir.x,
                };
                // the fan: centre + 4 offsets at 0.7 of the radius
                static const Vector2 so[kClgNr] = {
                    { 0, 0 }, { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 },
                };
                for (int i = 0; i < kClgNr; ++i) {
                    const float ox = so[i].x * 0.7f * kClgR;
                    const float oy = so[i].y * 0.7f * kClgR;
                    const Vector3 off = u * ox + vv * oy;
                    g_clg.cs[i] = P + g_clg.dir * kClgStart + off;
                    g_clg.ce[i] = Uv + g_clg.dir * (kClgR + kClgBodyExt) + off;
                    g_clg.job[i] = engine::raycast::KickWorldRay(
                        g_clg.cs[i], g_clg.ce[i], engine::raycast::kMaskShot, SID("player"));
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
            g_clg.red += (redT - g_clg.red) * (1.0f - std::exp(-dt / kClgTauIn));
        } else {
            g_clg.red -= kClgOutMps * dt;
            if (g_clg.red < redT)
                g_clg.red = redT;
        }
        const float maxred = D > kClgMin ? D - kClgMin : 0.0f;
        if (g_clg.red > maxred)
            g_clg.red = maxred;
        const float f = (D - g_clg.red) / D;
        const Vector3 L = P + d * f;

        // own body: the capsules root -> pelvis -> chest -> head
        float boT = 0.0f;
        if (g_clg.bg && g_clg.bodOk) {
            const float room = (cfresh ? clear : D + kClgBodyExt) - (D - g_clg.red);
            const float bmx = room > kClgBodyMax ? kClgBodyMax : room;
            const Vector3 od = d * (1.0f / D);
            const Vector3& b0 = g_clg.bod[0];
            const Vector3& b1 = g_clg.bod[1];
            const Vector3& b2 = g_clg.bod[2];
            const Vector3& b3 = g_clg.bod[3];
            const Vector3 top{ b3.x, b3.y + 0.12f, b3.z };
            for (float t = 0.0f; t <= bmx + 1e-3f; t += 0.03f) {
                const Vector3 Q = L + od * t;
                if (SegDist(Q, b3, top) < kClgHeadR || SegDist(Q, b2, b3) < kClgBodyR
                    || SegDist(Q, b1, b2) < kClgBodyR || SegDist(Q, b0, b1) < kClgBodyR)
                    continue;
                boT = t;
                break;
            }
        }
        if (boT > g_clg.bo) {
            g_clg.bo += (boT - g_clg.bo) * (1.0f - std::exp(-dt / kClgTauIn));
        } else {
            g_clg.bo -= kClgOutMps * dt;
            if (g_clg.bo < boT)
                g_clg.bo = boT;
        }
        if (!(g_clg.bo > 0.0f))
            g_clg.bo = 0.0f;
        if (g_clg.red < 0.002f && g_clg.bo < 0.002f)
            return;
        const Vector3 od = d * (1.0f / D);
        const Vector3 shown = L + od * g_clg.bo;
        U[0] = shown.x;
        U[1] = shown.y;
        U[2] = shown.z;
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
            if (!::engine::math::IsFinite(p.x)) {
                g_clg.bodOk = false;
                return;
            }
            g_clg.bod[i] = p;
        }
        g_clg.bodOk = true;
    }

} // namespace gameplay::melee_camcont
