#pragma once

#include "sid/sid.hpp"
#include "engine/types/process.hpp"

#include <cstdint>

// One body's engine-level identity / pose snapshot, shared by diagnostics.
// Everything here is a read of state the engine already owns; a consumer that
// wants more (coat props, paired-move context, ...) layers it on top.
namespace engine::body {

    struct Snapshot {
        StringId64     handle = 0;
        engine::types::Process* process = nullptr;
        float          world[8] = {};           // position xyz + rotation xyzw
        float          pelvisOverRoot = -1.0f;  // < 0 = no pelvis locator
        int            drawControlByte = -1;    // draw control +0x48, -1 = none
        int            visibleMeshes = -1;      // -1 = no draw control
        int            meshCount = 0;
        bool           valid = false;           // process world read succeeded and is finite

        explicit operator bool() const noexcept { return valid; }
    };

    // `handle` is SID("player") or a puppet handle. Reads the process, its world
    // transform, the pelvis height over the root and the draw control's
    // visibility figures. Never writes engine state.
    Snapshot Read(StringId64 handle) noexcept;

} // namespace engine::body
