// holster-trace-sites.cpp - symbol resolution and the trace-only mid hooks on
// the engine entries.
//
// Every site is a Patterns:: entry pinned at an engine::addresses::kHolster*
// RVA (the ReparentWeapons site is the existing kWeaponReparent) and verified
// with engine::scan::Pinned before Utility::MakeMidHook installs it: the engine
// function runs unchanged and only rcx/rdx/r8/r9 are recorded. No local byte
// arrays and no exe+0x... arithmetic.
//
// Log "htr:". Not runtime-verified.

#include "gameplay/diag/holster-trace-internal.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/memory.hpp"
#include "log.hpp"

#include <cstdio>
#include <iterator>

namespace gameplay::holster_trace {

    namespace {

        constexpr int kMaxExtSymbols = 64;
        constexpr std::uint64_t kSymbolWindow = 0x6000;  // how far past a symbol an address may be

        struct ExtSymbol {
            std::uint64_t at;
            const char* name;
        };
        ExtSymbol g_ext[kMaxExtSymbols];
        int g_extCount = 0;

        // One traced engine entry: the pattern that validates it, its RVA and
        // the event kind it reports.
        struct Site {
            const Patterns::Pattern* pattern;
            std::uintptr_t rva;
            detail::Kind kind;
        };
        const Site kSites[] = {
            { &Patterns::HolsterSitePutIn,              engine::addresses::kHolsterPutIn,               detail::Kind::kPutInHolster },
            { &Patterns::HolsterSitePutWeapon,          engine::addresses::kHolsterPutWeapon,           detail::Kind::kPutWeaponInHolster },
            { &Patterns::HolsterSiteReparent,           engine::addresses::kWeaponReparent,             detail::Kind::kReparentWeapons },
            { &Patterns::HolsterSiteNpcHolster,         engine::addresses::kHolsterNpcHolster,          detail::Kind::kNpcGripHolster },
            { &Patterns::HolsterSiteNpcGrip,            engine::addresses::kHolsterNpcGrip,             detail::Kind::kNpcGripSet },
            { &Patterns::HolsterSiteNpcGestureHolster,  engine::addresses::kHolsterNpcGestureHolster,   detail::Kind::kNpcHolsterGesture },
            { &Patterns::HolsterSiteNpcGestureUnholster, engine::addresses::kHolsterNpcGestureUnholster, detail::Kind::kNpcUnholsterGesture },
            { &Patterns::HolsterSiteNpcQuick,           engine::addresses::kHolsterNpcQuick,            detail::Kind::kNpcQuickSlowHolster },
        };
        constexpr int kSiteCount = static_cast<int>(std::size(kSites));

        bool g_sitesDone = false;

        void SiteHook(SafetyHookContext& ctx)
        {
            if (!On()) return;
            int site = -1;
            for (int i = 0; i < kSiteCount; ++i)
                if (ctx.rip == reinterpret_cast<std::uint64_t>(engine::exe::At(kSites[i].rva))) { site = i; break; }
            if (site < 0) return;
            // rcx / rdx / r8 / r9 = the entry's args (this + 3, or the specific ones)
            Note(static_cast<int>(kSites[site].kind), detail::kBodyEngineSite,
                ctx.rcx, ctx.rdx, ctx.r8, ctx.r9, ctx.rip);
        }

    } // namespace

    void RegisterSymbol(void* fn, const char* name) noexcept
    {
        if (g_extCount < kMaxExtSymbols) {
            g_ext[g_extCount].at = reinterpret_cast<std::uint64_t>(fn);
            g_ext[g_extCount].name = name;
            ++g_extCount;
        }
    }

    namespace detail {

        void Symbolize(std::uint64_t address, char* out, std::size_t n) noexcept
        {
            const std::uintptr_t game = engine::exe::GameModule();
            if (game && engine::exe::InImage(static_cast<std::uintptr_t>(address))) {
                std::snprintf(out, n, "exe+%llx", static_cast<unsigned long long>(address - game));
                return;
            }
            const std::uintptr_t own = engine::exe::OwnModule();
            static const std::size_t ownSize =
                Utility::memory::get_module_size(reinterpret_cast<HMODULE>(own)).value_or(0);
            if (own && ownSize && address >= own && address < own + ownSize) {
                const char* best = nullptr;
                std::uint64_t bestAt = 0;
                for (int i = 0; i < g_extCount; ++i)
                    if (g_ext[i].at <= address && address - g_ext[i].at < kSymbolWindow && g_ext[i].at > bestAt) {
                        bestAt = g_ext[i].at;
                        best = g_ext[i].name;
                    }
                if (best)
                    std::snprintf(out, n, "mod+%llx(~%s+%llx)", static_cast<unsigned long long>(address - own), best,
                        static_cast<unsigned long long>(address - bestAt));
                else
                    std::snprintf(out, n, "mod+%llx", static_cast<unsigned long long>(address - own));
                return;
            }
            std::snprintf(out, n, "%llx", static_cast<unsigned long long>(address));
        }

    } // namespace detail

    void InstallSites()
    {
#ifdef TO1_RELEASE
        return;   // dev only (ext: not installed in T2R_RELEASE)
#else
        if (g_sitesDone) return;
        g_sitesDone = true;
        int ok = 0;
        for (const Site& st : kSites) {
            void* const at = engine::exe::At(st.rva);
            if (!engine::scan::Pinned(*st.pattern, reinterpret_cast<std::uintptr_t>(at))) {
                TO1_LOG("htr: site exe+%x differs, not hooked", static_cast<unsigned>(st.rva));
                continue;
            }
            if (Utility::MakeMidHook(at, SiteHook, L"holster_trace", L"HtrSite")) ++ok;
        }
        TO1_LOG("htr: %d of %d engine sites hooked (args recorded, the engine function runs unchanged)", ok, kSiteCount);
#endif
    }

} // namespace gameplay::holster_trace
