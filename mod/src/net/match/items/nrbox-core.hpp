#pragma once

#include "engine/core/math.hpp"

#include <cmath>
#include <cstdint>

// Pure core of tools/ext/nrbox.c + nrbox_slots.h.
namespace net::match::nrbox::core {

    inline constexpr int kNrbMax = 16;
    inline constexpr const char* kCrateActor = "rl-cache-crate-military";
    inline constexpr const char* kSkelActor = "rl-cache-crate-skel";
    inline constexpr const char* kStockChest = "pickup-chest";
    inline constexpr const char* kBlockActor = "invisible-block-050x150x100";
    inline constexpr uint64_t kAllocBoundFrame = 0x871ec52cc86b7427ULL;
    inline constexpr float kOpenMs = 500.0f, kCloseMs = 530.0f;    // 15 / 16 frames
    inline constexpr uint64_t kRevealMs = 120, kInsertMs = 370, kHapticMs = 120, kAnimMs = 2500;
    inline constexpr float kBxFLevel = 2.0f, kBxFBack = 1.85f;
    inline constexpr float kOtLevel = 2.0f;                        // see overtime
    inline constexpr int kSlots = 12;

    // NRB_LOC crate-local lining.
    inline constexpr float kLoc[kSlots][3] = {
        { -0.0839f, 0.3800f, -0.0816f }, { -0.3815f, 0.3800f, -0.1159f },
        {  0.0182f, 0.3800f, -0.0607f }, {  0.4360f, 0.3800f, -0.0766f },
        { -0.4500f, 0.4000f,  0.1200f }, { -0.4046f, 0.4000f,  0.1149f },
        {  0.2342f, 0.4000f, -0.0597f }, { -0.2257f, 0.4000f, -0.1041f },
        { -0.4500f, 0.3790f, -0.1200f }, {  0.5242f, 0.3874f, -0.0242f },
        {  0.1500f, 0.4000f, -0.1200f }, {  0.4500f, 0.4000f, -0.1200f },
    };
    inline constexpr float kLq[kSlots][4] = {
        { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 },
        { 0.442575f, 0.576775f, 0.417992f, 0.544738f },
        { 0.507958f, 0.507958f, 0.491914f, 0.491913f },
        { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 },
        { 0, -0.423606f, 0, 0.905847f },
        { 0, 0, 0, 1 }, { 0, 0, 0, 1 },
    };
    // 0 item, 1 melee, 2 spare.
    inline constexpr unsigned char kRole[kSlots] = { 0, 0, 0, 0, 2, 1, 0, 0, 2, 2, 0, 0 };
    inline constexpr float kKq[5][4] = {
        { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, { 0, 0, 0, 1 },
    };

    // quaternion multiply a*b.
    inline void QMul(const float a[4], const float b[4], float o[4]) noexcept
    {
        ::engine::math::QMul(a, b, o);
    }

    // v' = v + 2w(u x v) + 2u x (u x v).
    inline void RotV(const float q[4], const float v[3], float out[3]) noexcept
    {
        ::engine::math::QRotate(q, v, out);
    }

    // B13_K -> NRB_KQ index (ammo,ingredient,throwable,health,melee).
    [[nodiscard]] inline int SlotKind(int k) noexcept
    {
        return k == 0 ? 1 : k == 1 ? 0 : k == 2 ? 3 : k == 3 ? 4 : k == 4 ? 2 : -1;
    }

    // floor state: 0 same, 1 above, 2 below, hysteresis.
    [[nodiscard]] inline int FloorState(float dy, int prev) noexcept
    {
        if (std::isnan(dy)) return 0;
        const float ady = ::engine::math::Abs(dy);
        const bool off = prev ? ady >= kBxFBack : ady > kBxFLevel;
        return off ? (dy > 0 ? 1 : 2) : 0;
    }

} // namespace net::match::nrbox::core
