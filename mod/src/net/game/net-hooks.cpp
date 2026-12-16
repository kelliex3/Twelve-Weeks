// net-hooks.cpp - the hook-set orchestrator. The hook bodies were split by
// domain into net-hooks-{combat,melee,guards,lifecycle,shoulder}.cpp; the
// shared seam is net-hooks-internal.hpp and every RVA lives in
// engine/core/exec/addresses.hpp.

#include "log.hpp"            // TO1_LOG must precede net-common.hpp -> engine/script.hpp
#include "net-hooks.hpp"
#include "net-hooks-internal.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"

#include <cstring>

namespace net::hooks {

    namespace {

        bool    g_installed = false;
        uint8_t g_overlayOrig[4];
        bool    g_overlaySaved = false;

        void WriteBytes(uintptr_t addr, const uint8_t* bytes, size_t n)
        {
            DWORD old;
            VirtualProtect(reinterpret_cast<void*>(addr), n, PAGE_EXECUTE_READWRITE, &old);
            memcpy(reinterpret_cast<void*>(addr), bytes, n);
            VirtualProtect(reinterpret_cast<void*>(addr), n, old, &old);
        }

    }

    void InstallMultiplayerHooks()
    {
        if (g_installed) return;
        g_installed = true;

        const uint8_t kOverlayRet[] = { 0x48, 0x89, 0xC8, 0xC3 };
        const uintptr_t overlay =
            ::engine::exe::GameModule() + ::engine::addresses::kHookOverlayRetStub;
        if (!g_overlaySaved) {
            memcpy(g_overlayOrig, reinterpret_cast<void*>(overlay), sizeof(g_overlayOrig));
            g_overlaySaved = true;
        }
        WriteBytes(overlay, kOverlayRet, sizeof(kOverlayRet));

        InstallCombatHooks();
        InstallMeleeHooks();
        InstallGuardHooks();
        InstallLifecycleHooks();
        InstallShoulderHooks();

        TO1_LOG("[HOOKS] multiplayer hook set installed\n");
    }

    void RemoveMultiplayerHooks()
    {
        if (!g_installed) return;

        RemoveCombatHooks();
        RemoveMeleeHooks();
        RemoveGuardHooks();
        RemoveLifecycleHooks();
        RemoveShoulderHooks();

        if (g_overlaySaved)
            WriteBytes(::engine::exe::GameModule() + ::engine::addresses::kHookOverlayRetStub,
                       g_overlayOrig, sizeof(g_overlayOrig));

        g_installed = false;
        TO1_LOG("[HOOKS] multiplayer hook set removed\n");
    }

} // namespace net::hooks
