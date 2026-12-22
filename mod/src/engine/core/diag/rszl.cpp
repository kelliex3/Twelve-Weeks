// rszl.cpp - the RSZL interior-zone lighting logger (port of rszl.c).
//
// The key table is the private generated rszl_keys.h (hash, name, outdoor and
// indoor main-building value). It is gated with `__has_include`, so this always
// builds: without it the logger is inert.
//
// Log "RSZL" / "RSZLFULL". Opt-out t2r-no-rszl.txt.

#include "engine/core/math.hpp"
#include "engine/core/diag/rszl.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/diag/rsdiag.hpp"
#include "engine/script/script.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/match/presentation/nametag.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

#if __has_include("rszl_keys.h")
#include "rszl_keys.h"
#define TO1_RSZL_DATA 1
#else
#define TO1_RSZL_DATA 0
#endif

namespace engine::rszl {

    namespace {

#if TO1_RSZL_DATA
        // tools/maps/gen_rszl.py emits `g_rszl_keys` (hash, name, outdoor,
        // indoor); the table is data, never a local name.
        const auto* const kKeys = g_rszl_keys;
        constexpr int kN = RSZL_N;
#else
        struct KeyFallback {
            std::uint64_t id;
            const char* name;
            float out, in;
        };
        const KeyFallback kKeys[1] = {};
        constexpr int kN = 0;
#endif

        constexpr std::uint64_t kSampleMs = 250;
        constexpr std::uint64_t kFullMs = 20000;
        constexpr int kFullPerPart = 45;
        constexpr float kTolerance = 0.002f;

        struct State {
            bool have = false;
            float prev[kN > 0 ? kN : 1] = {};
        };
        State g;

        bool Off()
        {
            return !engine::rsdiag::TrackingOn() || engine::flag::Present("t2r-no-rszl.txt");
        }

        bool Sample(int i, float& out)
        {
            DcValue args{};
            args.val[0] = kKeys[i].id;
            const std::uint64_t r = DC::CallRaw(ToStringId64("get-render-setting-value-float"), 1, args);
            if (r == static_cast<std::uint64_t>(-1)) {
                out = NAN;
                return false;
            }
            out = floatFromUint64(r);
            return true;
        }

    } // namespace

    void Tick(bool inMatch)
    {
        static std::uint64_t at = 0, fullAt = 0;
        if (!inMatch) {
            g.have = false;
            return;
        }
        const std::uint64_t now = engine::frame::Ms();
        if (now - at < kSampleMs || Off())
            return;
        at = now;

        float cp[3], cd[3];
        if (!net::match::nametag::CamPosDir(cp, cd))
            return;

        float v[kN > 0 ? kN : 1];
        for (int i = 0; i < kN; ++i)
            Sample(i, v[i]);

        char head[96];
        std::snprintf(head, sizeof head, "cam=%.2f,%.2f,%.2f",
            static_cast<double>(cp[0]), static_cast<double>(cp[1]), static_cast<double>(cp[2]));

        if (!g.have || now - fullAt >= kFullMs) {
            fullAt = now;
            const int parts = (kN + kFullPerPart - 1) / kFullPerPart;
            for (int p = 0; p < parts; ++p) {
                char line[4000];
                int q = 0;
                for (int i = p * kFullPerPart; i < kN && i < (p + 1) * kFullPerPart
                    && q < static_cast<int>(sizeof line) - 160; ++i) {
                    const auto& k = kKeys[i];
                    q += std::snprintf(line + q, sizeof line - static_cast<std::size_t>(q),
                        " %s=%g[", k.name, static_cast<double>(v[i]));
                    q += std::isnan(k.out)
                        ? std::snprintf(line + q, sizeof line - static_cast<std::size_t>(q), "-|")
                        : std::snprintf(line + q, sizeof line - static_cast<std::size_t>(q), "%g|",
                            static_cast<double>(k.out));
                    q += std::isnan(k.in)
                        ? std::snprintf(line + q, sizeof line - static_cast<std::size_t>(q), "-]")
                        : std::snprintf(line + q, sizeof line - static_cast<std::size_t>(q), "%g]",
                            static_cast<double>(k.in));
                }
                TO1_LOG("RSZLFULL %s part %d/%d%s\n", head, p + 1, parts, line);
            }
        }

        if (g.have) {
            char line[3500];
            int q = 0, changed = 0;
            for (int i = 0; i < kN && q < static_cast<int>(sizeof line) - 120; ++i) {
                const float a = g.prev[i], b = v[i];
                if (std::isnan(a) && std::isnan(b))
                    continue;
                const float tol = kTolerance * ::engine::math::Abs(a) + 1e-4f;
                if (!std::isnan(a) && !std::isnan(b) && ::engine::math::Abs(a - b) <= tol)
                    continue;
                ++changed;
                q += std::snprintf(line + q, sizeof line - static_cast<std::size_t>(q),
                    " %s %g->%g", kKeys[i].name, static_cast<double>(a), static_cast<double>(b));
            }
            if (changed)
                TO1_LOG("RSZL %s n=%d%s\n", head, changed, line);
        }

        std::memcpy(g.prev, v, sizeof(float) * static_cast<std::size_t>(kN));
        g.have = true;
    }

    void Reset()
    {
        g = State{};
    }

} // namespace engine::rszl
