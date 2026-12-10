#pragma once

#include "engine/character/backpack-prop.hpp"

#include <cstdint>

// The few owner facts the split backpack modules need. Not public API.
namespace engine::backpack_prop::detail {

    // Is this the backpack controller of our player? `meOut` gets the player.
    bool OwnCtrl(uint8_t* ctrl, uint8_t** meOut);

    // Inside our EnterBackpack vtable hook.
    bool InEnter();

} // namespace engine::backpack_prop::detail
