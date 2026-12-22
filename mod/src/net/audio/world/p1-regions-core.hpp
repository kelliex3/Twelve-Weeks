#pragma once

#include "net/audio/world/p1-lighting-data.hpp"

#include <cstdint>

// Pure rules of the Part I Bookstore render-settings replay (ext
// immersion.c ImmP1RegionsTick): a region is a union of convex volumes and
// blends in / out over its own seconds.
namespace net::audio::p1_regions::core {

    // n.p <= d for every face of the volume.
    [[nodiscard]] inline bool VolumeInside(const P1lVol& v, const float p[3]) noexcept
    {
        if (!p) return false;
        for (const auto& f : v.f)
            if (f[0] * p[0] + f[1] * p[1] + f[2] * p[2] > f[3])
                return false;
        return true;
    }

    // Inside any of the region's volumes (or always, for the city base).
    [[nodiscard]] inline bool RegionInside(const P1lReg& r, const float p[3]) noexcept
    {
        if (r.always) return true;
        for (int q = r.v0; q < r.v0 + r.nv && q < P1L_NVOL; ++q)
            if (VolumeInside(g_p1lVol[q], p))
                return true;
        return false;
    }

    // One frame of the region envelope: jump snaps, otherwise move by dt over
    // the blend-in / blend-out seconds.
    [[nodiscard]] inline float StepEnv(float env, bool in, float blend,
                                       float blendOut, float dt,
                                       bool jump) noexcept
    {
        if (jump || blend < 0.02f)
            return in ? 1.0f : 0.0f;
        const float b = in ? blend : blendOut;
        env += (in ? dt : -dt) / (b > 0.001f ? b : 1.0f);
        return env < 0.0f ? 0.0f : env > 1.0f ? 1.0f : env;
    }

} // namespace net::audio::p1_regions::core
