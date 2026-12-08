#pragma once

#include <cstdint>

// bot.c: DEV test bot - t2r-bot.txt command program (face / approach / melee /
// dodge / counter / escape / scripts), presses injected into the joypad command
// active path (t2r-bot.txt). Diagnostics / dev. Net + camera + pad + hook.
// Log "bot:". Transcribed to native engine conventions; not runtime-verified.
//
// The program is one command per line ('#' comments), re-read whenever its
// modification time changes (polled every 500 ms). Every command and its result
// is logged ("bot: #3 melee OK ... tms N") for tools/win/ab_melee_scenarios.py.
namespace gameplay::bot {

    inline constexpr int kMaxPeers   = 8;
    inline constexpr int kMaxLine    = 160;
    inline constexpr int kPollMs     = 500;

    bool On() noexcept;        // a program is loaded (t2r-bot.txt)

    // per-frame: poll the program file, step the current command
    void Tick(uint64_t nowMs);
    void Reset();

    bool Active() noexcept;    // the program is running
    int  Cursor() noexcept;    // current line (0-based), -1 = none

    // ---- native seams (engine / pad / input) ---------------------------
    void PadPress(const char* command, int ms) noexcept;       // joypad command press
    void PadStick(float lx, float ly, float rx, float ry) noexcept; // virtual sticks
    void StickOff() noexcept;
    uint64_t AimTarget(int slot) noexcept;                     // the slot's puppet handle
    float  DistTo(uint64_t ent) noexcept;                      // distance from us to an entity

} // namespace gameplay::bot
