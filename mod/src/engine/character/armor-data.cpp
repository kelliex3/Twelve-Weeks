// The armour-rig look data and its accessors (ext ARMOR_RIG_BASES /
// FACTION_LOOKS / FACTION_LOOKS_WINTER). Split from armor-rig.cpp so the tables
// read on their own; the per-body apply stays in the owner.

#include "engine/character/armor-rig.hpp"

#include "engine/core/config/exe_side.hpp"

namespace engine::armor_rig {

    namespace {

        const char* const kBase[kRigN] = {
            "scar-male-13", "scar-male-01", "scar-male-12", "scar-male-06",
            "scar-male-09", "scar-male-02",
            "militia-male-11-backpack", "militia-male-08-backpack",
            "militia-male-12-backpack",
            "militia-male-05-backpack", "militia-male-13-backpack",
            "militia-male-14-backpack",
            "scar-female-11", "scar-female-09", "militia-female-13-backpack",
            "militia-female-12-backpack",
        };

        // ext FACTION_LOOKS / FACTION_LOOKS_WINTER ([pool][idx]).
        const char* const kFactionLook[2][kFlN] = {
            { "scar-male-13", "scar-male-01", "scar-male-12", "scar-male-06",
              "scar-male-09", "scar-male-02", "scar-female-11", "scar-female-09" },
            { "militia-male-11-backpack", "militia-male-08-backpack",
              "militia-male-12-backpack", "militia-male-05-backpack",
              "militia-male-13-backpack", "militia-male-14-backpack",
              "militia-female-13-backpack", "militia-female-12-backpack" },
        };
        const char* const kFactionWinter[2][kFlN] = {
            { "scar-winter-13", "scar-winter-01", "scar-winter-12", "scar-winter-06",
              "scar-winter-09", "scar-winter-02", "scar-winter-f11", "scar-winter-f09" },
            { "wlf-winter-01", "wlf-winter-02", "wlf-winter-03", "wlf-winter-05",
              "wlf-winter-13", "wlf-winter-14", "wlf-winter-f13", "wlf-winter-f12" },
        };

    } // namespace

    const char* Base(int i)
    {
        return (i >= 0 && i < kRigN) ? kBase[i] : nullptr;
    }

    const char* FactionLook(int pool, int idx)
    {
        return (pool >= 0 && pool < 2 && idx >= 0 && idx < kFlN) ? kFactionLook[pool][idx] : nullptr;
    }

    const char* FactionWinter(int pool, int idx)
    {
        return (pool >= 0 && pool < 2 && idx >= 0 && idx < kFlN) ? kFactionWinter[pool][idx] : nullptr;
    }

    bool FactionLooksOn()
    {
        return engine::exe_side::Exists("t2r-faction-looks.txt") ? true : false;
    }

} // namespace engine::armor_rig
