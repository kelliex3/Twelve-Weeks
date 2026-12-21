#include "net/ui/achieve/achieve-internal.hpp"

namespace net::ui::achieve::detail {

        uint64_t CardWidget(const char* rel, bool hud)
        {
            char p[128];
            std::snprintf(p, sizeof p, "%s%s", hud ? "achNt" : "anim-group.achNt", rel);
            return hud ? engine::widget::Hud(p) : engine::widget::Page(p);
        }

        int CardPlace(bool& hud)
        {
            hud = false;
            if (net::match::liveness::Live()) {
                hud = CardWidget("", true) != 0;
                if (hud) return kCardPages;
            }
            const uint64_t top = engine::widget::TopPage();
            if (!top) return -1;
            for (int i = 0; i < kCardPages; ++i)
                if (top == engine::widget::PageId(kCardPageNames[i])) return i;
            return -1;
        }

        void WriteCard(bool hud)
        {
            if (g.card.n <= 0) return;
            const CardItem& it = g.card.q[0];
            char name[256];
            std::snprintf(name, sizeof name, "Unlocked Achievement: %s",
                          engine::locale::Tr(it.title));
            const uint64_t nw = CardWidget(".achNtFd.achNtGr.achNtTg.achNtName", hud);
            if (nw) {
                const float tw = engine::widget::TextWidth(name, 41.0f);
                const float sc = std::clamp(1000.0f / std::max(tw, 1.0f), 0.6f, 1.0f);
                engine::widget::Scale(nw, sc, sc);
                engine::widget::SetText(nw, name);
                g.card.tw = std::min(tw, 1000.0f);
            }
            const uint64_t aw = CardWidget(".achNtFd.achNtGr.achNtTg.achNtAct", hud);
            if (aw) {
                const char* desc = engine::locale::Tr(it.desc);
                engine::widget::SetText(aw, desc);
                g.card.tw = std::max(g.card.tw, std::min(engine::widget::TextWidth(desc, 41.0f), 740.0f));
            }
            g.card.tw = std::max(1.0f, kCardTextK * g.card.tw);
            char img[128];
            std::snprintf(img, sizeof img, "streaming/t2r/ach/%s.png", it.id);
            const uint64_t iw = CardWidget(".achNtFd.achNtGr.achNtIc", hud);
            if (iw) engine::widget::SetImage(iw, img);
        }

        void DrawCard(uint64_t now)
        {
            bool hud = false;
            const int place = CardPlace(hud);
            const uint64_t root = CardWidget("", hud);
            const uint64_t dt = g.cardLast ? now - g.cardLast : 0;
            g.cardLast = now;
            if (place < 0) {
                if (g.card.active) { g.card.t0 += dt; engine::widget::Visible(root, false); }
                return;
            }
            if (!g.card.active) {
                if (g.card.n <= 0 || !root) return;
                StartCard(g.card, now, place);
                engine::widget::Visible(root, false);
                WriteCard(hud);
                g.card.t0 += dt;
                return;
            }
            if (!root) { g.card.t0 += dt; return; }
            if (g.card.page != place) {
                engine::widget::Visible(root, false);
                WriteCard(hud);
                g.card.page = place;
                g.card.t0 += dt;
                return;
            }
            const float a = CardAlpha(now, g.card.t0);
            const float slide = CardSlide(now, g.card.t0);
            const float left = kCardIconL, right = kCardTextL + g.card.tw;
            const float cc = (left + right) * 0.5f;
            const uint64_t bg = CardWidget(".achNtFd.achNtBg", hud);
            if (bg) {
                const float bw = std::max(900.0f, (right - left) / 0.6f);
                engine::widget::Scale(bg, bw / kCardBoxW, 1.0f);
                engine::widget::Pivot(bg, 32.0f + cc - kCardBoxW * 0.5f, 0.0f);
            }
            engine::widget::Scale(root, kCardS, kCardS);
            engine::widget::Pivot(root, kCardCX - kCardS * cc - 90.0f * slide, kCardY);
            engine::widget::Alpha(root, a);
            engine::widget::Visible(root, true);
            if (!g.card.snd) {
                g.card.snd = true;
                customize::ui::Sfx("sfx-select");
            }
            if (AdvanceCard(g.card, now)) {
                engine::widget::Visible(root, false);
                g.card.snd = false;
                if (g.card.active) WriteCard(hud);
            }
        }

} // namespace net::ui::achieve::detail
