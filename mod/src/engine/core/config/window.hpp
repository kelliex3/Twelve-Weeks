#pragma once

#include <cstdint>

// Ported from tools/ext/t2r-ext.c's GameFocused() and the GetLastInputInfo use in
// tools/ext/afk.c. Two OS-level input facts a feature needs when it wants to know
// whether the *player* (not the game) is idle:
//
//   Focused()        our process owns the foreground window. Alt-tabbed into a
//                    browser counts as idle in the game, exactly like the ext.
//   LastInputTick()  the session's last keyboard / mouse input tick (keys, clicks,
//                    raw mouse movement) from GetLastInputInfo. A caller keeps the
//                    previous value and treats a change as input; it is only input
//                    while Focused() is true (the ext's rule).

namespace engine::window {

    // Win32 key-state bitfields: one byte per key in GetKeyboardState, and the
    // high bit of GetAsyncKeyState's answer.
    inline constexpr uint8_t  kKeyDownBit    = 0x80;  // the key is down
    inline constexpr uint8_t  kKeyToggledBit = 0x01;  // CAPS LOCK / NUM LOCK latched
    inline constexpr uint16_t kAsyncDownBit  = 0x8000;

    // Win32 virtual-key conventions: a VK is a byte, 0xFF means "none", and an
    // extended key (E0 prefix) adds 0xE000 to its scan code.
    inline constexpr int      kVkMask       = 0xFF;
    inline constexpr int      kVkNone       = 0xFF;
    inline constexpr uint32_t kScanExtended = 0xE000;

    // VK -> base scan code (0 when unmapped).
    uint32_t ScanCode(int virtualKey);

    // ext GameFocused: the foreground window belongs to this process.
    bool Focused();

    // GetLastInputInfo().dwTime into *out. false = the call failed (leave the caller's
    // stored tick alone). The value is ms since boot, so 0 is only meaningful at boot.
    bool LastInputTick(uint32_t* out);

    // Raw key / mouse state for menu features that need keys the joypad command layer
    // does not expose (the ext's GetAsyncKeyState use in modepick / gearup / friends13).
    // The caller derives an edge from Down() with its own held bit.
    bool KeyDown(int virtualKey);   // high bit of GetAsyncKeyState, false when unfocused

    // The cursor in 3840x2160 canvas units (the centred 16:9 box of the client area),
    // only while our window is focused. Port of the ext's UiCursorCanvas.
    bool CursorCanvas(float* x, float* y);

}
