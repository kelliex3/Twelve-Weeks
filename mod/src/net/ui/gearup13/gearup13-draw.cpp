#include "net/ui/gearup13/gearup13-data.hpp"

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
        const uint64_t now = ::engine::frame::Ms();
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

    void DrawList(uint64_t now)
    {
        StoreLoad();
        ScrollTo(g.lst, g.coff, g.cloff, g_store.n);
        const bool canNew = g_store.n < kCustomMax && postmatch::Lo() == postmatch::LoState::List;
        for (int w = 0; w < kVisibleRows + kClassCount; ++w) {
            const int pos = core::WidPos(w, g.coff, g_store.n);
            char base[80];
            std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d", w);
            Vis(base, pos >= 0);
            if (pos < 0) continue;
            const int idx = PosIndex(pos, g_store.n);
            const bool cr = pos == g_store.n;
            const bool foc = pos == g.lst;
            const bool blocked = !cr && idx >= 0 && net::gunlimit::RowBlocked(idx);
            char b[96];
            std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d.lsName%d", w, w);
            if (cr) {
                Fit(base, "+ CREATE LOADOUT", 640.0f, 33.0f, !foc);
                char tag[64];
                std::snprintf(tag, sizeof tag, "%d | %d", g_store.n, kCustomMax);
                std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d.lsTag%d", w, w);
                Txt(base, tag);
            } else {
                char nm[64];
                LoadoutNameText(idx, nm, sizeof nm);
                Fit(base, nm, 640.0f, 33.0f, !foc);
                std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d.lsTag%d", w, w);
                std::snprintf(b, sizeof b, "%s", blocked ? "<font color=\"#F0F0F0\">TOO MANY</font>"
                    : idx == g_store.active ? "<font color=\"#D9D86A\">EQUIPPED</font>" : "");
                Txt(base, b);
            }
            std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d.ls%dFill", w, w);
            FadePath(base, foc || g.hovLst == pos, now);
            std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d.ls%dFo", w, w);
            FadePath(base, foc, now);
            std::snprintf(base, sizeof base, "anim-group.lst.lsRow%d", w);
            Alpha(base, blocked || (cr && !canNew) ? 0.35f : 1.0f);
        }
        nrui::Section("anim-group.lst.lsSecC", 148.0f, 1180.0f, 300.0f, "CUSTOM LOADOUTS", nullptr, 36.0f);
        nrui::Section("anim-group.lst.lsSecL", 148.0f, 1180.0f, 1060.0f, "CLASSES", nullptr, 36.0f);
        nrui::ScrollV("anim-group.lst.lsSc", 1210.0f, 352.0f, 984.0f, 442.4f, g.coff, kVisibleRows, g_store.n + 1);

        // The right-hand panel shows the tweened preview position, not the cursor.
        const int pvPos = g.pv >= 0 && g.pv < g_store.n + 1 + kClassCount ? g.pv : g.lst;
        const int pvIdx = PosIndex(pvPos, g_store.n);
        const bool pvNew = pvPos == g_store.n;
        Loadout live;
        uint64_t s4 = 0;
        const Loadout* shown = nullptr;
        if (pvNew) {
            static Loadout blank;
            DefaultCustom(blank);
            shown = &blank;
        } else if (pvIdx >= 0) {
            shown = &ListLoadout(pvIdx, live, s4);
        }
        if (shown) {
            static const int kPreviewSlot[3] = { GS_SMALL, GS_LARGE, GS_PURCH };
            for (int k = 0; k < 3; ++k) {
                const int ws = SlotWeapon(kPreviewSlot[k]);
                const RowInfo r = Row(ws, shown->w[ws]);
                const bool none = shown->w[ws] == kEmptyRow;
                char b[80];
                std::snprintf(b, sizeof b, "anim-group.lst.lgIc%d", k);
                Img(b, none ? GU_NONE_ICON : r.icon);
                std::snprintf(b, sizeof b, "anim-group.lst.lgNm%d", k);
                Fit(b, none ? SlotNoneName(kPreviewSlot[k]) : r.name, 820.0f, 42.0f);
            }
            for (int k = 0; k < 4; ++k) {
                const uint64_t v = pvNew ? 0 : SlotSkill(*shown, k, s4);
                const int id = SkillId(v), lv = SkillLevel(v);
                char b[96], nm[96];
                std::snprintf(b, sizeof b, "anim-group.lst.lskIc%d", k);
                Img(b, id > 0 ? SkillIcon(id) : GU_EMPTY_ICON);
                if (id > 0) std::snprintf(nm, sizeof nm, "%s%s", kSkills[id].name,
                    gameplay::perks::skill_table::kSkills[id].nlv > 1 ? " " : "");
                else nm[0] = 0;
                if (id > 0 && gameplay::perks::skill_table::kSkills[id].nlv > 1)
                    std::snprintf(nm + std::strlen(nm), sizeof nm - std::strlen(nm), "%s", Roman(lv));
                std::snprintf(b, sizeof b, "anim-group.lst.lskNm%d", k);
                Fit(b, nm, 820.0f, 39.0f);
            }
        }
        char nm[64], desc[512];
        if (pvNew) {
            std::snprintf(nm, sizeof nm, "%s", "CREATE LOADOUT");
            std::snprintf(desc, sizeof desc, "%s", g_store.n >= kCustomMax
                ? "You have the most custom loadouts there can be."
                : postmatch::Lo() != postmatch::LoState::List
                    ? "New loadouts are made in GEAR UP from the menu."
                    : "Make a new custom loadout. SELECT to name it, then choose its gear.");
        } else if (pvIdx >= 0) {
            LoadoutNameText(pvIdx, nm, sizeof nm);
            const int c = ClassOfIndex(pvIdx);
            std::snprintf(desc, sizeof desc, "%s", c >= 0 ? kClasses[c].desc : "Your own loadout. SELECT to change its gear.");
            if (shown && net::gunlimit::RowBlocked(pvIdx)) {
                // ext gl_detail_prefix: the dimmed row's description starts with the
                // tag-stripped "Too many of <GUN> on team." (gu_nofont).
                const char* gun = glcore::NameOf(net::ui::gearup13::LoadoutLimitMask(pvIdx));
                char pref[128], stripped[128], combined[512];
                std::snprintf(pref, sizeof pref, glcore::DetailPrefix(), gun ? gun : "?");
                StripTags(pref, stripped, sizeof stripped);
                std::snprintf(combined, sizeof combined, "%s%s", stripped, desc);
                std::snprintf(desc, sizeof desc, "%s", combined);
            }
        } else {
            nm[0] = 0; desc[0] = 0;
        }
        Fit("anim-group.lst.lsName", nm, 1000.0f, 60.0f);
        Desc("anim-group.lst.lsDesc", desc, 1000.0f, 36.0f, 560.0f);
        Fit("anim-group.lst.lsPerk", pvIdx == g_store.active ? net::clan::perk::GearUpLine() : "", 1160.0f, 30.0f);
        Txt("anim-group.lst.lsCur", pvIdx == g_store.active ? "THIS IS YOUR CURRENT LOADOUT" : "");
        char lp[32];
        LpText(lp, sizeof lp, shown ? kLpTotal - LoadoutCost(*shown) : kLpTotal);
        Txt("anim-group.lst.lsLP", lp);
        Bar("anim-group.lst.lsLBF", 2700.0f, 3700.0f, 1243.0f,
            shown ? static_cast<float>(kLpTotal - LoadoutCost(*shown)) / kLpTotal : 1.0f);
        PromptsList();
        DrawNameBox(now);
    }


    void DrawSlots(uint64_t now)
    {
        const Loadout cur = Current();
        for (int s = 0; s < kSlots; ++s) {
            const bool act = g.slot == s;
            char b[96];
            const int ws = SlotWeapon(s);
            const int id = IsSkillSlot(s) ? SkillId(SlotSkill(cur, s - GS_SK1, g_s4Current)) : 0;
            const bool none = IsSkillSlot(s) ? id == 0 : cur.w[ws] == kEmptyRow;
            const RowInfo r = IsSkillSlot(s) ? RowInfo{} : Row(ws, cur.w[ws]);
            char name[128], cost[32];
            if (IsSkillSlot(s)) {
                const int lv = SkillLevel(SlotSkill(cur, s - GS_SK1, g_s4Current));
                std::snprintf(name, sizeof name, "%s%s", id > 0 ? kSkills[id].name : "NOTHING",
                    id > 0 && lv > 0 ? " " : "");
                if (id > 0 && lv > 0) std::snprintf(name + std::strlen(name), sizeof name - std::strlen(name), "%s", Roman(lv));
                CostText(cost, sizeof cost, id > 0 ? SkillCost(id, lv) : 0);
            } else {
                std::snprintf(name, sizeof name, "%s", none ? SlotNoneName(s) : r.name);
                CostText(cost, sizeof cost, none ? 0 : r.lp);
            }
            std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slTh%d.slIc%d", s, s, s);
            Img(b, none ? GU_NONE_ICON : IsSkillSlot(s) ? SkillIcon(id) : r.icon);
            Alpha(b, act ? 1.0f : 0.6f);
            std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slNm%d", s, s);
            Fit(b, name, 480.0f, 45.0f, !act);
            std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slCo%d", s, s);
            Fit(b, cost, 190.0f, 39.0f, !act);
            std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slB%dF", s, s);
            Bar(b, 304.0f, 972.0f, 160.0f, none ? 0.0f
                : static_cast<float>(IsSkillSlot(s) ? SkillCost(id, SkillLevel(SlotSkill(cur, s - GS_SK1, g_s4Current))) : r.lp) / kLpTotal);
            std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slTh%d.sl%dFill", s, s, s);
            FadePath(b, act || g.hovSlot == s, now);
            std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slTh%d.sl%dFo", s, s, s);
            FadePath(b, act, now);
            std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slRuT%d", s, s);
            FadePath(b, act, now);
            std::snprintf(b, sizeof b, "anim-group.ed.sl%d.slRuB%d", s, s);
            FadePath(b, act, now);
        }
    }


    void DrawOptions(uint64_t now)
    {
        const Loadout cur = Current();
        const char* head = SlotHead(g.slot);
        char sec[96];
        std::snprintf(sec, sizeof sec, "anim-group.ed.edHd");
        nrui::Section(sec, 1272.0f, 2500.0f, 300.0f, head, nullptr, 45.0f);
        for (int k = 0; k < kOptRows; ++k) {
            const int i = g.off + k;
            const bool have = i < g_nopt;
            char row[64];
            std::snprintf(row, sizeof row, "anim-group.ed.op%d", k);
            Vis(row, have);
            if (!have) continue;
            const OptView v = ViewOption(g_opts[i], cur);
            const bool foc = g.col == 1 && g.opt == i;
            char b[96];
            // The cost / state word is fitted first; the EQUIPPED chip takes its
            // translated width instead of the cost text on the equipped row.
            float cw = v.eq ? nrcore::Est(engine::locale::Tr("EQUIPPED"), 30.0f) * 1.06f + 32.0f
                : core::Est(engine::locale::Tr(v.cost), 36.0f);
            if (cw > 250.0f) cw = 250.0f;
            else if (cw < 70.0f) cw = 70.0f;
            std::snprintf(b, sizeof b, "anim-group.ed.op%d.opNm%d", k, k);
            Fit(b, v.name, 1184.0f - 236.0f - cw - 30.0f, 42.0f, !foc);
            std::snprintf(b, sizeof b, "anim-group.ed.op%d.opCo%d", k, k);
            Fit(b, v.eq ? "" : v.cost, 250.0f, 36.0f);
            std::snprintf(b, sizeof b, "anim-group.ed.op%d.opEq%d", k, k);
            nrui::Chip(b, "EQUIPPED", 0.0f, 1184.0f, 30.0f);
            std::snprintf(b, sizeof b, "anim-group.ed.op%d.opEq%dBg", k, k);
            Vis(b, v.eq);
            std::snprintf(b, sizeof b, "anim-group.ed.op%d.opEq%dTx", k, k);
            Vis(b, v.eq);
            std::snprintf(b, sizeof b, "anim-group.ed.op%d.opIc%d", k, k);
            Img(b, v.icon);
            Alpha(b, foc ? 1.0f : 0.55f);
            std::snprintf(b, sizeof b, "anim-group.ed.op%d.op%dFill", k, k);
            FadePath(b, foc || g.hovOpt == i, now);
            std::snprintf(b, sizeof b, "anim-group.ed.op%d.op%dFo", k, k);
            FadePath(b, foc, now);
            Alpha(row, v.dim ? 0.45f : 1.0f);
        }
        const bool sb = g_nopt > kOptRows;
        Vis("anim-group.ed.opSbT", sb);
        Vis("anim-group.ed.opSbH", sb);
        if (sb) {
            const uint64_t thumb = W("anim-group.ed.opSbH");
            if (thumb) {
                engine::widget::Scale(thumb, 1.0f, static_cast<float>(kOptRows) / static_cast<float>(g_nopt));
                engine::widget::Pivot(thumb, 2526.0f,
                    392.0f + (1784.0f - 392.0f) * static_cast<float>(g.off) / static_cast<float>(g_nopt));
            }
        }
    }


    void DrawDetails(uint64_t now)
    {
        const Loadout cur = Current();
        const Option* op = g.opt >= 0 && g.opt < g_nopt ? &g_opts[g.opt] : nullptr;
        const OptView v = op ? ViewOption(*op, cur) : OptView{};
        char nm[160] = {}, ic[160] = {}, cs[64] = {}, ds[700] = {};
        std::snprintf(ic, sizeof ic, "%s", GU_EMPTY_ICON);
        bool showSt = false, showLv = false, showTg = false, showPu = false;
        int tgv = -1, stat[4] = {};
        char tgCo[2][24] = { {}, {} };
        uint32_t puCost = 0, puAcost = 0, puStart = 0;
        const char* puIc = GU_NONE_ICON, *puAm = nullptr;
        if (!op || op->kind == GO_NONE) {
            std::snprintf(nm, sizeof nm, "%s", v.name);
            std::snprintf(ic, sizeof ic, "%s", v.icon);
            std::snprintf(cs, sizeof cs, "%s", "FREE");
            std::snprintf(ds, sizeof ds, "%s", v.desc);
        } else if (op->kind == GO_SKILL) {
            const int id = static_cast<int>(op->row), lv = std::clamp(g_level[id], 1, 3);
            std::snprintf(nm, sizeof nm, "%s", kSkills[id].name);
            std::snprintf(ic, sizeof ic, "streaming/t2r/icons/skill-%s.png", kSkills[id].slug);
            if (SkillUnlocked(id, lv)) std::snprintf(cs, sizeof cs, "%s %d LP", Roman(lv), SkillCost(id, lv));
            else std::snprintf(cs, sizeof cs, "%s LOCKED", Roman(lv));
            showLv = true;
        } else {
            const int ws = SlotWeapon(g.slot);
            const uint32_t er = OptionRowNow(g.slot, *op, cur);
            const RowInfo shown = Row(ws, er), base = Row(ws, op->base);
            std::snprintf(nm, sizeof nm, "%s", shown.name);
            std::snprintf(ic, sizeof ic, "%s", shown.icon);
            if (shown.lp > 0) std::snprintf(cs, sizeof cs, "%d LP", shown.lp);
            else std::snprintf(cs, sizeof cs, "%s", "FREE");
            if (op->kind == GO_GUN) {
                std::snprintf(ds, sizeof ds, "%s", shown.desc);
                std::snprintf(nm, sizeof nm, "%s", shown.name && *shown.name ? shown.name : base.name);
                core::GunStatsFor(base.sid, stat);
                showSt = true;
                if (op->sj >= 0) {
                    showTg = true;
                    tgv = OptionVariant(g.slot, *op, cur);
                    const RowInfo plain = Row(ws, op->row), supp = Row(ws, static_cast<uint32_t>(op->sj));
                    if (plain.lp > 0) std::snprintf(tgCo[0], sizeof tgCo[0], "%d LP", plain.lp);
                    else std::snprintf(tgCo[0], sizeof tgCo[0], "%s", "FREE");
                    if (supp.lp > 0) std::snprintf(tgCo[1], sizeof tgCo[1], "%d LP", supp.lp);
                    else std::snprintf(tgCo[1], sizeof tgCo[1], "%s", "FREE");
                    if (tgv == 1 && shown.desc && *shown.desc) {
                        char tmp[700];
                        std::snprintf(tmp, sizeof tmp, "%s\nHides shots from appearing on enemy radar.", shown.desc);
                        std::snprintf(ds, sizeof ds, "%s", tmp);
                    } else if (tgv == 1) {
                        std::snprintf(ds, sizeof ds, "%s", "Hides shots from appearing on enemy radar.");
                    }
                }
            } else {
                const char* d0 = shown.desc ? shown.desc : "";
                std::snprintf(ds, sizeof ds, "%s%sOnce bought it is yours again at every spawn.",
                    d0, *d0 ? "\n\n" : "");
                showPu = true;
                puCost = shown.buy;
                puAcost = shown.ammoCost && shown.ammoAmount ? shown.ammoCost : 0;
                puStart = puAcost || shown.start ? shown.start : 0;
                puIc = shown.icon;
                puAm = core::AmmoIcon(shown.sid);
            }
        }
        Img("anim-group.ed.dt.dtIc", ic);
        Fit("anim-group.ed.dt.dtNm", nm, 1040.0f, 63.0f);
        Txt("anim-group.ed.dt.dtCo", cs);
        {
            char chip[96];
            std::snprintf(chip, sizeof chip, "anim-group.ed.dt.dtEq");
            const float x = 2660.0f + nrcore::Est(engine::locale::Tr(cs), 42.0f) * 1.06f + 28.0f;
            nrui::Chip(chip, "EQUIPPED", x, 0.0f, 30.0f);
            std::snprintf(chip, sizeof chip, "anim-group.ed.dt.dtEqBg");
            Vis(chip, v.eq);
            std::snprintf(chip, sizeof chip, "anim-group.ed.dt.dtEqTx");
            Vis(chip, v.eq);
        }
        Desc("anim-group.ed.dt.dtDesc", showLv ? "" : ds, 1040.0f, 39.0f,
            showTg ? 200.0f : showPu ? 420.0f : showSt ? 420.0f : 900.0f);
        Txt("anim-group.ed.dt.dtVar", "");
        Vis("anim-group.ed.dt.dtSt", showSt);
        Vis("anim-group.ed.dt.dtTg", showTg);
        Vis("anim-group.ed.dt.dtPu", showPu);
        if (showPu) {
            char p[128], nb[24];
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow0.puIc0");
            Img(p, puIc);
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow0.puN0");
            std::snprintf(nb, sizeof nb, "%u", puCost);
            Txt(p, nb);
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow0");
            Vis(p, puCost != 0);
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow1");
            Vis(p, puAcost != 0);
            if (puAcost) {
                std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow1.puIc1");
                Img(p, puAm);
                std::snprintf(p, sizeof p, "anim-group.ed.dt.dtPu.puRow1.puN1");
                std::snprintf(nb, sizeof nb, "%u", puAcost);
                Txt(p, nb);
            }
            const bool starts = puStart != 0;
            Vis("anim-group.ed.dt.dtPu.puStLb", starts);
            Vis("anim-group.ed.dt.dtPu.puStIc", starts);
            Vis("anim-group.ed.dt.dtPu.puStN", starts);
            if (starts) {
                Txt("anim-group.ed.dt.dtPu.puStLb", "Starts with:");
                Img("anim-group.ed.dt.dtPu.puStIc", puAm);
                std::snprintf(nb, sizeof nb, "%u", puStart);
                Txt("anim-group.ed.dt.dtPu.puStN", nb);
            }
        }
        for (int k = 0; k < 2; ++k) {
            char p[128];
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtTg.tgB%d.tgNm%d", k, k);
            Fit(p, k ? "SUPPRESSED" : "UNSUPPRESSED", 440.0f, 30.0f, !(showTg && tgv == k));
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtTg.tgB%d.tgCo%d", k, k);
            Txt(p, tgCo[k]);
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtTg.tgB%d.tg%dFo", k, k);
            FadePath(p, showTg && tgv == k, now);
            std::snprintf(p, sizeof p, "anim-group.ed.dt.dtTg.tgB%d.tg%dFill", k, k);
            FadePath(p, showTg && (tgv == k || g.hovTg == k), now);
        }
        Vis("anim-group.ed.dt.dtLv", showLv);
        if (showSt) {
            for (int st = 0; st < 4; ++st) {
                char p[128], nb[24];
                std::snprintf(nb, sizeof nb, "%d | 10", stat[st]);
                std::snprintf(p, sizeof p, "anim-group.ed.dt.dtSt.stN%d", st);
                Txt(p, nb);
                std::snprintf(p, sizeof p, "anim-group.ed.dt.dtSt.st%dF", st);
                Bar(p, 2660.0f, 3700.0f, 1352.0f + 128.0f * static_cast<float>(st) + 39.0f,
                    static_cast<float>(stat[st]) / 10.0f);
            }
        }
        if (showLv) {
            const int id = static_cast<int>(op->row), sk = g.slot - GS_SK1;
            const int in = OtherSkillSlot(id, sk);
            const uint64_t curv = SlotSkill(cur, sk, g_s4Current);
            for (int k = 0; k < 3; ++k) {
                const bool on = k < g_defs[id].nlv;
                char p[128], hd[96] = {};
                if (on) {
                    if (!SkillUnlocked(id, k + 1)) std::snprintf(hd, sizeof hd, "%s - LOCKED", Roman(k + 1));
                    else if (in == sk && SkillLevel(curv) == k + 1)
                        std::snprintf(hd, sizeof hd, "%s - %d LP - EQUIPPED", Roman(k + 1), SkillCost(id, k + 1));
                    else std::snprintf(hd, sizeof hd, "%s - %d LP", Roman(k + 1), SkillCost(id, k + 1));
                }
                const float a = on ? (k + 1 == g_level[id] || g.hovLvl == k ? 1.0f : 0.45f) : 0.0f;
                std::snprintf(p, sizeof p, "anim-group.ed.dt.dtLv.lvHd%d", k);
                Txt(p, hd);
                Alpha(p, a);
                std::snprintf(p, sizeof p, "anim-group.ed.dt.dtLv.lvTx%d", k);
                Txt(p, on ? SkillDescription(id, k + 1) : "");
                Alpha(p, a);
            }
        }
    }


    void DrawEdit(uint64_t now)
    {
        DrawSlots(now);
        DrawOptions(now);
        DrawDetails(now);
        char lp[32];
        LpText(lp, sizeof lp, kLpTotal - LoadoutCost(Current()));
        Txt("anim-group.ed.lpN", lp);
        Bar("anim-group.ed.lpBF", 2660.0f, 3700.0f, 355.0f,
            static_cast<float>(kLpTotal - LoadoutCost(Current())) / kLpTotal);
        PromptsEdit();
        DrawNameBox(now);
    }

} // namespace net::ui::gearup13
