// p1-fire-flicker.cpp - the Bookstore fire-barrel light flicker (port of
// p1_fire_flicker.c).
//
// The ext writes the flicker into the runtime point-light records the engine's
// animated-light update reads:
//
//   region manager (addresses::kRegionManager)
//     -> level object (+0x120 runtime light tables, +0x148 count)
//        -> table 0 (+0x10 point count, +0x28 point records)
//           -> the two 0x54-byte fire records (PointLight), matched whole
//              except the two fields the dev fire probe writes
//
// The typed views live in engine/types/light-table.hpp and the record patterns
// in p1-fire-flicker-patterns.hpp. Log "p1 fire:".
// Not runtime-verified.

#include "gameplay/p1-fire-flicker.hpp"

#include "p1-fire-flicker-patterns.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>

#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/math.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/types/light-table.hpp"
#include "log.hpp"
#include "sid/sid.hpp"

namespace gameplay::p1_fire_flicker {

    namespace {

        using engine::types::LevelLightObject;
        using engine::types::LightTable;
        using engine::types::PointLight;
        using engine::types::RegionManager;

        // The converted Part I map the fire records live in.
        constexpr const char* kLevel = "hun-checkpoint-bookstore";

        // ---- the records ----------------------------------------------------
        // Table 0 holds two fire point lights; the walk and the write both stop
        // at that pair.
        constexpr int kFireN = 2;

        // Per record: the upstairs barrel and the stairs one (the can's base).
        constexpr float kBaseIntensity[kFireN] = { 3.2f, 6.930239f };

        constexpr std::size_t kRecord = sizeof(PointLight);

        // ---- the walk's bounds ----------------------------------------------
        constexpr std::uint32_t kMaxLevelObjects = 400;  // level objects per walk
        constexpr std::uint8_t  kMaxLightTables  = 16;    // runtime tables per level object
        constexpr std::uint32_t kRuntimeVersion  = 0xa;   // table 0 = the login-time runtime copy
        constexpr int           kMaxPoints       = 64;    // point records per table

        // ---- diagnostic caps -------------------------------------------------
        constexpr int kDiagObjects = 64;   // level objects logged once
        constexpr int kDiagPoints  = 4;    // point records detailed per table
        constexpr int kLogCap      = 12;   // "no flicker" / "flicker on" lines

        // ---- cadence ---------------------------------------------------------
        // At 60 fps the level check runs once a second and the walk the frame
        // after it.
        constexpr unsigned kFramesPerSecond = 60;
        constexpr double   kMsPerSecond     = 1000.0;

        // ---- the flicker envelope -------------------------------------------
        // f(t, k) = mean + sum(amp * sin(t * freq + phase * ph))
        //              + crossAmp * sin(t * crossFreqA + crossPhaseA * ph)
        //                         * sin(t * crossFreqB + crossPhaseB * ph)
        // with ph = k * phaseStep, clamped to [min, max], times the record base.
        // The layered-sine evaluation itself is engine::math.
        constexpr engine::math::SineLayer kHarmonics[] = {
            { 0.07, 10.7, 1.0 },
            { 0.05, 27.3, 2.0 },
            { 0.04, 4.1,  0.5 },
        };
        constexpr int kHarmonicN = static_cast<int>(sizeof kHarmonics / sizeof *kHarmonics);
        constexpr double kCrossAmp    = 0.03;
        constexpr double kCrossFreqA  = 53.0;
        constexpr double kCrossPhaseA = 3.0;
        constexpr double kCrossFreqB  = 1.3;
        constexpr double kCrossPhaseB = 1.0;
        constexpr double kMean        = 0.86;
        constexpr double kPhaseStep   = 2.399;   // the two barrels out of step
        constexpr double kMinFactor   = 0.6;
        constexpr double kMaxFactor   = 1.1;

        bool Matches(const PointLight* p, int k)
        {
            return p->SameExceptProbeFields(kFirePatterns[k]);
        }

        // -> the runtime point records of the level's light table 0, or nullptr
        // with *why set.
        PointLight* FindPoints(const RegionManager* mgr, std::uint32_t& countOut, const char** why)
        {
            countOut = 0;
            *why = "no level object has the fire lights";
            if (!mgr || !engine::ptr::Readable(mgr, offsetof(RegionManager, levels) + sizeof(void*))) {
                *why = "no region manager";
                return nullptr;
            }
            const std::uint32_t n = mgr->levelCount;
            LevelLightObject* const* arr = mgr->levels;
            for (std::uint32_t i = 0; i < n && i < kMaxLevelObjects; ++i) {
                if (!arr || !engine::ptr::Readable(arr + i, sizeof *arr))
                    break;
                LevelLightObject* o = arr[i];
                if (!o || !engine::ptr::Readable(o, sizeof(LevelLightObject)))
                    continue;
                const std::uint8_t nt = o->tableCount;
                LightTable* const* rt = o->runtimeTables;
                if (!nt || nt > kMaxLightTables || !rt || !engine::ptr::Readable(rt, sizeof *rt)
                    || !rt[0] || !engine::ptr::Readable(rt[0], sizeof(LightTable)))
                    continue;
                LightTable* lt = rt[0];
                const std::uint32_t np = lt->pointCount;
                PointLight* pts = lt->points;

                // One diagnostic line per level object with a runtime light
                // table: is the fire table alive, and what does it hold?
                {
                    static LevelLightObject* seen[kDiagObjects];
                    static int ns = 0;
                    bool dup = false;
                    for (int q = 0; q < ns; ++q)
                        if (seen[q] == o)
                            dup = true;
                    if (!dup && ns < kDiagObjects) {
                        seen[ns++] = o;
                        TO1_LOG("p1 fire diag: level object %p tables %u table0 version %u points %u spots %u ortho %u points@%p%s\n",
                            static_cast<void*>(o), static_cast<unsigned>(nt),
                            static_cast<unsigned>(lt->version), static_cast<unsigned>(np),
                            static_cast<unsigned>(lt->spotCount),
                            static_cast<unsigned>(lt->orthoCount), static_cast<void*>(pts),
                            (np && pts && engine::ptr::Readable(pts, kRecord)) ? "" : " (no readable points)");
                        if (np && np < static_cast<std::uint32_t>(kMaxPoints) && pts
                            && engine::ptr::Readable(pts, kRecord * np))
                            for (std::uint32_t q = 0; q < np && q < static_cast<std::uint32_t>(kDiagPoints); ++q)
                                TO1_LOG("p1 fire diag:   point %u pos %.2f %.2f %.2f radius %.2f intensity %.3f flags %08x vol %.3f\n",
                                    static_cast<unsigned>(q),
                                    static_cast<double>(pts[q].x), static_cast<double>(pts[q].y),
                                    static_cast<double>(pts[q].z), static_cast<double>(pts[q].radius),
                                    static_cast<double>(pts[q].intensity),
                                    static_cast<unsigned>(pts[q].flags),
                                    static_cast<double>(pts[q].volumetricScale));
                    }
                }

                if (lt->version != kRuntimeVersion || np < static_cast<std::uint32_t>(kFireN)
                    || np > static_cast<std::uint32_t>(kMaxPoints) || !pts
                    || !engine::ptr::Readable(pts, kRecord * np))
                    continue;
                if (!Matches(&pts[0], 0) || !Matches(&pts[1], 1))
                    continue;
                countOut = np;
                return pts;
            }
            return nullptr;
        }

        PointLight* Points(std::uint32_t& countOut, const char** why)
        {
            const auto* slot = reinterpret_cast<RegionManager* const*>(
                engine::exe::GameModule() + engine::addresses::kRegionManager);
            if (!engine::ptr::Readable(slot, sizeof *slot))
                return nullptr;
            return FindPoints(*slot, countOut, why);
        }

        float Flicker(double t, int k)
        {
            const double ph = k * kPhaseStep;
            const double f = engine::math::SineSum(t, ph, kHarmonics, kHarmonicN, kMean)
                + engine::math::SineProduct(t, kCrossAmp, kCrossFreqA, kCrossPhaseA * ph,
                    kCrossFreqB, kCrossPhaseB * ph);
            return static_cast<float>(kBaseIntensity[k]
                * std::clamp(f, kMinFactor, kMaxFactor));
        }

        bool LevelLoaded()
        {
            const std::uint64_t r = DC::Call<"is-level-loaded?">(SID(kLevel));
            return r && r != static_cast<std::uint64_t>(-1);
        }

    } // namespace

    void Tick(bool inMatch)
    {
        static unsigned frame = 0;
        static int loaded = 0;
        static int state = -1;
        static const char* lastWhy = nullptr;
        static PointLight* pts = nullptr;
        static std::uint32_t np = 0;

        if (!inMatch) {
            loaded = 0;
            state = -1;
            lastWhy = nullptr;
            pts = nullptr;
            return;
        }
        if (engine::flag::Present("t2r-no-p1-fire-flicker.txt"))
            return;

        if ((frame++ % kFramesPerSecond) == 0)
            loaded = LevelLoaded() ? 1 : 0;
        if (!loaded) {
            state = -1;
            pts = nullptr;
            return;
        }

        if (pts && (!engine::ptr::Readable(pts, kFireN * kRecord)
            || !Matches(&pts[0], 0) || !Matches(&pts[1], 1)))
            pts = nullptr;
        if (!pts && (frame % kFramesPerSecond) == 1) {
            const char* why = nullptr;
            pts = Points(np, &why);
            if (!pts && why) {
                static int nl = 0;
                if (why != lastWhy && nl < kLogCap) {
                    ++nl;
                    TO1_LOG("immersion: p1 fire: no flicker - %s\n", why);
                }
                lastWhy = why;
            }
        }
        if (!pts) {
            state = 0;
            return;
        }

        const double t = static_cast<double>(GetTickCount64()) / kMsPerSecond;
        for (int k = 0; k < kFireN; ++k)
            *reinterpret_cast<volatile float*>(&pts[k].intensity) = Flicker(t, k);

        if (state != 1) {
            static int nl = 0;
            if (nl < kLogCap) {
                ++nl;
                TO1_LOG("immersion: p1 fire: flicker on (runtime light table 0 at %p, %u point lights, records 0 and 1 = the fire lights; intensity %.2f..%.2f, record 0 / 1 bases 3.2 / 6.93)\n",
                    static_cast<void*>(pts), static_cast<unsigned>(np),
                    static_cast<double>(kBaseIntensity[0] * kMinFactor),
                    static_cast<double>(kBaseIntensity[1] * kMaxFactor));
            }
            state = 1;
            lastWhy = nullptr;
        }
    }

    void Reset()
    {
        // per-match state is local to Tick; nothing session-scoped
    }

} // namespace gameplay::p1_fire_flicker
