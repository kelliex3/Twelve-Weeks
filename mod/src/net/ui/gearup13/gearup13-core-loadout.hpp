#pragma once

// Loadout model: slots, index mapping, option lists and denied equips.
// Part of gearup13-core.hpp; include that umbrella header, not this file directly.

namespace net::ui::gearup13::core {

    enum Slot : int { GS_SMALL = 0, GS_LARGE, GS_SK1, GS_SK2, GS_SK3, GS_SK4, GS_PURCH };
    enum Kind : int { GO_NONE = 0, GO_GUN, GO_PURCH, GO_SKILL };
    enum class Deny : uint8_t { None, Locked, Duplicate, Budget, Invalid };

    struct Loadout {
        uint32_t w[3] = { kEmptyRow, 0, kEmptyRow };
        uint64_t k[3] = {};
        uint64_t s4 = 0;
    };

    struct Option {
        int      kind = GO_NONE;
        uint32_t row = 0;
        uint32_t base = 0;
        int      supp = 0;
        int      sj = -1;
    };

    constexpr bool IsSkillSlot(int s) noexcept { return s >= GS_SK1 && s <= GS_SK4; }
    constexpr int  SlotWeapon(int s) noexcept    // lobby weapon slot: 0 large, 1 small, 2 purchasable
    {
        return s == GS_LARGE ? 0 : s == GS_SMALL ? 1 : 2;
    }
    inline const char* SlotHead(int s) noexcept
    {
        static const char* const H[kSlots] = {
            "SMALL FIREARM", "LARGE FIREARM", "SURVIVAL SKILL 1", "SURVIVAL SKILL 2",
            "SURVIVAL SKILL 3", "SURVIVAL SKILL 4", "PURCHASABLE",
        };
        return s >= 0 && s < kSlots ? H[s] : "";
    }
    inline const char* SlotNoneName(int s) noexcept
    {
        static const char* const N[kSlots] = {
            "NO SMALL FIREARM", "NO LARGE FIREARM", "NOTHING", "NOTHING",
            "NOTHING", "NOTHING", "NO PURCHASABLE",
        };
        return s >= 0 && s < kSlots ? N[s] : "";
    }
    inline const char* Roman(int lv) noexcept
    {
        static const char* const R[4] = { "", "I", "II", "III" };
        return lv >= 1 && lv <= 3 ? R[lv] : "";
    }

    inline void CostText(char* out, size_t cap, int lp) noexcept
    {
        if (!out || !cap) return;
        if (lp > 0) std::snprintf(out, cap, "%d LP", lp);
        else std::snprintf(out, cap, "FREE");
    }
    inline int LeftLp(int cost) noexcept { return kLpTotal - cost; }
    inline void LpText(char* out, size_t cap, int left) noexcept
    {
        if (!out || !cap) return;
        std::snprintf(out, cap, "%d | %d", left < 0 ? 0 : left, kLpTotal);
    }

    // ---- loadout index <-> list position ---------------------------------------
    // Positions are [custom slots 0..n-1][CREATE LOADOUT][8 classes]. Created
    // customs keep loadout indexes kFirstExtra + slot - kCustom so saved indexes
    // of the six original customs and of the classes never move.
    inline int SlotOfIndex(int idx) noexcept
    {
        if (idx >= 0 && idx < kCustom) return idx;
        if (idx >= kFirstExtra && idx < kFirstExtra + kCustomMax - kCustom)
            return idx - kFirstExtra + kCustom;
        return -1;
    }
    inline int ClassOfIndex(int idx) noexcept
    {
        return idx >= kCustom && idx < kFirstExtra ? idx - kCustom : -1;
    }
    inline int IndexOfSlot(int slot) noexcept
    {
        if (slot < 0 || slot >= kCustomMax) return 0;
        return slot < kCustom ? slot : kFirstExtra + slot - kCustom;
    }
    inline int PosIndex(int pos, int n) noexcept
    {
        if (pos < 0) return -1;
        if (pos < n) return IndexOfSlot(pos);
        if (pos == n) return -1;                    // CREATE LOADOUT
        const int c = pos - n - 1;
        return c >= 0 && c < kClassCount ? kCustom + c : -1;
    }
    inline int IndexPos(int idx, int n) noexcept
    {
        const int slot = SlotOfIndex(idx);
        if (slot >= 0) return slot;   // the ext keeps a created slot's position even before it exists
        const int cls = ClassOfIndex(idx);
        return cls >= 0 ? n + 1 + cls : 0;
    }
    inline int RowLen(int row, int n) noexcept { return row == 0 ? n + 1 : kClassCount; }
    inline int PosRow(int pos, int n) noexcept { return pos <= n ? 0 : 1; }
    inline int PosCol(int pos, int n) noexcept { return pos <= n ? pos : pos - n - 1; }
    inline int RcPos(int row, int col, int n) noexcept { return row == 0 ? col : n + 1 + col; }
    inline int WidPos(int w, int coff, int n) noexcept
    {
        if (w < 0 || w >= kVisibleRows + kClassCount) return -1;
        if (w < kVisibleRows) return coff + w <= n ? coff + w : -1;
        const int c = w - kVisibleRows;
        return c < kClassCount ? n + 1 + c : -1;
    }
    inline void ScrollTo(int pos, int& coff, int& cloff, int n) noexcept
    {
        if (pos >= 0 && PosRow(pos, n) == 0) {
            if (pos < coff) coff = pos;
            if (pos >= coff + kVisibleRows) coff = pos - kVisibleRows + 1;
        }
        const int mx = RowLen(0, n) > kVisibleRows ? RowLen(0, n) - kVisibleRows : 0;
        if (coff > mx) coff = mx;
        if (coff < 0) coff = 0;
        cloff = 0;
    }
    inline int ScrollWindow(int off, int n, int delta, int shown = kOptRows) noexcept
    {
        int v = off - delta;
        const int mx = n > shown ? n - shown : 0;
        if (v < 0) v = 0;
        if (v > mx) v = mx;
        return v;
    }
    inline void FocusOption(int i, int n, int& opt, int& off) noexcept
    {
        if (n <= 0) { opt = 0; off = 0; return; }
        if (i < 0) i = 0;
        if (i >= n) i = n - 1;
        opt = i;
        if (opt < off) off = opt;
        else if (opt >= off + kOptRows) off = opt - kOptRows + 1;
        if (off > n - kOptRows) off = n > kOptRows ? n - kOptRows : 0;
        if (off < 0) off = 0;
    }

    inline uint64_t SlotSkill(const Loadout& l, int k, uint64_t s4) noexcept
    {
        return SkillNorm(k >= 0 && k < 3 ? l.k[k] : s4);
    }
    inline int SkillSpend(const Loadout& l, uint64_t s4, const SkillDef defs[]) noexcept
    {
        int lp = 0;
        for (int i = 0; i < 4; ++i) {
            const uint64_t v = SlotSkill(l, i, s4);
            const int id = SkillId(v), lv = SkillLevel(v);
            if (id > 0 && lv > 0 && id < kSkillCount && lv <= defs[id].nlv)
                lp += defs[id].cost[lv - 1];
        }
        return lp;
    }

    // ---- options of a slot -----------------------------------------------------
    struct OptionSources {
        int  base[2] = { 0, 0 };            // base rows of the large / small tables
        int  purch = 0;                     // purchasable rows
        bool large = false;                 // table installed / readable
        const int* supp = nullptr;          // base[ws] suppressed row indexes, -1 if none
        int  skillCount = kSkillCount;      // SK_COUNT from the live table
    };

    inline int BuildOptions(int slot, const OptionSources& s, Option* out, int cap) noexcept
    {
        if (!out || cap <= 0) return 0;
        int n = 0;
        auto add = [&](int kind, uint32_t row, uint32_t base, int sj) {
            if (n < cap && n < kMaxOptions) out[n++] = Option{ kind, row, base, 0, sj };
        };
        if (slot != GS_SMALL) add(GO_NONE, kEmptyRow, 0, -1); // a secondary must be picked
        if (slot == GS_SMALL || slot == GS_LARGE) {
            const int ws = SlotWeapon(slot);
            if (ws == 0 && (!s.large || s.base[0] <= 0)) return n;
            for (int i = 0; i < s.base[ws] && i < 40; ++i) {
                const int sj = s.supp && s.base[ws] > 0 ? s.supp[i] : -1;
                add(GO_GUN, static_cast<uint32_t>(i), static_cast<uint32_t>(i), sj);
            }
        } else if (slot == GS_PURCH) {
            for (int i = 0; i < s.purch && i < 40; ++i)
                add(GO_PURCH, static_cast<uint32_t>(i), static_cast<uint32_t>(i), -1);
        } else if (IsSkillSlot(slot)) {
            const int count = s.skillCount > kSkillCount ? kSkillCount : s.skillCount;
            for (int id = 1; id < count; ++id) add(GO_SKILL, static_cast<uint32_t>(id), 0, -1);
        }
        return n;
    }

    // rowValid tells whether `row` indexes the live weapon table. The ext's
    // GO_NONE row also matches a stale row that is no longer in the table.
    inline bool OptionEqual(int slot, const Option& o, const Loadout& cur,
        const int levels[], const int inSlot[], bool rowValid, uint64_t s4 = 0) noexcept
    {
        if (o.kind == GO_NONE) {
            if (IsSkillSlot(slot)) return SlotSkill(cur, slot - GS_SK1, s4) == 0;
            const uint32_t w = cur.w[SlotWeapon(slot)];
            return w == kEmptyRow || !rowValid;
        }
        if (o.kind == GO_SKILL) {
            const int id = static_cast<int>(o.row);
            const int sk = slot - GS_SK1;
            return inSlot && sk >= 0 && sk < 4 && inSlot[sk] == id
                && levels && id >= 0 && id < kSkillCount
                && SkillLevel(SlotSkill(cur, sk, s4)) == levels[id];
        }
        const uint32_t w = cur.w[SlotWeapon(slot)];
        return w == o.row || (o.sj >= 0 && w == static_cast<uint32_t>(o.sj));
    }
    inline int OptionVariant(int slot, const Option& o, const Loadout& cur) noexcept
    {
        if (o.kind != GO_GUN || o.sj < 0) return -1;
        const uint32_t w = cur.w[SlotWeapon(slot)];
        return w == static_cast<uint32_t>(o.sj) ? 1 : w == o.row ? 0 : -1;
    }
    inline uint32_t OptionRowNow(int slot, const Option& o, const Loadout& cur) noexcept
    {
        return OptionVariant(slot, o, cur) == 1 ? static_cast<uint32_t>(o.sj) : o.row;
    }
    inline int EquippedIndex(int slot, const Loadout& cur, const Option* opts, int n,
        const int levels[], const int inSlot[], bool rowValid, uint64_t s4 = 0) noexcept
    {
        if (!opts || n <= 0) return 0;
        if (IsSkillSlot(slot)) {
            const int id = SkillId(SlotSkill(cur, slot - GS_SK1, s4));
            for (int i = 0; i < n; ++i)
                if (opts[i].kind == GO_SKILL && static_cast<int>(opts[i].row) == id) return i;
            return 0;
        }
        for (int i = 0; i < n; ++i)
            if (OptionEqual(slot, opts[i], cur, levels, inSlot, rowValid)) return i;
        return 0;
    }

    // ---- denied equips ---------------------------------------------------------
    // Spend is the LP of the loadout after the proposed change; the caller passes
    // `after` so the same rule covers guns and skills without reading a table.
    inline Deny GunDeny(int ws, uint32_t row, uint32_t count, int after) noexcept
    {
        if (ws < 0 || ws > 2 || (row != kEmptyRow && row >= count)) return Deny::Invalid;
        return after > kLpTotal ? Deny::Budget : Deny::None;
    }
    inline Deny SkillDeny(int id, int lv, const SkillDef& def, int otherSlot, int slot,
        uint64_t current, uint64_t value, int after) noexcept
    {
        if (id <= 0 || id >= kSkillCount || lv < 1 || lv > def.nlv) return Deny::Invalid;
        if (!(def.avail & (1u << (lv - 1)))) return Deny::Locked;
        if (otherSlot >= 0 && otherSlot != slot) return Deny::Duplicate;
        if (current == value) return Deny::None;
        return after > kLpTotal ? Deny::Budget : Deny::None;
    }

} // namespace net::ui::gearup13::core
