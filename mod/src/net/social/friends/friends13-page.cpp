#include "net/social/friends/friends13-internal.hpp"

namespace net::friends13::detail {

        int LeftN();
        int ColStep(int dir)
        {
            for (int k = 0; k < 3; k++) {
                const int c = (g_panel.col + 3 + dir) % 3;
                g_panel.col = c;
                if (c == 1 || (c == 0 && LeftN() > 0) || (c == 2 && MsgAvail())) return c;
            }
            g_panel.col = 1;
            return 1;
        }
        int LeftN() { return g_state.hasParty ? g_state.nm + 2 : 0; }
        void RowPath(char* out, size_t n, int col, int i, const char* leaf)
        {
            std::snprintf(out, n, "anim-group.%s.%cRow%d.%c%s%d",
                col ? "rt" : "lf", col ? 'r' : 'l', i, col ? 'r' : 'l', leaf, i);
        }
        void SetRow(int col, int i, bool vis, int tone, const char* name,
            const char* st, const char* tag, const char* ac, bool foc, bool hov,
            bool playerRow, bool mine)
        {
            char g[96], p[160], rp[160];
            std::snprintf(g, sizeof g, "anim-group.%s.%cRow%d", col ? "rt" : "lf",
                col ? 'r' : 'l', i);
            UiVisible(g, vis);
            if (!vis) return;
            for (int k = 0; k < 5; k++) {
                std::snprintf(p, sizeof p, "%s.%cBd%d_%d", g, col ? 'r' : 'l', k, i);
                UiVisible(p, k == tone);
            }
            // rank badge (ext FrSetRow / rkb_draw_me): a PLAYER row shows the 0xBF
            // badge and its name moves right by the reserved width; our own row uses
            // the native clan 0xE1 role instead of the 0xBF lookup. An action row
            // ("ADD A FRIEND" ...) keeps the plain layout (no rank-0 fallback).
            // rRk/rRn leaves come from rank_badge_widgets.py; absent widgets are inert.
            RowPath(p, sizeof p, col, i, "Rk");
            RowPath(rp, sizeof rp, col, i, "Rn");
            const auto& cl = ::net::clan::Get();
            const bool hasBadge = mine
                ? ::net::rank_badge::DrawMe(p, rp, cl.ok ? cl.rk : 0,
                    cl.ok ? cl.wk : 0, ::net::clan::OwnRole())
                : ::net::rank_badge::DrawBadge(p, rp, name, playerRow);
            RowPath(p, sizeof p, col, i, "Nm");
            engine::widget::Pivot(engine::widget::Page(p),
                kNamePivotX + (hasBadge ? kRankRes46 : 0.0f), kNamePivotY);
            Fit(p, name, (col ? 920.0f : 680.0f) - (hasBadge ? kRankRes46 : 0.0f), 47.0f);
            RowPath(p, sizeof p, col, i, "St");  Fit(p, st, col ? 850.0f : 620.0f, 33.0f);
            RowPath(p, sizeof p, col, i, "Tg");  Fit(p, tag, 540.0f, 33.0f);
            RowPath(p, sizeof p, col, i, "Ac");  Fit(p, ac, 560.0f, 33.0f);
            RowPath(p, sizeof p, col, i, "Fill"); UiVisible(p, foc || hov);
            RowPath(p, sizeof p, col, i, "Frame"); UiVisible(p, foc);
        }
        void Window(int n)
        {
            if (n <= 0) { g_panel.foc[1] = g_panel.off[1] = 0; return; }
            if (g_panel.foc[1] >= n) g_panel.foc[1] = n - 1;
            if (g_panel.foc[1] < 0) g_panel.foc[1] = 0;
            if (g_panel.foc[1] < g_panel.off[1]) g_panel.foc[1] = g_panel.off[1];
            if (g_panel.foc[1] >= g_panel.off[1] + kRightRows)
                g_panel.off[1] = g_panel.foc[1] - kRightRows + 1;
            if (g_panel.off[1] > n - kRightRows) g_panel.off[1] = n - kRightRows;
            if (g_panel.off[1] < 0) g_panel.off[1] = 0;
        }
        int RightRows(Row* r)
        {
            return social::Rows(&g_state, r,
                1 + social::kMaxInvites + 2 * kRightRows + social::kMaxFriends);
        }
        void ScanHover(int ln, int nr)
        {
            g_hvCol = g_hvRow = -1;
            g_hvBack = g_hvSel = g_hvAct = false;
            g_hvMsgQ = -1;
            g_hvMsgField = false;
            if (!engine::flag::Absent("t2r-no-mouse-nav.txt")) return;
            float cx = 0.0f, cy = 0.0f;
            if (!engine::window::CursorCanvas(&cx, &cy)) return;
            float my = 0.0f;
            bool msgUp = false;
            if (MsgShown(&my)) {
                msgUp = true;
                const float lx = cx - kMsgX, ly = cy - my;
                for (int i = 0; i < kMsgRows && g_panel.off[2] + i < g_msgN; i++)
                    if (lx >= 0.0f && lx <= kMsgTw
                        && ly >= kMsgTy + kMsgTdy * i
                        && ly <= kMsgTy + kMsgTdy * i + kMsgTh)
                        g_hvCol = 2, g_hvRow = i;
                if (g_net.with[0])
                    for (int k = 0; k < kQuickN; k++)
                        if (g_qw[k] > 0.0f && lx >= g_qx[k] && lx <= g_qx[k] + g_qw[k]
                            && ly >= kMsgQy && ly <= kMsgQy + kMsgQh)
                            g_hvMsgQ = k;
                if (g_net.with[0] && lx >= kMsgPx && lx <= kMsgPx + kMsgPw
                    && ly >= kMsgFy && ly <= kMsgFy + kMsgFh)
                    g_hvMsgField = true;
            }
            constexpr int kLY[kLeftRows] = { 540, 710, 880, 1050, 1260, 1410 };
            constexpr int kLH[kLeftRows] = { 150, 150, 150, 150, 130, 130 };
            if (!msgUp && cx >= 300.0f && cx <= 1700.0f)
                for (int i = 0; i < ln && i < kLeftRows; i++)
                    if (cy >= kLY[i] && cy <= kLY[i] + kLH[i])
                        g_hvCol = 0, g_hvRow = i;
            if (cx >= 1900.0f && cx <= 3540.0f)
                for (int i = 0; i < kRightRows; i++)
                    if (cy >= 540.0f + 160.0f * i && cy <= 680.0f + 160.0f * i)
                        g_hvCol = 1, g_hvRow = i;
            if (g_hvCol == 1 && g_panel.off[1] + g_hvRow >= nr)
                g_hvCol = g_hvRow = -1;
            g_hvBack = cx >= 250.0f && cx <= 730.0f && cy >= 1880.0f && cy <= 1970.0f;
            g_hvSel  = cx >= 740.0f && cx < 1500.0f && cy >= 1880.0f && cy <= 1970.0f;
            g_hvAct  = cx >= 1500.0f && cx < 2260.0f && cy >= 1880.0f && cy <= 1970.0f;
        }
        Action RowPrimary(int col, const Row* rows, int nr);
        Action RowSecondary(int col, const Row* rows, int nr);
        void KeyHints()
        {
            const bool pad = engine::menu_input::PadMode();
            const char* s;
            if (g_panel.msgTyping || g_panel.typing)
                s = Tr("ENTER SEND     ESC STOP TYPING     CTRL+V PASTE     LEFT / RIGHT / HOME / END MOVE     BACKSPACE / DELETE ERASE",
                    "ENTER WYŚLIJ     ESC KONIEC PISANIA     CTRL+V WKLEJ     STRZAŁKI / HOME / END PRZESUWAJĄ     BACKSPACE / DELETE KASUJE");
            else if (g_panel.col == 2 && MsgAvail())
                s = pad
                    ? Tr("STICK / D-PAD  PICK A CHAT     LEFT / RIGHT  QUICK REPLY     THE PROMPTS BELOW DO IT     BUMPERS  SWITCH LIST     BACK  CLOSE",
                        "GAŁKA / KRZYŻAK WYBIERZ ROZMOWĘ     LEWO / PRAWO SZYBKA ODPOWIEDŹ     PRZYCISKI NA DOLE WYKONUJĄ     ZDERZAKI ZMIEŃ LISTĘ     WSTECZ ZAMKNIJ")
                    : Tr("CLICK OR W / S PICK A CHAT     ENTER TYPE     1 - 4 QUICK REPLY     TAB SWITCH LIST     P OR ESC CLOSE",
                        "KLIKNIJ LUB W / S WYBIERZ ROZMOWĘ     ENTER PISZ     1 - 4 SZYBKA ODPOWIEDŹ     TAB ZMIEŃ LISTĘ     P LUB ESC ZAMKNIJ");
            else
                s = pad
                    ? Tr("STICK / D-PAD  SELECT     THE PROMPTS BELOW DO IT     BUMPERS  SWITCH LIST     BACK  CLOSE",
                        "GAŁKA / KRZYŻAK ZAZNACZ     PRZYCISKI NA DOLE WYKONUJĄ     ZDERZAKI ZMIEŃ LISTĘ     WSTECZ ZAMKNIJ")
                    : Tr("CLICK OR W / S SELECT     ENTER OR THE PROMPT BELOW DOES IT     X SECOND ACTION     M MESSAGE     R READY     L LEAVE PARTY     TAB SWITCH LIST     P OR ESC CLOSE",
                        "KLIKNIJ LUB W / S ZAZNACZ     ENTER LUB PRZYCISK NA DOLE WYKONUJE     X DRUGA AKCJA     M WIADOMOŚĆ     R GOTOWY     L OPUŚĆ GRUPĘ     TAB ZMIEŃ LISTĘ     P LUB ESC ZAMKNIJ");
            Fit("anim-group.keyTx", s, 3500.0f, 24.0f);
        }
        void FooterPrompts(const Row* rows, int nr)
        {
            char ql[96];
            std::snprintf(ql, sizeof ql, Tr("SEND \"%s\"", "WYŚLIJ \"%s\""), Quick(g_net.qf, true));
            const bool pad = engine::menu_input::PadMode();
            if (g_panel.col == 2 && MsgAvail()) {
                const char* sel = g_panel.msgTyping ? Tr("SEND", "WYŚLIJ")
                    : pad ? ql : Tr("TYPE A MESSAGE", "NAPISZ WIADOMOŚĆ");
                Fit("anim-group.pSelTx", sel, 900.0f, 33.0f);
                Fit("anim-group.pActTx", pad ? Tr("ACTION", "AKCJA") : ql, 900.0f, 33.0f);
                Fit("anim-group.pSwTx", Tr("SWITCH LIST", "ZMIEŃ LISTĘ"), 900.0f, 33.0f);
                return;
            }
            const char* pri = social::ActionLabel(&g_state, RowPrimary(g_panel.col, rows, nr));
            const char* sec = social::ActionLabel(&g_state, RowSecondary(g_panel.col, rows, nr));
            Fit("anim-group.pSelTx", pri[0] ? pri : Tr("SELECT", "WYBIERZ"), 900.0f, 33.0f);
            Fit("anim-group.pActTx", sec[0] ? sec : Tr("ACTION", "AKCJA"), 900.0f, 33.0f);
            Fit("anim-group.pSwTx", Tr("SWITCH LIST", "ZMIEŃ LISTĘ"), 900.0f, 33.0f);
        }
        void Fill()
        {
            char a[240], b[240], c[240], d[240];
            UiText("anim-group.hd.hdKick", Tr("PARTY AND FRIENDS", "GRUPA I ZNAJOMI"));
            UiText("anim-group.hd.hdTitle", Tr("FRIENDS", "ZNAJOMI"));
            const bool show = g_net.have;
            const char* ld = !show
                ? (!g_busy.load() && g_net.fails >= 2
                    ? Tr("THE SERVER DID NOT ANSWER", "SERWER NIE ODPOWIADA")
                    : Tr("LOADING YOUR FRIENDS", "WCZYTYWANIE ZNAJOMYCH")) : "";
            UiText("anim-group.ldTx", ld);
            UiVisible("anim-group.ldTx", !show);
            UiVisible("anim-group.lf", show);
            UiVisible("anim-group.rt", show);
            UiText("anim-group.pBackTx", Tr("BACK", "WSTECZ"));
            if (!show) return;
            Fit("anim-group.hd.hdMe", g_state.meName, 1300.0f, 47.0f);
            std::snprintf(a, sizeof a, Tr("YOUR FRIEND ID  %s", "TWOJE ID  %s"), g_state.meId);
            Fit("anim-group.hd.hdId", a, 1400.0f, 33.0f);
            int ln = LeftN();
            if (g_panel.foc[0] >= ln) g_panel.foc[0] = ln ? ln - 1 : 0;
            if (!ln && g_panel.col == 0) g_panel.col = 1;
            UiText("anim-group.lf.lTitle", Tr("PARTY", "GRUPA"));
            if (g_state.hasParty) {
                std::snprintf(a, sizeof a, "%d / %d%s%s", g_state.nm,
                    g_state.pmax ? g_state.pmax : 4,
                    g_state.meLeader ? Tr("  -  YOU ARE THE LEADER", "  -  JESTEŚ LIDEREM") : "",
                    g_state.searching ? Tr("  -  SEARCHING", "  -  SZUKA MECZU") : "");
                Fit("anim-group.lf.lSub", a, 980.0f, 33.0f);
            } else UiText("anim-group.lf.lSub", "");
            UiText("anim-group.lf.lNone", Tr("NO PARTY YET. INVITE A FRIEND FROM THE LIST ON THE RIGHT - A PARTY QUEUES TOGETHER AND PLAYS ON ONE TEAM.",
                "JESZCZE NIE MASZ GRUPY. ZAPROŚ ZNAJOMEGO Z LISTY PO PRAWEJ - GRUPA SZUKA MECZU RAZEM I GRA W JEDNEJ DRUŻYNIE."));
            UiVisible("anim-group.lf.lNone", !ln);

            Row rows[1 + social::kMaxInvites + 2 * kRightRows + social::kMaxFriends];
            int nr = RightRows(rows);
            Window(nr);
            for (int i = 0; i < kLeftRows; i++) {
                const bool foc = g_panel.col == 0 && g_panel.foc[0] == i;
                if (i >= ln) { SetRow(0, i, false, 0, "", "", "", "", false, false); continue; }
                Action pri = Action::None, sec = Action::None;
                social::RowActions(&g_state, 0, i, rows, nr, pri, sec);
                if (i < g_state.nm) {
                    const social::Member& m = g_state.m[i];
                    std::snprintf(a, sizeof a, "%s%s", m.name, m.me ? Tr("  (YOU)", "  (TY)") : "");
                    const char* word = social::StatusWord(m.status, b, sizeof b);
                    std::snprintf(c, sizeof c, "%s%s%s%s",
                        m.leader ? "<font color=\"#3FA9F5\">" : "",
                        i == 0 && g_state.hasParty ? Tr("LEADER  ", "LIDER  ") : "",
                        m.ready ? Tr("READY  ", "GOTOWY  ") : "", word);
                    SetRow(0, i, true, social::Tone(social::Presence(m.status)), a, c,
                        i == 0 && g_state.hasParty ? Tr("PARTY", "GRUPA") : "",
                        social::ActionLabel(&g_state, pri), foc, g_hvCol == 0 && g_hvRow == i,
                        true, m.me != 0);
                } else if (i == g_state.nm) {
                    SetRow(0, i, true, 0, Tr("READY UP", "GOTOWY"), "", "",
                        social::ActionLabel(&g_state, pri), foc,
                        g_hvCol == 0 && g_hvRow == i, false);
                } else {
                    SetRow(0, i, true, 0, g_state.meLeader ? Tr("DISBAND PARTY", "ROZWIĄŻ GRUPĘ")
                        : Tr("LEAVE PARTY", "OPUŚĆ GRUPĘ"), "", "",
                        social::ActionLabel(&g_state, pri), foc,
                        g_hvCol == 0 && g_hvRow == i, false);
                }
            }
            for (int k = 0; k < kRightRows; k++) {
                const int i = g_panel.off[1] + k;
                const bool foc = g_panel.col == 1 && g_panel.foc[1] == i;
                if (i >= nr) { SetRow(1, k, false, 0, "", "", "", "", false, false); continue; }
                const Row& r = rows[i];
                Action pri = Action::None, sec = Action::None;
                social::RowActions(&g_state, 1, i, rows, nr, pri, sec);
                const char* name = "", *st = "", *tag = "";
                int tone = 0;
                bool playerRow = true;   // ADD A FRIEND is an action row (no rank fallback)
                if (r.kind == RowKind::Add) {
                    name = Tr("ADD A FRIEND", "DODAJ ZNAJOMEGO");
                    tag = Tr("TYPE A NAME OR A STEAM ID", "WPISZ NAZWĘ LUB ID STEAM");
                    playerRow = false;
                } else if (r.kind == RowKind::PartyInvite) {
                    const social::Request& q = g_state.pinv[r.idx];
                    name = q.name; tag = Tr("PARTY INVITE", "ZAPROSZENIE DO GRUPY");
                } else if (r.kind == RowKind::Request) {
                    const social::Request& q = g_state.in[r.idx];
                    name = q.name; tag = Tr("FRIEND REQUEST", "ZAPROSZENIE DO ZNAJOMYCH");
                } else if (r.kind == RowKind::Friend) {
                    const social::Friend& f = g_state.friends[r.idx];
                    name = f.name;
                    st = social::StatusWord(f.status, b, sizeof b);
                    tone = social::Tone(social::Presence(f.status));
                } else if (r.kind == RowKind::Outgoing) {
                    name = g_state.out[r.idx].name;
                    tag = Tr("REQUEST SENT", "ZAPROSZENIE WYSŁANE");
                }
                std::snprintf(d, sizeof d, "%s", social::ActionLabel(&g_state, pri));
                SetRow(1, k, true, tone, name, st, tag, d, foc,
                    g_hvCol == 1 && g_hvRow == k, playerRow);
            }
            MsgFill();
            if (Now() < g_net.msgUntil) Fit("anim-group.msgTx", g_net.msg, 1700.0f, 33.0f);
            else UiText("anim-group.msgTx", "");
            KeyHints();
            FooterPrompts(rows, nr);
        }
        Action RowPrimary(int col, const Row* rows, int nr)
        {
            Action pri = Action::None, sec = Action::None;
            const int foc = col ? g_panel.foc[1] : g_panel.foc[0];
            if (foc >= 0 && (col ? foc < nr : true))
                social::RowActions(&g_state, col, foc, rows, nr, pri, sec);
            return pri;
        }
        Action RowSecondary(int col, const Row* rows, int nr)
        {
            Action pri = Action::None, sec = Action::None;
            const int foc = col ? g_panel.foc[1] : g_panel.foc[0];
            if (foc >= 0 && (col ? foc < nr : true))
                social::RowActions(&g_state, col, foc, rows, nr, pri, sec);
            return sec;
        }
        void PageAlpha(float f)
        {
            UiAlpha("anim-group", f);
        }
        void Enter()
        {
            const bool restoring = g_msgHeld.valid;
            const bool fromPause = g_fromPause;
            g_fromPause = false;
            if (g_panel.msgTyping)
                engine::text_input::End(engine::text_input::Owner::Friends);
            g_panel = PanelState{};
            g_panel.up = true;
            g_panel.enterMs = Now();
            g_panel.col = g_state.hasParty ? 0 : 1;
            if (fromPause && UnreadTotal() > 0 && MsgAvail()) g_panel.col = 2;
            if (g_panel.col == 2 && MsgAvail()) {
                MsgListBuild();
                MsgWindow(g_msgN);
                if (!g_net.with[0] && g_msgN > 0) MsgPick(0);
            }
            g_net.fetch = g_net.with[0] != 0;
            g_net.selMs = 0;
            g_net.nextPoll = 0;          // opening the page asks at once
            g_net.msgUntil = 0;
            g_hvMsgQ = -1;
            g_hvMsgField = false;
            for (int k = 0; k < kQuickN; k++) g_qx[k] = g_qw[k] = 0.0f;
            g_hSel = g_hUp = g_hDown = g_hLeft = g_hRight = false;
            g_hBack = g_hPrev = g_hNext = g_hAct = false;
            g_repUp = g_repDown = 0;
            if (restoring) MsgRestoreAfterBack();
            Sfx("sfx-open");
        }
        void Close()
        {
            MsgTypingStop();
            g_msgHeld.valid = false;
            g_panel.closing = true;
            g_panel.closeMs = Now();
        }
        void PageTick(uint64_t now, uint64_t top)
        {
            (void) top;
            if (!g_panel.up) Enter();
            if (g_panel.closing) {
                if (g_panel.closeMs && now - g_panel.closeMs >= 170) {
                    PopPage();
                    g_panel.closing = false;
                    g_panel.up = false;
                    g_panel.closeMs = 0;
                    return;
                }
                PageAlpha(1.0f - static_cast<float>(now - g_panel.closeMs) / 170.0f);
                return;
            }
            bool selEdge = MenuEdge(g_held.sel, g_hSel);
            bool upEdge = Repeat(g_held.up, g_hUp, g_repUp, now);
            bool downEdge = Repeat(g_held.down, g_hDown, g_repDown, now);
            bool leftEdge = MenuEdge(g_held.left, g_hLeft);
            bool rightEdge = MenuEdge(g_held.right, g_hRight);
            bool back = MenuEdge(g_held.back, g_hBack);
            bool prev = MenuEdge(g_held.prev, g_hPrev);
            bool next = MenuEdge(g_held.next, g_hNext);
            bool act = MenuEdge(g_held.act, g_hAct);
            bool esc = KeyEdge(engine::window::kEscape);

            // Click-to-nav (ext FrScan + the click_f gate): a row click ONLY moves the
            // selection -- a mouse-sourced menu-select always belongs to the engine's
            // focused row, so it is dropped for a few frames after any click. An action
            // then needs the footer prompt (hv_sel / hv_act) or a key / pad button.
            bool click = g_click;
            if (click) g_clickFrame = engine::frame::Count() ? engine::frame::Count() : 1;

            Row rows[1 + social::kMaxInvites + 2 * kRightRows + social::kMaxFriends];
            int nr = RightRows(rows);
            int ln = LeftN();
            ScanHover(ln, nr);

            if (g_panel.typing) {
                TypingTick(now);
                const bool kbBs = KeyHeld(engine::window::kBack) || (g_panel.bsMs && now - g_panel.bsMs < 300);
                if (esc || (back && !kbBs)) { TypingStop(); esc = back = false; }   // build-202 R-J9TL
                else if (KeyEdge(engine::window::kReturn)) SendTyped();
                else if (click && !g_hvBack
                    && !(g_hvCol == 1 && g_hvRow == 0 && g_panel.off[1] == 0))
                    TypingStop();                  // a click elsewhere leaves the field
                back = false;
                if (!g_hvBack) click = false;      // BACK still closes while typing
                selEdge = upEdge = downEdge = leftEdge = rightEdge = 0;
                prev = next = act = false;
            }
            if (g_panel.msgTyping) {
                MsgTypingTick(now);                // Enter sends; Escape stops the line
                MsgField(now);
                if (click && g_hvSel) MsgSendTyped();
                else if (click && g_hvMsgQ >= 0) {
                    g_net.qf = g_hvMsgQ;
                    MsgSend(Quick(g_net.qf, false));
                } else if (click && !g_hvMsgField && !g_hvBack) MsgTypingStop();
                esc = back = false;
                if (!g_hvBack) click = false;
                selEdge = upEdge = downEdge = leftEdge = rightEdge = 0;
                prev = next = act = false;
            }
            if (esc || (click && g_hvBack)) { Close(); return; }
            if (back) {
                g_panel.backFrame = engine::frame::Count() ? engine::frame::Count() : 1;
                if (g_panel.msgTyping) MsgHoldForBack();
            }
            if (g_panel.backFrame && engine::frame::Count() >= g_panel.backFrame + 6) {
                if (g_msgHeld.valid) {
                    // The engine popped and re-pushed the page: Enter() restored the
                    // text; do not close. Without a re-push the held state is inert.
                    g_panel.backFrame = 0;
                    g_msgHeld.valid = false;
                } else {
                    Close();
                    return;
                }
            }
            if (KeyEdge('P') && !g_panel.msgTyping) { Close(); return; }

            if (KeyEdge('W')) upEdge = true;
            if (KeyEdge('S')) downEdge = true;
            bool x = KeyEdge('X') || KeyEdge(engine::window::kDelete);
            bool r = KeyEdge('R'), l = KeyEdge('L');
            bool m = KeyEdge('M');
            bool sw = KeyEdge(engine::window::kTab) || KeyEdge('Q') || KeyEdge('E');
            if (!g_net.have) { selEdge = upEdge = downEdge = x = r = l = m = 0; }
            if (selEdge && g_clickFrame && engine::frame::Count() - g_clickFrame <= 8)
                selEdge = false;                   // the engine's select rode on the click
            int col = g_panel.col;
            int n = col == 2 ? MsgListBuild() : (col ? nr : ln);
            int foc = g_panel.foc[col];

            if (col == 2 || (click && (g_hvCol == 2 || g_hvMsgQ >= 0 || g_hvMsgField))) {
                // MESSAGES owns W/S/stick, 1-4, pad left/right + ACTION and the chips.
                if (col != 2 && click) g_panel.col = 2;
                MsgInput(selEdge, upEdge, downEdge, leftEdge, rightEdge, 0, click, act || x);
                PageAlpha(1.0f);
                Fill();
                return;
            }
            if (upEdge && n) { foc = (foc + n - 1) % n; Sfx("sfx-cycle"); }
            if (downEdge && n) { foc = (foc + 1) % n; Sfx("sfx-cycle"); }
            if (sw || prev || next || leftEdge || rightEdge) {
                col = ColStep((prev || leftEdge) ? -1 : 1);
                g_panel.col = col;
                n = col == 2 ? MsgListBuild() : (col ? nr : ln);
                foc = g_panel.foc[col];
                Sfx("sfx-cycle");
                if (col == 2 && !g_net.with[0] && n) MsgPick(0);
            }
            bool clkRow = false;
            if (click && g_hvRow >= 0) {
                const int ci = g_hvCol;
                const int ri = ci == 2 ? g_panel.off[2] + g_hvRow
                    : ci ? g_panel.off[1] + g_hvRow : g_hvRow;
                col = ci; g_panel.col = col;       // hovered row becomes the focus
                foc = ri;
                n = col == 2 ? MsgListBuild() : (col ? nr : ln);
                Sfx("sfx-cycle");
                clkRow = true;
            }
            if (click && !clkRow && g_hvSel && !g_panel.typing) selEdge = true;
            if (click && !clkRow && g_hvAct && !g_panel.typing) act = true;
            if (foc < 0) foc = 0;
            if (n && foc >= n) foc = n - 1;
            g_panel.foc[col] = foc;
            if (col == 2) {
                MsgInput(selEdge, false, false, false, false, 0, false, false);
                PageAlpha(1.0f);
                Fill();
                return;
            }
            Action pri = Action::None, sec = Action::None;
            social::RowActions(&g_state, col, foc, rows, nr, pri, sec);
            if (r) { Action ap, as; social::RowActions(&g_state, 0, 0, rows, nr, ap, as); Do(ap, 0, 0, rows, nr); }
            if (l) { Action ap, as; social::RowActions(&g_state, 0, g_state.nm + 1, rows, nr, ap, as); Do(ap, 0, g_state.nm + 1, rows, nr); }
            if (m && col == 1 && foc >= 0 && foc < nr && rows[foc].kind == RowKind::Friend)
                MsgOpenId(g_state.friends[rows[foc].idx].id);
            if (selEdge) Do(pri, col, foc, rows, nr);
            if (x || act) Do(sec, col, foc, rows, nr);
            PageAlpha(1.0f);
            Fill();
        }

} // namespace net::friends13::detail
