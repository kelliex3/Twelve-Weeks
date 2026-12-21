#include "net/ui/net-gui2/net-gui2-internal.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/types/widget.hpp"

using namespace net::gui2::detail;

namespace net::gui2 {
    int MyTeamIdx() { const int t = net::matchmaking::MyTeam(); return (t == 1) ? 1 : 0; }

    void Spawn()
    {
        if (!GUI2::WIDGET_EXISTS(w_scoreBanner)) {
            w_scoreBanner = GUI2::SPAWN_WIDGET(SID("canvas.hudRoot"), "to1/score-banner");
            TO1_LOG("[GUI2] score banner spawned: %llx\n",
                static_cast<unsigned long long>(w_scoreBanner));
        }
        if (!GUI2::WIDGET_EXISTS(w_deathBanner)) {
            w_deathBanner = GUI2::SPAWN_WIDGET(SID("canvas.hudRoot"), "to1/death-banner");
            GUI2::SET_WIDGET_VISIBLE(w_deathBanner, false);   // hidden until you die
            SetDeathBannerWeaponIcon("");
            TO1_LOG("[GUI2] death banner spawned: %llx\n",
                static_cast<unsigned long long>(w_deathBanner));
        }
        if (!GUI2::WIDGET_EXISTS(w_currencyHUD)) {
            w_currencyHUD = GUI2::SPAWN_WIDGET(SID("canvas.hudRoot"), "to1/currency-hud");
            TO1_LOG("[GUI2] currency HUD spawned: %llx\n",
                static_cast<unsigned long long>(w_currencyHUD));
        }
    }


    void Despawn()
    {
        w_scoreBanner = 0;
        w_deathBanner = 0;
        w_currencyHUD = 0;
        w_waiting = 0;
    }


    uintptr_t ScoreBannerPath(const char* leaf)
    {
        return GUI2::BUILD_WIDGET_PATH(w_scoreBanner, "fader", "teamPanel", leaf);
    }


    void RefreshScoreBanner()
    {
        if (!w_scoreBanner) return;

        char allyText[16], enemyText[16];
        snprintf(allyText, sizeof(allyText), "%d", GetBlueLives());
        snprintf(enemyText, sizeof(enemyText), "%d", GetRedLives());
        if (uintptr_t p = ScoreBannerPath("allyLives"))  GUI2::SET_WIDGET_TEXT(p, allyText);
        if (uintptr_t p = ScoreBannerPath("enemyLives")) GUI2::SET_WIDGET_TEXT(p, enemyText);

        int myTeam = net::matchmaking::MyTeam();
        if (myTeam >= 0) {
            int enemyTeam = (myTeam == MM_TEAM_WLF) ? MM_TEAM_SERAPHITES : MM_TEAM_WLF;
            if (uintptr_t p = ScoreBannerPath("allyLabel"))
                GUI2::SET_WIDGET_TEXT(p, MMTeamName(static_cast<uint8_t>(myTeam)));
            if (uintptr_t p = ScoreBannerPath("enemyLabel"))
                GUI2::SET_WIDGET_TEXT(p, MMTeamName(static_cast<uint8_t>(enemyTeam)));
        }

        float secs = TheMatch().matchTimer.Duration() > 0.0f ? TheMatch().matchTimer.Remaining() : kMatchSeconds;
        int   total = static_cast<int>(ceilf(secs));
        char  matchText[16];
        snprintf(matchText, sizeof(matchText), "%d:%02d", total / 60, total % 60);
        if (uintptr_t p = ScoreBannerPath("matchTimer")) GUI2::SET_WIDGET_TEXT(p, matchText);
    }


    uintptr_t CurrencyHudPath(const char* leaf)
    {
        return GUI2::BUILD_WIDGET_PATH(w_currencyHUD, "currencyGroup", "partsRow", leaf);
    }


    void RefreshCurrencyHUD()
    {
        if (!w_currencyHUD) return;
        char parts[16];
        snprintf(parts, sizeof(parts), "%d", gameplay::purchase::PartsBalance());
        if (uintptr_t p = CurrencyHudPath("partsAmount")) GUI2::SET_WIDGET_TEXT(p, parts);
    }


    uintptr_t DeathBannerPath(const char* leaf)
    {
        return GUI2::BUILD_WIDGET_PATH(w_deathBanner, "fader", "banner", leaf);
    }


    void SetDeathBannerWeaponIcon(const char* weaponName)
    {
        auto getSystem  = ::engine::exe::Function<uintptr_t(__fastcall*)(int)>(::engine::addresses::kGui2GetSystem);
        auto findWidget = ::engine::exe::Function<uintptr_t(__fastcall*)(uintptr_t, uint64_t)>(::engine::addresses::kGui2Find);
        auto setAlpha   = ::engine::exe::Function<void(__fastcall*)(uintptr_t, float)>(::engine::addresses::kGui2SetAlpha);
        const uintptr_t gui2System = getSystem(23);
        for (const auto& entry : kDeathBannerIconLeaves) {
            const uintptr_t path = DeathBannerPath(entry.leaf);
            const uintptr_t node = path ? findWidget(gui2System, path) : 0;
            const bool name_equals = std::strcmp(weaponName, entry.weapon) == 0;
            if (node)
                setAlpha(node, name_equals ? 1.0f : 0.0f);
            else
                TO1_LOG("[GUI2] death banner: %s lookup failed (path=%llx)\n",
                    entry.leaf, static_cast<unsigned long long>(path));
        }
    }


    void SetDeathBannerKiller(const char* killerName, const char* weaponName)
    {
        if (!GUI2::WIDGET_EXISTS(w_deathBanner)) return;

        if (uintptr_t p = DeathBannerPath("killerNameText"))
            GUI2::SET_WIDGET_TEXT(p, killerName);

        SetDeathBannerWeaponIcon(weaponName);
    }


    void SetDeathBannerRespawn(int seconds)
    {
        if (!GUI2::WIDGET_EXISTS(w_deathBanner)) return;
        char buf[8];
        snprintf(buf, sizeof(buf), "%d", seconds > 0 ? seconds : 0);
        if (uintptr_t p = DeathBannerPath("respawnNumber"))
            GUI2::SET_WIDGET_TEXT(p, buf);
    }


    void SetDeathBannerVisible(bool visible)
    {
        s_deathBannerWanted = visible;
        if (!GUI2::WIDGET_EXISTS(w_deathBanner)) return;
        GUI2::SET_WIDGET_VISIBLE(w_deathBanner,
            visible && !s_deathBannerSuppressed && !PauseMenuOpen());
    }


    void SetDeathBannerSuppressed(bool suppressed)
    {
        if (s_deathBannerSuppressed == suppressed) {
            // The native screen re-asserts every frame; the widget itself is kept up
            // to date by UpdateHudPauseVisibility's own latch path too.
            return;
        }
        s_deathBannerSuppressed = suppressed;
        if (!GUI2::WIDGET_EXISTS(w_deathBanner)) return;
        GUI2::SET_WIDGET_VISIBLE(w_deathBanner,
            s_deathBannerWanted && !suppressed && !PauseMenuOpen());
    }


    void RefreshWidgets()
    {
        RefreshScoreBanner();
        RefreshCurrencyHUD();
    }


    void sbSet(int team, int row, const char* field, const char* text)
    {
        char leaf[80];
        snprintf(leaf, sizeof(leaf), "anim-group.scoreboard.team%d_row%d_%s", team, row, field);
        setTxt(node(leaf), text);
        if (!std::strcmp(field, "name") && team >= 0 && team < 2
            && row >= 0 && row < kScoreboardRows) {
            const int slot = team * kScoreboardRows + row;
            snprintf(s_scoreName[slot], sizeof s_scoreName[slot], "%s",
                     text ? text : "");
        }
    }


    void sbSetImg(int team, int row, const char* field, const char* path)
    {
        char leaf[80];
        snprintf(leaf, sizeof(leaf), "anim-group.scoreboard.team%d_row%d_%s", team, row, field);
        setImg(node(leaf), path);
    }


    void sbSetVis(int team, int row, const char* field, bool vis)
    {
        char leaf[80];
        snprintf(leaf, sizeof(leaf), "anim-group.scoreboard.team%d_row%d_%s", team, row, field);
        setVis(node(leaf), vis);
    }


    void FillScoreboardTeam(int displayTeam, int realTeam)
    {
        NetPlayer* members[kMaxNetPlayers];
        int n = 0;
        auto consider = [&](NetPlayer& pl) {
            if (n >= kMaxNetPlayers) return;
            const int rowTeam = (&pl == NetPlayers::Local())
                ? net::matchmaking::MyTeam()
                : TheMatch().TeamOf(pl.netSlot);
            if (rowTeam != realTeam) return;
            members[n++] = &pl;
            };
        if (NetPlayer* me = NetPlayers::Local()) consider(*me);
        for (NetPlayer& r : NetPlayers::Remotes()) consider(r);

        for (int i = 1; i < n; ++i) {
            NetPlayer* key = members[i];
            const int keyParts = StatsFor(key->netSlot).parts;
            int j = i - 1;
            while (j >= 0 && StatsFor(members[j]->netSlot).parts < keyParts) {
                members[j + 1] = members[j];
                --j;
            }
            members[j + 1] = key;
        }

        int row = 0;
        auto put = [&](NetPlayer& pl) {
            if (row >= kScoreboardRows) return;
            const PlayerStats& st = StatsFor(pl.netSlot);
            char buf[16];
            sbSet(displayTeam, row, "name", pl.name);
            snprintf(buf, sizeof(buf), "%d", st.parts);  sbSet(displayTeam, row, "parts", buf);
            snprintf(buf, sizeof(buf), "%d", st.kills);  sbSet(displayTeam, row, "downs", buf);
            snprintf(buf, sizeof(buf), "%d", st.kills);  sbSet(displayTeam, row, "executions", buf);
            snprintf(buf, sizeof(buf), "%d", st.deaths); sbSet(displayTeam, row, "deaths", buf);
            sbSet(displayTeam, row, "revives", "0");

            const bool isLocal = (&pl == NetPlayers::Local());
            if (isLocal || pl.hasState) {
                const bool mnk = isLocal
                    ? (INPUT_DEVICE::IS_MNK_PRIMARY() ? true : false)
                    : (pl.State().isMnk != 0);
                sbSetImg(displayTeam, row, "input", mnk ? kMnkInputSvg : kPadInputSvg);
                sbSetVis(displayTeam, row, "input", true);
            }
            else {
                sbSetVis(displayTeam, row, "input", false);
            }

            int ping = -1;
            if (pl.netSlot == 0)                 ping = 0;
            else if (isLocal)                    ping = NetPlayers::BySlot(0).PingMs();
            else if (net::session::IsHost())     ping = pl.PingMs();
            else                                 ping = pl.ReportedPingMs();
            if (ping >= 0) snprintf(buf, sizeof(buf), "%dms", ping);
            else           buf[0] = '\0';
            sbSet(displayTeam, row, "ping", buf);
            ++row;
            };
        for (int i = 0; i < n; ++i) put(*members[i]);

        for (; row < kScoreboardRows; ++row) {
            sbSet(displayTeam, row, "name", "");
            sbSet(displayTeam, row, "parts", "");
            sbSet(displayTeam, row, "downs", "");
            sbSet(displayTeam, row, "executions", "");
            sbSet(displayTeam, row, "deaths", "");
            sbSet(displayTeam, row, "revives", "");
            sbSet(displayTeam, row, "ping", "");
            sbSetVis(displayTeam, row, "input", false);
        }
    }


    void RefreshScoreboard()
    {
        const int myTeam = net::matchmaking::MyTeam();
        if (myTeam < 0) return;
        const int enemyTeam = (myTeam == MM_TEAM_WLF) ? MM_TEAM_SERAPHITES : MM_TEAM_WLF;

        // winmm fills the two fixed blocks by ROSTER team (0 = Seraphites,
        // 1 = WLF). While sbteam is enabled its native 474-unit pivot swap
        // moves our block to the top place, so the rows and the team name
        // travel together; the opt-out leaves the stock winmm order.
        const int ownBlock = (myTeam == MM_TEAM_WLF) ? 1 : 0;
        const int enemyBlock = 1 - ownBlock;

        setTxt(node("anim-group.scoreboard.team0_name"), MMTeamName(MM_TEAM_SERAPHITES));
        setTxt(node("anim-group.scoreboard.team1_name"), MMTeamName(MM_TEAM_WLF));

        FillScoreboardTeam(ownBlock, myTeam);
        FillScoreboardTeam(enemyBlock, enemyTeam);
    }


    void RefreshEmbeddedScoreBanner()
    {
        const bool frozen = ScoreboardShowing();
        const int  blue = frozen ? TheMatch().finalBlueLives : GetBlueLives();
        const int  red = frozen ? TheMatch().finalRedLives : GetRedLives();

        char allyText[16], enemyText[16];
        snprintf(allyText, sizeof(allyText), "%d", blue);
        snprintf(enemyText, sizeof(enemyText), "%d", red);
        setTxt(node("anim-group.scoreBanner.fader.teamPanel.allyLives"), allyText);
        setTxt(node("anim-group.scoreBanner.fader.teamPanel.enemyLives"), enemyText);

        const int myTeam = net::matchmaking::MyTeam();
        if (myTeam >= 0) {
            const int enemyTeam = (myTeam == MM_TEAM_WLF) ? MM_TEAM_SERAPHITES : MM_TEAM_WLF;
            setTxt(node("anim-group.scoreBanner.fader.teamPanel.allyLabel"), MMTeamName(static_cast<uint8_t>(myTeam)));
            setTxt(node("anim-group.scoreBanner.fader.teamPanel.enemyLabel"), MMTeamName(static_cast<uint8_t>(enemyTeam)));
        }

        float secs = frozen ? TheMatch().finalSeconds
            : (TheMatch().matchTimer.Duration() > 0.0f ? TheMatch().matchTimer.Remaining() : kMatchSeconds);
        int   total = static_cast<int>(ceilf(secs));
        char  matchText[16];
        snprintf(matchText, sizeof(matchText), "%d:%02d", total / 60, total % 60);
        setTxt(node("anim-group.scoreBanner.fader.teamPanel.matchTimer"), matchText);
    }


    void RefreshResultText()
    {
        const int myTeam = net::matchmaking::MyTeam();
        const int finalWinner = TheMatch().finalWinner;
        int result;
        if (finalWinner >= 0 && myTeam >= 0) {
            result = (finalWinner == MM_WINNER_DRAW) ? 0
                   : (finalWinner == myTeam)         ? 1
                   :                                   -1;
        } else {
            result = (TheMatch().finalBlueLives > TheMatch().finalRedLives) ? 1
                   : (TheMatch().finalBlueLives < TheMatch().finalRedLives) ? -1
                   : 0;
        }
        setTxt(node("anim-group.resultText"), result == 1 ? "YOU WON" : result == -1 ? "YOU LOST" : "DRAW");

        if (result == 1)
        {
            AUDIO::PLAY_SOUND(SID("sfx-rl-round-end-win"));
        }
        else if (result == -1)
        {
            AUDIO::PLAY_SOUND(SID("sfx-rl-round-end-lose"));
        }
    }


    void UpdateHudPauseVisibility()
    {
        const bool paused = PauseMenuOpen();
        if (paused == s_hudHiddenForPause) return;
        s_hudHiddenForPause = paused;

        const bool show = !paused;
        if (GUI2::WIDGET_EXISTS(w_scoreBanner)) GUI2::SET_WIDGET_VISIBLE(w_scoreBanner, show);
        if (GUI2::WIDGET_EXISTS(w_currencyHUD)) GUI2::SET_WIDGET_VISIBLE(w_currencyHUD, show);
        if (GUI2::WIDGET_EXISTS(w_deathBanner)) GUI2::SET_WIDGET_VISIBLE(w_deathBanner, s_deathBannerWanted && show && !s_deathBannerSuppressed);
    }


    bool NativeHudCovered()
    {
        const StringId64 top = MENU2::GET_TOP_PAGE_IN_STACK(MenuStack::hudMenuStack);
        return top == TO1_HUD("scoreboard")
            || top == TO1_HUD("backpack-menu")
            || top == TO1_HUD("pause-menu")
            || top == TO1_HUD("options-menu-ingame");
    }


    void SetNativeHealthAmmoVisible(bool visible)
    {
        const uintptr_t rootFn = ::engine::exe::GameModule() + ::engine::addresses::kHud2RootGet;
        if (!::engine::scan::Pinned(Patterns::Hud2_RootGet, rootFn)) return;
        const uintptr_t root = reinterpret_cast<uintptr_t(__fastcall*)()>(rootFn)();
        if (!root) return;
        const uintptr_t hamFn = ::engine::exe::GameModule() + ::engine::addresses::kHud2RootGetHealthAndAmmo;
        if (!::engine::scan::Pinned(Patterns::Hud2_HealthAndAmmo, hamFn)) return;
        const uintptr_t widget = reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t)>(hamFn)(root);
        const auto* wv = reinterpret_cast<const ::engine::types::WidgetView*>(widget);
        if (!wv || !wv->vtable) return;
        auto setVisible = reinterpret_cast<void(__fastcall*)(uintptr_t, bool)>(
            wv->vtable[::engine::types::kWidgetSetVisibleVtbl / sizeof(void*)]);
        setVisible(widget, visible);
    }


    void ReleaseNativeHudCover()
    {
        if (!s_nativeHudCovered) return;
        s_nativeHudCovered = false;
        SetNativeHealthAmmoVisible(true);
    }


    void UpdateNativeHudCover()
    {
        if (!NativeHudCovered()) {
            ReleaseNativeHudCover();
            return;
        }
        s_nativeHudCovered = true;
        SetNativeHealthAmmoVisible(false);
    }


    void ResetHudLatches()
    {
        s_deathBannerWanted = false;
        s_deathBannerSuppressed = false;
        s_hudHiddenForPause = false;
        ReleaseNativeHudCover();
    }


    const char* ScoreboardRowName(int slot)
    {
        if (slot < 0 || slot >= 8) return "";
        return s_scoreName[slot];
    }


    bool ScoreboardNamesUp()
    {
        return ScoreboardShowing() || ScoreboardIsTop();
    }


    bool ScoreboardShowing() { return TheMatch().endSeq == EndSeq::Scoreboard; }


    void HideAllWidgets()
    {
        if (GUI2::WIDGET_EXISTS(w_scoreBanner)) GUI2::SET_WIDGET_VISIBLE(w_scoreBanner, false);
        if (GUI2::WIDGET_EXISTS(w_currencyHUD)) GUI2::SET_WIDGET_VISIBLE(w_currencyHUD, false);
        if (GUI2::WIDGET_EXISTS(w_deathBanner)) GUI2::SET_WIDGET_VISIBLE(w_deathBanner, false);
    }

} // namespace net::gui2
