// levelcull.cpp - per-map runtime level hides (port of tools/ext/levelcull.c).
//
// The hide lists are the ext's own data (empty in the public source: a level is
// only hidden once it was measured invisible from the play box). The framework
// - map detection by is-level-loaded?, set-level-visible(level, 0), the 2 s
// re-assert, and showing everything again on opt-out / leaving the match - is
// complete. Log "level cull:". Not runtime-verified.

#include "gameplay/levelcull.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "sid/sid.hpp"

#include <windows.h>

namespace gameplay::levelcull {

    namespace {

        struct MapCull { const char* mapLevel; const char* const* hide; };

        // the hide lists: a level name per measured-invisible level (NULL = none)
        const char* const kSupermarket[] = { nullptr };
        const char* const kBookstore[]   = { nullptr };

        const MapCull kMaps[] = {
            { "to1-pvp-jackson-market", kSupermarket },
            { "to1-pvp-p1-bookstore",   kBookstore },
        };
        constexpr int kMapsN = static_cast<int>(sizeof kMaps / sizeof *kMaps);

        int gMap = -1;

        void Apply(int m, bool vis)
        {
            int n = 0;
            for (const char* const* l = kMaps[m].hide; *l; ++l, ++n)
                DC::Call<"set-level-visible">(SID(*l), vis ? 1u : 0u);
            static int nl = 0;
            if (nl < 12 && n) {
                ++nl;
                TO1_LOG("level cull: %s %d levels of %s", vis ? "showed" : "hid", n, kMaps[m].mapLevel);
            }
        }

    } // namespace

    bool Off() noexcept { return engine::flag::Present("t2r-no-level-cull.txt"); }

    void Tick(bool inMatch) noexcept
    {
        static unsigned fr = 0;
        static uint64_t last = 0;
        if (!inMatch) { gMap = -1; fr = 0; return; }
        if (Off()) {
            if (gMap >= 0) Apply(gMap, true);
            gMap = -1;
            return;
        }
        if (gMap < 0 && (fr++ % 60) == 0) {
            for (int m = 0; m < kMapsN; ++m) {
                if (!kMaps[m].hide[0]) continue;
                const uint64_t sid = SID(kMaps[m].mapLevel);
                const uint64_t l = DC::Call<"is-level-loaded?">(sid);
                if (l && l != ~0ULL) { gMap = m; last = 0; break; }
            }
        }
        if (gMap < 0) return;
        const uint64_t now = GetTickCount64();
        if (now - last >= 2000) { last = now; Apply(gMap, false); }
    }

    void Reset()
    {
        gMap = -1;
    }

} // namespace gameplay::levelcull
