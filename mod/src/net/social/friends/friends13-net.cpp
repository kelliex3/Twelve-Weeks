#include "net/social/friends/friends13-internal.hpp"

namespace net::friends13::detail {

        void QueueAction(Action code, int sub, const char* arg);
        DWORD WINAPI Worker(LPVOID)
        {
            uint8_t job[kReqLen];
            std::memcpy(job, g_job, static_cast<size_t>(g_jobN));
            int res = 3;
            sockaddr_in a{};
            if (net::daemon::Addr(&a)) {
                uint8_t frame[2 + 1 + kReqLen];
                const int n = g_jobN + 1;
                frame[0] = static_cast<uint8_t>(n);
                frame[1] = static_cast<uint8_t>(n >> 8);
                frame[2] = kOpReq;
                std::memcpy(frame + 3, job, static_cast<size_t>(g_jobN));
                // A thread reply can be ~24 KB on top of the state; keep the 60 KB
                // receive buffer off the worker's small stack. The frame length is
                // 16-bit, so this is well within the wire format.
                static char rep[sizeof g_rep + 16];
                int sent = 0;
                const int got = net::daemon::Rpc(a, frame, n + 2, rep,
                    static_cast<int>(sizeof rep) - 1, 2500, 3500, 3500, &sent);
                if (sent) res = 2;
                const int ln = got >= 3
                    ? (rep[0] & 0xff) + ((rep[1] & 0xff) << 8) : 0;
                if (ln >= 2 && got >= ln + 2 && static_cast<uint8_t>(rep[2]) == kOpRep
                    && static_cast<size_t>(ln - 1) < kRepCap) {
                    std::memcpy(g_rep, rep + 3, static_cast<size_t>(ln - 1));
                    g_rep[ln - 1] = 0;
                    g_repLen.store(ln - 1);
                    res = 1;
                    net::daemon::MarkAlive();
                }
            }
            g_have.store(res);
            g_busy.store(0);
            return 0;
        }
        bool Start(int sub, const char* arg)
        {
            if (g_busy.load()) return false;
            if (!g_tok[0]) {
                const char* tok = net::account::Token();
                if (!tok || std::strlen(tok) < kTokenLen) return false;
                std::memcpy(g_tok, tok, kTokenLen);
                g_tok[kTokenLen] = 0;
            }
            std::memset(g_job, 0, sizeof g_job);
            std::memcpy(g_job, g_tok, kTokenLen);
            g_job[kTokenLen] = 1;                     // ver
            g_job[kTokenLen + 1] = static_cast<uint8_t>(Pl() ? 1 : 0);
            g_job[kTokenLen + 2] = static_cast<uint8_t>(sub);
            size_t al = arg ? std::strlen(arg) : 0;
            if (al > kArgMax) al = kArgMax;
            if (al) std::memcpy(g_job + kTokenLen + 3, arg, al);
            g_jobN = static_cast<int>(kTokenLen + 3 + al);

            g_busy.store(1);
            HANDLE h = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
            if (!h) { g_busy.store(0); return false; }
            CloseHandle(h);
            return true;
        }
        void Msg(const char* text, bool good)
        {
            std::snprintf(g_net.msg, sizeof g_net.msg, "<font color=\"#%s\">%s</font>",
                good ? "7CB494" : "F2625A", text ? text : "");
            g_net.msgUntil = Now() + 6000;
            g_panel.dirty = true;
        }
        void QueueAction(Action code, int sub, const char* arg)
        {
            g_net.actSub = sub;
            std::snprintf(g_net.actArg, sizeof g_net.actArg, "%s", arg ? arg : "");
            g_net.actCode = code;
            g_net.actPending = true;
            g_net.nfBefore = g_state.nf;
            Sfx("sfx-select");
            TO1_LOG("friendsui: action %d (sub %d %s)\n", static_cast<int>(code), sub,
                sub == 3 ? "<typed>" : g_net.actArg);
        }
        void NetTick(uint64_t now, bool panelUp, bool menuOk)
        {
            const int have = g_have.exchange(0);
            if (have == 1) {
                State tmp;
                if (social::Parse(&tmp, g_rep, static_cast<size_t>(g_repLen.load()))) {
                    // ext fr_net_tick: messages pass the same chat slur filter before
                    // anything is copied into the owner state.
                    for (int i = 0; i < tmp.nrc; i++)
                        net::chat::core::Censor(tmp.recent[i].text);
                    for (int i = 0; i < tmp.nth; i++)
                        net::chat::core::Censor(tmp.thread[i].text);
                    if (g_net.actInflight) {
                        if (!tmp.ok) {
                            Msg(social::ErrorText(tmp.err), false);
                            Sfx("sfx-menu-error");
                            if (!panelUp && ToastCardEnabled())
                                FtPush(kToastBad, "", "", social::ErrorText(tmp.err), 5.5f, 0);
                        } else {
                            const char* ok = social::OkText(g_net.actCode, tmp.nf > g_net.nfBefore);
                            Msg(ok, true);
                            if (!panelUp && ToastCardEnabled() && ok[0])
                                FtPush(kToastGood, "", "", ok, 4.5f, 0);
                        }
                        g_net.actInflight = false;
                    }
                    if (g_net.sendInflight) {
                        if (!tmp.ok) {
                            const char* err = !std::strcmp(tmp.err, "rate")
                                ? Tr("TOO MANY MESSAGES - WAIT A MOMENT", "ZA DUŻO WIADOMOŚCI - POCZEKAJ CHWILĘ")
                                : !std::strcmp(tmp.err, "notfriend")
                                ? Tr("YOU CAN ONLY MESSAGE FRIENDS", "WIADOMOŚCI MOŻNA PISAĆ TYLKO DO ZNAJOMYCH")
                                : social::ErrorText(tmp.err);
                            Msg(err, false);
                            Sfx("sfx-menu-error");
                            TO1_LOG("friendsui: message refused: %s\n", tmp.err);
                        } else {
                            TO1_LOG("friendsui: message sent\n");
                        }
                        g_net.sendInflight = false;
                    }
                    // The thread belongs to the open conversation only; a send reply
                    // carries its own optimistic thread, so never overwrite that.
                    if (tmp.hasChat && g_net.with[0] && !std::strcmp(tmp.chatWith, g_net.with)
                        && !g_net.sendPending && tmp.nth >= 0 && tmp.nth <= social::kMaxThread) {
                        size_t bytes = 0;
                        for (int i = 0; i < tmp.nth; i++)
                            bytes += std::strlen(tmp.thread[i].text) + 1;
                        if (bytes <= kThreadAllowance) {
                            std::memcpy(g_net.thread, tmp.thread, sizeof g_net.thread);
                            g_net.nth = tmp.nth;
                            g_net.haveThread = true;
                            g_panel.dirty = true;
                        }
                    }
                    const int oldUnread = g_state.unreadTotal;
                    g_state = tmp;
                    g_net.have = true;
                    ++g_net.ver;
                    g_net.okAt = now;
                    g_net.fails = 0;
                    g_net.okOnce = 1;
                    g_net.heldAtParse = net::notice::HeldFriendMessages();
                    if (g_state.unreadTotal > oldUnread)
                        g_net.nextPoll = 0;   // a new message also wants its notice line now
                    if (g_state.nf != g_net.lastNf || g_state.nm != g_net.lastNm
                        || g_state.ni != g_net.lastNi || g_state.npi != g_net.lastNpi) {
                        g_net.lastNf = g_state.nf;
                        g_net.lastNm = g_state.nm;
                        g_net.lastNi = g_state.ni;
                        g_net.lastNpi = g_state.npi;
                        TO1_LOG("friendsui: state: %d friends, %d requests in, %d out, %d party invites, party of %d%s\n",
                            g_state.nf, g_state.ni, g_state.no, g_state.npi, g_state.nm,
                            g_state.meLeader ? " (leader)" : "");
                    }
                    ToastNewRequests(&g_state, panelUp);
                    g_panel.dirty = true;
                } else {
                    g_net.actInflight = false;
                    g_net.sendInflight = false;
                    g_net.nextPoll = now + 10000;
                }
            } else if (have == 2 || have == 3) {
                g_net.fails++;
                if (g_net.actInflight) {
                    Msg(Tr("NO ANSWER FROM THE SERVER", "SERWER NIE ODPOWIADA"), false);
                    if (!panelUp && ToastCardEnabled())
                        FtPush(kToastBad, "", "", Tr("NO ANSWER FROM THE SERVER", "SERWER NIE ODPOWIADA"),
                            5.5f, 0);
                    g_net.actInflight = false;
                }
                if (g_net.sendInflight) {
                    Msg(Tr("MESSAGE NOT SENT - NO ANSWER FROM THE SERVER",
                        "NIE WYSŁANO - SERWER NIE ODPOWIADA"), false);
                    g_net.sendInflight = false;
                }
                g_net.nextPoll = now + (g_net.fails < 3 ? 6000 : 20000);
                // No "older server - stop asking" latch: a daemon restart made the
                // friends panel dead for the whole session. Back off, then try again.
                if (g_net.fails == 3)
                    TO1_LOG("friendsui: the server did not answer op 0xD8 3 times - asking every 20 s\n");
                g_panel.dirty = true;
            }
            if (g_busy.load()) return;
            if (g_net.actPending) {
                if (Start(g_net.actSub, g_net.actArg)) {
                    g_net.actPending = false;
                    g_net.actInflight = true;
                }
                return;
            }
            if (g_net.sendPending) {
                if (Start(kSubMsg, g_net.sendArg)) {
                    g_net.sendPending = false;
                    g_net.sendInflight = true;
                }
                return;
            }
            const bool threadUp = panelUp && g_net.with[0]
                && (g_panel.col == 2 || !g_state.hasParty);
            if (threadUp && g_net.fetch && now - g_net.selMs >= 200) {
                if (Start(kSubChat, g_net.with)) {
                    g_net.fetch = false;
                    g_net.nextPoll = now + 3000;
                }
                return;
            }
            if (!(menuOk || panelUp) || now < g_net.nextPoll) return;
            if (Start(threadUp ? kSubChat : 1, threadUp ? g_net.with : ""))
                g_net.nextPoll = now + (panelUp ? 3000 : g_state.hasParty ? 2500 : 15000);
        }

} // namespace net::friends13::detail
