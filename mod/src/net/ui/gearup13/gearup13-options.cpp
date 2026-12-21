#include "net/ui/gearup13/gearup13-data.hpp"

namespace net::ui::gearup13 {


    void RebuildOptions()
    {
        g_nopt = BuildOptions(g.slot, Sources(g.slot), g_opts, kMaxOptions);
        const Loadout cur = Current();
        ResetLevelsFor(g.slot);
        const int eq = EquippedIndex(g.slot, cur, g_opts, g_nopt, g_level, g_inSlot, true, g_s4Current);
        g.opt = eq;
        g.off = 0;
        FocusOption(eq, g_nopt, g.opt, g.off);
        g.dirty = true;
    }


    int OtherSkillSlot(int id, int slot) noexcept
    {
        for (int k = 0; k < 4; ++k)
            if (k != slot && g_inSlot[k] == id) return k;
        return -1;
    }


    OptView ViewOption(const Option& o, const Loadout& cur)
    {
        OptView v;
        v.rowNow = OptionRowNow(g.slot, o, cur);
        v.eq = EquippedIndex(g.slot, cur, &o, 1, g_level, g_inSlot, true, g_s4Current) == 0;
        if (o.kind == GO_NONE) {
            std::snprintf(v.name, sizeof v.name, "%s", SlotNoneName(g.slot));
            std::snprintf(v.icon, sizeof v.icon, "%s", GU_NONE_ICON);
            std::snprintf(v.cost, sizeof v.cost, "%s", "FREE");
            std::snprintf(v.desc, sizeof v.desc, "%s", IsSkillSlot(g.slot)
                ? "Nothing in this survival skill slot: the points stay for the rest of the loadout."
                : g.slot == GS_PURCH
                    ? "No purchasable: you keep your points for the other slots."
                    : "Nothing in this slot: the points stay for the rest of the loadout.");
            return v;
        }
        if (o.kind == GO_SKILL) {
            const int id = static_cast<int>(o.row), lv = std::clamp(g_level[id], 1, 3);
            const SkillInfo& s = kSkills[id];
            std::snprintf(v.name, sizeof v.name, "%s %s", s.name, Roman(lv));
            std::snprintf(v.icon, sizeof v.icon, "streaming/t2r/icons/skill-%s.png", s.slug);
            std::snprintf(v.desc, sizeof v.desc, "%s", SkillDescription(id, lv));
            const int other = OtherSkillSlot(id, g.slot - GS_SK1);
            v.locked = !SkillUnlocked(id, lv);
            if (v.locked) std::snprintf(v.cost, sizeof v.cost, "%s", "LOCKED");
            else if (other >= 0) std::snprintf(v.cost, sizeof v.cost, "IN SKILL %d", other + 1);
            else if (v.eq) std::snprintf(v.cost, sizeof v.cost, "%s", "EQUIPPED");
            else CostText(v.cost, sizeof v.cost, SkillCost(id, lv));
            Loadout test = cur;
            const int sk = g.slot - GS_SK1;
            if (sk >= 0 && sk < 4) {
                if (sk == 3) test.s4 = SkillValue(id, lv);
                else test.k[sk] = SkillValue(id, lv);
            }
            v.dim = LoadoutCost(test) > kLpTotal;
            return v;
        }
        const int ws = SlotWeapon(g.slot);
        const RowInfo r = Row(ws, o.row);
        std::snprintf(v.name, sizeof v.name, "%s", r.name && *r.name ? r.name : SlotNoneName(g.slot));
        std::snprintf(v.icon, sizeof v.icon, "%s", r.icon && *r.icon ? r.icon : GU_EMPTY_ICON);
        std::snprintf(v.desc, sizeof v.desc, "%s", "");
        if (o.kind == GO_PURCH) {
            if (r.desc && *r.desc) std::snprintf(v.desc, sizeof v.desc, "%s", r.desc);
            std::snprintf(v.icon, sizeof v.icon, "%s", core::AmmoIcon(r.sid));
        }
        v.haveVariant = o.sj >= 0;
        v.variant = OptionVariant(g.slot, o, cur);
        if (v.eq) std::snprintf(v.cost, sizeof v.cost, "%s", "EQUIPPED");
        else CostText(v.cost, sizeof v.cost, r.lp);
        Loadout test = cur;
        test.w[ws] = v.rowNow;
        v.dim = LoadoutCost(test) > kLpTotal;
        return v;
    }


    void Commit()
    {
        Loadout cur = Current();
        UserEdit();             // ext gu_commit: this edit supersedes a pending launcher file
        const int slot = SlotOfIndex(g_store.active);
        if (slot >= 0 && ValidLoadout(cur)) {
            g_store.custom[slot] = cur;
            g_store.s4[slot] = cur.s4;
            StoreSave();
            TO1_LOG("gearup13: custom %d saved (%d LP)\n", slot + 1, LoadoutCost(cur));
        }
        g.dirty = true;
    }


    void Equip(const Option& o)
    {
        StoreLoad();
        Loadout cur = Current();
        if (o.kind == GO_SKILL) {
            const int sk = g.slot - GS_SK1, id = static_cast<int>(o.row), lv = g_level[id];
            if (sk < 0 || sk >= 4) return;
            const SkillDef& def = g_defs[id];
            const int other = OtherSkillSlot(id, sk);
            const uint64_t value = SkillValue(id, lv);
            const uint64_t nowValue = SlotSkill(cur, sk, g_s4Current);
            Loadout test = cur;
            if (sk == 3) test.s4 = value; else test.k[sk] = value;
            const core::Deny d = SkillDeny(id, lv, def, other, sk, nowValue, value, LoadoutCost(test));
            if (d == Deny::Locked) {
                char b[160];
                std::snprintf(b, sizeof b, "%s %s is not available yet.", kSkills[id].name, Roman(lv));
                DenyNote(b);
                return;
            }
            if (d == Deny::Duplicate) {
                char b[160];
                std::snprintf(b, sizeof b, "%s is already in Survival Skill %d.", kSkills[id].name, other + 1);
                DenyNote(b);
                return;
            }
            if (d == Deny::Budget) {
                Loadout probe = cur;
                if (sk == 3) probe.s4 = 0; else probe.k[sk] = 0;
                DenyLp(kSkills[id].name, SkillCost(id, lv), std::max(0, kLpTotal - LoadoutCost(probe)));
                return;
            }
            if (d != Deny::None) return;
            if (nowValue == value) { Sfx("sfx-select"); return; }
            if (sk == 3) cur.s4 = value; else cur.k[sk] = value;
            Sfx("sfx-select");
        } else {
            const int ws = SlotWeapon(g.slot);
            const uint32_t want = o.kind == GO_NONE ? kEmptyRow : OptionRowNow(g.slot, o, cur);
            if (cur.w[ws] == want) { Sfx("sfx-select"); return; }
            Loadout test = cur;
            test.w[ws] = want;
            const core::Deny d = GunDeny(ws, want, static_cast<uint32_t>(Count(ws)), LoadoutCost(test));
            if (d == Deny::Budget) {
                const RowInfo r = want == kEmptyRow ? RowInfo{} : Row(ws, want);
                Loadout probe = cur;
                probe.w[ws] = kEmptyRow;
                DenyLp(r.name, r.lp, std::max(0, kLpTotal - LoadoutCost(probe)));
                return;
            }
            if (d != Deny::None) return;
            cur.w[ws] = want;
            Sfx("sfx-select");
        }
        if (!WriteLobby(cur, false)) return;
        Commit();
        RebuildOptions();
    }


    void SetVariant(int variant)
    {
        if (g.opt < 0 || g.opt >= g_nopt) return;
        const Option& o = g_opts[g.opt];
        if (o.sj < 0) return;
        Loadout cur = Current();
        const uint32_t want = variant ? static_cast<uint32_t>(o.sj) : o.row;
        if (cur.w[SlotWeapon(g.slot)] == want) return;
        Loadout test = cur;
        test.w[SlotWeapon(g.slot)] = want;
        if (LoadoutCost(test) > kLpTotal) {
            const RowInfo r = Row(SlotWeapon(g.slot), want);
            Loadout probe = cur;
            probe.w[SlotWeapon(g.slot)] = kEmptyRow;
            DenyLp(r.name, r.lp, std::max(0, kLpTotal - LoadoutCost(probe)));
            return;
        }
        cur.w[SlotWeapon(g.slot)] = want;
        WriteLobby(cur, false);
        Commit();
        RebuildOptions();
        Sfx("sfx-cycle");
    }


    void ResetLoadout()
    {
        Loadout l;
        DefaultCustom(l);
        WriteLobby(l, false);
        g_s4Current = 0;
        const int slot = SlotOfIndex(g_store.active);
        if (slot >= 0) { g_store.s4[slot] = 0; SkillsSave(); }
        Commit();
        RebuildOptions();
        Sfx("sfx-cycle");
    }

} // namespace net::ui::gearup13
