#pragma once

#include <cstdint>

// world_prompt.c - native in-world prompt over an object (Revive / Execute /
// Shiv / Dodge / Interact ...). Spawns the engine's interactable widget over
// the target's head joint and sets its text / hold progress, falling back to a
// plain text message when the widget cannot come up. Log prefix "world prompt:".
// Opt-out t2r-no-world-prompt.txt next to the exe (re-read every 2 s).
namespace gameplay::world_prompt {

    inline constexpr int   kMaxPeers     = 8;
    inline constexpr float kHeadOffsetY  = 1.1f;   // above the head, like SP's dodge prompt
    inline constexpr int   kHoldRingMs   = 120;    // hold-ring progress step granularity

    bool On() noexcept;        // off under t2r-no-world-prompt.txt

    // Spawn / refresh the native prompt over `h` (a puppet handle). `hold` is
    // progress 0..1 for the hold-ring variant (hold < 0 = single press, no
    // ring). Returns 1 = the widget came up, 0 = fell back to text.
    int Prompt(uint64_t h, const char* label, float hold) noexcept;

    // Greyed wait / too-early / too-late prompt: `icon` 0 = text only, 1 = WAIT
    // (key + contracting timer ring), 2 = MASH (key + per-press ring).
    void Grey(uint64_t h, const char* label, int icon) noexcept;
    void GreyP(uint64_t h, const char* label, int icon, float prog) noexcept;

    // Withdraw / hide a previously shown prompt.
    void Withdraw(uint64_t h) noexcept;

    // per-frame: refresh held prompts, expire old ones
    void Tick() noexcept;
    void Reset() noexcept;

} // namespace gameplay::world_prompt
