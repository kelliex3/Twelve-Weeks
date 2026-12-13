#pragma once

#include <cstdint>

// A packed 32-bit colour in the engine's `_rgba` layout (sid.hpp): red in the
// low byte, then green, blue, alpha. The union is the Unreal-style view of the
// word, so callers name `c.a` instead of shifting.
//
// Little-endian (Windows x64): the channel order follows the byte order.
namespace engine::types {

    union Color32 {
        std::uint32_t rgba;
        struct {
            std::uint8_t r, g, b, a;
        };

        static constexpr Color32 From(std::uint32_t v) noexcept
        {
            Color32 c;
            c.rgba = v;
            return c;
        }

        // The same colour with another alpha byte.
        constexpr Color32 WithAlpha(std::uint8_t alpha) const noexcept
        {
            Color32 c = *this;
            c.a = alpha;
            return c;
        }
    };
    static_assert(sizeof(Color32) == 4);

} // namespace engine::types
