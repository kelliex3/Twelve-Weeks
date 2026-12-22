#include "net/ui/match-flow/match-flow-internal.hpp"

namespace net::ui::match_flow {


    uint64_t W(const char* rel) { return engine::widget::Page(rel); }


    void Vis(const char* rel, bool on)
    {
        engine::widget::Visible(W(rel), on);
    }


    void Txt(const char* rel, const char* text)
    {
        engine::widget::SetText(W(rel), text ? text : "");
    }


    void Img(const char* rel, const char* path)
    {
        engine::widget::SetImage(W(rel), path);
    }


    void Scl(const char* rel, float sx, float sy)
    {
        engine::widget::Scale(W(rel), sx, sy);
    }


    void Bar(const char* rel, float x0, float x1, float y, float frac)
    {
        const uint64_t w = W(rel);
        engine::widget::Visible(w, nrcore::BarVisible(frac));
        if (!nrcore::BarVisible(frac)) return;
        engine::widget::Pivot(w, x0, y);
        engine::widget::Scale(w, nrcore::BarScale(x0, x1, frac), 1.0f);
    }

    void Fit(const char* rel, const char* text, float box, float pt)
    {
        Txt(rel, text);
        const float e = nrcore::Est(text, pt, engine::locale::Tr);
        const float s = nrcore::FitScale(e, box);
        Scl(rel, s, s);
    }


    void StageFrame(int stage)
    {
        const bool on = stage == 1;
        Vis("anim-group.bgDim", on);
        Vis("anim-group.bgVig", on);
        Vis("anim-group.hdPar", on);
        Vis("anim-group.hdDiv", on);
        Vis("anim-group.hdPage", on);
        Vis("anim-group.hdRule", on);
        nrui::WeekVisible(on);
        Vis("anim-group.pbar", on);
        Vis("anim-group.bgDark", stage >= 2);
        Vis("anim-group.bgLight", stage >= 2);
        Vis("anim-group.vote", on);
        Vis("anim-group.booster", stage == 2);
        Vis("anim-group.mapBg", stage >= 2);
        Vis("anim-group.mapShade", stage >= 2);
        if (on) {
            g.timerMax = 0;
            nrui::Header("FOUND MATCH", "MAP VOTE");
        }
    }


    void TimerSwap(uint64_t frame)
    {
        if (!g.timerPending || frame - g.timerAt < kDbSettle) return;
        g.timerPending = false;
        g.timerShownB = !g.timerShownB;
    }


    void TimerText(int secs, uint64_t frame)
    {
        const int s = core::TimerMax(g.timerMax, secs);
        char t[32];
        std::snprintf(t, sizeof t, "00:%02d", s);
        // ext ui_text_db writes the hidden twin, then db_tick swaps it in
        // after DB_SETTLE frames so the font is built before it is shown.
        const int hidden = g.timerShownB ? 0 : 1;
        if (std::strcmp(t, g.timerText[hidden]) != 0) {
            Txt(hidden ? "anim-group.vote.voteTimerB"
                       : "anim-group.vote.voteTimer", t);
            std::snprintf(g.timerText[hidden], sizeof g.timerText[hidden],
                          "%s", t);
            g.timerPending = true;
            g.timerAt = frame;
        }
        Bar("anim-group.vote.voteHead.vtTmF", core::kLeft, core::kColRight,
            core::kHeaderY + 42.0f + 3.0f,
            core::TimerFrac(g.timerMax, s));
    }


    void TimerVisible(bool on)
    {
        const char* shown = g.timerShownB ? "anim-group.vote.voteTimerB"
                                          : "anim-group.vote.voteTimer";
        const char* hidden = g.timerShownB ? "anim-group.vote.voteTimer"
                                           : "anim-group.vote.voteTimerB";
        Vis(shown, on);
        Vis(hidden, false);
    }


    void Cell(const char* base, const char* pre, int k, int mi,
              int votes, int pc, bool on, bool mine, bool grid)
    {
        char p[192], b[160];
        const float w = grid ? core::kGridW : core::kTileW;
        const float ih = grid ? core::kGridImgH : core::kTileImgH;
        const float strip = grid ? core::kGridStrip : core::kTileStrip;
        const float pad = grid ? 16.0f : 24.0f;
        const float pt = grid ? 27.0f : 39.0f;
        const float chipPt = grid ? 19.5f : 27.0f;

        std::snprintf(p, sizeof p, "%s.%s%d.%s%dName", base, pre, k, pre, k);
        Fit(p, core::MapName(mi), w - 2.0f * pad - 150.0f, pt);

        std::snprintf(p, sizeof p, "%s.%s%d.%s%dImg", base, pre, k, pre, k);
        core::MapImagePath(b, sizeof b, mi);
        Img(p, b);

        std::snprintf(p, sizeof p, "%s.%s%d.%s%dFo", base, pre, k, pre, k);
        Vis(p, on);
        std::snprintf(p, sizeof p, "%s.%s%d.%s%dShade", base, pre, k, pre, k);
        Vis(p, !on);

        std::snprintf(p, sizeof p, "%s.%s%d.%s%dYv", base, pre, k, pre, k);
        Vis(p, mine);
        if (mine) {
            std::snprintf(b, sizeof b, "%s.%s%dYv", p, pre, k);
            nrui::Chip(b, engine::locale::Tr("YOUR VOTE"), 0.0f, 0.0f, chipPt);
        }

        const bool p1 = core::IsPartOne(mi);
        std::snprintf(p, sizeof p, "%s.%s%d.%s%dP1", base, pre, k, pre, k);
        Vis(p, p1);
        if (p1) {
            std::snprintf(b, sizeof b, "%s.%s%dP1", p, pre, k);
            nrui::Chip(b, "PART I", 0.0f, w - (grid ? 10.0f : 16.0f), chipPt);
        }

        const core::CellBar c = core::CellOf(votes, pc);
        char count[64];
        core::CountText(count, sizeof count, c);
        std::snprintf(p, sizeof p, "%s.%s%d.%s%dCt", base, pre, k, pre, k);
        Txt(p, count);
        std::snprintf(p, sizeof p, "%s.%s%d.%s%dVbF", base, pre, k, pre, k);
        Bar(p, pad, w - pad,
            ih + strip - (grid ? 24.0f : 34.0f) + (grid ? 2.5f : 3.0f),
            c.frac);
    }

    int TeamTab(const char* name)
    {
        if (!name || !name[0]) return 0;
        auto& mt = net::match::Get();
        const int local = net::session::MySlot();
        int mine = -1, who = -1;
        for (int s = 0; s < kMaxNetPlayers; ++s) {
            const auto& p = mt.players[s];
            if (!p.active) continue;
            if (s == local) mine = p.team & 1;
            if (std::strncmp(p.name, name, 20) == 0)
                who = p.team & 1;
        }
        if (mine < 0) {
            const int t = mt.MyTeam();
            if (t != 0xFF) mine = t & 1;
        }
        return who < 0 ? 0 : (who == mine ? 1 : 2);
    }


    void Roster(const core::Vote& m, bool have, bool grid)
    {
        int tabs[core::kPlayers]{};
        for (int i = 0; i < core::kPlayers && i < m.pc; ++i)
            tabs[i] = TeamTab(m.p[i]);
        int ord[core::kPlayers]{};
        const int no = core::RosterOrder(tabs, m.pc, ord);

        const char* RG = grid ? "anim-group.vote.voteGrid.voteGridRoster"
                              : "anim-group.vote.voteRoster";
        const char* RP = grid ? "gros" : "ros";
        const float mapBox = grid ? core::kGridMapW : core::kRosterMapW;
        const float nameBox = grid ? core::kGridNameW : core::kRosterNameW;
        const float rowW = grid ? core::kGridRowW : core::kRosterRowW;
        const char* own = net::account::Name();

        for (int r = 0; r < core::kPlayers; ++r) {
            char p[176], b[160];
            std::snprintf(p, sizeof p, "%s.%s%d", RG, RP, r);
            Vis(p, have && r < m.pc && r < no);
            if (!have || r >= m.pc || r >= no) continue;
            const int s = ord[r];
            const bool me = core::IsMe(m.p[s], own);

            std::snprintf(p, sizeof p, "%s.%s%d.%s%dName", RG, RP, r, RP, r);
            if (me)
                std::snprintf(b, sizeof b, "<font color=\"#D9D86A\">%s</font>", m.p[s]);
            else if (tabs[s] == 2)
                std::snprintf(b, sizeof b, "<font color=\"#8C8C8C\">%s</font>", m.p[s]);
            else
                std::snprintf(b, sizeof b, "%s", m.p[s]);
            Fit(p, b, nameBox, core::kNamePt);

            // ext rank_ui(rk, wk) hides both leaves for an unresolved rank;
            // DrawMe would map rk < 0 to 0, so do that decision here.
            char ri[176], rn[176];
            std::snprintf(ri, sizeof ri, "%s.%s%d.%s%dRk", RG, RP, r, RP, r);
            std::snprintf(rn, sizeof rn, "%s.%s%d.%s%dRn", RG, RP, r, RP, r);
            if (m.pk[s] < 0) {
                engine::widget::Visible(W(ri), false);
                engine::widget::Visible(W(rn), false);
                engine::widget::SetText(W(rn), "");
            } else {
                net::rank_badge::DrawMe(ri, rn, m.pk[s], m.pw[s], 0);
            }

            std::snprintf(p, sizeof p, "%s.%s%d.%s%dCk", RG, RP, r, RP, r);
            Vis(p, m.pv[s] != 0 || (me && m.my >= 0));

            const int option = core::VoteOf(m, s, me);
            char mapText[160];
            core::VotedMapText(mapText, sizeof mapText, m, option,
                               m.pv[s] != 0, me);
            std::snprintf(p, sizeof p, "%s.%s%d.%s%dMap", RG, RP, r, RP, r);
            Fit(p, mapText, mapBox, core::kMapPt);
            if (mapText[0]) {
                // matchflow_widgets.ck_x: the check sits just before the
                // right-aligned, possibly shrunk map name.
                const float e = nrcore::Est(mapText, core::kMapPt,
                                            engine::locale::Tr);
                const float sc = nrcore::FitScale(e, mapBox);
                const float tw = nrcore::Tw(mapText, core::kMapPt,
                                            engine::locale::Tr);
                std::snprintf(p, sizeof p, "%s.%s%d.%s%dCk", RG, RP, r, RP, r);
                engine::widget::Pivot(W(p),
                    rowW - 16.0f - tw * sc - 16.0f - 38.0f, 22.0f);
            }
            std::snprintf(p, sizeof p, "%s.%s%d.%s%dTabB", RG, RP, r, RP, r);
            Vis(p, tabs[s] == 1);
            std::snprintf(p, sizeof p, "%s.%s%d.%s%dTabR", RG, RP, r, RP, r);
            Vis(p, tabs[s] == 2);
        }

        char voted[64];
        core::VotedText(voted, sizeof voted, m);
        if (grid)
            nrui::Section("anim-group.vote.voteGrid.voteGridRoster.vtGp",
                          core::kRightCol, core::kRightEdge, 1040.0f,
                          "PLAYERS", voted, core::kNamePt);
        else
            nrui::Section("anim-group.vote.voteRoster.vtPl",
                          core::kLeft, core::kColRight, 1210.0f,
                          "PLAYERS", voted, core::kNamePt);
    }


    void VoteFill(const core::Vote& src, int focus)
    {
        core::Vote m = src;
        if (g.lv >= 0)
            core::ApplyLocalVote(m, g.lv, g.lvmap);
        const bool have = core::HaveVote(m);
        const bool grid = core::GridMode(m);

        Vis("anim-group.vote.voteWait", !have);
        Vis("anim-group.vote.voteHead", have);
        Vis("anim-group.vote.voteTiles", have && !grid);
        Vis("anim-group.vote.voteGrid", grid);
        Vis("anim-group.vote.voteRoster", have && !grid);
        TimerVisible(have);
        if (have)
            nrui::Section("anim-group.vote.voteHead.vtMap",
                          core::kLeft, core::kColRight - 250.0f,
                          core::kHeaderY, "VOTE FOR A MAP", "", core::kNamePt);

        const int count = grid ? core::kGrid : core::kTiles;
        const char* base = grid ? "anim-group.vote.voteGrid"
                                : "anim-group.vote.voteTiles";
        const char* pre = grid ? "g" : "tile";
        char p[96];
        for (int k = 0; k < count; ++k) {
            std::snprintf(p, sizeof p, "%s.%s%d", base, pre, k);
            Vis(p, core::CellVisible(m, k));
            if (!core::CellVisible(m, k)) continue;
            Cell(base, pre, k, m.m[k], m.v[k], m.pc,
                 core::CellFocused(m, k, focus), core::CellMine(m, k), grid);
        }
        Roster(m, have, grid);
    }


    void ClanFill()
    {
        if (!net::clan::HaveState()) return;
        const net::clan::State& c = net::clan::Get();
        if (!c.ok) return;
        const int d = c.day < 84 ? c.day : 83;
        int week = 0, day = 0;
        core::WeekOf(d, week, day);
        nrui::Week(week, day, d);
        Txt("anim-group.vote.voteSub",
            core::ModeLabel(net::interrogation::Active() ? 1 : 0));

        const int v3[3] = { c.h, c.hu, c.s };
        const int tot = core::SurvivorTotal(c.h, c.hu, c.s);
        char b[64];
        std::snprintf(b, sizeof b, "%d", tot);
        nrui::Section("anim-group.vote.vtSv", core::kRightCol,
                      core::kRightEdge, core::kHeaderY,
                      "SURVIVORS", b, core::kNamePt);
        static const char K3[3] = { 'H', 'U', 'S' };
        for (int k = 0; k < 3; ++k) {
            char p[64];
            std::snprintf(p, sizeof p, "anim-group.vote.vs%cN", K3[k]);
            std::snprintf(b, sizeof b, "%d | %d", v3[k], tot);
            Txt(p, b);
            std::snprintf(p, sizeof p, "anim-group.vote.vs%cF", K3[k]);
            Bar(p, core::kRightCol, core::kRightEdge,
                510.0f + 96.0f * static_cast<float>(k) + 36.0f + 3.0f,
                core::SurvivorFrac(v3[k], tot));
        }
        std::snprintf(b, sizeof b, "%d", c.need);
        Txt("anim-group.vote.voteNeeded", b);
    }


    void Prompts(const core::Vote& m)
    {
        const int key = core::PromptKeyOf(m, engine::menu_input::PadMode());
        if (g.promptKey == key) return;
        g.promptKey = key;
        const bool grid = (key & 2) != 0, can = (key & 4) != 0;
        const nrui::Prompt items[2] = {
            { grid ? "W A S D" : "A / D", "menu:prev+menu:next", "SWITCH", true },
            { "menu:select", "menu:select", "VOTE", can }
        };
        nrui::Prompts(items, 2);
    }

    int LobbyMap() noexcept
    {
        if (g.voteMap >= 0) return g.voteMap;
        const int m = net::match::Get().MapIndex();
        return m >= 0 ? m : 0;
    }


    void Backdrop()
    {
        char b[192];
        core::MapImagePath(b, sizeof b, LobbyMap());
        Img("anim-group.mapBg", b);
    }

    int LobbyMatchState() noexcept
    {
        // native mapping of the engine's 2..6 states: searching/lobby, countdown, live.
        const auto& mt = net::match::Get();
        if (mt.InLiveMatch()) return 6;
        if (mt.lobbyPhase == 2) return 4;   // countdown / waiting for players
        if (mt.lobbyPhase >= 0) return 2;   // lobby / searching
        return -1;
    }


    void PadHint()
    {
        if (g.hintB == (engine::menu_input::PadMode() ? 1 : 0)) return;
        g.hintB = engine::menu_input::PadMode() ? 1 : 0;
        Vis("anim-group.booster.boHint", g.hintB == 0);
        Vis("anim-group.booster.boHintPad", g.hintB == 1);
    }


    int HoverCell(const core::Vote& m)
    {
        const bool grid = core::GridMode(m);
        const int n = grid ? std::min(m.n, core::kGrid)
                           : std::min(m.n, core::kTiles);
        char p[96];
        for (int k = 0; k < n; ++k) {
            if (grid)
                std::snprintf(p, sizeof p, "anim-group.vote.voteGrid.g%d", k);
            else
                std::snprintf(p, sizeof p, "anim-group.vote.voteTiles.tile%d", k);
            if (engine::widget::MouseOver(W(p), true)) return k;
        }
        return -1;
    }


    bool ClickHit(const core::Vote& m)
    {
        if (core::PromptHit(core::PromptKeyOf(m,
                engine::menu_input::PadMode()), nrui::PromptHover()))
            return true;
        return HoverCell(m) >= 0;
    }


    void Input(const core::Vote& m)
    {
        const bool selRaw = engine::menu_input::CommandEdge(
            SID("menu-select"), g.hSel);
        bool left = engine::menu_input::CommandEdge(SID("menu-left"), g.hLeft)
            || engine::menu_input::CommandEdge(SID("menu-prev-tab"), g.hPrev);
        bool right = engine::menu_input::CommandEdge(SID("menu-right"), g.hRight)
            || engine::menu_input::CommandEdge(SID("menu-next-tab"), g.hNext);
        const bool up = engine::menu_input::CommandEdge(SID("menu-up"), g.hUp)
            || engine::menu_input::CommandEdge(SID("menu-prev-tab"), g.hPrev);
        const bool down = engine::menu_input::CommandEdge(SID("menu-down"), g.hDown)
            || engine::menu_input::CommandEdge(SID("menu-next-tab"), g.hNext);

        // The ext's shared click gate: a mouse-sourced select is dropped
        // unless the cursor is over a tile / grid cell or the VOTE prompt.
        // t2r-no-click-gate.txt is read-only compatibility input.
        const bool gated = engine::flag::Absent("t2r-no-click-gate.txt");
        const bool sel = selRaw
            && !(gated && engine::menu_input::SelectIsMouse() && !ClickHit(m));

        if (m.ok && g.focus < 0 && m.n > 0) {
            g.focus = m.my >= 0 ? m.my : 0;
            g.lastVer = ~uint32_t{ 0 };
        }
        if (m.ok && m.st == 1 && m.n > 0) {
            if (left || right) {
                g.focus = (g.focus + (right ? 1 : m.n - 1)) % m.n;
                g.lastVer = ~uint32_t{ 0 };
            }
            // Up / down only exist in the grid layout: the tile layout is a
            // single row of kTiles, so there is no row to move to. In the grid
            // they step one kGridCols row and stop at the ends (no wrap, the
            // way a 5-column roster reads).
            if (m.n > core::kTiles && (up || down)) {
                const int f2 = g.focus + (down ? core::kGridCols
                                              : -core::kGridCols);
                if (f2 >= 0 && f2 < m.n) {
                    g.focus = f2;
                    g.lastVer = ~uint32_t{ 0 };
                }
            }
            const int hv = HoverCell(m);
            if (hv >= 0 && hv < m.n && hv != g.focus) {
                g.focus = hv;
                g.lastVer = ~uint32_t{ 0 };
            }
            if (sel && g.focus >= 0) {
                g.wantVote = g.focus;
                g.resends = 0;
                g.sendAt = 0;
            }
        }
    }

} // namespace net::ui::match_flow
