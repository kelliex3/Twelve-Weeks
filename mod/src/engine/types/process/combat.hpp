#pragma once

// Combat views: bullet args, death action, further player views and controller vtables.
// Part of engine/types/process.hpp; include that umbrella header, not this file directly.

#include "engine/types/process/common.hpp"
#include "engine/types/process/core.hpp"
#include "engine/types/process/player.hpp"

namespace engine::types {

    // ---- BulletArgs: a projectile's bullet-args record, its Process at +0x6C0 ----------
    // The listen-mode reveal code (placedbomb2013.c RE notes) reads a gate flag of
    // the projectile's settings at Process +0x18C; that sits inside the Process
    // prefix we already model (reserved188), so it does not change BulletArgs'
    // shape or the Process::id read this view exists for.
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

    // The FadeToState object an action points at: the animation and its layer
    // (vdh_start reads exactly these two words; the object is at least 0x18).
    struct FadeToState : EngineObject {
        std::uint8_t  reserved00[0x08];
        std::uint64_t anim;            // +0x08
        std::uint64_t layer;           // +0x10
    };
    static_assert(offsetof(FadeToState, anim) == 0x08);
    static_assert(offsetof(FadeToState, layer) == 0x10);

    // The death action the Start hook receives: three object refs at
    // +0x38/+0x40/+0x48 (end / wait / the FadeToState; all null on the inert
    // move-action the ragdoll itself starts).
    struct DeathAction : EngineObject {
        std::uint8_t   reserved000[0x38];
        void*          endObj;         // +0x38
        void*          waitObj;        // +0x40
        FadeToState*   fts;            // +0x48
    };
    static_assert(offsetof(DeathAction, endObj) == 0x38);
    static_assert(offsetof(DeathAction, waitObj) == 0x40);
    static_assert(offsetof(DeathAction, fts) == 0x48);

    // ---- further Player views ----------------------------------------------------------
    // Alternatives to Player above (same object, different range): pick the one that
    // covers the fields you read so the Readable(sizeof) probe stays the modelled prefix.

    // Controller shells: the object starts with its vtable pointer.
    struct IkControlVTable;
    struct HealthControlVTable;

    // The arrow-stuck controller at Player +0x3218: vtable slots +0x190 claim,
    // +0x198 OnArrowStuck, +0x1b0 clear; the arrow handle words at +0xe0/+0xe8.
    struct ArrowController : EngineObject {
        std::uint8_t reserved000[0xe0];
        std::uint64_t arrowHandle;        // +0xe0
        std::uint64_t arrowSettings;      // +0xe8
    };
    static_assert(offsetof(ArrowController, arrowHandle) == 0xe0);
    static_assert(offsetof(ArrowController, arrowSettings) == 0xe8);

    // The aim controller at Player +0x2f88 (vtable, blocked byte at +0x2c0).
    struct AimControl : EngineObject {
        void* const* vtable;               // +0x00
        std::uint8_t reserved08[0x2c0 - 0x08];
        std::uint8_t blocked;              // +0x2c0
    };
    static_assert(offsetof(AimControl, blocked) == 0x2c0);

    struct IkController : EngineObject {
        IkControlVTable* vtable;             // +0x0
        std::uint8_t     reserved08[0x320 - 0x08];
        std::uint64_t*   holsterHolder[2];    // +0x320 / +0x328 the holster overlay holders
    };
    static_assert(offsetof(IkController, holsterHolder) == 0x320);
    struct HealthController : EngineObject {
        HealthControlVTable* vtable;        // +0x0
    };

    // The weapon-IK controller pointer. The ext calls this object the
    // PlayerWeaponAnimControl (vtable 0x142cf9f90); IkController's
    // +0x320/+0x328 words are the two weapon-holster overlay holders.
    struct PlayerIkView : EngineObject {
        std::uint8_t  reserved000[0x2fc8];
        IkController* ikController;         // +0x2fc8
    };
    static_assert(offsetof(PlayerIkView, ikController) == 0x2fc8);

    // The skeleton-override byte and the health object.
    struct PlayerBodyView : EngineObject {
        std::uint8_t      reserved000[0x608];
        // ApplyWeaponSkeleton writes the held weapon's stock-table index here
        // (0 for ids it does not know, which is why clone weapons need a fix).
        std::uint8_t      weaponSkeleton;    // +0x608
        std::uint8_t      reserved609[0x610 - 0x609];
        HealthController* health;           // +0x610  health object
    };
    static_assert(offsetof(PlayerBodyView, weaponSkeleton) == 0x608);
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
