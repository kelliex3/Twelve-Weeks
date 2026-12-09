#pragma once

#include <cstdint>

// ldcwatch.c: LevelDefCollection count watch (Plaza overflow diagnosis).
// The collection's fixed hash table (global at exe+0x360e590, table header at
// +0x5dd8) holds every package / level / character-part def; a Part I map's
// converted actor paks can overflow it ("Out of space in LevelDefCollection!").
// Once, after boot settles, the table is rebuilt at 14336 entries and every def
// re-inserted with the engine's own insert (probing order and bitmap stay the
// engine's). Opt-outs: t2r-no-ldc-grow.txt, and t2r-ldc-names.txt writes every
// def name at match load. Log "ldc:".
namespace gameplay::ldcwatch {

    inline constexpr uint32_t kNewCap = 14336u;   // LDC_NEW_CAP

    // Called every frame from boot (works before / after a match starts).
    void Tick();
    void Reset();

} // namespace gameplay::ldcwatch
