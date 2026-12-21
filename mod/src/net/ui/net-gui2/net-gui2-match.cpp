#include "net/ui/net-gui2/net-gui2-internal.hpp"

using namespace net::gui2::detail;

namespace net::gui2 {


    void SetLives(int blueLives, int redLives)
    {
        TheMatch().teamLives[MyTeamIdx()]     = blueLives;
        TheMatch().teamLives[1 - MyTeamIdx()] = redLives;
    }

    int  GetBlueLives() { return TheMatch().BlueLives(); }

    int  GetRedLives()  { return TheMatch().RedLives(); }


    void DecrementLivesForTeam(int absTeam) { TheMatch().DecrementLivesForTeam(absTeam); }

    int  GetLivesForTeam(int absTeam)       { return TheMatch().LivesForTeam(absTeam); }

    void SetLivesAbsolute(int t0, int t1)   { TheMatch().SetLivesAbsolute(t0, t1); }


    const PlayerStats& StatsFor(int slot)
    {
        static const PlayerStats kEmpty;
        return (slot >= 0 && slot < kMaxNetPlayers) ? TheMatch().stats[slot] : kEmpty;
    }


    void RecordKill(int killerSlot, int victimSlot, bool headshot)
    {
        if (killerSlot >= 0 && killerSlot < kMaxNetPlayers) {
            TheMatch().stats[killerSlot].kills++;
            net::replication::AwardParts(100, killerSlot, "Downed Enemy");
            //net::replication::AwardParts(50, assistSlot, "Assist");
            if (headshot) net::replication::AwardParts(30, killerSlot, "Headshot");;
        }
        if (victimSlot >= 0 && victimSlot < kMaxNetPlayers)
            TheMatch().stats[victimSlot].deaths++;
    }


    void StartMatch() {
        TheMatch().matchTimer.Start(kMatchSeconds);
        SetLives(kStartLives, kStartLives);
        for (auto& st : TheMatch().stats) st = PlayerStats{};
        gameplay::purchase::OnMatchLive();
        net::clan::perk::Reset();   // ext cp_match_reset(): fresh spawns / uses / streak
    }

    void         ClearMatch() { TheMatch().matchTimer.Clear(); }

    void         TickMatch(float dt) { TheMatch().TickMatch(dt); }

    bool         MatchRunning() { return TheMatch().MatchRunning(); }

    bool         MatchExpired() { return TheMatch().MatchExpired(); }

    NetTimerSync MatchSnapshot() { return TheMatch().MatchSnapshot(); }

    void         ApplyMatchSync(const NetTimerSync& s) { TheMatch().ApplyMatchSync(s); }

    bool         InMatch() { return TheMatch().InLiveMatch(); }


    bool PauseMenuOpen()
    {
        return MENU2::IS_PAGE_ON_STACK(MenuStack::hudMenuStack, SID("to1/pause-menu"));
    }


    bool MenuUp()
    {
        // ext HUD_MENU_UP() / HudStateTick: in-match, the pause menu anywhere on the
        // stack, or a page pushed above the match's base page. The ext compares the top
        // page against the base page's id (0xebfa61ff33c5e658); that id is not identified
        // in the mod, so this names the in-match menu pages it can instead: the options
        // sub-page and the scoreboard. The backpack / TAB page is a menu that is part of
        // play and is deliberately NOT counted (the ext ignores its page too).
        if (!InMatch())
            return false;
        if (MENU2::IS_PAGE_ON_STACK(MenuStack::hudMenuStack, SID("to1/pause-menu")))
            return true;
        const StringId64 top = MENU2::GET_TOP_PAGE_IN_STACK(MenuStack::hudMenuStack);
        return top == TO1_HUD("options-menu-ingame") || top == TO1_HUD("scoreboard");
    }


    int PlayerMenuActive()
    {
        // ext PlayerMenuActive(): menu2-player-menu-active? is a TYPED binding -- its rec+8
        // is a descriptor (calling it there crashed the ext), rec+0x10 the impl, invoked
        // with the local player object in RCX and answering in the low byte. 1 = open,
        // 0 = closed, -1 = the native or the player is unavailable.
        const uintptr_t me = ::engine::local_player::Ptr();
        if (!me)
            return -1;
        const uint64_t raw = DC::CallTyped<"menu2-player-menu-active?">(me);
        if (raw == static_cast<uint64_t>(-1))
            return -1;
        return static_cast<int>(raw & 0xff);
    }


    bool BackpackOpen()
    {
        // ext g_tabOpen (feature_menus): the backpack (or its buy page) is open. TAB
        // pushes "to1/backpack-menu" on the HUD menu stack.
        return MENU2::IS_PAGE_ON_STACK(MenuStack::hudMenuStack, SID("to1/backpack-menu"));
    }


    bool GearUpOpen()
    {
        // ext gearup13.c: g_gu13Up is set when TopPage() == Gu13PageId(), where
        // PageId("gearup13") hashes "canvas.hudRoot.hudMenuStack.to1/gearup13" -- TO1_HUD.
        // The page itself is owned by net/ui/gearup13.cpp when t2r-ext is absent.
        return MENU2::GET_TOP_PAGE_IN_STACK(MenuStack::hudMenuStack) == TO1_HUD("gearup13");
    }


    void ResetMultiplayer()
    {
        for (auto& row : s_scoreName) row[0] = 0;
        net::matchmaking::Cancel();
        net::connect::Reset();
        g_searching = false;
        g_connecting = false;
        g_connectDone = false;
        SetPhase(Phase::Idle);
        g_lastPage = StringId64(0);
        s_gearWasOpen = false;
        resetLobbyHold();
        SetLives(kStartLives, kStartLives);
        TheMatch().matchTimer.Clear();
        EndPeekReset(false);
        TheMatch().endSeq = EndSeq::Idle;
        Despawn();
        TheMatch().matchArmed = false;
    }


    void LeaveMatch()
    {
        EndPeekReset(false);
        net::match::Get().Reset(net::match::ResetReason::LeaveToMenu);
        Despawn();
        net::matchmaking::Cancel();
        g_searching = false;
        g_lobby = Lobby::Idle;
    }


    void BeginMatchOver(int winnerAbs)
    {
        if (TheMatch().endSeq != EndSeq::Idle) return;
        g_endPeek = false;
        g_endPeekWas = true; // held key at transition must not trigger a peek edge
        TheMatch().finalBlueLives = GetBlueLives();
        TheMatch().finalRedLives = GetRedLives();
        TheMatch().finalSeconds = TheMatch().matchTimer.Duration() > 0.0f ? TheMatch().matchTimer.Remaining() : kMatchSeconds;
        TheMatch().finalWinner = winnerAbs;
        TheMatch().matchTimer.Stop();

        // Ext g_end_won / g_end_map: the same match-end values the title card
        // latched, now native. PostWon() uses the winner byte first and only
        // falls back to our-POV lives; the map name is uppercased by the latch.
        const int won = net::clan::page::PostWon(winnerAbs,
            net::matchmaking::MyTeam(), TheMatch().finalBlueLives,
            TheMatch().finalRedLives);
        net::clan::NotePostResult(won,
            net::config::Map(TheMatch().MapIndex()).name);

        if (winnerAbs >= 0 && net::session::IsHost() && net::matchmaking::GetMatch())
            net::matchmaking::ReportResult(winnerAbs);

        // Arm the native post-match page latch without touching the wire: the
        // ext still owns the 0xE2 report while it is the loaded bridge, and the
        // award tally was accumulated locally by net::clan::NoteAward() from
        // AwardParts(). ArmPost() itself guards on a living clan (ext PmReport).
        net::clan::ArmPost(static_cast<uint32_t>(StatsFor(net::session::MySlot()).parts));

        HideAllWidgets();
        MENU2::POP_PAGE(MenuStack::hudMenuStack, 0);
        MENU2::PUSH_PAGE(MenuStack::hudMenuStack, "to1/scoreboard");
        TheMatch().scoreboardShownMs = engine::frame::Ms();
        TheMatch().endSeq = EndSeq::Scoreboard;
    }


    bool UpdateMatchEnd()
    {
        if (TheMatch().endSeq == EndSeq::Idle)
            return false;

        RefreshScoreboard();
        RefreshEmbeddedScoreBanner();
        RefreshResultText();
        UpdateEndPeek();

        if (ScoreboardIsTop())
            PADINPUT::DISABLE_ALL_COMMANDS_EXCEPT(SID("move"));

        if (engine::frame::Ms() - TheMatch().scoreboardShownMs >= kScoreboardHoldMs)
        {
            EndPeekReset(true);
            TheMatch().endSeq = EndSeq::Idle;
            LeaveMatch();
        }
        return true;
    }

} // namespace net::gui2
