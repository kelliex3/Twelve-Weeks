#pragma once

// p1_fire_flicker.c - the flicker of the Part I Bookstore fire-barrel lights.
//
// The build (tools/part1/p1_fires.py) appends the Forest trash can's point
// light record twice to the LIGHT_TABLE_1 of hun-checkpoint-bookstore.pak.
// The donor's animated graph cannot move into the Part I pak, so the mod writes
// the same flicker into the runtime point records the renderer reads.
//
// Every frame in a match (with the Bookstore level loaded) the region-manager
// walk finds the level object whose runtime light table 0 holds the two fire
// records, then writes their intensity. Opt-out t2r-no-p1-fire-flicker.txt.
namespace gameplay::p1_fire_flicker {

    void Tick(bool inMatch);
    void Reset();

} // namespace gameplay::p1_fire_flicker
