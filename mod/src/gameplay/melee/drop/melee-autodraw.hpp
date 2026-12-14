#pragma once

#include <cstdint>

// melee_autodraw.c (v5-mdraw): meleeing an enemy that has a melee weapon but
// does not have it out puts them in a 'selected melee weapon' anim.
// Transcribed to native engine conventions; not verified.
namespace gameplay::melee_autodraw {

    inline constexpr uint64_t kQuietMs    = 4000; // MAD_QUIET_MS: no trigger = engagement over
    inline constexpr uint64_t kWaitMs     = 1500; // MAD_WAIT_MS: request dropped when gates stay closed
    inline constexpr int      kVerifyT60  = 48;   // MAD_VERIFY_T60: 0.8 s for the animated draw, then instant

    // TRIGGER 1: a duel partner's ENGAGE / SWING. TRIGGER 2: a melee blow reached us.
    // Only melee weapons (knife / unarmed / melee-table), dmg < 150, w != 0.
    void Note(int slot, const char* why);            // mad_note
    void NoteHit(uint32_t slot, uint64_t w, float dmg); // mad_note_hit

    // mad_drawing: a melee press waits for the draw (<= 2.5 s, hand not ready).
    bool Drawing();

    void Tick();    // mad_tick
    void Reset();   // mad_reset

    // v5-pickstow: a carried, never-drawn melee item is shown and holstered / drawn.
    void PickStow(); // pickstow_tick

} // namespace gameplay::melee_autodraw
