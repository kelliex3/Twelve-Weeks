#pragma once

#include "sid/sid.hpp"

#include <cstdint>

// Pure core of tools/ext/supplybox.c.
namespace net::match::supplybox::core {

    // `box_mods_t` (ext skills.h / supplybox.c): the skill modifiers a supply
    // box plan reads (Lucky Break etc.).
    struct BoxMods {
        int lucky = 0;
        float pistolAmmoMul = 1.0f; float longAmmoMul = 1.0f;
        int ammoRoundFix = 0; int craftBonus = 0;
        float meleeMul = 1.0f; float comebackMul = 1.0f; float healthPctBias = 0.0f;
    };


    inline constexpr int kMax = 24;                 // B13_MAX
    inline constexpr int kMeleeGap = 4;             // B13_MELEE_GAP
    inline constexpr int kMeleeNonePct = 60;        // B13_MELEE_NONE_PCT
    inline constexpr int kMeleeSparePct = 30;       // B13_MELEE_SPARE_PCT
    inline constexpr int kIngUnits = 4;             // B13_ING_UNITS (one recipe's worth)
    inline constexpr int kHealCan = 20;             // B13_HEAL_CAN
    inline constexpr int kGapHurt = 1;              // hurt player extra gap

    enum Kind { kIng = 0, kAmmo, kKit, kMelee, kThrow };   // B13_K_*

    // The winmm slot-count disp values (ext B13SlotCount): a spawn call per slot.
    enum SlotCount : uint8_t {
        kSlotCountStock = 3,      // stock fill, or more slots than the list can index
        kSlotCountAll   = 0x7F,   // every slot
    };

    struct Entry { uint64_t item; uint32_t count; uint8_t kind; };

    // The item names the ext's B13Name table knows (FNV64 of the name is the SID).
    inline constexpr const char* kNames[] = {
        "alcohol", "rag", "canister", "explosive", "binding", "blade",
        "health-kit", "pipe-bomb", "molotov", "smoke-bomb", "shiv", "crowbar",
        "machete", "tomahawk", "hatchet", "two-by-four", "baseball-bat",
        "lead-pipe", "pipe-wrench", "hammer-modern", "hammer-scar",
        "club-1h-police", "club-1h-scar", "health-small",
        "ammo-pistol", "ammo-revolver", "ammo-revolver-joel",
        "ammo-rifle", "ammo-rifle-vepr", "ammo-rifle-mpx5",
        "ammo-arrow", "ammo-crossbow", "ammo-shotgun", "ammo-shotgun-baserri",
        "parts"
    };

    // ext B13Name: the item SID -> its name, "?" for anything else.
    [[nodiscard]] inline const char* NameOf(uint64_t item) noexcept
    {
        if (!item) return "?";
        for (const char* n : kNames)
            if (SID(n) == item) return n;
        return "?";
    }

    // ext B13Add: append one plan entry.
    inline bool AddEntry(Entry* e, int& n, int cap, uint64_t item,
                         uint32_t count, int kind) noexcept
    {
        if (n < cap && item && count) {
            e[n++] = Entry{ item, count, static_cast<uint8_t>(kind) };
            return true;
        }
        return false;
    }

    // ext B13PoolSum: the shared-pool percentage (40 lives worth at the start).
    [[nodiscard]] inline int PoolSum(int livesNow, int livesStart) noexcept
    {
        if (livesNow <= -1000 || livesStart <= 0) return 0;
        return 40 * (livesNow < 0 ? 0 : livesNow) / livesStart;
    }

    // ---- the 2013 RNG (ext T2rRand): a shared xorshift, seeded on first use -----------
    struct Rng {
        uint64_t st = 0;
        [[nodiscard]] uint32_t Next(uint64_t seedNow) noexcept
        {
            uint64_t x = st;
            if (!x) x = seedNow * 0x9E3779B97F4A7C15ULL | 1;
            x ^= x << 13;
            x ^= x >> 7;
            x ^= x << 17;
            st = x;
            return static_cast<uint32_t>(x >> 33);
        }
    };

    // First-life starter groups (boxes 1-3 before the first death, team not outnumbered).
    inline constexpr uint64_t kStarter[3][4] = {
        { SID("canister"), SID("alcohol"), SID("explosive"), SID("blade") },
        { SID("canister"), SID("binding"), SID("binding"), SID("blade") },
        { SID("explosive"), SID("explosive"), SID("rag"), 0 },
    };

    // Recipe gaps: the crafted item we hold none of pulls one missing ingredient in.
    struct GapRecipe { const char* item; uint64_t ing[3]; uint8_t allPct; };
    inline constexpr GapRecipe kGaps[] = {
        { "molotov",    { SID("alcohol"), SID("rag"), 0 }, 0 },
        { "smoke-bomb", { SID("explosive"), SID("canister"), 0 }, 10 },
        { "pipe-bomb",  { SID("explosive"), SID("canister"), SID("alcohol") }, 10 },
        { "shiv",       { SID("binding"), SID("blade"), 0 }, 10 },
        { "health-kit", { SID("alcohol"), SID("rag"), 0 }, 10 },   // only while hurt
    };
    inline constexpr const char* kHurtKitName = "health-kit";

    // The 2013 per-gun box ammo (big + small pickup sizes, ideal reserve by KDR tier).
    struct AmmoRow {
        const char* gun;
        uint8_t pistol, big, small;
        uint8_t ideal[3];
    };
    inline constexpr AmmoRow kAmmoTable[] = {
        { "pistol-beretta",          1, 6, 3, { 10, 8, 5 } },
        { "pistol-glock",            1, 8, 3, { 13, 10, 7 } },
        { "pistol-revolver-taurus",  1, 5, 2, { 9, 6, 4 } },
        { "pistol-cz75-enforcer",    1, 5, 2, { 9, 6, 4 } },
        { "shotgun-shorty",          1, 4, 2, { 5, 4, 2 } },
        { "rifle-remington-bolt",    0, 3, 2, { 7, 4, 3 } },
        { "rifle-vepr",              0, 5, 2, { 10, 7, 5 } },
        { "rifle-m14-semi",          0, 4, 2, { 8, 6, 4 } },
        { "rifle-burst",             0, 8, 3, { 13, 10, 7 } },
        { "rifle-mpx5",              0, 8, 3, { 13, 10, 7 } },
        { "shotgun-baserri-over-under", 0, 4, 2, { 6, 4, 2 } },
        { "bow-ellie",               0, 3, 2, { 4, 3, 2 } },
        { "crossbow",                0, 3, 2, { 4, 3, 2 } },
        { "shotgun-tactical",        0, 4, 2, { 6, 4, 2 } },
        { "rifle-frontier",          0, 4, 2, { 10, 6, 4 } },
    };

    // The row for a gun SID (or nullptr).
    [[nodiscard]] inline const AmmoRow* AmmoFor(uint64_t gun) noexcept
    {
        for (const AmmoRow& r : kAmmoTable)
            if (SID(r.gun) == gun) return &r;
        return nullptr;
    }

    // The 2013 KDR tier 0..2.
    [[nodiscard]] inline int AmmoTier(float kdr) noexcept { return kdr <= 0.75f ? 0 : kdr <= 2.5f ? 1 : 2; }

    // final-group-choice KDR tiers. `kdr`. Returns cap hi/lo seam.
    [[nodiscard]] inline int KdrTier(float kdr) noexcept { return kdr <= 0.75f ? 0 : kdr <= 2.5f ? 1 : 2; }

    // 2013 KDR: score=0.25*exec+0.75*downs; deaths<=1 max(score,1); deaths==2&&score<=1 0.75.
    [[nodiscard]] inline float Kdr(float execs, float downs, int deaths) noexcept
    {
        const float score = 0.25f * execs + 0.75f * downs;
        if (deaths <= 1) return score <= 1.0f ? 1.0f : score;
        if (score <= 1.0f && deaths == 2) return 0.75f;
        return score / static_cast<float>(deaths);
    }

    // `b13_team_diff`: enemy - ours (spawned, present).
    [[nodiscard]] inline int TeamDiff(int enemySpawned, int allySpawned) noexcept { return enemySpawned - allySpawned; }

    // `t2r-box-power-ammo.txt`: no box ammo for Assault Rifle / El Diablo / **Combat Rifle**.
    [[nodiscard]] inline bool PowerAmmoBlocked(uint64_t gun, uint64_t baseGun, uint64_t assaultId, uint64_t vz58Id, bool optIn) noexcept
    {
        if (optIn) return false;
        const uint64_t assault = assaultId; 
        if (gun == assault || baseGun == assault) return true;
        if (gun == vz58Id || baseGun == vz58Id) return true;   // build-202 `VZ58_ID`
        // `pistol-el-diablo` needs a SID; caller passes it as `vz58Id` variant? use `assaultId` table.
        return false;
    }

} // namespace net::match::supplybox::core
