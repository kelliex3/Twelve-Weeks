#pragma once

#include <cstdint>

// melee_duel_contact.c: DUEL CONTACT - every duel blow visibly connects, and the
// victim's reaction starts on the frame the fist / blade touches, on BOTH screens.
// Mechanics (damage, dodge windows, verdicts, hand-off times) untouched. Log "mct:".
// Opt-OUT `t2r-duel-no-contact.txt`; `t2r-duel-contact-no-yaw.txt`;
// `t2r-duel-contact-no-xfade.txt`; `t2r-duel-contact-no-own-xfade.txt`.
// Transcribed to native engine conventions; not runtime-verified.
namespace gameplay::melee_duel_contact {

    // ---- shipped tuning -------------------------------------------------------------
    inline constexpr float kImpactMs   = 35.0f; // MCT_IMPACT_MS
    inline constexpr int   kWaitMs     = 90;    // MCT_WAIT_MS
    inline constexpr float kHoldRate   = 0.12f; // MCT_HOLD_RATE
    inline constexpr float kFadeMs     = 300.0f; // MCT_FADE_MS
    inline constexpr float kStep       = 0.10f; // MCT_STEP m/frame
    inline constexpr float kYStep      = 9.0f;  // MCT_YSTEP deg/frame
    inline constexpr float kMaxPull    = 1.30f; // MCT_MAX_PULL
    inline constexpr float kHsMin      = 0.15f; // MCT_HS_MIN
    inline constexpr float kVicBlMin   = 0.08f; // MCT_VIC_BL_MIN
    inline constexpr float kReachRootM = 0.40f; // MCT_REACH_ROOT_M
    inline constexpr float kFarM       = 0.30f; // MCT_FAR_M
    inline constexpr int   kSumMs      = 30000; // MCT_SUM_MS
    inline constexpr float kPupXfade   = 0.05f; // MCT_PUP_XFADE
    inline constexpr float kLateMs     = 40.0f; // MCT_LATE_MS
    inline constexpr float kDyawCap    = 30.0f; // MCT_DYAW_CAP
    inline constexpr float kYawMax     = 75.0f; // MCT_YAW_MAX
    inline constexpr float kOwnXfade   = 0.05f; // MCT_OWN_XFADE
    inline constexpr float kWinMs      = 150.0f; // MCT_WIN_MS
    inline constexpr float kWpnLenM    = 0.70f; // MCT_WPN_LEN_M
    inline constexpr int   kPlainHitMs  = 450;   // MCT_PLAIN_HIT_MS
    inline constexpr int   kReachHoldMs = 400;   // MCT_REACH_HOLD_MS
    inline constexpr float kMelHitBlend = 0.10f; // MEL_HIT_BLEND
    inline constexpr float kMduFarM     = 0.30f; // MDU_FAR_M

    inline const char* const kHandJoints[2]  = { "l_hand_prop_attachment", "r_hand_prop_attachment" };
    inline const char* const kVicJoints[2]   = { "headb", "spined" };

    float Smooth(float u) noexcept;          // mct_smooth (smoothstep)
    bool  DuelPair() noexcept;                // mct_duel_pair (PS_CTXDOWN && nseg<=1 && mdu_move)
    float HandDist(uint64_t att, uint64_t vic, const char** jn); // mct_hand_dist
    float ReachDist(uint64_t att, uint64_t vic, uint64_t wpn, const char** jn); // mct_reach_dist

    void Tick();   // per-frame; victim screen replica timing + warp + attacker hit-confirm + metrics
    // ext g_ps.vlag / hs_rate: the pair START's hit-confirm wait (0 = none armed).
    float HitConfirmMs() noexcept;
    // ext mdu_clip_k: the clip-time scale of a duel row (1000 = no scaling).
    uint64_t MduClipKOfRow(int row) noexcept;
    float HitConfirmRate() noexcept;
    void Reset();

    // ext mct_cancel_carry44: the pair's loser-cut drops the carried warp. 1 = one was cancelled.
    int CancelCarry(uint32_t slot, const char* why);

    // native seams
    bool On();     // mct_on
    bool GxJointPos(uint64_t ent, const char* joint, float out3[3]); // gx_joint_pos
    bool MeleeClassOf(uint64_t w); uint64_t BaseWeapon(uint64_t w);     // melee_class_of/base_weapon
    void AnimateFrom(uint64_t ent, uint64_t sid, float phase, float blend); // animate_
    void SetAnimationSpeed(uint64_t sid, float speed);                       // set-animation-speed
    uint64_t PuppetHandle(uint32_t slot); uint64_t PsyncPuppet(int slot);    // puppet_handle/psync_puppet
    uint64_t SIDPlayer();
    bool MduOn(); bool MduMove(uint64_t move); // mdu_on/mdu_move
    int PsyncKind(); int PsyncNseg(); uint64_t PsyncMove(); // g_ps.kind / nseg / move

} // namespace gameplay::melee_duel_contact
