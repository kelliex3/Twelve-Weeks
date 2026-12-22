#pragma once

#include <cstdint>
#include <cstring>

// melee_duel_pin.c pure rules (the PIN sequence of the MP melee DUEL).
// Tables `mduel_pins.h` (tools/mv3/gen_duel_pins.py). Opt-out `t2r-no-duel-pin.txt`.
//
// A duel blow that lands with a wall / low cover behind the victim pushes the
// victim into the surface and starts a PIN: the attacker's next melee presses
// play SP's wall combo. This header holds the pure rules read from the
// reference (windows, set selection, pair classification, borrow, damage
// class, message ops). This header stays pure: the engine owner (QTE judging,
// pair start, escape, weapon stow, finisher hook) lives in melee-duel-pin.cpp,
// -pair.cpp and -rows.cpp, which supply the duel / ctxdown / psync / pad state.
//
// Not runtime-verified.

namespace gameplay::melee_duel_pin::core {

    // ext MDU_* sets (same values as ctxdown-rows/mduel_moves.h)
    enum Set : int { kFist = 0, k1HBlunt = 1, k1HBlade = 2, k2H = 3, kKnife = 4, kSetCount = 5 };

    // ---- shipped tuning -------------------------------------------------------------
    inline constexpr int      kWinNewMs     = 290;   // MPN_WIN_NEW_MS
    inline constexpr int      kWinOldMs     = 480;   // t2r-pin-win-ps27.txt
    inline constexpr int      kLateMs       = 150;   // MPN_LATE_MS
    inline constexpr int      kGraceMs      = 30;    // MPN_GRACE_MS
    inline constexpr int      kEscCoolMs    = 8000;  // MPN_ESC_COOL_MS
    inline constexpr int      kNextMs       = 330;   // MPN_NEXT_MS
    inline constexpr int      kPressWaitMs  = 1500;  // MPN_PRESS_WAIT_MS
    inline constexpr int      kAfterMs      = 1200;  // MPN_AFTER_MS
    inline constexpr int      kBurnMs       = 300;   // MPN_BURN_MS
    inline constexpr int      kLockMs       = 250;   // MPN_LOCK_MS
    inline constexpr int      kRingNewMs    = 200;   // MPN_RING_NEW_MS
    inline constexpr int      kRingOldMs    = 330;   // t2r-pin-win-ps27.txt
    inline constexpr int      kMaxBlows     = 5;     // MPN_MAXB
    inline constexpr float    kVicMax       = 2.0f;  // MPN_VIC_MAX
    inline constexpr float    kAttMax       = 1.0f;  // MPN_ATT_MAX

    // MSG_MEX pin ops (duel family).
    inline constexpr uint8_t  kOpBlow       = 8;     // MDPO_BLOW {id, win_ms lo, hi}
    inline constexpr uint8_t  kOpEsc        = 9;     // MDPO_ESC {id, rel_ms lo, hi}
    inline constexpr uint8_t  kOpEnd        = 10;    // MDPO_END
    inline constexpr uint8_t  kOpByst       = 7;     // MDPO_BYST (bystander windup)

    // ---- windows --------------------------------------------------------------------
    inline int WinMs(bool old) { return old ? kWinOldMs : kWinNewMs; }   // MPN_WIN_MS
    inline int RingMs(bool old) { return old ? kRingOldMs : kRingNewMs; } // MPN_RING_MS

    // `mpn_ring_at`: the prompt shows for the last ring+grace before the contact,
    // never before the QTE opened. `ironWin(base)` = Iron Grip extension (x1.5).
    inline uint64_t RingAt(uint64_t open, uint64_t end, int ringMs, int graceMs,
                           int ironPct = 100) noexcept
    {
        const uint64_t span = static_cast<uint64_t>(ringMs) * static_cast<uint64_t>(ironPct) / 100u +
                              static_cast<uint64_t>(graceMs);
        const uint64_t r = end > span ? end - span : 0;
        return r < open ? open : r;
    }

    // A press is valid from the QTE open to end + kGraceMs; a press up to kBurnMs
    // before the prompt burns that QTE (anti-mash). `prevPress` gates a press by
    // kLockMs (anti-mash).
    inline bool PressValid(uint64_t now, uint64_t open, uint64_t end, int graceMs = kGraceMs) noexcept
    {
        return now >= open && now <= end + static_cast<uint64_t>(graceMs);
    }
    inline bool PressBurns(uint64_t now, uint64_t promptAt) noexcept
    {
        return now + static_cast<uint64_t>(kBurnMs) < promptAt;
    }
    inline bool PressLockedOut(uint64_t now, uint64_t prevPress) noexcept
    {
        return prevPress && now - prevPress < static_cast<uint64_t>(kLockMs);
    }

    // ---- set selection ---------------------------------------------------------------
    // `mpn_ellie_set`: a weapon (any non-fist set) plays Ellie's pins.
    inline bool EllieSet(int set) noexcept { return set != kFist; }

    // `mpn_unarmed_set`: the pin takes the character's own unarmed set unless the
    // 1h weapon pins itself. `keepWeapon` = t2r-pin-keep-weapon.txt,
    // `holsterFile` = t2r-pin-holster-weapon.txt, `ownKnife` = a female life.
    inline int UnarmedSet(int set, bool keepWeapon, bool holsterFile, bool ownKnife) noexcept
    {
        if (set == kFist || set == kKnife || keepWeapon)
            return set;
        if ((set == k1HBlunt || set == k1HBlade) && !holsterFile)
            return set;   // v5-wpnpin: the 1h weapon pins itself
        return ownKnife ? kKnife : kFist;
    }

    // `mpn_pair_is_pin(pr)`: a wall / low-cover pin row only (the duel's parry
    // pairs are mp- too and must not run the pin camera).
    inline bool PairIsPinName(const char* n) noexcept
    {
        if (!n || std::strncmp(n, "mp", 2) != 0) return false;
        if (std::strstr(n, "parry")) return false;
        return std::strstr(n, "wall-attack") != nullptr || std::strstr(n, "low-cover") != nullptr;
    }

    // `mpn_row_borrowed`: a row of another weapon's set borrowed into this one.
    inline bool RowBorrowed(int rowSet, const char* move) noexcept
    {
        return rowSet != kKnife && move && std::strncmp(move, "switchblade-", 12) == 0;
    }

    // `mpn_dmg`: a fist / knife pin is unarmed through and through (FIST_DAMAGE);
    // a 1h weapon pinning with its own set keeps its table value.
    inline bool DmgIsUnarmed(int set, bool weaponStyleFile) noexcept
    {
        return (set == kFist || set == kKnife) && !weaponStyleFile;
    }

    // ---- message bodies ---------------------------------------------------------------
    // MDPO_BLOW {id, win_ms lo, hi}  (attacker -> victim)
    inline void PackBlow(uint8_t out[8], uint8_t id, uint16_t winMs) noexcept
    {
        out[0] = id;
        out[1] = static_cast<uint8_t>(winMs & 0xff);
        out[2] = static_cast<uint8_t>(winMs >> 8);
    }
    // MDPO_ESC {id, rel_ms lo, hi}  (victim -> attacker)
    inline void PackEsc(uint8_t out[8], uint8_t id, uint16_t relMs) noexcept
    {
        out[0] = id;
        out[1] = static_cast<uint8_t>(relMs & 0xff);
        out[2] = static_cast<uint8_t>(relMs >> 8);
    }

} // namespace gameplay::melee_duel_pin::core
