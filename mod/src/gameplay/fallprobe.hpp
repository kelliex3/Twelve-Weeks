#pragma once

#include <cstdint>

// fallprobe.c: the lethal-fall decision. The core of it is the FALL FIX - the
// engine's predicted-drop kill thresholds are repointed at our own values
// (stock 6.0 m / -10 m/s / G ~5.9 m -> 8.0 m / -14 m/s / 8.0 m, matching the
// hard-landing tier). The probe logging runs through the hook layer's mid hooks:
// the die-probe entry, the fall controller's ground probe, the
// fall-to-ground-die probe and the control-update timer, plus the health vtable
// wrapper. Only the landing record chooser is unreadable (all its inputs are
// xmm floats, which a mid hook's GP context does not carry).
//
// Switches: t2r-no-fall-fix.txt (all off), t2r-no-fall-sites.txt (the G readers),
// t2r-no-fall-g.txt (the per-frame G set).
namespace gameplay::fallprobe {

    inline constexpr float kFallDieMin   = 8.0f;   // FALL_DIE_MIN
    inline constexpr float kFallLethalM  = 8.0f;   // FALL_LETHAL_M
    inline constexpr float kFallDieSpeed = 14.0f;  // FALL_DIE_SPEED (the hard-landing tier)

    // Install the fall-fix patch set (idempotent; called once from boot).
    void Install();
    // Per frame: the game rewrites G, so re-set it while it is the stock value.
    void Tick();
    void Reset();

} // namespace gameplay::fallprobe
