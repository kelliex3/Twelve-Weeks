#pragma once

#include <cstdint>

// stall_diag.c: whole-game stall detector. Answers WHERE the main thread sits
// while it does not tick:
//  - a > 200 ms gap between ticks logs one line with the main thread's CPU time
//    over the stall (cpu ~ 0 = blocked, cpu ~ N = busy), the page faults and what
//    the watchdog saw;
//  - a watchdog thread (40 ms) suspends the main thread during a > 250 ms stall,
//    reads RIP and a stack scan, resumes it, and logs module+off samples (up to
//    three per stall) - so a wait in d3d12 / the driver / the file system / a
//    mutex shows by module name;
//  - every script native is timed: > 30 ms logs "stall: dc_call ... took N ms"
//    (in engine::perf's DcCost).
// Always on. Opt out: t2r-no-stall-diag.txt. Log "stall:".
namespace gameplay::stall_diag {

    // Call at the top / bottom of the frame tick (Install starts the watchdog once).
    void TickBegin();
    void TickEnd();
    void Install();
    void Reset();

} // namespace gameplay::stall_diag
