#pragma once

// Ported from tools/ext/denynote.c: a picker refusal ("Not enough Loadout Points!",
// "Too many of GUN on team.") shown as a soft panel instead of a plain white line.
//
// On the four picker pages (picker-skill / -primary / -secondary / -purchase) and the
// gear-up page the group anim-group.denyNote* is used; in the match HUD the hud-root
// group t2rDenyNote* is used. Elsewhere Show() falls back to the styled notification
// (net::notify) and returns false so the caller keeps its own path.
//
// Widgets: denynote_widgets.py. Tick() runs once per frame from boot::FrameTick.
//
// Deny() is the ext's shared ui_deny: the menu-error sound (one per 300 ms) plus
// the notice. gunlimit.c's gl_say and gearup13 both feed it.

namespace net::denynote {

    // Show a refusal notice. Returns true when it shows (the caller sends no plain line),
    // false when there are no widgets for it.
    bool Show(const char* msg, float secs);

    // ext ui_deny: one denied sound per 300 ms plus the refusal notice (the
    // panel, else the styled notification). A null / empty message only buzzes.
    void Deny(const char* msg);

    void Tick();       // ext FeatureDenynote

    // Session teardown / leave the match.
    void Reset();

}
