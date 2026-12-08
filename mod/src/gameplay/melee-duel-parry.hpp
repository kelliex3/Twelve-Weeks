#pragma once

#include <cstdint>

// melee_duel_parry.c: the melee DUEL's PARRY / CLASH beat (spec re/melee-duel-sp-spec.md
// beat 3, sections 4 + 10: the parry at clip 44.1, SP gate in melee-dc.md).
//
// RULE
//  PARRY  the defender B presses melee (= B's own swing starts) while the attacker A's
//         swing runs and the SP gate holds, measured on A's clock: frames-til-hit > 4
//         (133 ms), contact still ahead, B within reach and facing A within 90 deg, B's
//         parry cooldown (SP 4-6 s: 4 s) over. B's client sends CLAIM(kind, B's press
//         time from A's swing start, B's weapon set). A re-checks on its own timeline,
//         holds its contact, places + path-gates the pair and starts it: A's swing is
//         cancelled, the parry pair replaces the -hit pair: no damage, the shove ~1 m
//         at +0.75 s, hand-off at kEndS, A's presses blocked 300 ms longer than B's
//         (B gets the initiative).
//  CLASH  both press within kClashMs of each other: the same pair, the LOWER SLOT is the
//         initiator and plays the swinger half; both come out at the duel spacing,
//         nobody gets the initiative.
//  A claim that fails the gate costs nothing: the swing goes on as a normal duel blow.
// Logs: "DUEL: PARRY ...". Opt-outs `t2r-parry-old-gate`, `t2r-melee-strict`,
// `t2r-clash-ps46-old`, `t2r-parry-ps27`, `t2r-duel-parry-nearest`,
// `t2r-duel-no-unarmed-clash`, `t2r-duel-late-clash-old`, `t2r-duel-trades`,
// `t2r-duel-loser-cut-old`, `t2r-duel-clash-all-old`, `t2r-duel-clash-void`,
// `t2r-counter-parry-ps50`, `t2r-turnlock-cancel-old`.
//
// Native port on `gameplay::melee_duel` (`MduMoves`, `g_mdu`), `gameplay::ctxdown`
// (`CD_PAIRS`, `cdOffsetAt`, `cdAnchor`), `net::anim::{paired,psync}`,
// `gameplay::melee_dodge`, `gameplay::melee_beat`, `engine::anim`, `LOCATOR`,
// `engine::padinject`. No raw VA, no fabricated bytes. Not runtime-verified.

namespace gameplay::melee_duel_parry {

    // ---- shipped tuning (melee_duel_parry.c) ----------------------------------------
    inline constexpr int   kMinLeadMs    = 133;    // MDP_MIN_LEAD_MS
    inline constexpr int   kMaxLeadMs    = 300;    // MDP_MAX_LEAD_MS
    inline constexpr int   kHonorMs      = 30;     // MDP_HONOR_MS
    inline constexpr int   kClashOldMs   = 340;    // MDP_CLASH_OLD_MS (v5-dmg)
    inline constexpr int   kClash46Ms    = 276;    // MDP46W_CLASH_MS [TUNING ps46]
    inline constexpr int   kClashBaseMs  = 220;    // MDP_CLASH_BASE_MS
    inline constexpr int   kClashLeadMs  = 20;     // MDP_CLASH_LEAD_MS
    inline constexpr int   kExpMaxMs     = 320;    // MDP_EXP_MAX_MS
    inline constexpr int   kClashCoolMs  = 2000;   // MDP_CLASH_COOL_MS
    inline constexpr int   kCoolMs       = 4000;   // MDP_COOL_MS (SP 4.0-6.0)
    inline constexpr float kEndS         = 1.10f;  // MDP_END_S
    inline constexpr int   kHoldMs       = 220;    // MDP_HOLD_MS
    inline constexpr int   kInitMs       = 300;    // MDP_INIT_MS
    inline constexpr int   kOutTailMs    = 370;    // MDP_OUT_TAIL_MS
    inline constexpr int   kPxDefMs      = 1000;   // MDP_PX_DEF_MS
    inline constexpr float kStartOffM    = 0.60f;  // MDP_START_OFF_M
    inline constexpr float kApprStep     = 0.06f;  // MDP_APPR_STEP
    inline constexpr float kApprOkM      = 0.30f;  // MDP_APPR_OK_M
    inline constexpr int   kApprMs       = 120;    // MDP_APPR_MS
    inline constexpr int   kFuMs         = 1500;   // MDP_FU_MS
    inline constexpr float kLoserBlendS  = 0.20f;  // MDP_LOSER_BLEND_S
    inline constexpr int   kMdpoClaim    = 6;      // MDPO_CLAIM (MSG_MEX op 5 sub-op)
    inline constexpr int   kMaxPeers     = 8;

    // MDPK_* (pair kind)
    enum Kind : int { kParry = 0, kClash = 1 };
    const char* KindName(int k) noexcept;   // MDPK_NAME
    const char* KindTag(int k) noexcept;    // MDPK_TAG

    // ---- gate windows ---------------------------------------------------------------
    int  Lb(int ow) noexcept;               // mdp_lb: max(30 + 2*ow, 133)
    int  Lo(int ow) noexcept;               // mdp_lo: strict ? lb : 2*ow
    int  ClashMs() noexcept;                // mdp46w_clash_ms
    bool OldGate() noexcept;                // t2r-parry-old-gate.txt
    bool Ps27() noexcept;                   // t2r-parry-ps27.txt

    // ---- rows -----------------------------------------------------------------------
    // One melee DUEL swing (ext mdu_row_t) - the native `gameplay::melee_duel` table
    // (`ctxdown-rows/mduel_*.h`).
    struct MduRow {
        const char* move;
        int set, kind, step, tcMs, dist, durMs;
    };
    int        MduRowCount() noexcept;      // MDU_MOVES_N
    const MduRow& MduRowAt(int i) noexcept; // MDU_MOVES[i]

    // One SP parry / clash pair (ext mdp_row_t, `mduel_parry.h`).
    struct Row {
        const char* pair;   // CD_PAIRS name
        int aset;           // swinger set
        int pcls;           // parrier class
        int side;           // 0 left / 1 right
        int snd;            // sound index
        int aset2;          // sound set
        int durMs;          // pair length
        int pxMs;           // parrier's authored exit
        int sxMs;           // swinger's exit
        int mp;             // 1 = MP pak
    };
    int        RowCount() noexcept;        // MDP_ROWS_N
    const Row& RowAt(int i) noexcept;       // MDP_ROWS[i]

    // ---- pair-row helpers -----------------------------------------------------------
    int  Side(const MduRow& m) noexcept;    // mdp_side
    int  Pcls(int bset, int aset) noexcept; // mdp_pcls
    int  RowOfPair(int pr) noexcept;        // mdp_row_of_pair
    bool IsPair(int pr) noexcept;           // mdp_is_pair
    int  Pick(int aset, int side, int pcls, bool* exact) noexcept; // mdp_pick
    int  RowExact(int aset, int side, int pcls) noexcept;          // mdp_row_exact
    int  RowFind(int aset, int side, int pcls) noexcept;           // mdp_row_find
    void Fam28(int aset, int pset, int* fa, int* fc, bool* exact) noexcept; // mdp_fam28
    int  Row28(int sw, int pset, float d, uint64_t h, bool* exact, float* auth) noexcept; // mdp_row28
    int  RowFor(int sw, int pset) noexcept; // mdp_row_for
    int  ClashWeStart(uint32_t slot, int myRow, int theirRow) noexcept; // mdp_clash_we_start
    bool ClashOk(int since, int til, int ow) noexcept; // mdp_clash_ok

    // ---- sounds --------------------------------------------------------------------
    void Cue(uint64_t at, uint64_t ent, int snd, int aset);   // mdp_cue
    void Fire(int i);                                        // mdp_fire

    // ---- hooks ---------------------------------------------------------------------
    void NoteSwing(uint32_t slot, int row, int tcMs, uint64_t now);   // mdp_note_swing
    void Press(int row, uint64_t now);                                // mdp_press
    int  Press2(int row, uint64_t now, bool dry);                     // mdp_press2
    void TlInputs(uint64_t now);                                      // mdp_tl_inputs
    bool TlCand(uint64_t aname);                                      // mdu_tl_cand
    bool TlVeto(uint64_t aname);                                      // mdu_tl_veto
    int  Recv(uint32_t slot, int op, const uint8_t* buf, uint64_t len); // mdp_recv
    bool Hold(uint64_t now);                                         // mdp_hold
    void VictimCues(uint64_t now, int skipMs, int pr);                // mdp_victim_cues
    void Abandon(const char* why);                                   // mdp_abandon
    void StartStep(uint64_t now);                                    // mdp_start_step
    void Tick(uint64_t now);                                         // mdp_tick
    // the beat queue hands its PLAY_AT pair start here (ext g_mdp.pend fields).
    void PendPair(int kind, int bset, int sw, int rel, uint64_t at) noexcept;
    void Reset();

    // ---- duel state (native g_mdp) ---------------------------------------------------
    struct State {
        int pRow = -1, pSlot = -1, myRow = -1, pend = 0, pendKind = 0, pendBset = 0, pendRel = 0, pendSw = 0;
        int pendPr = -1, pendMr = -1, gateTries = 0, claimKind = 0, nlog = 0;
        uint64_t pT0 = 0, myT0 = 0, pendAt = 0, claimAt = 0, expUntil = 0;
        uint64_t coolUntil[8] = {}, clashCool[8] = {};
        struct Q { uint64_t at = 0, ent = 0; int8_t snd = 0, aset = 0; } q[6];
        float pendAuth = 0.0f, pendD0 = 0.0f;
        bool pendExact = false, apprLogged = false;
        uint32_t runUid = 0;
        int runRole = 0, runEndMs = 0, runOutMs = 0, runKind = 0;
        uint64_t runT0 = 0;
        int parSlot = -1;
        uint64_t parEnd = 0;
        uint64_t fuFrom = 0, fuUntil = 0, fuSw = 0;
        int fuSlot = -1;
        uint64_t coolThem[8] = {};
    };
    State& S() noexcept;

    // ---- native seams (engine / duel / ctxdown / psync / paired) --------------------
    int  MduPartnerTc(int slot, int row) noexcept;      // mdu_partner_tc
    int  MduMyTc(int row) noexcept;                     // mdu_my_tc
    int  MduRowOf(uint64_t aname) noexcept;             // mdu_row_of
    bool MduOn() noexcept;
    int  MduSlot() noexcept;
    int  MduSwRow() noexcept;
    uint64_t MduSwTc() noexcept;
    uint64_t MduSwD() noexcept; void MduSetSwD(float d) noexcept;
    bool MduSwOn() noexcept; bool MduSwDone() noexcept;
    bool MduPairOn() noexcept;
    void MduSwingStop(const char* why) noexcept;
    void MduOwnSwingCancel(const char* why) noexcept;
    void MduSend(int op, const uint8_t* data, int len) noexcept;   // mdu_send
    bool MduTurnLockOn() noexcept; bool MduTlCancelOld() noexcept;

    int  PsyncOneway(int slot) noexcept;   // psync_oneway
    uint64_t PsyncMs() noexcept;           // psync_ms
    float PsyncDur(uint64_t ent, uint64_t sid) noexcept;
    bool PsyncStart(int kind, uint32_t vicSlot, const char* attClip, const char* vicClip,
                    const float ap7[7], float killS, int flags, int pair, uint64_t weapon,
                    uint64_t move) noexcept; // psync_start
    int  PsyncRole() noexcept; int PsyncKind() noexcept; uint64_t PsyncUid() noexcept;
    float PsyncKillS() noexcept;

    int  MexSelf() noexcept;              // mex_self
    bool MwStrict() noexcept;             // mw_strict
    int  Mw45ContactMs() noexcept;        // mw45_contact_ms
    bool Md50Narrow() noexcept;           // g_md50_narrow
    int  Md50ParryWMs() noexcept;         // MD50_PARRY_W_MS
    bool BqReady() noexcept;              // melee_beat bq_ready
    bool SkSteady() noexcept;             // sk_steady
    bool SkCounterLate() noexcept;        // sk_counter_late
    bool Md56CounterFrom(uint32_t slot, uint64_t now) noexcept; // md56_counter_from
    uint64_t Md56DodgedMs(uint32_t slot) noexcept;               // g_md56_dodged_ms

    uint64_t PuppetHandle(uint32_t slot) noexcept;
    bool PuppetLocator(uint64_t h, float out8[8]) noexcept;
    bool MyLoc(float out8[8]) noexcept;   // uc4_my_loc
    bool PlayerLocator(float out8[8]) noexcept;
    bool PsLocOk(const float l8[8]) noexcept;

    int  CdPairOfMove(uint64_t move) noexcept;
    bool CdPairLoaded(int pr) noexcept;
    const char* CdName(int pr) noexcept;
    const char* CdAtt0(int pr) noexcept;
    const char* CdVic0(int pr) noexcept;
    bool CdAnchor(int pr, uint64_t h, const float* vl, const float* me, float p0,
                  float ap7[7], float* da) noexcept;
    bool CdAnchorAt(int pr, uint64_t h, const float* vl, const float* me, float p0,
                    float ap7[7], float* da, float saOut[3]) noexcept;   // + the authored attacker spot   // dc_anchor
    void CdHandsBegin(int pr) noexcept;
    float MduAuthDist(int pr, uint64_t h) noexcept;    // mdu_auth_dist

    void MhrStop(uint64_t ent, uint64_t sid, float blend) noexcept;
    uint64_t MhrAnimate(uint64_t ent, uint64_t sid, float phase, float blend) noexcept;
    void MhrPunchAt(uint64_t ent, int strength, const char* tag) noexcept;
    bool EsfxPlay(const char* ev, uint64_t ent, const char* joint) noexcept;

    void DtlSpeed(uint64_t h, uint64_t sid, float speed) noexcept;
    bool DtlOn() noexcept; int DtlRunSrc() noexcept; int DtlRunSlot() noexcept;
    uint64_t DtlRunSid() noexcept; uint64_t DtlRunEnt() noexcept; uint64_t DtlRunEnd() noexcept;
    uint64_t DtlRunT0() noexcept;
    void DtlRunEndAt(uint64_t n) noexcept; void DtlRunCancelAt(uint64_t n) noexcept;
    int  DtlSrcSwing() noexcept;

    int  MctCancelCarry44(uint32_t slot, const char* why) noexcept; // melee_duel_contact

    bool PadInjBlock(const char* command, uint64_t until) noexcept;   // padinj_block

    void FinposBegin(int role, int slot, int a, uint64_t frames, const char* tag) noexcept;
    uint64_t S60(int ms) noexcept;

    void MoWrite(uint64_t ent, const void* bf, const char* src, int a) noexcept;
    void PsBfFromLoc(void* bf, const float l8[8]) noexcept;

    int  PgGate(uint32_t slot, const char* att, const char* vic, const float ap7[7],
                const float pv[3], const float ml[3], int gun, const char* tag) noexcept;
    void SetPgEndPh(float ph) noexcept;

    uint64_t DcWeapon() noexcept;
    uint64_t CancelMeleeAction() noexcept;

    bool PulAttActive() noexcept;
    bool MpnHoldAtt() noexcept;
    bool DcArmedAt(uint64_t now) noexcept;

    void SetGVisVicAnim(const char* name) noexcept;
    void SetGVisVicPuppet(uint64_t h) noexcept;
    void SetGVisVicFrame(uint64_t f) noexcept;
    void SetGPoseAtt(int slot) noexcept;

    uint64_t MduInitUntil() noexcept;
    void SetMduInitUntil(uint64_t until) noexcept;
    void SetMduLockUntil(uint64_t until) noexcept;

    void Log(const char* fmt, ...) noexcept;   // MDLOG (duel log)

} // namespace gameplay::melee_duel_parry
