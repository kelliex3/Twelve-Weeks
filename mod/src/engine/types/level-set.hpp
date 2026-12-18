#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// Typed view of a script "level set" record's payload.
//
// A level-set native (e.g. `tsk-to1-jackson-market-1`) answers a DcValue record
// whose val[1] is the set object; the object points at the level array at
// +0x10. The vislog diagnostic walks that array to ask the engine which levels
// are loaded / spawned / visible.
//
// As with the other views: only the fields the mod reads are modelled, every
// field carries its engine offset, and a static_assert pins it. The pointer is
// validated with engine::ptr before use.
namespace engine::types {

    // One level entry: its display name and the string id the natives take.
    struct LevelSetEntry : EngineObject {
        const char*   name;  ///< <c>0x00</c>: level name (NUL-terminated)
        std::uint64_t sid;   ///< <c>0x08</c>: level string id
    };
    static_assert(sizeof(LevelSetEntry) == 0x10);
    static_assert(offsetof(LevelSetEntry, name) == 0x00);
    static_assert(offsetof(LevelSetEntry, sid) == 0x08);

    // The level array: a pointer-to-entries plus a 32-bit count.
    struct LevelSetList : EngineObject {
        LevelSetEntry** entries;     ///< <c>0x00</c>: entry pointer array
        std::uint32_t   count;       ///< <c>0x08</c>: entry count
        std::uint32_t   reserved0C;  ///< <c>0x0c</c>: padding
    };
    static_assert(sizeof(LevelSetList) == 0x10);
    static_assert(offsetof(LevelSetList, entries) == 0x00);
    static_assert(offsetof(LevelSetList, count) == 0x08);

    // The set object behind the DcValue record.
    struct LevelSet : EngineObject {
        std::uint8_t  reserved00[0x10];  ///< <c>0x00</c>: rest of the set
        LevelSetList* levels;            ///< <c>0x10</c>: the level array
    };
    static_assert(offsetof(LevelSet, levels) == 0x10);

} // namespace engine::types
