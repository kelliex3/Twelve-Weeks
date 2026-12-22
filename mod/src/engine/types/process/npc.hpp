#pragma once

// NPC process views: ragdoll, composite, pathfind.
// Part of engine/types/process.hpp; include that umbrella header, not this file directly.

#include "engine/types/process/common.hpp"
#include "engine/types/process/core.hpp"

namespace engine::types {

    // ---- NpcRagdoll: the ragdoll-handoff fields of an NPC process ----------------------
    // The death blow sets the ragdoll delay; the dying tick reads the composite's
    // motion type and the allowed bit, and forces the ragdoll on through the ctrl.
    struct RagdollComposite;

    // The composite at +0x898 is the ext's `dhb_bodies` source: its control
    // (+0x140) back-references the body, count +0x14, body array +0x60, stride
    // 0x110 (engine/types/process/guards.hpp CompositeBody).
    struct NpcRagdoll : Process {              // Process inherited at +0
        std::uint8_t   reserved000[0x898 - sizeof(Process)];
        RagdollComposite* composite;           // +0x898
        std::uint8_t   reserved8A0[0x9FD - 0x8a0];
        struct AllowedBits : EngineObject {
            std::uint8_t allowed : 1;          // bit0  ragdoll allowed
            std::uint8_t rest    : 7;
        } allowedFlags;                       // +0x9FD
        std::uint8_t   reserved9FE[0x1C2C - 0x9fe];
        float          delay;                 // +0x1C2C  seconds (-1 = default)
    };
    static_assert(offsetof(NpcRagdoll, composite) == 0x898);
    static_assert(offsetof(NpcRagdoll, allowedFlags) == 0x9FD);
    static_assert(offsetof(NpcRagdoll, delay) == 0x1C2C);

    // ---- RagdollComposite: the ragdoll components of a character ----------------------
    struct RagdollComposite : EngineObject {
        std::uint8_t   reserved00[0x68];
        std::uint32_t  motionType;            // +0x68  kMotionPhysicsDriven = physics
        std::uint8_t   reserved6C[0x140 - 0x6c];
        RagdollCtrl* ctrl;                  // +0x140  RagdollCtrl*
    };
    static_assert(offsetof(RagdollComposite, motionType) == 0x68);
    static_assert(offsetof(RagdollComposite, ctrl) == 0x140);

    // ---- RagdollCtrl: the on/off latch of the ragdoll controller -----------------------
    struct RagdollCtrl : EngineObject {
        std::uint8_t reserved00[0x44];
        struct OnBits : EngineObject {
            std::uint8_t on   : 1;             // bit0  the ragdoll is on
            std::uint8_t rest : 7;
        } flags;                              // +0x44
    };
    static_assert(offsetof(RagdollCtrl, flags) == 0x44);

    // ---- PathfindManager: the nav request-handle allocator -----------------------------
    struct PathfindManager : EngineObject {
        std::uint8_t   reserved00[0x10];
        PathfindRequest* elements;               // +0x10  the request array
        std::uint8_t   reserved18[0x20 - 0x18];
        std::uint64_t* bitmap;                 // +0x20  one bit per live request
        std::uint32_t  capacity;               // +0x28
        std::uint8_t   reserved2C[0x38 - 0x2c];
        std::uint32_t  bitmapWords;            // +0x38
        std::uint8_t   reserved3C[0x48 - 0x3c];
        std::uint64_t  stride;                 // +0x48  bytes per request entry
    };
    static_assert(offsetof(PathfindManager, elements) == 0x10);
    static_assert(offsetof(PathfindManager, bitmap) == 0x20);
    static_assert(offsetof(PathfindManager, capacity) == 0x28);
    static_assert(offsetof(PathfindManager, bitmapWords) == 0x38);
    static_assert(offsetof(PathfindManager, stride) == 0x48);

    // ---- PathfindRequest: one entry of the manager's array -----------------------------
    struct PathfindRequest : EngineObject {
        std::uint8_t  reserved00[0x31];
        struct FlagBits : EngineObject {
            std::uint8_t reserved : 1;
            std::uint8_t stale    : 1;         // bit1  the request is no longer live
            std::uint8_t rest     : 6;
        } flags;                              // +0x31
        std::uint8_t  reserved32[0x38 - 0x32];
        std::uint16_t generation;             // +0x38  must equal handle >> 16
    };
    static_assert(offsetof(PathfindRequest, flags) == 0x31);
    static_assert(offsetof(PathfindRequest, generation) == 0x38);

    // ---- NpcPathfind: the NPC process's pathfind request handle ------------------------
    struct NpcPathfind : Process {             // Process inherited at +0
        std::uint8_t  reserved00[0x74F8 - sizeof(Process)];
        std::uint32_t requestHandle;          // +0x74F8  low 16 = index, high 16 = generation
    };
    static_assert(offsetof(NpcPathfind, requestHandle) == 0x74F8);
} // namespace engine::types
