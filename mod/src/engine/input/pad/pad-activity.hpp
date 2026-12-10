#pragma once

#include "engine/input/pad/pad.hpp"
#include "engine/input/pad/pad-act.hpp"

#include <cstdint>

// The real-input tracker of the virtual pad (ext padact + the Steam Input answer
// path), split from pad.cpp. The pure counting rules live in pad-act.hpp; this
// owns the live state, the published counters and the once-only log facts.
namespace engine::pad::track {

    // From the Joypad::Update hook, BEFORE any injection: one call on one
    // (joypad, Pad) source. `stick` is the four stick floats.
    void NotePad(void* joypad, const void* pad, uint64_t buttons,
                 const float stick[4], uint64_t nowMs);

    // From the Steam Input reader hook: one answer for a watched command.
    // `slots` is that watch's per-joypad baseline pair, or null when the command
    // is not watched. A changed answer counts as real input.
    void NoteSteamRead(void* joypad, activity::AnswerSlot (*slots)[2],
                       int answer, uint64_t nowMs);

    // The last real activity stamp (0 = none).
    uint64_t LastMs();

    // The AFK snapshot (steamHooked is filled by pad.cpp, which owns the hook).
    PadActivity Snapshot();

    // Drain the once-only log lines. `learnedJoypad` is the command reader's
    // learned joypad; `steamRva` is the Steam Input reader RVA (printed).
    void LogOnce(void* learnedJoypad, uint32_t steamRva);

} // namespace engine::pad::track
