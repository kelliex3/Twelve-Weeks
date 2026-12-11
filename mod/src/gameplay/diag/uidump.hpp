#pragma once

// uidump.c: dev-only menu page dump (t2r-ui-dump.txt next to the exe).
//
// Whenever the top page of the menu or title stack changes (and on F6 while the
// game is focused), 800 ms later the gui2 trees are written to
// t2r-ui-dump-<n>.txt next to the exe, one widget per line, depth-first.
// Roots: the menu stack's top page ("anim-group"), the title stack's top page,
// then "canvas" (HUD + our own widgets). Each line carries the name, path id,
// vtable rva, alpha, screen rect, the engine getters' answers and the first
// 0x40 bytes after the vtable. Max 200 dumps per run, 8000 widgets per dump,
// depth 28. Nothing is installed in a release build.

namespace gameplay::uidump {

    void Tick();      // file opt-in, page-change / F6 triggers, the 800 ms due dump
    void Reset();

} // namespace gameplay::uidump
