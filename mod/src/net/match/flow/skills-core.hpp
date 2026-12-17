#pragma once

#include <cstdint>

// Pure additions of tools/ext/skills.c on top of skill-sync-core.hpp.
namespace net::match::skills::core {

    inline constexpr uint64_t kSkTag = 0x4000000000000000ULL;   // SK_TAG
    inline constexpr int kMaxLp = 13;                           // 13 LP
    inline constexpr int kPickerRows = 33;                      // SK_PICKER_ROWS: 32 + BODYSHIELD (rows are SK ids 1..)
    inline constexpr int kMaxEquipped = 4;                      // 2013 four skills (+ native 4th)

    [[nodiscard]] inline constexpr uint64_t SkVal(int id, int lv) noexcept
    { return kSkTag | (static_cast<uint64_t>(id) << 40) | (static_cast<uint64_t>(lv) << 36); }

    // `box_mods_t` (skills.h / supplybox.c).
    struct BoxMods {
        int lucky = 0;
        float pistolAmmoMul = 1.0f; float longAmmoMul = 1.0f;
        int ammoRoundFix = 0; int craftBonus = 0;
        float meleeMul = 1.0f; float comebackMul = 1.0f; float healthPctBias = 0.0f;
    };

} // namespace net::match::skills::core
