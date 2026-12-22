#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// The spawn-info record the cull logger taps (the sound spawn path).
namespace engine::types {

    struct SpawnInfo : EngineObject {
        char          name[0x80]; // +0x00 the spawn / process name text
        std::uint64_t soundSid;   // +0x80 the sound id being spawned
    };
    static_assert(offsetof(SpawnInfo, name) == 0x00);
    static_assert(offsetof(SpawnInfo, soundSid) == 0x80);
    static_assert(sizeof(SpawnInfo) == 0x88);

    // The spawn-player argument MEMORY::ALLOC_SPAWN_PLAYER builds: 0x1b8
    // bytes of engine defaults with two spawn-point ids the caller fills in.
    // Only those two fields are understood; the rest stays opaque defaults.
    struct SpawnPlayerParams : EngineObject {
        std::uint64_t reserved000;
        StringId64    spawnPoint;   // +0x08 the player spawn point
        std::uint8_t  reserved010[0x40 - 0x10];
        StringId64    cameraSpawn;  // +0x40 the camera spawn point
        std::uint8_t  reserved048[0x1b8 - 0x48];
    };
    static_assert(offsetof(SpawnPlayerParams, spawnPoint) == 0x08);
    static_assert(offsetof(SpawnPlayerParams, cameraSpawn) == 0x40);
    static_assert(sizeof(SpawnPlayerParams) == 0x1b8);

    // The VOIP spawn info block: the range / height fields it carries.
    // The sfx-info fields voice.c names: level at +0x00, the near falloff
    // distance at +0x44, the range at +0x4c and the exponent at +0x54 (the
    // height the spawn wrapper raises is +0x50).
    struct VspInfo : EngineObject {
        float        level;          // +0x00
        std::uint8_t reserved04[0x40 - 0x04];
        float        field40;        // +0x40 (40 on a vox line)
        float        nearRange;      // +0x44
        std::uint8_t reserved48[0x4c - 0x48];
        float        r0;             // +0x4c  the sound range
        float        h0;             // +0x50  the height
        float        exponent;       // +0x54
        std::uint8_t reserved058[0x100 - 0x58];
    };
    static_assert(offsetof(VspInfo, level) == 0x00);
    static_assert(offsetof(VspInfo, field40) == 0x40);
    static_assert(offsetof(VspInfo, nearRange) == 0x44);
    static_assert(offsetof(VspInfo, r0) == 0x4c);
    static_assert(offsetof(VspInfo, h0) == 0x50);
    static_assert(offsetof(VspInfo, exponent) == 0x54);

    // The spawn argument that points at it.
    struct VspSpawnArg : EngineObject {
        std::uint8_t  reserved000[0xf8];
        void*         tapId;         // +0xf8 the cull-tap identity
        std::uint8_t  reserved100[0x178 - 0x100];
        std::uint64_t sid;           // +0x178
        std::uint8_t  reserved180[0x190 - 0x180];
        VspInfo*      info;          // +0x190
    };
    static_assert(offsetof(VspSpawnArg, tapId) == 0xf8);
    static_assert(offsetof(VspSpawnArg, sid) == 0x178);
    static_assert(offsetof(VspSpawnArg, info) == 0x190);

} // namespace engine::types
