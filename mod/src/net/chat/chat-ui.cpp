// chat-ui.cpp - the chat's presentation: the HUD box, the ESC-menu block and
// the MP / FIND MATCH panel, with their flicker-free twin leaves.
//
// Part of the chat port. Split from chat.cpp; the shared state is in
// chat-internal.hpp.

#include "net/chat/chat-internal.hpp"
#include "net/chat/chat.hpp"

#include "net/match/flow/match.hpp"
#include "net-protocol.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/config/locale.hpp"
#include "engine/input/text-input.hpp"
#include "engine/script/ui/widget.hpp"
#include "engine/core/config/window.hpp"
#include "net/online/daemon/report/report.hpp"
#include "net/social/friends/friends13.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace net::chat::detail {

    using core::Channel;
    using core::kLineBytes;

    constexpr uint64_t kIdleMs = 8000;
    constexpr uint64_t kFadeMs = 600;
    constexpr float    kFit    = 0.94f;

        // ---- flicker-free text leaves (ext chtw_t, overlapped swap) ------------------------
        void SetTextSafe(uint64_t w, const char* s)
        {
            if (w) engine::widget::SetText(w, s && *s ? s : " ");  // an empty write leaves the old text
        }

        class Twin {
        public:
            void Bind(uint64_t a, uint64_t b, const char* init, bool visible, int lead)
            {
                m_a = a; m_b = b; m_vis = visible; m_lead = lead;
                m_shb = m_pend = false;
                m_at = 0;
                std::snprintf(m_want, sizeof m_want, "%s", init ? init : "");
                SetTextSafe(a, m_want);
                if (b) SetTextSafe(b, m_want);
                Show();
            }
            uint64_t A() const { return m_a; }
            uint64_t B() const { return m_b; }
            bool Has() const { return m_a != 0; }

            void Text(const char* s)
            {
                if (!m_a || !s || !std::strcmp(m_want, s)) return;
                std::snprintf(m_want, sizeof m_want, "%s", s);
                if (!m_b) { SetTextSafe(m_a, m_want); return; }
                if (!m_pend) Write();
            }
            void Visible(bool on)
            {
                if (!m_a || m_vis == on) return;
                m_vis = on;
                Show();
            }
            void Tick()
            {
                if (!m_a || !m_b || !m_pend
                    || engine::frame::Count() - m_at < static_cast<uint64_t>(m_lead)) return;
                m_pend = false;
                m_shb = !m_shb;
                Show();
                if (std::strcmp(m_want, m_written)) Write();
            }
            void Reset() { *this = Twin{}; }

        private:
            void Show()
            {
                if (!m_a) return;
                if (!m_b) { engine::widget::Visible(m_a, m_vis); return; }
                engine::widget::Visible(m_shb ? m_b : m_a, m_vis);
                engine::widget::Visible(m_shb ? m_a : m_b, m_vis && m_pend);
            }
            void Write()
            {
                SetTextSafe(m_shb ? m_a : m_b, m_want);
                std::snprintf(m_written, sizeof m_written, "%s", m_want);
                m_pend = true;
                m_at = engine::frame::Count();
                Show();
            }
            uint64_t m_a = 0, m_b = 0, m_at = 0;
            bool     m_shb = false, m_pend = false, m_vis = true;
            int      m_lead = 2;
            char     m_want[kRowBytes]{}, m_written[kRowBytes]{};
        };

        // ---- HUD leaves -------------------------------------------------------------------
        enum HLeaf {
            kBox, kBg, kBgI, kLbl, kT0, kT1, kT2, kU0, kU1, kU2,
            kL0, kL1, kL2, kL3, kL4, kFld, kFu0, kFu1, kFu2, kFtx, kFch, kHint, kIdl, kN
        };
        const char* const kHLeaf[kN] = {
            nullptr, "chBg", "chBgI", "chLbl", "chT0", "chT1", "chT2", "chU0", "chU1", "chU2",
            "chL0", "chL1", "chL2", "chL3", "chL4", "chFld", "chFu0", "chFu1", "chFu2",
            "chFtx", "chFch", "chHint", "chIdl"
        };

        uint64_t g_hudLeaf[kN]{};
        Twin     g_hudTwin[kN];
        bool     g_hudResolved = false;
        bool     IsTwin(int i) { return (i >= kL0 && i <= kL4) || i == kFtx; }

        uint64_t HudLeaf(const char* base, const char* leaf)
        {
            char rel[96];
            if (leaf) std::snprintf(rel, sizeof rel, "%s.%s", base, leaf);
            else      std::snprintf(rel, sizeof rel, "%s", base);
            uint64_t w = engine::widget::Hud(rel);
            if (w) return w;
            // Older widget paks had the box under currency-hud. Both resolve through
            // the shared seam; neither is written when the definitions are absent.
            if (leaf) std::snprintf(rel, sizeof rel, "chatHud.chatBox.%s", leaf);
            else      std::snprintf(rel, sizeof rel, "chatHud.chatBox");
            return engine::widget::Hud(rel);
        }

        void ResolveHud()
        {
            if (g_hudResolved) return;
            uint64_t box = engine::widget::Hud("t2rChat.chatBox");
            const char* base = "t2rChat.chatBox";
            if (!box) {
                box = engine::widget::Hud("chatHud.chatBox");
                base = "chatHud.chatBox";
            }
            if (!box) return;
            g_hudLeaf[kBox] = box;
            for (int i = 1; i < kN; i++) {
                g_hudLeaf[i] = HudLeaf(base, kHLeaf[i]);
                if (!g_hudLeaf[i] || !IsTwin(i)) continue;
                char twin[96];
                std::snprintf(twin, sizeof twin, "%sB", kHLeaf[i]);
                g_hudTwin[i].Bind(g_hudLeaf[i], HudLeaf(base, twin), "", false, 2);
            }
            g_hudResolved = true;
        }

        void HudText(int i, const char* s)
        {
            if (!g_hudLeaf[i]) return;
            if (IsTwin(i)) { g_hudTwin[i].Text(s); return; }
            engine::widget::SetText(g_hudLeaf[i], s && *s ? s : " ");
        }

        void HudVisible(int i, bool on)
        {
            if (!g_hudLeaf[i]) return;
            if (IsTwin(i)) g_hudTwin[i].Visible(on);
            else engine::widget::Visible(g_hudLeaf[i], on);
        }

        constexpr float kHLinePt = 40.0f, kHLineW = 1012.0f;
        constexpr float kHFldX = 36.0f, kHChR = 1040.0f, kHChPt = 28.0f;
        constexpr float kHTabsR = 1044.0f, kHTabPt = 30.0f, kHTabY = 44.0f;
        constexpr float kHUnderY = 70.0f, kHChGap = 28.0f, kHRuleW = 200.0f;
        constexpr float kHRowY0 = 116.0f, kHRowDy = 62.0f, kHIdleDy = 36.0f;

        float FieldWidth(float x0, float nameRight, float namePt, int tab)
        {
            const float w = nameRight - Width(TabName(tab), namePt) - kHChGap - x0;
            return w > 0.0f ? w : 0.0f;
        }

        void HudTick(uint64_t now, bool show)
        {
            if (!show) {
                if (g_hudLeaf[kBox]) HudVisible(kBox, false);
                return;
            }
            ResolveHud();
            if (!g_hudLeaf[kBox]) return;
            for (int i = kL0; i < kN; i++) if (IsTwin(i)) g_hudTwin[i].Tick();

            const bool typing = g_ed.on && g_where == 1;
            const int tab = g_store.tab;
            const uint64_t age = g_store.lastMs[tab] ? now - g_store.lastMs[tab] : ~0ULL;
            float a = typing ? 1.0f
                : age < kIdleMs ? 1.0f
                : age < kIdleMs + kFadeMs ? 1.0f - static_cast<float>(age - kIdleMs) / static_cast<float>(kFadeMs)
                : 0.0f;
            if (!typing && !g_store.n[tab]) a = 0.0f;
            const int q = static_cast<int>(a * 20.0f + 0.5f);
            engine::widget::Alpha(g_hudLeaf[kBox], q / 20.0f);
            HudVisible(kBox, q > 0);
            if (q <= 0) return;

            for (int i = kBg; i < kN; i++) {
                bool on = true;
                if (i == kBgI || i == kIdl) on = !typing;
                else if (i == kBg || i == kLbl || (i >= kT0 && i <= kT2)
                      || i == kFld || i == kFtx || i == kFch || i == kHint) on = typing;
                else if (i >= kU0 && i <= kU2) on = typing && i - kU0 == tab;
                else if (i >= kFu0 && i <= kFu2) on = typing && i - kFu0 == tab;
                else if (i == kL0 || i == kL1) on = typing;
                HudVisible(i, on);
            }

            const int nl = typing ? 5 : 3;
            Row rows[5];
            {   // scrolled back g_scroll rows while typing; clamps g_scroll to what the tab holds
                const int off = TabRowsOff(tab, kHLineW * kFit, kHLinePt, rows + 5 - nl, nl, typing ? g_scroll : 0);
                if (typing) g_scroll = off;
            }
            for (int k = 2; k < 5; k++) {
                const float y = kHRowY0 + kHRowDy * static_cast<float>(k)
                    + (typing ? 0.0f : kHIdleDy);
                if (g_hudTwin[kL0 + k].A()) engine::widget::Pivot(g_hudTwin[kL0 + k].A(), 32.0f, y);
                if (g_hudTwin[kL0 + k].B()) engine::widget::Pivot(g_hudTwin[kL0 + k].B(), 32.0f, y);
            }
            for (int k = 0; k < 5; k++) HudText(kL0 + k, k < 5 - nl ? "" : rows[k]);

            if (typing) {
                char names[kTabCount][96];
                TabsText(names);
                float x[kTabCount], w[kTabCount];
                TabsPack(names, kHTabsR, kHTabPt, x, w);
                for (int c = 0; c < kTabCount; c++) {
                    HudText(kT0 + c, names[c]);
                    if (g_hudLeaf[kT0 + c]) engine::widget::Pivot(g_hudLeaf[kT0 + c], x[c], kHTabY);
                }
                if (g_hudLeaf[kU0 + tab]) {
                    const float px = x[tab] - Width(names[tab], kHTabPt);
                    engine::widget::Pivot(g_hudLeaf[kU0 + tab], px, kHUnderY);
                    engine::widget::Scale(g_hudLeaf[kU0 + tab], w[tab] / kHRuleW, 1.0f);
                }
                HudText(kLbl, Pl() ? "CZAT" : "CHAT");
                char ed[kLineBytes + 96];
                EditorView(ed, sizeof ed, now,
                    FieldWidth(kHFldX, kHChR, kHChPt, tab), kHLinePt);
                HudText(kFtx, ed);
                char b[kRowBytes];
                std::snprintf(b, sizeof b, "<font color=%c%s%c>%s</font>",
                    34, kCol[tab], 34, TabName(tab));
                HudText(kFch, b);
                HudText(kHint, Pl()
                    ? "<font color=\"#E8E8E8\">ENTER</font> WYŚLIJ      <font color=\"#E8E8E8\">TAB</font> ZMIEŃ KANAŁ      <font color=\"#E8E8E8\">ESC</font> ZAMKNIJ"
                    : "<font color=\"#E8E8E8\">ENTER</font> SEND      <font color=\"#E8E8E8\">TAB</font> SWITCH TAB      <font color=\"#E8E8E8\">ESC</font> CLOSE");
            } else {
                char b[kRowBytes];
                std::snprintf(b, sizeof b, "<font color=%c%s%c>%s</font>",
                    34, kCol[tab], 34, TabName(tab));
                HudText(kIdl, b);
            }
        }

        // ---- ESC menu block ---------------------------------------------------------------
        constexpr float kPTabR = 1060.0f, kPTabPt = 25.5f, kPTabY = 30.0f;
        constexpr float kPUnderY = 58.0f, kPLinePt = 31.5f, kPLineW = 1004.0f;
        constexpr float kPFldPt = 27.0f, kPFldX = 34.0f, kPChR = 1034.0f, kPChPt = 24.0f;

        uint64_t g_pauseGrp = 0;
        Twin     g_pauseTwin[5];
        unsigned g_pauseUiGen = 0;

        void PageText(const char* rel, const char* s)
        {
            const uint64_t w = engine::widget::Page(rel);
            if (w) engine::widget::SetText(w, s && *s ? s : " ");
        }
        void PageVisible(const char* rel, bool on)
        {
            const uint64_t w = engine::widget::Page(rel);
            if (w) engine::widget::Visible(w, on);
        }
        void PagePivot(const char* rel, float x, float y)
        {
            const uint64_t w = engine::widget::Page(rel);
            if (w) engine::widget::Pivot(w, x, y);
        }

        void PauseBind()
        {
            char p[80], pb[88];
            for (int k = 0; k < 5; k++) {
                std::snprintf(p, sizeof p, k < 4 ? "anim-group.pzChat.pcL%d" : "anim-group.pzChat.pcFtx", k);
                std::snprintf(pb, sizeof pb, "%sB", p);
                g_pauseTwin[k].Bind(engine::widget::Page(p), engine::widget::Page(pb),
                    "", true, 4);
            }
        }

        void PauseTick(uint64_t now, bool onPause)
        {
            const uint64_t g = onPause && PauseOwns() ? engine::widget::Page("anim-group.pzChat") : 0;
            if (!g) {
                g_pauseGrp = 0;
                if (g_where == 2) StopEditor("ESC menu left");
                return;
            }
            for (Twin& t : g_pauseTwin) t.Tick();
            const unsigned uiGen = static_cast<unsigned>(engine::frame::Count() >> 8);
            if (g != g_pauseGrp || uiGen != g_pauseUiGen) {
                g_pauseGrp = g;
                g_pauseUiGen = uiGen;
                PauseBind();
                PageText("anim-group.pzChat.pcSec", Pl() ? "CZAT" : "CHAT");
                engine::widget::Visible(g, true);
            }
            const bool typing = g_ed.on && g_where == 2;
            const int tab = g_store.tab;
            char names[kTabCount][96];
            TabsText(names);
            float x[kTabCount], w[kTabCount];
            TabsPack(names, kPTabR, kPTabPt, x, w);
            for (int c = 0; c < kTabCount; c++) {
                char p[80];
                std::snprintf(p, sizeof p, "anim-group.pzChat.pcT%d", c);
                PageText(p, names[c]);
                PagePivot(p, x[c], kPTabY);
                std::snprintf(p, sizeof p, "anim-group.pzChat.pcU%d", c);
                PageVisible(p, c == tab);
                std::snprintf(p, sizeof p, "anim-group.pzChat.pcFu%d", c);
                PageVisible(p, c == tab);
            }
            Row rows[4];
            {   // scrolled back g_scroll rows while typing
                const int off = TabRowsOff(tab, kPLineW * kFit, kPLinePt, rows, 4, typing ? g_scroll : 0);
                if (typing) g_scroll = off;
            }
            for (int k = 0; k < 4; k++) g_pauseTwin[k].Text(rows[k]);
            if (typing) {
                char b[kLineBytes + 96];
                EditorView(b, sizeof b, now,
                    FieldWidth(kPFldX, kPChR, kPChPt, tab), kPFldPt);
                g_pauseTwin[4].Text(b);
            } else {
                g_pauseTwin[4].Text(Pl()
                    ? "<font color=\"#6E7074\">ENTER - PISZ,  TAB - ZMIEŃ</font>"
                    : "<font color=\"#6E7074\">ENTER to type,  TAB switch</font>");
            }
            char b[kRowBytes];
            std::snprintf(b, sizeof b, "<font color=%c%s%c>%s</font>",
                34, kCol[tab], 34, TabName(tab));
            PageText("anim-group.pzChat.pcFch", b);

            // P FRIENDS unread badge: the ext's prompt layout is owned by clancard; the
            // native port only drives the authored badge leaves when they exist.
            if (net::friends13::Enabled()) {
                const int unread = net::friends13::UnreadTotal();
                PageVisible("anim-group.pzPBadge", unread > 0);
                if (unread > 0) {
                    char t[8];
                    std::snprintf(t, sizeof t, "%d", std::min(unread, 9));
                    PageText("anim-group.pzPBadge.pzPBadgeTx", t);
                }
            } else PageVisible("anim-group.pzPBadge", false);
        }

        // ---- MP / FIND MATCH panel ---------------------------------------------------------
        constexpr float kMTabR = 1126.0f, kMTabPt = 30.0f;
        constexpr float kMLinePt = 30.0f, kMLineW = 1070.0f;
        constexpr float kMHdrH = 88.0f, kMUnderY = kMHdrH / 2.0f + 24.0f;

        uint64_t g_menuGrp = 0;
        Twin     g_menuTwin[5];
        unsigned g_menuUiGen = 0;

        void MenuBind()
        {
            char p[80], pb[88];
            for (int k = 0; k < 5; k++) {
                std::snprintf(p, sizeof p, k < 4 ? "anim-group.mnChat.mcL%d" : "anim-group.mnChat.mcFtx", k);
                std::snprintf(pb, sizeof pb, "%sB", p);
                g_menuTwin[k].Bind(engine::widget::Page(p), engine::widget::Page(pb),
                    "", true, 4);
            }
        }

        void MenuTicks(uint64_t now, bool inMatch)
        {
            const uint64_t top = engine::widget::TopPage();
            const bool enabled = !inMatch && engine::flag::Absent("t2r-no-chat.txt")
                && (top == engine::widget::PageId("main-menu")
                    || top == engine::widget::PageId("find-match-menu"));
            const uint64_t g = enabled ? engine::widget::Page("anim-group.mnChat") : 0;
            g_menuUp = g != 0;
            const bool foc = engine::window::Focused();
            const bool party = g_menuUp && InParty();
            const bool lobby = g_menuUp && InLobby();

            // Enter is consumed here while the panel can open, exactly like the ext's
            // Enter-only catcher: SPACE / the pad still select the menu row.
            const bool enter = engine::text_input::TakeEdge(engine::window::kReturn);
            if (g_ed.on && g_where == 3) {
                if (!enabled) StopEditor("MP menu left");
                else if (!foc) StopEditor("game lost focus");
                else if (!party && !lobby) StopEditor("not in a party or a lobby any more");
                else HandleEditor(now);
            // (not under REPORT PLAYER - its keys are the box's; 5c1f540 !g_rp_up;
            // native seam net::report::Active)
            } else if (enter && (party || lobby) && !net::report::Active()) {
                g_store.tab = g_menuTab == Channel::kLobby && lobby ? Channel::kLobby
                    : party ? Channel::kParty : Channel::kLobby;
                // muted: the line says so, the typing line never opens (5c1f540)
                if (MuteLeft()) MuteNote(g_store.tab);
                else StartEditor(3, now);
            }
            if (!g) { g_menuGrp = 0; return; }

            static bool wasLobby = false;
            if (g_ed.on && g_where == 3)
                g_menuTab = g_store.tab == Channel::kLobby && lobby ? Channel::kLobby : Channel::kParty;
            else if (lobby != wasLobby) g_menuTab = lobby ? Channel::kLobby : Channel::kParty;
            else if (!lobby) g_menuTab = Channel::kParty;
            wasLobby = lobby;

            for (Twin& t : g_menuTwin) t.Tick();
            const unsigned uiGen = static_cast<unsigned>(engine::frame::Count() >> 8);
            if (g != g_menuGrp || uiGen != g_menuUiGen) {
                g_menuGrp = g;
                g_menuUiGen = uiGen;
                MenuBind();
                PageText("anim-group.mnChat.mcHdr", Pl() ? "CZAT" : "CHAT");
                engine::widget::Visible(g, true);
            }

            const float r = kMTabR;
            const float wl = Width(TabName(Channel::kLobby), kMTabPt);
            const float wp = Width(TabName(Channel::kParty), kMTabPt);
            const float rp = lobby ? r - wl - kTabGap * kMTabPt : r;
            char t[160];
            std::snprintf(t, sizeof t, "<font color=%c%s%c>%s</font>", 34,
                g_menuTab == Channel::kParty ? kCol[Channel::kParty] : "#6E7074", 34,
                TabName(Channel::kParty));
            PageText("anim-group.mnChat.mcT0", t);
            PagePivot("anim-group.mnChat.mcT0", rp, kMHdrH / 2.0f);
            PageVisible("anim-group.mnChat.mcU0", g_menuTab == Channel::kParty);
            PageVisible("anim-group.mnChat.mcT1", lobby);
            PageVisible("anim-group.mnChat.mcU1", lobby && g_menuTab == Channel::kLobby);
            if (lobby) {
                std::snprintf(t, sizeof t, "<font color=%c%s%c>%s</font>", 34,
                    g_menuTab == Channel::kLobby ? kCol[Channel::kLobby] : "#6E7074", 34,
                    TabName(Channel::kLobby));
                PageText("anim-group.mnChat.mcT1", t);
            }
            if (g_menuTab == Channel::kLobby)
                PagePivot("anim-group.mnChat.mcU1", r - wl, kMUnderY);
            else
                PagePivot("anim-group.mnChat.mcU0", rp - wp, kMUnderY);

            const bool typing = g_ed.on && g_where == 3;
            Row rows[4];
            {   // scrolled back g_scroll rows while typing
                const int off = TabRowsOff(g_menuTab, kMLineW * kFit, kMLinePt, rows, 4, typing ? g_scroll : 0);
                if (typing) g_scroll = off;
            }
            for (int k = 0; k < 4; k++) g_menuTwin[k].Text(rows[k]);
            PageVisible("anim-group.mnChat.mcFu", typing);
            if (typing) {
                char b[kLineBytes + 96];
                EditorView(b, sizeof b, now, FieldWidth(kPFldX, kPChR, kPChPt, g_menuTab), kMLinePt);
                g_menuTwin[4].Text(b);
                std::snprintf(b, sizeof b, "<font color=%c%s%c>%s</font>",
                    34, kCol[g_menuTab], 34, TabName(g_menuTab));
                PageText("anim-group.mnChat.mcFch", b);
            } else {
                if (g_menuTab == Channel::kLobby)
                    g_menuTwin[4].Text(Pl() ? "<font color=\"#6E7074\">ENTER - PISZ DO LOBBY</font>"
                                            : "<font color=\"#6E7074\">ENTER to chat with the lobby</font>");
                else if (party)
                    g_menuTwin[4].Text(Pl() ? "<font color=\"#6E7074\">ENTER - PISZ DO GRUPY</font>"
                                            : "<font color=\"#6E7074\">ENTER to chat with your party</font>");
                else
                    g_menuTwin[4].Text(Pl() ? "<font color=\"#6E7074\">BRAK GRUPY - P ZNAJOMI, BY ZAPROSIĆ</font>"
                                            : "<font color=\"#6E7074\">NO PARTY - P FRIENDS TO INVITE</font>");
                PageText("anim-group.mnChat.mcFch", "");
            }
        }

        void ClearCaches()
        {
            for (int i = 0; i < kN; i++) g_hudTwin[i].Reset();
            for (Twin& t : g_pauseTwin) t.Reset();
            for (Twin& t : g_menuTwin) t.Reset();
            std::memset(g_hudLeaf, 0, sizeof g_hudLeaf);
            g_hudResolved = false;
            g_pauseGrp = g_menuGrp = 0;
            g_pauseUiGen = g_menuUiGen = 0;
        }


} // namespace net::chat::detail
