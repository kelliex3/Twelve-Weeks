#pragma once

#include <cstdint>

// melee_duel_stance.c: the DUEL FIGHTING STANCE between blows (v5-feel3).
// Presentation only. Log "mst:". Opt-out `t2r-duel-no-stance.txt`; opt-in currently
// `t2r-duel-stance.txt`. Transcribed native; not runtime-verified.
namespace gameplay::melee_duel_stance {

    inline constexpr float kSpeed      = 0.35f; // MST_SPEED m/s
    inline constexpr int   kSettleMs   = 120;   // MST_SETTLE_MS
    inline constexpr float kBlendIn    = 0.30f; // MST_BLEND_IN
    inline constexpr float kBlendMove  = 0.08f; // MST_BLEND_MOVE
    inline constexpr float kBlendWalk  = 0.20f; // MST_BLEND_WALK
    inline constexpr float kLoopPh     = 0.80f; // MST_LOOP_PH
    inline constexpr float kTurnDps    = 220.0f; // MST_TURN_DPS
    inline constexpr int   kHitHoldMs  = 600;   // MST_HIT_HOLD_MS

    inline const char* const kClips[] = {
        "abby-mm-melee-idle-fist", "ellie-mm-melee-idle", "ellie-mm-tense-idle-new",
        "abby-mm-tense-idle", "ellie-mm-tense-crouch-idle^melee-idle" }; // MST_CLIPS
    inline constexpr int kClipCount = sizeof kClips / sizeof kClips[0];

    struct Body {
        bool on = false; uint64_t ent = 0, sid = 0, t0 = 0, freeSince = 0, lastT = 0;
        float p[3] = {}; bool pOk = false; float spd = 0.0f; uint32_t starts = 0, loops = 0;
    };
    struct State {
        bool on = false; int picked = -1; uint64_t cfgAt = 0, sid = 0; const char* name = nullptr;
        float len = 0.0f; Body b[2]; uint64_t hitUntil = 0; float hpLast = 0.0f; uint32_t slot = 0;
    };

    void Tick();   // mst_tick
    void NoteMove(bool started);   // mst_note_move
    void Reset();

    // native seams
    uint64_t MdgClipLen(uint64_t sid); // mdg_clip_len
    uint64_t MhrAnimate(uint64_t ent, uint64_t sid, float phase, float blend); // mhr_animate
    void MhrStop(uint64_t ent, uint64_t sid, float blend); // mhr_stop
    float PsyncPhase(uint64_t ent, uint64_t sid); // psync_phase
    void MoWriteFace(uint64_t ent, float pos[3], float yaw); // mo_write MO_SRC("duel.stance_face")
    bool PadInjLeftStick(float* sx, float* sy); // padinj_left_stick
    uint64_t DcWeapon(); // dc_weapon
    bool InMeleeAttack(uint64_t me); // SID_IN_MELEE_ATTACK
    bool DuelActive(); // mdu_on
    int DuelSlot(); // g_mdu.slot
    bool PeerUnarmed(int s); // cd_dis_peer_weapon mst_unarmed
    bool PeerDowned(int s); bool PuppetDeadHere(int s); bool PsyncBusySlot(int s); // g_peer_downed/g_puppet_dead_here/psync_busy_slot
    uint64_t PuppetHandle(uint32_t s); // puppet_handle
    bool PuppetLocator(uint64_t h, float out8[8]); // puppet_locator
    bool PlayerLocator(float out8[8]); // player_locator
    float LocalHp(); bool MatchLive(); bool Downed(); // match_substate/local_hp/g_downed
    float Uc4Yaw(const float loc8[8]) noexcept; // uc4_yaw

} // namespace gameplay::melee_duel_stance
