#pragma once

#include <cstdint>

#include "sid/sid.hpp"

// The world position of a character joint (ext t2r-ext.c `gx_joint_pos`):
// get-joint-locator on the body, then the engine's locator reader.
//
//   uint64_t body   the body entity (SID("player") or a puppet handle)
//   const char* joint  the joint name: "pelvis", "headb", "neck",
//                      "l_shoulder", "r_shoulder", "l_wrist", "r_wrist",
//                      "l_upper_leg", "r_upper_leg", ...
//   Vector3 out     world position
//
// false = the body / joint is not available (no locator, unreadable, not finite).
namespace engine::joints {

    bool Position(uint64_t body, const char* joint, Vector3& out) noexcept;

} // namespace engine::joints
