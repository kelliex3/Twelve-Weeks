#include "net/ui/match-flow/match-flow-internal.hpp"

namespace net::ui::match_flow {

    void BoosterSwap(uint64_t frame)
    {
        if (!g.boPending || frame - g.boAt < kDbSettle) return;
        g.boPending = false;
        g.boShownB = !g.boShownB;
    }


    void BoosterTimer(int secs, uint64_t frame)
    {
        char t[160];
        core::BoosterTitleText(t, sizeof t, secs);
        const int hidden = g.boShownB ? 0 : 1;
        char* slot = g.boText[hidden];
        if (std::strcmp(t, slot) != 0) {
            Txt(hidden ? "anim-group.booster.boTitleB"
                       : "anim-group.booster.boTitle", t);
            std::snprintf(slot, 160, "%s", t);
            g.boPending = true;
            g.boAt = frame;
        }
        BoosterSwap(frame);
    }


    void BoosterTimerVisible(bool on)
    {
        const char* shown = g.boShownB ? "anim-group.booster.boTitleB"
                                       : "anim-group.booster.boTitle";
        const char* hidden = g.boShownB ? "anim-group.booster.boTitle"
                                        : "anim-group.booster.boTitleB";
        Vis(shown, on);
        Vis(hidden, false);
    }

    void BoosterFill()
    {
        core::Meta m = g.meta;
        if (g.boWant >= 0 && g.metaHave) m.bp = g.boWant;
        g.boN = core::BoosterList(m, g.boIds);
        int slot = g.bfocus;
        if (slot < 0 || slot >= g.boN) slot = 0;
        const int focusId = core::BoosterSlotId(g.boIds, g.boN, slot);

        char p[128], b[192], confirm[160];
        for (int s = 0; s < 8; ++s) {
            std::snprintf(p, sizeof p, "anim-group.booster.boRow%d", s);
            Vis(p, s < g.boN);
            if (s >= g.boN) continue;
            const int id = g.boIds[s];
            std::snprintf(p, sizeof p, "anim-group.booster.boRow%d.boSel%d", s, s);
            Vis(p, s == slot);
            std::snprintf(p, sizeof p, "anim-group.booster.boRow%d.boName%d", s, s);
            Txt(p, core::kBoosters[id].name);
            std::snprintf(p, sizeof p, "anim-group.booster.boRow%d.boIcon%d", s, s);
            core::BoosterIconPath(b, sizeof b, id);
            Img(p, b);
            if (s) {
                std::snprintf(p, sizeof p, "anim-group.booster.boRow%d.boCount%d", s, s);
                core::BoosterCountText(b, sizeof b, m.bc[id]);
                Txt(p, b);
            }
        }
        Txt("anim-group.booster.boBigName", core::kBoosters[focusId].name);
        Txt("anim-group.booster.boDesc", core::kBoosters[focusId].desc);
        core::BoosterIconPath(b, sizeof b, focusId);
        Img("anim-group.booster.boBig", b);
        core::BoosterConfirmText(confirm, sizeof confirm, m, focusId, g.boN);
        Txt("anim-group.booster.boSelText", confirm);
    }

    void BoosterRpc(uint64_t now)
    {
        char text[kReplyCap];
        if (g.boWant >= 0 && now >= g.boNext && !g.busy) {
            const uint8_t id = static_cast<uint8_t>(g.boWant);
            g.busy = true;
            bool sent = false;
            const bool ok = Ask(kOpBoosterPick, &id, 1, text, sizeof text,
                                &sent, kOpMetaReply);
            g.busy = false;
            if (ok && core::ParseMeta(g.meta, text)) {
                g.metaHave = true;
                ++g.metaVer;
                net::clan::mission::NoteMeta(g.meta);
                LsNoteMeta(now);
            }
            // ext bo_next: retry a queued pick every 900 ms until a meta
            // reply carries it; a request that never went out retries now.
            g.boNext = sent ? now + kBoRetryMs : now;
            g.bPoll = now + kMetaPollMs;
        } else if (g.boWant < 0 && now >= g.bPoll && !g.busy) {
            g.busy = true;
            const bool ok = Ask(kOpMetaRead, nullptr, 0, text, sizeof text,
                                nullptr, kOpMetaReply);
            g.busy = false;
            if (ok && core::ParseMeta(g.meta, text)) {
                g.metaHave = true;
                ++g.metaVer;
                net::clan::mission::NoteMeta(g.meta);
                LsNoteMeta(now);
            }
            g.bPoll = now + kMetaPollMs;
        }

        if (static_cast<int32_t>(g.metaVer) != g.bVer) {
            g.bVer = static_cast<int32_t>(g.metaVer);
            if (g.boWant >= 0 && g.metaHave && g.meta.bp == g.boWant) {
                TO1_LOG("mfnr: booster %d confirmed by the daemon\n", g.boWant);
                g.boWant = -1;
            }
            core::Meta m = g.meta;
            if (g.boWant >= 0 && g.metaHave) m.bp = g.boWant;
            const int n = core::BoosterList(m, g.boIds);
            const int keep = core::BoosterSlotId(g.boIds, g.boN, g.bfocus);
            g.boN = n;
            g.bfocus = core::BoosterSlotOf(g.boIds, g.boN, keep);
            BoosterFill();
        }
    }


    int HoverBoosterRow()
    {
        for (int s = 0; s < g.boN && s < 8; ++s) {
            char p[128];
            std::snprintf(p, sizeof p,
                          "anim-group.booster.boRow%d.boName%d", s, s);
            if (engine::widget::MouseOver(W(p), true)) return s;
        }
        return -1;
    }

    void BoosterInput(bool sel)
    {
        bool up = engine::menu_input::CommandEdge(SID("menu-up"), g.hUp)
               || engine::menu_input::CommandEdge(SID("menu-prev-tab"), g.hPrev);
        bool down = engine::menu_input::CommandEdge(SID("menu-down"), g.hDown)
                 || engine::menu_input::CommandEdge(SID("menu-next-tab"), g.hNext);
        if (g.boN > 0 && (up || down)) {
            g.bfocus = (g.bfocus + (down ? 1 : g.boN - 1)) % g.boN;
            BoosterFill();
        }
        const int hv = HoverBoosterRow();
        if (hv >= 0 && hv < g.boN) {
            if (hv != g.bfocus) {
                g.bfocus = hv;
                BoosterFill();
            }
            // ext mouse highlight override: the hovered row is the one
            // selected, so a click picks the row under the cursor.
            for (int s = 0; s < 8; ++s) {
                char p[128];
                std::snprintf(p, sizeof p,
                              "anim-group.booster.boRow%d.boName%d", s, s);
                const bool on = s < g.boN && engine::widget::MouseOver(W(p), true);
                std::snprintf(p, sizeof p,
                              "anim-group.booster.boRow%d.boSel%d", s, s);
                Vis(p, on);
            }
        }
        if (sel && g.boN > 0) {
            const int id = core::BoosterSlotId(g.boIds, g.boN, g.bfocus);
            const bool owned = !id || (g.metaHave && g.meta.bc[id] > 0);
            if (owned) {
                g.boWant = id;
                g.boNext = 0;
                AUDIO::PLAY_SOUND(SID("sfx-select"));
                TO1_LOG("mfnr: booster %d chosen\n", id);
                BoosterFill();
            }
        }
    }

} // namespace net::ui::match_flow
