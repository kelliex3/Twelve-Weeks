#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// Typed views of the breakable-glass objects and the generic engine event the
// glass sync hook touches, modelled from tools/ext/glass.c (tlou-ii.exe 1.6.0 PC).
// Only the fields the hook reads are modelled; each is pinned by offsetof, and
// the trailing reserve keeps sizeof at the ext's readability probe, so a game
// update that moves something fails a static_assert instead of reading garbage.
namespace engine::types {

    // obj+0x640: the breakable's state word. The break handler sets bit 0.
    struct BreakableFlags : EngineObject {
        std::uint32_t broken   : 1;   // +0x640 bit 0
        std::uint32_t reserved : 31;
    };
    static_assert(sizeof(BreakableFlags) == 4);

    struct BreakablePane;

    // obj+0x80: the event target slot. Its +0x8 points back at the pane it
    // belongs to; {slot, id} is the target handle the event sender takes.
    struct EventSlot : EngineObject {
        std::uint8_t   reserved00[0x8];
        BreakablePane* owner;        // +0x8
    };
    static_assert(sizeof(EventSlot) == 0x10);
    static_assert(offsetof(EventSlot, owner) == 0x8);

    // A SimpleBreakable / BigBreakable object (the handler's `obj`).
    struct BreakablePane : EngineObject {
        std::uint64_t vtable;        // +0x00
        std::uint8_t  reserved08[0x80 - 0x08];
        EventSlot*    slot;          // +0x80
        std::uint8_t  reserved88[0x94 - 0x88];
        std::uint32_t id;            // +0x94  target id (with slot)
        std::uint8_t  reserved98[0xc0 - 0x98];
        std::uint64_t paneId;        // +0xc0  level-name sid; the wire's lookup key
        std::uint8_t  reservedc8[0x640 - 0xc8];
        BreakableFlags flags;       // +0x640
        std::uint8_t  reserved644[0x700 - 0x644];   // the ext probes 0x700 readable
    };
    static_assert(sizeof(BreakablePane) == 0x700);
    static_assert(offsetof(BreakablePane, slot) == 0x80);
    static_assert(offsetof(BreakablePane, id) == 0x94);
    static_assert(offsetof(BreakablePane, paneId) == 0xc0);
    static_assert(offsetof(BreakablePane, flags) == 0x640);

    // One generic engine Event arg (16 bytes): the engine's reader takes the low
    // u64 as the value and a tag at +0xc decides how to read it (1 bool,
    // 2-5 / 10 u32, 6 float).
    struct EventArg : EngineObject {
        std::uint64_t value;        // +0x0
        std::uint32_t aux;          // +0x8
        std::uint16_t tag;          // +0xc
        std::uint16_t pad;          // +0xe
    };
    static_assert(sizeof(EventArg) == 0x10);
    static_assert(offsetof(EventArg, tag) == 0xc);

    // The generic engine Event prefix the breakable handler reads (0x130 bytes):
    // hash at +0, args from +0x28, arg count at +0x128.
    struct BreakableEvent : EngineObject {
        std::uint64_t hash;         // +0x00
        std::uint64_t sender;       // +0x08
        std::uint8_t  reserved10[0x18 - 0x10];
        std::uint64_t result;       // +0x18
        std::uint8_t  reserved20[0x28 - 0x20];
        EventArg      args[16];     // +0x28 + 0x10 * i
        std::int16_t  argCount;     // +0x128
        std::uint8_t  reserved12a[0x130 - 0x12a];
    };
    static_assert(sizeof(BreakableEvent) == 0x130);
    static_assert(offsetof(BreakableEvent, hash) == 0x00);
    static_assert(offsetof(BreakableEvent, args) == 0x28);
    static_assert(offsetof(BreakableEvent, argCount) == 0x128);

    // The 16-byte event target handle the engine sender takes: {slot, id}.
    struct EventTarget : EngineObject {
        EventSlot*    slot;        // +0x0
        std::uint32_t id;          // +0x8
        std::uint32_t pad;         // +0xc
    };
    static_assert(sizeof(EventTarget) == 0x10);
    static_assert(offsetof(EventTarget, id) == 0x8);

    // The break event's hash (built inline by the Havok destruction code).
    inline constexpr std::uint64_t kBreakableBreakEvent = 0x2ccc09d462355d58ull;

} // namespace engine::types
