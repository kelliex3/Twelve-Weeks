#pragma once

#include <cstdint>

// The real device state the Update hook reads BEFORE any injection, and the
// raw readers built on it (ext ObserveReal / g_raw*). Split from pad.cpp so an
// injected press can never masquerade as player activity and the readers have
// one owner.
namespace engine::pad::raw {

    // One Joypad::Update call: copy the device's buttons / sticks and derive
    // the melee / dodge raw facts. Call before applying injection.
    void Observe(void* joypad, uint8_t* pad, uint64_t nowMs);

    bool LeftStick(float& x, float& y);   // the primary pad's real left stick (last 30 frames)
    bool Held(const char* name);          // a command's learned bit in the real button mask
    bool MeleeHeld();                    // real melee-attack bit
    uint32_t MeleePresses();              // real melee press edges
    bool DodgeHeld();                    // raw evade / dodge / evade-start bits

} // namespace engine::pad::raw
