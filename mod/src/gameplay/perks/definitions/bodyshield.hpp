#pragma once

#include "../perk.hpp"

namespace gameplay {

    void BodyshieldPerkTick(float dt);

    inline constexpr Perk Bodyshield = {
        .id          = PerkId::BODYSHIELD,
        .name        = "BODYSHIELD",
        .description = "Press |gen:interact| behind or beside an enemy to grab them. "
                       "Choke them out, or aim to hold them as a human shield.",
        .icon        = "hud/player-upgrades/branches/player-upgrade-generic.png",
        .lpCost      = 4,
        .OnTick      = &BodyshieldPerkTick,
        .alwaysOn    = true,   // both grab participants run the state machines
    };
}
