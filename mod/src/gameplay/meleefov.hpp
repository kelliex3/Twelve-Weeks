#pragma once

#include <cstdint>

// meleefov.c: the player's field of view survives melee and our cinematic cameras.
//
// The PC FOV option is a global scale on the default 73.74 hfov; every fixed fov of
// ours (and the melee camera's own narrower settings fov) ignored it. We learn the
// user's normal gameplay fov, HOLD it while the melee camera / our melee attack / a
// melee kick runs (+0.7 s tail), and scale cinematic fixed fovs by the tangent ratio
// so a wide-FOV player keeps their view everywhere.
//
// Opt-out `t2r-no-melee-fov.txt` (hold off; cinematic scaling stays).
// Log "meleefov:". Native seams only; not runtime-verified.
namespace gameplay::meleefov {

    inline constexpr float kDefaultFov  = 73.74f; // XCAM_T2_DEFAULT_FOV (game default hfov)
    inline constexpr float kSpmFov      = 1.096f; // SPM_FOV: tan(37.5)/tan(35) = SP 70 -> 75
    inline constexpr float kMinReadFov  = 30.0f;  // a plausible engine fov
    inline constexpr float kMaxReadFov  = 120.0f;
    inline constexpr float kTailS       = 0.7f;   // melee window tail (s)

    bool On() noexcept;   // !t2r-no-melee-fov.txt

    // ext mf_tick: learn the base, hold through melee, scale cinematics, release.
    void Tick(float dt);

    // explicit-input entry (boot): `meleeActive` = a melee/paired camera runs,
    // `cinematic` = an authored camera owns the fov this frame.
    void Apply(bool meleeActive, bool cinematic, float dt);

    void Reset();

    float CurrentFov() noexcept;  // the fov we last set (0 = none)
    float Base() noexcept;        // the learnt user fov (0 = not sampled yet)
    float Ratio() noexcept;       // tan(base/2) / tan(default/2)
    bool  HoldActive() noexcept;
    float Scale(float fixedFov) noexcept;    // mf_scale: a cinematic fixed fov for this user
    float GameFov(float engineFov) noexcept; // mf_game_fov: what a cinematic blends from

    // the authored cinematic fov the caller wants scaled (0 = none)
    void SetCinematicFov(float deg) noexcept;

    // ---- native seams (engine / other camera owners) -------------------
    float CameraFov() noexcept;              // camera-get-fov-degrees (0 = unreadable)
    bool  CameraIsMelee() noexcept;          // is-current-camera-melee?
    bool  InMeleeAttack() noexcept;          // is-in-melee-attack on us
    bool  Aiming() noexcept;                 // player-is-aiming?
    bool  Live() noexcept;                  // match running
    bool  OtherOwner() noexcept;             // xcam / ctxdown / psync non-duel / downed owns the fov
    bool  MduEngaged() noexcept;             // an engaged duel (ps37 busy window)
    float SpmWeight() noexcept;             // melee_spcam framing weight
    bool  XcamOn() noexcept;                 // exec / takedown / pull-out camera
    float PcamWeight() noexcept;            // pin camera weight
    bool  Downed() noexcept;
    bool  FeelKickActive() noexcept;         // a melee camera kick runs
    float FovGlobalScale() noexcept;         // PC FOV option global scale (0 = unreadable)
    void  OverrideFov(float deg) noexcept;   // override-fov
    bool  PinFovState(int* blows) noexcept;  // pin camera engaged (+ blows); false = no pin cam
    float S44fWant() noexcept;               // victim finisher side-shot cinematic fov (0 = none)

} // namespace gameplay::meleefov
