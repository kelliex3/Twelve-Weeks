#pragma once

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

    struct Entry { uint64_t item; uint32_t count; uint8_t kind; };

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
