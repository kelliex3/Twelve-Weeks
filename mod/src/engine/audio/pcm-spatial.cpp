// 3D placement of our mixer's voices: listener, pan and range.

#include "pcm-spatial.hpp"

#include "engine/core/math.hpp"

#include "engine/render/camera/render-camera.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/script/script.hpp"
#include "engine/core/time/frame.hpp"

#include <windows.h>

#include <cmath>
#include <cstring>

namespace engine::pcm {

    namespace {

        // The 2013 Factions curve: full within ~3 m of the listener, rolling off to
        // silent at ~30 m; pan from the direction to the body relative to the
        // camera's horizontal heading.

        struct LastSeen { uint64_t ent = 0, at = 0; float pos[3] = {}; };
        LastSeen g_lastSeen[16];   // last known position per body (LRU eviction)
        int g_lastSeenN = 0;

        // A body's world position. SID("player") is our own body.
        bool BodyPos(uint64_t ent, float out[3])
        {
            float w[8];
            const bool ok = ent == SID("player") ? engine::object::LocalPlayerWorld(w)
                                                 : engine::object::EntityWorld(ent, w);
            if (!ok)
                return false;
            out[0] = w[0];
            out[1] = w[1];
            out[2] = w[2];
            return std::isfinite(out[0] + out[1] + out[2]);
        }

        bool OwnPos(float out[3])
        {
            return BodyPos(SID("player"), out);
        }

        // Listener = the game camera (TLOU2 hears from the camera), in the ext's order:
        // the final render camera captured by engine::render_camera is PRIMARY; then the
        // camera-through-reticle locator + reticle-dir native; then our own body at head
        // height with zero direction. t2r-no-render-camera.txt makes the reticle first.
        bool ListenerPosDir(float cp[3], float cd[3])
        {
            if (engine::render_camera::Get(cp, cd))
                return true;
            Vector3 p;
            if (engine::raycast::CameraPosition(p)) {
                cp[0] = p.x; cp[1] = p.y; cp[2] = p.z;
                cd[0] = cd[1] = cd[2] = 0.0f;
                const Vector3* d = CAMERA::GET_DIR_THROUGH_RETICLE();
                if (d && std::isfinite(d->x) && std::isfinite(d->z)) {
                    cd[0] = d->x; cd[1] = d->y; cd[2] = d->z;
                }
                return true;
            }
            float me[3];
            if (!OwnPos(me))
                return false;
            cp[0] = me[0]; cp[1] = me[1] + 1.5f; cp[2] = me[2];
            cd[0] = cd[1] = cd[2] = 0.0f;
            return true;
        }

        // The raw spatial query (ext SfxSpatial).
        bool Spatial(uint64_t ent, const float* wpos, Placement& out, const char** why)
        {
            float bp[3];
            bool have = ent ? BodyPos(ent, bp) : false;
            if (!have && wpos) {
                bp[0] = wpos[0]; bp[1] = wpos[1]; bp[2] = wpos[2];
                have = true;
            }
            if (have && (!std::isfinite(bp[0] + bp[2]) || std::fabs(bp[0]) > 1e6f))
                have = false;
            if (!have) {
                *why = ent ? "no body locator" : "no position";
                return false;
            }
            float cp[3], cd[3];
            if (!ListenerPosDir(cp, cd)) {
                *why = "no camera, no own body";
                return false;
            }
            const float v[3] = { bp[0] - cp[0], bp[1] + 1.0f - cp[1], bp[2] - cp[2] };
            const float d = engine::math::Length(v);
            if (!std::isfinite(d) || d > 1e5f) {
                *why = "bad distance";
                return false;
            }
            out.pos[0] = bp[0]; out.pos[1] = bp[1]; out.pos[2] = bp[2];
            out.dist = d;
            if (d <= 3.0f)
                out.gain = 1.0f;
            else if (d >= 30.0f)
                out.gain = 0.0f;
            else {
                const float t = (30.0f - d) / 27.0f;
                out.gain = t * t;
            }
            // pan: right vector of the camera heading, horizontal only (the ext
            // calibrated the sign once; uncalibrated it assumed +1, which we use).
            const float rt[3] = { cd[2], 0.0f, -cd[0] };
            const float rl = engine::math::HLength(rt);
            const float hl = engine::math::HLength(v);
            out.pan = 0.0f;
            if (rl < 1e-3f || hl < 0.5f)
                return true;
            const float r = (v[0] * (rt[0] / rl) + v[2] * (rt[2] / rl)) / hl;
            out.pan = r > 0.85f ? 0.85f : r < -0.85f ? -0.85f : r;
            return true;
        }

        // Remember / recall a body's last good position.
        void Remember(uint64_t ent, const float pos[3])
        {
            int i = 0;
            while (i < g_lastSeenN && g_lastSeen[i].ent != ent)
                ++i;
            if (i == g_lastSeenN) {
                if (g_lastSeenN < 16)
                    ++g_lastSeenN;
                else {
                    i = 0;
                    for (int k = 1; k < 16; ++k)
                        if (g_lastSeen[k].at < g_lastSeen[i].at)
                            i = k;   // full: evict the least recently used
                }
            }
            g_lastSeen[i].ent = ent;
            g_lastSeen[i].at = ::engine::frame::Ms();
            std::memcpy(g_lastSeen[i].pos, pos, sizeof g_lastSeen[i].pos);
        }

        bool Recall(uint64_t ent, float pos[3])
        {
            for (int i = 0; i < g_lastSeenN; ++i)
                if (g_lastSeen[i].ent == ent) {
                    std::memcpy(pos, g_lastSeen[i].pos, sizeof g_lastSeen[i].pos);
                    return true;
                }
            return false;
        }

    } // namespace

    bool ResolvePlacement(StringId64 ent, const float* wpos, Placement& out, const char** why)
    {
        out = Placement{};
        if (ent == SID("player"))
            return Spatial(ent, nullptr, out, why);
        if (Spatial(ent, wpos, out, why)) {
            if (ent)
                Remember(ent, out.pos);
            return true;
        }
        // last known position of that body, else the world position
        float fallback[3];
        bool have = Recall(ent, fallback);
        if (!have && wpos) {
            std::memcpy(fallback, wpos, sizeof fallback);
            have = true;
        }
        return have && Spatial(0, fallback, out, why);
    }

    float RangeGain(const float* wp, float rnear, float rfar)
    {
        float me[3];
        if (!OwnPos(me))
            return 0.0f;                 // no body of ours (spectating / loading)
        const float dx = wp[0] - me[0], dy = wp[1] - me[1], dz = wp[2] - me[2];
        const float d = engine::math::Distance(wp, me);
        if (d <= rnear)
            return 1.0f;
        if (d >= rfar)
            return 0.0f;
        const float t = (rfar - d) / (rfar - rnear);
        return t * t;
    }

    void ToStereo(float base, float gain, float pan, float* l, float* r)
    {
        const float th = (pan + 1.0f) * 0.78539816f;
        *l = base * gain * 1.41421356f * std::cos(th);
        *r = base * gain * 1.41421356f * std::sin(th);
    }

} // namespace engine::pcm
