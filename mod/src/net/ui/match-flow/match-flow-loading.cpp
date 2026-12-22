#include "net/ui/match-flow/match-flow-internal.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/types/widget.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"

namespace net::ui::match_flow {

    void __fastcall LsSetEnabledHook(engine::types::LoadingScreen* inst, uint64_t on)
    {
        const bool swallow = g.lsOwn != 0 && !g.lsSelf && (on & 0xff) == 0;
        if (swallow) return;
        gHooks.ls.fastcall<void>(inst, on);
    }


    void EnsureLsHook()
    {
        if (gHooks.ls || gHooks.lsTried) return;
        // never stack a second detour on an already-patched prologue
        if (engine::frame::Count() < 3) return;
        gHooks.lsTried = true;
        const uintptr_t fn = ModuleBase() + ::engine::addresses::kLoadingScreenSetEnabled;
        if (!::engine::scan::Pinned(Patterns::LoadingScreen_SetEnabled, fn)) {
            TO1_LOG("mfnr: LoadingScreen::SetEnabled prologue differs - native LOADING screen stays off\n");
            return;
        }
        gHooks.ls = safetyhook::create_inline(
            reinterpret_cast<void*>(fn),
            reinterpret_cast<void*>(&LsSetEnabledHook));
        if (!gHooks.ls) {
            TO1_LOG("mfnr: LoadingScreen::SetEnabled hook failed - native LOADING screen stays off\n");
            return;
        }
        // The wrapper's call instruction at +0x4c is the locked hook route.
        struct LoadingScreenEnable {
            uint8_t reserved00[0x4c];
            struct { uint8_t op; int32_t rel32; } call;   // +0x4c
        };
        static_assert(offsetof(LoadingScreenEnable, call) == 0x4c);
        const auto* enable = reinterpret_cast<const LoadingScreenEnable*>(
            ModuleBase() + ::engine::addresses::kLoadingScreenEnable);
        const uintptr_t call = reinterpret_cast<uintptr_t>(enable ? &enable->call : nullptr);
        if (!::engine::scan::Pinned(Patterns::LoadingScreen_EnableCall, call)) {
            // Without the locked wrapper we cannot safely take the screen.
            g.lsTrampOnly = true;
            TO1_LOG("mfnr: SetEnabled wrapper differs - native LOADING screen stays off\n");
        }
        TO1_LOG("mfnr: LoadingScreen::SetEnabled hooked\n");
    }


    void LsEnable(bool on)
    {
        const uintptr_t wrap = ModuleBase() + ::engine::addresses::kLoadingScreenEnable;
        auto* inst = ::engine::exe::At<engine::types::LoadingScreen>(
            ::engine::addresses::kLoadingScreenInstance);
        if (!engine::ptr::Readable(wrap, 16) || !engine::ptr::Readable(inst, 1))
            return;
        g.lsSelf = true;
        if (on) {
            // A new loading widget starts from its template: no twin is
            // shown yet, so the first text of each pair goes on directly.
            g.lsTipCatDb = DbSlot{};
            g.lsTipDb = DbSlot{};
            g.lsSpinDb = DbSlot{};
        }
        reinterpret_cast<void(__fastcall*)(engine::types::LoadingScreen*, uint64_t)>(wrap)(
            inst, on ? 1ULL : 0ULL);
        g.lsSelf = false;
    }

    uint64_t LsRoot()
    {
        const auto* ls = ::engine::exe::At<engine::types::LoadingScreen>(
            ::engine::addresses::kLoadingScreenInstance);
        if (!engine::ptr::Readable(ls, sizeof *ls)) return 0;
        const auto* slot = ls->slot;
        const int32_t gen = ls->generation;
        if (!slot || !gen || !engine::ptr::Readable(slot, sizeof *slot)) return 0;
        const auto* wv = slot->widget;
        if (!wv || !engine::ptr::Readable(wv, sizeof *wv)) return 0;
        if (wv->generation != gen) return 0;
        return wv->path;
    }


    uint64_t LsW(const char* rel)
    {
        const uint64_t root = LsRoot();
        if (!root || !rel) return 0;
        const uint64_t w = GUI2::BUILD_WIDGET_PATH(root, rel);
        return w == ~uint64_t{ 0 } ? 0 : w;
    }


    void LsVis(const char* rel, bool on) { engine::widget::Visible(LsW(rel), on); }

    void LsTxt(const char* rel, const char* text) { engine::widget::SetText(LsW(rel), text ? text : ""); }

    void LsImg(const char* rel, const char* path) { engine::widget::SetImage(LsW(rel), path); }


    uint64_t HashText(const char* s)
    {
        return Fnv64(s);
    }


    void LsDbText(DbSlot& slot, const char* aName, const char* bName,
                  const char* text, uint64_t frame)
    {
        const uint64_t a = LsW(aName);
        if (!a) return;
        const uint64_t b = LsW(bName);
        if (slot.a != a || slot.b != b) {
            slot = DbSlot{};
            slot.a = a;
            slot.b = b;
        }
        const uint64_t h = HashText(text);
        if (slot.hash != h) {
            slot.hash = h;
            if (slot.fresh || !b) {
                slot.fresh = false;
                slot.shownB = false;
                slot.pending = false;
                engine::widget::SetText(a, text);
                engine::widget::Visible(a, true);
                if (b) engine::widget::Visible(b, false);
                return;
            }
            engine::widget::SetText(slot.shownB ? a : b, text);
            slot.pending = true;
            slot.at = frame;
        }
        if (slot.pending && frame - slot.at >= static_cast<uint64_t>(kDbSettle)) {
            slot.pending = false;
            slot.shownB = !slot.shownB;
            engine::widget::Visible(slot.shownB ? b : a, true);
            engine::widget::Visible(slot.shownB ? a : b, false);
        }
    }

    void LsEnsureMeta(uint64_t now)
    {
        if (g.lsMetaHave && now - g.lsMetaAt < kLsWatchdogMs) return;
        if (now < g.lsMetaTry) return;
        g.lsMetaTry = now + 5000;
        char text[kReplyCap];
        if (Ask(kOpMetaRead, nullptr, 0, text, sizeof text, nullptr,
                kOpMetaReply) && core::ParseMeta(g.lsMeta, text)) {
            g.lsMetaHave = true;
            g.lsMetaAt = now;
            net::clan::mission::NoteMeta(g.lsMeta);
        }
    }

    void LsFill(int map, int tip, uint64_t frame)
    {
        char b[192], p[128], q[128];
        core::MapImagePath(b, sizeof b, map);
        LsImg("t2r.mapBg", b);

        // Keep the previous picture up while the next one streams in; the
        // CLAN tip rotates its three framed shots.
        char pic[96];
        core::TipPicPath(pic, sizeof pic, tip, g.lsRot);
        const bool multi = tip >= 0 && tip < core::kTipCount
            && core::kTips[tip].npic > 1;
        if (multi) ++g.lsRot;
        LsImg("t2r.loading.ldPicOld", g.lsLastPic[0] ? g.lsLastPic : pic);
        LsImg("t2r.loading.ldPic", pic);
        std::snprintf(g.lsLastPic, sizeof g.lsLastPic, "%s", pic);

        LsTxt("t2r.loading.ldMap", core::MapName(map));
        LsTxt("t2r.loading.ldMode",
            core::ModeLabel(net::interrogation::Active() ? 1 : 0));
        char cat[64];
        core::TipCatText(cat, sizeof cat, tip);
        LsDbText(g.lsTipCatDb, "t2r.loading.ldTipCat", "t2r.loading.ldTipCatB",
                 cat, frame);
        LsDbText(g.lsTipDb, "t2r.loading.ldTip", "t2r.loading.ldTipB",
                 tip >= 0 && tip < core::kTipCount ? core::kTips[tip].text : "",
                 frame);

        const core::Meta& m = g.lsMetaHave ? g.lsMeta : g.meta;
        int day = -1;
        if (net::clan::HaveState()) {
            const net::clan::State& c = net::clan::Get();
            if (c.ok) day = c.day;
        }
        if (m.ok && core::MissionValid(m.mi)) {
            char line[160];
            core::MissionLine(line, sizeof line, m, m.mi);
            LsTxt("t2r.loading.ldMis1", line);
            core::MissionDayLine(line, sizeof line, m);
            LsTxt("t2r.loading.ldMis2", line);
            const int es = day >= 0 ? core::EventWinStart(day) : -1;
            const int ek = es >= 0 ? core::EventKindAt(es) : 0;
            for (int k = 0; k < 3; ++k) {
                std::snprintf(p, sizeof p, "t2r.loading.ldTier%d", k);
                std::snprintf(q, sizeof q, "t2r.loading.ldTier%dPct", k);
                core::MissionTierLine(b, sizeof b, m, m.mi, k);
                LsTxt(p, b);
                std::snprintf(p, sizeof p, "t2r.loading.ldTier%dIcon", k);
                LsVis(p, true);
                if (!m.mev || ek == 0)
                    LsTxt(q, "");
                else if (ek == 1)
                    LsTxt(q, core::EventGrowthPct(k));
                else {
                    std::snprintf(b, sizeof b, "-%d%%",
                                  core::EventLossPct(es, k + 1));
                    LsTxt(q, b);
                }
            }
        } else {
            char line[96];
            LsTxt("t2r.loading.ldMis1", "No mission running");
            core::NextEventLine(line, sizeof line, day,
                                day >= 0 ? core::EventNextStart(day) : -1);
            LsTxt("t2r.loading.ldMis2", line);
            for (int k = 0; k < 3; ++k) {
                std::snprintf(p, sizeof p, "t2r.loading.ldTier%d", k);
                LsTxt(p, "");
                std::snprintf(q, sizeof q, "t2r.loading.ldTier%dPct", k);
                LsTxt(q, "");
                std::snprintf(p, sizeof p, "t2r.loading.ldTier%dIcon", k);
                LsVis(p, false);
            }
        }
    }


    bool LsTake(bool first, uint64_t now, uint64_t frame)
    {
        if (g.lsOwn || !gHooks.ls || g.lsTrampOnly) return false;
        const auto* inst = ::engine::exe::At<engine::types::LoadingScreen>(
            ::engine::addresses::kLoadingScreenInstance);
        g.lsOwn = 1;
        // An enabled instance with no widget means the engine tore it
        // down: disable first so the wrapper can spawn a fresh one.
        if (engine::ptr::Readable(inst, 1)
            && *reinterpret_cast<const uint8_t*>(inst) && !LsRoot())
            LsEnable(false);
        LsEnable(true);
        const uint64_t root = LsRoot();
        if (!root) {
            // The engine refused (its own "no loading screen" conditions):
            // retry every frame until the level-load begin allows it.
            g.lsOwn = 0;
            g.lsWant = true;
            if (first)
                TO1_LOG("mfnr: SetEnabled(1) gave no loading widget yet - retrying\n");
            return false;
        }
        g.lsWant = false;
        g.lsTakeAt = now;
        g.lsTipAt = now;
        g.lsDotsAt = 0;
        g.lsDoneTake = 0;
        g.lsRot = 0;
        g.lsLastPic[0] = 0;
        g.lsTip = core::TipIndex(now);
        LsEnsureMeta(now);
        LsVis("fader", false);       // stock spinner / progress text
        LsVis("t2r", true);
        engine::widget::Alpha(LsW("t2r"), 0.0f);
        LsFill(LobbyMap(), g.lsTip, frame);
        TO1_LOG("mfnr: LOADING up on the engine screen (map %d, tip %d)\n",
                LobbyMap(), g.lsTip);
        return true;
    }


    void LsRelease(const char* why, uint64_t now)
    {
        if (g.lsOwn != 1) return;
        g.lsOwn = 2;
        g.lsRelAt = now;
        // Black under the group first, then the group fades out over it.
        HUD::FADE_TO_BLACK(static_cast<float>(core::kBlackMs) / 1000.0f,
                                  2.0f, 0.0f, 0.0f);
        TO1_LOG("mfnr: LOADING release (%s)\n", why);
    }


    void LsForceOff()
    {
        g.hornAt = 0;
        g.hornScene = 0;
        if (!g.lsOwn) return;
        g.lsOwn = 0;
        g.lsWant = false;
        g.lsReqAt = 0;
        LsEnable(false);
    }


    void LsMix()
    {
        static bool missing = false;
        if (missing) return;
        const uint64_t r = AUDIO::SET_PER_FRAME_MIXER_OVERRIDE(
            SID("mix-rl-under-black-duck-all-except-music"));
        if (r == ~uint64_t{ 0 }) missing = true;
    }


    void LsTick(uint64_t now, uint64_t frame, int phase, int sub)
    {
        if (!gHooks.ls || g.lsTrampOnly) return;
        if (g.lsOwn == 0) {
            if (g.lsWant) LsTake(false, now, frame);
            return;
        }
        if (g.lsOwn == 1) {
            if (phase != 2 || sub < 2)
                LsRelease("back on the menu", now);
            else if (sub >= 4)
                LsRelease("match started", now);
            else if (now - g.lsTakeAt > kLsWatchdogMs)
                LsRelease("load watchdog", now);
            else if (!LsRoot()) {
                // The widget was torn down under the engine's handle.
                g.lsOwn = 0;
                g.lsWant = true;
                LsTake(false, now, frame);
                return;
            }
        }
        LsMix();
        if (g.lsOwn == 1) {
            // The fade-in writes alpha once: a hitchy load must not leave
            // the group half transparent with the camera showing through.
            if (g.lsDoneTake != g.lsTakeAt) {
                const uint64_t ft = now - g.lsTakeAt;
                const float a = ft >= core::kFadeMs ? 1.0f
                    : static_cast<float>(ft) / static_cast<float>(core::kFadeMs);
                engine::widget::Alpha(LsW("t2r"), a);
                if (ft >= core::kFadeMs) g.lsDoneTake = g.lsTakeAt;
            }
            if (now - g.lsDotsAt >= core::kSpinMs) {
                g.lsDotsAt = now;
                char ld[24];
                core::SpinText(ld, sizeof ld, now);
                LsDbText(g.lsSpinDb, "t2r.loading.ldSpin", "t2r.loading.ldSpinB",
                         ld, frame);
            }
            if (now - g.lsTipAt > core::kTipMs) {
                g.lsTipAt = now;
                g.lsTip = core::TipNext(g.lsTip);
                LsFill(LobbyMap(), g.lsTip, frame);
            }
            return;
        }
        const uint64_t t = now - g.lsRelAt;
        engine::widget::Alpha(LsW("t2r"), core::ReleaseAlpha(t));
        if (t >= core::kBlackMs + core::kFadeMs) {
            g.lsOwn = 0;
            g.lsWant = false;
            LsEnable(false);
            TO1_LOG("mfnr: LOADING off (%llu ms after release)\n",
                    static_cast<unsigned long long>(t));
        }
    }

} // namespace net::ui::match_flow
