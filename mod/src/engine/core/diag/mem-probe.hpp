#pragma once

#include <cstdint>

// mem_probe.c: the "mem:" line every 10 s in a match (+ at match start / end):
// working set, private bytes, commit, page faults and the DXGI VRAM budget /
// usage. Also the own-resource summary (handles / GDI / USER / threads) at each
// match start / end.
//
// The ext's perf-report (op 0xCA) and perf30 line depend on its whole perf
// instrumentation, which this checkout does not have; they are not part of
// this port. No toggles (release and dev builds).
namespace engine::mem_probe {

    // The current DXGI local VRAM usage / budget, for diagnostics that write
    // their own report (rsdump). `ok` is false until the probe is up.
    struct VramNow {
        std::uint64_t used = 0;
        std::uint64_t budget = 0;
        bool ok = false;
    };
    VramNow VramState() noexcept;

    // Per frame from boot.
    void Tick();
    void Reset();

} // namespace engine::mem_probe
