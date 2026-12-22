#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// The effect control a character or prop carries, and the object field that
// points at it. Only the fields the SP parity owner reads are modelled.

namespace engine::types {

    struct GearConfig;
    inline constexpr int kGearMax = 20;   // ext: n > 20 refused

    // The effect control's config pool: the per-index config pointers, their
    // types and the live count (ext clipfx.c: inline arrays at +0x218 / +0x2b8).
    struct EffectControl : EngineObject {
        std::uint8_t         reserved000[0x218];
        GearConfig*          configs[kGearMax]; // +0x218 (the engine swaps them)
        std::uint32_t        types[kGearMax];   // +0x2b8 (3 = worn bag)
        std::uint32_t        count;             // +0x308
    };
    static_assert(offsetof(EffectControl, configs) == 0x218);
    static_assert(offsetof(EffectControl, types) == 0x2b8);
    static_assert(offsetof(EffectControl, count) == 0x308);

    // The object prefix that holds the effect control.
    struct ObjectEffectControl : EngineObject {
        std::uint8_t   reserved000[0x1c8];
        EffectControl* ec;             // +0x1c8
    };
    static_assert(offsetof(ObjectEffectControl, ec) == 0x1c8);

} // namespace engine::types
