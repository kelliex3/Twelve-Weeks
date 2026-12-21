// Native port of tools/ext/chat.c (builds 199..201): the in-game MATCH / TEAM / PARTY /
// LOBBY line stores, their editor and the HUD / ESC / FIND MATCH panels.
//
// The ext-module seams this deliberately does NOT duplicate:
//   - no WH_KEYBOARD_LL / raw-input thunk of its own: text_input.cpp owns the one
//     source and typing gate, and installs its native pair only without t2r-ext;
//   - no settext hook of its own: every widget write goes through engine::widget,
//     and net::ui::settext_hook owns the native menu / HUD twins when ext absent;
//   - no second AFK / pad path, no ext toggle gate (only the ext's t2r-no-chat.txt
//     opt-out is read, through engine::flag);
//   - no tools/ext ktdedupe.h (ktd_drop, the WH_KEYBOARD_LL + raw-input producer
//     dedupe, gearup13.c kt_push, 5c1f540): engine::text_input owns one merged key
//     queue and eats a hooked key from raw input itself; the per-peer SEQ dedupe
//     (g_ch_seen) is core::Receiver::MarkSeen, reset per match; nothing is faked.
//     There is no mouse-wheel / d-pad scroll seam for the chat panel either, so
//     scrolled-back (5c1f540 CED_UP/DOWN/PGUP/PGDN + wheel + d-pad) ports the
//     keyboard keys only; S_MUTE server mute needs a daemon that answers op 20 and
//     sbteam / rankbadge row tinting stays net::rank_badge (honest gaps);
//     REPORT PLAYER stand-down is net::report::Active (5c1f540 !g_rp_up);
//   - no winmm / net-smooth / send-gate / root-vec4 patch;
//   - no engine state write: the native death screen and escscore keep their authority.
//
// Wire facts stay in net-protocol.hpp (MSG_CHAT 0xC7 and the 0xD8 chat sub-ops). The
// packet / filter / JSON core is chat-core.hpp with its own standalone test.

#include "chat.hpp"
#include "chat-internal.hpp"
#include "net/match/flow/match.hpp"
#include "chat-core.hpp"

#include "log.hpp"          // TO1_LOG / AUDIO::PLAY_SOUND must see it before engine/script.hpp
#include "net-protocol.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/config/locale.hpp"
#include "engine/script/script.hpp"
#include "engine/input/text-input.hpp"
#include "engine/script/ui/widget.hpp"
#include "engine/core/config/window.hpp"
#include "net/online/daemon/daemon-rpc.hpp"
#include "net-account.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "net/online/daemon/requeue.hpp"
#include "net/online/daemon/report/report.hpp"
#include "net/online/daemon/clan-state.hpp"
#include "net/ui/net-gui2/net-gui2.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/audio/vox/voice.hpp"
#include "net/social/friends/friends-state.hpp"
#include "net/social/friends/friends13.hpp"
#include "net/social/ui/rank-badge.hpp"

#include <windows.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <cstring>

namespace net::chat {
    using namespace detail;

    namespace detail {

        using core::Channel;
        using core::kLineBytes;

        constexpr uint64_t kPollMs   = 2000;
        constexpr float  kFitField   = 0.98f;
        constexpr size_t kQueueCap   = 6;
        constexpr uint64_t kMutePollMs = 60000;   // S_MUTE "am I muted" once a minute

        // Admin lines typed from the admin site into this match: ADMIN PURPLE, forced
        // (no role lookup; the name is "Server" or an admin's, a rank could recolour
        // it). Taken colours: OG #f2c14e, admin role #2ecc71, dev #206694, lead dev
        // #ff537d, team #48A8D8, enemy #E04848, own / party #D9D86A, lobby #8FB0C8,
        // default #E6E6E6 - nothing else uses purple. (Twelve-Weeks-Main 5c1f540 CH_ADMIN_COL.)
        const char* const kAdminCol = "#B070E0";


        uint64_t Now() { return ::engine::frame::Ms(); }
        bool Pl() { return engine::locale::IsPolish(); }
        const char* Tr(const char* en, const char* pl) { return engine::locale::Tr(en, pl); }
        void Sfx(const char* name) { AUDIO::PLAY_SOUND(SID(name)); (void)name; }

        // ext nr_cwf * pt * 1.06, with the native estimator's fixed 30pt/1.08 gain removed.
        float Width(const char* s, float pt) { return engine::widget::TextWidth(s, pt / 32.4f); }

        // Bounded form for the wrapping loops (TextWidth stops only at the NUL).
        float WidthN(const char* s, size_t n, float pt)
        {
            char tmp[kRowBytes];
            const size_t k = std::min(n, sizeof(tmp) - 1);
            std::memcpy(tmp, s, k);
            tmp[k] = 0;
            return Width(tmp, pt);
        }

        const char* TabName(int c) { return Pl() ? kTabPl[c] : kTabEn[c]; }

        // ---- line stores ----------------------------------------------------------------
        // Admin lines (5c1f540 CH_S_ACHAT): last admin line id seen; the server is too
        // old for admin lines (no more polls this match); next admin poll.
        int      g_adminLast = 0;
        bool     g_adminOff  = false;
        uint64_t g_adminNext = 0;

        void AddLineX(int channel, const char* who, const char* col, const char* text,
                      uint64_t now, int team)
        {
            if (channel < 0 || channel >= kChannels || !text || !text[0]) return;
            if (g_store.n[channel] >= kKeep) {
                std::memmove(&g_store.lines[channel][0], &g_store.lines[channel][1],
                    sizeof(Line) * static_cast<size_t>(kKeep - 1));
                g_store.n[channel] = kKeep - 1;
            }
            Line& l = g_store.lines[channel][g_store.n[channel]++];
            std::snprintf(l.who, sizeof l.who, "%s", who ? who : "");
            std::snprintf(l.text, sizeof l.text, "%s", text);
            core::Censor(l.who);
            core::Censor(l.text);
            l.col = col ? col : "#E6E6E6";
            l.ms = g_store.lastMs[channel] = now;
            l.team = team;
            // no dot for a MATCH copy of a TEAM / PARTY line while its own tab is picked
            if (channel != g_store.tab && !(team && g_store.tab == team)) g_store.dot[channel] = 1;
            g_store.gen++;
        }

        void AddLine(int channel, const char* who, const char* col, const char* text, uint64_t now)
        {
            AddLineX(channel, who, col, text, now, 0);
        }

        // A system note (no name) that repeats the newest row of its tab refreshes that
        // row instead of stacking a copy (5c1f540 ch_note; e.g. a burst of refused
        // lines saying the same thing, "NOT SENT - THE LOBBY IS OVER").
        void Note(int channel, const char* text)
        {
            const uint64_t now = Now();
            if (channel >= 0 && channel < kChannels && text && g_store.n[channel] > 0) {
                Line& l = g_store.lines[channel][g_store.n[channel] - 1];
                if (!l.who[0] && !std::strcmp(l.text, text)) {
                    l.ms = g_store.lastMs[channel] = now;
                    g_store.gen++;
                    return;
                }
            }
            AddLine(channel, "", nullptr, text ? text : "", now);
        }

        // The `(TEAM CHAT)` / `(CZAT DRUŻYNY)` / `(PARTY)` / `(GRUPA)` tag a MATCH copy
        // of a team / party line carries (5c1f540 ch_team_tag).
        const char* TeamTag(int src)
        {
            if (src == Channel::kParty) return Pl() ? "(GRUPA)" : "(PARTY)";
            return Pl() ? "(CZAT DRUŻYNY)" : "(TEAM CHAT)";
        }

        // A TEAM line - ours or a teammate's - goes to TEAM and to MATCH (on MATCH the
        // name carries the tag in the TEAM tab's colour). The enemy never gets it.
        void AddTeam(const char* who, const char* col, const char* text, uint64_t now)
        {
            AddLine(Channel::kTeam, who, col, text, now);
            AddLineX(Channel::kMatch, who, col, text, now, Channel::kTeam);
        }

        // A party line goes to PARTY and, when it has a name, to MATCH with the tag;
        // the server's notes (no name) stay on PARTY.
        void AddParty(const char* who, const char* col, const char* text, uint64_t now)
        {
            AddLine(Channel::kParty, who, col, text, now);
            if (who && who[0]) AddLineX(Channel::kMatch, who, col, text, now, Channel::kParty);
        }

        void ClearMatchLines()
        {
            g_store.n[Channel::kMatch] = g_store.n[Channel::kTeam] = 0;
            g_store.dot[Channel::kMatch] = g_store.dot[Channel::kTeam] = 0;
            g_store.lastMs[Channel::kMatch] = g_store.lastMs[Channel::kTeam] = 0;
            g_store.gen++;
            // the admin lines are per match: a new match asks from the start
            // (5c1f540 ch_clear_match resets g_ch_alast / g_ch_aoff / g_ch_anext)
            g_adminLast = 0;
            g_adminOff = false;
            g_adminNext = 0;
        }

        const char* NameColor(const char* who, bool own, const char* base)
        {
            // ext chat.c (build 201): our own role comes from the 0xE1 clan state,
            // everyone else's from the 0xBF rank table. Role 0 is the plain colour;
            // any other role tints every chat line, on both sides of the wire.
            const int role = own ? net::clan::OwnRole()
                                 : (who && who[0]) ? net::rank_badge::RoleOf(who) : 0;
            const char* hex = net::social::RankRoleHex(role);
            return hex ? hex : base;
        }

        void OwnName(char* out, size_t cap)
        {
            const char* src = nullptr;
            if (const NetPlayer* me = NetPlayers::Local()) src = me->name;
            if (!src || !*src) src = net::account::Name();
            if (!src || !*src) src = Pl() ? "TY" : "YOU";
            core::Clean(src, std::strlen(src), out, cap, 24);
        }

        // ---- rows (a long line wraps into several rows, bottom aligned) -------------------

        int LineRows(const Line& l, float maxw, float pt, Row* out)
        {
            // 5c1f540 ch_line_rows: `pre` is `name: ` or `name TAG: `; a MATCH copy of
            // a TEAM / PARTY line draws `name<c name> tag<c CH_COL[team]>:</font>`.
            char pre[96] = "";
            if (l.who[0]) {
                if (l.team) std::snprintf(pre, sizeof pre, "%s %s: ", l.who, TeamTag(l.team));
                else        std::snprintf(pre, sizeof pre, "%s: ", l.who);
            }
            const char* t = l.text;
            const int n = static_cast<int>(std::strlen(t));
            int at = 0, nr = 0;
            while (at < n && nr < kRows) {
                const float room = maxw - (nr ? 0.0f : Width(pre, pt));
                int end = at, brk = -1;
                while (end < n) {
                    int nx = end + 1;
                    while (nx < n && (static_cast<unsigned char>(t[nx]) & 0xC0) == 0x80) nx++;
                    if (WidthN(t + at, static_cast<size_t>(nx - at), pt) > room) break;
                    if (t[end] == ' ') brk = end;
                    end = nx;
                }
                if (end < n) {
                    if (brk > at) end = brk;
                    else if (end == at) {
                        end++;
                        while (end < n && (static_cast<unsigned char>(t[end]) & 0xC0) == 0x80) end++;
                    }
                }
                if (!nr && l.who[0] && l.team)
                    std::snprintf(out[nr], kRowBytes,
                        "<font color=%c%s%c>%s</font> <font color=%c%s%c>%s:</font> %.*s",
                        34, l.col, 34, l.who, 34, kCol[l.team], 34, TeamTag(l.team),
                        end - at, t + at);
                else if (!nr && l.who[0])
                    std::snprintf(out[nr], kRowBytes,
                        "<font color=%c%s%c>%s:</font> %.*s", 34, l.col, 34, l.who,
                        end - at, t + at);
                else
                    std::snprintf(out[nr], kRowBytes, "%.*s", end - at, t + at);
                nr++;
                at = end;
                while (at < n && t[at] == ' ') at++;
            }
            if (!nr) {
                if (l.who[0] && l.team)
                    std::snprintf(out[0], kRowBytes,
                        "<font color=%c%s%c>%s</font> <font color=%c%s%c>%s:</font>",
                        34, l.col, 34, l.who, 34, kCol[l.team], 34, TeamTag(l.team));
                else if (l.who[0]) std::snprintf(out[0], kRowBytes,
                    "<font color=%c%s%c>%s:</font>", 34, l.col, 34, l.who);
                else out[0][0] = 0;
                nr = 1;
            }
            return nr;
        }

        // The tab's newest rows, bottom aligned: rows[nrows - 1] = the newest line's
        // last row; rows above the oldest shown one are "". `off` scrolls back from
        // the newest row; returns `off` clamped to what the tab holds (the oldest row
        // reaches the top, never past it). (5c1f540 ch_tab_rows_off.)
        int TabRowsOff(int tab, float maxw, float pt, Row* rows, int nrows, int off)
        {
            for (int k = 0; k < nrows; k++) rows[k][0] = 0;
            Row local[kRows];
            if (off > 0) {
                int total = 0;
                for (int idx = 0; idx < g_store.n[tab]; idx++)
                    total += LineRows(g_store.lines[tab][idx], maxw, pt, local);
                if (off > total - nrows) off = total - nrows;
            }
            if (off < 0) off = 0;
            int k = nrows, skip = off;
            for (int idx = g_store.n[tab] - 1; idx >= 0 && k > 0; idx--) {
                const int m = LineRows(g_store.lines[tab][idx], maxw, pt, local);
                for (int r = m - 1; r >= 0 && k > 0; r--) {
                    if (skip > 0) { skip--; continue; }
                    std::memcpy(rows[--k], local[r], kRowBytes);
                }
            }
            return off;
        }

        void TabRows(int tab, float maxw, float pt, Row* rows, int nrows)
        {
            TabRowsOff(tab, maxw, pt, rows, nrows, 0);
        }

        void TabsText(char out[kTabCount][96])
        {
            for (int c = 0; c < kTabCount; c++) {
                const bool on = c == g_store.tab;
                std::snprintf(out[c], 96, "<font color=%c%s%c>%s%s</font>", 34,
                    on ? kCol[c] : "#6E7074", 34, TabName(c),
                    !on && g_store.dot[c] ? " *" : "");
            }
        }

        // Right-packed tab names; returns the left edge of the leftmost one.
        float TabsPack(char names[kTabCount][96], float right, float pt,
                       float* x, float* w)
        {
            for (int c = kTabCount - 1; c >= 0; c--) {
                x[c] = right;
                w[c] = Width(TabName(c), pt);
                right -= Width(names[c], pt) + (c ? kTabGap * pt : 0.0f);
            }
            return right;
        }

        // ---- the one editor --------------------------------------------------------------
        enum class EditResult { None, Send, Cancel, Tab, Up, Down, PgUp, PgDn };   // CED_* + 5c1f540 CED_UP/DOWN/PGUP/PGDN

        void ScrollBy(int d)
        {
            const int was = g_scroll;
            g_scroll += d;
            if (g_scroll < 0) g_scroll = 0;
            if (g_scroll != was) g_store.gen++;
        }

        int PrevCh(const Editor& e, int i)
        {
            if (i > 0) i--;
            while (i > 0 && (static_cast<unsigned char>(e.buf[i]) & 0xC0) == 0x80) i--;
            return i;
        }

        int NextCh(const Editor& e, int i)
        {
            if (i < e.len) i++;
            while (i < e.len && (static_cast<unsigned char>(e.buf[i]) & 0xC0) == 0x80) i++;
            return i;
        }

        void Cut(Editor& e, int from, int to)
        {
            from = std::max(from, 0);
            to = std::min(to, e.len);
            if (from >= to) return;
            std::memmove(e.buf + from, e.buf + to,
                static_cast<size_t>(e.len - to) + 1);
            e.len -= to - from;
            e.caret = from;
            e.nch = 0;
            for (int i = 0; i < e.len; i++)
                if ((static_cast<unsigned char>(e.buf[i]) & 0xC0) != 0x80) e.nch++;
            e.edit = Now();
        }

        void Put(Editor& e, uint32_t cp)
        {
            if (!core::Drawable(cp) || e.nch >= static_cast<int>(core::kMaxChars)) return;
            char u[4];
            size_t k = 0;
            if (!core::PutUtf8(u, sizeof u, &k, cp) || e.len + static_cast<int>(k) >= static_cast<int>(kLineBytes) - 1)
                return;
            std::memmove(e.buf + e.caret + k, e.buf + e.caret,
                static_cast<size_t>(e.len - e.caret) + 1);
            std::memcpy(e.buf + e.caret, u, k);
            e.len += static_cast<int>(k);
            e.caret += static_cast<int>(k);
            e.nch++;
            e.edit = Now();
        }

        void Paste(Editor& e)
        {
            char text[512];
            if (!engine::text_input::Paste(text, sizeof text)) return;
            const unsigned char* s = reinterpret_cast<const unsigned char*>(text);
            const size_t n = std::strlen(text);
            for (size_t i = 0; i < n;) {
                int l = 0;
                uint32_t cp = core::Utf8Next(s + i, n - i, &l);
                if (l <= 0) break;
                i += static_cast<size_t>(l);
                if (cp == '\n' || cp == '\r' || cp == '\t') cp = ' ';
                Put(e, cp);
            }
        }

        void StartEditor(int where, uint64_t now)
        {
            g_ed = Editor{};
            g_ed.on = true;
            g_ed.t0 = g_ed.edit = now;
            g_where = where;
            if (!engine::text_input::Begin(engine::text_input::Owner::Chat)) {
                // The FRIENDS line owns the shared gate: do not steal its keys.
                g_ed.on = false;
                g_where = 0;
                return;
            }
            engine::text_input::Key key;      // keys before the field opened are dropped
            while (engine::text_input::Next(key)) {}
            g_scroll = 0;                     // every box starts at the newest
            g_store.dot[g_store.tab] = 0;
            g_store.gen++;
            TO1_LOG("chat: typing (%s, tab %s)\n",
                where == 1 ? "HUD" : where == 2 ? "ESC menu" : "MP menu", TabName(g_store.tab));
        }

        void StopEditor(const char* why)
        {
            (void)why;
            if (!g_ed.on) return;
            g_ed.on = false;
            g_where = 0;
            g_scroll = 0;
            engine::text_input::End(engine::text_input::Owner::Chat);
            g_store.gen++;
            TO1_LOG("chat: typing closed (%s)\n", why);
        }

        void SwitchTab(int dir)
        {
            g_store.tab = (g_store.tab + kTabCount + dir) % kTabCount;
            g_store.dot[g_store.tab] = 0;
            g_scroll = 0;
            g_store.gen++;
            Sfx("sfx-cycle");
        }

        // ---- server RPC (chat-sized 0xD8 argument, one request at a time) ------------------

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

        struct Queued {
            uint8_t sub = 0;
            char    arg[kArgCap]{};
        };
        std::array<Queued, kQueueCap> g_queue;
        int g_queueN = 0;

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

        int  g_partyLast = -1, g_lobbyLast = -1, g_lobbyKey = 0;
        uint64_t g_pollAt = 0, g_lobbyPollAt = 0;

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

        // ---- server mute (5c1f540 CH_S_MUTE / social.py S_MUTE 20; admin site mutes,
        // social.py mutes.txt): every server chat reply can carry "mute" (0 / -1 = for
        // good / seconds left) + "why"; while muted Enter does not open the typing
        // line, a line typed before the mute came is not sent, and the picked tab gets
        // YOU ARE MUTED (+ time left and the reason). The server refuses a muted
        // player's party / lobby lines on its own. The native daemon seam is
        // `NetDaemonChatSub::kMute` (20); a daemon without S_MUTE never answers and
        // nothing changes. Voice bans ride the same answer: `net::voice::VbanSet(m, why)`
        // (our own ban; the server's voice-banned name list `vban`/`vbn` is not yet parsed
        // by chat-core - documented residual).
        // -------------------------------------------------------------------------
        int      g_mute = 0;           // 0 = not muted, -1 = for good, else seconds left at g_muteMs
        uint64_t g_muteMs = 0, g_mutePollAt = 0;
        char     g_muteWhy[256]{};
        bool     g_muteShown = false;  // this mute's YOU ARE MUTED line is already in the chat

        int MuteLeft()                 // 0 = may chat, -1 = muted for good, else seconds left
        {
            if (g_mute <= 0) return g_mute;
            const int64_t left = static_cast<int64_t>(g_mute)
                - static_cast<int64_t>((Now() - g_muteMs) / 1000);
            return left > 0 ? static_cast<int>(left) : 0;
        }

        void MuteNote(int tab);        // defined below (needs Sfx)

        // A new mute puts YOU ARE MUTED - <time left>: <reason> into the chat by
        // itself, once, as soon as the answer carrying the reason is in; a mute first
        // seen on another reply asks S_MUTE at once instead of at the next poll.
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

        // ---- admin lines of this match (5c1f540 CH_S_ACHAT / social.py S_ACHAT 22) ----
        // Lines an admin typed into our match: MATCH only, name in ADMIN PURPLE
        // (forced - no role lookup; the name is "Server" or an admin's). The first
        // poll of a match skips lines older than 30 s (typed before we joined).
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

        // ---- peer send / receive -----------------------------------------------------------
        uint16_t g_seq = 0;
        core::Resender g_resend;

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

        core::Receiver g_receiver;

        EditResult EditTick(uint64_t now)
        {
            if (!g_ed.on) return EditResult::None;
            EditResult result = EditResult::None;
            const bool ctrl = engine::text_input::Down(engine::window::kControl);
            engine::text_input::Key key;
            while (result == EditResult::None && engine::text_input::Next(key)) {
                switch (key.vk) {
                case engine::window::kReturn: result = EditResult::Send; break;
                case engine::window::kEscape: result = EditResult::Cancel; break;
                case engine::window::kTab:    result = EditResult::Tab; break;
                case engine::window::kUp:     result = EditResult::Up; break;     // scroll back a row
                case engine::window::kDown:   result = EditResult::Down; break;   // scroll forward a row
                case engine::window::kPrior:  result = EditResult::PgUp; break;   // scroll back a box
                case engine::window::kNext:   result = EditResult::PgDn; break;   // scroll forward a box
                case engine::window::kBack:
                    if (ctrl) {
                        int to = g_ed.caret;
                        while (to > 0 && g_ed.buf[to - 1] == ' ') to--;
                        while (to > 0 && g_ed.buf[to - 1] != ' ') to--;
                        Cut(g_ed, to, g_ed.caret);
                    } else Cut(g_ed, PrevCh(g_ed, g_ed.caret), g_ed.caret);
                    break;
                case engine::window::kDelete: Cut(g_ed, g_ed.caret, NextCh(g_ed, g_ed.caret)); break;
                case engine::window::kLeft:  g_ed.caret = PrevCh(g_ed, g_ed.caret); g_ed.edit = now; break;
                case engine::window::kRight: g_ed.caret = NextCh(g_ed, g_ed.caret); g_ed.edit = now; break;
                case engine::window::kHome:  g_ed.caret = 0; g_ed.edit = now; break;
                case engine::window::kEnd:   g_ed.caret = g_ed.len; g_ed.edit = now; break;
                default:
                    if (ctrl && key.vk == 'V') Paste(g_ed);
                    else if (!ctrl && key.ch >= 0x20) Put(g_ed, key.ch);
                    break;
                }
            }
            return result;
        }

        bool HandleEditor(uint64_t now)
        {
            const EditResult r = EditTick(now);
            if (r == EditResult::Send) {
                if (g_ed.len) Send(g_store.tab, g_ed.buf, now);
                StopEditor("Enter");
                return true;
            }
            if (r == EditResult::Cancel) {
                StopEditor("Esc");
                return true;
            }
            // scrolled-back (5c1f540): Up / Down a row, Page Up / Down a box
            if (r == EditResult::Up) ScrollBy(1);
            else if (r == EditResult::Down) ScrollBy(-1);
            else if (r == EditResult::PgUp) ScrollBy(4);
            else if (r == EditResult::PgDn) ScrollBy(-4);
            if (r == EditResult::Tab) {
                if (g_where != 3) SwitchTab(engine::text_input::Down(engine::window::kShift) ? -1 : 1);
                else if (InParty() && InLobby()) {
                    g_store.tab = g_store.tab == Channel::kLobby ? Channel::kParty : Channel::kLobby;
                    g_store.dot[g_store.tab] = 0;
                    g_scroll = 0;
                    g_store.gen++;
                    Sfx("sfx-cycle");
                }
            }
            if (g_ed.on) g_store.gen++;   // caret blink
            return g_ed.on;
        }

        void EditorView(char* out, size_t cap, uint64_t now, float maxw, float pt)
        {
            maxw *= kFitField;
            const float cw = Width("|", pt);
            if (g_ed.scroll > g_ed.caret) g_ed.scroll = g_ed.caret;
            if (g_ed.scroll > g_ed.len) g_ed.scroll = g_ed.len;
            while (g_ed.scroll < g_ed.caret
                && WidthN(g_ed.buf + g_ed.scroll, static_cast<size_t>(g_ed.caret - g_ed.scroll), pt) + cw > maxw)
                g_ed.scroll = NextCh(g_ed, g_ed.scroll);
            while (g_ed.scroll > 0) {
                const int p = PrevCh(g_ed, g_ed.scroll);
                if (WidthN(g_ed.buf + p, static_cast<size_t>(g_ed.len - p), pt) + cw > maxw) break;
                g_ed.scroll = p;
            }
            int end = g_ed.caret;
            while (end < g_ed.len) {
                const int nx = NextCh(g_ed, end);
                if (WidthN(g_ed.buf + g_ed.scroll, static_cast<size_t>(nx - g_ed.scroll), pt) + cw > maxw) break;
                end = nx;
            }
            const bool caret = now - g_ed.edit < 450 || ((now - g_ed.edit) / 530) % 2 == 0;
            std::snprintf(out, cap, "%.*s%s%.*s", g_ed.caret - g_ed.scroll,
                g_ed.buf + g_ed.scroll, caret ? "|" : "<font color=\"#262626\">|</font>",
                end - g_ed.caret, g_ed.buf + g_ed.caret);
        }

    } // namespace detail

    // ---- public API -----------------------------------------------------------------------
    void Tick(uint64_t now)
    {
        const bool inMatch = net::match::liveness::Live();
        static bool wasIn = false;
        if (inMatch != wasIn) {
            wasIn = inMatch;
            if (inMatch) {
                ClearMatchLines();        // (also resets the admin-line state per match)
                g_receiver.Reset();       // per-peer seq / fragment dedupe (ktdedupe-style; `g_ch_seen` memset)
                g_mutePollAt = 0;         // am I muted: at once on a new match (5c1f540)
            } else {
                if (g_where == 3) StopEditor("match over");
            }
        }

        g_resend.Tick(now, [](const core::WirePacket& p) {
            if (net::match::liveness::Live())
                net::session::SendEventRaw(static_cast<uint8_t>(NetEventType::NEVT_CHAT_C7),
                    p.data, p.size);
        });
        NetTick(now, inMatch);

        const bool enabled = engine::flag::Absent("t2r-no-chat.txt");
        if (!enabled || !inMatch) {
            if (g_where != 3) StopEditor("chat off / not in a match");
            HudTick(now, false);
            MenuTicks(now, inMatch);   // the menu panel also arms / drops Enter
            return;
        }
        if (g_where == 3) StopEditor("match started");
        g_menuUp = false;
        if (g_store.tab >= kTabCount) g_store.tab = 0;

        const uint64_t top = engine::widget::TopPage();
        const bool onPause = top == engine::widget::PageId("pause-menu");
        // The box stays above the death / end screens; it never hides or edits them.
        const bool hud = !net::gui2::MenuUp()
            || (net::match::liveness::MatchEndHold() && !onPause
                && !net::friends13::PanelOpen());
        const bool foc = engine::window::Focused();

        const bool enter = engine::text_input::TakeEdge(engine::window::kReturn);
        if (g_ed.on) {
            if (!foc) StopEditor("game lost focus");
            else if ((g_where == 1 && !hud) || (g_where == 2 && !onPause)) StopEditor("page changed");
            else HandleEditor(now);
        // (not under REPORT PLAYER - its keys are the box's; 5c1f540 !g_rp_up;
        // native seam net::report::Active)
        } else if (enter && (hud || onPause) && !net::report::Active()) {
            // muted: YOU ARE MUTED in the box, the typing line never opens (5c1f540)
            if (MuteLeft()) MuteNote(g_store.tab);
            else StartEditor(hud ? 1 : 2, now);
        }
        if (onPause && !g_ed.on && foc && !net::report::Active()) {   // (not under REPORT PLAYER; 5c1f540 !g_rp_up)
            const bool p = engine::text_input::TakeEdge('P');
            if (p && !engine::text_input::Down('E') && net::friends13::Enabled()) {
                Sfx("sfx-select");
                net::friends13::OpenFromPause();
            }
        }
        HudTick(now, hud);
        PauseTick(now, onPause);
    }

    void NotePeer(uint8_t slot, const uint8_t* data, uint8_t size)
    {
        if (!engine::flag::Absent("t2r-no-chat.txt")) return;
        core::Reassembled line;
        if (!g_receiver.Accept(slot, data, size, line)) return;
        const bool mate = NetPlayers::SlotIsFriendly(slot);
        if (line.channel == Channel::kTeam && !mate) {
            TO1_LOG("chat: TEAM line from enemy slot %u dropped\n", static_cast<unsigned>(slot));
            return;
        }
        const NetPlayer& p = NetPlayers::BySlot(slot);
        char name[40];
        core::Clean(p.name[0] ? p.name : "PLAYER", std::strlen(p.name[0] ? p.name : "PLAYER"),
            name, sizeof name, 24);
        // (a teammate's TEAM line: TEAM + MATCH; 5c1f540 ch_add_team)
        if (line.channel == Channel::kTeam)
            AddTeam(name, NameColor(name, false, "#48A8D8"), line.text, Now());
        else
            AddLine(line.channel, name, NameColor(name, false, mate ? "#48A8D8" : "#E04848"),
                line.text, Now());
        TO1_LOG("chat: %s line from slot %u (%s)\n", kTabEn[line.channel],
            static_cast<unsigned>(slot), name);
    }

    bool PauseOwns()
    {
        // Ext ch_pause_owns(): chat_on() && ui_w("anim-group.pzChat"). A missing
        // panel (older GUI pak) means the CLAN NEWS rows keep their slot.
        return engine::flag::Absent("t2r-no-chat.txt")
            && engine::widget::Page("anim-group.pzChat") != 0;
    }

    void Reset()
    {
        g_store = Store{};
        g_ed = Editor{};
        g_where = 0;
        engine::text_input::End(engine::text_input::Owner::Chat);
        g_receiver.Reset();
        g_resend.Reset();
        g_seq = 0;
        g_partyLast = -1;
        g_lobbyLast = -1;
        g_lobbyKey = 0;   // no lobby yet (5c1f540 g_ch_lobby_lk = 0)
        g_pollAt = g_lobbyPollAt = 0;
        g_busy.store(0);
        g_have.store(0);
        g_replyLen.store(0);
        g_job = Job{};
        g_reply[0] = 0;
        g_queue.fill(Queued{});
        g_queueN = 0;
        g_menuUp = false;
        g_menuTab = Channel::kParty;
        g_scroll = 0;
        g_adminLast = 0;
        g_adminOff = false;
        g_adminNext = 0;
        g_mute = 0;
        g_muteMs = g_mutePollAt = 0;
        g_muteWhy[0] = 0;
        g_muteShown = false;
        ClearCaches();
    }

    const char* NameColorOf(const char* who, bool own, const char* base)
    {
        return NameColor(who, own, base ? base : "");
    }

} // namespace net::chat
