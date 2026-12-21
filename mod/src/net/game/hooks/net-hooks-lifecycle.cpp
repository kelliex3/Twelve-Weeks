// net-hooks-lifecycle.cpp - player death / state, HUD root, crafting page and
// vox mute hooks (split from net-hooks.cpp).

#include "log.hpp"            // TO1_LOG must precede net-common.hpp -> engine/script.hpp
#include "net-hooks-internal.hpp"

#include "net-engine.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/types/process.hpp"

namespace net::hooks {

    namespace {

        using ::engine::types::HealthControlVTable;
        using ::engine::types::PlayerBodyView;
        using ::engine::types::PlayerVTable;

        SafetyHookInline g_hkDeathStateUpdate;
        typedef __int64(__fastcall* tBaseStateUpdate)(__int64);
        __int64 __fastcall hk_DeathStateUpdate(__int64 a1)
        {
            static const auto baseUpdate =
                ::engine::exe::Function<tBaseStateUpdate>(::engine::addresses::kDeathStateBaseUpdate);
            return baseUpdate(a1);
        }

        SafetyHookInline g_hkPlayerDeath;
        __int64 __fastcall hk_PlayerDeath(__int64 player)
        {
            auto* body = reinterpret_cast<PlayerBodyView*>(player);
            if (uintptr_t hc = reinterpret_cast<uintptr_t>(body->health))  // health notify
                reinterpret_cast<void(__fastcall*)(uintptr_t)>(
                    reinterpret_cast<HealthControlVTable*>(
                        *reinterpret_cast<uintptr_t*>(hc))->notify)(hc);

            auto* vt = reinterpret_cast<PlayerVTable*>(
                *reinterpret_cast<uintptr_t*>(player));
            if (vt->getHealthController) if (uintptr_t c =
                reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t)>(vt->getHealthController)(player))  // +4480 notify
                reinterpret_cast<void(__fastcall*)(uintptr_t)>(
                    reinterpret_cast<HealthControlVTable*>(
                        *reinterpret_cast<uintptr_t*>(c))->notify)(c);

            net::engine::RequestState(player, g_base + net::engine::kStateDescDeath);  // enter Death = animation
            return 0;
        }

        SafetyHookInline g_hkDestroyHudRoot;
        __int64 __fastcall hk_DestroyHudRoot()
        {
            if (NetPlayers::LocalPtr())
                return 0;
            return g_hkDestroyHudRoot.fastcall<__int64>();
        }

        SafetyHookInline g_hkCraftPush;
        SafetyHookInline g_hkCraftExit;
        volatile long    g_dCraftPage = 0;
        bool             g_backpackPageUp = false;

        // was winmm_patches.py: tab-native-backpack (EXPERIMENT, default off). When true the mod's
        // backpack store detour is not installed, so TAB opens the game's own backpack/crafting menu.
        constexpr bool kTabNativeBackpack = false;

        uintptr_t __fastcall hk_CraftPush(uintptr_t hud2, uintptr_t a2, int tab)
        {
            (void)hud2; (void)a2; (void)tab;
            if (!g_backpackPageUp) {
                MENU2::PUSH_PAGE(MenuStack::hudMenuStack, "to1/backpack-menu");
                g_backpackPageUp = true;
                const long n = _InterlockedIncrement(&g_dCraftPage);
                TO1_LOG("[backpack] default menu suppressed -> pushed to1/backpack-menu (%ld)\n", n);
            }
            return 0;
        }

        uintptr_t __fastcall hk_CraftExit(uintptr_t a1)
        {
            const uintptr_t r = g_hkCraftExit.fastcall<uintptr_t>(a1);
            if (g_backpackPageUp) {
                MENU2::POP_PAGE(SID("hudMenuStack"), SID("to1/backpack-menu"));
                g_backpackPageUp = false;
                TO1_LOG("[backpack] popped to1/backpack-menu\n");
            }
            return r;
        }

        SafetyHookInline g_hkVoxMute;
        bool __fastcall hk_VoxDeadMute(unsigned int playerIdx)
        {
            if (net::session::IsRunning())
                return false;
            return g_hkVoxMute.fastcall<bool>(playerIdx);
        }

        SafetyHookInline g_hkHideUninvolved;
        void __fastcall hk_HideUninvolvedOnDeath(uintptr_t deathState, uintptr_t dyingChar)
        {
            if (net::session::IsRunning())
                return;
            g_hkHideUninvolved.fastcall<void>(deathState, dyingChar);
        }

    } // namespace

    void ForceLocalDeath(const char* why)
    {
        if (!net::session::IsConnected()) return;
        const uintptr_t player = NetPlayers::LocalPtr();
        if (!player) return;
        if (PLAYER::IS_IN_STATE(SID("Death"))) return;   // the engine already got there

        TO1_LOG("[MELEE] forcing local death (%s) -- the finisher never landed its own kill\n",
            why ? why : "?");

        // Exactly what hk_PlayerDeath does: the two notifies, then the Death state.
        auto* body = reinterpret_cast<PlayerBodyView*>(player);
        if (uintptr_t hc = reinterpret_cast<uintptr_t>(body->health))
            reinterpret_cast<void(__fastcall*)(uintptr_t)>(
                reinterpret_cast<HealthControlVTable*>(
                    *reinterpret_cast<uintptr_t*>(hc))->notify)(hc);
        auto* vt = reinterpret_cast<PlayerVTable*>(*reinterpret_cast<uintptr_t*>(player));
        if (vt->getHealthController) if (uintptr_t c =
            reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t)>(vt->getHealthController)(player))
            reinterpret_cast<void(__fastcall*)(uintptr_t)>(
                reinterpret_cast<HealthControlVTable*>(
                    *reinterpret_cast<uintptr_t*>(c))->notify)(c);
        net::engine::RequestState(player, g_base + net::engine::kStateDescDeath);
    }

    void InstallLifecycleHooks()
    {
        // skip death sequence
        g_hkDeathStateUpdate = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookDeathStateUpdate),
            reinterpret_cast<void*>(hk_DeathStateUpdate));
        g_hkPlayerDeath = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookPlayerDeath),
            reinterpret_cast<void*>(hk_PlayerDeath));

        // stops engine from hiding npc/actor/cloths on local death
        g_hkHideUninvolved = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookHideUninvolved),
            reinterpret_cast<void*>(hk_HideUninvolvedOnDeath));

        // fix to prevent vox on other characters being muted on local player death
        g_hkVoxMute = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookVoxMute),
            reinterpret_cast<void*>(hk_VoxDeadMute));

        // custom crafting menu (was winmm_patches.py: tab-native-backpack -- skipped when
        // kTabNativeBackpack, leaving the game's native backpack/crafting menu on TAB)
        g_backpackPageUp = false;
        g_dCraftPage = 0;
        if (!kTabNativeBackpack) {
            g_hkCraftPush = safetyhook::create_inline(
                ::engine::exe::At(::engine::addresses::kHookCraftPush),
                reinterpret_cast<void*>(hk_CraftPush));
            g_hkCraftExit = safetyhook::create_inline(
                ::engine::exe::At(::engine::addresses::kHookCraftExit),
                reinterpret_cast<void*>(hk_CraftExit));
        }

        // remove
        g_hkDestroyHudRoot = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookDestroyHudRoot),
            reinterpret_cast<void*>(hk_DestroyHudRoot));
    }

    void RemoveLifecycleHooks()
    {
        g_hkDeathStateUpdate.reset();
        g_hkPlayerDeath.reset();
        g_hkDestroyHudRoot.reset();

        g_hkCraftPush.reset();
        g_hkCraftExit.reset();
        g_backpackPageUp = false;

        g_hkHideUninvolved.reset();
        g_hkVoxMute.reset();
    }

} // namespace net::hooks
