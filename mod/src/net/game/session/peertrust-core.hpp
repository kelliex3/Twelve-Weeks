#pragma once

// Pure core of the ext's receive-side peer-trust (tools/ext/peertrust.h).
// No engine / Windows headers: standalone-testable.
//
// The sender slot is stamped by the transport (trusted); every payload byte is
// not. Each check is a pure property: numbers finite / in range, slot valid,
// rate within a generous cap, etc. A per-check mode decides what a violation
// does: drop, log-only ("would drop"), or off. The master switch bypasses all.

#include <cstdint>
#include <cstddef>
#include <cstring>
#include <cstdio>

namespace net::peertrust::core {

    inline constexpr uint32_t kSlots = 8;

    // ---- numbers from the wire ------------------------------------------------
    inline bool FOk(float f, float lim)
    {
        return f == f && f > -lim && f < lim;   // false for NaN / inf / |f| >= lim
    }

    inline bool V3Ok(const float* v, float lim)
    {
        return FOk(v[0], lim) && FOk(v[1], lim) && FOk(v[2], lim);
    }

    inline bool QuatOk(const float* q)
    {   // finite, roughly unit (a zero quat makes NaN transforms)
        if (!FOk(q[0], 4.0f) || !FOk(q[1], 4.0f) || !FOk(q[2], 4.0f) || !FOk(q[3], 4.0f))
            return false;
        const float n = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
        return n >= 0.25f && n <= 4.0f;
    }

    inline bool SlotOk(uint32_t s) { return s < kSlots; }

    // a slot byte that may also be "none" (0xff)
    inline bool SlotOrNone(uint32_t s) { return s < kSlots || s == 0xffu; }

    // MSG_UC4_REACH [u8 target][u8 on]: a START names a real slot that is not the
    // sender; a STOP (on == 0) carries whatever target the sender last had.
    inline bool ReachWireBad(uint32_t tgt, uint32_t on, uint32_t from)
    {
        return (tgt >= kSlots && on) || tgt == from;
    }

    // a count claimed by the payload, clamped to what the table holds and what
    // the message really carries (per = bytes per entry, hdr = bytes before)
    inline uint32_t Count(uint32_t claimed, uint32_t tableMax,
                          uint64_t len, uint32_t hdr, uint32_t per)
    {
        if (len < hdr || !per) return 0;
        const uint64_t fit = (len - hdr) / per;
        uint32_t n = claimed < tableMax ? claimed : tableMax;
        return n < fit ? n : static_cast<uint32_t>(fit);
    }

    // ---- host-only messages ---------------------------------------------------
    // role 0 none / 1 host / 2 client. A client takes them from the slot it
    // believes hosts; the host takes none.
    inline bool HostOk(uint32_t slot, int curHost, int role, uint32_t me)
    {
        if (role == 2) return slot < kSlots && static_cast<int>(slot) == curHost;
        if (role == 1) return false;
        return slot != me;   // no session role (solo test): anything but ourselves
    }

    // ---- distance judged on the sender's puppet -------------------------------
    inline bool Within(int have, float dx, float dy, float dz, float maxxz, float maxy)
    {
        if (!have) return true;
        if (!FOk(dx, 1e7f) || !FOk(dy, 1e7f) || !FOk(dz, 1e7f)) return false;
        return dx * dx + dz * dz <= maxxz * maxxz && dy >= -maxy && dy <= maxy;
    }

    // ---- rate limit -----------------------------------------------------------
    struct Rl {
        uint64_t winMs = 0;
        uint32_t n = 0;
        uint32_t dropped = 0;
    };

    inline bool Rate(Rl* r, uint64_t now, uint32_t limitPerS)
    {
        if (now < r->winMs || now - r->winMs >= 1000) { r->winMs = now; r->n = 0; }
        if (r->n >= limitPerS) { r->dropped++; return false; }
        r->n++;
        return true;
    }

    inline bool LogDue(uint64_t* logMs, uint64_t now)
    {
        if (*logMs && now >= *logMs && now - *logMs < 5000) return false;
        *logMs = now ? now : 1;
        return true;
    }

    // messages per second one sender may send of one ext type
    inline uint32_t Limit(uint8_t type)
    {
        switch (type) {
        case 0x41: case 0x44: case 0x45: case 0x49: case 0x4F:
        case 0x52: case 0x54: case 0x77: case 0x7B: case 0x94:
            return 20;
        case 0x53: return 6;
        case 0x43: case 0x47: case 0x48: case 0x4C: case 0x4E:
        case 0x50: case 0x51: case 0x58: case 0x60: case 0x64:
        case 0x66: case 0x67: case 0x97: case 0x98: case 0x9C:
        case 0x68: case 0x6A: case 0x6B: case 0x6D: case 0x6E:
        case 0x6F: case 0x72: case 0x74: case 0x7C: case 0x93:
        case 0x95:
            return 40;
        case 0xAF: return 30;
        case 0x62: return 80;
        case 0x6C: return 400;
        case 0x7D: return 160;
        default:   return 120;
        }
    }

    // ---- MSG_MINE -------------------------------------------------------------
    inline bool MineIdOk(uint32_t from, uint16_t id, const float* pos)
    {
        return from < kSlots && static_cast<uint32_t>(id >> 8) == from && V3Ok(pos, 1e5f);
    }
    inline bool MineCapOk(int ownerLive, int cap) { return ownerLive < cap + 2; }
    inline bool MinePlaceOk(uint32_t from, uint16_t id, const float* pos, int ownerLive, int cap)
    {
        return MineIdOk(from, id, pos) && MineCapOk(ownerLive, cap);
    }

    // ---- roll / cycle numbers -------------------------------------------------
    inline bool RollOk(int n, int rolls)
    {
        return n >= 0 && n <= rolls + 1 && n <= 250;
    }

    // ---- revive ---------------------------------------------------------------
    enum class Rv : int { Ok = 0, Slot, Enemy, SenderDown, TargetUp, Far };
    inline Rv ReviveOk(int slotOk, int targetOk, int teammates,
                       int senderDowned, int targetDowned,
                       int havePos, float dx, float dy, float dz)
    {
        if (!slotOk || !targetOk) return Rv::Slot;
        if (!teammates)           return Rv::Enemy;
        if (senderDowned)         return Rv::SenderDown;
        if (!targetDowned)        return Rv::TargetUp;
        if (!Within(havePos, dx, dy, dz, 9.0f, 4.0f)) return Rv::Far;
        return Rv::Ok;
    }

    // ---- switches -------------------------------------------------------------
    enum class Mode : uint8_t { Off = 0, Log = 1, Drop = 2 };

    // The check kinds (the ext's PT_KINDS X-macro). The default is DROP only for a
    // pure property of the bytes; anything needing the receiver's world picture is LOG.
    enum Kind : uint8_t {
        kGateSlot = 0, kGateLen, kRateFlood, kRate, kWire, kDmgRange, kDeathVictim,
        kDownedAward, kRevive, kReviveAward, kFinposNear, kUc4Team, kExecEnemy,
        kPsyncKind, kPsyncTeam, kBurstNear, kBurstRate, kSkValid, kSkGift, kIntNear,
        kMineId, kMineCap, kMineAuth, kHostOnly, kClaimRoll, kClaimNear, kPstowDef,
        kXboltAward, kIntroBudget, kGoreEnemy, kArmorCap, kGlassPiece,
        kKindN
    };

    inline const char* Name(Kind k)
    {
        static const char* const names[] = {
            "gate_slot", "gate_len", "rate_flood", "rate", "wire", "dmg_range",
            "death_victim", "downed_award", "revive", "revive_award", "finpos_near",
            "uc4_team", "exec_enemy", "psync_kind", "psync_team", "burst_near",
            "burst_rate", "sk_valid", "sk_gift", "int_near", "mine_id", "mine_cap",
            "mine_auth", "host_only", "claim_roll", "claim_near", "pstow_def",
            "xbolt_award", "intro_budget", "gore_enemy", "armor_cap", "glass_piece"
        };
        static_assert(sizeof(names) / sizeof(names[0]) == kKindN);
        return (k < kKindN) ? names[k] : "?";
    }

    inline Mode DefaultMode(Kind k)
    {
        static const Mode def[] = {
            Mode::Drop, Mode::Drop, Mode::Drop, Mode::Log,  Mode::Drop, Mode::Log,
            Mode::Log,  Mode::Log,  Mode::Log,  Mode::Log,  Mode::Log,  Mode::Log,
            Mode::Log,  Mode::Log,  Mode::Log,  Mode::Log,  Mode::Log,  Mode::Log,
            Mode::Log,  Mode::Log,  Mode::Drop, Mode::Log,  Mode::Log,  Mode::Log,
            Mode::Log,  Mode::Log,  Mode::Drop, Mode::Log,  Mode::Log,  Mode::Log,
            Mode::Log,  Mode::Log
        };
        static_assert(sizeof(def) / sizeof(def[0]) == kKindN);
        return (k < kKindN) ? def[k] : Mode::Log;
    }

    struct Cfg {
        Mode mode[kKindN]{};
    };

    inline void CfgDefault(Cfg* c)
    {
        for (int k = 0; k < kKindN; k++) c->mode[k] = DefaultMode(static_cast<Kind>(k));
    }

    inline int ModeOf(const char* s, size_t n)
    {
        if (n == 4 && !std::strncmp(s, "drop", 4)) return static_cast<int>(Mode::Drop);
        if (n == 3 && !std::strncmp(s, "log",  3)) return static_cast<int>(Mode::Log);
        if (n == 3 && !std::strncmp(s, "off",  3)) return static_cast<int>(Mode::Off);
        return -1;
    }

    // text of t2r-peertrust.txt: "name=mode" tokens; unknown names/modes skipped.
    inline int CfgParse(Cfg* c, const char* t)
    {
        int applied = 0;
        while (*t) {
            while (*t == ' ' || *t == '\t' || *t == '\r' || *t == '\n' || *t == ',' || *t == ';') t++;
            const char* s = t;
            while (*t && *t != ' ' && *t != '\t' && *t != '\r' && *t != '\n' && *t != ',' && *t != ';') t++;
            const size_t n = static_cast<size_t>(t - s);
            const char* eq = n ? static_cast<const char*>(std::memchr(s, '=', n)) : nullptr;
            if (!eq) continue;
            const int m = ModeOf(eq + 1, n - static_cast<size_t>(eq + 1 - s));
            if (m < 0) continue;
            const size_t kn = static_cast<size_t>(eq - s);
            if (kn == 3 && !std::strncmp(s, "all", 3)) {
                for (int k = 0; k < kKindN; k++) c->mode[k] = static_cast<Mode>(m);
                applied++;
                continue;
            }
            for (int k = 0; k < kKindN; k++) {
                const char* nm = Name(static_cast<Kind>(k));
                if (std::strlen(nm) == kn && !std::strncmp(nm, s, kn)) {
                    c->mode[k] = static_cast<Mode>(m);
                    applied++;
                    break;
                }
            }
        }
        return applied;
    }

    // 1 = drop it, 0 = let it through (log-only / off / master off). *log = 1
    // when a "would drop" line is due.
    inline bool Decide(bool masterOn, const Cfg& c, Kind k, bool* log)
    {
        *log = false;
        if (!masterOn || k >= kKindN) return false;
        if (c.mode[k] == Mode::Drop) return true;
        if (c.mode[k] == Mode::Log) *log = true;
        return false;
    }

} // namespace net::peertrust::core
