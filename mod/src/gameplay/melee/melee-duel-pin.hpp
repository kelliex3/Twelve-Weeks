#pragma once

#include <cstdint>

// melee_duel_pin.c: the PIN sequence of the MP melee DUEL. A duel blow that
// lands with a wall / low cover behind the victim pushes it INTO the surface and
// starts a PIN; the attacker's next melee presses play SP's wall combo. Tables
// `mduel_pins.h`; opt-out `t2r-no-duel-pin.txt`.
//   QTE      before every pin blow after the push the victim gets a dodge
//            prompt for the ring window; a valid press cuts the pair (ABORT),
//            tells the attacker (kOpEsc), drops the damage and plays the escape
//            (SP struggle-success pair, else the dodge counter).
//   MISSED   a legal hit: the table damage, the -hit pair on one wall frame.
//            A blow that would down the victim goes to the finisher hook.
// Set: male fists = Abby's pins, female = Ellie's knife pins, a held weapon =
// Ellie's weapon pins. Wire: MSG_MEX family 5 ops kOpBlow/kOpEsc/kOpEnd/kOpByst.
// Native `gameplay::melee_duel`, `ctxdown`, `net::anim::{paired,psync}`,
// `melee_dodge`, `melee_hit_react`, `engine::anim`, `engine::padinject`.
// No raw VA, no fabricated bytes. Not runtime-verified.
namespace gameplay::melee_duel_pin {

    inline constexpr int kMaxPeers = 8;

    // ---- lifecycle ------------------------------------------------------------------
    void Tick();                                   // mpn_tick
    void Reset();
    bool Active() noexcept;                        // mpn_active
    bool Off() noexcept;                           // t2r-no-duel-pin.txt

    // ---- hooks (called by the duel / pair / hit layers) ------------------------------
    bool Contact(uint64_t now, int set, int slot, uint64_t h, const float* vl, const float* me); // mpn_contact: 1 = the pin took the blow
    int  Predict(int set, int slot, uint64_t h, float swD); // mpn_predict: hint row or -1
    int  HintCd(int row1);                          // mpn_hint_cd
    void BlowContact(uint64_t now);                 // mpn_blow_contact
    int  FinisherRestore(int slot);                 // mpn_fin_restore
    int  DownTakeover(int slot);                    // mpn_down_takeover
    bool ContactWindow(uint32_t slot);              // mpn_contact_window
    void HoldAtt();                                // mpn_hold_att
    bool HoldAttOn() noexcept;                      // mpn_hold_att()
    bool PinRecent() noexcept;                      // mpn_pin_recent
    void Recv(uint32_t slot, const uint8_t* buf, uint64_t len); // mpn_recv (family 5 ops)
    int  VicGate(uint32_t slot, int pr);            // mpn_vic_gate
    int  NoteHit(uint32_t slot, uint64_t w, float dmg); // mpn_note_hit: 1 = drop
    int  CamRole(int* slot);                        // mpn_cam_role
    bool VicHeld();                                // mpn_vic_held
    bool QteOpen() noexcept;                       // mpn_qte_open
    uint64_t RingAt() noexcept;                    // mpn_ring_at_f
    bool PressEdge();                              // mpn_press_edge
    bool PinnedAt(uint64_t& at) noexcept;           // mpn_pinned_at
    bool BystPair(uint64_t move) noexcept;          // mpn_byst_pair
    bool BystReplica(int slot) noexcept;            // mpn_byst_replica
    void EarlyPress(uint64_t now);                 // mpn_early_press
    void QtePress(uint64_t now);                   // mpn_qte_press
    bool SwingGuardOn() noexcept;                  // mpn_swing_guard_on

} // namespace gameplay::melee_duel_pin
