#pragma once

#include <cstdint>

// Native owner of tools/ext/report.c (reference Twelve-Weeks-Main, build 202):
// REPORT PLAYER from the ESC menu. Pure rules (7 reasons + bits, text wrapper,
// 0xD7 match-list parse, 0xD5 result parse, name match, payload layout, failure
// lines) live in report-core.hpp. This owner supplies the daemon worker (op
// 0xD6->0xD7 then 0xD4->0xD5, one report at a time, `net::daemon`,
// `net::account::Token`, `srv_mark_alive`), `t2r-no-report.txt`, and a guarded
// `anim-group.rpBox` widget scaffolding. Sole owner.
//
// Honest gaps (no native seam / generated asset here):
//  - `anim-group.rpBox` + `team<t>_row<r>_rpIcon/H` + `to1/pause-menu`
//   generated widgets (report_widgets.py output) absent; guarded writes fail
//   closed; `t2r/features/report_icon.py` art not resident;
//  - (ported) `rp_gate` (the pause menu stands down while the box is shown) and
//   the `rpIcon`/`rpIconH` scoreboard row integration; both are widget-gated and
//   inert without the generated GUI pak;
//  - (ported) `g_rp_up` chat stand-down is net::report::Active() in chat.cpp;
//  - (ported) `g_rp.cand` sourcing from the scoreboard row names (`g_rkb_sbn`,
//   gated by `g_rkb_sbw`) with `mfnr_is_me`;
//  - (ported) `engine::text_input::Owner::Report` owns the typing gate,
//   `g_kt_on`'s key-catcher, the typed pad reads and `joypad-disable-commands`;
//  - (ported) `ui_sfx("sfx-select"/"sfx-cycle")`, the pause page `ch_pause_page`,
//   `hud_menu_up` and the match-substate gate `rp_esc_page` are wired against
//   their native owners (AUDIO, gui2::MenuUp, widget TopPage, liveness); the
//   `rpIcon` row that opens the box still needs the generated GUI pak;
//  - the `#ifdef TO1_REPORT_WIDGETS` generated-pak path is inert without a GUI
//   pak; nothing fabricated.
//
// Tick() from boot::FrameTick; Reset() from net::replication::ResetRuntime().

namespace net::report {

  void Tick(uint64_t now);         // drive the box + drain the worker
  void Reset();              // drop latch + cancel worker intent

  bool Active();              // box up
  bool Gate();               // rp_gate: swallow clicks under the box
  void Open(const char* name);       // open for `name` (or first other)
  void Close(const char* why);

  bool Send();               // submit (one at a time)
  bool Busy();
  int LastResult();            // 0 none, 1 sent, 2 refused/failed
  const char* LastMessage();

  // convenience: emit `**` nothing; kept minimal
} // namespace net::report
