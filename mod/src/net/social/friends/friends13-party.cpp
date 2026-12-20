#include "net/social/friends/friends13-internal.hpp"

namespace net::friends13::detail {

        bool InPartyState() { return g_net.have && g_state.hasParty && g_state.nm >= 2; }
        bool IsMemberState() { return InPartyState() && !g_state.meLeader; }
        bool ReadyState() { return social::MyReady(&g_state) != 0; }
        bool GateSearch()
        {
            if (!g_net.have || !g_state.hasParty || g_state.nm < 2) return false;
            const uint64_t now = Now();
            if (g_state.meLeader) {
                for (int i = 0; i < g_state.nm; i++)
                    if (!g_state.m[i].me && !g_state.m[i].leader && !g_state.m[i].ready)
                        TO1_LOG("friendsui: leader searches, %s is not ready yet (the daemon waits for it)\n",
                            g_state.m[i].name);
                return false;
            }
            if (g_autoPush && now - g_autoPush < kAutoWindowMs) {
                g_autoPush = 0;
                return false;
            }
            TO1_LOG("friendsui: a member's search request outside the follow-the-leader push - page popped, ready state unchanged\n");
            return true;
        }
        void NoteAutoPushState() { g_autoPush = Now(); }
        void ReadyPress()
        {
            const uint64_t now = Now();
            if (now - g_lastMemberPress < kActionCoolMs) return;
            g_lastMemberPress = now;
            const bool r = ReadyState();
            QueueAction(Action::Ready, 12, r ? "0" : "1");
            TO1_LOG("friendsui: member's FIND MATCH = %s%s\n", r ? "UNREADY" : "READY UP",
                !r && g_state.lsearch ? " (the leader searches: we follow)" : "");
        }
        int PartyStatus()
        {
            const auto st = net::matchmaking::GetState();
            if (st == net::matchmaking::State::Matched) return 3;
            if (st == net::matchmaking::State::Searching) return 2;
            return 1;
        }
        bool MenuVisible()
        {
            if (net::match::liveness::Live() || net::match::liveness::MatchEndHold()) return false;
            const uint64_t top = engine::widget::TopPage();
            return top == PageId("main-menu") || top == PageId("find-match-menu");
        }
        void PartyTick(uint64_t now, uint64_t top, uint64_t pMain)
        {
            static int lat = 0, inSearch = 0, prevReady = 0;
            static uint64_t pushedAt = 0, fakeAt = 0;
            static bool labelSet = false;
            const bool mem = IsMemberState() && MenuVisible();
            if (mem || labelSet) {
                const char* t = mem ? (ReadyState() ? Tr("UNREADY", "NIEGOTOWY") : Tr("READY UP", "GOTOWY"))
                                    : "FIND MATCH";
                if (top == pMain) {
                    UiText("anim-group.menuList.FindMatch.label0", t);
                    labelSet = mem;
                }
            }
            int mePresence = -1;
            for (int i = 0; i < g_state.nm; i++)
                if (g_state.m[i].me) mePresence = social::Presence(g_state.m[i].status);
            const uint64_t pFm = PageId("find-match-menu");
            if (InPartyState() && !g_state.meLeader && top == pFm && mePresence >= 0 && mePresence < 3
                && now - g_autoPush > kFakeSearchMs) {   // build-202 party queue: a party leader is never held
                if (!fakeAt) fakeAt = now;
                else if (now - fakeAt > kFakeSearchMs) {
                    fakeAt = 0; lat = inSearch = 0;
                    if (MENU2::IS_PAGE_ON_STACK(MenuStack::hudMenuStack, pFm)) {
                        PopPage();
                        net::ui::postmatch::NoteMmRefused();   // build-202 g_mm_back
                    }
                }
            } else fakeAt = 0;

            // build-202 party queue: a member that followed the leader into a
            // search returns to the MP menu when the leader leaves that search
            // (presence search -> menu/launcher/off; not a match found). Ready
            // stays; the leader's next FIND MATCH takes us along again.
            {
                static int lp = -1;
                int lpn = -1;
                if (InPartyState() && !g_state.meLeader)
                    for (int i = 0; i < g_state.nm; i++)
                        if (g_state.m[i].leader && !g_state.m[i].me)
                            lpn = social::Presence(g_state.m[i].status);
                const uint64_t pFm2 = PageId("find-match-menu");
                if (lp == 3 && lpn >= 0 && lpn < 3 && top == pFm2
                    && net::requeue::TicketHeld()
                    && !net::match::Get().InLiveMatch()
                    && !net::ui::postmatch::MmBackActive()
                    && MENU2::IS_PAGE_ON_STACK(MenuStack::hudMenuStack, pFm2)) {
                    PopPage();
                    net::ui::postmatch::NoteMmRefused();
                    lat = inSearch = 0;
                }
                lp = lpn;
            }
            const int r = ReadyState() ? 1 : 0;
            if (r && !prevReady) lat = 0;
            prevReady = r;
            const bool ls = mem && g_state.lsearch != 0;
            if (!ls) { lat = inSearch = 0; return; }
            const int st = PartyStatus();
            if (inSearch) {
                if (top == pMain && st < 3 && now - pushedAt > 4000) {
                    inSearch = 0;
                    QueueAction(Action::Ready, 12, "0");
                }
                return;
            }
            if (lat || !r || top != pMain || st != 2) return;
            lat = inSearch = 1;
            pushedAt = g_autoPush = now;
            PushPage("to1/find-match-menu");
            TO1_LOG("friendsui: the leader searches and we are ready - search page pushed (the party queues together)\n");
        }
        void LobbyPath(char* out, size_t cap, int row, const char* leaf)
        {
            std::snprintf(out, cap,
                "anim-group.lobbyPanel.lobbyList.Player%d.%s", row, leaf);
        }
        void CopyRowName(char* dst, size_t cap, const char* src)
        {
            if (!src) { dst[0] = 0; return; }
            std::snprintf(dst, cap, "%s", src);
        }
        bool SameRowName(const char* a, const char* b)
        {
            return a && b && _stricmp(a, b) == 0;
        }
        void LobbyPartyRows(int st, bool force)
        {
            const bool want = g_net.have && g_state.hasParty
                && st >= 0 && st <= 2 && MenuVisible();
            if (!want) {
                if (g_lobbyDecor.shown && st >= 0 && st <= 2) {
                    for (int r = 1; r <= g_lobbyDecor.shown; r++) {
                        char p[112];
                        LobbyPath(p, sizeof p, r, "nameLabel");
                        UiText(p, "");
                        g_lobbyDecor.name[r][0] = 0;
                    }
                    if (std::strcmp(g_lobbyDecor.count, "1 / 8")) {
                        UiText("anim-group.lobbyPanel.lobbyCount", "1 / 8");
                        std::snprintf(g_lobbyDecor.count, sizeof g_lobbyDecor.count, "1 / 8");
                    }
                }
                g_lobbyDecor.shown = 0;
                return;
            }

            int r = 1;
            for (int i = 0; i < g_state.nm && r < lcore::kRows; i++) {
                if (g_state.m[i].me || !g_state.m[i].name[0]) continue;
                const int row = r++;
                char p[112];
                LobbyPath(p, sizeof p, row, "nameLabel");
                if (force || std::strcmp(g_lobbyDecor.name[row], g_state.m[i].name))
                    UiText(p, g_state.m[i].name);
                CopyRowName(g_lobbyDecor.name[row], sizeof g_lobbyDecor.name[row],
                    g_state.m[i].name);
            }
            for (int k = r; k <= g_lobbyDecor.shown; k++) {
                char p[112];
                LobbyPath(p, sizeof p, k, "nameLabel");
                UiText(p, "");
                g_lobbyDecor.name[k][0] = 0;
            }
            char count[24];
            std::snprintf(count, sizeof count, "%d / 8", r);
            if (force || std::strcmp(count, g_lobbyDecor.count)) {
                UiText("anim-group.lobbyPanel.lobbyCount", count);
                CopyRowName(g_lobbyDecor.count, sizeof g_lobbyDecor.count, count);
            }
            g_lobbyDecor.shown = r - 1;
        }
        void WriteLobbyTabs(const lcore::Tab tabs[lcore::kRows], bool force)
        {
            static const char* const kLeaf[5] =
                { "", "tabGrey", "tabGreen", "tabBlue", "tabRed" };
            for (int r = 0; r < lcore::kRows; r++) {
                if (!force && g_lobbyDecor.tab[r] == tabs[r]) continue;
                for (int k = 1; k <= 4; k++) {
                    char p[112];
                    LobbyPath(p, sizeof p, r, kLeaf[k]);
                    UiVisible(p, tabs[r] == static_cast<lcore::Tab>(k));
                }
                g_lobbyDecor.tab[r] = tabs[r];
            }
        }
        void LobbyTabs(int st, uint64_t top, int found, const bool enemy[],
            bool lobby, bool force)
        {
            lcore::Tab tabs[lcore::kRows]{};
            if (found >= 0) {
                for (int r = 0; r < lcore::kRows; r++)
                    tabs[r] = lcore::MatchTab(r, enemy, found);
            } else if (lobby) {
                // ext's empty branch: a persistent lobby owns the rows, so no
                // relative team tabs are drawn over its READY / OPEN statuses.
            } else if (st >= 3 && top == PageId("find-match-menu")) {
                for (int r = 1; r < lcore::kRows; r++)
                    tabs[r] = lcore::SearchTab(r, search_rows::Tab(r), false);
            } else if (g_net.have && g_state.hasParty && g_state.nm >= 2) {
                tabs[0] = lcore::PartyTab(0, ReadyState() != 0, g_state.meLeader != 0,
                    nullptr, 0);
                if (st <= 2) {
                    int mateReady[social::kMaxMembers]{};
                    int n = 0;
                    for (int i = 0; i < g_state.nm && n < social::kMaxMembers; i++) {
                        if (g_state.m[i].me || !g_state.m[i].name[0]) continue;
                        mateReady[n++] = g_state.m[i].ready;
                    }
                    for (int r = 1; r < lcore::kRows; r++)
                        tabs[r] = lcore::PartyTab(r, false, false, mateReady, n);
                }
            }
            WriteLobbyTabs(tabs, force);
        }
        void LobbyNames(int found, const int idx[], bool force)
        {
            if (found <= 0) return;
            for (int k = 0; k < found; k++) {
                char nm[49];
                std::snprintf(nm, sizeof nm, "%s", net::match::Get().RosterName(idx[k]));
                if (!nm[0]) continue;
                const int row = k + 1;
                char p[112];
                LobbyPath(p, sizeof p, row, "nameLabel");
                if (force || std::strcmp(g_lobbyDecor.name[row], nm))
                    UiText(p, nm);
                CopyRowName(g_lobbyDecor.name[row], sizeof g_lobbyDecor.name[row], nm);
            }
        }
        void LobbyRanks(int used, const char names[lcore::kRows][48],
            const bool me[lcore::kRows], uint64_t now, bool force)
        {
            const int ownRole = net::clan::OwnRole();
            bool same = !force && now - g_lobbyDecor.rankAt < 1000
                && ownRole == g_lobbyDecor.rankRole;
            for (int r = 0; r < lcore::kRows && same; r++)
                if (me[r] != g_lobbyDecor.rankMe[r]
                    || std::strcmp(names[r], g_lobbyDecor.rankName[r]))
                    same = false;
            if (same) return;

            for (int r = 0; r < lcore::kRows; r++) {
                char base[112], icon[128], num[128];
                std::snprintf(base, sizeof base,
                    "anim-group.lobbyPanel.lobbyList.Player%d", r);
                std::snprintf(icon, sizeof icon, "%s.rkIcon", base);
                std::snprintf(num, sizeof num, "%s.rkNum", base);
                if (r >= used)
                    net::rank_badge::DrawBadgeRole(icon, num, "", false, 0);
                else if (me[r])
                    net::rank_badge::DrawMe(icon, num, 0, 0, ownRole);
                else
                    net::rank_badge::DrawBadge(icon, num, names[r], true);
                CopyRowName(g_lobbyDecor.rankName[r], sizeof g_lobbyDecor.rankName[r],
                    names[r]);
                g_lobbyDecor.rankMe[r] = me[r];
            }
            g_lobbyDecor.rankRole = ownRole;
            g_lobbyDecor.rankAt = now;
        }
        const char* LobbyStatusText(lcore::Status st, char* out, size_t cap)
        {
            switch (st) {
            case lcore::Status::Ready:
                std::snprintf(out, cap, "<font color=\"#B4B6BA\">%s</font>",
                    Tr("READY", "GOTOWY"));
                break;
            case lcore::Status::InSummary:
                std::snprintf(out, cap, "<font color=\"#6E7074\">%s</font>",
                    Tr("IN SUMMARY", "W PODSUMOWANIU"));
                break;
            case lcore::Status::New:
                std::snprintf(out, cap, "<font color=\"#8FB88A\">%s</font>",
                    Tr("NEW", "NOWY"));
                break;
            case lcore::Status::Open:
                std::snprintf(out, cap, "<font color=\"#5A5C60\">%s</font>",
                    Tr("OPEN", "WOLNE"));
                break;
            default:
                out[0] = 0;
                break;
            }
            return out;
        }
        void LobbyHeader(bool lobby, int left, bool force)
        {
            char header[net::ui::settext::core::kTextCap]{};
            if (lobby) {
                char label[64];
                if (left > 0)
                    std::snprintf(label, sizeof label, "%s",
                        Tr("NEXT MATCH IN", "NASTĘPNY MECZ ZA"));
                else
                    std::snprintf(label, sizeof label, "%s", Tr("STARTING", "START"));
                net::ui::settext::core::LobbyHeader(header, sizeof header, label, left);
            }
            if (!force && !std::strcmp(header, g_lobbyDecor.header)) return;
            CopyRowName(g_lobbyDecor.header, sizeof g_lobbyDecor.header, header);
            if (!lobby) {
                net::ui::settext_hook::ClearLobbyCount();
                return;                         // winmm's "n / 8" shows again
            }
            const uint64_t w = engine::widget::Page("anim-group.lobbyPanel.lobbyCount");
            net::ui::settext_hook::SetLobbyCount(w, header);
            // A direct write covers a game build where the raw setter hook could
            // not be installed. When it is installed this same write is tagged as
            // ours and the hook swaps it to the identical header exactly once.
            UiText("anim-group.lobbyPanel.lobbyCount", header);
        }
        void LobbyMarks(int st, int found, bool lobby, int left,
            const char names[lcore::kRows][48], const bool me[lcore::kRows],
            int used, bool force)
        {
            bool party[lcore::kRows]{}, leader[lcore::kRows]{};
            lcore::Ready ready[lcore::kRows]{};
            const bool inParty = g_net.have && g_state.hasParty && g_state.nm >= 2;
            if (inParty) {
                for (int r = 0; r < used && r < lcore::kRows; r++) {
                    const social::Member* m = nullptr;
                    if (me[r]) {
                        for (int i = 0; i < g_state.nm; i++)
                            if (g_state.m[i].me) { m = &g_state.m[i]; break; }
                    } else if (names[r][0]) {
                        for (int i = 0; i < g_state.nm && !m; i++)
                            if (!g_state.m[i].me && g_state.m[i].name[0]
                                && SameRowName(g_state.m[i].name, names[r]))
                                m = &g_state.m[i];
                    }
                    if (!m) continue;
                    party[r] = true;
                    leader[r] = m->leader != 0;
                    const bool idle = st <= 2 || search_rows::Tab(r) == 3;
                    ready[r] = lcore::PartyReady(found >= 0, idle,
                        m->leader != 0, m->ready != 0);
                }
            }

            lcore::Status status[lcore::kRows]{};
            bool seat[lcore::kRows]{};
            for (int r = 0; r < lcore::kRows; r++) {
                seat[r] = lobby && r > 0
                    && scrcore::SeatText(search_rows::Name(r));
                status[r] = lobby
                    ? lcore::LobbyStatus(r, search_rows::LobbyStatus(r), seat[r])
                    : lcore::Status::None;
                if (lobby) ready[r] = lcore::Ready::None; // lbSt replaces the tag
            }

            for (int r = 1; r < lcore::kRows; r++) {
                const bool had = g_lobbyDecor.seat[r];
                if (!force && seat[r] == had) continue;
                if (!lobby && !seat[r] && !had) continue; // ext fr_lobby_open_seats early-out
                char p[112];
                LobbyPath(p, sizeof p, r, "spinner");
                UiAlpha(p, seat[r] ? 0.0f : 1.0f);
                g_lobbyDecor.seat[r] = seat[r];
            }

            LobbyHeader(lobby, left, force);

            for (int r = 0; r < lcore::kRows; r++) {
                if (!force && status[r] == g_lobbyDecor.status[r]) continue;
                char p[112], t[160];
                LobbyPath(p, sizeof p, r, "lbSt");
                UiVisible(p, status[r] != lcore::Status::None);
                if (status[r] != lcore::Status::None)
                    UiText(p, LobbyStatusText(status[r], t, sizeof t));
                g_lobbyDecor.status[r] = status[r];
            }

            for (int r = 0; r < lcore::kRows; r++) {
                if (!force && party[r] == g_lobbyDecor.party[r]
                    && leader[r] == g_lobbyDecor.leader[r]
                    && ready[r] == g_lobbyDecor.ready[r])
                    continue;
                char p[112];
                LobbyPath(p, sizeof p, r, "partyBar");
                UiVisible(p, party[r]);
                LobbyPath(p, sizeof p, r, "pmRole");
                UiVisible(p, party[r] && !lobby);
                if (party[r])
                    UiText(p, leader[r] ? Tr("PARTY LEAD", "LIDER GRUPY")
                                        : Tr("PARTY", "GRUPA"));
                LobbyPath(p, sizeof p, r, "pmReady");
                UiVisible(p, ready[r] == lcore::Ready::Ready);
                if (ready[r] == lcore::Ready::Ready)
                    UiText(p, Tr("READY", "GOTOWY"));
                LobbyPath(p, sizeof p, r, "pmNot");
                UiVisible(p, ready[r] == lcore::Ready::NotReady
                    || ready[r] == lcore::Ready::InSummary);
                if (ready[r] == lcore::Ready::NotReady)
                    UiText(p, Tr("NOT READY", "NIEGOTOWY"));
                else if (ready[r] == lcore::Ready::InSummary)
                    UiText(p, Tr("IN SUMMARY", "W PODSUMOWANIU"));
                g_lobbyDecor.party[r] = party[r];
                g_lobbyDecor.leader[r] = leader[r];
                g_lobbyDecor.ready[r] = ready[r];
            }
        }
        void LobbyDecorations(uint64_t top)
        {
            const uint64_t pMain = PageId("main-menu");
            const uint64_t pFm = PageId("find-match-menu");
            if (top != pMain && top != pFm) return;

            // native stand-in for the engine's party-status byte: in a match 4,
            // searching 3, otherwise connected 2.
            const int st = net::match::Get().InLiveMatch() ? 4
                : net::requeue::TicketHeld() ? 3 : 2;
            if (st < 0) {
                g_lobbyDecor = LobbyDecorState{};
                g_lobbyDecor.top = top;
                search_rows::SetLobbyUi(false);
                net::ui::settext_hook::ClearLobbyCount();
                return;
            }
            const bool force = g_lobbyDecor.top != top;
            if (force) {
                g_lobbyDecor = LobbyDecorState{};
                g_lobbyDecor.top = top;
            }

            int left = 0, back = 0, post = 0;
            net::requeue::LobbyCounts(left, back, post);
            const bool lobby = st == 3 && top == pFm && back + post > 0;
            search_rows::SetLobbyUi(lobby);

            int idx[kMaxNetPlayers]{};
            int en[kMaxNetPlayers]{};
            int found = -1;
            // build-202: MATCH FOUND only (st==4); state 3 searching keeps the
            // daemon's relative [T1]/[T2], never a stale match roster.
            if (st == 4 && top != pMain && net::session::IsRunning())
                found = net::match::Get().RosterSorted(idx, en);
            const bool enemy[kMaxNetPlayers] = {
                en[0] != 0, en[1] != 0, en[2] != 0, en[3] != 0,
                en[4] != 0, en[5] != 0, en[6] != 0, en[7] != 0
            };

            char names[lcore::kRows][48]{};
            bool me[lcore::kRows]{};
            int used = 0;
            if (found >= 0) {
                used = found + 1;
                me[0] = true;
                for (int k = 0; k < found; k++)
                    std::snprintf(names[k + 1], sizeof names[0], "%s",
                        net::match::Get().RosterName(idx[k]));
            } else if (st >= 3 && top == pFm) {
                used = lcore::kRows;
                me[0] = true;
                for (int r = 1; r < lcore::kRows; r++)
                    CopyRowName(names[r], sizeof names[r], search_rows::Name(r));
            } else {
                used = 1;
                me[0] = true;
                if (g_net.have && g_state.hasParty && st <= 2) {
                    for (int i = 0; i < g_state.nm && used < lcore::kRows; i++) {
                        if (g_state.m[i].me || !g_state.m[i].name[0]) continue;
                        CopyRowName(names[used], sizeof names[used],
                            g_state.m[i].name);
                        ++used;
                    }
                }
            }

            LobbyPartyRows(st, force);
            LobbyNames(found, idx, force);
            LobbyTabs(st, top, found, enemy, lobby, force);
            LobbyRanks(used, names, me, Now(), force);
            LobbyMarks(st, found, lobby, left, names, me, used, force);
        }
        void ButtonTick(uint64_t now)
        {
            static bool heldPad = false;
            // ext: never open on the first look (a pad button held on arrival).
            if (!g_armedOpen) {
                g_armedOpen = true;
                heldPad = g_held.next;
                return;
            }
            // build-202 R-J9TL: no P / RB while the menu chat types. The held
            // state still follows the key; a key held when typing closes does
            // not open the page either.
            const bool chatTyping = engine::text_input::Holder() == engine::text_input::Owner::Chat;
            const bool kp = KeyEdge('P') && !chatTyping;
            const bool pad = !chatTyping && MenuEdge(g_held.next, heldPad) && !KeyEdge('E');
            if (!(kp || pad) || now - g_openAt < kOpenCoolMs) return;
            g_openAt = now;
            TO1_LOG("friendsui: %s on the MP menu - pushing to1/friends13\n",
                kp ? "P" : "menu-next (pad)");
            PushPage("to1/friends13");
        }
        void ButtonDecorations(uint64_t top)
        {
            if (top != PageId("main-menu") && top != PageId("find-match-menu")) return;
            if (!g_net.have) { UiText("anim-group.friendsBtn.badge", ""); return; }
            const int badge = UnreadTotal();   // requests + invites + unread messages
            char b[32];
            std::snprintf(b, sizeof b, "%d", badge);
            UiText("anim-group.friendsBtn.badge", badge > 0 ? b : "");
            if (g_state.hasParty)
                std::snprintf(b, sizeof b, Tr("PARTY %d/%d", "GRUPA %d/%d"),
                    g_state.nm, g_state.pmax ? g_state.pmax : 4);
            else
                std::snprintf(b, sizeof b, Tr("%d ONLINE", "%d ONLINE"), g_state.no);
            UiText("anim-group.friendsBtn.status", b);
        }

} // namespace net::friends13::detail
