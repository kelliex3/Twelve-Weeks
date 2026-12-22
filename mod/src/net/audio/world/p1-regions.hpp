#pragma once

#include <cstdint>

// Part I Bookstore render-settings region replay (ext immersion.c
// ImmP1RegionsTick). Runs only while the Bookstore level is loaded; every
// region symbol is applied through override-render-settings while the camera
// is inside its volumes. rsdump reads Level() for its rs-level column.
namespace net::audio::p1_regions {

    // Per-frame, after the camera has settled.
    void Tick(uint64_t now);

    // Drop the envelopes when the level goes away.
    void Reset();

    // 0 while the Part I Bookstore level is loaded, -1 otherwise (rsdump).
    int Level();

    // Regions currently blended in (diagnostics).
    int ActiveCount();

} // namespace net::audio::p1_regions
