#pragma once

#include <cstdint>

// levelcull.c: per-map runtime level hides for frame rate (re/perf-1116.md).
// Some loaded levels are never seen from inside the play box; they are hidden
// with the engine's own set-level-visible once the map's level is loaded, and
// re-asserted every 2 s. Only render visibility changes - the level stays
// loaded. Opt-out t2r-no-level-cull.txt. Log "level cull:".
namespace gameplay::levelcull {

    bool Off() noexcept;          // t2r-no-level-cull.txt

    // Every tick. `inMatch` = the match is running.
    void Tick(bool inMatch) noexcept;
    void Reset();

} // namespace gameplay::levelcull
