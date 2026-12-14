#pragma once

#include <cstdint>

// melee_qte.c: melee QTE - turn-based beats (attacker COMBO / defender DODGE or
// STRIKE on the shared clock), initiative flips, melee camera, beat contacts
// (t2r-no-melee-qte.txt). Log "mqte:". Transcribed to native engine conventions;
// not runtime-verified.
namespace gameplay::melee_qte {

    enum class Kind : int { kNone = 0, kCombo = 1, kDodge = 2, kStrike = 3 };

    inline constexpr int   kWindowMs   = 500;   // press window
    inline constexpr int   kCoolMs     = 1500;  // after a resolved beat
    inline constexpr int   kMaxPeers   = 8;

    bool On() noexcept;        // off under t2r-no-melee-qte.txt

    // Begin a QTE on `slot` for the given beat `kind`. Returns false if one is
    // already active for that slot.
    bool Begin(uint32_t slot, Kind kind);

    // A local/remote press during the QTE. Returns true if the press was taken.
    bool Press(uint32_t slot, uint64_t nowMs);

    // per-frame: advance active QTEs, resolve timeouts
    void Tick(uint64_t nowMs);
    void Reset();

    // current active QTE for diagnostics
    // The QTE window's closing bar (ext mqte_bar): true while one runs,
    // *frac = remaining fraction, *alpha = its fade. The HUD bar draws this
    // instead of the dodge bar while it runs.
    bool BarState(float* frac, float* alpha) noexcept;

    bool Active(uint32_t slot) noexcept;
    Kind CurrentKind(uint32_t slot) noexcept;

    // ---- native seams (engine / widget / camera) -----------------------
    void ShowPrompt(uint32_t slot, const char* text) noexcept;   // QTE prompt widget
    void HidePrompt(uint32_t slot) noexcept;
    void QteCamera(uint32_t slot, bool on) noexcept;             // melee camera during QTE

} // namespace gameplay::melee_qte
