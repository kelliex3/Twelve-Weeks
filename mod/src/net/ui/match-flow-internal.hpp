// Native owner of tools/ext/mfnr.c and feature_matchflow (t2r-ext.c): the map
// vote (0xEA / 0xEC / 0xEB), the booster choice (0xE8 / 0xEE / 0xE9) and the
// loading screen. Pure rules live in match-flow-core.hpp; this module owns the daemon
// RPC, the to1/matchflow page, the generated widget writes, the rank badges,
// the click gate, the loading-screen hook and the checked winning-map write.
// It yields while t2r-ext.dll is loaded; the ext path is deprecated, not a
// dependency. Widget writes are inert when the GUI pak does not carry
// matchflow_widgets.py / nr_style.py (engine::widget::Page returns 0).

#include "match-flow.hpp"
#include "net/online/session/net-session.hpp"
#include "net/match/flow/match.hpp"
#include "match-flow-core.hpp"
#include "nrui.hpp"

#include "net-protocol.hpp"
#include "net/online/daemon/daemon-rpc.hpp"   // winsock2 before engine/script.hpp's windows.h
#include "net-account.hpp"
#include "net/online/daemon/clan-state.hpp"
#include "net/social/mission.hpp"
#include "net/social/ui/rank-badge.hpp"

#include "boot.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/config/locale.hpp"
#include "engine/input/menu-input.hpp"
#include "engine/core/memory/ptr.hpp"
#include "log.hpp"          // TO1_LOG must precede engine/script.hpp
#include "engine/script/script.hpp"
#include "engine/script/ui/widget.hpp"
#include "engine/core/config/window.hpp"
#include "sid/sid.hpp"

#include <safetyhook.hpp>
#include <windows.h>

#include <algorithm>
#include <cstdio>
#include <cstring>


// Shared internals of the match-flow owner (definitions split across the
// match-flow-*.cpp files): runtime state, hooks and the cross-file helpers.

namespace net::ui::match_flow {



    namespace core = net::ui::match_flow::core;
    namespace nrcore = net::ui::nrui::core;

    // Pinned exe RVAs (tools/ext/t2r-ext.c, re/loading-screen.md). All raw
    // reads go through engine::ptr::Readable(), and a changed prologue makes
    // the hook fail closed instead of calling a moved function.
    inline constexpr uintptr_t kLsInstRva = 0x35524b0;
    inline constexpr uintptr_t kLsWrapRva = 0x3d1370;
    inline constexpr uintptr_t kLsSetEnabledRva = 0x3d13e0;
    inline constexpr uint8_t kLsPrologue[16] = {
        0x48, 0x89, 0x74, 0x24, 0x20, 0x57, 0x48, 0x83,
        0xEC, 0x60, 0x48, 0x8B, 0xF9, 0x0F, 0xB6, 0xF2
    };
    inline constexpr uint8_t kLsWrapperCall[5] = { 0xE8, 0x1F, 0x00, 0x00, 0x00 };
    inline constexpr size_t kLsWrapperCallOff = 0x4c;
    inline constexpr uint64_t kLsRequestMs = 6300;   // ext MH_POP_MS: horn asks for LOADING
    inline constexpr uint64_t kHornMaxMs = 11000;    // ext MH_MAX_MS: envelope end
    inline constexpr uint64_t kLsWatchdogMs = 30000; // ext's own load watchdog

    inline constexpr uint8_t kOpRead = static_cast<uint8_t>(NetDaemonOp::kMapVoteRead);
    inline constexpr uint8_t kOpSend = static_cast<uint8_t>(NetDaemonOp::kMapVoteSend);
    inline constexpr uint8_t kOpReply = static_cast<uint8_t>(NetDaemonOp::kMapVoteReply);
    inline constexpr uint8_t kOpMetaRead = static_cast<uint8_t>(NetDaemonOp::kMetaRead);
    inline constexpr uint8_t kOpBoosterPick = static_cast<uint8_t>(NetDaemonOp::kBoosterPick);
    inline constexpr uint8_t kOpMetaReply = static_cast<uint8_t>(NetDaemonOp::kMetaReply);
    inline constexpr size_t  kTokenLen = 64;
    inline constexpr int     kReplyCap = 8192;
    // ext T2rRpc timeouts for 0xEA (read) and 0xEC (vote). The native call is
    // synchronous and bounded, so one try replaces the ext's three retries.
    inline constexpr int kReadConnMs = 1200, kReadIoMs = 2500, kReadReplyMs = 2500;
    inline constexpr int kSendConnMs = 2500, kSendIoMs = 3500, kSendReplyMs = 3500;
    inline constexpr int kMetaConnMs = 3000, kMetaIoMs = 3500, kMetaReplyMs = 4000;
    inline constexpr uint64_t kPushGapMs = 700;
    inline constexpr int kMaxPushes = 4;
    inline constexpr int kDbSettle = 3;   // ext DB_SETTLE: frames before a twin swap
    inline constexpr uint64_t kBoRetryMs = 900;   // ext bo_next
    inline constexpr uint64_t kMetaPollMs = 2500; // ext b_poll

    // The loading widget's double-buffered text (ext db_text_wd / DB_LOAD):
    // write the hidden twin on change, then swap it in after DB_SETTLE
    // frames so its font is built before it is shown.
    struct DbSlot {
        uint64_t a = 0, b = 0, hash = 0, at = 0;
        bool shownB = false, pending = false, fresh = true;
    };

    // Everything the vote / booster / loading page mutates. Reset() clears it.
    struct Runtime {
        core::Vote m;
        uint32_t version = 0;
        uint32_t lastVer = ~uint32_t{ 0 };
        uint32_t voteVer = 0;
        int stageShown = -1;
        int focus = -1;
        int lastSecs = -1;
        int loggedW = -1;
        int wantVote = -1;
        int voted = -1;
        int votedMap = -1;
        int voteMap = -1;             // the vote's winning map (was written into the lobby object)
        int resends = 0;
        int lv = -1, lvmap = -1;   // our last click: shown before the reply
        int promptKey = -1;
        bool sawVote = false, active = false, busy = false;
        uint64_t pushAt = 0, pollAt = 0, sendAt = 0, lastTop = 0;
        int pushes = 0;
        bool hSel = true, hLeft = true, hRight = true, hUp = true,
             hDown = true, hPrev = true, hNext = true;

        int timerMax = 0;
        bool timerShownB = false, timerPending = false;
        uint64_t timerAt = 0;
        char timerText[2][32]{};

        // stage 2: 0xE8 / 0xEE / 0xE9 booster state.
        core::Meta meta;
        bool metaHave = false;
        uint32_t metaVer = 0;
        int bfocus = 0, boN = 1, boIds[8]{};
        int boWant = -1;               // -1 none, 0 = Nothing, 1..7 = booster id
        int hintB = -1;
        uint64_t boNext = 0, bPoll = 0;
        int32_t bVer = -1;

        // booster title twin (the vote timer keeps its own twin above).
        bool boShownB = false, boPending = false;
        uint64_t boAt = 0;
        char boText[2][160]{};

        // stage 3: the engine's LoadingScreen is ours while `lsOwn` is 1
        // (2 = fading out), so the engine's own disable is swallowed until
        // the match intro / menu takes over.
        int lsOwn = 0;
        bool lsWant = false, lsSelf = false, lsTrampOnly = false;
        uint64_t lsReqAt = 0, lsTakeAt = 0, lsRelAt = 0;
        uint64_t lsTipAt = 0, lsDotsAt = 0, lsDoneTake = 0;
        uint64_t lsMetaTry = 0, lsMetaAt = 0;
        int lsTip = -1, lsRot = 0;
        char lsLastPic[64]{};
        core::Meta lsMeta;
        bool lsMetaHave = false;
        bool sawCd = false;            // ext horn's `saw_cd`: a flow stage was seen
        // Shared match-found horn t=0 for menu::sendoff (ext feature_match_horn's
        // `t0`). `hornScene` is sampled once at the trigger; 0 = unknown.
        uint64_t hornAt = 0;
        int hornScene = 0;

        DbSlot lsTipCatDb, lsTipDb, lsSpinDb;
    };

    // Process-lifetime state: a Reset must not drop the module base or the hook.
    struct Hooks {
        void* module = nullptr;
        SafetyHookInline ls;
        bool lsTried = false;
    };
    inline Hooks gHooks;

    inline Runtime g;

    bool Ask(uint8_t op, const uint8_t* payload, int plen,
                 char* reply, int cap, bool* sentOut = nullptr,
                 uint8_t expected = kOpReply);
    bool ClickHit(const core::Vote& m);
    bool LsTake(bool first, uint64_t now, uint64_t frame);
    int HornScene();
    int HoverBoosterRow();
    int HoverCell(const core::Vote& m);
    int LobbyMap() noexcept;
    int LobbyMatchState() noexcept;
    int TeamTab(const char* name);
    uint64_t HashText(const char* s);
    uint64_t LsRoot();
    uint64_t LsW(const char* rel);
    uint64_t W(const char* rel);
    uintptr_t ModuleBase();
    void Backdrop();
    void Bar(const char* rel, float x0, float x1, float y, float frac);
    void BoosterFill();
    void BoosterInput(bool sel);
    void BoosterRpc(uint64_t now);
    void BoosterSwap(uint64_t frame);
    void BoosterTimer(int secs, uint64_t frame);
    void BoosterTimerVisible(bool on);
    void Cell(const char* base, const char* pre, int k, int mi,
                  int votes, int pc, bool on, bool mine, bool grid);
    void ClanFill();
    void EnsureLsHook();
    void Fit(const char* rel, const char* text, float box, float pt);
    void Img(const char* rel, const char* path);
    void Input(const core::Vote& m);
    void LsDbText(DbSlot& slot, const char* aName, const char* bName,
                      const char* text, uint64_t frame);
    void LsEnable(bool on);
    void LsEnsureMeta(uint64_t now);
    void LsFill(int map, int tip, uint64_t frame);
    void LsForceOff();
    void LsImg(const char* rel, const char* path);
    void LsMix();
    void LsNoteMeta(uint64_t now);
    void LsRelease(const char* why, uint64_t now);
    void LsTick(uint64_t now, uint64_t frame, int phase, int sub);
    void LsTxt(const char* rel, const char* text);
    void LsVis(const char* rel, bool on);
    void PadHint();
    void Prompts(const core::Vote& m);
    void ResetRuntime();
    void Roster(const core::Vote& m, bool have, bool grid);
    void RpcTick(uint64_t now, int stage);
    void Scl(const char* rel, float sx, float sy);
    void StageFrame(int stage);
    void TimerSwap(uint64_t frame);
    void TimerText(int secs, uint64_t frame);
    void TimerVisible(bool on);
    void Txt(const char* rel, const char* text);
    void Vis(const char* rel, bool on);
    void VoteFill(const core::Vote& src, int focus);
    void __fastcall LsSetEnabledHook(void* inst, uint64_t on);

} // namespace net::ui::match_flow
