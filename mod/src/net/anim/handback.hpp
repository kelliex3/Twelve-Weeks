#pragma once

#include <cstdint>

// The puppet hand-back glide (ext paired.c psync_hb_arm / psync_hb_end /
// psync_locator_handback): after a puppet is released, its placement glides
// from where the body stood onto the net locator over a bounded window instead
// of jumping.
//
// Arm() is called by the releasing owner, Locator() from the locator write with
// the net BoundFrame; 1 = the blended locator was written by us.
namespace net::anim::handback {

    // The glide window (s) from the start offset: min + per-metre * d, <= max.
    inline constexpr float kMinS   = 0.40f;   // PS_HB_MIN
    inline constexpr float kPerM   = 0.35f;   // PS_HB_PER_M
    inline constexpr float kMaxS   = 0.90f;   // PS_HB_MAX
    inline constexpr float kSnapM  = 4.0f;    // PS_HB_SNAP_M: a larger offset is taken as is

    // `hold`: a pull-out victim's hand-back keeps the clip's end placement until
    // the net yaw is within 20 deg (cap 500 ms), then glides as usual.
    void Arm(int slot, uint64_t h, const char* why, bool hold = false) noexcept;
    bool Locator(uint64_t h, void* loc) noexcept;
    void End(int slot, const char* how) noexcept;
    void Reset() noexcept;

} // namespace net::anim::handback
