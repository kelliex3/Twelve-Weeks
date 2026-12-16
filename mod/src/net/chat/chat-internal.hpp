#pragma once

// Shared between the chat TUs. The public surface is chat.hpp.

#include "net/chat/chat-core.hpp"

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>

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
    // Page Up / Down a box (CED_*). The ext's mouse-wheel / d-pad scrolling has no
    // native seam here (no wheel_notches / pad_state in engine::window / engine::pad
    // for this panel) - keyboard only; honest gap, not faked.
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

} // namespace net::chat::detail
