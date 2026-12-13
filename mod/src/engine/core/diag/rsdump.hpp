#pragma once

// rsdump: the full render-settings logger for the Bookstore lighting A/B
// (from rsdump.c).
//
// Every 500 ms in a match it writes the live value of all 1234 keys Part I
// registers (1059 float, 175 int) to its own `t2r-rsdump.txt` next to the exe,
// never through the log: the changed keys since the previous sample, and every
// key at the first sample and then every 10 s. The header carries the camera,
// VRAM usage / budget and the Part I region level.
//
// The key table is the private generated `rsdump_keys.h`, gated with
// `__has_include`. Dev and release (release needs t2r-rsdiag.txt). Opt-out
// t2r-no-rsdump.txt.
namespace engine::rsdump {

    void Tick(bool inMatch);
    void Reset();

} // namespace engine::rsdump
