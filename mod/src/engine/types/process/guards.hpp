#pragma once

// Process-list / GUI owner guards, physics composite and joint cache views.
// Part of engine/types/process.hpp; include that umbrella header, not this file directly.

#include "engine/types/process/common.hpp"

namespace engine::types {

    // ---- process list / GUI owner guards (net-patches) ---------------------------------    // One node of the engine process list: the process word at +0x8.
    struct ProcessListNode : EngineObject {
        std::uint8_t   reserved0[0x8];
        Process*       process;            // +0x8
    };
    static_assert(offsetof(ProcessListNode, process) == 0x8);

    // The list object: the guarded head the singleton relink returns.
    struct ProcessList : EngineObject {
        std::uint8_t   reserved000[0x481568];
        ProcessListNode* head;             // +0x481568
    };
    static_assert(offsetof(ProcessList, head) == 0x481568);

    // The GUI2 owner vtable slot the call guard validates (purecall check).
    struct OwnerVTable : EngineObject {
        std::uint8_t   reserved00[0x30];
        void*          slot30;             // +0x30
    };
    static_assert(offsetof(OwnerVTable, slot30) == 0x30);

    // The owner object field the tail guard clears.
    struct OwnerTail : EngineObject {
        std::uint8_t   reserved00[0x98];
        void*          field98;            // +0x98
    };
    static_assert(offsetof(OwnerTail, field98) == 0x98);

    // The approximation-path manager the tap guard validates: its mask word at +0x20.
    struct ApproxPathManager : EngineObject {
        std::uint8_t   reserved00[0x20];
        std::uint64_t  mask;             // +0x20
    };
    static_assert(offsetof(ApproxPathManager, mask) == 0x20);

    // ---- physics composite + joint cache (net-hooks guards) ----------------------------
    // One body record of a composite (stride 0x110): its record index at +0x86.
    struct CompositeBodyRecord : EngineObject {
        std::uint8_t  reserved00[0x86];
        std::uint16_t recordIndex;         // +0x86
        std::uint8_t  reserved88[0x110 - 0x88];
    };
    static_assert(sizeof(CompositeBodyRecord) == 0x110);
    static_assert(offsetof(CompositeBodyRecord, recordIndex) == 0x86);

    // The control object hanging off a composite body (+0x140).
    struct CompositeCtrl : EngineObject {
        void*    owner;      // +0x00  back-reference to the composite body
        uint64_t unk08;      // +0x08
    };
    static_assert(offsetof(CompositeCtrl, owner) == 0x00);

    // The composite body array owner the phys-fx bind guard validates.
    struct CompositeBody : EngineObject {
        std::uint8_t   reserved00[0x8];
        void*          owner;             // +0x8
        std::uint8_t   reserved10[0x14 - 0x10];
        std::uint32_t  count;             // +0x14  numBodies
        std::uint32_t  cap;               // +0x18  maxBodies
        std::uint8_t   reserved1C[0x60 - 0x1c];
        CompositeBodyRecord* bodies;      // +0x60
        std::uint8_t   reserved68[0xD8 - 0x68];
        void*          records;           // +0xD8
        void*          joints;            // +0xE0
        std::uint8_t   reservedE8[0x140 - 0xE8];
        CompositeCtrl* ctrl;              // +0x140
    };
    static_assert(offsetof(CompositeBody, owner) == 0x8);
    static_assert(offsetof(CompositeBody, count) == 0x14);
    static_assert(offsetof(CompositeBody, cap) == 0x18);
    static_assert(offsetof(CompositeBody, bodies) == 0x60);
    static_assert(offsetof(CompositeBody, records) == 0xD8);
    static_assert(offsetof(CompositeBody, joints) == 0xE0);
    static_assert(offsetof(CompositeBody, ctrl) == 0x140);

    // The joint cache's joint count (the joint-index guard bound).
    struct JointCache : EngineObject {
        std::uint8_t  reserved00[0x48];
        std::uint64_t jointCount;         // +0x48
    };
    static_assert(offsetof(JointCache, jointCount) == 0x48);

    // The leg-IK modifier: a handle slot and an id resolved to the owning process.
    struct LegModifier : EngineObject {
        std::uint8_t   reserved00[0x38];
        HandleSlot*    handleSlot;        // +0x38
        std::uint32_t  id;                // +0x40
    };
    static_assert(offsetof(LegModifier, handleSlot) == 0x38);
    static_assert(offsetof(LegModifier, id) == 0x40);

    // The foot-plant IK parameters the puppet guard zeroes (the fields are
    // float bit patterns; the named ones are the engine's own defaults).
    struct FootPlantParams : EngineObject {
        std::uint32_t weight;             // +0x0   0.0f
        std::uint32_t blend;              // +0x4   0.2f
        std::uint32_t field08;            // +0x8
        std::uint32_t field0C;            // +0xc
        std::uint32_t exit;               // +0x10  0.05f
    };
    static_assert(offsetof(FootPlantParams, blend) == 0x4);
    static_assert(offsetof(FootPlantParams, exit) == 0x10);

    // The puppet root-locator copy: the guard copies 32 bytes from +0x130 to +0x1E20.
    struct PuppetRoot : EngineObject {
        std::uint8_t reserved000[0x130];
        std::uint8_t src[32];             // +0x130
        std::uint8_t reserved150[0x1E20 - 0x150];
        std::uint8_t dst[32];             // +0x1E20
    };
    static_assert(offsetof(PuppetRoot, src) == 0x130);
    static_assert(offsetof(PuppetRoot, dst) == 0x1E20);
} // namespace engine::types
