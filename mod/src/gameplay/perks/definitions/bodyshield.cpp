#include "bodyshield.hpp"

#include "gameplay/perks/bodyshield.hpp"

namespace gameplay {

    void BodyshieldPerkTick(float dt)
    {
        (void)dt;   // the owner keeps its own clock
        perks::bodyshield::Tick();
    }
}
