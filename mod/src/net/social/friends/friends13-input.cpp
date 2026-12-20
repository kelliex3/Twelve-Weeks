#include "net/social/friends/friends13-internal.hpp"

namespace net::friends13::detail {

        void Edited() { g_panel.editMs = Now(); g_panel.dirty = true; }
        int PrevCh(int i)
        {
            if (i > 0) i--;
            while (i > 0 && (static_cast<unsigned char>(g_panel.buf[i]) & 0xC0) == 0x80) i--;
            return i;
        }
        int NextCh(int i)
        {
            if (i < g_panel.blen) i++;
            while (i < g_panel.blen && (static_cast<unsigned char>(g_panel.buf[i]) & 0xC0) == 0x80) i++;
            return i;
        }
        void Cut(int from, int to)
        {
            if (from < 0 || to > g_panel.blen || from >= to) return;
            std::memmove(g_panel.buf + from, g_panel.buf + to,
                static_cast<size_t>(g_panel.blen - to + 1));
            g_panel.blen -= to - from;
            g_panel.caret = from;
            Edited();
        }
        bool Allowed(unsigned char c)
        {
            return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
                || (c >= '0' && c <= '9') || c == ' ' || c == '-' || c == '_'
                || c == '.' || c == ':' || c == '[' || c == ']' || c >= 0x80;
        }
        void Insert(const char* t, int n)
        {
            char f[128];
            int fn = 0;
            for (int i = 0; i < n && fn < static_cast<int>(sizeof f); i++)
                if (Allowed(static_cast<unsigned char>(t[i]))) f[fn++] = t[i];
            if (fn <= 0 || g_panel.blen + fn > 39) return;
            std::memmove(g_panel.buf + g_panel.caret + fn, g_panel.buf + g_panel.caret,
                static_cast<size_t>(g_panel.blen - g_panel.caret + 1));
            std::memcpy(g_panel.buf + g_panel.caret, f, static_cast<size_t>(fn));
            g_panel.caret += fn;
            g_panel.blen += fn;
            g_panel.buf[g_panel.blen] = 0;
            Edited();
        }
        int VkChar(int vk, bool shift)
        {
            if (vk >= 'A' && vk <= 'Z') return shift ? vk : vk + 32;
            if (vk >= '0' && vk <= '9') return vk;
            if (vk == engine::window::kSpace) return ' ';
            if (vk == engine::window::kOemMinus) return shift ? '_' : '-';
            if (vk == engine::window::kOemPeriod) return shift ? ':' : '.';
            if (vk == engine::window::kOem1) return shift ? ':' : ';';
            if (vk == engine::window::kOem4) return shift ? '{' : '[';
            if (vk == engine::window::kOem6) return shift ? '}' : ']';
            return 0;
        }
        void Paste()
        {
            char utf8[128];
            if (!engine::text_input::Paste(utf8, sizeof utf8)) return;
            Insert(utf8, static_cast<int>(std::strlen(utf8)));
        }
        void TypingTick(uint64_t now)
        {
            // build-202 R-J9TL: every typing key held stamps bsMs so a typed
            // letter that reads as menu-back (escape rebound to e.g. C) cannot
            // cancel typing; only a real menu-back with no typing key down
            // (pad B / right click) cancels.
            if (KeyHeld(engine::window::kBack)) g_panel.bsMs = now;
            for (int vk = 0x30; vk <= 0x6F; vk++)
                if ((vk >= 0x30 && vk <= 0x39) || (vk >= 0x41 && vk <= 0x5A) || (vk >= 0x60 && vk <= 0x6F)) {
                    if (KeyHeld(vk)) { g_panel.bsMs = now; break; }
                }
            for (int vk = 0xBA; vk <= 0xDF; vk++)
                if (vk <= 0xC0 || vk >= 0xDB) { if (KeyHeld(vk)) { g_panel.bsMs = now; break; } }
            if (KeyHeld(engine::window::kSpace)) g_panel.bsMs = now;
            if (KeyEdge(engine::window::kLeft))  g_panel.caret = PrevCh(g_panel.caret);
            if (KeyEdge(engine::window::kRight)) g_panel.caret = NextCh(g_panel.caret);
            if (KeyEdge(engine::window::kHome))  g_panel.caret = 0;
            if (KeyEdge(engine::window::kEnd))   g_panel.caret = g_panel.blen;
            if (KeyEdge(engine::window::kBack))  Cut(PrevCh(g_panel.caret), g_panel.caret);
            if (KeyEdge(engine::window::kDelete)) Cut(g_panel.caret, NextCh(g_panel.caret));
            if (KeyHeld(engine::window::kControl) && KeyEdge('V')) Paste();
            else {
                const bool shift = KeyHeld(engine::window::kShift);
                for (int vk = '0'; vk <= 'Z'; vk++) {
                    if (!KeyEdge(vk)) continue;
                    int c = VkChar(vk, shift);
                    if (c) { char b[2] = { static_cast<char>(c), 0 }; Insert(b, 1); }
                }
                const int oem[] = { engine::window::kOemMinus, engine::window::kOemPeriod, engine::window::kOem1, engine::window::kOem4, engine::window::kOem6 };
                for (int vk : oem) {
                    if (!KeyEdge(vk)) continue;
                    int c = VkChar(vk, shift);
                    if (c) { char b[2] = { static_cast<char>(c), 0 }; Insert(b, 1); }
                }
            }
            Fit("anim-group.rt.inp.inpLbl", Tr("ADD A FRIEND  -  PLAYER NAME OR STEAM ID",
                "DODAJ ZNAJOMEGO  -  NAZWA GRACZA LUB ID STEAM"), 1060.0f, 33.0f);
            Fit("anim-group.rt.inp.inpPh", g_panel.blen ? "" :
                Tr("TYPE A NAME OR A STEAM ID", "WPISZ NAZWĘ LUB ID STEAM"), 1060.0f, 47.0f);
            UiText("anim-group.rt.inp.inpTx", g_panel.buf);
            const bool caretOn = now - g_panel.editMs < 500;
            UiVisible("anim-group.rt.inp.inpCar", caretOn);
        }
        void TypingStart()
        {
            if (g_panel.msgTyping) return;   // the MESSAGES editor holds the one gate
            if (!engine::text_input::Begin(engine::text_input::Owner::Friends)) return;
            g_panel.typing = true;
            g_panel.blen = g_panel.caret = 0;
            g_panel.buf[0] = 0;
            g_panel.typMs = g_panel.editMs = Now();
            Edited();
        }
        void TypingStop()
        {
            engine::text_input::End(engine::text_input::Owner::Friends);
            g_panel.typing = false;
        }
        void SendTyped()
        {
            while (g_panel.blen > 0 && g_panel.buf[g_panel.blen - 1] == ' ') g_panel.buf[--g_panel.blen] = 0;
            if (g_panel.blen < 2) {
                Msg(Tr("TYPE AT LEAST 2 CHARACTERS", "WPISZ CO NAJMNIEJ 2 ZNAKI"), false);
                Sfx("sfx-menu-error");
                g_panel.caret = g_panel.blen;
                Edited();
                return;
            }
            char t[40];
            std::snprintf(t, sizeof t, "%s", g_panel.buf);
            QueueAction(Action::Add, 3, t);
            TypingStop();
        }
        void Do(Action code, int col, int idx, const Row* rows, int nr)
        {
            if (code == Action::None) return;
            char id[44] = "";
            if (col == 0 && idx < g_state.nm)
                std::snprintf(id, sizeof id, "%s", g_state.m[idx].id);
            else if (col == 1 && idx >= 0 && idx < nr) {
                const Row& r = rows[idx];
                const char* src = r.kind == RowKind::PartyInvite ? g_state.pinv[r.idx].id
                    : r.kind == RowKind::Request ? g_state.in[r.idx].id
                    : r.kind == RowKind::Friend ? g_state.friends[r.idx].id
                    : r.kind == RowKind::Outgoing ? g_state.out[r.idx].id : "";
                std::snprintf(id, sizeof id, "%s", src);
            }
            switch (code) {
            case Action::Type:    TypingStart(); Sfx("sfx-select"); break;
            case Action::Invite:  QueueAction(code, 6, id); break;
            case Action::Accept:  QueueAction(code, 4, id); break;
            case Action::Join:    QueueAction(code, 7, id); break;
            case Action::DeclineParty:
            case Action::DeclineRequest:
            case Action::Remove:
            case Action::Cancel:  QueueAction(code, 5, id); break;
            case Action::Promote: QueueAction(code, 11, id); break;
            case Action::Kick:    QueueAction(code, 10, id); break;
            case Action::Ready:   QueueAction(code, 12, social::MyReady(&g_state) ? "0" : "1"); break;
            case Action::Leave:   QueueAction(code, 9, ""); break;
            default: break;
            }
        }

} // namespace net::friends13::detail
