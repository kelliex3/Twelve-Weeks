#pragma once

#include <cstdint>

// The injection half of the virtual pad (ext padinj_slot / Apply): queued button
// presses, held sticks and the melee block, applied to the engine Pad just
// before Joypad::Update copies it. Split from pad.cpp.

namespace engine::pad::apply {

    // From the Joypad::Update hook. `primary` = this call is for the learned joypad.
    void Apply(void* joypad, uint8_t* pad, uint64_t nowMs, bool primary);

    bool QueuePress(const char* name, int ms, bool blockable);
    void Stick(float lx, float ly, float rx, float ry, int ms, bool swap);
    void StickOff();
    bool SetBlock(const char* name, uint64_t untilMs);

    // The injection window queued presses / sticks / the block keep open.
    uint64_t ActivityUntil();
    void     ClearActivity();

    // Diagnostics owned by pad.cpp.
    bool StickFrame(float& lx, float& ly, float& rx, float& ry, bool& swap, uint64_t nowMs);
    bool BlockArmed(uint64_t nowMs, uint64_t mask);
    bool BotMeleeInjected(uint64_t mask);
    uint64_t BlockUntil();
    uint64_t BlockMask();
    bool     RawBlocked();

    uint32_t UpdatePrimary();
    uint32_t Applied();
    uint32_t StickApplied();

    // pad.cpp owns the install state and the learned joypad.
    bool Installed();
    bool HavePrimaryJoypad();

} // namespace engine::pad::apply
