// Native owner for tools/ext/gearup13.c: the public GEAR UP entry points and the
// gunlimit seams. The page, drawing, data and launcher owners live in
// gearup13-page.cpp, gearup13-draw.cpp, gearup13-data.cpp and gearup13-select.cpp;
// the pure rules are split across the gearup13-core-*.hpp headers.
//
// Unlike the ext, this owner never patches the game image (the ext rewrote the
// GetRawInputData import) and never writes the engine's skill / perk rows (the
// ext called sk_slot_set): the 2013 skills stay in its own store and are handed
// to the lobby through the checked loadout path.

#include "gearup13.hpp"
#include "net/match/flow/match.hpp"
#include "gearup13-core.hpp"

#include "boot.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/config/locale.hpp"
#include "engine/input/menu-input.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/ui/widget.hpp"
#include "engine/core/config/window.hpp"
#include "gameplay/loadout/weapons.hpp"
#include "log.hpp"       // TO1_LOG must be visible before engine/script.hpp
#include "engine/script/script.hpp"
#include "engine/input/text-input.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/social/clan/clanperk.hpp"
#include "net/match/weapons/gunlimit.hpp"
#include "net/match/weapons/gunlimit-core.hpp"
#include "net/ui/hud/denynote.hpp"
#include "net/ui/notice/notify.hpp"
#include "net/ui/nrui/nrui.hpp"
#include "net/ui/postmatch/postmatch-screens.hpp"
#include "sid/sid.hpp"

#include <windows.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

#include "net/ui/gearup13/gearup13-data.hpp"
namespace net::ui::gearup13 {

    // ---- gunlimit seam definitions (declared in gearup13.hpp; gunlimit.cpp calls them) ----

    namespace {

    uint32_t LimitMaskOfLoadout(const Loadout& l) noexcept
    {
        const std::array<const char*, 3> ids = {
            Row(0, l.w[0]).sid,
            Row(1, l.w[1]).sid,
            Row(2, l.w[2]).sid,
        };
        return glcore::MaskOf(ids.data(), static_cast<int>(ids.size()));
    }

    Loadout LoadoutAt(int idx, uint64_t& s4) noexcept
    {
        StoreLoad();
        Loadout l = SavedLoadout(idx, s4);
        l.s4 = s4;
        return l;
    }

    } // namespace

    uint32_t LoadoutLimitMask(int idx) noexcept
    {
        uint64_t s4 = 0;
        return LimitMaskOfLoadout(LoadoutAt(idx, s4));
    }

    uint32_t IntendedLimitMask() noexcept
    {
        if (g_pending) {
            uint64_t s4 = 0;
            return LimitMaskOfLoadout(LoadoutAt(g_pending - 1, s4));
        }
        StoreLoad();
        return LimitMaskOfLoadout(Current());
    }

    int FirstAllowedLoadout(uint32_t blocked) noexcept
    {
        StoreLoad();
        auto allowed = [&](int r) noexcept {
            if (SlotOfIndex(r) < 0 && ClassOfIndex(r) < 0) return false;
            uint64_t s4 = 0;
            const Loadout l = LoadoutAt(r, s4);
            return l.w[0] != kEmptyRow && ValidLoadout(l)
                && (LimitMaskOfLoadout(l) & blocked) == 0;
        };
        // ext gl_fallback order: preset classes first, then custom slots.
        for (int r = kCustom; r < kFirstExtra; ++r)
            if (allowed(r)) return r;
        for (int r = 0; r < kCustom; ++r)
            if (allowed(r)) return r;
        for (int r = kFirstExtra; r < kFirstExtra + (g_store.n - kCustom); ++r)
            if (allowed(r)) return r;
        return -1;
    }

    void ApplyGunlimitSwitch(int idx) noexcept
    {
        if (SlotOfIndex(idx) < 0 && ClassOfIndex(idx) < 0) return;
        uint64_t s4 = 0;
        const Loadout l = LoadoutAt(idx, s4);
        g_store.active = idx;
        g_s4Current = s4;
        Loadout copy = l;
        copy.s4 = s4;
        // ext gl_switch: before the first spawn the lobby object is written at once;
        // once in the game the pick waits for the next life like any mid-match pick.
        if (net::match::liveness::Live() || postmatch::Lo() == postmatch::LoState::Match) {
            g_pending = idx + 1;
            SnapTake();
            TO1_LOG("gearup13: gunlimit switch to loadout %d pending for next life\n", idx);
        } else {
            g_pending = 0;
            WriteLobby(copy, true);
            TO1_LOG("gearup13: gunlimit switch to loadout %d applied now (pre-match)\n", idx);
        }
        StoreSave();
    }

    const char* LoadoutName(int idx, char* out, size_t cap) noexcept
    {
        return LoadoutNameText(idx, out, cap);
    }

    bool Enabled()
    {
        return NativeOn();
    }

    bool Active()
    {
        return g.up && engine::widget::TopPage() == PageId();
    }

    void OpenMatchChange()
    {
        if (!NativeOn() || !net::match::liveness::Live()) return;
        if (postmatch::Lo() == postmatch::LoState::Choose) return;
        if (Active()) return;
        if (g.up) LeavePage();
        // ext feature_match_loadout: snapshot the current life, mark LO_MATCH,
        // then push the same one list page (titled CHANGE LOADOUT).
        if (postmatch::Lo() != postmatch::LoState::Match)
            postmatch::NoteLoadoutClose();
        postmatch::NoteLoadoutOpen(true);
        EnterPage();
        PushPage();
    }

    void LocalSkillRows(uint8_t id[4], uint8_t lv[4]) noexcept
    {
        for (int k = 0; k < 4; ++k) { id[k] = 0; lv[k] = 0; }
        if (!NativeOn()) return;
        StoreLoad();
        const Loadout& l = Current();
        const uint64_t v[4] = { l.k[0], l.k[1], l.k[2], l.s4 };
        for (int k = 0; k < 4; ++k) {
            const uint64_t norm = SkillNorm(v[k]);
            const int sid = SkillId(norm), level = SkillLevel(norm);
            if (sid && SkillUnlocked(sid, level)) {
                id[k] = static_cast<uint8_t>(sid);
                lv[k] = static_cast<uint8_t>(level);
            }
        }
    }

    int LocalSkillLevel(int id) noexcept
    {
        uint8_t ids[4] = {}, levels[4] = {};
        LocalSkillRows(ids, levels);
        for (int k = 0; k < 4; ++k)
            if (ids[k] == id) return levels[k];
        return 0;
    }

    void Tick(uint64_t now)
    {
        LjTick(now);         // launcher file owner runs even when the page is disabled
        SnapTick();
        if (!NativeOn()) return;

        const uint64_t top = engine::widget::TopPage();
        const uint64_t id = PageId();
        if (top != id) {
            if (g.up) LeavePage();
            if (g.closeAt && Frame() >= g.closeAt) { g.closeAt = 0; PopPage(); }
            if (g.repushUntil && Frame() <= g.repushUntil && (postmatch::Lo() == postmatch::LoState::List
                || postmatch::Lo() == postmatch::LoState::Edit) && !OnStack()) {
                PushPage();
                return;
            }
            // Pre-match CHOOSE LOADOUT owns the list page for the whole countdown.
            // The matchflow page is closed by its own owner before this stage; do
            // not push over it while it is still up.
            if (postmatch::Lo() == postmatch::LoState::Choose) {
                if (top != StockId("matchflow") && !OnStack()) {
                    EnterPage();
                    PushPage();
                }
                return;
            }
            // The stock loadout / picker flow is replaced by the single 2013 page.
            if (IsStockLoadoutPage(top)) {
                PopPage();
                postmatch::NoteLoadoutOpen(net::match::liveness::Live());
                EnterPage();
                PushPage();
                return;
            }
            return;
        }

        // The countdown ended (or the match was cancelled): ext lo_choose() pops
        // the list so the level start sees the usual page stack.
        if (postmatch::Lo() == postmatch::LoState::Choose) {
            const int phase = net::match::Get().lobbyPhase;
            const int code = net::match::Get().FlowCode();
            if (code >= 0 && (phase != 2 || code < 100 || code >= 130)) {
                postmatch::NoteLoadoutClose();
                LeavePage();
                PopPage();
                return;
            }
        }

        if (!g.up) EnterPage();
        g.widgets = W("anim-group") != 0;
        StoreLoad();
        ScanHovers();

        if (g.nameOn) {
            NameTick(now, engine::menu_input::ClickEdge());
        } else {
            const bool click = engine::menu_input::ClickEdge();
            BackInput();
            if (g.view == 0) ListInput(now, click);
            else EditInput(now, click);
        }

        // The engine may pop the page on menu-back; re-push it inside the window.
        if (g.repushUntil && Frame() <= g.repushUntil && !OnStack()) {
            PushPage();
            return;
        }
        if (g.closeAt && Frame() >= g.closeAt) {
            g.closeAt = 0;
            LeavePage();
            PopPage();
            return;
        }
        // CHOOSE / CHANGE LOADOUT are equip-only stages: the editor is never shown.
        if (g.view == 1 && (postmatch::Lo() == postmatch::LoState::Choose
            || (net::match::liveness::Live() && postmatch::Lo() != postmatch::LoState::Match)))
            GotoList();

        PreviewTick(now);
        FadeTick(now);
        if (g.widgets) {
            if (g.view == 0) DrawList(now); else DrawEdit(now);
            DrawFades(now);
            ViewSlide(now);
            PageFade(now);
        }
        char head[96];
        const postmatch::LoState lo = postmatch::Lo();
        if (g.view == 1) {
            LoadoutNameText(g_store.active, head, sizeof head);
        } else if (lo == postmatch::LoState::Choose) {
            const int code = net::match::Get().FlowCode();
            int left = code >= 100 ? code - 100 : (code >= 0 ? code : 0);
            if (left > 99) left = 99;
            std::snprintf(head, sizeof head,
                "CHOOSE LOADOUT - <font color=\x22#F0F0F0\x22>00:%02d</font>", left);
        } else if (lo == postmatch::LoState::Match) {
            std::snprintf(head, sizeof head, "%s", "CHANGE LOADOUT");
        } else {
            std::snprintf(head, sizeof head, "%s", "GEAR UP");
        }
        // ext nr_header("GEAR UP", page): the parent is the breadcrumb, the page
        // text is the state-specific title above.
        nrui::Header("GEAR UP", head);
    }

    void Reset()
    {
        if (g.nameOn) NameEnd(false, "reset");
        g = State{};
        g_faders.clear();
        g_faderPaths.clear();
        g_pageFade = 0.0f;
        g_nopt = 0;
        g_pending = 0;
        g_snap = Snapshot{};
        g_s4Current = 0;
        g_lastDeny = 0;
        g_promptN = 0;
    }

} // namespace net::ui::gearup13
