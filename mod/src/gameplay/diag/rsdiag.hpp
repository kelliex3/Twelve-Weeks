#pragma once

// rsdiag.c: which render-settings REGIONS contain the camera, once a second in a
// match ("rsdiag:" lines). The region table is generated per map by
// tools/maps/gen_rsdiag.py into the private `rsdiag_regions.h`, gated here: with
// the table present the scan names every region holding the camera (priority
// order), its symbol and tonemap light range / set point / bloom, flags gated
// regions (SP story gating MP never switches), and logs a JUMP when the effective
// values change. Opt-out t2r-no-rsdiag.txt.
namespace gameplay::rsdiag {

    // The region table is present (rsdiag_regions.h was found at build time).
    bool HaveRegions() noexcept;

    // Once per second from boot (in a match).
    void Tick();
    void Reset();

} // namespace gameplay::rsdiag
