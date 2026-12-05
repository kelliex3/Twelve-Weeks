#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

// Pure rules for the native dodge counter (tools/ext/dcounter.c -> gameplay::dcounter).
//
// The dodger's client arms on a dodge that really dropped the attacker's blow; a
// melee press inside the window starts ONE connected TLOU2 counter row (kind 3 / 4
// / 5 "dc-*" of gameplay::ctxdown) instead of an empty swing. The over-extended
// attacker's client accepts or refuses; any third-party hit breaks the pair.
// Everything here is engine-free and unit-testable; the owner feeds the clocks,
// the positions, the ctxdown rows and the paired-move machinery.
//
// Reference names in comments. DC_* constants keep their exact shipped values.

namespace gameplay::dcounter::core {

    // ---- shipped tuning (dcounter.c DC_*) ---------------------------------------------
    inline constexpr uint64_t kWindowMs      = 600;    // DC_WINDOW_MS: press window after the dodge lock / dodged blow
    inline constexpr uint64_t kCooldownMs    = 2200;   // DC_COOLDOWN_MS: no counter chains
    inline constexpr uint64_t kVicImmMs      = 3000;   // DC_VIC_IMM_MS: the countered attacker can't be pulled in again
    inline constexpr float    kMaxDist       = 3.8f;   // DC_MAX_DIST
    inline constexpr float    kMinDist       = 0.25f;  // DC_MIN_DIST
    inline constexpr float    kAttMoveMax    = 2.8f;   // DC_ATT_MOVE_MAX
    inline constexpr float    kAttMoveMaxEnv = 2.2f;   // DC_ATT_MOVE_MAX_ENV: wall / low-cover rows pin the victim
    inline constexpr float    kVicStep       = 0.6f;   // DC_VIC_STEP: max step-in of the countered player
    inline constexpr float    kCollapseS     = 1.50f;  // DC_COLLAPSE_S: haymaker victim settled on the floor
    inline constexpr float    kDmg           = 40.0f;  // DC_DMG = DC_COUNTER_DMG
    inline constexpr float    kPinEscDmg     = 20.25f; // DC_PIN_ESC_DMG: a pin-escape counter is one fist hit
    inline constexpr float    kPinEscWindowMs = 4000;  // pin-escape stamp freshness
    inline constexpr float    kPlainDmg      = 17.0f;  // DC_PLAIN_DMG = FIST_DAMAGE
    inline constexpr float    kLeadMin       = 0.30f;  // DC_LEAD_MIN
    inline constexpr uint64_t kVicRecoverMs  = 650;    // DC_VIC_RECOVER_MS
    inline constexpr uint64_t kEscWinMs      = 0;      // DC_ESC_WIN_MS: escape is off
    inline constexpr uint64_t kEscLateMs     = 60;     // DC_ESC_LATE_MS
    inline constexpr float    kContactLate   = 0.14f;  // DC_CONTACT_LATE: trail-event + this when no victim start
    inline constexpr int      kPendFrames    = 20;     // DC_PEND_FRAMES: the path gate's rays read next frame
    inline constexpr int      kPsAbEscaped   = 8;      // PS_AB_ESCAPED psync ABORT reason

    // ---- arming (dc_arm / dc_armed_at) ------------------------------------------------
    struct Arm {
        bool     on = false;
        uint32_t slot = 0;
        int      dir = 0;
        uint64_t untilMs = 0;   // melee lock end / dodged blow + window
    };

    // ext `sk_counter_window_ms`: Counter Fighter (SK_RIPOSTE) stretches the window 600 -> 850 ms.
    inline uint64_t WindowMs(int riposteLv) noexcept
    {
        return riposteLv > 0 ? 850ull : kWindowMs;
    }

    // ext `sk_counter_cool_ms`: Counter Fighter shortens the cooldown (2200 -> 1600 ms).
    inline uint64_t CooldownMs(int riposteLv) noexcept
    {
        return riposteLv > 0 ? 1600ull : kCooldownMs;
    }

    inline bool ArmedAt(const Arm& a, uint64_t now) noexcept
    {
        return a.on && a.untilMs && now <= a.untilMs;
    }

    // one try per dodge: taking it clears the arm
    inline Arm Consume(const Arm&) noexcept { return Arm{}; }

    // ---- reach (dc press checks) ------------------------------------------------------
    inline bool InReach(float dist) noexcept
    {
        return std::isfinite(dist) && dist <= kMaxDist && dist >= kMinDist;
    }

    // ---- damage (dc_dmg) --------------------------------------------------------------
    inline float Dmg(bool pinEscaped, uint64_t pinEscMs, uint64_t nowMs) noexcept
    {
        if (pinEscaped && pinEscMs && nowMs - pinEscMs < static_cast<uint64_t>(kPinEscWindowMs))
            return kPinEscDmg;
        return kDmg;
    }

    // ---- ctxdown row classification (dc_is_counter / dc_seg0_hold / dc_collapses) -----
    // The `move` word matches a row name hash; these are pure on the row's `kind`/`nseg`
    // once the row is found, mirroring ctxdown's naming. `kind`: 3 open ground, 4 high
    // wall, 5 low cover; `name` is the row name.
    inline bool IsCounterKind(int kind) noexcept { return kind == 3; }
    inline bool Seg0Hold(int kind, int nseg) noexcept { return kind == 3 && nseg > 1; }

    // Hash helper matching ctxdown's FNV-1a-64 row names so a `move` word can find its row.
    inline uint64_t Fnv64(const char* s) noexcept
    {
        uint64_t h = 14695981039346656037ull;
        for (; s && *s; ++s) {
            h ^= static_cast<unsigned char>(*s);
            h *= 1099511628211ull;
        }
        return h;
    }

    inline bool IsHaymakerName(const char* name) noexcept
    {
        // ext `move == fnv64("dc-fist-haymaker")`
        constexpr uint64_t kHaymaker = 0xdc18a96c25dc1536ull;
        return Fnv64(name) == kHaymaker;
    }

    // ---- victim contact lag (dc_lag_row / dc_hit_row) ---------------------------------
    inline float LagRow(const char* name, int kind, int nseg, float dmax) noexcept
    {
        if (kind != 3 || nseg > 1) return 0.0f;   // a chain's victim waits through segment 0
        if (name) {
            // ext `!strcmp(name, "dc-fist-back")`
            const char* want = "dc-fist-back";
            int i = 0;
            while (want[i] && name[i] == want[i]) ++i;
            if (!want[i] && !name[i]) return 0.47f;
        }
        return dmax + kContactLate;
    }

    inline float HitRow(float vicLag, float dmax) noexcept { return vicLag > 0.0f ? vicLag : dmax; }

    // ---- escape window (DC_ESC_WIN_MS + DC_ESC_LATE_MS) -------------------------------
    // `hitS` is the clip seconds to the authored blow; the window runs [open, open+win+late].
    inline bool EscOpen(uint64_t nowMs, uint64_t startMs, float hitS) noexcept
    {
        const uint64_t open = startMs + static_cast<uint64_t>(std::max(0.0f, hitS - kLeadMin) * 1000.0f);
        const uint64_t close = startMs + static_cast<uint64_t>(hitS * 1000.0f) +
                               kEscWinMs + kEscLateMs;
        return nowMs >= open && nowMs <= close;
    }

    // ---- output / end -----------------------------------------------------------------
    struct Outcome {
        bool hit = false;      // one melee blow at the authored hit moment
        bool breakPair = false; // a third-party hit / escape breaks it
        float damage = 0.0f;
    };

} // namespace gameplay::dcounter::core
