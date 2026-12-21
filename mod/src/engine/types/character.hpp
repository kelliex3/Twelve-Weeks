#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// Binary views of the character / gear / sound objects clipfx reads. Modelled
// prefixes only: sizeof is what the mod reads, every field pinned by offsetof.
// Validate every pointer before dereferencing.
namespace engine::types {

    // One worn-gear config (a name per gender + priority).
    struct GearConfig : EngineObject {
        std::uint8_t reserved00[0x1a];
        std::int16_t priority;      // +0x1a
        std::uint8_t reserved1C[0x30 - 0x1c];
        const char*  nameUpper;     // +0x30
        const char*  nameLower;     // +0x38
    };
    static_assert(offsetof(GearConfig, priority) == 0x1a);
    static_assert(offsetof(GearConfig, nameUpper) == 0x30);
    static_assert(offsetof(GearConfig, nameLower) == 0x38);

    inline constexpr std::uint32_t kGearMax = 20;

    // The worn-gear set: configs + their kinds, and a count.
    struct GearSet : EngineObject {
        std::uint8_t      reserved000[0x218];
        const GearConfig* configs[kGearMax];   // +0x218
        std::uint32_t     kinds[kGearMax];     // +0x2b8
        std::uint32_t     count;               // +0x308
    };
    static_assert(offsetof(GearSet, configs) == 0x218);
    static_assert(offsetof(GearSet, kinds) == 0x2b8);
    static_assert(offsetof(GearSet, count) == 0x308);


    // The character object fields clipfx reads. Standalone: the interesting
    // fields straddle the Process prefix, so no composition.
    struct CharacterView : EngineObject {
        std::uint8_t  reserved000[0xc0];
        std::uint64_t ownerEntity;    // +0x0c0
        std::uint8_t  reserved0C8[0x1c8 - 0xc8];
        GearSet*      gear;           // +0x1c8
    };
    static_assert(offsetof(CharacterView, ownerEntity) == 0xc0);
    static_assert(offsetof(CharacterView, gear) == 0x1c8);

    // A live sound process (the fields the sidearm check reports).
    union SfxParamFlags {
        std::uint64_t raw;
        struct Bits {
            std::uint64_t started : 1;   // bit 0
            std::uint64_t rest    : 63;
        } bits;
    };
    static_assert(sizeof(SfxParamFlags) == 8);

    struct SfxParams : EngineObject {
        std::uint8_t  reserved000[0x94];
        std::uint32_t id;             // +0x094
        std::uint8_t  reserved098[0x100 - 0x98];
        float         position[3];    // +0x100
        std::uint8_t  reserved10C[0x170 - 0x10c];
        float         gain;           // +0x170
        std::uint8_t  reserved174[0x180 - 0x174];
        SfxParamFlags flags;          // +0x180  bit 0 = started
        std::uint8_t  reserved188[0x1c0 - 0x188];
        std::uint32_t mode;           // +0x1c0
        std::uint8_t  reserved1C4[0x1d0 - 0x1c4];
        std::uint32_t voice;          // +0x1d0
    };
    static_assert(sizeof(SfxParams) == 0x1d8);   // 0x1d4 modelled + ABI padding to 8
    static_assert(offsetof(SfxParams, id) == 0x94);
    static_assert(offsetof(SfxParams, position) == 0x100);
    static_assert(offsetof(SfxParams, gain) == 0x170);
    static_assert(offsetof(SfxParams, flags) == 0x180);
    static_assert(offsetof(SfxParams, mode) == 0x1c0);
    static_assert(offsetof(SfxParams, voice) == 0x1d0);

    // A sound-bank SFX entry (0x28 bytes): the flags that select the offset
    // table, the group, the type and the grain offset.
    union SfxFlags {
        std::uint32_t raw;
        struct {
            std::uint32_t reserved0 : 6;
            std::uint32_t table64   : 1;   // bit6 (0x40)
            std::uint32_t reserved7 : 2;
            std::uint32_t table1    : 1;   // bit9 (0x200)
            std::uint32_t rest      : 22;
        };
    };
    struct SfxRecord : EngineObject {
        std::uint8_t  reserved00[4];
        SfxFlags      flags;      // +0x04
        std::uint8_t  reserved08[0x0f - 0x08];
        std::uint8_t  group;      // +0x0f
        std::uint8_t  reserved10[0x12 - 0x10];
        std::int16_t  type;       // +0x12
        std::uint8_t  reserved14[0x20 - 0x14];
        std::uint64_t offset;     // +0x20
    };
    static_assert(offsetof(SfxRecord, flags) == 0x04);
    static_assert(offsetof(SfxRecord, group) == 0x0f);
    static_assert(offsetof(SfxRecord, type) == 0x12);
    static_assert(offsetof(SfxRecord, offset) == 0x20);
    static_assert(sizeof(SfxRecord) == 0x28);

    // A grain record's type byte: 7 bits of type and one flag.
    union GrainTypeBits {
        std::uint8_t raw;
        struct { std::uint8_t type : 7; std::uint8_t flag : 1; };
    };
    // The grain the SFX record offsets to.
    struct GrainRecord : EngineObject {
        std::uint8_t  reserved000[3];
        GrainTypeBits typeByte;      // +0x03
    };
    static_assert(offsetof(GrainRecord, typeByte) == 0x03);

} // namespace engine::types
