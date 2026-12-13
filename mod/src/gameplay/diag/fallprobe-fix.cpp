// fallprobe-fix.cpp - the FALL FIX half of the lethal-fall decision (port of
// fallprobe.c's fh_install and fh_g_tick for the same game build).
//
// Three kill paths are repointed at our own constants in a code cave near the
// exe: the fall-die probe distance (stock 6.0 m), the fast-fall speed (stock
// -10 m/s, repointed as a 4-float vector), and the +0x278 fall-height compare
// plus its G readers (stock G ~5.9 m). The landing tier covers the new bounds.
// Each site is validated by what its rip-relative operand points at, so a moved
// instruction fails closed instead of corrupting code.
//
// Every exe RVA is a kFall* name from engine/core/exec/addresses.hpp, every
// instruction form a Patterns:: name, and the page mechanics are engine::patch's. Log "fall-die
// distance:" / "fall G site:". Not runtime-verified.

#include "gameplay/diag/fallprobe-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/patch.hpp"
#include "engine/core/memory/ptr.hpp"
#include "log.hpp"

#include <cstddef>
#include <cstdint>

namespace gameplay::fallprobe::detail {

    namespace {

        // The disp32 operand of the 8-byte VEX rip-relative instructions we repoint.
        constexpr std::size_t kRip32Offset = 4;
        // The cave allocation: one executable page.
        constexpr std::size_t kCaveBytes = 0x1000;

        // The shipped thresholds the guards expect (a moved build fails closed).
        constexpr float kStockDieDistance = 6.0f;   // predicted-drop kill distance
        constexpr float kStockDieSpeed    = -10.0f; // fast-fall kill speed (x4 vector)

        // The game rewrites G to ~5.9 every frame; rewrite it back only while it
        // is in this band, so we never fight a writer that set something else.
        constexpr float kGravityRewriteLo = 5.85f;
        constexpr float kGravityRewriteHi = 5.95f;
        constexpr int   kGravityLogLimit  = 8;

        // The G state machine: unchecked -> watching (rewriting) -> done (disabled).
        enum class GState : int { kUnchecked = 0, kWatching = 1, kDone = 2 };

        LethalFallTuning*  g_cave = nullptr;
        GState g_gState = GState::kUnchecked;

        // One G reader: a pinned rip-relative load/compare that must still target
        // the global G, and a label for the log.
        struct GReader {
            std::uintptr_t site;
            const Patterns::Pattern* op;
            const char* what;
        };

        const GReader kGReaders[] = {
            { engine::addresses::kFallGReaderHeightQuery,   &Patterns::FallVmovssXmm0Rip,   "q280 (exe+b876f0) lethal height" },
            { engine::addresses::kFallGReaderCtlLatch,      &Patterns::FallVmovssXmm0Rip,   "fall controller lethal latch (exe+b8b26a)" },
            { engine::addresses::kFallGReaderLanding,       &Patterns::FallVcomissXmm12Rip, "landing function (exe+e06c90)" },
            { engine::addresses::kFallGReaderLanding2,      &Patterns::FallVcomissXmm2Rip,  "landing function 2 (exe+e07780)" },
            { engine::addresses::kFallGReaderHeightCompare, &Patterns::FallVcomissXmm2Rip,  "fall height > G query (exe+b87604)" },
        };

        // Does the pinned instruction at `site` still target `expected`?
        bool SiteTargets(std::uintptr_t site, const Patterns::Pattern& op, std::uintptr_t expected)
        {
            return engine::scan::Pinned(op, site)
                && engine::scan::Rel32Targets(site, kRip32Offset, expected);
        }

        // Repoint the (already validated) instruction at `site` at `target`.
        bool RepointAt(std::uintptr_t site, const void* target)
        {
            return engine::patch::RepointRip32(engine::exe::At<std::uint8_t>(site), kRip32Offset, target);
        }

    } // namespace

    LethalFallTuning* FallTuning() noexcept
    {
        return g_cave;
    }

    void InstallFallFix()
    {
        if (engine::flag::Present("t2r-no-fall-fix.txt")) {
            TO1_LOG("fall fix: off (t2r-no-fall-fix.txt) - stock fall kill thresholds");
            return;
        }
        if (!engine::exe::Bytes())
            return;

        // ---- the predicted-drop kill distance (stock 6.0 m) ----
        const float stockDie = engine::ptr::Load<float>(engine::exe::At<float>(engine::addresses::kFallDieDistanceConst));
        if (!SiteTargets(engine::addresses::kFallDieDistanceSite, Patterns::FallVcomissXmm1Rip, engine::addresses::kFallDieDistanceConst)
            || stockDie != kStockDieDistance) {
            TO1_LOG("HOOK FAIL fall-die distance: exe+%x differs, not patched",
                static_cast<unsigned>(engine::addresses::kFallDieDistanceSite));
        } else {
            if (!g_cave)
                g_cave = static_cast<LethalFallTuning*>(engine::patch::AllocNear(engine::exe::Bytes(), kCaveBytes));
            if (!g_cave) {
                TO1_LOG("fall-die distance: no memory near the exe");
                return;
            }
            g_cave->dieMin = kFallDieMin;
            for (float& s : g_cave->speed)
                s = -kFallDieSpeed;
            g_cave->lethalH = kFallLethalM;
            g_cave->g = kFallLethalM;
            if (RepointAt(engine::addresses::kFallDieDistanceSite, &g_cave->dieMin))
                TO1_LOG("fall-die distance: the predicted-drop kill threshold is %.1f m (stock 6.0)",
                    static_cast<double>(kFallDieMin));

            // ---- the fast-fall kill speed (stock -10 m/s x4) ----
            const float* cst = engine::exe::At<float>(engine::addresses::kFallDieSpeedConst);
            const bool speedStock = engine::ptr::ReadableArray(cst, 4)
                && cst[0] == kStockDieSpeed && cst[3] == kStockDieSpeed;
            if (SiteTargets(engine::addresses::kFallDieSpeedSite, Patterns::FallVmovupsXmm0Rip, engine::addresses::kFallDieSpeedConst)
                && speedStock) {
                if (RepointAt(engine::addresses::kFallDieSpeedSite, g_cave->speed))
                    TO1_LOG("fall-die speed: the fast-fall kill threshold is %.1f m/s (stock 10.0)",
                        static_cast<double>(kFallDieSpeed));
            } else {
                TO1_LOG("HOOK FAIL fall-die speed: exe+%x differs, not patched",
                    static_cast<unsigned>(engine::addresses::kFallDieSpeedSite));
            }

            // ---- the +0x278 fall-height compare ----
            if (SiteTargets(engine::addresses::kFallHeightSite, Patterns::FallVcomissXmm2Rip, engine::addresses::kFallGravity)) {
                if (RepointAt(engine::addresses::kFallHeightSite, &g_cave->lethalH))
                    TO1_LOG("fall-lethal height: the +0x278 query compares against %.1f m (stock G ~5 m)",
                        static_cast<double>(kFallLethalM));
            } else {
                TO1_LOG("HOOK FAIL fall-lethal height: exe+%x differs, not patched",
                    static_cast<unsigned>(engine::addresses::kFallHeightSite));
            }

            // ---- the G readers (bisect switch) ----
            if (engine::flag::Present("t2r-no-fall-sites.txt")) {
                TO1_LOG("fall G sites: off (t2r-no-fall-sites.txt)");
            } else {
                for (const GReader& r : kGReaders) {
                    if (!SiteTargets(r.site, *r.op, engine::addresses::kFallGravity)) {
                        TO1_LOG("HOOK FAIL fall G site %s: exe+%x differs, not patched", r.what,
                            static_cast<unsigned>(r.site));
                        continue;
                    }
                    if (RepointAt(r.site, &g_cave->g))
                        TO1_LOG("fall G site: %s now reads %.1f m from our cave (stock: the global G, 5.9)",
                            r.what, static_cast<double>(kFallLethalM));
                }
            }
        }
    }

    void TickFallGravity()
    {
        if (g_gState == GState::kDone)
            return;
        if (engine::flag::Present("t2r-no-fall-fix.txt") || engine::flag::Present("t2r-no-fall-g.txt")) {
            g_gState = GState::kDone;
            TO1_LOG("fall lethal G: off (switch file) - stock 5.9 m");
            return;
        }
        g_gState = GState::kWatching;
        float* g = engine::exe::At<float>(engine::addresses::kFallGravity);
        if (!engine::ptr::Writable(reinterpret_cast<std::uintptr_t>(g), sizeof *g))
            return;
        // the game writes 5.9 again after our set: watched every frame
        if (*g > kGravityRewriteLo && *g < kGravityRewriteHi) {
            static int nset = 0;
            *g = kFallLethalM;
            if (nset < kGravityLogLimit) {
                ++nset;
                TO1_LOG("fall lethal G: exe+%x 5.9 -> %.1f m (the MP lethal fall height, all readers; set #%d)",
                    static_cast<unsigned>(engine::addresses::kFallGravity), static_cast<double>(kFallLethalM), nset);
            }
        }
    }

    void ResetFallGravity()
    {
        // the patches are process-wide; a session reset does not undo them
        g_gState = GState::kUnchecked;
    }

} // namespace gameplay::fallprobe::detail
