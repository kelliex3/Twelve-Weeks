#pragma once

#include <cstdint>

// The engine's BoundFrame (0x50 bytes): the ap reference an animate_ or a
// channel-locator call takes. magic is 0x7fcccccc; binding 0 means world space
// (the parent locator is identity and `local` is the world transform).
namespace engine::types {

    inline constexpr std::uint32_t kBoundFrameMagic = 0x7fccccccu;

    struct alignas(16) BoundFrame {
        std::uint32_t magic[2];   // 0x7fcccccc
        std::uint64_t binding;   // 0 = unbound world
        float         parent[8];
        float         local[8];
    };
    static_assert(sizeof(BoundFrame) == 0x50);

    // An unbound world frame with `local`, parent identity.
    inline void BfMakeUnbound(BoundFrame& bf, const float local[8]) noexcept
    {
        bf.magic[0] = bf.magic[1] = kBoundFrameMagic;
        bf.binding = 0;
        for (int i = 0; i < 8; ++i)
            bf.parent[i] = 0.0f;
        bf.parent[7] = 1.0f;
        for (int i = 0; i < 8; ++i)
            bf.local[i] = local[i];
    }

} // namespace engine::types
