#pragma once

#include "net-hooks.hpp"
#include "net/match/player/net-player.hpp"

#include "engine/types/attack-info.hpp"
#include "engine/types/process.hpp"

#include <cstdint>

// Shared seam for the split net-hooks TUs (ported from the ext's many hook
// owners). It carries only what more than one domain needs: two pure pointer
// helpers, the shared hit-report path, the death-blow exemption state, and
// each domain's install / remove entry point.
namespace net::hooks {

    namespace detail {

        // The remote puppet owning an engine process pointer, or null.
        inline NetPlayer* RemoteByPtr(uintptr_t v)
        {
            if (!v || v < 0x10000) return nullptr;
            NetPlayer* p = NetPlayers::FromEnginePtr(v);
            return (p && !p->IsLocal()) ? p : nullptr;
        }

        // The attacker process named by an AttackInfo (handle at +8, id at +16).
        inline uintptr_t AttackerFromAttackInfo(uintptr_t attackInfo)
        {
            auto* ai = reinterpret_cast<::engine::types::AttackInfo*>(attackInfo);
            if (!ai->attackerHandle) return 0;
            auto* slot = reinterpret_cast<::engine::types::HandleSlot*>(ai->attackerHandle);
            uintptr_t cand = reinterpret_cast<uintptr_t>(slot->process);
            if (cand && reinterpret_cast<::engine::types::Process*>(cand)->id == ai->attackerInstance)
                return cand;
            return 0;
        }

        // A local hit we landed on a puppet: the shared ledger / wire / feedback path.
        bool ReportLocalHitOnPuppet(NetPlayer& puppet, uint64_t weapon, uint64_t ammo,
                                    float damage, bool headshot);

        // Death-blow exemption state, owned by SetDeathBlowVictim.
        bool DeathBlowVictimIs(uintptr_t victim);
        bool DeathBlowHealthIs(uintptr_t health);

    } // namespace detail

    // Per-domain install / remove, driven by InstallMultiplayerHooks.
    void InstallCombatHooks();    void RemoveCombatHooks();
    void InstallMeleeHooks();     void RemoveMeleeHooks();
    void InstallGuardHooks();     void RemoveGuardHooks();
    void InstallLifecycleHooks(); void RemoveLifecycleHooks();
    void InstallShoulderHooks();  void RemoveShoulderHooks();

}
