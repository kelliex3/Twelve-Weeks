#pragma once

// Pad / input command table and the local camera manager.
// Part of engine/types/process.hpp; include that umbrella header, not this file directly.

#include "engine/types/process/common.hpp"

namespace engine::types {

    // ---- Pad: the engine Joypad the input hooks read / write ---------------------------
    // Only what the mod touches is named: the four stick pairs at the front, the
    // button mask at +0x528.
    struct Pad : EngineObject {
        float         stick[8];                    // +0x000..0x1f: four stick pairs
        std::uint8_t  reserved020[0x138 - 0x20];
        std::uint64_t heldMask;                    // +0x138 raw held input mask (ext Joypad+0x138)
        std::uint8_t  reserved140[0x528 - 0x140];
        std::uint64_t buttons;                     // +0x528 button mask
        std::uint8_t  tail[0x540 - 0x528 - sizeof(std::uint64_t)];
    };
    static_assert(sizeof(Pad) == 0x540);
    static_assert(offsetof(Pad, heldMask) == 0x138);
    static_assert(offsetof(Pad, buttons) == 0x528);

    // The local player's camera manager (ext IcamManager) and the slot it is
    // reached through.
    struct CameraDestination;   // opaque: only its address is compared

    struct IcamManager : EngineObject {
        std::uint8_t   reserved000[0x94];
        std::int32_t   generation;      // +0x94
        std::uint8_t   reserved098[0x130 - 0x98];
        CameraDestination* mainCamera;  // +0x130 the main view's camera destination
    };
    static_assert(offsetof(IcamManager, generation) == 0x94);
    static_assert(offsetof(IcamManager, mainCamera) == 0x130);

    struct IcamSlot : EngineObject {
        std::uintptr_t reserved0;
        IcamManager*   manager;         // +0x08
    };
    static_assert(offsetof(IcamSlot, manager) == 0x08);

    // One row of the engine's input command table.
    struct PadCommandEntry : EngineObject {
        std::uint32_t kind;        // CommandKind
        float         threshold;
        std::uint64_t mask;        // input bit(s); bit 63 = must not be injected

        constexpr PadCommandEntry() = default;
        constexpr PadCommandEntry(std::uint32_t k, float th, std::uint64_t m)
            : kind(k), threshold(th), mask(m) {}
    };
    static_assert(sizeof(PadCommandEntry) == 16);
} // namespace engine::types
