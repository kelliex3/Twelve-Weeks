#pragma once

// Native owner of the ext's female effort-SID feed (t2r-ext.c fem_effort_sid).
// The pure pick / no-repeat / look-voice rules and the generated line table
// have their own headers; this is the seam the execution audio owners call.
//
// Ticks are not needed (the pick is lazy and keeps its own wheel); Reset()
// belongs in boot::FrameTick()'s match-reset path via net-replication.cpp.

#include "net/audio/vox/vox-effort-core.hpp"

#include <cstdint>

namespace net::audio::effort {

    // Female speaker of `ent`: its own authored effort take, or 0 when the
    // body is male / unknown / the generated table is not built. Callers keep
    // their existing engine effort-event fallback on 0.
    uint64_t EffortSid(uint64_t ent, core::Kind kind) noexcept;

    // Play a melee effort line on `ent`: the `say` native with
    // [body][vox][2][0], the vox swapped for a female speaker's own take
    // (EffortSid). The ext's dm_say without the log. Returns the native's answer.
    uint64_t SayEffort(uint64_t ent, const char* vox, core::Kind kind) noexcept;

    void Reset() noexcept;

}
