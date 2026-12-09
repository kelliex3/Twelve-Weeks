#pragma once

// Native owner of voxchar (ported from tools/ext/voxchar.c): a player body
// whose head has no voice gets its faction's voice group.
//
// No new wire message: every controller is judged locally from engine state
// already on this client. boot::ExtLoaded() yields every public entry while the
// legacy ext is loaded. The hook installs once after engine::frame::Count() >= 3
// and stays installed; Reset() clears pending state only.

#include <cstdint>

namespace net::audio::voxchar {

    void Tick(uint64_t nowMs);
    void Reset();

    // The owner process of a VoxController (the ext's vch_owner: the handle at
    // +0x50 -> [+8] with the generation check at +0x58 / process +0x94).
    // 0 = unreadable / stale. Shared with the lipsync owner.
    uintptr_t OwnerOf(uintptr_t ctl);

} // namespace net::audio::voxchar
