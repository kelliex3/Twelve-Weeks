#include "net/ui/gearup13-data.hpp"

namespace net::ui::gearup13 {

uint64_t Frame() noexcept { return engine::frame::Count(); }
void Sfx(const char* name) { AUDIO::PLAY_SOUND(SID(name)); }
uint64_t PageId() noexcept { return engine::widget::PageId("gearup13"); }
uint64_t StockId(const char* page) noexcept { return engine::widget::PageId(page); }
bool IsStockLoadoutPage(uint64_t top) noexcept
{
    return top == StockId("loadout-menu") || top == StockId("picker-skill")
        || top == StockId("picker-primary") || top == StockId("picker-secondary")
        || top == StockId("picker-purchase");
}
bool OnStack() noexcept
{
    return MENU2::IS_PAGE_ON_STACK(MenuStack::hudMenuStack, static_cast<StringId64>(PageId()));
}
void PushPage()
{
    if (OnStack()) return;
    MENU2::PUSH_PAGE(MenuStack::hudMenuStack, "to1/gearup13");
    g.nativePushed = true;
}
void PopPage()
{
    if (!OnStack()) return;
    MENU2::POP_PAGE(MenuStack::hudMenuStack, 0);
}
uint64_t W(const char* rel) noexcept { return engine::widget::Page(rel); }
void Vis(const char* rel, bool on) { engine::widget::Visible(W(rel), on); }
void Alpha(const char* rel, float a) { engine::widget::Alpha(W(rel), a); }
void Img(const char* rel, const char* path) { if (path) engine::widget::SetImage(W(rel), path); }
void Txt(const char* rel, const char* text) { engine::widget::SetText(W(rel), text ? text : ""); }
void Bar(const char* rel, float x0, float x1, float y, float frac)
{
    const uint64_t w = W(rel);
    engine::widget::Visible(w, nrcore::BarVisible(frac));
    if (!nrcore::BarVisible(frac)) return;
    engine::widget::Pivot(w, x0, y);
    engine::widget::Scale(w, nrcore::BarScale(x0, x1, frac), 1.0f);
}
void Fit(const char* rel, const char* text, float box, float pt, bool grey )
{
    if (!text) text = "";
    const char* tr = engine::locale::Tr(text);
    const float est = core::Est(tr, pt);
    const float sc = core::FitScale(est, box);
    char fit[384], buf[420];
    const char* final = core::FitText(fit, sizeof fit, text, tr, box, pt);
    if (grey && *final && !std::strchr(final, '<'))
        std::snprintf(buf, sizeof buf, "<font color=\"#8C8C8C\">%s</font>", final);
    else
        std::snprintf(buf, sizeof buf, "%s", final);
    const uint64_t w = W(rel);
    if (!w) return;
    engine::widget::Scale(w, sc, sc);
    if (std::strstr(rel, "opNm") || std::strstr(rel, "slNm"))
        GUI2::SET_WIDGET_TEXT(w, buf);
    else
        engine::widget::SetText(w, buf);
}
void FitGrey(const char* rel, const char* text, float box, float pt)
{
    Fit(rel, text, box, pt, true);
}
void Desc(const char* rel, const char* text, float box, float pt, float avail)
{
    const char* tr = engine::locale::Tr(text ? text : "");
    const float sc = core::DescScale(tr, box, pt, avail);
    char wrapped[700];
    engine::widget::Wrap(text ? text : "", wrapped, sizeof wrapped, box, pt / 32.0f, 6);
    const uint64_t w = W(rel);
    if (w) engine::widget::Scale(w, sc, sc);
    Txt(rel, wrapped);
}
void FadeTick(uint64_t now)
{
    for (size_t i = 0; i < g_faders.size();) {
        Fader& f = g_faders[i];
        if (now - f.seen > 200) {
            g_faders.erase(g_faders.begin() + static_cast<long>(i));
            if (i < g_faderPaths.size()) g_faderPaths.erase(g_faderPaths.begin() + static_cast<long>(i));
            continue;
        }
        ++i;
    }
}
void FadePath(const char* path, bool on, uint64_t now)
{
    const uint64_t key = Fnv64(path);
    for (size_t i = 0; i < g_faders.size(); ++i) {
        if (g_faders[i].key != key) continue;
        g_faders[i].seen = now;
        g_faders[i].v = std::clamp(g_faders[i].v + (on ? 0.5f : -0.5f), 0.0f, 1.0f);
        return;
    }
    g_faders.push_back(Fader{ key, now, on ? 1.0f : 0.0f, now });
    g_faderPaths.push_back(path);
}
void DrawFades(uint64_t now)
{
    const float dt = std::min(50.0f, static_cast<float>(now - (g_faders.empty() ? now : g_faders.front().last)));
    for (size_t i = 0; i < g_faders.size() && i < g_faderPaths.size(); ++i) {
        Fader& f = g_faders[i];
        const float k = 1.0f - std::exp(-dt / 45.0f);
        const float target = f.v;
        f.last = now;
        float q = std::round(target * 24.0f);
        if (q < 0.0f) q = 0.0f;
        if (q > 24.0f) q = 24.0f;
        (void)k;
        const uint64_t w = W(g_faderPaths[i].c_str());
        if (!w) continue;
        engine::widget::Visible(w, q > 0.0f);
        engine::widget::Alpha(w, q / 24.0f * FadeMax(g_faderPaths[i].c_str()));
    }
}
void DenyNote(const char* msg)
{
    const uint64_t now = ::GetTickCount64();
    if (now - g_lastDeny >= 300) {
        g_lastDeny = now;
        Sfx("sfx-menu-error");
    }
    if (!net::denynote::Show(msg, 3.0f))
        net::notify::Push(net::notify::NTF_WARN, msg, 3.0f);
}
void DenyLp(const char* name, int cost, int left)
{
    char b[256];
    std::snprintf(b, sizeof b, "Not enough Loadout Points! %s costs %d, you have %d left.", name, cost, left);
    DenyNote(b);
}
bool Hover(const char* rel)
{
    if (net::ui::nrui::HoverDisabled()) return false;
    return engine::widget::MouseOver(W(rel), true);
}
void ScanHovers()
{
    g.hovLst = g.hovSlot = g.hovOpt = g.hovLvl = g.hovTg = -1;
    g.promptAct = -1;
    const int p = net::ui::nrui::PromptHover();
    if (p >= 0 && p < g_promptN) g.promptAct = g_promptAct[p];
    if (net::ui::nrui::HoverDisabled()) return;

    if (g.view == 0) {
        for (int w = 0; w < kVisibleRows + kClassCount; ++w) {
            char b[96];
            std::snprintf(b, sizeof b, "anim-group.lst.lsRow%d.lsHit%d", w, w);
            if (Hover(b)) { g.hovLst = core::WidPos(w, g.coff, g_store.n); g.promptAct = -1; break; }
        }
        return;
    }
    if (g.col == 0) {
        for (int s = 0; s < kSlots; ++s) {
            char b[96];
            std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slHit%d", s, s);
            if (Hover(b)) { g.hovSlot = s; g.promptAct = -1; break; }
        }
        return;
    }
    for (int k = 0; k < kOptRows; ++k) {
        char b[96];
        std::snprintf(b, sizeof b, "anim-group.ed.op%d.opHit%d", k, k);
        if (Hover(b)) { g.hovOpt = g.off + k; g.promptAct = -1; break; }
    }
    if (g.hovOpt < 0) {
        for (int k = 0; k < 3; ++k) {
            char b[96];
            std::snprintf(b, sizeof b, "anim-group.ed.dt.dtLv.lvHit%d", k);
            if (Hover(b)) { g.hovLvl = k; g.promptAct = -1; break; }
        }
    }
    if (g.hovOpt < 0 && g.hovLvl < 0) {
        for (int k = 0; k < 2; ++k) {
            char b[96];
            std::snprintf(b, sizeof b, "anim-group.ed.dt.dtTg.tgB%d.tgHit%d", k, k);
            if (Hover(b)) { g.hovTg = k; g.promptAct = -1; break; }
        }
    }
}
void PreviewLeaves(float a)
{
    static const char* const kLeaves[] = {
        "lgIc0", "lgIc1", "lgIc2", "lgNm0", "lgNm1", "lgNm2",
        "lskIc0", "lskIc1", "lskIc2", "lskIc3", "lskNm0", "lskNm1", "lskNm2", "lskNm3",
        "lsName", "lsDesc", "lsCur", "lsLP", "lsPerk",
    };
    char p[96];
    for (const char* leaf : kLeaves) {
        std::snprintf(p, sizeof p, "anim-group.lst.%s", leaf);
        Alpha(p, a);
    }
}
void PreviewReset()
{
    if (g.view == 0 && (g.pvPhase || g.pvAlpha != 1.0f)) PreviewLeaves(1.0f);
    g.pv = -1;
    g.pvWant = g.lst;
    g.pvIgn = g.pvLastHov = g.pvLastLst = g.pvLastWant = -1;
    g.pvPhase = 0;
    g.pvAlpha = 1.0f;
}
void PreviewTick(uint64_t now)
{
    if (g.view != 0) { PreviewReset(); return; }
    // gu13_tick: hover previews a row once, but a keyboard change to the focus
    // blacklists that row until the pointer moves again. Without this, parking
    // the cursor on a row would keep overriding arrow-key navigation.
    const int hv = g.hovLst;
    if (g.pvLastLst != g.lst) {
        g.pvLastLst = g.lst;
        if (g.pvLastWant >= 0) g.pvIgn = hv;
    }
    if (hv != g.pvLastHov) {
        g.pvLastHov = hv;
        if (hv != g.pvIgn) g.pvIgn = -2;
    }
    const int want = hv >= 0 && hv != g.pvIgn && g.pvIgn == -2 ? hv : g.lst;
    if (want != g.pvLastWant) {
        g.pvChg = g.pvIgn == -2 ? now : now - 60;
        g.pvLastWant = want;
    }
    g.pvWant = want;
    if (g.pv < 0) g.pv = g.pvWant;
    float a = -1.0f;
    if (g.pvPhase == 0 && g.pvWant != g.pv && now - g.pvChg >= 60) {
        g.pvPhase = 1;
        g.pvT0 = now;
    }
    if (g.pvPhase == 1) {
        const float t = static_cast<float>(now - g.pvT0) / 80.0f;
        a = g.pvAlpha * (1.0f - core::Ease(t));
        if (t >= 1.0f) {
            g.pv = g.pvWant;
            g.pvPhase = 2;
            g.pvT0 = now;
            a = 0.0f;
        }
    } else if (g.pvPhase == 2) {
        const float t = core::Ease(static_cast<float>(now - g.pvT0) / 150.0f);
        a = t;
        if (g.pvWant != g.pv && now - g.pvChg >= 60) {
            g.pvPhase = 1;
            g.pvT0 = now;
            g.pvAlpha = a;
            a = g.pvAlpha;
        } else if (t >= 1.0f) {
            g.pvPhase = 0;
            a = 1.0f;
        }
    }
    if (a >= 0.0f) {
        if (g.pvPhase != 1) g.pvAlpha = a;
        PreviewLeaves(a);
    }
}
void ResetLevelsFor(int slot)
{
    const Loadout cur = Current();
    for (int i = 0; i < 4; ++i) g_inSlot[i] = SkillId(SlotSkill(cur, i, g_s4Current));
    for (int id = 1; id < kSkillCount; ++id) {
        g_level[id] = 1;
        int foundSlot = -1;
        for (int k = 0; k < 4; ++k) if (g_inSlot[k] == id) foundSlot = k;
        if (foundSlot >= 0) {
            const int lv = SkillLevel(SlotSkill(cur, foundSlot, g_s4Current));
            if (lv >= 1 && lv <= g_defs[id].nlv) g_level[id] = lv;
        } else {
            for (int lv = 1; lv <= g_defs[id].nlv; ++lv)
                if (SkillUnlocked(id, lv)) { g_level[id] = lv; break; }
        }
    }
}

} // namespace net::ui::gearup13
