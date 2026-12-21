#include "net/ui/gearup13/gearup13-data.hpp"

namespace net::ui::gearup13 {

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

} // namespace net::ui::gearup13
