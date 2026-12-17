#pragma once

#include "net/match/items/stockpickup-core.hpp"

#include <cstdint>

// Native `stockpickup.c` ps50: enemy-gun ammo pickups -> supply-box ammo pickup.
// `t2r-stock-pickup-ps50-old.txt`. No raw VA hooks; native spawn hook seam.
namespace net::match::stockpickup {

    using AmmoProcessFn = uint64_t (*)(uint64_t pickup);                 // `get-ammo-process-from-weapon-pickup`
    using ItemIdFn = uint64_t (*)(uint64_t pickup);                       // `item-pickup-get-item-id`
    using AmountFn = uint64_t (*)(uint64_t pickup);                       // `item-pickup-get-amount`
    using KillFn = void (*)(uint64_t);                                    // `kill-entity`
    using SpawnFn = uint64_t (*)(uint64_t item, const float pos[3], uint64_t count);  // `box_spawn_like`
    using PosFn = bool (*)(uint64_t pickup, float pos[3]);                // pickup locator

    void SetAmmoProcessFn(AmmoProcessFn fn); void SetItemIdFn(ItemIdFn fn); void SetAmountFn(AmountFn fn);
    void SetKillFn(KillFn fn); void SetSpawnFn(SpawnFn fn); void SetPosFn(PosFn fn);

    void Reset(); void Tick();
    void OnSpawn(uint64_t handle, int via);      // native `spawn-item-pickup-*` hook seam
    void NoteContainerPickup(uint64_t handle, const char* containerName); // `get-openable-spawned-pickup`
    bool Off();

} // namespace net::match::stockpickup
