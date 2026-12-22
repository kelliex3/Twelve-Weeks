#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// Typed views of the melee controller and the melee search / snapshot objects
// net-engine and net-hooks read. Every field is pinned by offsetof.
namespace engine::types {

    struct MeleeEventData;   // defined below

    struct MeleeController;

    // The melee controller vtable slots the mod calls through.
    using MeleeStopActionFn   = void(__fastcall*)(MeleeController*, StringId64);
    using MeleeStealthAvailFn = void*(__fastcall*)(void*);

    struct MeleeControlVTable : EngineObject {
        std::uint8_t   reserved000[0x128];
        MeleeStopActionFn   stopAction;    // +0x128
        std::uint8_t   reserved130[0x200 - 0x130];
        MeleeStealthAvailFn stealthAvail;  // +0x200
    };
    static_assert(offsetof(MeleeControlVTable, stopAction) == 0x128);
    static_assert(offsetof(MeleeControlVTable, stealthAvail) == 0x200);

    struct MeleeController : EngineObject {
        MeleeControlVTable* vtable;        // +0x0
        std::uint8_t        reserved08[0x118 - 0x08];
        Player*      player;         // +0x118
    };
    static_assert(offsetof(MeleeController, player) == 0x118);


    // A melee target snapshot: the candidate's sid at +0x20.
    struct MeleeSnapshot : EngineObject {
        std::uint8_t  reserved00[0x20];
        std::uint64_t sid;                 // +0x20
    };
    static_assert(offsetof(MeleeSnapshot, sid) == 0x20);

    // One melee event: its data block pointer at +0x20.
    struct MeleeEvent : EngineObject {
        std::uint8_t   reserved00[0x20];
        MeleeEventData* data;              // +0x20
    };
    static_assert(offsetof(MeleeEvent, data) == 0x20);

    // The event's data block: the half-float damage radius at +0x10 and height at +0x14.
    struct MeleeEventData : EngineObject {
        std::uint8_t  reserved00[0x10];
        std::uint16_t radius;             // +0x10 (half)
        std::uint8_t  reserved12[0x14 - 0x12];
        std::uint16_t height;             // +0x14 (half)
    };
    static_assert(offsetof(MeleeEventData, radius) == 0x10);
    static_assert(offsetof(MeleeEventData, height) == 0x14);

    // The melee move search object: the attacker set and its debug context.
    // Cross-reference: winmm/src/net/game/net-hooks.cpp names the same two
    // fields (kMeleeSearchCharSets = 0x40, kMeleeSearchDebugContext = 0x4A50)
    // and resolves the set with addresses::kMeleeSearchAttackerSet / Process.
    struct MeleeSearch : EngineObject {
        std::uint8_t   reserved00[0x40];
        void*          charSets;           // +0x40  opaque attacker set, passed whole to the engine
        std::uint8_t   reserved48[0x4A50 - 0x48];
        const char*    debugContext;       // +0x4A50
    };
    static_assert(offsetof(MeleeSearch, charSets) == 0x40);
    static_assert(offsetof(MeleeSearch, debugContext) == 0x4A50);

} // namespace engine::types
