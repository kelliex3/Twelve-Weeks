#pragma once

#include <cstdint>

// The 2013 Factions skill table: ids, levels, LP costs and availability.
//
// Single source for both consumers that used to carry their own copy:
//   gameplay/perks/skill-sync-core.hpp  (the peer skill feed / picker)
//   net/ui/gearup13-core-skills.hpp      (the GEAR UP page)
// The values are on the wire, so do not renumber them.
namespace gameplay::perks::skill_table {

inline constexpr uint64_t kSkTag = 0x4000000000000000ULL;   // SK_TAG
inline constexpr int      kSkillCount = 34;     // ext SK_COUNT (SK_NONE + 32 + BODYSHIELD)

// ext skills.h enum. The values are on the wire, so do not renumber them.
enum Skill : uint8_t {
    kNone = 0,
    kZoom = 1, kExplo, kReviver, kBrawler, kCovert, kEars, kStrat,
    kHawk, kCrafter, kFat, kSharp, kMarathon, kCollector,
    kExec = 14, kDmgMark, kGunslinger, kBomb, kScav, kAware, kFort,
    kAgility, kLoneWolf, kSecond, kJack, kLucky, kLethal,
    kRiposte = 27, kGrip, kBlade, kHeavy, kSteady, kFootwork,
    kBodyShield                    // appended: keeps every earlier id on the wire
};


// ext SK[]: {number of levels, LP cost per level, level-availability bits}.
struct Def {
    uint8_t nlv = 0;
    uint8_t cost[3] = { 0, 0, 0 };
    uint8_t avail = 0;
};

inline constexpr Def kSkills[kSkillCount] = {
    {},                                   // SK_NONE
    { 2, { 1, 2 }, 3 },                   // SK_ZOOM
    { 2, { 1, 3 }, 3 },                   // SK_EXPLO
    { 3, { 1, 3, 4 }, 7 },                // SK_REVIVER
    { 2, { 2, 3 }, 3 },                   // SK_BRAWLER
    { 3, { 2, 4, 5 }, 7 },                // SK_COVERT
    { 3, { 1, 2, 3 }, 7 },                // SK_EARS
    { 3, { 1, 4, 5 }, 7 },                // SK_STRAT
    { 3, { 2, 3, 4 }, 7 },                // SK_HAWK
    { 3, { 2, 4, 6 }, 7 },                // SK_CRAFTER
    { 3, { 2, 4, 6 }, 7 },                // SK_FAT
    { 3, { 2, 4, 5 }, 7 },                // SK_SHARP
    { 2, { 1, 3 }, 3 },                   // SK_MARATHON
    { 2, { 3, 5 }, 3 },                   // SK_COLLECTOR
    { 3, { 1, 3, 4 }, 7 },                // SK_EXEC
    { 2, { 2, 4 }, 3 },                   // SK_DMGMARK
    { 2, { 2, 4 }, 3 },                   // SK_GUNSLINGER
    { 3, { 2, 3, 5 }, 7 },                // SK_BOMB
    { 3, { 2, 4, 5 }, 7 },                // SK_SCAV
    { 2, { 1, 3 }, 3 },                   // SK_AWARE
    { 2, { 1, 3 }, 3 },                   // SK_FORT
    { 2, { 2, 4 }, 3 },                   // SK_AGILITY
    { 2, { 2, 3 }, 3 },                   // SK_LONEWOLF
    { 2, { 1, 2 }, 3 },                   // SK_SECOND
    { 2, { 5, 10 }, 3 },                  // SK_JACK
    { 3, { 2, 3, 4 }, 7 },                // SK_LUCKY
    { 2, { 2, 3 }, 3 },                   // SK_LETHAL
    { 2, { 2, 3 }, 3 },                   // SK_RIPOSTE
    { 2, { 2, 3 }, 3 },                   // SK_GRIP
    { 2, { 1, 3 }, 3 },                   // SK_BLADE
    { 2, { 2, 6 }, 3 },                   // SK_HEAVY
    { 2, { 1, 2 }, 3 },                   // SK_STEADY
    { 3, { 2, 4, 6 }, 7 },                // SK_FOOTWORK
    { 3, { 4, 6, 8 }, 7 },                // SK_BODYSHIELD (tools/ext/skills_bodyshield.h)
};

    [[nodiscard]] inline constexpr uint64_t SkVal(int id, int lv) noexcept
    { return kSkTag | (static_cast<uint64_t>(id) << 40) | (static_cast<uint64_t>(lv) << 36); }


inline constexpr bool Valid(int id, int lv) noexcept
{
    return id > 0 && id < kSkillCount && lv >= 1 && lv <= kSkills[id].nlv;
}


} // namespace gameplay::perks::skill_table
