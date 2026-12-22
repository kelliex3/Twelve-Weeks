#include "net/ui/choose/choose-internal.hpp"

namespace net::ui::choose {


    void EnterPage(const net::clan::State& c, uint64_t now)
    {
        g = Runtime{};
        g.entered = true;
        g.rc = c.rc != 0;
        g.page.ceTest = engine::flag::Present("t2r-ce-test.txt");
        g.page.living = c.ok && c.st == 1;
        const bool art = !ArtDisabled();
        const bool cinematic = art && !IntroDisabled();
        // side_tick: a finished clan hands the side page to clanend.c
        // (stage 10) instead of showing the old end card. The gate is
        // read-only and fails closed with the private GUI pak absent.
        const bool endScreens = net::clan::end::TakeOver(c, true, g.page.stage);
        Enter(g.page, endScreens, cinematic, g.rc, now);
        Show(g.art, art, now);
        SideImages();

        if (endScreens) {
            // ce_enter() owns the end group and its input from here;
            // choose's stage machine only resumes on START A NEW CLAN.
            Vis("anim-group.intro", false);
            Vis("anim-group.side", false);
            Alpha("anim-group.bgDark", 0.003f);
            net::clan::end::Enter(c, now);
            TO1_LOG("choose: clan end takeover (st=%d)\n", c.st);
            return;
        }
        if (g.page.stage == kPick) {
            // The key art + its intro replace the old card: stage 1 starts
            // at once, with the intro running in parallel inside it.
            Vis("anim-group.intro", false);
            Alpha("anim-group.side", 1.0f);
            Vis("anim-group.side", true);
            ChShow(now);
            IntroBegin(now, c.st == 2 || c.st == 3 || g.page.ceTest);
        } else {
            Alpha("anim-group.intro", 0.003f);
            Alpha("anim-group.bgDark", 0.003f);
            Vis("anim-group.intro", true);
            Vis("anim-group.side", false);
            FillIntroCard(c);
            ChShow(now);
            OldFocus(0);
        }
        // ch_show writes the normal warning; the one-time re-choice note
        // has to be restored after it (side_tick's side_rc_note).
        if (g.rc) RcNote();
        TO1_LOG("choose: native owner entered (art=%d intro=%d rc=%d st=%d)\n",
                art ? 1 : 0, cinematic ? 1 : 0, g.rc ? 1 : 0, c.st);
    }


    void ClosePage(const char* why)
    {
        (void)why;
        if (engine::widget::TopPage() == SidePage())
            MENU2::POP_PAGE(MenuStack::hudMenuStack, 0);
        TO1_LOG("choose: page closed (%s)\n", why);
        Reset();
        g_closedAt = ::engine::frame::Ms();   // ext g_side_closed_at
    }


    void Tick(uint64_t now)
    {
        if (!SidePageUpInternal()) {
            if (g.page.stage == kEndScreen)
                return;       // a journal push is temporarily on top; keep the phase
            if (g.entered) Reset();
            return;
        }
        net::clan::State cs{};
        if (net::clan::HaveState()) cs = net::clan::Get();
        if (!g.entered) EnterPage(cs, now);

        if (g.page.stage == kEndScreen) {
            // clanend owns the menu edges on this stage: returning before the
            // CommandEdge calls below keeps a press from being consumed twice.
            return;
        }

        const uint64_t frame = engine::frame::Count();
        bool sel = engine::menu_input::CommandEdge(SID("menu-select"), g.hSel);
        bool back = engine::menu_input::CommandEdge(SID("menu-back"), g.hBack);
        bool left = engine::menu_input::CommandEdge(SID("menu-left"), g.hLeft);
        bool right = engine::menu_input::CommandEdge(SID("menu-right"), g.hRight);
        left |= engine::menu_input::CommandEdge(SID("menu-prev-tab"), g.hPrev);
        right |= engine::menu_input::CommandEdge(SID("menu-next-tab"), g.hNext);

        float mx = -1.0f, my = -1.0f;
        const bool live = (g.page.stage == kPick || g.page.stage == kCrossfade)
                        && engine::window::CursorCanvas(&mx, &my);
        const int zone = !live ? -2
                        : Over("anim-group.side.chHovW", true) ? 0
                        : Over("anim-group.side.chHovS", true) ? 1 : -1;
        // The logos / names are rect-only: arming them let the engine's hover
        // fight the per-frame pivot writes (the ext's exact fix).
        const int tab = !live ? -1
                     : Over("anim-group.side.chUi.chLogoW", false)
                     || Over("anim-group.side.chUi.chNameW", false) ? 0
                     : Over("anim-group.side.chUi.chLogoS", false)
                     || Over("anim-group.side.chUi.chNameS", false) ? 1 : -1;
        const bool onSel = live && (Over("anim-group.side.chUi.chSelText", true)
                                 || Over("anim-group.side.chUi.chSelIcon", true));
        bool click = sel && engine::menu_input::SelectIsMouse();
        if (click) sel = false;
        const bool rb = engine::window::KeyDown(engine::window::kRButton);
        const bool rclick = live && rb && !g.rbHeld;
        g.rbHeld = rb;

        // While the intro runs, SELECT is SKIP (only after a watched-through
        // run) and nothing else reaches the picker.
        const bool introBusy = g.intro.on && !IntroInputOk(g.intro.on, now, g.intro.t0);
        if (introBusy) {
            if (sel) ChiSkip(now);
            sel = click = false;
            left = right = false;
        }
        if (g.intro.on) IntroTick(now);
        ApplyRamps(now);

        if (g.rc && ShowRechoiceNote(g.page) && !(frame % 30)) RcNote();

        // Back: a focused camp returns to the overview; only a living clan or
        // the demo closes the page, after the ext's six-frame latch. The latch
        // is checked before the stage switch, exactly like side_tick.
        if (back && !g.page.backFrameAt && (g.page.ceTest || g.page.living))
            g.page.backFrameAt = frame;
        const bool artBack = (back || rclick) && Back(g.art, g.page.pickSide >= 0, now);
        if (artBack) {
            back = false;
            g.page.backFrameAt = 0;
        } else if ((back || g.page.backFrameAt)
                    && BackOrClose(g.page, false, frame, now)) {
            ClosePage("back");
            return;
        }

        if (g.page.stage == kIntro) {
            // The old intro card (no key art / no cinematic).
            if (sel) {
                Sfx("sfx-select");
                IntroSelect(g.page, now);
                Alpha("anim-group.side", 0.0f);
                Vis("anim-group.side", true);
                ChShow(now);
                RcNote();
            }
            return;
        }
        if (g.page.stage == kCrossfade) {
            const float e = CrossfadeAlpha(g.page, now);
            ChA("anim-group.intro", 1.0f - e);
            ChA("anim-group.side", e);
            if (g.page.fadeMs > 220)
                Alpha("anim-group.bgDark", 1.0f + (kBgA - 1.0f) * e);
            if (CrossfadeDone(g.page, now)) {
                Vis("anim-group.intro", false);
                Alpha("anim-group.intro", 1.0f);
                Alpha("anim-group.side", 1.0f);
            }
        }
        if (g.page.stage != kPick && g.page.stage != kCrossfade) {
            // Stage 6 (payoff) and stage 3 (exit fade) own the rest of the tick.
            DrawArt(now, introBusy);
            GlowTick(now);
            if (g.page.stage == kPayoff) {
                PayoffTick(now);
                if (PayoffDone(g.payoff, now)) PayoffEnded(g.page, now);
            }
            if (g.page.stage == kFadeOut && FadeOutDone(g.page, now)) {
                const bool pick = g.page.pickSide >= 0;
                Popped(g.page);
                // ms_pick_start() / ms_pick_covered() belong to the mission
                // screen; there is no native producer here, so the guarded
                // page pop is the whole hand-off.
                ClosePage(pick ? "pick" : "back");
            }
            return;
        }

        if (g.art.on) {
            if (left || right) {
                const int f = Input(g.art, left, right, now);
                if (f >= 0) Sfx("sfx-cycle");  // camp vox is a private PCM seam
            }
            if (Mouse(g.art, tab, zone, onSel, click && g.page.stage == kPick,
                     live ? mx : -1.0f, live ? my : -1.0f, g.payoff.on, now))
                sel = 1;
            if (sel && g.art.focus >= 0) ConfirmSelect(now);
        } else {
            if (left || right) {
                g.page.focus ^= 1;
                OldFocus(g.page.focus);
            }
            if (g.page.stage == kPick) {
                const int hv = Over("anim-group.side.figW", true) ? 0
                             : Over("anim-group.side.figS", true) ? 1 : -1;
                if (hv != g.hHov) {
                    g.hHov = hv;
                    if (hv >= 0 && hv != g.page.focus) {
                        g.page.focus = hv;
                        OldFocus(hv);
                    }
                }
            }
            if (sel) ConfirmSelect(now);
        }
        DrawArt(now, introBusy);
        GlowTick(now);
    }

    bool Active() { return g.entered; }
    int Stage() { return g.page.stage; }
    bool SidePageUp() { return SidePageUpInternal(); }

    void StartAfterEnd(uint64_t now)
    {
        if (g.page.stage != kEndScreen)
            return;
        // side_tick's r == 1 edge: the faction pick crossfades in over the
        // dark end page, with the intro cinematic replayed (SKIP allowed).
        Sfx("sfx-select");
        g.page.stage = kCrossfade;
        g.page.fadeAt = now;
        g.page.enterAt = now - static_cast<uint64_t>(kInMs + kStaggerMs + 100);
        g.page.fadeMs = 800;
        g.page.pickSide = -1;
        g.hSel = true;         // the press that got here does not pick a side
        Alpha("anim-group.bgDark", 1.0f);
        Alpha("anim-group.side", 0.0f);
        Vis("anim-group.side", true);
        ChShow(now);
        IntroBegin(now, true);
        TO1_LOG("choose: end screen handed back to the faction pick\n");
    }

    void CloseEnd()
    {
        if (g.page.stage != kEndScreen)
            return;
        ClosePage("clanend back");
    }

    void Reset()
    {
        net::clan::end::Reset();
        g = Runtime{};
    }

    uint64_t ClosedAtMs() { return g_closedAt; }

} // namespace net::ui::choose
