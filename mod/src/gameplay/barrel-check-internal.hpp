#pragma once

#include "barrel-check.hpp"
#include "sid/sid.hpp"

// Shared between the barrel-check TUs. The public surface is barrel-check.hpp;
// this is the private seam.

namespace gameplay::barrelcheck::detail {

    // barrel-check-barrel.cpp: the per-frame work.
    void BarrelTick();

    // barrel-check-reticle.cpp: the reticle override the barrel tick drives.
    void ClearReticleOverride();
    void UpdateReticleBlend(float dt, bool wantOverride, const Vector2& target);
    void UpdateReticleGrey(bool wantGrey);
    void EnsureReticleHook();
    void EnsureReticleNodeHooks();
    bool ReticleHookInstalled();

} // namespace gameplay::barrelcheck::detail
