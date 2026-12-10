#pragma once

#include "engine/character/backpack-prop.hpp"

// The worn / held bag state of the TAB hand-off, split from backpack-prop.cpp:
// the 23-part table, its spinlock and the snapshot / hide / show swap. The
// enter / leave hooks drive it through these helpers; net/match/backpack reads
// the public accessors declared in backpack-prop.hpp.
namespace engine::backpack_prop::worn {

    void SnapshotIfNeeded(uint8_t* me);   // before the engine's enter
    void Hide(uint8_t* me);               // after it (the prop is out)
    void Show(uint8_t* me);               // leave / held leave
    void Reset();

} // namespace engine::backpack_prop::worn
