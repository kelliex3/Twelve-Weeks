#pragma once

// Combat views: bullet args, death action, further player views and controller vtables.
// Part of engine/types/process.hpp; include that umbrella header, not this file directly.

#include "engine/types/process/common.hpp"
#include "engine/types/process/core.hpp"
#include "engine/types/process/player.hpp"

namespace engine::types {

    // ---- BulletArgs: a projectile's bullet-args record, its Process at +0x6C0 ----------
    inline constexpr std::uintptr_t kProjectileBulletArgs = 0x6C0;

    struct BulletArgs : EngineObject {
        std::uint8_t reserved000[kProjectileBulletArgs];
        Process      process;          // +0x6C0
    };
    static_assert(offsetof(BulletArgs, process) == kProjectileBulletArgs);

    // The death-action controller at Player +0x2fd0: its vtable must be the
    // paired comp vtable, and it back-references the player at +0x118.
    // The death-action controller vtable slots the mod calls (Start at +0x28,
    // the ragdoll Start action at +0x38).
    struct DeathActionCompVTable : EngineObject {
        std::uint8_t reserved000[::engine::vtable_slots::death_comp::kStart];
        void*        start;                    // +0x28
        std::uint8_t reserved30[0x38 - 0x30];
        void*        ragdollStart;             // +0x38
    };
    static_assert(offsetof(DeathActionCompVTable, start) == ::engine::vtable_slots::death_comp::kStart);
    static_assert(offsetof(DeathActionCompVTable, ragdollStart) == 0x38);

    struct DeathActionComp : EngineObject {
        DeathActionCompVTable* vtable;        // +0x00
        std::uint8_t  reserved008[0x40 - 0x08];
        std::int32_t  hp;                    // +0x40 the body's current health
        std::uint8_t  reserved044[0x118 - 0x44];
        Player*        owner;                 // +0x118 the player back-reference
    };
    static_assert(offsetof(DeathActionComp, hp) == 0x40);
    static_assert(offsetof(DeathActionComp, owner) == 0x118);

    // The death action the Start hook receives: three process refs at
    // +0x38/+0x40/+0x48 (the FadeToState animation; all null on the inert
    // move-action the ragdoll itself starts).
    struct DeathAction : EngineObject {
        std::uint8_t   reserved000[0x38];
        Process*       a38;            // +0x38
        Process*       a40;            // +0x40
        void*          fts;            // +0x48  the FadeToState animation
    };
    static_assert(offsetof(DeathAction, a38) == 0x38);
    static_assert(offsetof(DeathAction, a40) == 0x40);
    static_assert(offsetof(DeathAction, fts) == 0x48);

    // ---- further Player views ----------------------------------------------------------
    // Alternatives to Player above (same object, different range): pick the one that
    // covers the fields you read so the Readable(sizeof) probe stays the modelled prefix.

    // Controller shells: the object starts with its vtable pointer.
    struct IkControlVTable;
    struct HealthControlVTable;

    struct IkController : EngineObject {
        IkControlVTable* vtable;             // +0x0
        std::uint8_t     reserved08[0x320 - 0x08];
        std::uint64_t*   holsterHolder[2];    // +0x320 / +0x328 the holster overlay holders
    };
    static_assert(offsetof(IkController, holsterHolder) == 0x320);
    struct HealthController : EngineObject {
        HealthControlVTable* vtable;        // +0x0
    };

    // The weapon-IK controller pointer.
    struct PlayerIkView : EngineObject {
        std::uint8_t  reserved000[0x2fc8];
        IkController* ikController;         // +0x2fc8
    };
    static_assert(offsetof(PlayerIkView, ikController) == 0x2fc8);

    // The skeleton-override byte and the health object.
    struct PlayerBodyView : EngineObject {
        std::uint8_t      reserved000[0x608];
        std::uint8_t      skeleton;          // +0x608  rig override (1 Ellie, 2 Abby)
        std::uint8_t      reserved609[0x610 - 0x609];
        HealthController* health;           // +0x610  health object
    };
    static_assert(offsetof(PlayerBodyView, skeleton) == 0x608);
    static_assert(offsetof(PlayerBodyView, health) == 0x610);

    // The gun-side word (1 = default, 0 = swapped).
    struct PlayerGunSideView : EngineObject {
        std::uint8_t  reserved000[0x4820];
        std::uint32_t gunSide;              // +0x4820
    };
    static_assert(offsetof(PlayerGunSideView, gunSide) == 0x4820);

    // The animation-parameter blob pointer.
    struct PlayerAnimParamsView : EngineObject {
        std::uint8_t   reserved000[0x50b8];
        AnimParamBlob* animParams;          // +0x50b8
    };
    static_assert(offsetof(PlayerAnimParamsView, animParams) == 0x50b8);

    // ---- controller vtables the mod calls through (named slots, no magic offsets) ------
    using ObjectGetterFn = std::uintptr_t(__fastcall*)(std::uintptr_t);
    using FloatGetterFn  = float(__fastcall*)(std::uintptr_t);
    using HealthNotifyFn = void(__fastcall*)(std::uintptr_t);

    struct PlayerVTable : EngineObject {
        std::uint8_t   reserved000[::engine::vtable_slots::character::kHeldWeapon];
        ObjectGetterFn getNpcWeapon;         // +0xD38
        std::uint8_t   reservedD40[
            ::engine::vtable_slots::character::kMeleeAction
            - (::engine::vtable_slots::character::kHeldWeapon + sizeof(std::uintptr_t))];
        ObjectGetterFn getMeleeAction;       // +0xE90
        std::uint8_t   reservedE98[0x1180 - ::engine::vtable_slots::character::kMeleeAction - sizeof(std::uintptr_t)];
        ObjectGetterFn getHealthController;  // +0x1180
    };
    static_assert(offsetof(PlayerVTable, getNpcWeapon) == ::engine::vtable_slots::character::kHeldWeapon);
    static_assert(offsetof(PlayerVTable, getMeleeAction) == ::engine::vtable_slots::character::kMeleeAction);
    static_assert(offsetof(PlayerVTable, getHealthController) == 0x1180);

    struct IkControlVTable : EngineObject {
        std::uint8_t   reserved000[0x238];
        FloatGetterFn  getFade;             // +0x238
    };
    static_assert(offsetof(IkControlVTable, getFade) == 0x238);

    struct HealthControlVTable : EngineObject {
        std::uint8_t   reserved000[0x30];
        HealthNotifyFn notify;              // +0x30
    };
    static_assert(offsetof(HealthControlVTable, notify) == 0x30);
} // namespace engine::types
