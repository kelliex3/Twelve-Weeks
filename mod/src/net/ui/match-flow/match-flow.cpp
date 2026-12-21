#include "net/ui/match-flow/match-flow-internal.hpp"

namespace net::ui::match_flow {


    uint64_t Page() { return engine::widget::PageId("matchflow"); }


    bool Disabled()
    {
        return engine::flag::Present("t2r-no-matchflow.txt");
    }


    int Code()
    {
        if (Disabled()) return 0;
        if (net::match::Get().lobbyPhase != 2 || net::match::Get().InLiveMatch())
            return 0;
        return net::match::Get().FlowCode();
    }


    void Pop(uint64_t top)
    {
        if (top != Page()) return;
        MENU2::POP_PAGE(MenuStack::hudMenuStack, 0);
        g.pushAt = 0;
    }

    bool LoadoutTop(uint64_t top)
    {
        static const char* const pages[] = {
            "gearup13", "loadout-menu", "picker-skill", "picker-primary",
            "picker-secondary", "picker-purchase", "customize",
            "customize-challenges", "clan13", "clan13x", "leaderboard",
            "clanach", "pause-menu", "options-menu-multiplayer", "name-entry"
        };
        for (const char* p : pages)
            if (top == engine::widget::PageId(p)) return true;
        return false;
    }


    void EnterPage(uint64_t top)
    {
        if (g.lastTop == top) return;
        g.lastTop = top;
        g.hSel = g.hLeft = g.hRight = g.hUp = g.hDown = true;
        g.hPrev = g.hNext = true;
        g.stageShown = -1;
        g.promptKey = -1;
        engine::widget::Alpha(W("anim-group"), 1.0f);
    }


void Install(void* gameModule)
{
    gHooks.module = gameModule;
}


void Tick(uint64_t now)
{
    if (Disabled()) return;
    EnsureLsHook();

    const int code = Code();
    const int phase = net::match::Get().lobbyPhase;
    const int sub = LobbyMatchState();
    const bool preload = phase == 2 && (sub == 2 || sub == 3);
    const uint64_t frame = engine::frame::Count();
    const uint64_t top = engine::widget::TopPage();
    const int stage = core::StageOf(code);

    // Minimal native stand-in for the ext match-horn's LOADING request.
    // The ext fires when the flow's raw +0x1b8 `secs` (having been through
    // a stage >= 100) falls to <= 1 in the pre-load lobby (phase 2, state
    // 2), then waits MH_POP_MS before asking for the engine's screen. No
    // new input hook, horn audio or page is added; a cancel drops it.
    if (phase != 2) g.sawCd = false;
    else if (core::FlowActive(code)) g.sawCd = true;
    if (core::HornWant(g.sawCd, code, phase, sub)
        && !g.lsWant && !g.lsReqAt) {
        g.sawCd = false;
        g.lsReqAt = now + kLsRequestMs;
        g.hornAt = now;
        g.hornScene = HornScene();
        TO1_LOG("mfnr: match horn t=0 (scene %d)\n", g.hornScene);
    }
    // The LOADING latch only survives the code falling to 0; leaving the
    // pre-load lobby still cancels it. The horn envelope is longer: hold it
    // until the match starts or the ext's MH_MAX_MS passes, so the send-off
    // keeps its own 7.6 s timeline without a second trigger.
    if (g.lsReqAt && core::HornCanceled(phase, sub)) g.lsReqAt = 0;
    if (g.hornAt && (phase != 2 || sub < 2
                     || (sub >= 4 && g.lsOwn != 0)
                     || now - g.hornAt > kHornMaxMs)) {
        g.hornAt = 0;
        g.hornScene = 0;
    }
    if (g.lsReqAt && now >= g.lsReqAt) {
        g.lsWant = true;
        g.lsReqAt = 0;
        LsTake(true, now, frame);
    }
    // A server-side code >= 200 is already the LOADING step: take it at
    // once rather than waiting for the local horn-style latch.
    if (stage == 3 && preload && !g.lsWant && !g.lsOwn) {
        g.lsReqAt = 0;
        g.lsWant = true;
        LsTake(true, now, frame);
    }

    LsTick(now, frame, phase, sub);

    // LOADING is the engine's widget, not a menu page: the level load
    // wipes the page stack. Keep polling only until the vote is decided;
    // the runtime (including the meta snapshot) survives until release.
    if (g.lsWant || g.lsOwn != 0 || stage == 3) {
        Pop(top);
        if (g.sawVote && !core::Decided(g.m)) RpcTick(now, 3);
        return;
    }
    // The ext keeps the booster page through the UI fade and only drops it
    // when the LOADING request fires; hold the runtime the same way.
    if (g.lsReqAt != 0) return;
    if (stage == 0) {
        Pop(top);
        ResetRuntime();
        return;
    }

    g.active = true;
    g.sawVote = true;
    if (top != Page()) {
        if (LoadoutTop(top)) return;
        if (g.pushes < kMaxPushes && now - g.pushAt > kPushGapMs) {
            MENU2::PUSH_PAGE(MenuStack::hudMenuStack, "to1/matchflow");
            g.pushAt = now;
            ++g.pushes;
            TO1_LOG("mfnr: to1/matchflow pushed (code %d, stage %d)\n",
                    code, stage);
        }
        return;
    }

    EnterPage(top);
    if (g.stageShown != stage) {
        g.stageShown = stage;
        StageFrame(stage);
        g.lastSecs = -1;
        g.promptKey = -1;
        if (stage == 1) {
            ClanFill();
        } else {
            // stage 2: fresh counts / pick from the server at once.
            g.bfocus = 0;
            g.boWant = -1;
            g.boNext = 0;
            g.bPoll = 0;
            g.bVer = -1;
            g.hintB = -1;
            BoosterFill();
            Backdrop();
        }
    }

    RpcTick(now, stage);
    if (stage == 1) {
        Prompts(g.m);
        if (g.lastVer != g.version) {
            g.lastVer = g.version;
            VoteFill(g.m, g.focus < 0 ? 0 : g.focus);
        }
        Input(g.m);
        if (g.lastSecs != code) {
            g.lastSecs = code;
            TimerText(core::CountdownFor(code, stage),
                      engine::frame::Count());
        }
        // ext db_tick runs every frame: a twin written on a countdown
        // change must still swap in on the three frames that follow.
        TimerSwap(engine::frame::Count());
    } else {
        BoosterTimer(core::CountdownFor(code, stage),
                     engine::frame::Count());
        BoosterTimerVisible(true);
        PadHint();
        const bool selRaw = engine::menu_input::CommandEdge(
            SID("menu-select"), g.hSel);
        const bool gated = engine::flag::Absent("t2r-no-click-gate.txt");
        const bool sel = selRaw
            && !(gated && engine::menu_input::SelectIsMouse()
                 && HoverBoosterRow() < 0);
        BoosterInput(sel);
        BoosterRpc(now);
    }
}


HornState Horn()
{
    if (Disabled()) return {};
    return HornState{g.hornAt != 0, g.hornAt, g.hornScene};
}


void Reset()
{
    LsForceOff();
    ResetRuntime();
}

} // namespace net::ui::match_flow
