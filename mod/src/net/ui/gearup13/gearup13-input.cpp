#include "net/ui/gearup13/gearup13-data.hpp"

namespace net::ui::gearup13 {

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

} // namespace net::ui::gearup13
