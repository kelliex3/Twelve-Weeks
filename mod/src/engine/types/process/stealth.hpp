#pragma once

// The stealth controller chain and the CharacterProne subsystem.
// Part of engine/types/process.hpp; include that umbrella header, not this file directly.

#include "engine/types/process/common.hpp"

namespace engine::types {

    // ---- the stealth controller chain (the prone subsystem) ----------------------------
    // Player +0x31f8 -> PlayerStealthController; its handle -> a slot table -> the
    // CharacterProne subsystem at handle.offset, whose id must match handle.id.
    struct StealthHandle : EngineObject {
        StealthHandleSlot* object;             // +0x00
        std::uint32_t  offset;                 // +0x08
        std::uint32_t  id;                     // +0x0C
    };
    static_assert(offsetof(StealthHandle, object) == 0x00);
    static_assert(offsetof(StealthHandle, offset) == 0x08);
    static_assert(offsetof(StealthHandle, id) == 0x0C);

    struct PlayerStealthController : EngineObject {
        std::uint8_t  reserved000[0x118];
        StealthHandle handle;                  // +0x118
    };
    static_assert(offsetof(PlayerStealthController, handle) == 0x118);

    // What handle.object points at: the subsystem pointer at +8.
    struct StealthHandleSlot : EngineObject {
        std::uint8_t   reserved00[8];
        CproneSubsystem* subsystem;              // +0x08
    };
    static_assert(offsetof(StealthHandleSlot, subsystem) == 0x08);

    // The CharacterProne subsystem prefix (its id at +0x78).
    struct CproneSubsystem : EngineObject {
        std::uint8_t  reserved00[0x78];
        std::uint32_t id;                      // +0x78
        std::uint8_t  reserved7C[0x1e1 - 0x7c];
        std::uint8_t  supine;                  // +0x1e1 the supine flag SetSupine writes
    };
    static_assert(offsetof(CproneSubsystem, id) == 0x78);
    static_assert(offsetof(CproneSubsystem, supine) == 0x1e1);
} // namespace engine::types
