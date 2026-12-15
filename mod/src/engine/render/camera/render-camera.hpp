#pragma once

// Native port of the ext's FINAL RENDER CAMERA capture (tools/ext/t2r-ext.c:
// InstallIntroCamHook / t2r_icam_thunk / icam_filter / rcam_capture / RcamGet, with
// CamPosDir and SfxSpatial as the two consumers).
//
// The ext detours FUN_141477750 (RVA 0x1477750), the engine call that builds each
// RenderCamera from the camera manager's blended CameraLocation. Its filter chain
// (xcam / gsh / cam2 / continuity / ...) replaces the location pointer; the final
// camera block is [0..2] = world position, [4..7] = quaternion x/y/z/w, and its
// view axis is +Z of that quaternion.
//
// This module installs a READ-ONLY observer just past the ext's 15-byte prologue
// detour (RVA 0x1477750 + 15).
// The observer never writes the camera, so ext stays the behaviour owner for the
// intro / melee / down / execution camera chain. It runs on the render thread and
// publishes a seqlock snapshot that net::audio::music_sight and engine::pcm read
// on the gameplay thread; both prefer it and keep their existing fallbacks.
//
// Opt out with t2r-no-render-camera.txt next to the exe: Get() then answers false
// and both consumers use their old camera sources. The read-only hook stays
// installed either way (it cannot change camera behaviour).
//
// DIVERGENCE that remains: the hook observes the final camera but does not drive
// camera *modification* or a track evaluator (that larger gap is in PHASE1.md §5).
// FOV is not captured here; the ext reads it separately from camera-get-fov-degrees.

#include "engine/core/math.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>

namespace engine::render_camera {

  // ---- pure core (no engine headers; unit-testable) ------------------------------

  // ext RcamGet rejects a snapshot older than 300 ms.
  inline constexpr uint64_t kMaxAgeMs = 300;

  // o = q * {0,0,1} * q^-1, the ext's QRot(q, Z) with q = {x,y,z,w}. The engine
  // camera's forward axis is +Z (xcam / intro-cam calibration in ext), matching
  // Quaternion::rotate(Vector3(0,0,1)) in sid.hpp.
  inline void ForwardFromQuaternion(const float q[4], float out[3]) noexcept
  {
    const float axis[3] = { 0.0f, 0.0f, 1.0f };
    engine::math::QRotate(q, axis, out);
  }

  // ext rcam_capture: the captured quaternion must be finite and near unit length.
  inline bool QuaternionOk(const float q[4]) noexcept
  {
    return engine::math::UnitQuat(q, 0.1f);
  }

  // A published (timestamp != 0) snapshot younger than kMaxAgeMs.
  inline bool Fresh(uint64_t nowMs, uint64_t stampMs) noexcept
  {
    return stampMs != 0 && nowMs >= stampMs && nowMs - stampMs <= kMaxAgeMs;
  }

  // ---- engine-facing API --------------------------------------------------------

  // The local player's camera manager (ext IcamManager).
  struct IcamManager {
      std::uint8_t   reserved000[0x94];
      std::int32_t   generation;      // +0x94
      std::uint8_t   reserved098[0x130 - 0x98];
      std::uintptr_t mainCamera;      // +0x130 the main view's camera destination
  };
  static_assert(offsetof(IcamManager, generation) == 0x94);
  static_assert(offsetof(IcamManager, mainCamera) == 0x130);

  // The icam slot the manager is reached through: the manager at +8.
  struct IcamSlot {
      std::uintptr_t reserved0;
      IcamManager*   manager;         // +0x08
  };
  static_assert(offsetof(IcamSlot, manager) == 0x08);

  // The local player's camera manager (ext IcamManager), or nullptr.
  IcamManager* Manager();

  // Does `dst` point at the manager's main view?
  bool IsMainView(const void* dst);

  // Install the read-only observer. Safe to call more than once; logs and returns
  // false if this exe build does not match the ext's pinned call-site signature.
  bool Install();

  // Latest final camera (position + unit forward). false when opted out, stale,
  // never captured, or captured with an invalid quaternion. Thread-safe.
  bool Get(float pos[3], float fwd[3]);

  // Clear the snapshot (level reload / test helper).
  void Reset();

} // namespace engine::render_camera
