#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// The engine's LevelDefCollection: one fixed-capacity open-addressing hash
// table holding every package / level / character-part definition. A Part I
// map's converted actor paks can overflow it ("Out of space in LevelDefCollection!").
//
// These are views, not full objects: each struct models exactly the byte range
// the mod reads or writes, every field carries its engine offset, and a
// static_assert pins it. The collection is reached through the global in
// engine/core/exec/addresses.hpp (kLevelDefCollection).
namespace engine::types {

    // One table slot (0x18 bytes). `hash` is the empty sentinel for a free slot.
    struct LevelDefEntry : EngineObject {
        std::uint64_t hash;  ///< <c>0x00</c>: slot hash (0xfffffffffffffffe = empty)
        std::uint64_t key;   ///< <c>0x08</c>: lookup key
        std::uint64_t def;   ///< <c>0x10</c>: pointer to the definition object
    };
    static_assert(sizeof(LevelDefEntry) == 0x18);
    static_assert(offsetof(LevelDefEntry, key) == 0x08);
    static_assert(offsetof(LevelDefEntry, def) == 0x10);

    // The table header. The mod rebuilds the table by filling these fields
    // exactly as the engine's own init does, so they are named rather than
    // addressed as base + 0xNN.
    struct LevelDefTable : EngineObject {
        LevelDefEntry* entries;       ///< <c>0x00</c>: slot array
        LevelDefEntry* entriesEnd;    ///< <c>0x08</c>: entries + capacity (zeroed tail)
        std::uint64_t  size;          ///< <c>0x10</c>: 64-bit capacity view (init writes capacity)
        std::uint64_t  bucketCount;   ///< <c>0x18</c>: capacity rounded up to a 64-bucket word
        std::uint32_t  bitmapWords;   ///< <c>0x20</c>: occupancy bitmap words
        std::uint32_t  reserved24;    ///< <c>0x24</c>: padding
        std::uint32_t  capacity;      ///< <c>0x28</c>: 32-bit capacity view
        std::uint32_t  count;         ///< <c>0x2c</c>: live entries
    };
    static_assert(sizeof(LevelDefTable) == 0x30);
    static_assert(offsetof(LevelDefTable, entriesEnd) == 0x08);
    static_assert(offsetof(LevelDefTable, size) == 0x10);
    static_assert(offsetof(LevelDefTable, bucketCount) == 0x18);
    static_assert(offsetof(LevelDefTable, bitmapWords) == 0x20);
    static_assert(offsetof(LevelDefTable, capacity) == 0x28);
    static_assert(offsetof(LevelDefTable, count) == 0x2c);

    // The table sits this far into the collection object.
    inline constexpr std::size_t kLevelDefTableOffset = 0x5dd8;

    struct LevelDefCollection : EngineObject {
        std::uint8_t   reserved[kLevelDefTableOffset];  ///< <c>0x00</c>: rest of the collection
        LevelDefTable  table;                           ///< <c>0x5dd8</c>: the hash table header
    };
    static_assert(offsetof(LevelDefCollection, table) == kLevelDefTableOffset);

    // ---- the runtime Level / Package processes (loader/boot.cpp) -----------------------
    // Both ARE Process objects (inherited at +0). The level's background pointer at
    // +0x130 sits inside the Process prefix, so it is read / written through the
    // accessor; the +0x275 flag and the package's +0x9B0 level are past the prefix.
    struct LevelProcess : Process {
        std::uintptr_t Background() const noexcept
        {
            return *reinterpret_cast<const std::uintptr_t*>(
                reinterpret_cast<const std::uint8_t*>(this) + 0x130);
        }
        void SetBackground(std::uintptr_t bg) noexcept
        {
            *reinterpret_cast<std::uintptr_t*>(
                reinterpret_cast<std::uint8_t*>(this) + 0x130) = bg;
        }
        std::uint8_t reserved1B8[0x275 - 0x1b8];
        std::uint8_t flag275;             // +0x275
    };
    static_assert(offsetof(LevelProcess, flag275) == 0x275);

    struct PackageProcess : Process {
        std::uint8_t  reserved1B8[0x9B0 - 0x1b8];
        std::uintptr_t level;              // +0x9B0
    };
    static_assert(offsetof(PackageProcess, level) == 0x9B0);

} // namespace engine::types
