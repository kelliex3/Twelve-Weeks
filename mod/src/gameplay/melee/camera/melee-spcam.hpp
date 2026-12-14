#pragma once

#include "sid/sid.hpp"

#include <cstdint>

// melee_spcam.c: SP's melee camera framing on the free-swing melee camera.
//
// SP, measured: the lens sits in the LINE frame (player -> partner): ~1.26 m
// from our root, ~43 deg off straight-behind on the shoulder side the camera
// was already on, 1.69 m up while our melee move runs (1.55 m otherwise). The
// look-at aims 58 % of the way from us to the partner. While the framing weight
// is up the fov widens (meleefov.c, x1.096) and every contact adds a positional
// hit shake (13 Hz, 0.35 s). The same rules run on both screens.
//
// This is the ps25 core of the ext (the pin / takedown / xcam / victim-finisher
// blocks of melee_spcam.c belong to cameras this checkout does not have; they
// stay with their owners). Opt-out t2r-no-sp-melee-cam.txt. Log "spcam:".
// Native seams only; not runtime-verified.
namespace gameplay::melee_spcam {

    inline constexpr float kCamMargin   = 0.20f;   // SPM_CAM_MARGIN: off the first surface
    inline constexpr float kAzimuthRad  = 0.7505f; // SPM25_AZ: 43 deg off straight-behind
    inline constexpr float kSideDeadM   = 0.15f;   // SPM25_SIDE_DEAD
    inline constexpr float kDistM       = 1.26f;   // SPM25_DIST: lens from our root
    inline constexpr float kAim         = 0.58f;   // SPM25_AIM
    inline constexpr float kUpMoveM     = 1.69f;   // SPM25_UP_MOVE
    inline constexpr float kUpIdleM     = 1.55f;   // SPM25_UP_IDLE
    inline constexpr float kUpTauIn     = 0.40f;   // SPM25_UP_TAU_IN
    inline constexpr float kUpTauOut    = 0.20f;   // SPM25_UP_TAU_OUT
    inline constexpr uint64_t kActMs    = 450;     // SPM25_ACT_MS
    inline constexpr uint64_t kFollowMs = 1200;    // SPM25_ACT_FOLLOW_MS
    inline constexpr float kShakeHz     = 13.0f;
    inline constexpr float kShakeS      = 0.35f;
    inline constexpr float kShakePeak   = 0.045f;  // x class, capped
    inline constexpr float kShakeCap    = 0.085f;

    bool On() noexcept;        // off under t2r-no-sp-melee-cam.txt

    // Frame `att` and `vic` on the free-swing melee camera each frame. The partner
    // is whichever of the two is not us; the lens stays on OUR side.
    void Apply(uint64_t att, uint64_t vic, float dt);
    void Reset();

    // current target camera yaw/pitch (degrees) for the render seam
    // The framing target (yaw, pitch) in the HUD frame.
    Vector2 Target() noexcept;

    // A contact (mfk_add): positional hit shake at `amp` (fist .8 / weapon 1.1 /
    // victim 1.87, capped). Only inside the framing.
    void NoteHit(float amp) noexcept;
    // The generic positional shake (ext gsh_add): amp, duration s, frequency Hz.
    void NoteShake(float amp, float dur, float hz) noexcept;
    // Our own melee move ran this frame (bridges contact -> next combo swing).
    void NoteMeleeActivity() noexcept;
    bool Active() noexcept;            // framing weight > 0
    uint64_t EventMs() noexcept;        // last activity (move or blow) in ms

    // ---- native seams (engine / camera) --------------------------------
    bool GetTransform(uint64_t ent, float outPos[3]) noexcept;   // LOCATOR transform
    void SetLookAt(float yaw, float pitch, float dist) noexcept; // camera look-at

    // v5 source weights for camcont (ext g_spm.w / g_spm.yw / g_spm.bmax):
    // the framing / look-at weights ease toward the active state, and Bmax is the
    // clear length from our head toward the lens (the last answered ray).
    float Weight() noexcept;
    float LookWeight() noexcept;
    float Bmax() noexcept;

} // namespace gameplay::melee_spcam
