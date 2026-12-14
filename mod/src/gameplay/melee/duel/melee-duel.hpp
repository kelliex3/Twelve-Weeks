#pragma once

#include <cstdint>

// Ported from tools/ext/melee_duel.c's FAIR WINDOW / dodge-window wiring (the pure part).
// The ext's dodge window narrows to the duel partner's contact (MduWindowEnd), and the
// attacker's next-press gate rises so the victim can dodge out of its hit reaction
// (MduVicExitMs + lead - next contact, capped at base + 60 ms). Both rules are kept here with
// the ext's shipped [TUNING ps*] constants.
//
// This is a PURE core: no engine clips, no psync, no -hit pair, no wire. The host feeds the
// duel swing times (ext vsw_at / vsw_end) and the reaction end / next contact times; the dodge
// core calls WindowEnd through its override seam. With no duel active WindowEnd returns 0.

namespace gameplay::melee_duel {

    inline constexpr int      kMaxPeers        = 8;
    inline constexpr uint16_t kVicDodgeExitMs  = 650;  // ext MDU_VIC_DODGE_EXIT_MS (SP measured)
    inline constexpr uint16_t kVicDodgeLeadMs  = 133;  // ext MDU_VIC_DODGE_LEAD_MS (SP measured)
    inline constexpr uint16_t kFairSlackMs     = 40;   // ext MDU45_FAIR_SLACK_MS [TUNING ps45]
    inline constexpr uint16_t kFairMaxAddMs    = 60;   // ext MDU_FAIR_MAX_MS [TUNING ps24]
    inline constexpr uint16_t kFairCapMs       = 900;  // ext's hard cap on the gate
    inline constexpr uint16_t kNextMs          = 330;  // ext MDU_NEXT_MS (SP)
    inline constexpr uint16_t kNext2Ms         = 500;  // ext MDU_NEXT2_MS
    inline constexpr uint16_t kNext2BreathMs   = 910;  // ext MDU_NEXT2_BREATH_MS
    inline constexpr uint8_t  kVicFreeStep     = 2;    // ext MDU_VIC_FREE_STEP
    inline constexpr float    kReactRate       = 1.12f; // ext MDU_REACT_RATE
    inline constexpr float    kAttLeadMs       = 54.0f; // ext MDG46_LEAD_MS [TUNING ps46]
    inline constexpr float    kAttLeadOldMs    = 90.0f; // ext MD45_LEAD_MS (old toggle)
    inline constexpr float    kOwlCapMs        = 60.0f; // ext MD45_OWL_CAP_MS
    inline constexpr uint16_t kAttFloorMs      = 20;    // ext MD45_ATT_FLOOR_MS
    inline constexpr uint16_t kJitterMs        = 10;    // ext MD45_JITTER_MS
    inline constexpr uint64_t kSwingMatchMs    = 400;   // ext MduWindowEnd's vsw_at vs dodge swing tolerance
    inline constexpr uint16_t kCoolMs          = 1200;  // ext MDU_COOL_MS (pair cooldown after END / BREAK)
    inline constexpr float    kReachM          = 2.4f;  // ext MDU_REACH
    inline constexpr float    kMinDistM        = 0.3f;  // ext MDU_MIN_D
    inline constexpr float    kConeCos         = 0.5f;  // ext MDU_CONE_COS (soft-lock arc +-60 deg)

    // ext MduVicExitMs: the reaction's exit, or the pair's hand-off when it comes first.
    int VicExitMs(float endSeconds, float reactRate = kReactRate);

    // ext Md45AttLead / Md45VicLead: the lead a dodge press needs on each screen.
    int AttLead(float onewayMs, bool oldLead = false);
    int VicLead(float onewayMs, bool oldLead = false);

    // ext's ps23/ps45 next-press fairness floor. `exitMs` is VicExitMs(), `nextContactMs` the
    // follow-up's authored contact (0 = no follow-up), `baseMs` MDU_NEXT_BASE(), `recoveryMs`
    // the already-earned recovery gate. Returns the effective gate. Old-mode flags mirror the
    // ext's t2r-duel-fair-ps45-old.txt / t2r-duel-fair-uncapped.txt toggles; they default off.
    int FairGateMs(float onewayMs, int exitMs, int nextContactMs, int baseMs, int recoveryMs,
                   bool fair45Old = false, bool uncapped = false);

    // ext MDU_NEXT_BASE() with the shipped tuning (breath / next2-old toggles default off).
    int NextBaseMs(int chainStep, bool breath = false, bool next2Old = false);

    // ---- duel swing window (feeds melee-dodge) ---------------------------------------------
    void SetEnabled(bool enabled) noexcept;   // ext g_mdu.on
    void SetSlot(int slot) noexcept;          // ext g_mdu.slot
    void NoteSwing(int slot, uint64_t atMs, uint64_t endMs); // ext vsw_at[s] / vsw_end[s]
    void EndSwing(int slot);                  // the pair left / was refused: vsw_end[s] = 0
    void EndDuel();                           // MduEnd: no duel window for anyone
    int  WindowEnd(int slot, uint64_t nowMs, uint64_t dodgeSwingMs, uint64_t* end); // 0 / 1 / 2
    bool Active() noexcept;

    // ---- raw->native seams (tools/ext/melee_duel.c; no raw VA, no fabricated bytes) ----
    // `g_mdu` duel state (native; replaces ext raw `g_mdu` reads).
    struct DuelState {
        bool on = false; int slot = -1; bool swOn = false; bool swDone = false;
        bool swLethal = false; uint64_t swT0 = 0; uint64_t swEnd = 0;
        uint64_t psUid = 0; int role = 0; uint64_t move = 0;
        uint64_t swCutMs = 0;   // ps41: when our running swing was last cut
        uint16_t uid = 0;
        float swD = 0.0f;
        uint64_t md50PriUntil = 0;   // ps50 dodger priority: our press lock runs to the partner's contact
    };
    DuelState& State() noexcept;
    // `mdu_press_latched`: a swing can't start while our own melee draw is under way
    // / a paired move would block it. Native seam.
    bool PressLatched() noexcept; void SetPressLatched(bool) noexcept;
    // `mdu_row_of(move)` / `mdu_move(move)` / `MDU_MOVES`. `MDU_MOVES_N`. `mdu_row_t`.
    // The generated table lives in ctxdown-rows/mduel_moves.h (already in checkout);
    // `gameplay::ctxdown::At` exposes it natively. No fabricated rows.
    int  RowOf(uint64_t move) noexcept;
    bool IsMduMove(uint64_t move) noexcept;
    int  RowCount() noexcept;              // MDU_MOVES_N
    uint64_t RowSwingSid(int row) noexcept; // the row's swing clip SID (0 = out of range)
    const char* RowSwingName(int row) noexcept; // the row's swing clip name (nullptr = out of range)
    const char* RowMoveName(int row) noexcept;  // the row's move name
    uint64_t RowPairSid(int row) noexcept;      // the row's -hit pair SID
    int  RowTcMs(int row) noexcept;         // the row's contact time from the swing start
    int  RowHw0(int row) noexcept;          // the row's hit-window start (clip ms)
    float RowDist(int row) noexcept;        // the row's SP contact distance (0 = pair's own)
    // `mdu_plain_str(slot)`: strength (0/1/2) of the partner's plain duel blow on us, -1 = none.
    int  PlainStr(int slot) noexcept;
    int  PlainRow(int slot) noexcept;   // the row of that plain blow, -1 = none

    // ---- the duel wire (MSG_MEX family 5) ------------------------------------------------
    // ext MDUO_*: 0 LATE, 1 ENGAGE, 2 SWING, 3 END, 4 BREAK, 5 PLAIN (6+ are parry / pin /
    // pull-out, handled by their own modules). 1 = consumed, 0 = not a duel op.
    int  Recv(uint32_t slot, const uint8_t* buf, uint64_t len);

    // Our own melee swing started (row of MDU_MOVES): engage the nearest standing enemy
    // inside the duel reach / cone and announce ENGAGE + SWING (ext mdu_swing_note).
    void NoteLocalSwing(uint32_t mySlot, int row, uint64_t nowMs);
    // `mdu_swing_note` / `mdg_whiff_whoosh` / `mdg_pair_dodged`.
    void NoteSwing2(int slot, uint64_t now, uint64_t move) noexcept;
    // `g_mdu.sw_lethal` / `sw_done`.
    bool SwingLethal() noexcept; bool SwingDone() noexcept;
    // native `melee_dodge` raw seams re-exported.
    void MdgWhiffWhoosh(uint64_t ent, uint64_t weapon, int slot);
    void PairDodgedAbort();   // PS_AB_DODGED
    int  PsAbDodged() noexcept; // PS_AB_DODGED

    void Reset();

} // namespace gameplay::melee_duel
