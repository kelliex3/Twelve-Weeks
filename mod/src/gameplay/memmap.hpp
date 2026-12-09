#pragma once

// memmap.c: once-per-match virtual-memory summary of THIS process, gated by
// t2r-memmap.txt (absent = nothing runs, zero cost). Answers what the "private"
// commit is made of (engine arena, GPU driver write-combine blocks, plain RW
// heaps) and how much is resident. The walk runs on a short-lived worker thread
// and never touches the engine.
namespace gameplay::memmap {

    // Per frame from boot. Labels: "menu" (~60 s after boot, outside a match),
    // "match+45s" (45 s into each match), "match end".
    void Tick();
    void Reset();

} // namespace gameplay::memmap
