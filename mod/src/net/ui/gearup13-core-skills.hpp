#pragma once

// Skills: the 2013 pin set and the encoded skill value.
// Part of gearup13-core.hpp; include that umbrella header, not this file directly.

namespace net::ui::gearup13::core {


    inline constexpr int      kVisibleRows = 7;
    inline constexpr int      kClassCount  = 8;
    inline constexpr int      kCustom      = 6;
    inline constexpr int      kCustomMax   = 12;
    inline constexpr int      kFirstExtra  = kCustom + kClassCount; // loadout index of created slot 7
    inline constexpr int      kSlots       = 7;
    inline constexpr int      kOptRows     = 9;
    inline constexpr int      kLpTotal     = 13;
    inline constexpr int      kMaxOptions  = 80;
    inline constexpr int      kNameMax     = 20;
    inline constexpr int      kNameBytes   = 38;
    inline constexpr int      kSkillCount  = 34;      // SK_NONE + 32 + BODYSHIELD (skills.h)
    inline constexpr uint32_t kEmptyRow    = 0xffffffffu;
    inline constexpr uint64_t kSkillTag    = 0x4000000000000000ULL;

    struct SkillDef {
        uint8_t nlv = 0;
        uint8_t cost[3] = {};
        uint8_t avail = 0;
    };

    // ---- the encoded 2013 skill value (skills.h SK_V / sk_norm) -----------------
    constexpr uint64_t SkillValue(int id, int lv) noexcept
    {
        return id > 0 && lv > 0
            ? kSkillTag | (static_cast<uint64_t>(id) << 40) | (static_cast<uint64_t>(lv) << 36)
            : 0;
    }
    constexpr int SkillId(uint64_t v) noexcept
    {
        const int id = static_cast<int>((v >> 40) & 0xff);
        return (v & kSkillTag) && id > 0 && id < kSkillCount ? id : 0;
    }
    constexpr int SkillLevel(uint64_t v) noexcept
    {
        return (v & kSkillTag) ? static_cast<int>((v >> 36) & 0xf) : 0;
    }
    // ext skills.c sk_legacy / sk_norm: winmm's old skill bits must still be
    // readable from a saved loadout. Exact values, so an unrelated bit pattern
    // can never turn into a skill the player never picked.
    constexpr uint64_t SkillLegacy(uint64_t v) noexcept
    {
        switch (v) {
        case 0x001: return SkillValue(8, 1);   // HAWK-EYED
        case 0x002: return SkillValue(11, 2);  // HEAD HUNTER
        case 0x004: return SkillValue(6, 3);   // SHARP EARS
        case 0x008: return SkillValue(21, 1);  // AGILITY
        case 0x010: return SkillValue(12, 1);  // MARATHON RUNNER
        case 0x020: return SkillValue(11, 1);  // STEADY HANDS
        case 0x040: return SkillValue(12, 1);  // ADRENALINE (not in 2013)
        case 0x080: return SkillValue(10, 1);  // FIRST AID TRAINING
        case 0x200: return SkillValue(13, 1);  // COLLECTOR
        default:    return 0;
        }
    }
    inline uint64_t SkillNorm(uint64_t v) noexcept
    {
        const uint64_t norm = v && !(v & kSkillTag) ? SkillLegacy(v) : v;
        return SkillLevel(norm) ? norm : 0;
    }

} // namespace net::ui::gearup13::core
