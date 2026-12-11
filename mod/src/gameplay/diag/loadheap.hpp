#pragma once

#include <cstdint>

// loadheap.c: the level heaps' figures in the log - pages in use and peaks for
// the level heap and the PSO pre-loading heap, plus the render-buffer heap's
// counters and mapped region. The heap objects are engine globals (same build as
// the ext); everything is read with pointer validation and logged only.
//
// `t2r-memmap.txt` style opt-outs are not part of this module (it is always on,
// as the ext); `.t2rlh` in our own module reports the level-heap patch state.
namespace gameplay::loadheap {

    // One heap report (start state, a new high, or a crash note).
    void Note(const char* why);
    // Every frame (10 Hz heap probe, 2 Hz render-buffer probe internally).
    void Tick();
    void Reset();

} // namespace gameplay::loadheap
