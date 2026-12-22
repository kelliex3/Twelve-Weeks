#pragma once

// Process itself: the flags word, vtable and the modelled prefix.
// Part of engine/types/process.hpp; include that umbrella header, not this file directly.

#include "engine/types/process/common.hpp"
#include "engine/types/process/draw.hpp"
#include "engine/types/process/objects.hpp"

namespace engine::types {

    // ---- Process: the prefix every body / prop object shares ---------------------------
    // The Process flags word (+0x180) as a bitfield.
    struct ProcessFlagBits {
        std::uint64_t reserved0 : 1;
        std::uint64_t inUse     : 1;   // bit1: the weather voice path sets it
        std::uint64_t rest      : 62;
    };
    static_assert(sizeof(ProcessFlagBits) == 8);

    union ProcessFlags {
        std::uint64_t   raw;          // the whole word
        ProcessFlagBits bits;
    };
    static_assert(sizeof(ProcessFlags) == 8);

    struct Process : EngineObject {
        void* const*   vtable;                // +0x00
        std::uint8_t   reserved008[0x32 - 0x08];
        std::uint8_t   handleResolved;          // +0x32  set by the engine's handle resolve
        std::uint8_t   reserved033[0x80 - 0x33];
        HandleSlot*    handleSlot;             // +0x80  process handle slot (slot+0x8 = process)
        std::uint8_t   reserved088[0x94 - 0x88];
        std::uint32_t  id;                      // +0x94  process id
        DeathStateHolder* deathState;          // +0x98  the state chain root
        std::uint8_t   reserved0A0[0xc0 - 0xa0];
        std::uint64_t  objectHandle;           // +0xc0  the object handle every spawned process carries
        std::uint8_t   reservedc8[0x100 - 0xc8];
        WorldTransform world;                  // +0x100
        std::uint8_t   reserved150[0x180 - 0x150];
        ProcessFlags   flags;                  // +0x180
        std::uint8_t   reserved188[0x1b0 - 0x188];
        DrawControl*   drawControl;            // +0x1b0
    };
    static_assert(sizeof(Process) == 0x1b8);    // modelled prefix only
    static_assert(offsetof(Process, vtable) == 0x00);
    static_assert(offsetof(Process, handleResolved) == 0x32);
    static_assert(offsetof(Process, handleSlot) == 0x80);
    static_assert(offsetof(Process, id) == 0x94);
    static_assert(offsetof(Process, deathState) == 0x98);
    static_assert(offsetof(Process, objectHandle) == 0xc0);
    static_assert(offsetof(Process, world) == 0x100);
    static_assert(offsetof(Process, flags) == 0x180);
    static_assert(offsetof(Process, drawControl) == 0x1b0);


    // The ragdoll motion type that means "the physics drives the body".
    inline constexpr std::uint32_t kMotionPhysicsDriven = 3;

    // The voice process: a Process with the voice id past its prefix (the
    // flags word is Process::flags at +0x180).
    struct VoiceProcess : Process {
        std::uint8_t reserved1B8[0x1d0 - sizeof(Process)];
        std::uint32_t voice;           // +0x1d0
        std::uint8_t reserved1D4[0x490 - 0x1d4];
        float         fade;            // +0x490 the bed fade the update sends
    };
    static_assert(offsetof(VoiceProcess, voice) == 0x1d0);
    static_assert(offsetof(VoiceProcess, fade) == 0x490);
} // namespace engine::types
