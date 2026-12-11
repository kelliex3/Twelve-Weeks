#pragma once

#include <cstddef>
#include <cstdint>

// Binary views of the character / gear / sound objects clipfx reads. Modelled
// prefixes only: sizeof is what the mod reads, every field pinned by offsetof.
// Validate every pointer before dereferencing.
namespace engine::types {

    // One worn-gear config (a name per gender + priority).
    struct GearConfig {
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
    struct GearSet {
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
    struct CharacterView {
        std::uint8_t  reserved000[0xc0];
        std::uint64_t ownerEntity;    // +0x0c0
        std::uint8_t  reserved0C8[0x1c8 - 0xc8];
        GearSet*      gear;           // +0x1c8
    };
    static_assert(offsetof(CharacterView, ownerEntity) == 0xc0);
    static_assert(offsetof(CharacterView, gear) == 0x1c8);

    // A live sound process (the fields the sidearm check reports).
    struct SfxParams {
        std::uint8_t  reserved000[0x94];
        std::uint32_t id;             // +0x094
        std::uint8_t  reserved098[0x100 - 0x98];
        float         position[3];    // +0x100
        std::uint8_t  reserved10C[0x170 - 0x10c];
        float         gain;           // +0x170
        std::uint8_t  reserved174[0x180 - 0x174];
        std::uint64_t flags;          // +0x180  bit 0 = started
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

} // namespace engine::types
