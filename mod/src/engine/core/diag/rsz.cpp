// rsz.cpp - the RSZ lighting / weather zone tracker (port of immersion.c's
// IMM_RSZ_KEYS + imm_rsz_tick).
//
// Log "RSZ" / "RSZFULL". Opt-out t2r-no-rsz.txt.

#include "engine/core/math.hpp"
#include "engine/core/diag/rsz.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/diag/rsdiag.hpp"
#include "engine/core/diag/rslog.hpp"
#include "engine/script/script.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/match/presentation/nametag.hpp"
#include "sid/sid.hpp"

#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace engine::rsz {

    namespace {

        // IMM_RSZ_KEYS: the tonemap / sun / sky / fog / post / rain / wind /
        // particles values the zone system moves.
        constexpr const char* kKeys[] = {
            "tonemap:tonemap-light-range-min", "tonemap:tonemap-light-range-max", "tonemap:tonemap-set-point",
            "tonemap:final-exposure-bias", "tonemap:hdr-exposure-bias", "tonemap:tonemap-adaption-time",
            "lighting:sun-light:dir-x", "lighting:sun-light:dir-y", "lighting:sun-light:dir-z",
            "lighting:sun-light:rgbi-r", "lighting:sun-light:rgbi-g", "lighting:sun-light:rgbi-b",
            "lighting:sun-light:rgbi-i", "sky:intensity", "sky:rotation", "sky:gamma",
            "sky:clouds-coverage", "sky:clouds-speed", "sky:sun-altitude", "sky:sun-longitude",
            "sky:sun-disk-intensity", "fog:density", "fog:fog-density", "fog:fog-opacity",
            "fog:color-r", "fog:color-g", "fog:color-b", "fog:color-i", "fog:distance-start",
            "fog:distance-end", "fog:height-start", "fog:height-falloff", "fog:height-range",
            "fog:floor-fog-density-multiplier", "post:bloom-intensity", "post:bloom-threshold",
            "rain:rain-active", "rain:rain-type", "rain:rain-audio-intensity",
            "rain:character-wetness-accumulation", "rain:character-wetness-minimum",
            "rain:rain-direction-x", "rain:rain-direction-y", "rain:rain-direction-z",
            "rain:rain-num-quads", "rain:rain-material-id", "rain:rain-start-distance",
            "rain:rain-end-distance", "wind:wind-intensity-multiplier", "wind:joint-wind-intensity",
            "wind:joint-wind-gust-intensity", "wind:joint-wind-speed", "wind:joint-wind-flutter-speed",
            "wind:joint-wind-flutter-intensity", "wind:joint-wind-turbulence",
            "wind:joint-wind-gust-coverage", "wind:joint-wind-direction-x", "wind:joint-wind-direction-z",
            "wind:cloth-wind-intensity-multiplier", "misc:clear-color-r",
            "particles:snow-accumulation-multiplier", "particles:snow-decey-multiplier",
            "particles:snow-maximum-coverage", "particles:snow-minimum-coverage",
            "particles:snow-melt-time-on-skin", "particles:snow-task-begin-coverage",
        };
        constexpr int kN = static_cast<int>(sizeof kKeys / sizeof *kKeys);

        constexpr std::array<std::uint64_t, kN> MakeSids()
        {
            std::array<std::uint64_t, kN> out{};
            for (int i = 0; i < kN; ++i)
                out[static_cast<std::size_t>(i)] = ToStringId64(kKeys[i]);
            return out;
        }
        constexpr auto kSids = MakeSids();

        constexpr std::uint64_t kSampleMs = 250;
        constexpr std::uint64_t kFullMs = 5000;
        constexpr float kTolerance = 0.002f;

        struct State {
            bool have = false;
            Vector3 cam{};
            float prev[kN] = {};
        };
        State g;

        bool Off()
        {
            return !engine::rsdiag::TrackingOn() || engine::flag::Present("t2r-no-rsz.txt");
        }

        bool ReadKey(std::uint64_t sid, float& out)
        {
            const std::uint64_t r = DC::Call<"get-render-setting-value-float">(sid);
            if (r == static_cast<std::uint64_t>(-1)) {
                out = NAN;
                return false;
            }
            out = floatFromUint64(r);
            return true;
        }

    } // namespace

    bool Camera(Vector3& out) noexcept
    {
        if (!g.have)
            return false;
        out = g.cam;
        return true;
    }

    const char* KeyName(std::uint64_t sid) noexcept
    {
        if (!sid)
            return nullptr;
        for (int i = 0; i < kN; ++i)
            if (kSids[static_cast<std::size_t>(i)] == sid)
                return kKeys[i];
        return nullptr;
    }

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

        float v[kN];
        for (int i = 0; i < kN; ++i)
            ReadKey(kSids[static_cast<std::size_t>(i)], v[i]);

        const bool had = g.have;
        g.cam = Vector3{ cp[0], cp[1], cp[2] };
        g.have = true;

        char head[96];
        std::snprintf(head, sizeof head, "cam=%.2f,%.2f,%.2f",
            static_cast<double>(cp[0]), static_cast<double>(cp[1]), static_cast<double>(cp[2]));

        if (!had || now - fullAt >= kFullMs) {
            fullAt = now;
            char line[4000];
            int q = 0;
            for (int i = 0; i < kN && q < static_cast<int>(sizeof line) - 80; ++i)
                q += std::snprintf(line + q, sizeof line - static_cast<std::size_t>(q),
                    " %s=%g", kKeys[i], static_cast<double>(v[i]));
            TO1_LOG("RSZFULL %s%s\n", head, line);
        }

        if (had) {
            char line[3000];
            int q = 0, changed = 0;
            for (int i = 0; i < kN && q < static_cast<int>(sizeof line) - 100; ++i) {
                const float a = g.prev[i], b = v[i];
                if (std::isnan(a) && std::isnan(b))
                    continue;
                const float tol = kTolerance * ::engine::math::Abs(a) + 1e-4f;
                if (!std::isnan(a) && !std::isnan(b) && ::engine::math::Abs(a - b) <= tol)
                    continue;
                ++changed;
                q += std::snprintf(line + q, sizeof line - static_cast<std::size_t>(q),
                    " %s %g->%g", kKeys[i], static_cast<double>(a), static_cast<double>(b));
            }
            if (changed) {
                char src[700];
                rslog::RecentSources(src, sizeof src);
                TO1_LOG("RSZ %s n=%d%s | rslog<=2s:%s\n", head, changed, line,
                    src[0] ? src : " none");
            }
        }

        std::memcpy(g.prev, v, sizeof g.prev);
    }

    void Reset()
    {
        g = State{};
    }

} // namespace engine::rsz
