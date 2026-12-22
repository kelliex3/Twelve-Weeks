// rsdiag.cpp - the render-settings region scan (port of tools/ext/rsdiag.c).
//
// The region table is the private generated rsdiag_regions.h (map bounds,
// priority-sorted boxes, tonemap fields). It is gated with `__has_include`, so
// this always builds: without it the scan is inert and logs once. Log "rsdiag:".

#include "engine/core/math.hpp"
#include "engine/core/diag/rsdiag.hpp"

#include <windows.h>

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/presentation/nametag.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

#if __has_include("rsdiag_regions.h")
#include "rsdiag_regions.h"
#define TO1_RSDIAG_DATA 1
#else
#define TO1_RSDIAG_DATA 0
typedef struct {
    const char* name, * sym;
    short prio;
    char gated;
    float lo[3], hi[3], tmin, tmax, tsp, bloom;
} rsd_region;
#define RSD_MAP "?"
#define RSD_BOUNDS_X0 0.0f
#define RSD_BOUNDS_X1 0.0f
#define RSD_BOUNDS_Z0 0.0f
#define RSD_BOUNDS_Z1 0.0f
#define RSD_N 0
static const rsd_region g_rsd_regions[1] = {};
#endif

namespace engine::rsdiag {

    namespace {

        // One scan a second; a line at least every 5 s (or on change / jump).
        constexpr std::uint64_t kScanMs = 1000;
        constexpr std::uint64_t kLogMs = 5000;
        constexpr std::size_t   kNamesCap = 1200;
        constexpr int           kNameReserve = 160;   // room kept for one more region
        constexpr float         kJumpEpsilon = 0.01f;
        constexpr float         kNoSample = 1e9f;    // nothing sampled yet
        constexpr float         kHaveSample = 1e8f;  // below this the previous value is real

        bool Off()
        {
            static int off = -1;
            if (off < 0) {
                off = engine::flag::Present("t2r-no-rsdiag.txt") ? 1 : 0;
                if (off) TO1_LOG("rsdiag: off (t2r-no-rsdiag.txt)");
            }
            return off != 0;
        }

    } // namespace

    bool HaveRegions() noexcept { return TO1_RSDIAG_DATA != 0; }

    bool TrackingOn() noexcept
    {
#ifdef TO1_DEBUG
        return true;
#else
        return engine::flag::Present("t2r-rsdiag.txt", 180);
#endif
    }

    const char* SymbolName(std::uint64_t sid) noexcept
    {
        if (!sid)
            return nullptr;
#if TO1_RSDIAG_DATA
        for (std::size_t i = 0; i < RSD_N; ++i)
            if (g_rsd_regions[i].sym && ToStringId64(g_rsd_regions[i].sym) == sid)
                return g_rsd_regions[i].sym;
#else
        (void)sid;
#endif
        return nullptr;
    }

    void Tick()
    {
        static uint64_t lastMs = 0, lastLog = 0;
        static char prev[kNamesCap] = "";
        static float peff[3] = { kNoSample, kNoSample, kNoSample };
        static bool inside = false;
        static bool loggedGate = false;
        if (!net::match::liveness::Live() || Off()) return;
        const uint64_t now = engine::frame::Ms();
        if (now - lastMs < kScanMs) return;
        lastMs = now;
        if (!TO1_RSDIAG_DATA) {
            if (!loggedGate) {
                loggedGate = true;
                TO1_LOG("rsdiag: rsdiag_regions.h not present - the region table is gated (nothing to scan)");
            }
            return;
        }
        float cp[3], cd[3];
        if (!net::match::nametag::CamPosDir(cp, cd)) return;
        if (cp[0] < RSD_BOUNDS_X0 || cp[0] > RSD_BOUNDS_X1 || cp[2] < RSD_BOUNDS_Z0 || cp[2] > RSD_BOUNDS_Z1) {
            if (inside) {
                inside = false;
                TO1_LOG("rsdiag: camera left the %s region table (%.1f %.1f %.1f)", RSD_MAP,
                    static_cast<double>(cp[0]), static_cast<double>(cp[1]), static_cast<double>(cp[2]));
            }
            return;
        }
        inside = true;
        char names[kNamesCap];
        int n = 0, ng = 0, k = 0;
        names[0] = 0;
        float eff[3] = { NAN, NAN, NAN };  // first ungated region wins
        float bloom = NAN;
        for (std::size_t i = 0; i < RSD_N; ++i) {   // priority order, highest first
            const rsd_region* r = &g_rsd_regions[i];
            if (cp[0] < r->lo[0] || cp[0] > r->hi[0] || cp[1] < r->lo[1] || cp[1] > r->hi[1]
                || cp[2] < r->lo[2] || cp[2] > r->hi[2]) continue;
            if (r->gated) { ng++; continue; }
            n++;
            if (std::isnan(eff[0]) && !std::isnan(r->tmin)) eff[0] = r->tmin;
            if (std::isnan(eff[1]) && !std::isnan(r->tmax)) eff[1] = r->tmax;
            if (std::isnan(eff[2]) && !std::isnan(r->tsp)) eff[2] = r->tsp;
            if (std::isnan(bloom) && !std::isnan(r->bloom)) bloom = r->bloom;
            if (k < static_cast<int>(sizeof names) - kNameReserve) {
                k += std::snprintf(names + k, sizeof names - static_cast<size_t>(k), " %s[%d %s", r->name, static_cast<int>(r->prio), r->sym);
                if (!std::isnan(r->tmin + r->tmax))
                    k += std::snprintf(names + k, sizeof names - static_cast<size_t>(k), " ev %.1f..%.1f",
                        static_cast<double>(r->tmin), static_cast<double>(r->tmax));
                k += std::snprintf(names + k, sizeof names - static_cast<size_t>(k), "]");
            }
        }
        const bool change = std::strcmp(prev, names) != 0;
        const bool jump = peff[0] < kHaveSample && (::engine::math::Abs(eff[0] - peff[0]) > kJumpEpsilon
            || ::engine::math::Abs(eff[1] - peff[1]) > kJumpEpsilon || ::engine::math::Abs(eff[2] - peff[2]) > kJumpEpsilon);
        if (change || jump || now - lastLog >= kLogMs) {
            lastLog = now;
            TO1_LOG("rsdiag: cam (%.1f %.1f %.1f) dir (%.2f %.2f %.2f) %d ungated region(s) + %d gated (ignored); tonemap %s%.2f..%.2f set %.2f bloom %.2f:%s",
                static_cast<double>(cp[0]), static_cast<double>(cp[1]), static_cast<double>(cp[2]),
                static_cast<double>(cd[0]), static_cast<double>(cd[1]), static_cast<double>(cd[2]),
                n, ng, jump ? "JUMP " : "", static_cast<double>(eff[0]), static_cast<double>(eff[1]),
                static_cast<double>(eff[2]), static_cast<double>(bloom), names);
            if (jump)
                TO1_LOG("rsdiag JUMP: tonemap range %.2f..%.2f set %.2f -> %.2f..%.2f set %.2f",
                    static_cast<double>(peff[0]), static_cast<double>(peff[1]), static_cast<double>(peff[2]),
                    static_cast<double>(eff[0]), static_cast<double>(eff[1]), static_cast<double>(eff[2]));
        }
        if (change) {
            std::strncpy(prev, names, sizeof prev - 1);
            prev[sizeof prev - 1] = 0;
        }
        std::memcpy(peff, eff, sizeof peff);
    }

    void Reset()
    {
        // the static scan state is per process; nothing per session
    }

} // namespace engine::rsdiag
