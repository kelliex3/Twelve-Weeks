#include "net/ui/gearup13-data.hpp"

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
void NameDecodeTo(const char* text, NameEdit& e)
{
    e = NameEdit{};
    const uint8_t* p = reinterpret_cast<const uint8_t*>(text ? text : "");
    while (*p && e.n < kNameMax) {
        uint32_t c = 0;
        p = NameDecode(p, &c);
        c = NameUpper(c);
        if (!NameAllowed(c)) continue;
        if (c == ' ' && (!e.n || e.cp[e.n - 1] == ' ')) continue;
        e.cp[e.n++] = c;
    }
    while (e.n && e.cp[e.n - 1] == ' ') --e.n;
    e.cur = e.n;
}
void NameBegin(int mode, int slot, const char* def)
{
    if (g.nameOn) NameEnd(false, "replaced");
    g.nameMode = mode;
    g.nameSlot = slot;
    NameDecodeTo(def, g.ne);
    g.ne.mode = mode;
    g.ne.slot = slot;
    g.ne.dflt = mode == 1 && g.ne.n > 0;
    g.ne.sel = g.ne.dflt;
    g.nameOn = true;
    g.nameOwner = engine::text_input::Begin(engine::text_input::Owner::GearUp);
    g.hSel = g.hBack = g.hAct = g.hNext = g.hE = true;
    g.hUp = g.hDown = g.hLeft = g.hRight = true;
    g.nUp = g.nDown = g.nPadUp = g.nPadDown = ~0ULL;
    g.clickFrame = static_cast<int>(Frame());
    Sfx("sfx-select");
}
void NameCreate()
{
    if (g_store.n >= kCustomMax) {
        DenyNote("You have the most custom loadouts there can be.");
        return;
    }
    if (postmatch::Lo() != postmatch::LoState::List) {
        DenyNote("New loadouts are made in GEAR UP from the menu.");
        return;
    }
    char def[64];
    std::snprintf(def, sizeof def, "CUSTOM LOADOUT %d", g_store.n + 1);
    const char* tr = engine::locale::Tr(def);
    char clean[kNameBytes + 2] = {};
    NameClean(tr, clean, sizeof clean, -1);
    NameBegin(1, g_store.n, clean);
}
void NameEnd(bool save, const char* why)
{
    if (!g.nameOn) return;
    char raw[128] = {}, clean[kNameBytes + 2] = {};
    NameUtf8(raw, sizeof raw, g.ne, 0, g.ne.n);
    NameClean(raw, clean, sizeof clean, -1);
    const int mode = g.nameMode, slot = g.nameSlot;
    g.nameOn = false;
    if (g.nameOwner) {
        engine::text_input::End(engine::text_input::Owner::GearUp);
        g.nameOwner = false;
    }
    g.hSel = g.hUp = g.hDown = g.hLeft = g.hRight = true;
    g.hBack = g.hAct = g.hEsc = g.hR = g.hNext = g.hE = true;
    g.nUp = g.nDown = ~0ULL;

    if (save && mode == 1) {
        StoreLoad();
        const int k = g_store.n;
        DefaultCustom(g_store.custom[k]);
        g_store.s4[k] = 0;
        SetName(k, clean, "gear up create");
        ++g_store.n;
        g_store.active = IndexOfSlot(k);
        StoreSave();
        UserEdit();            // ext gu_create: the new slot supersedes a pending launcher file
        postmatch::NoteLoadoutOpen(net::match::liveness::Live());
        SelectLoadout(g_store.active, true);
    } else if (save && slot >= 0) {
        if (SetName(slot, clean, why)) UserEdit();  // ext gn_end only notifies on a changed name
        Sfx("sfx-select");
    } else if (save) {
        Sfx("sfx-select");
    }
}
void NameTick(uint64_t now, bool click)
{
    if (!g.nameOn) return;
    // mode 0 is the editor's RENAME (ext gn_tick allows it on the edit view);
    // modes 1 / 2 belong to the list's CREATE / RENAME prompts.
    const bool editRename = g.nameMode == 0;
    const bool modeView = editRename ? g.view == 1 : g.view == 0;
    const bool modeSlot = editRename ? SlotOfIndex(g_store.active) >= 0
        : g.nameSlot >= 0 && g.nameSlot < g_store.n;
    if (!modeView || !modeSlot || postmatch::Lo() != postmatch::LoState::List) {
        NameEnd(false, "page left"); return;
    }

    bool save = false, cancel = false, paste = false;
    engine::text_input::Key key;
    if (g.nameOwner) {
        while (engine::text_input::Next(key)) {
            if (key.vk == engine::window::kReturn) { save = true; break; }
            if (key.vk == engine::window::kEscape) { cancel = true; break; }
            switch (key.vk) {
            case engine::window::kBack: NameUnselect(g.ne, true); NameDelete(g.ne, true); break;
            case engine::window::kDelete: NameUnselect(g.ne, true); NameDelete(g.ne, false); break;
            case engine::window::kLeft: NameUnselect(g.ne, false); if (g.ne.cur > 0) --g.ne.cur; break;
            case engine::window::kRight: NameUnselect(g.ne, false); if (g.ne.cur < g.ne.n) ++g.ne.cur; break;
            case engine::window::kHome: NameUnselect(g.ne, false); g.ne.cur = 0; break;
            case engine::window::kEnd: NameUnselect(g.ne, false); g.ne.cur = g.ne.n; break;
            default:
                if (!engine::window::KeyDown(engine::window::kControl) && key.ch >= 0x20) {
                    NameUnselect(g.ne, true);
                    if (!NameInsert(g.ne, key.ch)) Sfx("sfx-menu-error");
                }
                break;
            }
        }
        if (engine::window::KeyDown(engine::window::kControl) && engine::text_input::Edge('V')) paste = true;
    }
    if (paste) {
        char buf[256];
        if (engine::text_input::Paste(buf, sizeof buf)) {
            const uint8_t* p = reinterpret_cast<const uint8_t*>(buf);
            while (*p) {
                uint32_t c = 0;
                p = NameDecode(p, &c);
                NameUnselect(g.ne, true);
                if (!NameInsert(g.ne, c == '\r' || c == '\n' || c == '\t' ? ' ' : c)) break;
            }
        }
    }

    const bool lateClick = Frame() - static_cast<uint64_t>(g.clickFrame) < 8;
    if (!lateClick) {
        if (engine::menu_input::CommandEdge(SID("menu-select"), g.hSel)
            || engine::menu_input::CommandEdge(SID("menu-next"), g.hNext)) save = true;
        if (engine::menu_input::CommandEdge(SID("menu-back"), g.hBack)) cancel = true;
    }
    if (engine::menu_input::CommandActive(SID("menu-action")) && !g.hAct) {
        g.hAct = true;
        NameUnselect(g.ne, true);
        NameDelete(g.ne, true);
    }
    if (engine::menu_input::CommandActive(SID("menu-action"))) g.hAct = false;

    static const uint32_t kPad[] = {
        'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z',
        0x104, 0x106, 0x119, 0x114, 0x143, 0x15A, 0x179, 0x17B,
        '0','1','2','3','4','5','6','7','8','9','-','.','\'','!','?','#','&','+'
    };
    const int npad = static_cast<int>(sizeof kPad / sizeof kPad[0]);
    if (engine::menu_input::CommandRepeat(SID("menu-up"), g.hUp, g.nPadUp, now)) {
        NameUnselect(g.ne, false);
        NamePadLetter(g.ne, 1, kPad, npad);
    }
    if (engine::menu_input::CommandRepeat(SID("menu-down"), g.hDown, g.nPadDown, now)) {
        NameUnselect(g.ne, false);
        NamePadLetter(g.ne, -1, kPad, npad);
    }
    if (engine::menu_input::CommandEdge(SID("menu-left"), g.hLeft)) { NameUnselect(g.ne, false); if (g.ne.cur > 0) --g.ne.cur; }
    if (engine::menu_input::CommandEdge(SID("menu-right"), g.hRight)) { NameUnselect(g.ne, false); if (g.ne.cur < g.ne.n) ++g.ne.cur; }

    if (click && !lateClick && g.promptAct > 0) {
        if (g.promptAct == 1) cancel = true;
        else if (g.promptAct == 2) save = true;
        else if (g.promptAct == 3) { NameUnselect(g.ne, true); NameDelete(g.ne, true); }
    }
    if (cancel) { g.repushUntil = Frame() + 10; NameEnd(false, "cancel"); }
    else if (save) NameEnd(true, g.nameMode == 1 ? "create (name box)" : "gear up rename");
}
void SetLoState(postmatch::LoState s)
{
    const postmatch::LoState now = postmatch::Lo();
    if (now == s) return;
    if (s == postmatch::LoState::List && now == postmatch::LoState::None)
        postmatch::NoteLoadoutOpen(false);
    else if (s == postmatch::LoState::Edit && now == postmatch::LoState::List)
        postmatch::NoteLoadoutEdit();
    else if (s == postmatch::LoState::None && now != postmatch::LoState::Match)
        postmatch::NoteLoadoutClose();
}
void GotoEdit()
{
    g.view = 1;
    g.col = 0;
    g.slot = GS_LARGE;
    g.closing = false;
    g.viewT0 = ::GetTickCount64();
        Vis("anim-group.lst", false);
    Vis("anim-group.ed", true);
    RebuildOptions();
    SetLoState(postmatch::LoState::Edit);
}
void GotoList()
{
    g.view = 0;
    g.col = 0;
    g.viewT0 = ::GetTickCount64();
    g.lst = IndexPos(g_store.active, g_store.n);
    g.wcol = PosCol(g.lst, g_store.n);
    ScrollTo(g.lst, g.coff, g.cloff, g_store.n);
    Vis("anim-group.lst", true);
    Vis("anim-group.ed", false);
    SetLoState(postmatch::LoState::List);
}
void EnterPage()
{
    StoreLoad();
    g = State{};
    g.up = true;
    g.widgets = W("anim-group") != 0;
    g.enterMs = g.pageT0 = g.viewT0 = ::GetTickCount64();
    g.lst = IndexPos(g_store.active, g_store.n);
    g.wcol = PosCol(g.lst, g_store.n);
    ScrollTo(g.lst, g.coff, g.cloff, g_store.n);
    Vis("anim-group.lst", true);
    Vis("anim-group.ed", false);
    Vis("anim-group.nb", false);
    Alpha("anim-group", 0.0f);
    g_pageFade = 0.0f;
    for (int k = 0; k < kVisibleRows + kClassCount; ++k) {
        char b[64];
        std::snprintf(b, sizeof b, "anim-group.lst.lsRow%d", k);
        Vis(b, true);
    }
    if (postmatch::Lo() == postmatch::LoState::None && !net::match::liveness::Live())
        postmatch::NoteLoadoutOpen(false);
    if (net::match::liveness::Live()) postmatch::NoteLoadoutOpen(true);
    if (postmatch::Lo() == postmatch::LoState::Match) SnapTake();
}
void LeavePage()
{
    if (g.nameOn) NameEnd(false, "page left");
    g.up = false;
    g.nativePushed = false;
    g.widgets = false;
    // The pre-match CHOOSE stage is driven by the countdown, not by the page:
    // losing the page (engine back) must not turn it into an ordinary GEAR UP.
    const postmatch::LoState lo = postmatch::Lo();
    if (lo != postmatch::LoState::Match && lo != postmatch::LoState::Choose)
        postmatch::NoteLoadoutClose();
}
void ClosePage(bool fromList)
{
    if (!g.up) return;
    if (!fromList) { g.repushUntil = Frame() + 10; GotoList(); return; }
    g.closing = true;
    g.closeAt = Frame() + 6;
}
void SelectLoadout(int idx, bool edit)
{
    StoreLoad();
    if (SlotOfIndex(idx) < 0 && ClassOfIndex(idx) < 0) return;
    // Refuse before touching the saved / active state: a refused pick changes nothing
    // (PickRefused is a no-op unless a live daemon answer makes the limit active).
    if (net::gunlimit::PickRefused(idx)) return;
    uint64_t s4 = 0;
    const Loadout& l = SavedLoadout(idx, s4);
    g_store.active = idx;
    g_s4Current = s4;
    Loadout copy = l; copy.s4 = s4;
    if (net::match::liveness::Live()) {
        g_pending = idx + 1;
        SnapTake();
        WriteLobby(copy, true);
        Sfx("sfx-select");
        char b[64], msg[128];
        LoadoutNameText(idx, b, sizeof b);
        std::snprintf(msg, sizeof msg, "%s equipped - you'll spawn with it next life", b);
        net::notify::Push(net::notify::NTF_LOADOUT, msg, 3.0f);
        TO1_LOG("gearup13: pending mid-match loadout %d\n", idx);
    } else {
        WriteLobby(copy, false);
        Sfx("sfx-select");
    }
    g_store.active = idx;
    StoreSave();
    UserEdit();              // ext feature_loadout_persist: a page pick supersedes a pending launcher file
    SetLoState(net::match::liveness::Live() ? postmatch::LoState::Match : postmatch::LoState::List);
    if (!net::match::liveness::Live()) {
        // ext gu_list_select: a custom first click equips it and keeps the list;
        // only a second click on the already selected custom opens the editor.
        if (edit && SlotOfIndex(idx) >= 0) GotoEdit();
        else if (ClassOfIndex(idx) >= 0) ClosePage(true);
    }
    g.dirty = true;
}
void PromptsList()
{
    nrui::Prompt p[4];
    int act[4] = {};
    const int pos = g.lst;
    const bool custom = SlotOfIndex(PosIndex(pos, g_store.n)) >= 0
        && PosIndex(pos, g_store.n) >= 0 && postmatch::Lo() == postmatch::LoState::List;
    const bool cr = pos == g_store.n;
    const bool canNew = g_store.n < kCustomMax && postmatch::Lo() == postmatch::LoState::List;
    p[0] = { "W A S D", "D-PAD", "MOVE", true };         act[0] = 0;
    p[1] = { "menu:select", "menu:select", cr ? "CREATE" : custom ? "EDIT" : "EQUIP", cr ? canNew : true }; act[1] = 2;
    p[2] = { "menu:next", "menu:next", "RENAME", custom };    act[2] = 5;
    p[3] = { "menu:back", "menu:back", "BACK", true };      act[3] = 1;
    g_promptN = 4;
    for (int i = 0; i < g_promptN; ++i) g_promptAct[i] = act[i];
    nrui::Prompts(p, g_promptN);
}
void PromptsEdit()
{
    nrui::Prompt p[6];
    int act[6] = {};
    int n = 0;
    auto put = [&](const char* kb, const char* pad, const char* label, int a) {
        if (n < 6) { p[n] = { kb, pad, label, true }; act[n++] = a; }
    };
    if (g.col == 0) put("D", "RIGHT", "OPTIONS", 0);
    else {
        const Option& o = g_nopt > 0 && g.opt >= 0 && g.opt < g_nopt ? g_opts[g.opt] : g_opts[0];
        if (o.kind == GO_SKILL && g_defs[o.row].nlv > 1) put("A / D", "LEFT / RIGHT", "LEVEL", 0);
        else if (o.kind == GO_GUN && o.sj >= 0) put("A / D", "LEFT / RIGHT", "SUPPRESSOR", 0);
        else put("A", "LEFT", "SLOTS", 0);
    }
    put("W / S", "D-PAD", "MOVE", 0);
    put("menu:next", "menu:next", "RENAME", 5);
    put("R", "menu:action", "RESET LOADOUT", 3);
    put("menu:select", "menu:select", g.col == 0 ? "CHOOSE" : "EQUIP", 2);
    put("menu:back", "menu:back", "BACK", 1);
    g_promptN = n;
    for (int i = 0; i < g_promptN; ++i) g_promptAct[i] = act[i];
    nrui::Prompts(p, g_promptN);
}
void PromptsName()
{
    nrui::Prompt p[3] = {
        { "BKSP", "menu:action", "DELETE", true },
        { "ENTER", "menu:select", g.nameMode == 1 ? "CREATE" : "SAVE", true },
        { "ESC", "menu:back", "CANCEL", true },
    };
    int act[3] = { 3, 2, 1 };
    g_promptN = 3;
    for (int i = 0; i < 3; ++i) g_promptAct[i] = act[i];
    nrui::Prompts(p, 3);
}
void StripTags(const char* in, char* out, size_t cap) noexcept
{
    if (!out || cap == 0) return;
    out[0] = 0;
    if (!in) return;
    size_t o = 0;
    bool tag = false;
    for (const char* p = in; *p && o + 1 < cap; ++p) {
        if (*p == '<') { tag = true; continue; }
        if (tag) { if (*p == '>') tag = false; continue; }
        out[o++] = *p;
    }
    out[o] = 0;
}
void DrawNameBox(uint64_t now)
{
    Vis("anim-group.nb", g.nameOn);
    if (!g.nameOn) return;
    char b[160];
    core::NameText(b, sizeof b, g.ne, now);
    Txt("anim-group.nb.nbField", b);
    Txt("anim-group.nb.nbHead", "NAME YOUR LOADOUT");
    Txt("anim-group.nb.nbSub", "UP TO 20 LETTERS");
    Txt("anim-group.nb.nbHint", engine::menu_input::PadMode()
        ? "UP / DOWN LETTER   LEFT / RIGHT MOVE" : "TYPE A NAME");
    PromptsName();
}
void DrawList(uint64_t now)
{
    StoreLoad();
    ScrollTo(g.lst, g.coff, g.cloff, g_store.n);
    const bool canNew = g_store.n < kCustomMax && postmatch::Lo() == postmatch::LoState::List;
    for (int w = 0; w < kVisibleRows + kClassCount; ++w) {
        const int pos = core::WidPos(w, g.coff, g_store.n);
        char base[80];
        std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d", w);
        Vis(base, pos >= 0);
        if (pos < 0) continue;
        const int idx = PosIndex(pos, g_store.n);
        const bool cr = pos == g_store.n;
        const bool foc = pos == g.lst;
        const bool blocked = !cr && idx >= 0 && net::gunlimit::RowBlocked(idx);
        char b[96];
        std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d.lsName%d", w, w);
        if (cr) {
            Fit(base, "+ CREATE LOADOUT", 640.0f, 33.0f, !foc);
            char tag[64];
            std::snprintf(tag, sizeof tag, "%d | %d", g_store.n, kCustomMax);
            std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d.lsTag%d", w, w);
            Txt(base, tag);
        } else {
            char nm[64];
            LoadoutNameText(idx, nm, sizeof nm);
            Fit(base, nm, 640.0f, 33.0f, !foc);
            std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d.lsTag%d", w, w);
            std::snprintf(b, sizeof b, "%s", blocked ? "<font color=\"#F0F0F0\">TOO MANY</font>"
                : idx == g_store.active ? "<font color=\"#D9D86A\">EQUIPPED</font>" : "");
            Txt(base, b);
        }
        std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d.ls%dFill", w, w);
        FadePath(base, foc || g.hovLst == pos, now);
        std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d.ls%dFo", w, w);
        FadePath(base, foc, now);
        std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d", w);
        Alpha(base, blocked || (cr && !canNew) ? 0.35f : 1.0f);
    }
    nrui::Section("anim-group.lst.lsSecC", 148.0f, 1180.0f, 300.0f, "CUSTOM LOADOUTS", nullptr, 36.0f);
    nrui::Section("anim-group.lst.lsSecL", 148.0f, 1180.0f, 1060.0f, "CLASSES", nullptr, 36.0f);
    nrui::ScrollV("anim-group.lst.lsSc", 1210.0f, 352.0f, 984.0f, 442.4f, g.coff, kVisibleRows, g_store.n + 1);

    // The right-hand panel shows the tweened preview position, not the cursor.
    const int pvPos = g.pv >= 0 && g.pv < g_store.n + 1 + kClassCount ? g.pv : g.lst;
    const int pvIdx = PosIndex(pvPos, g_store.n);
    const bool pvNew = pvPos == g_store.n;
    Loadout live;
    uint64_t s4 = 0;
    const Loadout* shown = nullptr;
    if (pvNew) {
        static Loadout blank;
        DefaultCustom(blank);
        shown = &blank;
    } else if (pvIdx >= 0) {
        shown = &ListLoadout(pvIdx, live, s4);
    }
    if (shown) {
        static const int kPreviewSlot[3] = { GS_SMALL, GS_LARGE, GS_PURCH };
        for (int k = 0; k < 3; ++k) {
            const int ws = SlotWeapon(kPreviewSlot[k]);
            const RowInfo r = Row(ws, shown->w[ws]);
            const bool none = shown->w[ws] == kEmptyRow;
            char b[80];
            std::snprintf(b, sizeof b, "anim-group.lst.lgIc%d", k);
            Img(b, none ? GU_NONE_ICON : r.icon);
            std::snprintf(b, sizeof b, "anim-group.lst.lgNm%d", k);
            Fit(b, none ? SlotNoneName(kPreviewSlot[k]) : r.name, 820.0f, 42.0f);
        }
        for (int k = 0; k < 4; ++k) {
            const uint64_t v = pvNew ? 0 : SlotSkill(*shown, k, s4);
            const int id = SkillId(v), lv = SkillLevel(v);
            char b[96], nm[96];
            std::snprintf(b, sizeof b, "anim-group.lst.lskIc%d", k);
            Img(b, id > 0 ? SkillIcon(id) : GU_EMPTY_ICON);
            if (id > 0) std::snprintf(nm, sizeof nm, "%s%s", kSkills[id].name,
                kSkills[id].nlv > 1 ? " " : "");
            else nm[0] = 0;
            if (id > 0 && kSkills[id].nlv > 1)
                std::snprintf(nm + std::strlen(nm), sizeof nm - std::strlen(nm), "%s", Roman(lv));
            std::snprintf(b, sizeof b, "anim-group.lst.lskNm%d", k);
            Fit(b, nm, 820.0f, 39.0f);
        }
    }
    char nm[64], desc[512];
    if (pvNew) {
        std::snprintf(nm, sizeof nm, "%s", "CREATE LOADOUT");
        std::snprintf(desc, sizeof desc, "%s", g_store.n >= kCustomMax
            ? "You have the most custom loadouts there can be."
            : postmatch::Lo() != postmatch::LoState::List
                ? "New loadouts are made in GEAR UP from the menu."
                : "Make a new custom loadout. SELECT to name it, then choose its gear.");
    } else if (pvIdx >= 0) {
        LoadoutNameText(pvIdx, nm, sizeof nm);
        const int c = ClassOfIndex(pvIdx);
        std::snprintf(desc, sizeof desc, "%s", c >= 0 ? kClasses[c].desc : "Your own loadout. SELECT to change its gear.");
        if (shown && net::gunlimit::RowBlocked(pvIdx)) {
            // ext gl_detail_prefix: the dimmed row's description starts with the
            // tag-stripped "Too many of <GUN> on team." (gu_nofont).
            const char* gun = glcore::NameOf(net::ui::gearup13::LoadoutLimitMask(pvIdx));
            char pref[128], stripped[128], combined[512];
            std::snprintf(pref, sizeof pref, glcore::DetailPrefix(), gun ? gun : "?");
            StripTags(pref, stripped, sizeof stripped);
            std::snprintf(combined, sizeof combined, "%s%s", stripped, desc);
            std::snprintf(desc, sizeof desc, "%s", combined);
        }
    } else {
        nm[0] = 0; desc[0] = 0;
    }
    Fit("anim-group.lst.lsName", nm, 1000.0f, 60.0f);
    Desc("anim-group.lst.lsDesc", desc, 1000.0f, 36.0f, 560.0f);
    Fit("anim-group.lst.lsPerk", pvIdx == g_store.active ? net::clan::perk::GearUpLine() : "", 1160.0f, 30.0f);
    Txt("anim-group.lst.lsCur", pvIdx == g_store.active ? "THIS IS YOUR CURRENT LOADOUT" : "");
    char lp[32];
    LpText(lp, sizeof lp, shown ? kLpTotal - LoadoutCost(*shown) : kLpTotal);
    Txt("anim-group.lst.lsLP", lp);
    Bar("anim-group.lst.lsLBF", 2700.0f, 3700.0f, 1243.0f,
        shown ? static_cast<float>(kLpTotal - LoadoutCost(*shown)) / kLpTotal : 1.0f);
    PromptsList();
    DrawNameBox(now);
}
void DrawSlots(uint64_t now)
{
    const Loadout cur = Current();
    for (int s = 0; s < kSlots; ++s) {
        const bool act = g.slot == s;
        char b[96];
        const int ws = SlotWeapon(s);
        const int id = IsSkillSlot(s) ? SkillId(SlotSkill(cur, s - GS_SK1, g_s4Current)) : 0;
        const bool none = IsSkillSlot(s) ? id == 0 : cur.w[ws] == kEmptyRow;
        const RowInfo r = IsSkillSlot(s) ? RowInfo{} : Row(ws, cur.w[ws]);
        char name[128], cost[32];
        if (IsSkillSlot(s)) {
            const int lv = SkillLevel(SlotSkill(cur, s - GS_SK1, g_s4Current));
            std::snprintf(name, sizeof name, "%s%s", id > 0 ? kSkills[id].name : "NOTHING",
                id > 0 && lv > 0 ? " " : "");
            if (id > 0 && lv > 0) std::snprintf(name + std::strlen(name), sizeof name - std::strlen(name), "%s", Roman(lv));
            CostText(cost, sizeof cost, id > 0 ? SkillCost(id, lv) : 0);
        } else {
            std::snprintf(name, sizeof name, "%s", none ? SlotNoneName(s) : r.name);
            CostText(cost, sizeof cost, none ? 0 : r.lp);
        }
        std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slTh%d.slIc%d", s, s, s);
        Img(b, none ? GU_NONE_ICON : IsSkillSlot(s) ? SkillIcon(id) : r.icon);
        Alpha(b, act ? 1.0f : 0.6f);
        std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slNm%d", s, s);
        Fit(b, name, 480.0f, 45.0f, !act);
        std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slCo%d", s, s);
        Fit(b, cost, 190.0f, 39.0f, !act);
        std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slB%dF", s, s);
        Bar(b, 304.0f, 972.0f, 160.0f, none ? 0.0f
            : static_cast<float>(IsSkillSlot(s) ? SkillCost(id, SkillLevel(SlotSkill(cur, s - GS_SK1, g_s4Current))) : r.lp) / kLpTotal);
        std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slTh%d.sl%dFill", s, s, s);
        FadePath(b, act || g.hovSlot == s, now);
        std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slTh%d.sl%dFo", s, s, s);
        FadePath(b, act, now);
        std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slRuT%d", s, s);
        FadePath(b, act, now);
        std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slRuB%d", s, s);
        FadePath(b, act, now);
    }
}
void DrawOptions(uint64_t now)
{
    const Loadout cur = Current();
    const char* head = SlotHead(g.slot);
    char sec[96];
    std::snprintf(sec, sizeof sec, "anim-group.ed.edHd");
    nrui::Section(sec, 1272.0f, 2500.0f, 300.0f, head, nullptr, 45.0f);
    for (int k = 0; k < kOptRows; ++k) {
        const int i = g.off + k;
        const bool have = i < g_nopt;
        char row[64];
        std::snprintf(row, sizeof row, "anim-group.ed.op%d", k);
        Vis(row, have);
        if (!have) continue;
        const OptView v = ViewOption(g_opts[i], cur);
        const bool foc = g.col == 1 && g.opt == i;
        char b[96];
        // The cost / state word is fitted first; the EQUIPPED chip takes its
        // translated width instead of the cost text on the equipped row.
        float cw = v.eq ? nrcore::Est(engine::locale::Tr("EQUIPPED"), 30.0f) * 1.06f + 32.0f
            : core::Est(engine::locale::Tr(v.cost), 36.0f);
        if (cw > 250.0f) cw = 250.0f;
        else if (cw < 70.0f) cw = 70.0f;
        std::snprintf(b, sizeof b, "anim-group.ed.op%d.opNm%d", k, k);
        Fit(b, v.name, 1184.0f - 236.0f - cw - 30.0f, 42.0f, !foc);
        std::snprintf(b, sizeof b, "anim-group.ed.op%d.opCo%d", k, k);
        Fit(b, v.eq ? "" : v.cost, 250.0f, 36.0f);
        std::snprintf(b, sizeof b, "anim-group.ed.op%d.opEq%d", k, k);
        nrui::Chip(b, "EQUIPPED", 0.0f, 1184.0f, 30.0f);
        std::snprintf(b, sizeof b, "anim-group.ed.op%d.opEq%dBg", k, k);
        Vis(b, v.eq);
        std::snprintf(b, sizeof b, "anim-group.ed.op%d.opEq%dTx", k, k);
        Vis(b, v.eq);
        std::snprintf(b, sizeof b, "anim-group.ed.op%d.opIc%d", k, k);
        Img(b, v.icon);
        Alpha(b, foc ? 1.0f : 0.55f);
        std::snprintf(b, sizeof b, "anim-group.ed.op%d.op%dFill", k, k);
        FadePath(b, foc || g.hovOpt == i, now);
        std::snprintf(b, sizeof b, "anim-group.ed.op%d.op%dFo", k, k);
        FadePath(b, foc, now);
        Alpha(row, v.dim ? 0.45f : 1.0f);
    }
    const bool sb = g_nopt > kOptRows;
    Vis("anim-group.ed.opSbT", sb);
    Vis("anim-group.ed.opSbH", sb);
    if (sb) {
        const uint64_t thumb = W("anim-group.ed.opSbH");
        if (thumb) {
            engine::widget::Scale(thumb, 1.0f, static_cast<float>(kOptRows) / static_cast<float>(g_nopt));
            engine::widget::Pivot(thumb, 2526.0f,
                392.0f + (1784.0f - 392.0f) * static_cast<float>(g.off) / static_cast<float>(g_nopt));
        }
    }
}
void DrawDetails(uint64_t now)
{
    const Loadout cur = Current();
    const Option* op = g.opt >= 0 && g.opt < g_nopt ? &g_opts[g.opt] : nullptr;
    const OptView v = op ? ViewOption(*op, cur) : OptView{};
    char nm[160] = {}, ic[160] = {}, cs[64] = {}, ds[700] = {};
    std::snprintf(ic, sizeof ic, "%s", GU_EMPTY_ICON);
    bool showSt = false, showLv = false, showTg = false, showPu = false;
    int tgv = -1, stat[4] = {};
    char tgCo[2][24] = { {}, {} };
    uint32_t puCost = 0, puAcost = 0, puStart = 0;
    const char* puIc = GU_NONE_ICON, *puAm = nullptr;
    if (!op || op->kind == GO_NONE) {
        std::snprintf(nm, sizeof nm, "%s", v.name);
        std::snprintf(ic, sizeof ic, "%s", v.icon);
        std::snprintf(cs, sizeof cs, "%s", "FREE");
        std::snprintf(ds, sizeof ds, "%s", v.desc);
    } else if (op->kind == GO_SKILL) {
        const int id = static_cast<int>(op->row), lv = std::clamp(g_level[id], 1, 3);
        std::snprintf(nm, sizeof nm, "%s", kSkills[id].name);
        std::snprintf(ic, sizeof ic, "streaming/t2r/icons/skill-%s.png", kSkills[id].slug);
        if (SkillUnlocked(id, lv)) std::snprintf(cs, sizeof cs, "%s %d LP", Roman(lv), SkillCost(id, lv));
        else std::snprintf(cs, sizeof cs, "%s LOCKED", Roman(lv));
        showLv = true;
    } else {
        const int ws = SlotWeapon(g.slot);
        const uint32_t er = OptionRowNow(g.slot, *op, cur);
        const RowInfo shown = Row(ws, er), base = Row(ws, op->base);
        std::snprintf(nm, sizeof nm, "%s", shown.name);
        std::snprintf(ic, sizeof ic, "%s", shown.icon);
        if (shown.lp > 0) std::snprintf(cs, sizeof cs, "%d LP", shown.lp);
        else std::snprintf(cs, sizeof cs, "%s", "FREE");
        if (op->kind == GO_GUN) {
            std::snprintf(ds, sizeof ds, "%s", shown.desc);
            std::snprintf(nm, sizeof nm, "%s", shown.name && *shown.name ? shown.name : base.name);
            core::GunStatsFor(base.sid, stat);
            showSt = true;
            if (op->sj >= 0) {
                showTg = true;
                tgv = OptionVariant(g.slot, *op, cur);
                const RowInfo plain = Row(ws, op->row), supp = Row(ws, static_cast<uint32_t>(op->sj));
                if (plain.lp > 0) std::snprintf(tgCo[0], sizeof tgCo[0], "%d LP", plain.lp);
                else std::snprintf(tgCo[0], sizeof tgCo[0], "%s", "FREE");
                if (supp.lp > 0) std::snprintf(tgCo[1], sizeof tgCo[1], "%d LP", supp.lp);
                else std::snprintf(tgCo[1], sizeof tgCo[1], "%s", "FREE");
                if (tgv == 1 && shown.desc && *shown.desc) {
                    char tmp[700];
                    std::snprintf(tmp, sizeof tmp, "%s\nHides shots from appearing on enemy radar.", shown.desc);
                    std::snprintf(ds, sizeof ds, "%s", tmp);
                } else if (tgv == 1) {
                    std::snprintf(ds, sizeof ds, "%s", "Hides shots from appearing on enemy radar.");
                }
            }
        } else {
            const char* d0 = shown.desc ? shown.desc : "";
            std::snprintf(ds, sizeof ds, "%s%sOnce bought it is yours again at every spawn.",
                d0, *d0 ? "\n\n" : "");
            showPu = true;
            puCost = shown.buy;
            puAcost = shown.ammoCost && shown.ammoAmount ? shown.ammoCost : 0;
            puStart = puAcost || shown.start ? shown.start : 0;
            puIc = shown.icon;
            puAm = core::AmmoIcon(shown.sid);
        }
    }
    Img("anim-group.ed.dt.dtIc", ic);
    Fit("anim-group.ed.dt.dtNm", nm, 1040.0f, 63.0f);
    Txt("anim-group.ed.dt.dtCo", cs);
    {
        char chip[96];
        std::snprintf(chip, sizeof chip, "anim-group.ed.dt.dtEq");
        const float x = 2660.0f + nrcore::Est(engine::locale::Tr(cs), 42.0f) * 1.06f + 28.0f;
        nrui::Chip(chip, "EQUIPPED", x, 0.0f, 30.0f);
        std::snprintf(chip, sizeof chip, "anim-group.ed.dt.dtEqBg");
        Vis(chip, v.eq);
        std::snprintf(chip, sizeof chip, "anim-group.ed.dt.dtEqTx");
        Vis(chip, v.eq);
    }
    Desc("anim-group.ed.dt.dtDesc", showLv ? "" : ds, 1040.0f, 39.0f,
        showTg ? 200.0f : showPu ? 420.0f : showSt ? 420.0f : 900.0f);
    Txt("anim-group.ed.dt.dtVar", "");
    Vis("anim-group.ed.dt.dtSt", showSt);
    Vis("anim-group.ed.dt.dtTg", showTg);
    Vis("anim-group.ed.dt.dtPu", showPu);
    if (showPu) {
        char p[128], nb[24];
        std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow0.puIc0");
        Img(p, puIc);
        std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow0.puN0");
        std::snprintf(nb, sizeof nb, "%u", puCost);
        Txt(p, nb);
        std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow0");
        Vis(p, puCost != 0);
        std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow1");
        Vis(p, puAcost != 0);
        if (puAcost) {
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow1.puIc1");
            Img(p, puAm);
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow1.puN1");
            std::snprintf(nb, sizeof nb, "%u", puAcost);
            Txt(p, nb);
        }
        const bool starts = puStart != 0;
        Vis("anim-group.ed.dt.dtPu.puStLb", starts);
        Vis("anim-group.ed.dt.dtPu.puStIc", starts);
        Vis("anim-group.ed.dt.dtPu.puStN", starts);
        if (starts) {
            Txt("anim-group.ed.dt.dtPu.puStLb", "Starts with:");
            Img("anim-group.ed.dt.dtPu.puStIc", puAm);
            std::snprintf(nb, sizeof nb, "%u", puStart);
            Txt("anim-group.ed.dt.dtPu.puStN", nb);
        }
    }
    for (int k = 0; k < 2; ++k) {
        char p[128];
        std::snprintf(p, sizeof p, "anim-group.ed.dt.dtTg.tgB%d.tgNm%d", k, k);
        Fit(p, k ? "SUPPRESSED" : "UNSUPPRESSED", 440.0f, 30.0f, !(showTg && tgv == k));
        std::snprintf(p, sizeof p, "anim-group.ed.dt.dtTg.tgB%d.tgCo%d", k, k);
        Txt(p, tgCo[k]);
        std::snprintf(p, sizeof p, "anim-group.ed.dt.dtTg.tgB%d.tg%dFo", k, k);
        FadePath(p, showTg && tgv == k, now);
        std::snprintf(p, sizeof p, "anim-group.ed.dt.dtTg.tgB%d.tg%dFill", k, k);
        FadePath(p, showTg && (tgv == k || g.hovTg == k), now);
    }
    Vis("anim-group.ed.dt.dtLv", showLv);
    if (showSt) {
        for (int st = 0; st < 4; ++st) {
            char p[128], nb[24];
            std::snprintf(nb, sizeof nb, "%d | 10", stat[st]);
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtSt.stN%d", st);
            Txt(p, nb);
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtSt.st%dF", st);
            Bar(p, 2660.0f, 3700.0f, 1352.0f + 128.0f * static_cast<float>(st) + 39.0f,
                static_cast<float>(stat[st]) / 10.0f);
        }
    }
    if (showLv) {
        const int id = static_cast<int>(op->row), sk = g.slot - GS_SK1;
        const int in = OtherSkillSlot(id, sk);
        const uint64_t curv = SlotSkill(cur, sk, g_s4Current);
        for (int k = 0; k < 3; ++k) {
            const bool on = k < g_defs[id].nlv;
            char p[128], hd[96] = {};
            if (on) {
                if (!SkillUnlocked(id, k + 1)) std::snprintf(hd, sizeof hd, "%s - LOCKED", Roman(k + 1));
                else if (in == sk && SkillLevel(curv) == k + 1)
                    std::snprintf(hd, sizeof hd, "%s - %d LP - EQUIPPED", Roman(k + 1), SkillCost(id, k + 1));
                else std::snprintf(hd, sizeof hd, "%s - %d LP", Roman(k + 1), SkillCost(id, k + 1));
            }
            const float a = on ? (k + 1 == g_level[id] || g.hovLvl == k ? 1.0f : 0.45f) : 0.0f;
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtLv.lvHd%d", k);
            Txt(p, hd);
            Alpha(p, a);
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtLv.lvTx%d", k);
            Txt(p, on ? SkillDescription(id, k + 1) : "");
            Alpha(p, a);
        }
    }
}
void DrawEdit(uint64_t now)
{
    DrawSlots(now);
    DrawOptions(now);
    DrawDetails(now);
    char lp[32];
    LpText(lp, sizeof lp, kLpTotal - LoadoutCost(Current()));
    Txt("anim-group.ed.lpN", lp);
    Bar("anim-group.ed.lpBF", 2660.0f, 3700.0f, 355.0f,
        static_cast<float>(kLpTotal - LoadoutCost(Current())) / kLpTotal);
    PromptsEdit();
    DrawNameBox(now);
}
void EnterSlot(int s)
{
    if (s < 0 || s >= kSlots) return;
    g.slot = s;
    g.col = 0;
    RebuildOptions();
    Sfx("sfx-cycle");
}
void ListInput(uint64_t now, bool click)
{
    const int n = g_store.n + 1 + kClassCount;
    if (engine::menu_input::CommandRepeat(SID("menu-up"), g.hUp, g.nUp, now)) {
        g.lst = (g.lst + n - 1) % n; g.wcol = PosCol(g.lst, g_store.n); ScrollTo(g.lst, g.coff, g.cloff, g_store.n); Sfx("sfx-cycle");
    }
    if (engine::menu_input::CommandRepeat(SID("menu-down"), g.hDown, g.nDown, now)) {
        g.lst = (g.lst + 1) % n; g.wcol = PosCol(g.lst, g_store.n); ScrollTo(g.lst, g.coff, g.cloff, g_store.n); Sfx("sfx-cycle");
    }
    if (engine::menu_input::CommandEdge(SID("menu-left"), g.hLeft) || engine::menu_input::CommandEdge(SID("menu-right"), g.hRight)) {
        const int row = 1 - PosRow(g.lst, g_store.n);
        const int col = std::clamp(g.wcol, 0, RowLen(row, g_store.n) - 1);
        g.lst = RcPos(row, col, g_store.n);
        ScrollTo(g.lst, g.coff, g.cloff, g_store.n);
        Sfx("sfx-cycle");
    }
    const int wn = engine::menu_input::WheelNotches();
    if (wn && g_store.n + 1 > kVisibleRows) {
        g.coff = ScrollWindow(g.coff, g_store.n + 1, wn, kVisibleRows);
        if (PosRow(g.lst, g_store.n) == 0 && (g.lst < g.coff || g.lst >= g.coff + kVisibleRows))
            g.lst = std::clamp(g.lst, g.coff, g.coff + kVisibleRows - 1);
    }
    if (click && g.hovLst >= 0) {
        g.lst = g.hovLst;
        g.wcol = PosCol(g.lst, g_store.n);
        g.clickFrame = static_cast<int>(Frame());
        click = false;
        if (g.promptAct == 1) { ClosePage(true); return; }
        if (g.promptAct == 2) { SelectLoadout(PosIndex(g.lst, g_store.n), true); return; }
        if (g.promptAct == 5) {
            const int idx = PosIndex(g.lst, g_store.n);
            if (SlotOfIndex(idx) >= 0 && postmatch::Lo() == postmatch::LoState::List) {
                char def[64];
                LoadoutNameText(idx, def, sizeof def);
                NameBegin(2, SlotOfIndex(idx), def);
            }
            return;
        }
        // ext gu13_tick: a row click selects; clicking the already selected
        // custom loadout opens its editor.
        const int idx = PosIndex(g.lst, g_store.n);
        if (g.lst == g_store.n) NameCreate();
        else if (idx >= 0) {
            const bool again = idx == g_store.active && SlotOfIndex(idx) >= 0
                && postmatch::Lo() == postmatch::LoState::List;
            SelectLoadout(idx, again);
        }
        return;
    } else if (click && g.promptAct == 1) { ClosePage(true); return; }
    else if (click && g.promptAct == 2) { SelectLoadout(PosIndex(g.lst, g_store.n), true); return; }
    else if (click && g.promptAct == 5) {
        const int idx = PosIndex(g.lst, g_store.n);
        if (SlotOfIndex(idx) >= 0 && postmatch::Lo() == postmatch::LoState::List) {
            char def[64];
            LoadoutNameText(idx, def, sizeof def);
            NameBegin(2, SlotOfIndex(idx), def);
        }
        return;
    }

    const bool sel = engine::menu_input::CommandEdge(SID("menu-select"), g.hSel);
    if (sel && Frame() - static_cast<uint64_t>(g.clickFrame) >= 8) {
        const int idx = PosIndex(g.lst, g_store.n);
        if (g.lst == g_store.n) NameCreate();
        else if (idx >= 0) {
            const bool again = idx == g_store.active && SlotOfIndex(idx) >= 0;
            SelectLoadout(idx, again);
        }
    }
    if (!sel) {
        const bool next = engine::menu_input::CommandEdge(SID("menu-next"), g.hNext)
            || engine::text_input::Edge('E');
        if (next) {
            const int idx = PosIndex(g.lst, g_store.n);
            if (SlotOfIndex(idx) >= 0 && postmatch::Lo() == postmatch::LoState::List) {
                char def[64];
                LoadoutNameText(idx, def, sizeof def);
                NameBegin(2, SlotOfIndex(idx), def);
            }
        }
    }
}
void EditInput(uint64_t now, bool click)
{
    const bool rst = engine::menu_input::CommandEdge(SID("menu-action"), g.hAct)
        || engine::window::KeyDown('R') && !g.hR;
    g.hR = engine::window::KeyDown('R');
    if (rst) ResetLoadout();

    // ext gearup13.c: menu-next / E / the RENAME prompt start the name box on
    // the edit view too (only the LO_LIST state may create / rename).
    if (postmatch::Lo() == postmatch::LoState::List && SlotOfIndex(g_store.active) >= 0
        && (engine::menu_input::CommandEdge(SID("menu-next"), g.hNext)
            || engine::text_input::Edge('E') || (click && g.promptAct == 5))) {
        char def[64];
        LoadoutNameText(g_store.active, def, sizeof def);
        NameBegin(0, SlotOfIndex(g_store.active), def);
        g.clickFrame = static_cast<int>(Frame());
        return;
    }

    const int wn = engine::menu_input::WheelNotches();
    if (wn && g_nopt > kOptRows) {
        g.off = ScrollWindow(g.off, g_nopt, wn, kOptRows);
        if (g.opt < g.off || g.opt >= g.off + kOptRows)
            g.opt = std::clamp(g.opt, g.off, g.off + kOptRows - 1);
    }
    if (click) {
        g.clickFrame = static_cast<int>(Frame());
        if (g.promptAct == 1) { ClosePage(false); return; }
        if (g.promptAct == 2) {
            if (g.col == 0) g.col = 1;
            else if (g_nopt > 0 && g.opt >= 0 && g.opt < g_nopt) Equip(g_opts[g.opt]);
            return;
        }
        if (g.promptAct == 3) { ResetLoadout(); return; }
        if (g.hovLvl >= 0 && g.col == 1 && g_nopt > 0 && g.opt >= 0 && g.opt < g_nopt
            && g_opts[g.opt].kind == GO_SKILL) {
            const int id = static_cast<int>(g_opts[g.opt].row);
            const int old = g_level[id];
            g_level[id] = g.hovLvl + 1;
            if (!SkillUnlocked(id, g_level[id]) || g_defs[id].nlv < g_level[id]) {
                Equip(g_opts[g.opt]);
                g_level[id] = old;
            } else Equip(g_opts[g.opt]);
            return;
        }
        if (g.hovTg >= 0 && g.col == 1 && g_nopt > 0 && g.opt >= 0 && g.opt < g_nopt
            && g_opts[g.opt].kind == GO_GUN && g_opts[g.opt].sj >= 0) {
            SetVariant(g.hovTg);
            return;
        }
        if (g.hovOpt >= 0) {
            g.col = 1;
            FocusOption(g.hovOpt, g_nopt, g.opt, g.off);
            if (g_nopt > 0 && g.opt >= 0 && g.opt < g_nopt) Equip(g_opts[g.opt]);
            return;
        }
        if (g.hovSlot >= 0) {
            if (g.hovSlot != g.slot) EnterSlot(g.hovSlot);
            else { g.col = 1; Sfx("sfx-select"); }
            return;
        }
    }

    if (g.col == 0) {
        if (engine::menu_input::CommandRepeat(SID("menu-up"), g.hUp, g.nUp, now))
            EnterSlot((g.slot + kSlots - 1) % kSlots);
        if (engine::menu_input::CommandRepeat(SID("menu-down"), g.hDown, g.nDown, now))
            EnterSlot((g.slot + 1) % kSlots);
        if (engine::menu_input::CommandEdge(SID("menu-right"), g.hRight)
            || engine::menu_input::CommandEdge(SID("menu-select"), g.hSel)
            && Frame() - static_cast<uint64_t>(g.clickFrame) >= 8)
            g.col = 1;
        return;
    }

    if (engine::menu_input::CommandRepeat(SID("menu-up"), g.hUp, g.nUp, now)) {
        FocusOption(g.opt > 0 ? g.opt - 1 : g_nopt - 1, g_nopt, g.opt, g.off); Sfx("sfx-cycle");
    }
    if (engine::menu_input::CommandRepeat(SID("menu-down"), g.hDown, g.nDown, now)) {
        FocusOption(g_nopt > 0 ? (g.opt + 1) % g_nopt : 0, g_nopt, g.opt, g.off); Sfx("sfx-cycle");
    }
    if (g_nopt <= 0) return;
    const Option& o = g_opts[std::clamp(g.opt, 0, g_nopt - 1)];
    if (o.kind == GO_GUN && o.sj >= 0) {
        if (engine::menu_input::CommandEdge(SID("menu-left"), g.hLeft)) { SetVariant(0); return; }
        if (engine::menu_input::CommandEdge(SID("menu-right"), g.hRight)) { SetVariant(1); return; }
    } else if (o.kind == GO_SKILL && g_defs[o.row].nlv > 1) {
        if (engine::menu_input::CommandEdge(SID("menu-left"), g.hLeft)) {
            if (g_level[o.row] > 1) --g_level[o.row];
            else { g.col = 0; return; }
            Equip(o); return;
        }
        if (engine::menu_input::CommandEdge(SID("menu-right"), g.hRight)) {
            if (g_level[o.row] < g_defs[o.row].nlv) ++g_level[o.row];
            Equip(o); return;
        }
    } else if (engine::menu_input::CommandEdge(SID("menu-left"), g.hLeft)) { g.col = 0; return; }
    if (engine::menu_input::CommandEdge(SID("menu-select"), g.hSel)
        && Frame() - static_cast<uint64_t>(g.clickFrame) >= 8)
        Equip(o);
}
void BackInput()
{
    const bool back = engine::menu_input::CommandEdge(SID("menu-back"), g.hBack)
        || engine::text_input::Edge(engine::window::kEscape);
    if (!back) return;
    if (g.view == 1 && g.col == 1) { g.col = 0; return; }
    if (g.view == 1) { g.repushUntil = Frame() + 10; GotoList(); return; }
    ClosePage(true);
}
void PageFade(uint64_t now)
{
    const float dt = std::min(50.0f, static_cast<float>(now - g.pageT0));
    g.pageT0 = now;
    if (g_pageFade < 1.0f) {
        const float t = std::clamp(static_cast<float>(now - g.enterMs) / 220.0f, 0.0f, 1.0f);
        g_pageFade = 1.0f - (1.0f - t) * (1.0f - t);
        (void)dt;
        Alpha("anim-group", g_pageFade);
    }
}
void ViewSlide(uint64_t now)
{
    const float t = std::clamp(static_cast<float>(now - g.viewT0) / 170.0f, 0.0f, 1.0f);
    const float dx = (1.0f - core::Ease(t)) * 14.0f;
    const char* group = g.view == 1 ? "anim-group.ed" : "anim-group.lst";
    const uint64_t w = W(group);
    if (w) engine::widget::Pivot(w, dx, 0.0f);
}
} // namespace net::ui::gearup13
