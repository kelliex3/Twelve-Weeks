#pragma once

#include <cstdint>

// melee_duel_tl.c - the DUEL TIMELINE: one presentation arbiter for both duel
// bodies (position spring, queued crossfaded clips, full playback with catch-up,
// predicted swings, bounded puppet drift, rate-limited duel camera, metrics).
// Log "dtl:". Opt-OUT `t2r-duel-no-timeline.txt`; `t2r-duel-no-body.txt`.
// Native `gameplay::melee_duel`, `net::anim::{paired,psync}`,
// `gameplay::melee_dodge`, `melee_hit_react`, `melee_duel_contact`,
// `engine::anim`, `engine::script`. No raw VA, no fabricated bytes.
// Not runtime-verified.
namespace gameplay::melee_duel_tl {

    inline constexpr float kXfade = 0.20f, kRateMax = 1.30f, kDodgeRateMax = 1.15f;
    inline constexpr float kTieMs = 40.0f, kTradeWinMs = 250.0f, kSnapM = 0.15f;
    inline constexpr float kDodgeCap = 1.45f, kDrift = 1.5f, kOmega = 9.0f;
    inline constexpr float kVmax = 8.0f, kTeleport = 4.0f, kYawRate = 540.0f;
    inline constexpr int   kTailMs = 1500, kSumMs = 30000;
    inline constexpr float kDriftK = 0.8f, kDriftMax = 2.7f, kMinSep = 0.55f, kSepV = 3.0f;
    inline constexpr int   kTailMaxMs = 4000;
    inline constexpr float kPullV = 6.0f, kPullW = 540.0f, kPullMax = 0.70f, kYawSnap = 45.0f;
    inline constexpr int   kMaxPeers = 8;

    // ext DTL_S_*
    enum Src : int { kSrcNone = 0, kSwing = 1, kReact = 2, kDodge = 3, kPair = 4, kDown = 5 };
    const char* SrcName(int src) noexcept;   // DTL_SN

    // ---- lifecycle ------------------------------------------------------------------
    bool On();                                   // dtl_on
    // Our predicted duel swing (ext g_dtl.pr): on, and the slot it targets.
    bool PredictedOn() noexcept;
    // The placed locator of a puppet body (pos xyzw + yaw quat), false when its
    // filter is not running. The pair stamps att_last from it.
    bool PlacedLocator(int slot, float out8[8]) noexcept;
    int  PredictedSlot() noexcept;
    bool Partner(uint32_t slot);                 // dtl_partner
    bool BodyOn();                               // dtl_body_on
    bool CamOn();                                // g_dtl_cam_on
    bool Queued(int slot);                       // a clip for the slot waits in the queue
    // the running clip (ext g.run)
    int      RunSrc() noexcept;
    int      RunSlot() noexcept;
    uint64_t RunSid() noexcept;
    uint64_t RunEnt() noexcept;
    uint64_t RunEnd() noexcept;
    uint64_t RunT0() noexcept;
    void     RunEndAt(uint64_t ms) noexcept;
    void     RunCancelAt(uint64_t ms) noexcept;
    int      SrcSwing() noexcept;                 // the swing source id
    void Tick();                                 // dtl_tick
    void Reset();

    // ---- clips / queue ---------------------------------------------------------------
    int  PupRoute(uint32_t slot, int src, uint64_t sid, uint32_t cut, float age); // dtl_pup_route
    void QueueTick();                            // dtl_queue_tick
    void PredSwing(uint32_t slot, int row, int tce, float ow);         // dtl_pred_swing
    void PredFin(uint32_t slot, int row, int fin, int tce, float ow);  // dtl_pred_fin
    void NotePair(uint32_t slot);                // dtl_note_pair
    int  TradeYield(uint32_t from, uint32_t kind, uint64_t sentMs, double theirT0,
                    double clkShift, double skipMs, uint64_t move, uint64_t ourMove, int vic); // dtl_trade_yield
    int  WindowTrim(uint32_t slot);              // dtl_window_trim
    float ReachBonus(int s);                     // dtl_reach_bonus
    void NoteAbort(const char* why);             // dtl_note_abort
    void ReactOver(uint32_t slot, uint64_t sid); // dtl_react_over
    void DownCut(uint32_t slot);                 // dtl_down_cut
    void DodgeCut(uint32_t slot);                // dtl_dodge_cut
    void LocReset(int s);                        // dtl_loc_reset
    void DeadCut44(uint32_t slot, uint64_t h);   // dtl_dead_cut44

    // ---- body / locator --------------------------------------------------------------
    bool HbTake(int s, uint64_t h, const char* why); // dtl_hb_take: 1 = spring owns it
    float PullS(int k, uint64_t ent, float dbl);      // dtl_pull_s
    bool Locator(uint64_t h, void* loc);              // dtl_locator: 1 = we set it

} // namespace gameplay::melee_duel_tl
