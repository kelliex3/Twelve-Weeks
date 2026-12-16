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
    // The keys the mod names, in the engine's own idiom (the values are the
    // engine's virtual-key codes). Dynamic keys stay an int.
    enum Key : int {
        kT = 0x54,   // the letter T
        kNone = 0,
        kLButton = 0x01,
        kRButton = 0x02,
        kMButton = 0x04,
        kXButton1 = 0x05,
        kXButton2 = 0x06,
        kBack = 0x08,
        kTab = 0x09,
        kReturn = 0x0d,
        kShift = 0x10,
        kControl = 0x11,
        kMenu = 0x12,
        kCapital = 0x14,
        kEscape = 0x1b,
        kSpace = 0x20,
        kPrior = 0x21,
        kNext = 0x22,
        kEnd = 0x23,
        kHome = 0x24,
        kLeft = 0x25,
        kUp = 0x26,
        kRight = 0x27,
        kDown = 0x28,
        kInsert = 0x2d,
        kDelete = 0x2e,
        kLWin = 0x5b,
        kRWin = 0x5c,
        kNumpad0 = 0x60,
        kNumpad1 = 0x61,
        kNumpad9 = 0x69,
        kF1 = 0x70,
        kF8 = 0x77,
        kF9 = 0x78,
        kF10 = 0x79,
        kF24 = 0x87,
        kNumlock = 0x90,
        kScroll = 0x91,
        kLShift = 0xa0,
        kRShift = 0xa1,
        kLControl = 0xa2,
        kRControl = 0xa3,
        kLMenu = 0xa4,
        kRMenu = 0xa5,
        kOem1 = 0xba,
        kOemPlus = 0xbb,
        kOemComma = 0xbc,
        kOemMinus = 0xbd,
        kOemPeriod = 0xbe,
        kOem2 = 0xbf,
        kOem3 = 0xc0,
        kOem4 = 0xdb,
        kOem5 = 0xdc,
        kOem6 = 0xdd,
        kOem7 = 0xde,
    };

    bool KeyDown(int virtualKey);   // high bit of GetAsyncKeyState, false when unfocused
    // The key's toggle state (caps lock): the high bit of GetKeyState.
    bool KeyToggled(int virtualKey);

    // The cursor in 3840x2160 canvas units (the centred 16:9 box of the client area),
    // only while our window is focused. Port of the ext's UiCursorCanvas.
    bool CursorCanvas(float* x, float* y);

}
