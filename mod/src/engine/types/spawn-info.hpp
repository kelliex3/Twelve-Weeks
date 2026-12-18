#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// The spawn-info record the cull logger taps (the sound spawn path).
namespace engine::types {

    struct SpawnInfo : EngineObject {
        std::uint8_t  reserved000[0x80];
        std::uint64_t soundSid;   // +0x80 the sound id being spawned
    };
    static_assert(offsetof(SpawnInfo, soundSid) == 0x80);

    // The VOIP spawn info block: the range / height fields it carries.
    struct VspInfo : EngineObject {
        std::uint8_t reserved000[0x4c];
        float        r0;             // +0x4c
        float        h0;             // +0x50
        std::uint8_t reserved054[0x100 - 0x54];
    };
    static_assert(offsetof(VspInfo, r0) == 0x4c);
    static_assert(offsetof(VspInfo, h0) == 0x50);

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
