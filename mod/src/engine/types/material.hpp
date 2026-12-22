#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// Typed views of the material-patch queue and its parameter ring, modelled
// from net/game/net-patches.cpp (the AddMaterialToQueue crash fix). Each field
// is pinned by offsetof; validate pointers with engine::ptr::Readable().
namespace engine::types {

    // The global material-patch queue count (addresses::kPatchMatPatchCount).
    struct MaterialPatchQueue : EngineObject {
        std::uint32_t count;          // +0x0
    };
    static_assert(sizeof(MaterialPatchQueue) == 4);

    struct MaterialDefEntry;   // defined below; the ring node points at it

    // One node of a material definition's parameter ring.
    struct MaterialRingNode : EngineObject {
        MaterialRingNode* next;       // +0x0
        std::uint8_t      reserved08[0x10 - 0x08];
        MaterialDefEntry*    defEntry;    // +0x10
        std::uint8_t      reserved18[0x20 - 0x18];
        std::uint32_t     paramCount;  // +0x20
    };
    static_assert(offsetof(MaterialRingNode, next) == 0x0);
    static_assert(offsetof(MaterialRingNode, defEntry) == 0x10);
    static_assert(offsetof(MaterialRingNode, paramCount) == 0x20);

    // The material definition entry whose ring head the guard walks.
    struct MaterialDefEntry : EngineObject {
        std::uint8_t      reserved00[0x38];
        MaterialRingNode* ring;       // +0x38
    };
    static_assert(offsetof(MaterialDefEntry, ring) == 0x38);

} // namespace engine::types
