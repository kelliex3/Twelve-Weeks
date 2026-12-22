// Part I Bookstore render-settings region replay (ext immersion.c
// ImmP1RegionsTick). Only runs while the Bookstore level is loaded.

#include "net/audio/world/p1-regions.hpp"
#include "net/audio/world/p1-regions-core.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/match/presentation/nametag.hpp"
#include "sid/sid.hpp"

#include <cstdint>
#include <cstdio>

namespace net::audio::p1_regions {

    namespace {

        using namespace core;

        float    g_env[P1L_NREG];
        uint64_t g_sid[P1L_NREG];
        bool     g_bound[P1L_NREG];
        bool     g_was[P1L_NREG];
        bool     g_init = false;
        uint64_t g_lastT = 0;
        float    g_lastCp[3]{};
        bool     g_haveCp = false;
        uint64_t g_boundAt = 0;
        int      g_logN = 0;
        int      g_active = 0;

        // The DC symbol is bound in the loaded data (ext ImmDcBound).
        bool Bound(uint64_t sid)
        {
            const auto lookup = ::engine::exe::Function<uint8_t**(*)(uint64_t)>(
                ::engine::addresses::kDcSymbolLookup);
            uint8_t** slot = lookup ? lookup(sid) : nullptr;
            return slot && ::engine::ptr::Readable(slot, sizeof *slot) && *slot;
        }

        void Override(uint64_t sid, int prio, float strength)
        {
            if (!(strength > 0.001f)) return;
            RENDER::OVERRIDE_SETTINGS(sid, 0.0f, 0.0f, 0,
                static_cast<uint64_t>(prio), 0, 1, 0,
                strength > 1.0f ? 1.0f : strength);
        }

    } // namespace

    void Reset()
    {
        for (auto& e : g_env) e = 0.0f;
        for (auto& b : g_was) b = false;
        g_lastT = 0;
        g_haveCp = false;
        g_active = 0;
    }

    int Level()
    {
        return LEVEL::IS_LOADED(ToStringId64(P1L_LEVEL)) ? 0 : -1;
    }

    int ActiveCount() { return g_active; }

    void Tick(uint64_t now)
    {
        if (Level() < 0) {
            if (g_lastT) Reset();
            return;
        }
        if (!g_init) {
            g_init = true;
            for (int i = 0; i < P1L_NREG; ++i)
                g_sid[i] = SID(g_p1lReg[i].sym);
        }

        float cp[3]{}, cd[3]{};
        if (!net::match::nametag::CamPosDir(cp, cd))
            return;

        const uint64_t t = now ? now : ::engine::frame::Ms();
        if (!g_boundAt || t - g_boundAt >= 3000) {   // re-test every 3 s
            g_boundAt = t;
            int nb = 0;
            for (int i = 0; i < P1L_NREG; ++i) {
                g_bound[i] = Bound(g_sid[i]);
                if (g_bound[i]) ++nb;
            }
            if (g_logN < 8) {
                ++g_logN;
                TO1_LOG("immersion: p1 regions: %d of %d region symbols bound in the DC data (unbound ones skipped)\n",
                    nb, P1L_NREG);
            }
        }

        const float dt = g_lastT && t - g_lastT < 500
            ? static_cast<float>(t - g_lastT) / 1000.0f : 0.016f;
        const float dx = cp[0] - g_lastCp[0];
        const float dy = cp[1] - g_lastCp[1];
        const float dz = cp[2] - g_lastCp[2];
        // respawn / match start: settle at once (Part I snaps on a load too)
        const bool jump = !g_lastT || t - g_lastT >= 500 || !g_haveCp
            || dx * dx + dy * dy + dz * dz > 8.0f * 8.0f;
        g_lastCp[0] = cp[0]; g_lastCp[1] = cp[1]; g_lastCp[2] = cp[2];
        g_haveCp = true;
        g_lastT = t;

        int active = 0;
        bool changed = false;
        for (int i = 0; i < P1L_NREG; ++i) {
            const P1lReg& r = g_p1lReg[i];
            const bool in = RegionInside(r, cp);
            g_env[i] = StepEnv(g_env[i], in, r.blend, r.blend_out, dt,
                               jump || r.always != 0);
            if (g_env[i] > 0.001f && g_bound[i]) {
                Override(g_sid[i], r.prio, g_env[i]);
                ++active;
            }
            if (in != g_was[i]) {
                g_was[i] = in;
                changed = true;
            }
        }
        g_active = active;
        if (changed && g_logN < 8) {
            ++g_logN;
            TO1_LOG("immersion: p1 regions at camera %.1f %.1f %.1f: %d active\n",
                static_cast<double>(cp[0]), static_cast<double>(cp[1]),
                static_cast<double>(cp[2]), active);
        }
    }

} // namespace net::audio::p1_regions
