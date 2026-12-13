#pragma once

#include "sid/sid.hpp"

#include <cstdint>

// The faithful psync locator math (tools/ext/paired.c): locator compose /
// inverse / ap packing / yaw, and the native root-channel reads behind
// psync_pair_end. Split from anim-prims.hpp; pure math where possible.
namespace engine::anim {

    bool PsLocOk(const float l[8]) noexcept;
    void PsCompose(const float a[8], const float b[8], float out[8]) noexcept;   // ps_compose
    void PsInverse(const float a[8], float out[8]) noexcept;                     // ps_inverse
    // ap7 (pos xyz + quat xyzw) -> 8-float locator (pos xyzw + quat xyzw).
    void ApToLoc8(const float ap7[7], float out[8]) noexcept;                     // ps_ap8
    // Heading of a locator, degrees.
    float YawDeg(const float loc8[8]) noexcept;                                    // uc4_yaw
    // Wrap an angle to (-180, 180]; 0 for NaN / absurd input.
    float WrapDeg(float deg) noexcept;                                            // uc4_wrap

    // `psync_expected` native root-channel read: `sid` clip, `phase`, identity ap.
    bool PsyncExpected(uint64_t ent, uint64_t sid, float phase, float out[8]) noexcept;
    // `psync_offset`: half `sid` align at phase 0 for identity ap.
    bool PsyncOffset(uint64_t ent, uint64_t sid, float out[8]) noexcept;

    // Native seam for ext `psync_pair_end`: evaluate the authored paired root
    // path of `att` + `vic` at phase `ph` (0..1) with ap `ap7`, writing
    // `out[2][8]`. `gun` is accepted for call-site parity but unused, exactly
    // as in the ext (its body never reads it; it is reserved for the
    // gun-execution timeline). Returns a bitmask: bit 0 = attacker endpoint
    // filled, bit 1 = victim. 0 = the engine cannot evaluate root motion in
    // this checkout (pair shift then falls back to the plain gate); callers
    // must NOT fabricate endpoints.
    int PairEnd(const float ap7[7], StringId64 att, StringId64 vic, float ph,
                int gun, float out[2][8]);

} // namespace engine::anim
