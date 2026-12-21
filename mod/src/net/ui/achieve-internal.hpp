#pragma once

// The achieve seam (manual cut).

// Native port of tools/ext/achieve.c + achieve_ui.c (build 191). Ported with
// the ext's exact wire bytes, counters, table format and card timings; the
// pure decision / parse / state code lives in achieve-core.hpp so it is
// testable without Windows. Camera-less, PCM-less and widget-less builds keep
// the state machine running but make every visual / sound seam inert.

#include "net/protocol/net-daemon-protocol.hpp"
#include "achieve.hpp"

#include "customize.hpp"

#include <winsock2.h>
#include <windows.h>

#include "boot.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/config/locale.hpp"
#include "engine/input/menu-input.hpp"
#include "log.hpp"             // TO1_LOG must precede engine/script.hpp
#include "engine/script/script.hpp"   // AUDIO::PLAY_SOUND / MENU2
#include "engine/script/ui/widget.hpp"
#include "engine/core/config/window.hpp"
#include "net/base/net-account.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/online/daemon/daemon-rpc.hpp"
#include "net/online/daemon/clan-state.hpp"
#include "net/social/mission.hpp"
#include "net/protocol/net-protocol.hpp"

#include <algorithm>
#include <ctime>
#include <cstdio>
#include <cstring>

namespace net::ui::achieve {
    namespace detail {

    namespace {


        using namespace core;

        constexpr size_t kTokenLen = 64;
        constexpr int    kReplyCap = 65536;
        constexpr int    kConnMs   = 2500;
        constexpr int    kIoMs     = 3500;
        constexpr int    kReplyMs  = 4000;

        // nrui.c / nr_style.py: only the pieces the ACHIEVEMENTS page writes.
        constexpr float kSectionPt  = 36.0f;
        constexpr float kCountPt    = 33.0f;
        constexpr float kHeadPt     = 54.0f;
        constexpr float kTabPt      = 36.0f;
        constexpr float kTabY       = 270.0f;
        constexpr float kChipPt     = 30.0f;
        constexpr float kBgPt       = 42.0f;
        constexpr float kPromptPt   = 36.0f;
        constexpr float kPromptKeyPt = 24.0f;
        constexpr float kPanelW0    = 100.0f;
        constexpr float kPromptW0   = 400.0f;

        constexpr int kMeTab = 5;  // nr_clan_tab_of_page("clanach")
        static const char* const kClanTabs[6] = {
            "OVERVIEW", "SURVIVORS", "RAIDS", "JOURNAL", "MISSIONS", "ACHIEVEMENTS"
        };

        struct PromptItem {
            const char* key;
            const char* label;
            bool on;
        };

        struct Runtime {
            Table     table;
            int       cnt[kLabN]{};

            ReportPacket rep{};
            int       repLen = 0;
            uint32_t  seq = 0;
            int       repTries = 0;
            uint64_t  repAt = 0;
            bool      repPend = false;
            bool      endLatched = false;

            uint64_t  tableAt = 0;

            uint8_t   liveTries[kLiveN]{};
            uint64_t  liveAt[kLiveN]{};
            uint16_t  liveBase[kLabN]{};
            uint64_t  liveNext = 0;

            UiState   ui;
            CardState card;
            uint32_t  seenT = kSeenUnread;
            bool      seenLoaded = false;

            // ext g_ach_new: the daemon's new unlocks since the match began.
            Toast     matchNew[kToastQ];
            int       matchNewN = 0;
            bool      matchNewArmed = false;

            // t2r-ach-ui-seen.txt is the UI NEW-dot baseline: read on each
            // page open, written on leave. It is data, not an opt-in toggle.
            uint32_t  uiSeenT = 0;
            bool      uiEntered = false;
            uint64_t  f0 = 0;
            uint64_t  uiKey = 0;
            int       hoverSig = -1;
            bool      lastPad = false;
            float     pbX0[3]{}, pbX1[3]{};
            int       pbN = 0;

            uint64_t  cardLast = 0;
            bool      built = false;
            bool      hUp = true, hDown = true, hLeft = true, hRight = true;
            bool      hPrev = true, hNext = true, hSel = true, hBack = true;
            bool      hEsc = true, hF = true, hQ = true, hE = true;
            uint64_t  tUp = 0, tDown = 0, tLeft = 0, tRight = 0;
        } g;


    } // namespace

    // ---- the cross-TU functions ------------------------------------------------
    bool ApplyTable(const char* text);
    void ArmReport(uint64_t now);
    void DrawCard(uint64_t now);
    void PageTick(uint64_t now);
    bool AskTable(uint64_t now);
    void TickLive(uint64_t now);
    void TickReport(uint64_t now);

        inline constexpr const char* kCardPageNames[kCardPages] = {
            "main-menu", "find-match-menu", "clan13x", "clanach"
        };

    void LeavePage(const char* how, bool pop);

    void EnterPage();

    } // namespace detail
} // namespace net::ui::achieve
