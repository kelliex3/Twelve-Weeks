#pragma once

#include <cstdint>

// Native sprint meter (ext skills.c sk_sprint_meter): the 2013 limited sprint
// derived from the player's horizontal speed, with the Marathon Runner and
// clan-food modifiers. On exhaustion it books the clan perk use (the stamina
// perk's owner) and switches the sprint type to "run".
namespace net::match::sprint_meter {

    void Tick();     // once per frame
    void Reset();

    float Stamina() noexcept;      // 0..1 (diagnostics)
    bool  Exhausted() noexcept;

} // namespace net::match::sprint_meter
