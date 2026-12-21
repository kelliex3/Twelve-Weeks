#include "net/ui/gearup13/gearup13-data.hpp"

namespace net::ui::gearup13 {
    void SetLoState(postmatch::LoState s)
    {
        const postmatch::LoState now = postmatch::Lo();
        if (now == s) return;
        if (s == postmatch::LoState::List && now == postmatch::LoState::None)
            postmatch::NoteLoadoutOpen(false);
        else if (s == postmatch::LoState::Edit && now == postmatch::LoState::List)
            postmatch::NoteLoadoutEdit();
        else if (s == postmatch::LoState::None && now != postmatch::LoState::Match)
            postmatch::NoteLoadoutClose();
    }
    void GotoEdit()
    {
        g.view = 1;
        g.col = 0;
        g.slot = GS_LARGE;
        g.closing = false;
        g.viewT0 = engine::frame::Ms();
            Vis("anim-group.lst", false);
        Vis("anim-group.ed", true);
        RebuildOptions();
        SetLoState(postmatch::LoState::Edit);
    }
    void GotoList()
    {
        g.view = 0;
        g.col = 0;
        g.viewT0 = engine::frame::Ms();
        g.lst = IndexPos(g_store.active, g_store.n);
        g.wcol = PosCol(g.lst, g_store.n);
        ScrollTo(g.lst, g.coff, g.cloff, g_store.n);
        Vis("anim-group.lst", true);
        Vis("anim-group.ed", false);
        SetLoState(postmatch::LoState::List);
    }
    void EnterPage()
    {
        StoreLoad();
        g = State{};
        g.up = true;
        g.widgets = W("anim-group") != 0;
        g.enterMs = g.pageT0 = g.viewT0 = engine::frame::Ms();
        g.lst = IndexPos(g_store.active, g_store.n);
        g.wcol = PosCol(g.lst, g_store.n);
        ScrollTo(g.lst, g.coff, g.cloff, g_store.n);
        Vis("anim-group.lst", true);
        Vis("anim-group.ed", false);
        Vis("anim-group.nb", false);
        Alpha("anim-group", 0.0f);
        g_pageFade = 0.0f;
        for (int k = 0; k < kVisibleRows + kClassCount; ++k) {
            char b[64];
            std::snprintf(b, sizeof b, "anim-group.lst.lsRow%d", k);
            Vis(b, true);
        }
        if (postmatch::Lo() == postmatch::LoState::None && !net::match::liveness::Live())
            postmatch::NoteLoadoutOpen(false);
        if (net::match::liveness::Live()) postmatch::NoteLoadoutOpen(true);
        if (postmatch::Lo() == postmatch::LoState::Match) SnapTake();
    }
    void LeavePage()
    {
        if (g.nameOn) NameEnd(false, "page left");
        g.up = false;
        g.nativePushed = false;
        g.widgets = false;
        // The pre-match CHOOSE stage is driven by the countdown, not by the page:
        // losing the page (engine back) must not turn it into an ordinary GEAR UP.
        const postmatch::LoState lo = postmatch::Lo();
        if (lo != postmatch::LoState::Match && lo != postmatch::LoState::Choose)
            postmatch::NoteLoadoutClose();
    }
    void ClosePage(bool fromList)
    {
        if (!g.up) return;
        if (!fromList) { g.repushUntil = Frame() + 10; GotoList(); return; }
        g.closing = true;
        g.closeAt = Frame() + 6;
    }
    void PageFade(uint64_t now)
    {
        const float dt = std::min(50.0f, static_cast<float>(now - g.pageT0));
        g.pageT0 = now;
        if (g_pageFade < 1.0f) {
            const float t = std::clamp(static_cast<float>(now - g.enterMs) / 220.0f, 0.0f, 1.0f);
            g_pageFade = 1.0f - (1.0f - t) * (1.0f - t);
            (void)dt;
            Alpha("anim-group", g_pageFade);
        }
    }
    void ViewSlide(uint64_t now)
    {
        const float t = std::clamp(static_cast<float>(now - g.viewT0) / 170.0f, 0.0f, 1.0f);
        const float dx = (1.0f - core::Ease(t)) * 14.0f;
        const char* group = g.view == 1 ? "anim-group.ed" : "anim-group.lst";
        const uint64_t w = W(group);
        if (w) engine::widget::Pivot(w, dx, 0.0f);
    }
} // namespace net::ui::gearup13
