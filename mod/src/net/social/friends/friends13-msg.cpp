#include "net/social/friends/friends13-internal.hpp"

namespace net::friends13::detail {

        bool MsgAvail() { return g_net.have && engine::widget::Page("anim-group.msg") != 0; }
        bool MsgShown(float* my)
        {
            if (!MsgAvail()) return false;
            if (!g_state.hasParty) { *my = kMsgYLow; return true; }
            if (g_panel.col == 2) { *my = kMsgYTop; return true; }
            return false;
        }
        int MsgListBuild()
        {
            int n = 0;
            for (int i = 0; i < g_state.nrc && i < social::kMaxRecent && n < kMsgEntries; i++) {
                const social::Recent& r = g_state.recent[i];
                MsgEntry& e = g_msgEntries[n++];
                e = MsgEntry{};
                std::snprintf(e.id, sizeof e.id, "%s", r.id);
                std::snprintf(e.name, sizeof e.name, "%s", r.name);
                std::snprintf(e.text, sizeof e.text, "%s", r.text);
                e.me = r.me;
                e.unread = r.unread;
                for (int k = 0; k < g_state.nf && k < social::kMaxFriends; k++)
                    if (!std::strcmp(g_state.friends[k].id, r.id)) {
                        std::snprintf(e.status, sizeof e.status, "%s", g_state.friends[k].status);
                        if (!e.name[0])
                            std::snprintf(e.name, sizeof e.name, "%s", g_state.friends[k].name);
                    }
            }
            for (int k = 0; k < g_state.nf && k < social::kMaxFriends && n < kMsgEntries; k++) {
                const social::Friend& f = g_state.friends[k];
                bool dup = false;
                for (int i = 0; i < g_state.nrc && i < social::kMaxRecent && !dup; i++)
                    dup = !std::strcmp(g_state.recent[i].id, f.id);
                if (dup) continue;
                MsgEntry& e = g_msgEntries[n++];
                e = MsgEntry{};
                std::snprintf(e.id, sizeof e.id, "%s", f.id);
                std::snprintf(e.name, sizeof e.name, "%s", f.name);
                std::snprintf(e.status, sizeof e.status, "%s", f.status);
            }
            g_msgN = n;
            return n;
        }
        int MsgFind(const char* id)
        {
            if (!id || !id[0]) return -1;
            for (int i = 0; i < g_msgN; i++)
                if (!std::strcmp(g_msgEntries[i].id, id)) return i;
            return -1;
        }
        void MsgWindow(int n)
        {
            if (n <= 0) { g_panel.foc[2] = g_panel.off[2] = 0; return; }
            if (g_panel.foc[2] >= n) g_panel.foc[2] = n - 1;
            if (g_panel.foc[2] < 0) g_panel.foc[2] = 0;
            if (g_panel.foc[2] < g_panel.off[2]) g_panel.foc[2] = g_panel.off[2];
            if (g_panel.foc[2] >= g_panel.off[2] + kMsgRows)
                g_panel.off[2] = g_panel.foc[2] - kMsgRows + 1;
            if (g_panel.off[2] > n - kMsgRows) g_panel.off[2] = n - kMsgRows;
            if (g_panel.off[2] < 0) g_panel.off[2] = 0;
        }
        void MsgAge(int age, char* out, size_t n)
        {
            if (age < 60) std::snprintf(out, n, "%s", Tr("NOW", "TERAZ"));
            else if (age < 3600)
                std::snprintf(out, n, Tr("%d MIN AGO", "%d MIN TEMU"), age / 60);
            else if (age < 86400)
                std::snprintf(out, n, Tr("%d H AGO", "%d GODZ. TEMU"), age / 3600);
            else
                std::snprintf(out, n, Tr("%d D AGO", "%d DNI TEMU"), age / 86400);
        }
        bool MsgAllowed(uint32_t cp)
        {
            if (!net::chat::core::Drawable(cp)) return false;
            if (cp >= 0x80) return true;
            return (cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z')
                || (cp >= '0' && cp <= '9') || cp == ' ' || cp == '-' || cp == '_'
                || cp == '.' || cp == ':' || cp == '[' || cp == ']' || cp == '?'
                || cp == '!' || cp == '\'' || cp == ',' || cp == '+' || cp == '/'
                || cp == '(' || cp == ')';
        }
        int MsgPrevCh(int i)
        {
            if (i > 0) i--;
            while (i > 0 && (static_cast<unsigned char>(g_panel.msgBuf[i]) & 0xC0) == 0x80) i--;
            return i;
        }
        int MsgNextCh(int i)
        {
            if (i < g_panel.msgLen) i++;
            while (i < g_panel.msgLen && (static_cast<unsigned char>(g_panel.msgBuf[i]) & 0xC0) == 0x80) i++;
            return i;
        }
        void MsgCut(int from, int to)
        {
            if (from < 0 || to > g_panel.msgLen || from >= to) return;
            std::memmove(g_panel.msgBuf + from, g_panel.msgBuf + to,
                static_cast<size_t>(g_panel.msgLen - to + 1));
            g_panel.msgLen -= to - from;
            g_panel.msgCaret = from;
            g_panel.msgChars = 0;
            for (int i = 0; i < g_panel.msgLen; i++)
                if ((static_cast<unsigned char>(g_panel.msgBuf[i]) & 0xC0) != 0x80)
                    g_panel.msgChars++;
            g_panel.msgEditMs = Now();
            g_panel.dirty = true;
        }
        void MsgPut(uint32_t cp)
        {
            if (!MsgAllowed(cp) || g_panel.msgChars >= static_cast<int>(net::chat::core::kMaxChars))
                return;
            char u[4];
            size_t k = 0;
            if (!net::chat::core::PutUtf8(u, sizeof u, &k, cp) || k == 0) return;
            if (g_panel.msgLen + static_cast<int>(k) + 1 >= static_cast<int>(kMsgArg)) return;
            std::memmove(g_panel.msgBuf + g_panel.msgCaret + k, g_panel.msgBuf + g_panel.msgCaret,
                static_cast<size_t>(g_panel.msgLen - g_panel.msgCaret + 1));
            std::memcpy(g_panel.msgBuf + g_panel.msgCaret, u, k);
            g_panel.msgLen += static_cast<int>(k);
            g_panel.msgCaret += static_cast<int>(k);
            g_panel.msgChars++;
            g_panel.msgBuf[g_panel.msgLen] = 0;
            g_panel.msgEditMs = Now();
            g_panel.dirty = true;
        }
        void MsgPaste()
        {
            char utf8[512];
            if (!engine::text_input::Paste(utf8, sizeof utf8)) return;
            const size_t n = std::strlen(utf8);
            const unsigned char* s = reinterpret_cast<const unsigned char*>(utf8);
            for (size_t i = 0; i < n;) {
                int l = 0;
                uint32_t cp = net::chat::core::Utf8Next(s + i, n - i, &l);
                if (l <= 0) break;
                i += static_cast<size_t>(l);
                MsgPut(cp == '\n' || cp == '\r' || cp == '\t' ? ' ' : cp);
            }
        }
        void MsgTypingStart()
        {
            if (g_panel.msgTyping || g_panel.typing || !g_net.with[0]) return;
            if (!engine::text_input::Begin(engine::text_input::Owner::Friends)) return;
            g_panel.msgBuf[0] = 0;
            g_panel.msgLen = g_panel.msgCaret = g_panel.msgChars = 0;
            g_panel.msgTyping = true;
            g_panel.msgEditMs = Now();
            g_msgHeld.valid = false;
            Sfx("sfx-select");
            g_panel.dirty = true;
        }
        void MsgTypingStop()
        {
            if (!g_panel.msgTyping) return;
            g_panel.msgTyping = false;
            engine::text_input::End(engine::text_input::Owner::Friends);
            g_msgHeld.valid = false;
            g_panel.dirty = true;
        }
        const char* Quick(int k, bool shown)
        {
            // The chip labels and the text actually sent both go through the
            // locale table (with the inline Polish fallback), like every other
            // ported string; the sent form stays lower-case as in the ext.
            if (k < 0 || k >= kQuickN) k = 0;
            if (shown) {
                switch (k) {
                case 1: return Tr("ONE MORE?", "JESZCZE JEDEN?");
                case 2: return Tr("INVITE ME", "ZAPROŚ MNIE");
                case 3: return Tr("REVIVE ME", "OŻYW MNIE");
                default: return Tr("GG", "GG");
                }
            }
            switch (k) {
            case 1: return Tr("one more?", "jeszcze jeden?");
            case 2: return Tr("invite me", "zaproś mnie");
            case 3: return Tr("revive me", "ożyw mnie");
            default: return Tr("gg", "gg");
            }
        }
        void MsgSend(const char* text)
        {
            if (!g_net.with[0] || !text || !text[0]) return;
            if (g_net.sendPending || g_net.sendInflight) {
                Msg(Tr("SENDING - WAIT A MOMENT", "WYSYŁANIE - CHWILĘ"), false);
                Sfx("sfx-menu-error");
                return;
            }
            char t[kMsgArg];
            if (net::chat::core::Clean(text, std::strlen(text), t, sizeof t,
                static_cast<int>(net::chat::core::kMaxChars)) <= 0) return;
            net::chat::core::Censor(t);
            size_t cap = kMsgArg - std::strlen(g_net.with) - 1;
            size_t tl = std::strlen(t);
            if (tl > cap) {
                tl = cap;
                while (tl > 0 && (static_cast<unsigned char>(t[tl]) & 0xC0) == 0x80) tl--;
                t[tl] = 0;
            }
            std::snprintf(g_net.sendArg, sizeof g_net.sendArg, "%s\n%s", g_net.with, t);
            g_net.sendPending = true;
            if (g_net.nth >= social::kMaxThread) {
                std::memmove(&g_net.thread[0], &g_net.thread[1],
                    sizeof g_net.thread[0] * (social::kMaxThread - 1));
                g_net.nth = social::kMaxThread - 1;
            }
            social::ThreadLine& line = g_net.thread[g_net.nth++];
            line = social::ThreadLine{};
            std::snprintf(line.text, sizeof line.text, "%s", t);
            line.me = 1;
            line.age = 0;
            g_net.haveThread = true;
            Sfx("sfx-select");
            g_panel.dirty = true;
            TO1_LOG("friendsui: message queued (%d bytes)\n", static_cast<int>(tl));
        }
        void MsgSendTyped()
        {
            if (g_panel.msgLen) MsgSend(g_panel.msgBuf);
            // Enter sends and leaves the line open for the next one.
            g_panel.msgBuf[0] = 0;
            g_panel.msgLen = g_panel.msgCaret = g_panel.msgChars = 0;
            g_panel.msgEditMs = Now();
            g_panel.dirty = true;
        }
        void MsgTypingTick(uint64_t now)
        {
            bool send = false, cancel = false;
            engine::text_input::Key key;
            while (engine::text_input::Next(key)) {
                if (key.vk == engine::window::kReturn) { send = true; break; }
                if (key.vk == engine::window::kEscape) { cancel = true; break; }
                switch (key.vk) {
                case engine::window::kBack: MsgCut(MsgPrevCh(g_panel.msgCaret), g_panel.msgCaret); break;
                case engine::window::kDelete: MsgCut(g_panel.msgCaret, MsgNextCh(g_panel.msgCaret)); break;
                case engine::window::kLeft: g_panel.msgCaret = MsgPrevCh(g_panel.msgCaret); g_panel.msgEditMs = now; break;
                case engine::window::kRight: g_panel.msgCaret = MsgNextCh(g_panel.msgCaret); g_panel.msgEditMs = now; break;
                case engine::window::kHome: g_panel.msgCaret = 0; g_panel.msgEditMs = now; break;
                case engine::window::kEnd: g_panel.msgCaret = g_panel.msgLen; g_panel.msgEditMs = now; break;
                default:
                    if (!KeyHeld(engine::window::kControl) && key.ch >= 0x20) MsgPut(key.ch);
                    break;
                }
            }
            if (KeyHeld(engine::window::kControl) && KeyEdge('V')) MsgPaste();
            if (cancel) MsgTypingStop();
            else if (send) MsgSendTyped();
        }
        void MsgHoldForBack()
        {
            g_msgHeld = MsgHeld{};
            g_msgHeld.valid = true;
            g_msgHeld.typing = g_panel.msgTyping;
            for (int c = 0; c < 3; c++) {
                g_msgHeld.foc[c] = g_panel.foc[c];
                g_msgHeld.off[c] = g_panel.off[c];
            }
            g_msgHeld.col = g_panel.col;
            g_msgHeld.caret = g_panel.msgCaret;
            g_msgHeld.chars = g_panel.msgChars;
            g_msgHeld.qf = g_net.qf;
            g_msgHeld.len = g_panel.msgLen;
            g_msgHeld.typMs = g_panel.msgEditMs;
            std::snprintf(g_msgHeld.with, sizeof g_msgHeld.with, "%s", g_net.with);
            std::snprintf(g_msgHeld.wname, sizeof g_msgHeld.wname, "%s", g_net.wname);
            std::snprintf(g_msgHeld.buf, sizeof g_msgHeld.buf, "%s", g_panel.msgBuf);
        }
        void MsgRestoreAfterBack()
        {
            if (!g_msgHeld.valid) return;
            g_panel.col = g_msgHeld.col;
            for (int c = 0; c < 3; c++) {
                g_panel.foc[c] = g_msgHeld.foc[c];
                g_panel.off[c] = g_msgHeld.off[c];
            }
            std::snprintf(g_net.with, sizeof g_net.with, "%s", g_msgHeld.with);
            std::snprintf(g_net.wname, sizeof g_net.wname, "%s", g_msgHeld.wname);
            std::snprintf(g_panel.msgBuf, sizeof g_panel.msgBuf, "%s", g_msgHeld.buf);
            g_panel.msgLen = g_msgHeld.len;
            g_panel.msgCaret = g_msgHeld.caret;
            g_panel.msgChars = g_msgHeld.chars;
            g_panel.msgEditMs = g_msgHeld.typMs;
            g_net.qf = g_msgHeld.qf;
            if (g_msgHeld.typing && g_net.with[0]
                && engine::text_input::Begin(engine::text_input::Owner::Friends)) {
                g_panel.msgTyping = true;
            } else {
                g_panel.msgTyping = false;
            }
            g_msgHeld.valid = false;
            g_panel.backFrame = 0;
            g_panel.dirty = true;
            TO1_LOG("friendsui: page up again (message text kept, %d characters, caret %d)\n",
                g_panel.msgLen, g_panel.msgCaret);
        }
        void MsgPick(int idx)
        {
            if (idx < 0 || idx >= g_msgN) return;
            const MsgEntry& e = g_msgEntries[idx];
            if (!std::strcmp(g_net.with, e.id)) return;
            if (g_panel.msgTyping && g_panel.msgLen) MsgTypingStop();
            std::snprintf(g_net.with, sizeof g_net.with, "%s", e.id);
            std::snprintf(g_net.wname, sizeof g_net.wname, "%s", e.name);
            g_net.nth = 0;
            g_net.haveThread = false;
            g_net.fetch = true;
            g_net.selMs = Now();
            g_msgHeld.valid = false;
            g_panel.dirty = true;
        }
        void MsgOpenId(const char* id)
        {
            MsgListBuild();
            const int i = MsgFind(id);
            if (i < 0) return;
            g_panel.col = 2;
            g_panel.foc[2] = i;
            MsgWindow(g_msgN);
            MsgPick(i);
            g_panel.dirty = true;
            Sfx("sfx-select");
        }
        void MsgField(uint64_t now)
        {
            float my = 0.0f;
            if (!MsgShown(&my)) return;
            char b[kMsgArg + 96];
            if (g_panel.msgTyping) {
                const bool caret = now - g_panel.msgEditMs < 450
                    || ((now - g_panel.msgEditMs) / 530) % 2 == 0;
                const unsigned g = caret ? 0xD9 : 0x26;
                std::snprintf(b, sizeof b, "%.*s<font color=\"#%02X%02X%02X\">|</font>%s",
                    g_panel.msgCaret, g_panel.msgBuf, g, g, g,
                    g_panel.msgBuf + g_panel.msgCaret);
            } else if (g_net.with[0]) {
                std::snprintf(b, sizeof b, "<font color=\"#8C8C8C\">%s</font>",
                    Tr("ENTER OR CLICK TO TYPE A MESSAGE", "ENTER LUB KLIKNIJ, ABY NAPISAĆ"));
            } else b[0] = 0;
            Fit("anim-group.msg.mF.mFTx", b, kMsgPw - 340.0f, kMsgFpt);
            char count[32];
            std::snprintf(count, sizeof count, "%d / %d", g_panel.msgChars,
                static_cast<int>(net::chat::core::kMaxChars));
            UiText("anim-group.msg.mF.mFCnt", g_panel.msgTyping ? count : "");
        }
        void MsgFill()
        {
            float my = 0.0f;
            if (!engine::widget::Page("anim-group.msg")) return;
            const bool on = MsgShown(&my);
            UiVisible("anim-group.msg", on);
            if (!on) return;
            const uint64_t group = engine::widget::Page("anim-group.msg");
            engine::widget::Pivot(group, kMsgX, my);

            const int n = MsgListBuild();
            if (g_net.with[0]) {
                const int i = MsgFind(g_net.with);
                if (i >= 0) g_panel.foc[2] = i;
            }
            MsgWindow(n);
            char a[240], p[128], b[600];
            const int un = UnreadTotal();
            if (un > 0)
                std::snprintf(a, sizeof a, Tr("%d NEW  |  FRIENDS ONLY", "NOWE: %d  |  TYLKO ZNAJOMI"), un);
            else
                std::snprintf(a, sizeof a, "%s", Tr("FRIENDS ONLY", "TYLKO ZNAJOMI"));
            std::snprintf(b, sizeof b, "%s  |  %s", Tr("MESSAGES", "WIADOMOŚCI"), a);
            Fit("anim-group.msg.msSec", b, kMsgW, 36.0f);

            for (int i = 0; i < kMsgRows; i++) {
                const int idx = g_panel.off[2] + i;
                std::snprintf(p, sizeof p, "anim-group.msg.mR%d", i);
                UiVisible(p, idx < n);
                if (idx >= n) continue;
                const MsgEntry& e = g_msgEntries[idx];
                const bool open = g_net.with[0] && !std::strcmp(e.id, g_net.with);
                const bool hov = g_hvCol == 2 && g_hvRow == i;
                char nm[80], tx[200];
                net::chat::core::Clean(e.name, std::strlen(e.name), nm, sizeof nm, 24);
                net::chat::core::Clean(e.text, std::strlen(e.text), tx, sizeof tx, 60);
                std::snprintf(p, sizeof p, "anim-group.msg.mR%d.mRNm%d", i, i);
                Fit(p, nm, kMsgTw - 120.0f, 36.0f);
                if (tx[0])
                    std::snprintf(b, sizeof b, "%s%s", e.me ? Tr("YOU: ", "TY: ") : "", tx);
                else
                    social::StatusWord(e.status, b, sizeof b);
                std::snprintf(p, sizeof p, "anim-group.msg.mR%d.mRLt%d", i, i);
                Fit(p, b, kMsgTw - 56.0f, 24.0f);
                const bool ub = e.unread > 0 && !open;
                std::snprintf(p, sizeof p, "anim-group.msg.mR%d.mRUb%d", i, i);
                UiVisible(p, ub);
                std::snprintf(p, sizeof p, "anim-group.msg.mR%d.mRUt%d", i, i);
                UiVisible(p, ub);
                if (ub) {
                    char c[8];
                    std::snprintf(c, sizeof c, "%d", e.unread > 9 ? 9 : e.unread);
                    UiText(p, c);
                }
                std::snprintf(p, sizeof p, "anim-group.msg.mR%d.mREd%d", i, i);
                UiVisible(p, open);
                std::snprintf(p, sizeof p, "anim-group.msg.mR%d.mRFill%d", i, i);
                UiVisible(p, open || hov);
            }
            const int more = n - (g_panel.off[2] + kMsgRows);
            if (more > 0)
                std::snprintf(a, sizeof a, Tr("+ %d MORE", "+ JESZCZE %d"), more);
            else a[0] = 0;
            UiText("anim-group.msg.mMore", a);

            const char* empty = !n
                ? Tr("NO FRIENDS YET - ADD ONE ON THE RIGHT", "NIE MASZ JESZCZE ZNAJOMYCH - DODAJ KOGOŚ PO PRAWEJ")
                : !g_net.with[0] ? Tr("PICK A CHAT ON THE LEFT", "WYBIERZ ROZMOWĘ PO LEWEJ")
                : !g_net.haveThread ? Tr("LOADING", "WCZYTYWANIE")
                : !g_net.nth ? Tr("NO MESSAGES YET - SAY HI", "BRAK WIADOMOŚCI - NAPISZ COŚ") : "";
            Fit("anim-group.msg.mTh.mThE", empty, kMsgPw - 80.0f, 33.0f);
            const int start = g_net.nth > social::kMaxThread ? g_net.nth - social::kMaxThread : 0;
            const int shown = g_net.nth - start;
            char who[80];
            net::chat::core::Clean(g_net.wname, std::strlen(g_net.wname), who, sizeof who, 24);
            for (int k = 0; k < social::kMaxThread; k++) {
                char np[96], tp[96];
                std::snprintf(np, sizeof np, "anim-group.msg.mTh.mThN%d", k);
                std::snprintf(tp, sizeof tp, "anim-group.msg.mTh.mThT%d", k);
                if (!g_net.with[0] || k >= shown ||
                    start + k < 0 || start + k >= social::kMaxThread) {
                    UiText(np, "");
                    UiText(tp, "");
                    continue;
                }
                const social::ThreadLine& l = g_net.thread[start + k];
                char ag[32], tx[300];
                MsgAge(l.age, ag, sizeof ag);
                const int full = net::chat::core::Clean(l.text, std::strlen(l.text),
                    tx, sizeof tx - 4, 127);
                if (full > 130) std::strcat(tx, "...");
                std::snprintf(b, sizeof b, "<font color=\"%s\">%s</font>   %s",
                    net::chat::NameColorOf(who, l.me, l.me ? "#D9D86A" : "#B4B4B4"),
                    l.me ? Tr("YOU", "TY") : who, ag);
                Fit(np, b, kMsgPw - 80.0f, 24.0f);
                Fit(tp, tx, kMsgPw - 80.0f, 33.0f);
            }

            std::snprintf(a, sizeof a, "%s", engine::menu_input::PadMode()
                ? Tr("QUICK REPLY  -  LEFT / RIGHT, ACTION SENDS", "SZYBKA ODPOWIEDŹ  -  LEWO / PRAWO, AKCJA WYSYŁA")
                : Tr("QUICK REPLY  -  1 - 4", "SZYBKA ODPOWIEDŹ  -  1 - 4"));
            Fit("anim-group.msg.mQL", g_net.with[0] ? a : "", kMsgPw, 24.0f);
            float nat[kQuickN], sum = 0.0f;
            for (int k = 0; k < kQuickN; k++) {
                nat[k] = engine::widget::TextWidth(Quick(k, true), 1.0f) * kMsgQpt + 32.0f;
                sum += nat[k];
            }
            const float extra = (kMsgPw - kMsgQGap * (kQuickN - 1) - sum) / kQuickN;
            float x = kMsgPx;
            for (int k = 0; k < kQuickN; k++) {
                char bd[64];
                std::snprintf(bd, sizeof bd, "anim-group.msg.mQ%d", k);
                std::snprintf(p, sizeof p, "%sBg", bd);
                UiVisible(p, g_net.with[0] != 0 && g_net.qf != k);
                std::snprintf(p, sizeof p, "%sTx", bd);
                UiVisible(p, g_net.with[0] != 0 && g_net.qf != k);
                std::snprintf(p, sizeof p, "%sFBg", bd);
                UiVisible(p, g_net.with[0] != 0 && g_net.qf == k);
                std::snprintf(p, sizeof p, "%sFTx", bd);
                UiVisible(p, g_net.with[0] != 0 && g_net.qf == k);
                const float w = k == kQuickN - 1 ? kMsgPx + kMsgPw - x : nat[k] + extra;
                g_qx[k] = x;
                g_qw[k] = w > 0.0f ? w : 0.0f;
                std::snprintf(p, sizeof p, "%sTx", bd);
                Fit(p, Quick(k, true), w - 8.0f, kMsgQpt);
                std::snprintf(p, sizeof p, "%sFTx", bd);
                Fit(p, Quick(k, true), w - 8.0f, kMsgQpt);
                x += w + kMsgQGap;
            }

            UiVisible("anim-group.msg.mF", g_net.with[0] != 0);
            UiVisible("anim-group.msg.mF.mFUl", g_panel.msgTyping);
            UiText("anim-group.msg.mF.mFKey", g_panel.msgTyping
                ? Tr("ENTER SENDS", "ENTER WYSYŁA") : "");
            MsgField(Now());
        }
        void MsgInput(bool sel, bool up, bool down, bool left, bool right,
            int wheel, bool click, bool act)
        {
            const int n = MsgListBuild();
            int foc = g_panel.foc[2];
            bool moved = false;
            if (click && g_hvCol == 2 && g_hvRow >= 0) {
                foc = g_panel.off[2] + g_hvRow;
                g_panel.col = 2;
                moved = true;
            }
            if (up && n) { foc = (foc + n - 1) % n; moved = true; }
            if (down && n) { foc = (foc + 1) % n; moved = true; }
            if (wheel && n) { foc -= wheel; moved = true; }
            if (moved && n) {
                if (foc < 0) foc = 0;
                if (foc >= n) foc = n - 1;
                g_panel.foc[2] = foc;
                MsgWindow(n);
                MsgPick(foc);
                Sfx("sfx-cycle");
                g_panel.dirty = true;
            }
            if (left) { g_net.qf = (g_net.qf + kQuickN - 1) % kQuickN; Sfx("sfx-cycle"); g_panel.dirty = true; }
            if (right) { g_net.qf = (g_net.qf + 1) % kQuickN; Sfx("sfx-cycle"); g_panel.dirty = true; }
            int q = -1;
            for (int k = 0; k < kQuickN; k++)
                if (KeyEdge('1' + k) || KeyEdge(engine::window::kNumpad1 + k)) q = k;
            if (click && g_hvMsgQ >= 0) q = g_hvMsgQ;
            if (act && q < 0) q = g_net.qf;
            if (q >= 0 && g_net.with[0]) {
                g_net.qf = q;
                MsgSend(Quick(q, false));
            }
            if ((sel || (click && g_hvMsgField)) && g_net.with[0]) MsgTypingStart();
            else if (sel && !g_net.with[0] && n) MsgPick(foc);
            else if (sel) Sfx("sfx-menu-error");
        }

} // namespace net::friends13::detail
