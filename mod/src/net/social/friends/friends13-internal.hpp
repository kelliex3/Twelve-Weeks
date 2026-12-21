#pragma once

// Shared seam of the friends13 split TUs.

// Native port of tools/ext/friends13.c -> the in-game FRIENDS / PARTY panel.
// The ext module is the behavioural reference; this is native C++ in the mod's idiom.

#include "net/social/friends/friends13.hpp"
#include "sid/sid.hpp"
#include "net/online/session/net-session.hpp"
#include "net/base/net-common.hpp"
#include "net/match/flow/match.hpp"

#include <winsock2.h>
#include <windows.h>

#include "log.hpp"          // TO1_LOG must precede engine/script.hpp (it uses it in a template)
#include "net-protocol.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/config/locale.hpp"
#include "engine/input/menu-input.hpp"
#include "engine/script/script.hpp"
#include "engine/input/text-input.hpp"
#include "engine/script/ui/widget.hpp"
#include "engine/core/config/window.hpp"
#include "net/online/daemon/daemon-rpc.hpp"
#include "net-account.hpp"
#include "net-gui2.hpp"
#include "net-matchmaking.hpp"
#include "chat/chat-core.hpp"
#include "net/chat/chat.hpp"
#include "loader/boot.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/online/daemon/clan-state.hpp"
#include "net/online/daemon/requeue.hpp"
#include "net/ui/settext/settext-core.hpp"
#include "net/ui/settext/settext-hook.hpp"
#include "net/ui/postmatch/postmatch-screens.hpp"
#include "notify.hpp"
#include "notice.hpp"
#include "net/social/friends/friends-state.hpp"
#include "net/social/clan/lobby-rows-core.hpp"
#include "net/social/ui/rank-badge.hpp"
#include "net/social/ui/search-rows.hpp"
#include "net/social/ui/search-rows-core.hpp"

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>


namespace net::friends13 {
    namespace detail {


    namespace {

        using social::Action;
        using social::Row;
        using social::RowKind;
        using social::State;
        namespace lcore = net::social::lobby_rows::core;
        namespace scrcore = net::social::search_rows::core;
        namespace search_rows = net::social::search_rows;

        constexpr int    kLeftRows = 6;
        constexpr int    kRightRows = 7;
        constexpr int    kMsgRows = 5;          // ext FM_NV: conversation tiles on screen
        constexpr int    kQuickN = 4;           // ext FM_NQ
        constexpr int    kToastN = 6;
        constexpr size_t kTokenLen = 64;
        constexpr size_t kArgMax = 480;         // ext FR_ARGMAX (S_MSG = "<id>\n<text>")
        constexpr size_t kMsgArg = 420;         // ext FM_MSG_ARG (the daemon's text cap)
        constexpr size_t kRepCap = 60000;       // ext: state + up to 24000 bytes of thread
        constexpr size_t kThreadAllowance = 24000;
        constexpr size_t kReqLen = 64 + 3 + kArgMax;
        constexpr int    kSubMsg = 13;          // S_MSG (not in social::Action)
        constexpr uint8_t kSubChat = static_cast<uint8_t>(NetDaemonChatSub::kSay); // S_CHAT, sub 14
        constexpr uint8_t kOpReq = static_cast<uint8_t>(NetDaemonOp::kFriendsRequest);
        constexpr uint8_t kOpRep = static_cast<uint8_t>(NetDaemonOp::kFriendsReply);
        constexpr uint64_t kFlagMs = 5000;
        constexpr uint64_t kActionCoolMs = 600;
        constexpr uint64_t kOpenCoolMs = 1200;
        constexpr uint64_t kAutoWindowMs = 8000;
        constexpr uint64_t kFakeSearchMs = 9000;
        constexpr float    kRankRes46 = 120.0f;   // ext RKB_RES46 (reserved badge width before a 46 pt name)
        constexpr float    kNamePivotX = 36.0f;   // authored pivot of a row's name widget
        constexpr float    kNamePivotY = 40.0f;

        enum ToastKind { kToastRequest, kToastInvite, kToastGood, kToastBad, kToastInfo };

        struct ToastItem {
            int kind = kToastInfo;
            char id[40]{};
            char name[36]{};
            char text[160]{};
            float secs = 0.0f;
            uint64_t readyAt = 0;
        };

        struct NetState {
            bool  have = false;
            int   ver = 0;
            int   fails = 0, okOnce = 0;
            uint64_t nextPoll = 0, okAt = 0;
            bool  actPending = false;
            int   actSub = 0;
            bool  actInflight = false;
            char  actArg[64]{};
            Action actCode = Action::None;
            int   nfBefore = 0;
            uint64_t tseen[32]{};
            int   ntseen = 0;
            char  msg[200]{};
            uint64_t msgUntil = 0;
            int   lastNf = 0, lastNi = 0, lastNm = 0, lastNpi = 0;

            // Private messages (sub 13 / 14): a queued send, the awaited reply and
            // the open conversation's thread. All arrays are bounded.
            bool  sendPending = false, sendInflight = false, fetch = false;
            char  with[40]{};
            char  wname[40]{};
            uint64_t selMs = 0;
            int   heldAtParse = 0;
            int   nth = 0;
            bool  haveThread = false;
            social::ThreadLine thread[social::kMaxThread]{};
            int   qf = 0;
            char  sendArg[kMsgArg]{};
        };

        struct PanelState {
            bool up = false, closing = false, dirty = true, typing = false;
            int  col = 0, foc[3]{}, off[3]{};
            int  blen = 0, caret = 0;
            char buf[40]{};
            uint64_t enterMs = 0, closeMs = 0, typMs = 0, editMs = 0;
            uint64_t backFrame = 0;
            uint64_t bsMs = 0;              // build-202 R-J9TL: last typing-key / backspace stamp

            // MESSAGES editor: the SAME Owner::Friends gate as `buf` above; at most
            // one of `typing` and `msgTyping` is ever true.
            bool  msgTyping = false;
            char  msgBuf[kMsgArg]{};
            int   msgLen = 0, msgCaret = 0, msgChars = 0;
            uint64_t msgEditMs = 0;
        };

        // One MESSAGES list entry: recent conversations first, then other friends.
        struct MsgEntry {
            char id[40]{}, name[36]{}, status[12]{}, text[132]{};
            int me = 0, unread = 0;
        };
        constexpr int kMsgEntries = 64;
        MsgEntry g_msgEntries[kMsgEntries]{};
        int      g_msgN = 0;

        // Hover boxes of the MESSAGES tiles / chip row / typing line (canvas-local).
        int  g_hvMsgQ = -1;
        bool g_hvMsgField = false;
        float g_qx[kQuickN]{}, g_qw[kQuickN]{};

        // Typed message state carried across the engine's Backspace page re-push.
        struct MsgHeld {
            bool valid = false, typing = false;
            int  col = 1, foc[3]{}, off[3]{}, caret = 0, chars = 0, qf = 0;
            char with[40]{}, wname[40]{}, buf[kMsgArg]{};
            int  len = 0;
            uint64_t typMs = 0;
        } g_msgHeld;
        bool g_fromPause = false;

        struct ToastState {
            int st = 0;                    // 0 idle, 1 in, 2 hold, 3 out
            ToastItem it;
            uint64_t t0 = 0, tOut = 0, cool = 0;
            float leftMs = 0.0f, totalMs = 0.0f;
            uint64_t last = 0;
            int off = -1, missing = 0;
            uint64_t gw = 0;               // ext T13.gw: the card group's handle
            int qa = -1, qx = -1, qb = -1; // ext T13.qa/qx/qb: quantised write dedup
            float fy = 0.0f, fn = 0.0f;    // ext GuFade's tFillY / tFillN alpha
            int   qfy = -1, qfn = -1;      // ext GuFade's quantised write dedup
            uint64_t gfMs = 0;             // ext g_gfMs: GuFade's last tick
            bool  hud = false;             // ext g_ft_hud: in-match HUD copy vs menu card
        };

        // ext friends13.c FT_* (the toast card's keyframes). build-202: the
        // in-match HUD copy slides from the right at FT_HY; the menu card is
        // bottom centre FT_MX/FT_MY and rises from below. Authored widget
        // position is not used; FtPlace() writes the pivot every time it shows.
        constexpr float kFtX = 2480.0f, kFtHudY = 1500.0f;
        constexpr float kFtMx = 1155.0f, kFtMy = 1690.0f;   // build-202 FT_MX / FT_MY
        constexpr float kFtW = 1240.0f, kFtH = 180.0f;
        constexpr float kFtInMs = 260.0f, kFtOutMs = 220.0f;

        struct MenuHeld {
            bool sel = false, up = false, down = false, left = false, right = false;
            bool back = false, prev = false, next = false, act = false;
        };

        // ext fr_lobby_* dedup state: the engine / winmm rewrites the lobby rows
        // every frame while searching, so a repeated write can make a text stop
        // drawing. Top changes and a session reset force one fresh pass.
        struct LobbyDecorState {
            uint64_t top = 0;
            int      shown = 0;
            char     count[24]{};
            char     name[lcore::kRows][48]{};
            lcore::Tab    tab[lcore::kRows]{};
            bool          party[lcore::kRows]{};
            bool          leader[lcore::kRows]{};
            lcore::Ready  ready[lcore::kRows]{};
            lcore::Status status[lcore::kRows]{};
            bool          seat[lcore::kRows]{};
            char          header[net::ui::settext::core::kTextCap]{};
            char          rankName[lcore::kRows][48]{};
            bool          rankMe[lcore::kRows]{};
            int           rankRole = 0;
            uint64_t      rankAt = 0;
            bool          forced = true;
        };

        State          g_state;
        NetState       g_net;
        PanelState     g_panel;
        ToastState     g_toast;
        ToastItem      g_queue[kToastN];
        int            g_queueN = 0;

        std::atomic<int> g_busy{ 0 }, g_have{ 0 };
        std::atomic<int> g_repLen{ 0 };
        uint8_t        g_job[kReqLen]{};
        int            g_jobN = 0;
        char           g_rep[kRepCap + 16]{};
        char           g_tok[kTokenLen + 1]{};

        int            g_off = -1, g_offChk = 0;
        MenuHeld       g_held;
        bool           g_hSel = false, g_hUp = false, g_hDown = false;
        bool           g_hLeft = false, g_hRight = false, g_hBack = false;
        bool           g_hPrev = false, g_hNext = false, g_hAct = false;
        bool           g_hP = false, g_hPadNext = false;
        uint64_t       g_repUp = 0, g_repDown = 0;
        bool           g_keyCur[256]{}, g_keyPrev[256]{};
        uint64_t       g_autoPush = 0, g_openAt = 0, g_lastMemberPress = 0;
        bool           g_armedOpen = false;

        // Click-to-nav (ext F13.hv_col / hv_row / hv_back / hv_sel / hv_act and g_clickEdge).
        // The left-button edge is sampled every frame in Tick() -- even while the panel is
        // closed -- so a button held across the page opening never counts as a click. The
        // hover boxes are the ext's pinned friends13_widgets.py canvas geometry, read through
        // the native engine::window::CursorCanvas (ext UiCursorCanvas). t2r-no-mouse-nav.txt
        // opts the whole mouse path out, like engine::widget::MouseOver's gate.
        bool           g_lbHeld = false, g_click = false;
        uint64_t       g_clickFrame = 0;          // ext F13.click_f (drop the click's menu-select)
        int            g_hvCol = -1, g_hvRow = -1;
        bool           g_hvBack = false, g_hvSel = false, g_hvAct = false;

        struct RecentLine { char text[300]{}; uint64_t at = 0; };
        RecentLine     g_recent[8];
        int            g_recentN = 0;
        LobbyDecorState g_lobbyDecor;

        // ---- helpers ----------------------------------------------------------------



        // notice.c kind-'p' lines carrying a private message show at once (and ask
        // for the state immediately); requests / invites give way to their card.





        // ext UiText / UiVisible / WScale on a page-relative path. A missing widget
        // resolves to 0 and every write is inert, which is the honest gate for the
        // widget definitions that live in tools/features/friends13_widgets.py.





        // ext GuRep: menu edge + key repeat (400 ms then 110 ms).

        // ---- plain / card toasts -----------------------------------------------------






        // ext FtP: "anim-group.frToast.<leaf>" (a rotating static buffer like the
        // ext's 4-slot one; every caller consumes the returned pointer immediately).


        // ext FtCursor: the cursor relative to the card's RESTING place (its pivot
        // slides during the tween, but hover is measured against the final spot).

        // build-202 ft_place: d = slide offset (0 = resting). HUD copy slides
        // from the right at kFtX/kFtHudY; menu card rises from below at kFtMx/kFtMy.

        // ext FtFill: fill every leaf of the card once (on show / page rebuild).
        // The widget leaves are tKick / tName / tSub / tInfo / tAc0..4 / tIc /
        // tKe[YN] / tKt[YN] / tLb[YN] / tMore / tBar (friends13_widgets.py).




        // ---- RPC --------------------------------------------------------------------





        // ---- MESSAGES: list, editor, thread, quick replies ----------------------------
        // ext friends13_widgets.py "msg" group geometry (canvas units, group-local).
        constexpr float kMsgX = 148.0f, kMsgW = 1676.0f;
        constexpr float kMsgYTop = 470.0f, kMsgYLow = 760.0f;
        constexpr float kMsgTy = 54.0f, kMsgTdy = 146.0f;
        constexpr float kMsgTw = 560.0f, kMsgTh = 130.0f;
        constexpr float kMsgPx = 600.0f, kMsgPw = 1076.0f;
        constexpr float kMsgQy = 752.0f, kMsgQh = 46.0f, kMsgQGap = 16.0f;
        constexpr float kMsgQpt = 30.0f;
        constexpr float kMsgFy = 826.0f, kMsgFh = 96.0f;
        constexpr float kMsgFpt = 39.0f;







        // The message editor: same Owner::Friends gate as the ADD-name field. All
        // moves stay on UTF-8 boundaries; no editor-specific keyboard hook exists.












        // Tab / Q / E / LB / RB cycle PARTY (if any) -> FRIENDS -> MESSAGES (if any).

        // ---- panel ------------------------------------------------------------------





        // ext FrScan: hit-test the panel's rows and footer prompts in the 3840x2160
        // canvas. The boxes are pinned to friends13_widgets.py (ext FR_NL=6 /
        // FR_RROWS=7 -- the same rows Fill() draws); no widget lookup is needed, so a
        // missing GUI pak only hides the highlight, it never faults. A right-list row
        // scrolled out of the window is not hoverable (ext's off[1] + row >= rows).


        // The ext's status-line key hints. They switch with the active editor /
        // column and with pad mode; a widget missing from the GUI pak stays inert.

        // Footer prompts: MESSAGES sends a picked quick reply instead of
        // reusing a friend row's action (ext fr_screen's col == 2 branch).





        // ---- text entry -------------------------------------------------------------




        // ---- party rule -------------------------------------------------------------



        // The daemon snapshot gives us the party state, ready bits and the leader's
        // search flag, so the follow rule itself is native; PartyStatus() maps the
        // ext's raw session byte onto net::matchmaking::State for that rule. The
        // lobby decorations below use the raw engine byte directly, exactly like
        // fr_lobby_*, and read the SEARCHING rows from the shared settext mirror.






        // ext fr_lobby_party_rows: before FIND MATCH the lobby lists our party
        // mates in rows 1.. and the header reads "n / 8". Searching / matched
        // rows belong to winmm, so a disappearing party only clears them on a
        // menu state (and never blinks out a live search).



        // ext fr_lobby_names: only a MATCH FOUND roster rewrites the name labels;
        // the engine owns them while searching (the settext hook cuts the daemon's
        // [T1] / [T2] suffixes from that same write).





        // Full native twin of ext fr_button_tick's lobby writers. The ext is
        // authoritative while loaded; without it the raw engine session byte,
        // the read-only roster and the shared SEARCHING text mirror drive every
        // row. Missing widgets stay inert (UiText / UiVisible resolve to 0).



    } // namespace

    // ---- public API ----------------------------------------------------------------

    // ---- cross-TU functions -----------------------------------------------------
    const char* Tr(const char* en, const char* pl);
    uint64_t Now();
    bool Pl();
    bool IsMessageLine(const char* t);
    void Sfx(const char* name);
    uint64_t PageId(const char* page);
    bool FeatureEnabled();
    bool ToastCardEnabled();
    void UiText(const char* path, const char* text);
    void UiVisible(const char* path, bool on);
    void UiAlpha(const char* path, float a);
    void Fit(const char* path, const char* text, float box, float pt);
    uint64_t PageId(const char* page);
    void PushPage(const char* page);
    void PopPage();
    void SampleKeys();
    bool KeyHeld(int vk);
    bool KeyEdge(int vk);
    void SampleMenu();
    bool MenuEdge(bool now, bool& held);
    bool Repeat(bool down, bool& held, uint64_t& next, uint64_t now);
    static float itMs(float secs);
    void QueueAction(Action code, int sub, const char* arg);
    void PlainToast(const char* text, float secs);
    void FtPush(int kind, const char* id, const char* name, const char* text, float secs, uint64_t delayMs);
    bool FtActionable(int kind);
    bool FtPending(const ToastItem& it);
    const char* FtP(const char* leaf);
    float FtEase(float k);
    bool FtCursor(float& rx, float& ry);
    void FtPlace(uint64_t gw, float d);
    void FtCardFill();
    void FtTick(uint64_t now, bool panelUp, bool menuVisible, bool hud);
    uint64_t Hash(const char* kind, const char* id);
    bool SeenBefore(uint64_t h);
    bool Noted(const char* name);
    void ToastNewRequests(const State* d, bool panelUp);
    DWORD WINAPI Worker(LPVOID);
    bool Start(int sub, const char* arg);
    void Msg(const char* text, bool good);
    void QueueAction(Action code, int sub, const char* arg);
    void NetTick(uint64_t now, bool panelUp, bool menuOk);
    bool MsgAvail();
    bool MsgShown(float* my);
    int MsgListBuild();
    int MsgFind(const char* id);
    void MsgWindow(int n);
    void MsgAge(int age, char* out, size_t n);
    bool MsgAllowed(uint32_t cp);
    int MsgPrevCh(int i);
    int MsgNextCh(int i);
    void MsgCut(int from, int to);
    void MsgPut(uint32_t cp);
    void MsgPaste();
    void MsgTypingStart();
    void MsgTypingStop();
    const char* Quick(int k, bool shown);
    void MsgSend(const char* text);
    void MsgSendTyped();
    void MsgTypingTick(uint64_t now);
    void MsgHoldForBack();
    void MsgRestoreAfterBack();
    void MsgPick(int idx);
    void MsgOpenId(const char* id);
    void MsgField(uint64_t now);
    void MsgFill();
    void MsgInput(bool sel, bool up, bool down, bool left, bool right, int wheel, bool click, bool act);
    int LeftN();
    int ColStep(int dir);
    int LeftN();
    void RowPath(char* out, size_t n, int col, int i, const char* leaf);
    void SetRow(int col, int i, bool vis, int tone, const char* name, const char* st, const char* tag, const char* ac, bool foc, bool hov, bool playerRow = true, bool mine = false);
    void Window(int n);
    int RightRows(Row* r);
    void ScanHover(int ln, int nr);
    Action RowPrimary(int col, const Row* rows, int nr);
    Action RowSecondary(int col, const Row* rows, int nr);
    void KeyHints();
    void FooterPrompts(const Row* rows, int nr);
    void Fill();
    Action RowPrimary(int col, const Row* rows, int nr);
    Action RowSecondary(int col, const Row* rows, int nr);
    void PageAlpha(float f);
    void Enter();
    void Close();
    void Edited();
    int PrevCh(int i);
    int NextCh(int i);
    void Cut(int from, int to);
    bool Allowed(unsigned char c);
    void Insert(const char* t, int n);
    int VkChar(int vk, bool shift);
    void Paste();
    void TypingTick(uint64_t now);
    void TypingStart();
    void TypingStop();
    void SendTyped();
    void Do(Action code, int col, int idx, const Row* rows, int nr);
    void PageTick(uint64_t now, uint64_t top);
    bool InPartyState();
    bool IsMemberState();
    bool ReadyState();
    bool GateSearch();
    void NoteAutoPushState();
    void ReadyPress();
    int PartyStatus();
    bool MenuVisible();
    void PartyTick(uint64_t now, uint64_t top, uint64_t pMain);
    void LobbyPath(char* out, size_t cap, int row, const char* leaf);
    void CopyRowName(char* dst, size_t cap, const char* src);
    bool SameRowName(const char* a, const char* b);
    void LobbyPartyRows(int st, bool force);
    void WriteLobbyTabs(const lcore::Tab tabs[lcore::kRows], bool force);
    void LobbyTabs(int st, uint64_t top, int found, const bool enemy[], bool lobby, bool force);
    void LobbyNames(int found, const int idx[], bool force);
    void LobbyRanks(int used, const char names[lcore::kRows][48], const bool me[lcore::kRows], uint64_t now, bool force);
    const char* LobbyStatusText(lcore::Status st, char* out, size_t cap);
    void LobbyHeader(bool lobby, int left, bool force);
    void LobbyMarks(int st, int found, bool lobby, int left, const char names[lcore::kRows][48], const bool me[lcore::kRows], int used, bool force);
    void LobbyDecorations(uint64_t top);
    void ButtonTick(uint64_t now);
    void ButtonDecorations(uint64_t top);

    } // namespace detail
} // namespace net::friends13
