#pragma once

#include <cstdint>

// Ported from tools/ext/afk.c: the anti-AFK watchdog. IDLE = no real input from the
// player -- no key, no mouse (move / look / click / wheel), no pad button, no stick.
// Counted only while it matters: in a running match that is not over, alive (not on the
// death / spectate screen, not downed), not in a menu that is part of play (the
// backpack / store, the in-match GEAR UP). Those moments freeze the count (an AFK player
// who dies and respawns keeps the idle time he had); any input resets it to 0. A new
// match starts at 0.
//
// Input sources (the single Tick() below ORs them into log bits 1 / 2 / 4):
//   - bit 1 keyboard + mouse: engine::window::LastInputTick (the session's last hardware
//     input tick), counted only while engine::window::Focused();
//   - bit 2 real pad: engine::pad::Activity() (build 199 padact core). Every (joypad,
//     Pad) pair seen by Joypad::Update has its own button baseline, so a pad player is
//     counted even when the command-reader hook learned nothing (the Steam Input path in
//     pad mode). A changed watched-command answer on that path counts too. All of it is
//     sampled BEFORE injection, so a virtual press never counts as *real* pad input;
//   - bit 4 injected input: engine::pad::Applied() / StickApplied() counters change when
//     the virtual pad applies a dev bot's press / stick, counted as player activity.
//
// Without the pad hook the whole feature stays off (a pad player could not be told from
// an idle one), matching the ext. Every gate the ext uses is wired: MatchSubstate 6 /
// match over, downed / dead, character-is-dead?, and the in-play menus (backpack, GEAR
// UP page, player menu); the dead / downed gates ride on the shared player-status stubs.
//
// At kWarnMs idle: a centred warning with a countdown. The countdown runs only while the
// warning can be SEEN (a menu over the HUD hides every text draw, so there the count
// stops at the warning). The reported idle rides on the JIP 0xE3 clock report
// (ReqTail): [0xAF][u16 idle s][flags bit0 counting, bit1 warning up]; the daemon
// removes the player at T2R_AFK_KICK_S (default 90 s). Off: t2r-no-afk.txt next to the
// exe (idle reported as 0xFFFF = unknown: the daemon never kicks).
//
// The JIP 0xE3 clock report (`net/online/daemon/jip-report.cpp`) now calls ReqTail, so the
// idle count reaches the daemon and the test-server no-AFK flag (g_srvTestFlags &
// 0x40) reaches this watchdog through net::daemon::TestFlags(). The virtual pad's
// injection counters (engine::pad::Applied / StickApplied) now count a playing bot as
// active; a pad player still needs engine::pad::Ready() for the count to be known. The
// padact facts and the optional Steam Input answer counters are exposed by the same
// engine::pad layer -- this watchdog is the only consumer, not a second AFK path.

namespace net::afk {

    // Once a frame, from boot::FrameTick.
    void Tick();

    // Once a frame from the HUD draw block (in-match only). Draws the warning.
    void Draw();

    // The 0xE3 clock-report trailer. `p` must have room for 4 bytes. Writes
    // [0xAF][u16 idle seconds, 0xFFFF = unknown / off][flags]. Called by the JIP
    // clock report (net/online/daemon/jip-report.cpp).
    void ReqTail(uint8_t* p);

    // Clear the idle / warning state. Called from the session reset; the sidecar cache
    // survives (as in the ext).
    void Reset();

}
