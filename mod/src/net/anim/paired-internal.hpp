#pragma once

#include "net/anim/paired.hpp"

// Shared between the paired TUs. The public surface is paired.hpp.

namespace net::anim::paired {

    extern State g_ps;

    // the chain switch blend (ext ps_take_blend40 lands here)
    inline constexpr float kHalfStartBlend = 0.35f;

    // the halves' speed / phase writers (paired.cpp)
    void SetHalfSpeed(int half, float rate) noexcept;

    // the drive's ease curve (paired-drive.cpp)
    float DriveWeight(float w) noexcept;

    // ---- paired-probe.cpp (the placement audit + the power ragdoll) ---------
    float HalfPhase(int half) noexcept;          // a half's clip phase, -1 when gone
    void  VicRootLog(double t, float ph) noexcept;
    void  PowerRagdollTick() noexcept;

} // namespace net::anim::paired
