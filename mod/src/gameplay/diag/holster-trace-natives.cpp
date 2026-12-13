// holster-trace-natives.cpp - the traced DC native handler thunks.
//
// A native is dispatched through the function pointer stored in its DcValue
// record (rec->val[SCRIPT_FUNC_INDEX]); the tracer swaps that data entry for a
// thunk that forwards the exact __fastcall argument list and returns the
// original's DcValue unchanged, then records argc/argv/result. A thunk is
// required here rather than a safetyhook code hook: we are changing one table
// entry, not a function's code, so there is no instruction site to patch and
// no per-call way to tell which of the 16 records was reached. The write goes
// through engine::patch::WritePointer (the record page may be read-only).
//
// Log "htr:". Not runtime-verified.

#include "gameplay/diag/holster-trace-internal.hpp"

#include "engine/core/memory/patch.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"

#include <cstdio>
#include <iterator>

namespace gameplay::holster_trace {

    namespace {

        using DcCallFn = DcValue(__fastcall*)(int argc, DcValue* argv, uint64_t sec);

        // The traced natives, in HTR_NAT_NAME order.
        enum Native : int {
            kHolsterPlayerWeapon = 0,
            kHolsterPlayerWeaponInstantly,
            kHolsterPlayerWeaponPhysically,
            kPlayerInstantDrawWeaponByName,
            kPlayerInstantDrawWeapon,
            kPlayerDrawWeaponByName,
            kNpcHolsterWeapon,
            kHolsterNpcWeaponPhysically,
            kPlayerDisableUnholstering,
            kPlayerDisableMeleeUnholster,
            kPlayerDisableAutoUnholster,
            kGivePlayerWeapon,
            kCancelMeleeAction,
            kNpcGiveWeapon,
            kNpcDestroyWeapon,
            kHolsterPistolForCrafting,
            kNativeCount,
        };

        const char* const kNativeName[kNativeCount] = {
            "holster-player-weapon", "holster-player-weapon-instantly", "holster-player-weapon-physically",
            "player-instant-draw-weapon-by-name", "player-instant-draw-weapon", "player-draw-weapon-by-name",
            "npc-holster-weapon", "holster-npc-weapon-physically", "player-disable-unholstering",
            "player-disable-melee-unholster", "player-disable-auto-unholster", "give-player-weapon",
            "cancel-melee-action", "npc-give-weapon", "npc-destroy-weapon", "holster-pistol-for-crafting",
        };
        static_assert(std::size(kNativeName) == kNativeCount);

        constexpr std::uint64_t kReassertMinMs = 30;  // the unholster disables re-assert every frame

        DcCallFn g_nativeOriginal[kNativeCount] = {};
        int g_nativeWrapped = 0;
        bool g_nativeLogged = false;

        template <int I>
        DcValue __fastcall NativeThunk(int argc, DcValue* argv, uint64_t sec)
        {
            DcValue ret = g_nativeOriginal[I](argc, argv, sec);
            static std::uint64_t lastMs[kNativeCount] = {};
            const std::uint64_t now = detail::NowMs();
            // the unholster disables are re-asserted every frame: keep one
            if (I >= kPlayerDisableUnholstering && I <= kPlayerDisableAutoUnholster
                && now - lastMs[I] < kReassertMinMs)
                return ret;
            lastMs[I] = now;
            const std::uint64_t a0 = argc > 0 && argv ? argv->val[0] : 0;
            const std::uint64_t a1 = argc > 1 && argv ? argv->val[1] : 0;
            Note(static_cast<int>(detail::Kind::kNative), detail::kBodyOwn,
                static_cast<std::uint64_t>(I), a0, a1, ret.val[0], 0);
            return ret;
        }

        const DcCallFn kThunks[kNativeCount] = {
            &NativeThunk<kHolsterPlayerWeapon>, &NativeThunk<kHolsterPlayerWeaponInstantly>,
            &NativeThunk<kHolsterPlayerWeaponPhysically>, &NativeThunk<kPlayerInstantDrawWeaponByName>,
            &NativeThunk<kPlayerInstantDrawWeapon>, &NativeThunk<kPlayerDrawWeaponByName>,
            &NativeThunk<kNpcHolsterWeapon>, &NativeThunk<kHolsterNpcWeaponPhysically>,
            &NativeThunk<kPlayerDisableUnholstering>, &NativeThunk<kPlayerDisableMeleeUnholster>,
            &NativeThunk<kPlayerDisableAutoUnholster>, &NativeThunk<kGivePlayerWeapon>,
            &NativeThunk<kCancelMeleeAction>, &NativeThunk<kNpcGiveWeapon>,
            &NativeThunk<kNpcDestroyWeapon>, &NativeThunk<kHolsterPistolForCrafting>,
        };

    } // namespace

    void WrapNatives()
    {
        if (g_nativeWrapped == kNativeCount) return;
        int n = 0;
        char miss[400];
        int q = 0;
        miss[0] = 0;
        for (int i = 0; i < kNativeCount; ++i) {
            if (g_nativeOriginal[i]) { ++n; continue; }
            DcValue* rec = const_cast<DcValue*>(DcManager::Lookup(SID(kNativeName[i])));
            DcCallFn fn = rec ? reinterpret_cast<DcCallFn>(rec->val[SCRIPT_FUNC_INDEX]) : nullptr;
            if (!fn || !engine::ptr::Executable(reinterpret_cast<uintptr_t>(fn))) {
                q += std::snprintf(miss + q, sizeof miss - static_cast<size_t>(q), " %s", kNativeName[i]);
                continue;
            }
            if (!engine::patch::WritePointer(reinterpret_cast<void**>(&rec->val[SCRIPT_FUNC_INDEX]),
                                             reinterpret_cast<void*>(kThunks[i])))
                continue;
            g_nativeOriginal[i] = fn;
            ++n;
        }
        if (!g_nativeLogged && n == kNativeCount) {
            g_nativeLogged = true;
            TO1_LOG("htr: %d of %d natives wrapped", n, kNativeCount);
        }
        g_nativeWrapped = n;
    }

} // namespace gameplay::holster_trace
