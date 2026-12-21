// Native owner of tools/ext/report.c. See report.hpp for seams + inert gaps.

#include "engine/input/pad/pad.hpp"
#include "engine/core/config/window.hpp"
#include "net/match/player/net-player.hpp"
#include "engine/core/time/frame.hpp"
#include "net/online/daemon/report/report.hpp"
#include "net/online/daemon/report/report-core.hpp"

#include "loader/boot.hpp"
#include "log.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/ui/widget.hpp"
#include "net/base/net-account.hpp"
#include "net/online/daemon/daemon-rpc.hpp"
#include "net/protocol/net-protocol.hpp"
#include "net/ui/notice/notify.hpp"

#include <winsock2.h>
#include <windows.h>

#include <atomic>
#include <cstdio>
#include <cstring>
#include <string>

#pragma pack(push, 1)
// The daemon frame: [u16 len][u8 op].
struct FrameHeader {
    uint16_t len;
    uint8_t  op;
};
// The 0xD4 report request body (after the header): the token, the menu bytes,
// the match id, then the u16 text length and the text.
struct ReportReq {
    char     token[64];              // kTokenLen
    uint8_t  one;                   // = 1
    uint8_t  bits;                  // the reason bits
    uint8_t  slot;                  // the reported slot
    uint8_t  mid[16];                // core::kMidLen
};
#pragma pack(pop)
static_assert(sizeof(FrameHeader) == 3, "report frame");


namespace net::report {

    namespace {
        namespace core = net::report::core;

        constexpr size_t kTokenLen = 64;
        constexpr int kMaxPayload = 64 + 1 + 1 + 1 + core::kMidLen + 2 + core::kMaxTextWire;

        enum Phase { kForm = 0, kSending = 1, kSent = 2 };

        struct State {
            bool open = false, shown = false;
            int  phase = kForm;
            int  focus = 0, reason = -1, ci = 0, ncand = 0;
            char cand[8][48] = {};
            char field[core::kMaxText + 1] = {};
            int  fieldLen = 0;
            char err[128] = {}, msg[256] = {};
            uint64_t t0 = 0, blockUntil = 0;
        } g;

        std::atomic<int> g_busy{0};
        std::atomic<int> g_res{0};   // 0 none, 1 sent, 2 refused/failed
        char g_wname[48] = {}, g_wtext[640] = {}, g_wmsg[128] = {};
        uint8_t g_wbits = 0;

        bool Off() { return engine::flag::Present("t2r-no-report.txt"); }

        void Say(uint64_t w, const char* t) { if (w) engine::widget::SetText(w, t); }
        void Vis(uint64_t w, bool on) { if (w) engine::widget::Visible(w, on); }

        // Guarded; missing widget pak => inert.
        uint64_t Find(const char* rel)
        {
#ifdef TO1_REPORT_WIDGETS
            return engine::widget::Page(rel);
#else
            (void)rel; return 0;   // generated `anim-group.rpBox` pak not in-tree
#endif
        }

        // ---- daemon worker: 0xD6 -> 0xD7, then 0xD4 -> 0xD5 ---------------
        DWORD WINAPI Worker(LPVOID)
        {
            int slot = -1; bool ok = false; char why[96] = "no answer";
            char mid[core::kMidLen + 1] = {0};
            char tok[kTokenLen + 1] = {0};
            const char* token = net::account::Token();
            sockaddr_in a{};

            if (!token || std::strlen(token) < kTokenLen) {
                std::snprintf(why, sizeof why, "no token");
            } else if (!net::daemon::Addr(&a)) {
                std::snprintf(why, sizeof why, "no answer");
            } else {
                std::memcpy(tok, token, kTokenLen);
                // 1. who was in our matches; find the named player
                {
                    uint8_t fr[3 + kTokenLen];
                    auto* fh = reinterpret_cast<FrameHeader*>(fr);
                    fh->len = static_cast<uint16_t>(kTokenLen + 1);
                    fh->op = static_cast<uint8_t>(NetDaemonOp::kReportListReq); // 0xD6
                    std::memcpy(fr + sizeof(FrameHeader), tok, kTokenLen);
                    char rep[65536];
                    int got = net::daemon::Rpc(a, fr, 3 + kTokenLen, rep,
                        static_cast<int>(sizeof rep) - 1, 2500, 2500, 4000, nullptr);
                    const auto* rh = reinterpret_cast<const FrameHeader*>(rep);
                    int ln = got >= 3 ? static_cast<int>(rh->len) : 0;
                    if (ln >= 1 && got >= ln + 2
                        && rh->op
                            == static_cast<uint8_t>(NetDaemonOp::kReportListRep)
                        && ln + 2 < static_cast<int>(sizeof rep)) {
                        rep[ln + 2] = 0;
                        net::daemon::MarkAlive();
                        int nm = 0, np = 0;
                        if (!core::ParseMatchList(rep + 3, g_wname, mid, slot, &nm, &np)) {
                            std::snprintf(why, sizeof why, "not listed"); slot = -1;
                        }
                    }
                }
                // 2. the report
                if (slot >= 0 && slot < 256) {
                    int tl = static_cast<int>(std::strlen(g_wtext));
                    if (tl > core::kMaxTextWire) tl = core::kMaxTextWire;
                    const int pay = core::PayloadLen(tl);
                    uint8_t fr[3 + kMaxPayload];
                    int n = pay + 1;
                    auto* fh2 = reinterpret_cast<FrameHeader*>(fr);
                    fh2->len = static_cast<uint16_t>(n);
                    fh2->op = static_cast<uint8_t>(NetDaemonOp::kReportReq); // 0xD4
                    auto* rq = reinterpret_cast<ReportReq*>(fr + sizeof(FrameHeader));
                    std::memcpy(rq->token, tok, kTokenLen);
                    rq->one = 1; rq->bits = g_wbits;
                    rq->slot = static_cast<uint8_t>(slot);
                    std::memcpy(rq->mid, mid, core::kMidLen);
                    auto* tlw = reinterpret_cast<uint16_t*>(rq->mid + core::kMidLen);
                    *tlw = static_cast<uint16_t>(tl);
                    std::memcpy(reinterpret_cast<uint8_t*>(tlw) + 2, g_wtext, (size_t)tl);
                    char rep[512];
                    int got = net::daemon::Rpc(a, fr, 3 + pay, rep, sizeof rep - 1, 2500, 2500, 4000, nullptr);
                    const auto* rh = reinterpret_cast<const FrameHeader*>(rep);
                    int ln = got >= 3 ? static_cast<int>(rh->len) : 0;
                    if (ln >= 1 && got >= ln + 2
                        && rh->op
                            == static_cast<uint8_t>(NetDaemonOp::kReportRep)
                        && ln < 500) {
                        rep[ln + 2] = 0; net::daemon::MarkAlive();
                        int okf = 0; char codeOrErr[96];
                        core::ParseReportReply(rep + 3, okf, codeOrErr, sizeof codeOrErr);
                        if (okf) { ok = true; std::snprintf(why, sizeof why, "%s", codeOrErr); }
                        else std::snprintf(why, sizeof why, "%s", codeOrErr[0] ? codeOrErr : rep + sizeof(FrameHeader));
                    }
                }
            }
            std::snprintf(g_wmsg, sizeof g_wmsg, "%s", why);
            g_res.store(ok ? 1 : 2);
            g_busy.store(0);
            return 0;
        }
    } // namespace

    bool Active() { return g.open; }
    bool Gate() { return g.open && g.shown; }
    bool Busy() { return g_busy.load() != 0; }
    int  LastResult() { return g_res.load(); }
    const char* LastMessage() { return g_wmsg; }

    void Open(const char* name)
    {
        if (Off()) return;
        if (g.open) return;
        // g_rp.cand sourcing (sbteam/rankbadge g_rkb_sbn/g_rkb_sbw + mfnr_is_me)
        // has no native accessor here; seed with the requested name when given.
        g.ncand = 0;
        // mfnr_is_me: never offer ourselves (the local player's name)
        const NetPlayer* me = NetPlayers::Local();
        const bool isMe = name && me && me->name[0] && std::strcmp(name, me->name) == 0;
        if (name && name[0] && !isMe && core::RowOk(name, false)) {
            std::snprintf(g.cand[0], 48, "%s", name); g.ncand = 1;
        }
        if (!g.ncand) return;   // nothing to pick -> don't open (ext)
        g.open = true; g.shown = false; g.phase = kForm;
        g.focus = core::kReasons; g.reason = -1; g.ci = 0;
        g.field[0] = 0; g.fieldLen = 0; g.err[0] = g.msg[0] = 0;
        g.t0 = engine::frame::Ms(); g.blockUntil = 0;
        // engine::text_input::Owner::Report has no member; typing gate scaffolded.
        // g_kt_on raw key-catcher install (gearup13 kt_raw_install): no native seam here.
    }

    void Close(const char* why)
    {
        if (!g.open) return;
        g.open = false; g.shown = false;
        g.blockUntil = engine::frame::Ms() + 400;
        Vis(Find("anim-group.rpBox"), false);
        TO1_LOG("report: box closed (%s)\n", why ? why : "");
    }

    bool Send()
    {
        if (Off()) return false;
        if (g.ci < 0 || g.ci >= g.ncand || !core::ValidReason(g.reason)) return false;
        int expected = 0;
        if (!g_busy.compare_exchange_strong(expected, 1)) return false;
        std::snprintf(g_wname, sizeof g_wname, "%s", g.cand[g.ci]);
        char wrapped[core::kMaxTextWire + 16];
        // ext caps wire text at kMaxTextWire; UI field at kMaxText.
        int tl = g.fieldLen; if (tl > core::kMaxText) tl = core::kMaxText;
        std::string tmp(g.field, (size_t)tl);
        core::WrapText(g.reason, tmp.c_str(), wrapped, sizeof wrapped);
        std::snprintf(g_wtext, sizeof g_wtext, "%s", wrapped);
        if (std::strlen(g_wtext) > core::kMaxTextWire) g_wtext[core::kMaxTextWire] = 0;
        g_wbits = core::kBits[g.reason];
        g_res.store(0);
        HANDLE h = ::CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
        if (!h) { g_busy.store(0); return false; }
        ::CloseHandle(h);
        TO1_LOG("report: sending '%s' (%s)\n", g_wname, core::kTag[g.reason]);
        g.phase = kSending;
        return true;
    }

    void Tick(uint64_t now)
    {
        (void)now;
        if (Off()) return;
        if (!g.open) return;

        const int r = g_res.exchange(0);
        if (r == 1 || r == 2) {
            g.phase = kSent;
            const char* line = core::WhyText(g_wmsg);
            std::snprintf(g.msg, sizeof g.msg, "%s", r == 1 ? (g_wmsg[0] ? g_wmsg : "REPORT SENT.") : line);
            net::notify::Push(r == 1 ? net::notify::NTF_INFO : net::notify::NTF_WARN,
                g.msg, 4.0f);
        }

        // input through the engine seams (the ext's raw key-catcher)
        static bool pUp, pDown, pLeft, pRight, pOk, pBack;
        const bool up    = ::engine::window::KeyDown(VK_UP);
        const bool down  = ::engine::window::KeyDown(VK_DOWN);
        const bool left  = ::engine::window::KeyDown(VK_LEFT);
        const bool right = ::engine::window::KeyDown(VK_RIGHT);
        const bool ok    = ::engine::window::KeyDown(VK_RETURN) || ::engine::pad::Held("interact");
        const bool back  = ::engine::window::KeyDown(VK_ESCAPE);
        const bool eUp = up && !pUp, eDown = down && !pDown, eLeft = left && !pLeft,
                   eRight = right && !pRight, eOk = ok && !pOk, eBack = back && !pBack;
        pUp = up; pDown = down; pLeft = left; pRight = right; pOk = ok; pBack = back;

        if (eBack) { Close("esc"); return; }
        if (eUp || eDown)
            g.focus = g.focus == core::kReasons ? 0 : core::kReasons;   // 0 = the text field
        if (g.focus == core::kReasons) {
            int max = 0;
            while (max < 32 && core::ValidReason(max + 1)) ++max;
            if (max > 0) {
                if (eLeft)  g.reason = g.reason <= 0 ? max - 1 : g.reason - 1;
                if (eRight) g.reason = (g.reason + 1) % max;
            }
        }
        if (eOk && g.focus == core::kReasons) {
            if (g.reason < 0) g.reason = 1;
            else { Send(); return; }
        }

        // guarded widget scaffolding (inert without generated pak)
        const uint64_t box = Find("anim-group.rpBox");
        if (box) { Vis(box, true); g.shown = true; Say(Find("anim-group.rpBox.rpTitle"), g.phase == kSent ? "REPORT SENT" : "REPORT PLAYER"); }
    }

    void Reset()
    {
        g = State{};
        g_busy.store(0); g_res.store(0);
        g_wname[0] = g_wtext[0] = g_wmsg[0] = 0; g_wbits = 0;
    }

} // namespace net::report
