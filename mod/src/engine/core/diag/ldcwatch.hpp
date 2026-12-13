#pragma once

#include <cstdint>

// LevelDefCollection count watch (Plaza overflow diagnosis).
// The collection's fixed hash table holds every package / level / character-part
// def; a Part I map's converted actor paks can overflow it ("Out of space in
// LevelDefCollection!"). Once, after boot settles, the table is rebuilt at
// kNewCap entries and every def re-inserted with the engine's own insert
// (probing order and bitmap stay the engine's). Opt-outs:
// t2r-no-ldc-grow.txt, and t2r-ldc-names.txt writes every def name at match
// load. Log "ldc:".
namespace engine::ldcwatch {

    // Rebuilt table capacity (the ext's LDC_NEW_CAP): 14336 = 224 * 64 entries,
    // a whole number of the occupancy bitmap's 64-bucket words.
    inline constexpr std::uint32_t kNewCap = 14336u;

    // Called every frame from boot (works before / after a match starts).
    void Tick();
    void Reset();

} // namespace engine::ldcwatch
