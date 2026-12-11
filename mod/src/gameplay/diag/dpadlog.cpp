// dpadlog.c - weapon cross / d-pad / hover wheel logger (the package was never
// added to the d-pad UI, so a logger detects everything). Log prefix "dpad:".
//
// What the d-pad UI reads: ONE slot table the engine loads
// (*player-inventory-slots-v2*), 10 slots with up to 4 item ids each. This
// logger, on change only, logs: the cross / wheel engine commands (keyboard +
// mouse + pad), the script natives that answer, the item in the hand, every
// carried item of the inventory list + the gift + the shiv, and the cross
// widgets themselves (hover / state / visibility per slot).
//
// On by default in dev builds (t2r-no-dpad-log.txt = off); in release builds
// only with t2r-dpad-log.txt. Not runtime-verified.

#include "gameplay/diag/dpadlog.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/ui/gui2-low.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/core/config/window.hpp"
#include "log.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "sid/sid.hpp"

#include <cstdio>
#include <cstring>

namespace gameplay::dpadlog {

    namespace {

        // Runtime-named DC call (the tables above are data, so the compile-time
        // DC::Call<"literal"> cannot be used): the same marshalling as DC::Call.
        uint64_t DcCallName(const char* name, int argc = 0, uint64_t a0 = 0, uint64_t a1 = 0)
        {
            if (!name) return ~0ULL;
            const DcValue* rec = DcManager::Lookup(SID(name));
            if (!rec) return ~0ULL;
            const uintptr_t fn = rec->val[SCRIPT_FUNC_INDEX];
            if (!fn) return ~0ULL;
            DcValue args{};
            args.val[0] = a0;
            args.val[1] = a1;
            FUNCTION_PTR(DcValue, DcCallFunc, fn, int, DcValue*, uint64_t);
            DcValue ret = DcCallFunc(argc, &args, 0);
            return ret.val[0];
        }

        bool DplOn()
        {
#ifdef TO1_RELEASE
            return engine::flag::Present("t2r-dpad-log.txt");
#else
            return !engine::flag::Present("t2r-no-dpad-log.txt");
#endif
        }

        const char* const DPL_CMD[] = {
            "weapon-cross-open", "weapon-cross-open-press", "weapon-cross-open-toggle", "weapon-cross-mkb-open-toggle", "weapon-cross-close",
            "weapon-cross-nav-pos", "weapon-cross-nav-neg", "weapon-cross-up", "weapon-cross-down", "weapon-cross-left", "weapon-cross-right",
            "weapon-cross-up-alt", "weapon-cross-down-alt", "weapon-cross-select", "weapon-cross-select-hold", "weapon-cross-select-release",
            "weapon-cross-select-rmb", "weapon-cross-select-secondary", "weapon-cross-open-subcross", "weapon-cross-open-subcross-hold",
            "weapon-cross-close-subcross", "weapon-cross-submenu-exit", "swap-weapon-cycle", "weapon-quick-swap", "quick-swap-weapon",
            "weapon-cross-slot0", "weapon-cross-slot1", "weapon-cross-slot2", "weapon-cross-slot3", "weapon-cross-slot4", "weapon-cross-slot5",
            "weapon-cross-slot6", "weapon-cross-slot7", "weapon-cross-slot8", "inventory-slot0", "inventory-slot1", "inventory-slot2", "inventory-slot3",
            "inventory-slot4", "inventory-slot5", "inventory-slot6", "inventory-slot7", "weapon-cross-craft-press", "weapon-cross-ammo-swap",
        };
        constexpr int kNC = static_cast<int>(sizeof DPL_CMD / sizeof *DPL_CMD);

        // script natives that may tell the UI state (0 args); ones that answer ~0 are not natives
        const char* const DPL_Q[] = {
            "hud2-weapon-cross-active?", "hud2-weapon-cross-submenu-active?", "hud2-get-highlighted-weapon-cross-index", "weapon-cross-get-curr-focused-item",
            "get-weapon-cross-submenu-focused-item-id", "get-weapon-cross-inventory-count", "weapon-cross-get-scroll-mode", "weapon-cross-get-swap-mode",
            "get-weapon-cross-scroll-mode", "weapon-cross-available?", "player-can-access-weapon-cross?", "disable-weapon-cross?", "is-weapon-cross-hud-enabled?",
            "weapon-cross-mkb-selection-mode", "weapon-cross-selection-mode",
        };
        constexpr int kNQ = static_cast<int>(sizeof DPL_Q / sizeof *DPL_Q);

        const char* const DPL_ITEM[] = { "pipe-bomb", "brick", "molotov", "bottle", "health-kit", "tennis-ball", "stun-bomb", "smoke-bomb", "trap-bomb",
                                        "fire-trap", "gift", "shiv", "trap-mine", "melee-upgrade" };
        constexpr int kNI = static_cast<int>(sizeof DPL_ITEM / sizeof *DPL_ITEM);
        const char* const DPL_WPN[] = { "pistol-beretta", "pistol-glock", "pistol-revolver-taurus", "pistol-xcaliber", "pistol-cz75-enforcer", "pistol-el-diablo", "pistol-snubby",
            "shotgun-shorty", "rifle-remington-bolt", "rifle-vepr", "rifle-m14-semi", "rifle-burst", "rifle-mpx5", "rifle-assault-firefly", "rifle-galil",
            "rifle-frontier", "rifle-milsniper", "rifle-vintage", "shotgun-baserri-over-under", "shotgun-dragon", "shotgun-remington-pump", "shotgun-tactical", "bow-ellie", "bow-explosive", "crossbow",
            "flamethrower", "machete", "hatchet", "two-by-four", "baseball-bat", "fireman-axe", "pipe", "hammer", "crowbar", "switchblade", "dagger-scar-lev-player",
            "knife-survival-mel-player", "abby-unarmed", "ellie-unarmed" };
        constexpr int kNW = static_cast<int>(sizeof DPL_WPN / sizeof *DPL_WPN);

        const char* DplName(uint64_t s)
        {
            if (!s || s == ~0ULL) return "none";
            for (int i = 0; i < kNI; ++i) if (s == SID(DPL_ITEM[i])) return DPL_ITEM[i];
            for (int i = 0; i < kNW; ++i) if (s == SID(DPL_WPN[i])) return DPL_WPN[i];
            return nullptr;   // no craft / dc name owner here
        }

        void DplCarried(bool first)
        {
            static uint64_t lastSig = 1;
            static int probed = 0, natN = 0, natAt = 0, natW = 0;
            char buf[900];
            int o = 0;
            uint64_t sig = 1469598103934665603ULL;
            const uint64_t n = DcCallName("player-inventory-get-num-items");
            if (!probed) natN = n != ~0ULL;
            const int cnt = n != ~0ULL && n < 200 ? static_cast<int>(n) : 0;
            int listed = 0;
            for (int i = 0; i < cnt && o < static_cast<int>(sizeof buf) - 80; ++i) {
                uint64_t ix = static_cast<uint64_t>(i);
                const uint64_t it = DcCallName("player-inventory-get-item-at-index", 1, ix);
                if (!probed && i == 0) natAt = it != ~0ULL;
                if (!it || it == ~0ULL) continue;
                const uint64_t q = InvQty(it);
                const uint64_t iw = DcCallName("player-inventory-is-item-weapon?", 1, it);
                if (!probed && i == 0) natW = iw != ~0ULL;
                const char* nm = DplName(it);
                o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " %s%s x%llu", nm ? nm : "?", iw != ~0ULL && (iw & 0xff) ? "[w]" : "",
                    static_cast<unsigned long long>(q));
                if (!nm) o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), "(%llx)", static_cast<unsigned long long>(it));
                sig = (sig ^ it ^ (q << 48)) * 1099511628211ULL;
                listed++;
            }
            o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " | by name:");
            int nn = 0;
            for (int i = 0; i < kNI && o < static_cast<int>(sizeof buf) - 40; ++i) {
                const uint64_t q = InvQty(SID(DPL_ITEM[i]));
                if (q) {
                    o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " %s x%llu", DPL_ITEM[i], static_cast<unsigned long long>(q));
                    sig = (sig ^ SID(DPL_ITEM[i]) ^ (q << 40)) * 1099511628211ULL;
                    nn++;
                }
            }
            if (!nn) o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " none");
            o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " | weapons:");
            int nw = 0;
            for (int i = 0; i < kNW && o < static_cast<int>(sizeof buf) - 40; ++i) {
                const uint64_t id = SID(DPL_WPN[i]);
                const uint64_t hw = DcCallName("has-weapon?", 1, id);
                if (hw != ~0ULL && (hw & 0xff)) {
                    o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " %s", DPL_WPN[i]);
                    sig = (sig ^ id) * 1099511628211ULL;
                    nw++;
                }
            }
            if (!nw) o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " none");
            if (!probed) {
                probed = 1;
                TO1_LOG("dpad: carried probe - player-inventory-get-num-items %s (%llx), -get-item-at-index %s, -is-item-weapon? %s; has-weapon? over %d guns / melee",
                    natN ? "native" : "NOT a native", static_cast<unsigned long long>(n),
                    cnt ? (natAt ? "native" : "NOT a native") : "(not asked: no items)",
                    cnt ? (natW ? "native" : "NOT a native") : "-", kNW);
            }
            if (sig == lastSig) return;
            lastSig = sig;
            TO1_LOG("dpad: carried (inventory list, %d entries):%s%s", listed, buf, first ? " [first]" : "");
        }

        // ---- the cross / wheel widgets ----
        // The cross is the widget whose children are named left / right / up / down.
        struct Wheel {
            uint64_t paths[400];
            char names[400][72];
            uint32_t st[400];
            uint64_t gs[400];
            int n = 0;
            uint64_t root = 0;
            uint64_t tried = 0;
            int open = 0;
            int namesLogged = 0;
        } g_dpw;

        bool DpwFind()
        {
            if (!engine::gui2_low::Available()) return false;
            const uint64_t root = engine::gui2_low::Widget(SID("canvas")) ? SID("canvas") : SID("canvas.hudRoot");
            struct QE { uint64_t p; int parent; int depth; uint8_t dirs; };
            static QE q[5000];
            int qh = 0, qt = 0, best = -1;
            char cand[700];
            int co = 0, nc = 0;
            q[qt++] = { root, -1, 0, 0 };
            while (qh < qt) {
                const int pi = qh;
                const QE e = q[qh++];
                if (e.depth >= 12) continue;
                uint64_t c = 0;
                engine::gui2_low::FirstChild(e.p, &c);
                for (int guard = 0; c && guard < 400 && qt < 5000; ++guard) {
                    const char* nm = engine::gui2_low::Name(c);
                    const int bit = !std::strcmp(nm, "left") ? 1 : !std::strcmp(nm, "right") ? 2 : !std::strcmp(nm, "up") ? 4 : !std::strcmp(nm, "down") ? 8 : 0;
                    if (bit) {
                        q[pi].dirs |= static_cast<uint8_t>(bit);
                        if (__builtin_popcount(q[pi].dirs) >= 3 && best < 0) best = pi;
                    }
                    if (!g_dpw.namesLogged && nc < 30 && co < static_cast<int>(sizeof cand) - 70
                        && (std::strstr(nm, "over") || std::strstr(nm, "heel") || std::strstr(nm, "adial")
                            || std::strstr(nm, "ross") || std::strstr(nm, "eapon"))) {
                        co += std::snprintf(cand + co, sizeof cand - static_cast<size_t>(co), " d%d %s[%llx]", e.depth + 1, nm,
                            static_cast<unsigned long long>(c));
                        nc++;
                    }
                    q[qt++] = { c, pi, e.depth + 1, 0 };
                    uint64_t nx = 0;
                    engine::gui2_low::NextSibling(c, &nx);
                    if (!nx || nx == c) break;
                    c = nx;
                }
            }
            if (!g_dpw.namesLogged) {
                g_dpw.namesLogged = 1;
                TO1_LOG("dpad: ui names like a wheel / cross (%d walked):%s", qt, nc ? cand : " none");
            }
            if (best < 0) {
                static int nl;
                if (nl++ < 6)
                    TO1_LOG("dpad: ui - no widget with left / right / up / down children under the canvas (%d walked)", qt);
                return false;
            }
            if (q[best].parent >= 0) {
                const uint64_t pp = q[q[best].parent].p;
                const char* pn = engine::gui2_low::Name(pp);
                if (pn && std::strstr(pn, "cross")) best = q[best].parent;
            }
            g_dpw.root = q[best].p;
            {
                char chain[200];
                int k = 0, idx = best, n = 0;
                const char* nm[12];
                while (idx >= 0 && n < 12) { nm[n++] = engine::gui2_low::Name(q[idx].p); idx = q[idx].parent; }
                for (int i = n - 1; i >= 0 && k < static_cast<int>(sizeof chain) - 40; --i)
                    k += std::snprintf(chain + k, sizeof chain - static_cast<size_t>(k), "%s%s", nm[i], i ? "." : "");
                TO1_LOG("dpad: ui cross root = %s [%llx] (depth %d)", chain, static_cast<unsigned long long>(g_dpw.root), q[best].depth);
            }
            // its subtree, dotted names relative to the root
            struct SE { uint64_t p; int parent; int depth; };
            static SE sq[401];
            int h = 0, t = 0;
            g_dpw.n = 0;
            sq[t++] = { g_dpw.root, -1, 0 };
            while (h < t) {
                const SE e = sq[h++];
                if (e.depth >= 6) continue;
                uint64_t c = 0;
                engine::gui2_low::FirstChild(e.p, &c);
                for (int guard = 0; c && guard < 200 && t <= 400 && g_dpw.n < 400; ++guard) {
                    const int i = g_dpw.n++;
                    g_dpw.paths[i] = c;
                    g_dpw.st[i] = ~0u;
                    g_dpw.gs[i] = ~0ULL - 1;
                    const char* nm = engine::gui2_low::Name(c);
                    std::snprintf(g_dpw.names[i], sizeof g_dpw.names[i], "%s%s%s",
                        e.parent >= 0 ? g_dpw.names[e.parent] : "", e.parent >= 0 ? "." : "", nm ? nm : "?");
                    sq[t++] = { c, i, e.depth + 1 };
                    uint64_t nx = 0;
                    engine::gui2_low::NextSibling(c, &nx);
                    if (!nx || nx == c) break;
                    c = nx;
                }
            }
            char b[1400];
            int o = 0, part = 1;
            for (int i = 0; i < g_dpw.n; ++i) {
                o += std::snprintf(b + o, sizeof b - static_cast<size_t>(o), " %s", g_dpw.names[i]);
                if (o > static_cast<int>(sizeof b) - 90 || i == g_dpw.n - 1) {
                    TO1_LOG("dpad: ui tree (%d widgets) part %d:%s", g_dpw.n, part++, b);
                    o = 0; b[0] = 0;
                }
            }
            return true;
        }

        bool DpwIsSlot(const char* p)
        {
            const char* q = !std::strncmp(p, "listView.", 9) ? p + 9 : p;
            const char* d = std::strchr(q, '.');
            if (!d || std::strchr(d + 1, '.')) return false;
            return (!std::strncmp(q, "left.", 5) || !std::strncmp(q, "right.", 6) || !std::strncmp(q, "up.", 3) || !std::strncmp(q, "down.", 5))
                && std::strcmp(d + 1, "lines");
        }

        const char* DpwStrTex(const char* p)
        {
            const uintptr_t u = reinterpret_cast<uintptr_t>(p);
            if (u < 0x10000 || u >> 47 || !engine::ptr::Readable(u, 8)) return nullptr;
            int n = 0;
            while (n < 150 && engine::ptr::Readable(u + n, 1) && p[n] >= 0x20 && p[n] < 0x7f) ++n;
            if (n < 5 || n >= 150 || !engine::ptr::Readable(u + n, 1) || p[n]) return nullptr;
            return (std::strstr(p, ".png") || std::strstr(p, ".tga") || std::strstr(p, ".dds")) ? p : nullptr;
        }

        // the first texture path stored in a widget (its icon)
        const char* DpwTex(uint8_t* w)
        {
            for (int o = 0x3c0; o < 0x680; o += 8) {
                if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(w) + o, 8)) break;
                const uint64_t v = *reinterpret_cast<uint64_t*>(w + o);
                if (v < 0x10000 || v >> 47 || !engine::ptr::Readable(static_cast<uintptr_t>(v), 0x20)) continue;
                const char* t = DpwStrTex(reinterpret_cast<const char*>(v));
                for (int k = 0; k < 4 && !t; ++k)
                    t = DpwStrTex(reinterpret_cast<const char*>(reinterpret_cast<uint64_t*>(v)[k]));
                if (t) return t;
            }
            return nullptr;
        }

        // ext ui_rect_ss: a widget's screen rect in canvas units (gui2 transform
        // native + the engine's 4-corner reader at exe+0x20029c0), shifted into the
        // centred 16:9 layout at wider aspects (t2r-uw-rect-old.txt = unshifted).
        bool RectSs(uint64_t w, float* x0, float* y0, float* x1, float* y1)
        {
            static const uint8_t pro[7] = { 0x48, 0x89, 0x5C, 0x24, 0x18, 0x57, 0x48 };
            uint8_t* exe = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
            if (std::memcmp(exe + 0x20029c0, pro, 7) != 0) return false;
            const uint64_t xf = DcCallName("gui2-get-widget-transform", 1, w);
            if (!xf || xf == ~0ULL || !engine::ptr::Readable(static_cast<uintptr_t>(xf), 0x60)) return false;
            alignas(32) float c[16];
            reinterpret_cast<void (*)(void*, float*)>(exe + 0x20029c0)(reinterpret_cast<void*>(xf), c);
            *x0 = *x1 = c[0];
            *y0 = *y1 = c[1];
            for (int k = 1; k < 4; ++k) {
                const float x = c[k * 4], y = c[k * 4 + 1];
                if (!std::isfinite(x) || !std::isfinite(y)) return false;
                if (x < *x0) *x0 = x;
                if (x > *x1) *x1 = x;
                if (y < *y0) *y0 = y;
                if (y > *y1) *y1 = y;
            }
            constexpr float kCanvasW = 3840.0f, kCanvasH = 2160.0f;
            if (!engine::flag::Present("t2r-uw-rect-old.txt")) {
                float asp = 16.0f / 9.0f;
                RECT rc{};
                const HWND hw = GetForegroundWindow();
                if (hw && GetClientRect(hw, &rc) && rc.bottom > 0)
                    asp = static_cast<float>(rc.right) / static_cast<float>(rc.bottom);
                if (asp > 16.0f / 9.0f + 0.01f) {
                    const float xo = (kCanvasH * asp - kCanvasW) * 0.5f;
                    *x0 -= xo;
                    *x1 -= xo;
                }
            }
            return *x1 > *x0 && *y1 > *y0;
        }

        // the slot widget whose screen rect holds (x, y), else -1
        int DpwSlotAt(float x, float y)
        {
            int best = -1;
            float barea = 1e30f;
            for (int i = 0; i < g_dpw.n; ++i) {
                if (!DpwIsSlot(g_dpw.names[i])) continue;
                float x0, y0, x1, y1;
                if (!RectSs(g_dpw.paths[i], &x0, &y0, &x1, &y1)) continue;
                if (x < x0 || x > x1 || y < y0 || y > y1) continue;
                const float a = (x1 - x0) * (y1 - y0);
                if (a < barea) { barea = a; best = i; }
            }
            return best;
        }

        bool DpwHoverish(const char* p)
        {
            const char* l = std::strrchr(p, '.');
            l = l ? l + 1 : p;
            return std::strstr(l, "over") || std::strstr(l, "rompt") || std::strstr(l, "ine") || std::strstr(l, "abel")
                || std::strstr(l, "ext") || std::strstr(l, "umber") || std::strstr(l, "ighlight") || std::strstr(l, "elect")
                || std::strstr(l, "ocus");
        }

        void DpwTick(uint64_t now)
        {
            static int gsOk = -1, nl = 0, nh = 0;
            static uint64_t wantUntil = 0;
            bool want = engine::window::Focused() && engine::window::KeyDown(0x04);   // VK_MBUTTON
            for (int i = 0; i < kNC && !want; ++i)
                if (!std::strncmp(DPL_CMD[i], "weapon-cross-open", 17))
                    want = CommandActive(SID(DPL_CMD[i])) != 0;
            if (want) wantUntil = now + 8000;
            uint8_t* rw = g_dpw.root ? reinterpret_cast<uint8_t*>(engine::gui2_low::Widget(g_dpw.root)) : nullptr;
            if (!rw && want && now - g_dpw.tried > 3000) { g_dpw.tried = now; g_dpw.root = 0; if (DpwFind()) rw = reinterpret_cast<uint8_t*>(engine::gui2_low::Widget(g_dpw.root)); }
            if (!rw || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(rw), 0x418)) { g_dpw.open = 0; return; }
            if (now > wantUntil || engine::frame::Count() % 3) return;
            if (gsOk < 0) {
                const uint64_t r = DcCallName("gui2-get-widget-state", 1, g_dpw.root);
                gsOk = r != ~0ULL ? 1 : 0;
                TO1_LOG("dpad: ui gui2-get-widget-state %s", gsOk ? "answers" : "is NOT a native (states not read)");
            }
            for (int i = 0; i < g_dpw.n; ++i) {
                uint8_t* w = reinterpret_cast<uint8_t*>(engine::gui2_low::Widget(g_dpw.paths[i]));
                if (!w || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(w), 0x418)) continue;
                const float own = *reinterpret_cast<float*>(w + 0x3bc), drw = *reinterpret_cast<float*>(w + 0x2d4);
                const uint32_t qa = own < 0.05f ? 0u : own < 0.5f ? 1u : 2u, qd = drw < 0.05f ? 0u : drw < 0.5f ? 1u : 2u;
                const uint32_t st = ((w[0x229] >> 4) & 1) | (qa << 1) | (qd << 3) | (static_cast<uint32_t>(w[0x410]) << 8);
                uint64_t gs = 0;
                if (gsOk > 0) gs = DcCallName("gui2-get-widget-state", 1, g_dpw.paths[i]);
                if (st == g_dpw.st[i] && gs == g_dpw.gs[i]) continue;
                const uint32_t was = g_dpw.st[i];
                const uint64_t wgs = g_dpw.gs[i];
                g_dpw.st[i] = st;
                g_dpw.gs[i] = gs;
                if (was == ~0u) continue;   // the first read is the baseline
                if (nl++ < 3000)
                    TO1_LOG("dpad: ui %s vis %u own %.2f draw %.2f hover %u (was vis %u own-level %u draw-level %u hover %u)",
                        g_dpw.names[i], st & 1, static_cast<double>(own), static_cast<double>(drw), st >> 8,
                        was & 1, (was >> 1) & 3, (was >> 3) & 3, was >> 8);
                const bool shown = (st & 1) && qa && qd, wshown = (was & 1) && ((was >> 1) & 3) && ((was >> 3) & 3);
                if ((shown && !wshown && DpwHoverish(g_dpw.names[i])) || ((st >> 8) && !(was >> 8)) || (gsOk > 0 && gs != wgs)) {
                    int sl = -1;
                    for (int k = i; k >= 0 && sl < 0; --k) {
                        const size_t pl = std::strlen(g_dpw.names[k]);
                        if (DpwIsSlot(g_dpw.names[k]) && !std::strncmp(g_dpw.names[i], g_dpw.names[k], pl)
                            && (g_dpw.names[i][pl] == '.' || !g_dpw.names[i][pl]))
                            sl = k;
                    }
                    float x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f, cx = -1.0f, cy = -1.0f;
                    if (RectSs(g_dpw.paths[i], &x0, &y0, &x1, &y1)) { cx = (x0 + x1) * 0.5f; cy = (y0 + y1) * 0.5f; }
                    if (sl < 0 && cx >= 0.0f) {   // no ancestor slot: the slot under its centre
                        const int k = DpwSlotAt(cx, cy);
                        if (k >= 0) sl = k;
                    }
                    const char* hn = DplName(HeldItem());
                    const char* tx = nullptr;
                    if (sl >= 0) {   // the slot's subtree: the first widget with a texture path names the item
                        const size_t pl = std::strlen(g_dpw.names[sl]);
                        for (int k = sl; k < g_dpw.n && !tx; ++k) {
                            if (std::strncmp(g_dpw.names[k], g_dpw.names[sl], pl) != 0) continue;
                            if (g_dpw.names[k][pl] != '.' && g_dpw.names[k][pl]) continue;
                            uint8_t* cw = reinterpret_cast<uint8_t*>(engine::gui2_low::Widget(g_dpw.paths[k]));
                            if (cw) tx = DpwTex(cw);
                        }
                    }
                    if (nh++ < 800)
                        TO1_LOG("dpad: HIGHLIGHT %s via %s (%s) icon %s - in the hand %s",
                            sl >= 0 ? g_dpw.names[sl] : "slot ?", g_dpw.names[i],
                            (st >> 8) && !(was >> 8) ? "hovered" : gsOk > 0 && gs != wgs ? "state change" : "shown",
                            tx ? tx : "-", hn ? hn : "?");
                }
            }
        }

    } // namespace

    bool On() noexcept { return DplOn(); }

    void Tick(uint64_t nowMs)
    {
        static int probed = 0;
        static int qok[kNQ] = {}, cmdOk[kNC] = {}, cmdOn[kNC] = {}, mmb = 0;
        static uint64_t qv[kNQ] = {}, held = ~0ULL - 1, frame0 = 0;
        if (!DplOn() || !net::match::liveness::Live()) return;
        const uint64_t now = nowMs;

        if (!probed) {
            probed = 1;
            char buf[1400];
            int o = 0;
            for (int i = 0; i < kNQ; ++i) {
                const uint64_t r = DcCallName(DPL_Q[i]);
                qok[i] = r != ~0ULL ? 1 : 0;
                qv[i] = r;
                o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " %s%s", DPL_Q[i], qok[i] ? "" : "(no)");
                if (o >= static_cast<int>(sizeof buf) - 64) break;
            }
            TO1_LOG("dpad: probe - script natives (no = not a native, skipped):%s", buf);
            for (int i = 0; i < kNC; ++i) {
                const uint64_t r = CommandActive(SID(DPL_CMD[i]));
                cmdOk[i] = r != ~0ULL ? 1 : 0;
                cmdOn[i] = cmdOk[i] && (r & 0xff) ? 1 : 0;
            }
            TO1_LOG("dpad: logger on (t2r-no-dpad-log.txt = off) - the slot table the engine loads is *player-inventory-slots-v2* (exe); %d commands watched", kNC);
            frame0 = engine::frame::Count();
            held = ~0ULL - 1;
        }

        // commands: rising / falling edges
        for (int i = 0; i < kNC; ++i) {
            if (!cmdOk[i]) continue;
            const uint64_t r = CommandActive(SID(DPL_CMD[i]));
            const int on = r != ~0ULL && (r & 0xff) ? 1 : 0;
            if (on != cmdOn[i]) {
                cmdOn[i] = on;
                TO1_LOG("dpad: command %s %s", DPL_CMD[i], on ? "DOWN" : "up");
            }
        }
        const int m = engine::window::Focused() && engine::window::KeyDown(0x04) ? 1 : 0;
        if (m != mmb) { mmb = m; TO1_LOG("dpad: middle mouse button %s", m ? "DOWN (hover wheel)" : "up"); }

        // UI state natives
        for (int i = 0; i < kNQ; ++i) {
            if (!qok[i]) continue;
            const uint64_t r = DcCallName(DPL_Q[i]);
            if (r != qv[i]) {
                const char* n = (r >> 32) ? DplName(r) : nullptr;
                TO1_LOG("dpad: %s %llx -> %llx%s%s", DPL_Q[i], static_cast<unsigned long long>(qv[i]),
                    static_cast<unsigned long long>(r), n ? " = " : "", n ? n : "");
                qv[i] = r;
            }
        }

        // the hand and the pack
        const uint64_t h = HeldItem();
        if (h != held) { const char* n = DplName(h); TO1_LOG("dpad: in the hand %llx (%s)", static_cast<unsigned long long>(h), n ? n : "?"); held = h; }
        if (!(engine::frame::Count() % 15)) DplCarried(engine::frame::Count() - frame0 < 16);

        DpwTick(now);
    }

    void Reset()
    {
        g_dpw = Wheel{};
    }

    // ---- native seams --------------------------------------------------
    uint64_t InvQty(uint64_t item) noexcept
    {
        const uint64_t q = DcCallName("player-inventory-get-item-quantity", 1, item);
        return q == ~0ULL ? 0 : static_cast<uint32_t>(q);
    }
    float WidgetAlpha(uint64_t path) noexcept
    {
        const uintptr_t w = engine::gui2_low::Widget(path);
        return w ? engine::gui2_low::Alpha(w) : 0.0f;
    }
    uint32_t WidgetState(uint64_t path) noexcept
    {
        const uintptr_t w = engine::gui2_low::Widget(path);
        if (!w || !engine::ptr::Readable(w, 0x418)) return ~0u;
        const float own = *reinterpret_cast<float*>(w + 0x3bc), drw = *reinterpret_cast<float*>(w + 0x2d4);
        const uint32_t qa = own < 0.05f ? 0u : own < 0.5f ? 1u : 2u, qd = drw < 0.05f ? 0u : drw < 0.5f ? 1u : 2u;
        return ((*reinterpret_cast<uint8_t*>(w + 0x229) >> 4) & 1) | (qa << 1) | (qd << 3)
             | (static_cast<uint32_t>(*reinterpret_cast<uint8_t*>(w + 0x410)) << 8);
    }
    bool WidgetHovered(uint64_t path) noexcept
    {
        const uintptr_t w = engine::gui2_low::Widget(path);
        return w && engine::ptr::Readable(w + 0x410, 1) && *reinterpret_cast<uint8_t*>(w + 0x410) != 0;
    }
    uint64_t HeldItem() noexcept
    {
        uint64_t none = 0;
        return DcCallName("get-player-weapon-id");
    }
    uint64_t CommandActive(uint64_t command) noexcept
    {
        return DcCallName("joypad-command-active?", 1, command);
    }

} // namespace gameplay::dpadlog
