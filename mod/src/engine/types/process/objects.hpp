#pragma once

// Aux objects hanging off a process: blood pool, death chain, slot tables, world transform.
// Part of engine/types/process.hpp; include that umbrella header, not this file directly.

#include "engine/types/process/common.hpp"

namespace engine::types {

    // The blood module pool (the particle module holder) and the global slot
    // that points at it.
    struct BloodPool : EngineObject {
        std::uint8_t reserved000[0x300];
        volatile std::int32_t busy;   // +0x300
    };
    static_assert(offsetof(BloodPool, busy) == 0x300);

    struct BloodPoolSlot : EngineObject {
        std::uint8_t reserved000[0x70];
        BloodPool*   pool;           // +0x70
    };
    static_assert(offsetof(BloodPoolSlot, pool) == 0x70);

    // A region aux SfxProcess: the magic at +0, the handle at +0x18 (a
    // HandleSlot) and the process id at +0x20.
    struct AuxSfxProcess : EngineObject {
        std::uint64_t  magic;           // +0x00
        std::uint8_t   reserved08[0x18 - 0x08];
        HandleSlot*    handle;          // +0x18
        std::uint32_t  id;              // +0x20
    };
    static_assert(offsetof(AuxSfxProcess, handle) == 0x18);
    static_assert(offsetof(AuxSfxProcess, id) == 0x20);


    // The death-state chain: Process +0x98 -> holder -> state ref (+0x10 data)
    // -> data (+0x18 name). DeathState() walks it to the current state's name.
    struct DeathStateHolder : EngineObject {
        DeathStateRef* state;            // +0x00
    };
    struct DeathStateRef : EngineObject {
        std::uint8_t   reserved00[0x10];
        DeathStateData* data;            // +0x10
    };
    struct DeathStateData : EngineObject {
        std::uint8_t   reserved00[0x18];
        StringId64     name;             // +0x18 the current state's name
    };
    // The engine's Death state name (ext VDF_DEATH_STATE).
    inline constexpr StringId64 kDeathStateSid = 0xb05f8bdc266380cdULL;

    // The character controller prefix voxchar reads.
    struct CharacterController : EngineObject {
        std::uint8_t   reserved00[0x50];
        SlotTable*     slot;        // +0x50 the slot table
        std::uint32_t  ownerId;     // +0x58 matched against the process id
        std::uint8_t   reserved5c[0x660 - 0x5c];
        CharacterView* character;   // +0x660
    };
    static_assert(offsetof(CharacterController, slot) == 0x50);
    static_assert(offsetof(CharacterController, ownerId) == 0x58);
    static_assert(offsetof(CharacterController, character) == 0x660);

    // The slot table a character controller points at: the process in the
    // second word (voxchar reads it).
    struct SlotTable : EngineObject {
        std::uintptr_t reserved0;
        Process* process;   // +0x08
    };
    static_assert(offsetof(SlotTable, process) == 0x08);

    // The held-weapon frame the ammo natives read (0xB30 bytes). Only its
    // vtable and size are modelled: no field is read by offset.
    struct WeaponFrame : EngineObject {
        void* const* vtable;             // +0x00
        std::uint8_t reserved008[0xb30 - 0x08];
    };
    static_assert(sizeof(WeaponFrame) == 0xb30);

    // The world-transform sub-object a Process carries at +0x100. Opaque:
    // only the engine's locator reader interprets its contents.
    struct WorldTransform : EngineObject {
        std::uint8_t opaque00[0x30];
        // The Level process's background pointer (ext Process +0x130). Other
        // processes keep engine transform data here; the field is shared
        // because the offset lives inside the common Process prefix.
        void*        background;   // +0x30
        std::uint8_t opaque38[0x18];
    };
    static_assert(sizeof(WorldTransform) == 0x50);
    static_assert(offsetof(WorldTransform, background) == 0x30);
    struct HandleSlot : EngineObject {
        std::uint8_t reserved00[8];
        Process*     process;      // +0x08
    };
    static_assert(offsetof(HandleSlot, process) == 0x08);

} // namespace engine::types
