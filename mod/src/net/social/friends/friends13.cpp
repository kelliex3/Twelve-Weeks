#include "net/social/friends/friends13-internal.hpp"

namespace net::friends13 {

    using namespace detail;

    bool Enabled() { return FeatureEnabled(); }

    void Tick()
    {
        if (!FeatureEnabled()) return;
        SampleKeys();
        SampleMenu();

        // ext UiClickGateTick: the left-button rising edge, sampled every frame even
        // with the panel closed so a button held across the page opening is not a click.
        const bool lb = engine::window::KeyDown(engine::window::kLButton);
        g_click = lb && !g_lbHeld;
        g_lbHeld = lb;

        const uint64_t now = Now();
        const uint64_t top = engine::widget::TopPage();
        const uint64_t pMain = PageId("main-menu");
        const bool panel = top == PageId("friends13");
        const bool menuVisible = MenuVisible();
        if (!menuVisible) {
            search_rows::SetLobbyUi(false);
            net::ui::settext_hook::ClearLobbyCount();
        }

        NetTick(now, panel, menuVisible);
        FtTick(now, panel, menuVisible, net::match::liveness::Live() && !panel);

        if (!panel) {
            if (g_panel.up) {
                g_panel.up = false;
                g_panel.typing = false;
                if (g_panel.msgTyping)
                    engine::text_input::End(engine::text_input::Owner::Friends);
                g_panel.msgTyping = false;
                // g_msgHeld stays valid for one frame: the engine re-pushes the
                // page on Backspace and Enter() restores the typed message.
            }
            if (menuVisible) {
                if (top == pMain || top == PageId("find-match-menu")) ButtonDecorations(top);
                ButtonTick(now);
                PartyTick(now, top, pMain);
                LobbyDecorations(top);
            }
            return;
        }
        PageTick(now, top);
    }

    bool InParty() { return InPartyState(); }
    bool IsMember() { return IsMemberState(); }
    bool Ready() { return ReadyState(); }
    void MemberReadyPress() { ReadyPress(); }
    bool SearchGate() { return GateSearch(); }
    void NoteAutoPush() { NoteAutoPushState(); }
    bool PanelOpen() { return g_panel.up; }

    void OpenFromPause()
    {
        static uint64_t last = 0;
        const uint64_t now = Now();
        if (!FeatureEnabled() || g_panel.up
            || engine::widget::TopPage() == PageId("friends13")
            || now - last < 800) return;
        last = now;
        g_openAt = now;
        g_fromPause = true;      // consumed by Enter(): unread opens column 2
        g_net.nextPoll = 0;
        TO1_LOG("friendsui: P on the ESC menu - pushing to1/friends13 over the match\n");
        PushPage("to1/friends13");
    }

    int UnreadTotal()
    {
        const int u = g_net.have ? social::UnreadTotal(&g_state) : 0;
        const int h = net::notice::HeldFriendMessages() - g_net.heldAtParse;
        return u + (h > 0 ? h : 0);
    }

    bool Toast(const char* text, float secs)
    {
        if (!FeatureEnabled() || !ToastCardEnabled()) return false;
        if (!MenuVisible()) return false;
        const bool msg = IsMessageLine(text);
        const float life = secs >= 2.0f && secs < 60.0f ? secs : 6.0f;
        FtPush(kToastInfo, "", "", text ? text : "", life, msg ? 0 : 1800);
        if (msg) g_net.nextPoll = 0;   // a private message wants the state (and unread) now
        return true;
    }
    void NoteSeen(const char* text)
    {
        RecentLine& l = g_recent[g_recentN++ & 7];
        std::snprintf(l.text, sizeof l.text, "%s", text ? text : "");
        l.at = Now();
    }

    void InstallNoticeHooks()
    {
        net::notice::Hooks h{};
        h.friendsToast = &net::friends13::Toast;
        h.friendsNoteSeen = &net::friends13::NoteSeen;
        h.friendsEnabled = &net::friends13::Enabled;
        net::notice::SetHooks(h);
    }

    void Reset()
    {
        g_state = State{};
        g_net = NetState{};
        g_panel = PanelState{};
        g_toast = ToastState{};
        g_queueN = 0;
        for (MsgEntry& e : g_msgEntries) e = MsgEntry{};
        g_msgN = 0;
        g_msgHeld = MsgHeld{};
        g_fromPause = false;
        g_hvMsgQ = -1;
        g_hvMsgField = false;
        for (int k = 0; k < kQuickN; k++) g_qx[k] = g_qw[k] = 0.0f;
        g_lobbyDecor = LobbyDecorState{};
        search_rows::SetLobbyUi(false);
        net::ui::settext_hook::ClearLobbyCount();
        g_busy.store(0);
        g_have.store(0);
        g_repLen.store(0);
        g_tok[0] = 0;
        g_autoPush = g_openAt = g_lastMemberPress = 0;
        g_armedOpen = false;
        g_lbHeld = g_click = false;
        g_clickFrame = 0;
        g_hvCol = g_hvRow = -1;
        g_hvBack = g_hvSel = g_hvAct = false;
        g_hSel = g_hUp = g_hDown = g_hLeft = g_hRight = false;
        g_hBack = g_hPrev = g_hNext = g_hAct = g_hP = g_hPadNext = false;
        g_repUp = g_repDown = 0;
        engine::text_input::End(engine::text_input::Owner::Friends);
        std::memset(g_keyCur, 0, sizeof g_keyCur);
        std::memset(g_keyPrev, 0, sizeof g_keyPrev);
        g_net.actSub = 0;
        g_net.actCode = Action::None;
    }

}
