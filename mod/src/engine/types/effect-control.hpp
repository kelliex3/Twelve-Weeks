#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// The effect control a character or prop carries, and the object field that
// points at it. Only the fields the SP parity owner reads are modelled.

namespace engine::types {

    // The effect control's config pool: the slot table, the per-slot types and
    // the live count.
    struct EffectControl : EngineObject {
        std::uint8_t         reserved000[0x218];
        std::uint8_t**       slots;     // +0x218
        std::uint8_t         reserved220[0x2b8 - 0x220];
        const std::uint32_t* types;     // +0x2b8
        std::uint8_t         reserved2c0[0x308 - 0x2c0];
        std::uint32_t        count;     // +0x308
    };
    static_assert(offsetof(EffectControl, slots) == 0x218);
    static_assert(offsetof(EffectControl, types) == 0x2b8);
    static_assert(offsetof(EffectControl, count) == 0x308);

    // The object prefix that holds the effect control.
    struct ObjectEffectControl : EngineObject {
        std::uint8_t   reserved000[0x1c8];
        EffectControl* ec;             // +0x1c8
    };
    static_assert(offsetof(ObjectEffectControl, ec) == 0x1c8);

} // namespace engine::types
