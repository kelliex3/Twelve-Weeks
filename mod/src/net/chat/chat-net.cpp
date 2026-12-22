#include "net/chat/chat-internal.hpp"

namespace net::chat::detail {


    bool Request(uint8_t sub, const char* arg)
    {
        int expected = 0;
        if (!g_busy.compare_exchange_strong(expected, 1)) return false;
        const char* tok = net::account::Token();
        if (!tok || std::strlen(tok) < 64) {
            g_busy.store(0);
            return false;
        }
        Job job;
        std::memcpy(job.req, tok, 64);
        job.req[64] = 1;                                  // packet version
        job.req[65] = static_cast<uint8_t>(Pl() ? 1 : 0); // language
        job.req[66] = sub;
        const size_t al = arg ? std::min(std::strlen(arg), kArgCap) : 0;
        if (al) std::memcpy(job.req + 67, arg, al);
        job.n = 67 + static_cast<int>(al);
        job.sub = sub;
        g_job = job;
        HANDLE h = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
        if (!h) {
            g_busy.store(0);
            return false;
        }
        CloseHandle(h);
        return true;
    }


    void Queue(uint8_t sub, const char* arg)
    {
        if (static_cast<size_t>(g_queueN) >= kQueueCap) {
            std::memmove(&g_queue[0], &g_queue[1], sizeof(Queued) * (kQueueCap - 1));
            g_queueN = static_cast<int>(kQueueCap) - 1;
        }
        g_queue[g_queueN].sub = sub;
        std::snprintf(g_queue[g_queueN].arg, kArgCap, "%s", arg ? arg : "");
        g_queueN++;
    }


    bool InParty() { return net::friends13::InParty(); }


    bool InLobby()
    {
        // ext chat.c: requeue's held ticket (`g_rq_back + g_rq_post > 0`), or
        // the FIND MATCH page with session state 3 (searching). Both readers
        // are shared now -- no second lobby latch and no new wire read.
        // Session state 4 = matched (the STARTING MATCH IN countdown): typing in
        // the lobby chat stays allowed - the lobby stays the same until the level
        // loads; the server keys a launched lobby's match to the lobby's chat
        // (5c1f540 ch_in_lobby; native: search ticket or the matchmaking flow).
        const bool onFindMatch = engine::widget::TopPage()
            == engine::widget::PageId("find-match-menu");
        return net::requeue::TicketHeld()
            || (onFindMatch && net::match::Get().lobbyPhase >= 0);
    }


    void LobbyLines(const core::PartyReply& d, uint64_t now)
    {
        if (d.lk && d.lk != g_lobbyKey) {
            g_lobbyKey = d.lk;
            g_lobbyLast = -1;
            g_store.n[Channel::kLobby] = 0;
            g_store.gen++;
        }
        for (int i = 0; i < d.n; i++) {
            const core::PartyLine& l = d.lines[i];
            if (l.id <= g_lobbyLast) continue;
            char me[40];
            const bool own = l.me != 0;
            if (own) OwnName(me, sizeof me);
            AddLine(Channel::kLobby, own ? me : l.name,
                NameColor(l.name, own, own ? kCol[Channel::kParty] : "#E6E6E6"),
                l.text, now);
        }
        if (d.last > g_lobbyLast) g_lobbyLast = d.last;
    }


    int MuteLeft()                 // 0 = may chat, -1 = muted for good, else seconds left
    {
        if (g_mute <= 0) return g_mute;
        const int64_t left = static_cast<int64_t>(g_mute)
            - static_cast<int64_t>((Now() - g_muteMs) / 1000);
        return left > 0 ? static_cast<int>(left) : 0;
    }

    void MuteSet(int m, const char* why)
    {
        const int was = g_mute;
        if (m != 0 && g_mute == 0)
            TO1_LOG("chat: muted by the server (%d s)%s%s\n", m,
                why && why[0] ? ": " : "", why ? why : "");
        else if (m == 0 && g_mute != 0) TO1_LOG("chat: mute over\n");
        g_mute = m;
        g_muteMs = Now();
        // voice bans ride the same server answer (ext vc_vban_set); voice.c reads it.
        net::voice::VbanSet(m, why ? why : "");
        if (!m) { g_muteWhy[0] = 0; g_muteShown = false; return; }
        if (why) std::snprintf(g_muteWhy, sizeof g_muteWhy, "%s", why);
        if (!why && was == 0) g_mutePollAt = 0;
        if (why && !g_muteShown) { g_muteShown = true; MuteNote(g_store.tab); }
    }


    void MuteNote(int tab)         // the line Enter shows instead of the typing line
    {
        const int left = MuteLeft();
        char t[360], tl[48];
        if (left < 0) std::snprintf(tl, sizeof tl, "%s", Pl() ? "NA ZAWSZE" : "FOR GOOD");
        else if (left >= 3600)
            std::snprintf(tl, sizeof tl, Pl() ? "JESZCZE %dH %02dMIN" : "%dH %02dM LEFT", left / 3600, left % 3600 / 60);
        else std::snprintf(tl, sizeof tl, Pl() ? "JESZCZE %d MIN" : "%d MIN LEFT", left / 60 + 1);
        std::snprintf(t, sizeof t, "%s - %s%s%s", Pl() ? "JESTEŚ WYCISZONY" : "YOU ARE MUTED",
            tl, g_muteWhy[0] ? ": " : "", g_muteWhy);
        AddLine(tab, "", "#E04848", t, Now());
        Sfx("sfx-menu-error");
    }

    void AdminLines(const core::PartyReply& d, uint64_t now)
    {
        if (!d.adminHas) {   // an answer without "achat" = an older server (off for this match); a failed request just tries again
            if (d.ok) { g_adminOff = true; TO1_LOG("chat: admin lines off for this match (the server has no achat)\n"); }
            return;
        }
        const bool first = g_adminLast == 0;
        int top = g_adminLast;
        for (int i = 0; i < d.adminN; i++) {
            const core::PartyLine& l = d.admin[i];
            if (l.id > top) top = l.id;
            if (l.id <= g_adminLast) continue;
            if (first && l.age > 30) continue;
            AddLine(Channel::kMatch, l.name, kAdminCol, l.text, now);
            TO1_LOG("chat: admin line %d from %s\n", l.id, l.name);
        }
        if (d.adminLast > top) top = d.adminLast;
        if (top > g_adminLast) g_adminLast = top;
    }


    void PartyLines(const core::PartyReply& d, uint64_t now)
    {
        for (int i = 0; i < d.n; i++) {
            const core::PartyLine& l = d.lines[i];
            if (l.id <= g_partyLast) continue;
            char me[40];
            const bool own = l.me != 0;
            if (own) OwnName(me, sizeof me);
            // PARTY + MATCH for named lines; the server's notes (no name) stay on PARTY (5c1f540 ch_add_party)
            AddParty(own ? me : l.name,
                NameColor(l.name, own, own ? kCol[Channel::kParty] : "#E6E6E6"),
                l.text, now);
        }
        if (d.last > g_partyLast) g_partyLast = d.last;
    }


    void NetTick(uint64_t now, bool inMatch)
    {
        const int have = g_have.exchange(0);
        if (have == 1) {
            core::PartyReply d;
            if (core::ParsePartyReply(d, g_reply, static_cast<size_t>(g_replyLen.load()))) {
                const uint8_t sub = g_job.sub;
                const bool lobby = sub == static_cast<uint8_t>(NetDaemonChatSub::kLSay)
                                || sub == static_cast<uint8_t>(NetDaemonChatSub::kLChat);
                const bool adminSub = sub == static_cast<uint8_t>(NetDaemonChatSub::kACHAT);
                // every server chat reply can carry "mute" (+ "why" on S_MUTE); a
                // line typed just before the mute reached us is refused "muted"
                if (d.muteHas)
                    MuteSet(d.mute, sub == static_cast<uint8_t>(NetDaemonChatSub::kMute) ? d.why : nullptr);
                if (!d.ok && !std::strcmp(d.err, "muted")) {
                    if (!d.muteHas) MuteSet(-1, nullptr);
                    if (sub != static_cast<uint8_t>(NetDaemonChatSub::kMLog))
                        MuteNote(lobby ? Channel::kLobby : Channel::kParty);
                    d.err[0] = 0;   // not also reported as a generic refusal
                }
                // The LOBBY tab shows while we search, but the server has a lobby
                // only after a match (the requeue lobby): a line typed during a
                // fresh search is refused "nolobby" too. Before any lobby: "no
                // lobby yet"; after the one we had closed: "is over". Repeats
                // refresh the newest note (ch_note).
                if (lobby && !d.ok && d.err[0]) {
                    const bool rate = !std::strcmp(d.err, "rate");
                    const bool had = g_lobbyKey != 0;
                    if (!std::strcmp(d.err, "nolobby")) g_lobbyKey = 0;
                    Note(Channel::kLobby,
                        rate ? Tr("TOO MANY MESSAGES - WAIT A MOMENT", "ZA DUŻO WIADOMOŚCI - POCZEKAJ CHWILĘ")
                             : had ? Tr("NOT SENT - THE LOBBY IS OVER", "NIE WYSŁANO - LOBBY SIĘ SKOŃCZYŁO")
                             : Tr("NOT SENT - THE LOBBY OPENS ONCE A MATCH IS FOUND",
                                  "NIE WYSŁANO - LOBBY POWSTAJE PO ZNALEZIENIU MECZU"));
                }
                if (adminSub) {
                    AdminLines(d, now);
                } else if (lobby) {
                    if (d.has) LobbyLines(d, now);
                } else if (!d.ok && d.err[0]) {
                    TO1_LOG("chat: server refused sub %u: %s\n", static_cast<unsigned>(sub), d.err);
                    if (sub == static_cast<uint8_t>(NetDaemonChatSub::kPSay)) {
                        const char* msg = !std::strcmp(d.err, "rate")
                            ? Tr("TOO MANY MESSAGES - WAIT A MOMENT", "ZA DUŻO WIADOMOŚCI - POCZEKAJ CHWILĘ")
                            : !std::strcmp(d.err, "noparty")
                            ? Tr("YOU ARE NOT IN A PARTY", "NIE MASZ GRUPY")
                            : Tr("NOT SENT", "NIE WYSŁANO");
                        Note(Channel::kParty, msg);
                    }
                }
                if (d.has && !lobby) PartyLines(d, now);
            }
        }
        if (g_busy.load()) return;
        if (g_queueN) {
            const Queued q = g_queue[0];
            if (Request(q.sub, q.arg)) {
                std::memmove(&g_queue[0], &g_queue[1],
                    sizeof(Queued) * static_cast<size_t>(g_queueN - 1));
                g_queueN--;
            }
            return;
        }
        // am I muted: once a minute (at once on a new match / on a first-seen mute)
        if ((inMatch || g_menuUp) && now >= g_mutePollAt) {
            g_mutePollAt = now + kMutePollMs;
            if (Request(static_cast<uint8_t>(NetDaemonChatSub::kMute), "")) return;
        }
        if (g_menuUp && !inMatch && InLobby() && now >= g_lobbyPollAt) {
            g_lobbyPollAt = now + kPollMs;
            char a[16];
            std::snprintf(a, sizeof a, "%d", g_lobbyLast < 0 ? 0 : g_lobbyLast);
            if (Request(static_cast<uint8_t>(NetDaemonChatSub::kLChat), a)) return;
        }
        // the admin lines of this match, every 2 s (before the party poll)
        if (inMatch && !g_adminOff && now >= g_adminNext) {
            g_adminNext = now + kPollMs;
            char a[16];
            std::snprintf(a, sizeof a, "%d", g_adminLast);
            if (Request(static_cast<uint8_t>(NetDaemonChatSub::kACHAT), a)) return;
        }
        if ((inMatch || g_menuUp) && InParty() && now >= g_pollAt) {
            g_pollAt = now + kPollMs;
            char a[16];
            std::snprintf(a, sizeof a, "%d", g_partyLast < 0 ? 0 : g_partyLast);
            Request(static_cast<uint8_t>(NetDaemonChatSub::kPChat), a);
        }
    }


    void QueueLog(int channel, const char* text)
    {
        char a[kLineBytes + 4];
        std::snprintf(a, sizeof a, "%c\n%s", channel == Channel::kTeam ? 't' : 'm', text);
        Queue(static_cast<uint8_t>(NetDaemonChatSub::kMLog), a);
    }


    void SendPeer(int channel, const char* text, uint64_t now)
    {
        core::WirePacket pkt[core::kMaxFragments];
        const size_t n = core::BuildPackets(pkt, core::kMaxFragments,
            static_cast<uint8_t>(channel), ++g_seq, text);
        if (!n) return;
        char me[40];
        OwnName(me, sizeof me);
        // own line shown at once (the broadcast never comes back to us); a TEAM
        // line goes to TEAM + MATCH (5c1f540 ch_add_team)
        if (channel == Channel::kTeam) AddTeam(me, NameColor(me, true, kCol[Channel::kParty]), text, now);
        else AddLine(channel, me, NameColor(me, true, kCol[Channel::kParty]), text, now);
        if (!net::match::liveness::Live()) {
            TO1_LOG("chat: %s line kept local (no match session)\n", kTabEn[channel]);
            return;
        }
        for (size_t i = 0; i < n; i++) {
            net::session::SendEventRaw(static_cast<uint8_t>(NetEventType::NEVT_CHAT_C7),
                pkt[i].data, pkt[i].size);
            g_resend.Add(pkt[i], now);
        }
        QueueLog(channel, text);
        TO1_LOG("chat: sent %s line (%d bytes, seq %u)\n", kTabEn[channel],
            static_cast<int>(std::strlen(text)), static_cast<unsigned>(g_seq));
    }


    void Send(int tab, const char* text, uint64_t now)
    {
        char clean[kLineBytes];
        if (core::Clean(text, std::strlen(text), clean, sizeof clean,
                        static_cast<int>(core::kMaxChars)) <= 0) return;
        // a line typed before the mute came is not sent; say so instead (5c1f540 ch_send)
        if (MuteLeft()) { MuteNote(tab); TO1_LOG("chat: line not sent (muted)\n"); return; }
        if (tab == Channel::kLobby) {
            Queue(static_cast<uint8_t>(NetDaemonChatSub::kLSay), clean);
            g_lobbyPollAt = now + kPollMs;
            return;
        }
        if (tab == Channel::kParty) {
            if (!InParty()) {
                AddLine(Channel::kParty, "", nullptr,
                    Tr("YOU ARE NOT IN A PARTY - INVITE A FRIEND ON THE FRIENDS PAGE",
                       "NIE MASZ GRUPY - ZAPROŚ ZNAJOMEGO NA STRONIE ZNAJOMYCH"), now);
                return;
            }
            Queue(static_cast<uint8_t>(NetDaemonChatSub::kPSay), clean);
            g_pollAt = now + kPollMs;
            return;
        }
        SendPeer(tab, clean, now);
    }

} // namespace net::chat::detail
