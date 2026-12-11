#pragma once

#include <cstdint>

// melee_camcont.c v5 CAMERA CONTINUITY: no single-frame camera cut / whip during
// a duel. One continuity filter on the final render camera:
//   OUR offset     = output o * inverse(engine camera). A step of it above
//                    CCG_OUR_DEG (or CCG_OUR_RATE x dt) / CCG_OUR_M
//                    (CCG_OUR_MPS x dt) is a source switch, not motion: the step
//                    is moved into a RESIDUAL, so the displayed camera stays where
//                    it was this frame; the residual springs back to zero
//                    (critically damped, omega CCG_OMEGA, speed capped at
//                    CCG_RES_RATE / CCG_RES_MPS).
//   ENGINE camera inside a duel (mode 2 = engaged / pinned / duel pair /
//                    takedown camera, or < CCG_TAIL_MS after any of them): an
//                    engine rotation step above CCG_ENG_DEG, or an engine
//                    position step not explained by our root's motion + the
//                    engine's own orbit above CCG_ENG_M, is a residual.
//   Outside a duel: only glitch-size engine steps (CCG_GLITCH_DEG /
//                   CCG_GLITCH_M) become residuals; CCG_HOLD_FRAMES hold before
//                   the ease (an excursion that returns inside it is never seen).
// Opt-out: t2r-v5-no-cam.txt = measure only (every jump logged, nothing absorbed).
// Transcribed from tools/ext/melee_camcont.c to native engine conventions.
// Not runtime-verified here.
namespace gameplay::melee_camcont {

    // ---- shipped tuning -------------------------------------------------------------
    inline constexpr float kOurDeg   = 8.0f;   // CCG_OUR_DEG
    inline constexpr float kOurRate  = 480.0f; // CCG_OUR_RATE (deg/s)
    inline constexpr float kOurM     = 0.15f;  // CCG_OUR_M
    inline constexpr float kOurMps   = 4.0f;   // CCG_OUR_MPS (m/s)
    inline constexpr float kEngDeg   = 10.0f;  // CCG_ENG_DEG
    inline constexpr float kEngRate  = 600.0f; // CCG_ENG_RATE (deg/s)
    inline constexpr float kEngM     = 0.25f;  // CCG_ENG_M
    inline constexpr float kEngMps   = 4.0f;   // CCG_ENG_MPS (m/s)
    inline constexpr float kGlitchDeg = 35.0f; // CCG_GLITCH_DEG
    inline constexpr float kGlitchM  = 1.2f;   // CCG_GLITCH_M
    inline constexpr int   kHoldFrames = 5;    // CCG_HOLD_FRAMES
    inline constexpr float kInwardMax = 1.2f;  // CCG_INWARD_MAX
    inline constexpr float kOmega    = 9.0f;   // CCG_OMEGA (rad/s)
    inline constexpr float kResRate  = 4.36f;  // CCG_RES_RATE (rad/s)
    inline constexpr float kResMps   = 3.0f;   // CCG_RES_MPS (m/s)
    inline constexpr int   kTailMs   = 2500;   // CCG_TAIL_MS
    inline constexpr float kXcamIn   = 0.35f;  // CCG_XCAM_IN (s)
    inline constexpr float kXcamOut  = 1.0f;   // CCG_XCAM_OUT (s)
    inline constexpr float kSumMs    = 30000.0f; // CCG_SUM_MS
    inline constexpr int   kEvn      = 64;     // CCG_EVN
    inline constexpr float kS41RollMax = 0.1745f; // S41_ROLL_MAX (rad = 10 deg)
    inline constexpr float kCamSwDeg = 3.0f;   // CAM2_SW_DEG
    inline constexpr float kCamSwM   = 0.08f;  // CAM2_SW_M
    inline constexpr float kCamEngDeg = 10.0f; // CAM2_ENG_DEG

    // ---- public API -----------------------------------------------------------------
    bool Enabled();   // !t2r-v5-no-cam.txt

    // Filter one frame. `outQuat`/`outPos` is the engine's final camera this frame
    // (pos xyz + quat xyzw). Returns the residual to apply (position + rotation,
    // deg) in `resPos`/`resRot`. `dt` seconds. `inDuel` whether we are in a duel /
    // pinned / takedown camera context.
    void Filter(const float outQuat[4], const float outPos[3],
                float dt, bool inDuel, float resPos[3], float resRot[3]);

    void Reset();

} // namespace gameplay::melee_camcont
