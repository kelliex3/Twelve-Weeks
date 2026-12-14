#pragma once

#include <cstdint>

// melee_beat.c: the melee BEAT QUEUE - a duel arbitrated by its OWNER, client to
// client. One owner (the lower slot on simultaneous engage); the other duelist
// unicasts its stamped intents to the owner; the owner resolves every exchange and
// broadcasts RESULT; every client then plays the resolved outcome at PLAY_AT through
// the existing -hit / miss / parry paths. Wire: MSG_MEX 0x9C (duel family 5, ops
// BQO_*). Opt-out: t2r-melee-beat-off.txt (OFF by default; file enables).
// Transcribed from tools/ext/melee_beat.c to native engine conventions.
// Not runtime-verified here.
namespace gameplay::melee_beat {

    // ---- shipped tuning -------------------------------------------------------------
    inline constexpr int      kBeatMs   = 700;   // BQ_BEAT_MS
    inline constexpr int      kLockMs   = 120;   // BQ_LOCK_MS
    inline constexpr int      kDodgeWin = 450;   // BQ_DODGE_WIN
    inline constexpr int      kPerfect  = 250;   // BQ_PERFECT
    inline constexpr int      kParryWin = 300;   // BQ_PARRY_WIN
    inline constexpr int      kClashMs  = 120;   // BQ_CLASH_MS
    inline constexpr int      kFbMs     = 5000;  // BQ_FB_MS
    inline constexpr int32_t  kNone     = 0x7fffffff; // BQ_NONE
    inline constexpr int      kQN       = 8;     // BQ_QN
    inline constexpr int      kCN       = 16;    // BQ_CN
    inline constexpr int      kMaxPeers = 8;     // ext T2R_MAX_PEERS
    inline constexpr int      kMargin   = 15;    // BQ_MARGIN
    inline constexpr int      kMinWait  = 25;    // BQ_MIN_WAIT

    // MSG_MEX ops for the duel family (family byte 5).
    inline constexpr uint8_t  kBqMexFamily = 5;
    inline constexpr int      kBqoIntent  = 15;  // BQO_INTENT
    inline constexpr int      kBqoResult  = 16;  // BQO_RESULT
    inline constexpr int      kBqoCap     = 17;  // BQO_CAP

    enum Kind : int { kAttack = 1, kDodge = 2, kWithdraw = 3 };   // BQK_*
    enum Outcome : int { kHit = 1, kDodged, kParry, kClash, kTrade }; // BQR_*
    enum Ruling : int { kNoneR = 0, kHitR = 1, kDodgedR = 2, kBeatenR = 3, kPairR = 5 }; // BQC_*

    const char* OutcomeName(int o) noexcept;   // BQR_NAME

    int BeatOf(int32_t st) noexcept;           // bq_beat_of
    int Clampi(int v, int lo, int hi) noexcept; // bq_clampi

    // ---- duel record lifecycle ------------------------------------------------------
    // The first engage of two players creates the record; every later one keeps it.
    // `owner_self` = our swing formed this engage. `uid` = engage uid.
    void NoteEngage(int s, bool ownerSelf, uint16_t uid, uint64_t now); // bq_note_engage
    // ENGAGE (op 1) / SWING (op 2) from the partner carry its flags.
    void RecvEngage(uint32_t slot, int flags, uint16_t uid, uint64_t now, int op); // bq_recv_engage

    // ---- our own presses ------------------------------------------------------------
    // melee_duel.c mdu_swing_note: our plain duel swing started (contact in tce ms).
    void PressAttack(int row, int step, int tce, uint64_t now); // bq_press_attack
    // melee_dodge.c mdg_start: our dodge press (the dodge clip already plays).
    void PressDodge(uint32_t slot, uint64_t now);               // bq_press_dodge

    // ---- every frame ----------------------------------------------------------------
    void Tick(uint64_t now);                       // bq_tick
    // melee_duel.c mdu_tick: 1 = keep holding our contact (RESULT/PLAY_AT not here yet)
    bool Hold(uint64_t now) noexcept;              // bq_hold
    // mdu_contact: the ruling on this swing (0 = none: old rules), consumed
    int TakeRuling();                              // bq_take_ruling

    // paired.c psync_start: the pair starts at PLAY_AT on the victim (shared-clock shift)
    int ShiftNow(int vic_slot);                    // bq_shift_now
    bool HitForced(uint32_t slot);                 // bq_hit_forced
    bool NotImmune(uint32_t slot);                 // bq_not_immune

    // ---- MSG_MEX receive (ops 15..17, dispatched by t2r-ext.c / net layer) -----------
    void Recv(uint32_t slot, const uint8_t* buf, uint64_t len); // bq_recv

    void RecEnd(const char* why);                  // bq_rec_end
    void Reset();                                  // clear the whole record

    // ---- seamless queries (wired to gameplay::melee_duel / net::anim::psync) -------
    bool DuelActive() noexcept;                  // g_mdu.on && g_mdu.slot >= 0
    int  DuelPartnerSlot() noexcept;             // g_mdu.slot
    uint64_t DuelSwingT0() noexcept;             // g_mdu.sw_t0
    bool DuelSwingOn() noexcept;                 // g_mdu.sw_on
    uint64_t DuelSwingMove() noexcept;           // g_mdu.sw_move
    int  DuelRowCount() noexcept;                // MDU_MOVES_N
    bool InPair() noexcept;                      // mdu_in_pair()
    int  PsyncSelf() noexcept;                   // psync_self()
    uint64_t PsyncOnewayMs(int slot) noexcept;   // psync_oneway(slot)
    bool PuppetDeadHere(int slot) noexcept;      // g_puppet_dead_here[s]
    float LocalHp() noexcept;                    // local_hp()
    int  MatchSubstate() noexcept;               // match_substate()

    // animation / clash / parry seams (melee_duel / melee_duel_parry / melee_stagger)
    void MstagSpeed(uint64_t clip, float speed) noexcept;
    uint64_t MstagClipOf(uint64_t move) noexcept;
    int MdpClashWeStart(uint32_t other, int mr, int tr) noexcept;
    void MdpPending(int kind, int bset, int sw, int rel, uint64_t at) noexcept;
    void MdgWhiffWhoosh(uint64_t puppet, uint64_t aw, int slot) noexcept;
    bool DcIsMelee(uint64_t aw) noexcept;
    void DcArm(uint32_t slot) noexcept;
    bool SkCounterLate() noexcept;

    // locator / yaw seams (psync / paired)
    bool LocXz(int slot, float* x, float* z) noexcept;   // bq_loc_xz
    bool AlignPick(int a, int o, float* x, float* z, float* yaw) noexcept; // bq_align_pick

} // namespace gameplay::melee_beat
