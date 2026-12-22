#pragma once

// Shared between the chat TUs. The public surface is chat.hpp.

#include "net/chat/chat-core.hpp"

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>

#include "engine/input/menu-input.hpp"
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
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <windows.h>

namespace net::chat::detail {

    inline constexpr std::size_t kArgCap   = core::kLineBytes + 4;
    inline constexpr std::size_t kReplyCap = 24000;

    // One daemon request.
    struct Job {
        std::uint8_t req[64 + 3 + kArgCap]{};
        int          n = 0;
        std::uint8_t sub = 0;
    };

    // The daemon worker's state (one request at a time).
    inline std::atomic<int> g_busy{ 0 }, g_have{ 0 }, g_replyLen{ 0 };
    inline Job              g_job;
    inline char             g_reply[kReplyCap + 16]{};

    // The worker thread (chat-worker.cpp).
    DWORD WINAPI Worker(LPVOID);
    // Is the request ready? (the worker's answer)
    inline bool HaveReply() { return g_have.load(std::memory_order_acquire) == 1; }


    // ---- shared state between chat.cpp (the system) and chat-ui.cpp (the panels) ----
    inline constexpr int         kChannels = 4;       // MATCH / TEAM / PARTY / LOBBY
    inline constexpr int         kKeep     = 40;      // ext CH_KEEP
    inline constexpr int         kTabCount = 3;       // HUD / ESC tabs (LOBBY is menu-only)
    inline constexpr float       kTabGap   = 1.5f;
    inline constexpr int         kRows     = 8;
    inline constexpr std::size_t kRowBytes = core::kLineBytes + 96;

    inline const char* const kTabEn[kChannels] = { "MATCH", "TEAM", "PARTY", "LOBBY" };
    inline const char* const kTabPl[kChannels] = { "MECZ", "DRU\xC5\xBBYNA", "GRUPA", "LOBBY" };
    inline const char* const kCol[kChannels]   = { "#D7D7D7", "#48A8D8", "#D9D86A", "#8FB0C8" };

    // ---- line stores ----
    struct Line {
        char     who[48]{};
        char     text[core::kLineBytes]{};
        const char* col = "#E6E6E6";
        std::uint64_t ms = 0;
        int      team = 0;   // the tab a line shown on MATCH too came from (kTeam / kParty), 0 = its own
    };

    struct Store {
        std::array<Line, kKeep> lines[kChannels]{};
        int    n[kChannels]{};
        int    tab = core::Channel::kMatch;
        int    dot[kChannels]{};
        std::uint64_t lastMs[kChannels]{};
        unsigned gen = 0;
    };
    inline Store g_store;

    // ---- the one editor ----
    struct Editor {
        bool     on = false;
        char     buf[core::kLineBytes]{};
        int      len = 0, caret = 0, nch = 0, scroll = 0;
        std::uint64_t t0 = 0, edit = 0;
    };

    inline Editor g_ed;
    inline int    g_where = 0;      // 1 HUD, 2 ESC menu, 3 FIND MATCH / MP menu

    // Rows the open box is scrolled back (0 = the newest at the bottom); only while
    // typing, every box starts at the newest (5c1f540 g_ch_scroll). The top is
    // clamped by the row builder (TabRowsOff). Scrolled-back keys Up / Down a row,
    // Page Up / Down a box (CED_*), plus the mouse wheel and d-pad through
    // engine::menu_input (WheelNotches / PadButtons: one notch a row, bumpers a box).
    inline int    g_scroll = 0;
    inline bool   g_menuUp = false;
    inline int    g_menuTab = core::Channel::kParty;

    using Row = char[kRowBytes];

    // ---- the system (chat.cpp) ----
    bool Pl();
    float Width(const char* s, float pt);
    float WidthN(const char* s, std::size_t n, float pt);
    const char* TabName(int c);
    int  LineRows(const Line& l, float maxw, float pt, Row* out);
    int  TabRowsOff(int tab, float maxw, float pt, Row* rows, int nrows, int off);
    void TabsText(char out[kTabCount][96]);
    float TabsPack(char names[kTabCount][96], float right, float pt, float* x, float* w);
    void EditorView(char* out, std::size_t cap, std::uint64_t now, float maxw, float pt);
    void StartEditor(int where, std::uint64_t now);
    void StopEditor(const char* why);
    bool HandleEditor(std::uint64_t now);
    int  MuteLeft();
    void MuteNote(int tab);
    bool InParty();
    bool InLobby();

    // ---- the panels (chat-ui.cpp) ----
    void HudTick(std::uint64_t now, bool show);
    void PauseTick(std::uint64_t now, bool onPause);
    void MenuTicks(std::uint64_t now, bool inMatch);
    void ClearCaches();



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
    inline const char* const kAdminCol = "#B070E0";





    // ext nr_cwf * pt * 1.06, with the native estimator's fixed 30pt/1.08 gain removed.


    // Bounded form for the wrapping loops (TextWidth stops only at the NUL).



    // ---- line stores ----------------------------------------------------------------
    // Admin lines (5c1f540 CH_S_ACHAT): last admin line id seen; the server is too
    // old for admin lines (no more polls this match); next admin poll.
    inline int      g_adminLast = 0;
    inline bool     g_adminOff  = false;
    inline uint64_t g_adminNext = 0;



    // A system note (no name) that repeats the newest row of its tab refreshes that
    // row instead of stacking a copy (5c1f540 ch_note; e.g. a burst of refused
    // lines saying the same thing, "NOT SENT - THE LOBBY IS OVER").


    // The `(TEAM CHAT)` / `(CZAT DRUŻYNY)` / `(PARTY)` / `(GRUPA)` tag a MATCH copy
    // of a team / party line carries (5c1f540 ch_team_tag).


    // A TEAM line - ours or a teammate's - goes to TEAM and to MATCH (on MATCH the
    // name carries the tag in the TEAM tab's colour). The enemy never gets it.


    // A party line goes to PARTY and, when it has a name, to MATCH with the tag;
    // the server's notes (no name) stay on PARTY.





    // ---- rows (a long line wraps into several rows, bottom aligned) -------------------


    // The tab's newest rows, bottom aligned: rows[nrows - 1] = the newest line's
    // last row; rows above the oldest shown one are "". `off` scrolls back from
    // the newest row; returns `off` clamped to what the tab holds (the oldest row
    // reaches the top, never past it). (5c1f540 ch_tab_rows_off.)




    // Right-packed tab names; returns the left edge of the leftmost one.


    // ---- the one editor --------------------------------------------------------------
    enum class EditResult { None, Send, Cancel, Tab, Up, Down, PgUp, PgDn };   // CED_* + 5c1f540 CED_UP/DOWN/PGUP/PGDN










    // ---- server RPC (chat-sized 0xD8 argument, one request at a time) ------------------


    struct Queued {
        uint8_t sub = 0;
        char    arg[kArgCap]{};
    };
    inline std::array<Queued, kQueueCap> g_queue;
    inline int g_queueN = 0;


    inline int  g_partyLast = -1, g_lobbyLast = -1, g_lobbyKey = 0;
    inline uint64_t g_pollAt = 0, g_lobbyPollAt = 0;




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
    inline int g_mute = 0;         // 0 = not muted, -1 = for good, else seconds left at g_muteMs
    inline uint64_t g_muteMs = 0, g_mutePollAt = 0;
    inline char g_muteWhy[256]{};
    inline bool g_muteShown = false;  // this mute's YOU ARE MUTED line is already in the chat


    void MuteNote(int tab);        // defined below (needs Sfx)

    // A new mute puts YOU ARE MUTED - <time left>: <reason> into the chat by
    // itself, once, as soon as the answer carrying the reason is in; a mute first
    // seen on another reply asks S_MUTE at once instead of at the next poll.



    // ---- admin lines of this match (5c1f540 CH_S_ACHAT / social.py S_ACHAT 22) ----
    // Lines an admin typed into our match: MATCH only, name in ADMIN PURPLE
    // (forced - no role lookup; the name is "Server" or an admin's). The first
    // poll of a match skips lines older than 30 s (typed before we joined).





    // ---- peer send / receive -----------------------------------------------------------
    inline uint16_t g_seq = 0;
    inline core::Resender g_resend;



    inline core::Receiver g_receiver;

    EditResult EditTick(uint64_t now);
    bool Request(uint8_t sub, const char* arg);
    const char* NameColor(const char* who, bool own, const char* base);
    const char* TeamTag(int src);
    const char* Tr(const char* en, const char* pl);
    int NextCh(const Editor& e, int i);
    int PrevCh(const Editor& e, int i);
    uint64_t Now();
    void AddLine(int channel, const char* who, const char* col, const char* text, uint64_t now);
    void AddLineX(int channel, const char* who, const char* col, const char* text,
                      uint64_t now, int team);
    void AddParty(const char* who, const char* col, const char* text, uint64_t now);
    void AddTeam(const char* who, const char* col, const char* text, uint64_t now);
    void AdminLines(const core::PartyReply& d, uint64_t now);
    void ClearMatchLines();
    void Cut(Editor& e, int from, int to);
    void LobbyLines(const core::PartyReply& d, uint64_t now);
    void MuteSet(int m, const char* why);
    void NetTick(uint64_t now, bool inMatch);
    void Note(int channel, const char* text);
    void OwnName(char* out, size_t cap);
    void PartyLines(const core::PartyReply& d, uint64_t now);
    void Paste(Editor& e);
    void Put(Editor& e, uint32_t cp);
    void Queue(uint8_t sub, const char* arg);
    void QueueLog(int channel, const char* text);
    void ScrollBy(int d);
    void Send(int tab, const char* text, uint64_t now);
    void SendPeer(int channel, const char* text, uint64_t now);
    void Sfx(const char* name);
    void SwitchTab(int dir);
    void TabRows(int tab, float maxw, float pt, Row* rows, int nrows);

} // namespace net::chat::detail
