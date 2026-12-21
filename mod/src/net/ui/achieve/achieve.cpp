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

#include "net/ui/achieve/achieve-internal.hpp"

namespace net::ui::achieve {

    using namespace detail;   // the split TUs own these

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



        bool Disabled()
        {
            return engine::flag::Present("t2r-no-achievements.txt");
        }
        uint64_t Page() { return engine::widget::PageId("clanach"); }

        void ResetHeld()
        {
            g.hUp = g.hDown = g.hLeft = g.hRight = true;
            g.hPrev = g.hNext = g.hSel = g.hBack = true;
            g.hEsc = g.hF = g.hQ = g.hE = true;
            g.tUp = g.tDown = g.tLeft = g.tRight = ~uint64_t{ 0 };
            g.f0 = engine::frame::Count();
        }

        // The card baseline is read once: re-reading a stale sidecar after
        // g.seenT advances would re-queue the same unlock cards.
        void ReadCardSeen()
        {
            if (g.seenLoaded) return;
            g.seenLoaded = true;
            if (FILE* f = engine::exe_side::Open("t2r-ach-seen.txt", "r")) {
                unsigned v = 0;
                if (std::fscanf(f, "%u", &v) == 1) g.seenT = v;
                std::fclose(f);
            }
        }

        void ReadUiSeen()
        {
            g.uiSeenT = 0;
            if (FILE* f = engine::exe_side::Open("t2r-ach-ui-seen.txt", "r")) {
                unsigned v = 0;
                if (std::fscanf(f, "%u", &v) == 1) g.uiSeenT = v;
                std::fclose(f);
            }
        }

        void SaveUiSeen()
        {
            uint32_t newest = g.uiSeenT;
            for (int i = 0; i < g.table.n; ++i)
                newest = std::max(newest, g.table.rows[i].t);
            if (newest == g.uiSeenT) return;
            if (FILE* f = engine::exe_side::Open("t2r-ach-ui-seen.txt", "w")) {
                std::fprintf(f, "%u\n", newest);
                std::fclose(f);
            }
            g.uiSeenT = newest;
        }



        // One bounded [u16 len][op][payload] RPC, byte-for-byte the ext frame.

        // ---- the nrui.c frame the ext builds over the clanach page ------------


        // achc_w in achieve_ui.c: the card lives on the match HUD while a match
        // runs, otherwise under anim-group on one of four menu pages.
        constexpr const char* kCardPageNames[kCardPages] = {
            "main-menu", "find-match-menu", "clan13x", "clanach"
        };


    } // namespace

    // The split TUs call these through achieve-internal.hpp; achieve.cpp owns
    // the sidecar read/write they need.
    namespace detail {

        void EnterPage()
        {
            g.uiEntered = true;
            ReadUiSeen();
            ResetHeld();
            g.uiKey = 0;
            g.hoverSig = -1;
            g.built = false;
            g.ui.hvR = g.ui.hvC = g.ui.hvTab = g.ui.hvPb = -1;
            TO1_LOG("ach: clanach page up (ui seen %u)\n", g.uiSeenT);
        }

        void LeavePage(const char* how, bool pop)
        {
            (void)how;
            if (!g.uiEntered) return;
            g.uiEntered = false;
            SaveUiSeen();
            if (pop && engine::widget::TopPage() == Page())
                MENU2::POP_PAGE(MenuStack::hudMenuStack, 0);
            TO1_LOG("ach: clanach left (%s)\n", how);
        }

        // Every successful table reply (0xAA / 0xA9 / 0xAB) runs the ext's
        // ach_parse path: baseline on the first table, then queue unlocks/cards.
        bool ApplyTable(const char* text)
        {
            Table t;
            bool live = false;
            if (!ParseTable(text, t, live)) return false;
            g.table = t;
            Toast q[kToastQ];
            int dropped = 0;
            uint32_t newest = 0;
            const int n = QueueNew(t, g.seenT, q, kToastQ, newest, &dropped);
            if (g.seenT == kSeenUnread) {
                g.seenT = newest;   // no sidecar: first table is the baseline
            } else {
                if (newest > g.seenT) g.seenT = newest;
                for (int i = 0; i < n; ++i) EnqueueCard(g.card, q[i]);
            }
            if (g.matchNewArmed) {
                for (int i = 0; i < n && g.matchNewN < kToastQ; ++i)
                    g.matchNew[g.matchNewN++] = q[i];
            }
            g.built = false;        // rebuild on the next page tick
            (void)dropped;
            return true;
        }

    } // namespace detail

    void Note(int label, int amount)
    {
        if (Disabled() || !net::match::liveness::Live()) return;
        ::net::ui::achieve::core::Note(g.cnt, label, amount);
    }

    void Tick(uint64_t now)
    {
        if (Disabled()) {
            if (g.uiEntered) LeavePage("disabled", false);
            return;
        }
        ReadCardSeen();

        if (net::match::liveness::MatchEndHold()) ArmReport(now);
        else if (!net::match::liveness::Live()) g.endLatched = false;
        TickReport(now);

        const uint64_t page = Page();
        const bool onPage = engine::widget::TopPage() == page;
        if (onPage && !g.uiEntered) EnterPage();
        else if (!onPage && g.uiEntered) LeavePage("page popped", false);
        if (onPage && now >= g.tableAt) {
            g.tableAt = AskTable(now) ? now + kPageAskMs : now + kAskRetryMs;
        } else if (!onPage) {
            g.tableAt = 0;
        }
        TickLive(now);
        if (onPage) PageTick(now);
        DrawCard(now);
    }

    bool Active() { return !Disabled(); }
    const core::Table& CurrentTable() { return g.table; }

    const core::Toast* MatchNew(int* count)
    {
        if (count) *count = g.matchNewN;
        return g.matchNew;
    }

    void NoteMatchStart()
    {
        g.matchNewN = 0;
        g.matchNewArmed = true;
    }

    void DropNew(const char* id)
    {
        if (id) (void)core::DropCard(g.card, id);
    }

    void Reset()
    {
        g = Runtime{};
        g.seenT = kSeenUnread;
    }

    const core::Row* AchieveRow(const char* id)
    {
        if (!id || !id[0]) return nullptr;
        const core::Table& t = CurrentTable();
        if (!t.ok) return nullptr;
        for (int i = 0; i < t.n; ++i)
            if (std::strcmp(t.rows[i].id, id) == 0) return &t.rows[i];
        return nullptr;
    }

#ifdef T2R_ACH_PROGRESS
    int AchProgress(const char* id, int* prog, int* goal)
    {
        const core::Row* e = AchieveRow(id);
        if (!e) return 0;
        if (goal) *goal = e->goal;
        if (prog) *prog = e->t ? e->goal : e->prog;   // unlocked reads goal/goal
        return 1;
    }
#endif

    bool AchText(const char* id, char* title, size_t titleCap, char* desc, size_t descCap)
    {
        const core::Row* e = AchieveRow(id);
        if (!e) return 0;
        if (e->hidden && !e->t) return 0;              // hidden + still locked
        char k[96]; const char* x;
        if (title && titleCap) { std::snprintf(k, sizeof k, "ach.%s.title", id); x = engine::locale::Translate(k); std::snprintf(title, titleCap, "%s", x && std::strcmp(x,k) ? x : e->title); }
        if (desc && descCap)  { std::snprintf(k, sizeof k, "ach.%s.desc", id);  x = engine::locale::Translate(k); std::snprintf(desc, descCap, "%s", x && std::strcmp(x,k) ? x : e->desc); }
        return 1;
    }

} // namespace net::ui::achieve
