// The cross / wheel widget half of dpadlog: find the widget whose children are
// named left / right / up / down, list its subtree, and log the per-widget
// visible / alpha / hover changes while the cross is shown. The widget layout
// lives in engine/types/widget.hpp; the public seams here are WidgetAlpha /
// WidgetState / WidgetHovered, plus detail::TickWidgets.

#include "gameplay/diag/dpadlog.hpp"
#include "gameplay/diag/dpadlog-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "engine/script/ui/gui2-low.hpp"
#include "engine/script/ui/widget.hpp"
#include "engine/types/widget.hpp"
#include "log.hpp"
#include "sid/sid.hpp"

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace gameplay::dpadlog {

    namespace {

        // ---- the widget state the logger compares -------------------------------
        // The ext's packed state, as a bitfield: visible, own / draw alpha
        // level (2 bits each) and hovered.
        union WidgetStateBits {
            uint32_t raw;
            struct {
                uint32_t visible : 1;   // bit 0
                uint32_t own     : 2;   // bits 1-2
                uint32_t draw    : 2;   // bits 3-4
                uint32_t unused  : 3;   // bits 5-7
                uint32_t hovered : 1;   // bit 8
                uint32_t rest    : 23;
            };
            static constexpr WidgetStateBits From(uint32_t v) noexcept
            {
                WidgetStateBits s{};
                s.raw = v;
                return s;
            }
        };
        static_assert(sizeof(WidgetStateBits) == 4);
        constexpr float    kAlphaOff      = 0.05f;   // below: invisible
        constexpr float    kAlphaHalf     = 0.5f;    // below: half drawn

        uint32_t AlphaLevel(float a)
        {
            return a < kAlphaOff ? 0u : a < kAlphaHalf ? 1u : 2u;
        }

        // One readable widget's fields and the packed state derived from them.
        struct WidgetSnapshot {
            WidgetStateBits state;
            float           own;
            float           draw;
        };

        WidgetSnapshot Snapshot(uintptr_t w)
        {
            const auto* view = reinterpret_cast<const engine::types::WidgetView*>(w);
            const auto flags = engine::ptr::Load<engine::types::WidgetFlagBits>(&view->flags);
            const float own  = engine::ptr::Load<float>(&view->ownAlpha);
            const float draw = engine::ptr::Load<float>(&view->drawAlpha);
            const std::uint8_t hover = engine::types::WidgetHovered(view) ? 1 : 0;
            WidgetStateBits state{};
            state.visible = flags.visible ? 1u : 0u;
            state.own     = AlphaLevel(own);
            state.draw    = AlphaLevel(draw);
            state.hovered = hover;
            return { state, own, draw };
        }

        // ---- pointer / string probes --------------------------------------------
        // The engine's user-space pointer range (the ext's `(uint64_t)p < 0x10000
        // || (uint64_t)p >> 47` test).
        constexpr uintptr_t kMinUserPointer = 0x10000;
        constexpr int       kUserPointerBits = 47;

        bool PlausiblePointer(uintptr_t p)
        {
            return p >= kMinUserPointer && !(p >> kUserPointerBits);
        }

        constexpr int kMaxTexturePath = 150;
        constexpr int kMinTexturePath = 5;
        constexpr char kPrintableFirst = 0x20;
        constexpr char kPrintableLast  = 0x7f;   // exclusive
        const char* const kTextureExt[] = { ".png", ".tga", ".dds" };

        bool HasTextureExt(const char* p)
        {
            for (const char* ext : kTextureExt)
                if (std::strstr(p, ext))
                    return true;
            return false;
        }

        const char* DpwStrTex(const char* p)
        {
            const uintptr_t u = reinterpret_cast<uintptr_t>(p);
            if (!PlausiblePointer(u) || !engine::ptr::Readable(u, 8))
                return nullptr;
            int n = 0;
            while (n < kMaxTexturePath && engine::ptr::Readable(u + n, 1)
                && p[n] >= kPrintableFirst && p[n] < kPrintableLast)
                ++n;
            if (n < kMinTexturePath || n >= kMaxTexturePath
                || !engine::ptr::Readable(u + n, 1) || p[n])
                return nullptr;
            return HasTextureExt(p) ? p : nullptr;
        }

        // The first texture path stored in a widget (its icon).
        const char* DpwTex(uint8_t* w)
        {
            const auto* view = reinterpret_cast<const engine::types::WidgetView*>(w);
            for (std::size_t i = 0; i < engine::types::kWidgetIconSlots; ++i) {
                if (!engine::ptr::Readable(&view->icons[i]))
                    break;
                const uint64_t v = view->icons[i];
                const auto* array = reinterpret_cast<const uint64_t*>(v);
                if (!PlausiblePointer(static_cast<uintptr_t>(v))
                    || !engine::ptr::ReadableArray(array, engine::types::kWidgetIconArray))
                    continue;
                const char* t = DpwStrTex(reinterpret_cast<const char*>(v));
                for (int k = 0; k < engine::types::kWidgetIconArray && !t; ++k)
                    t = DpwStrTex(reinterpret_cast<const char*>(array[k]));
                if (t)
                    return t;
            }
            return nullptr;
        }

        // ---- the wheel buffer and the tree walks --------------------------------
        constexpr int kWheelSlots       = 400;   // DPW_MAX
        constexpr int kWheelNameLen     = 72;
        constexpr int kWalkDepth        = 12;
        constexpr int kWalkQueue        = 5000;
        constexpr int kWalkChildGuard   = 400;
        constexpr int kCandidateMax     = 30;
        constexpr int kCandidateCap     = 700;
        constexpr int kCandidateReserve = 70;
        constexpr int kNoCrossLogCap    = 6;
        constexpr int kSubtreeDepth     = 6;
        constexpr int kSubtreeQueue     = 401;
        constexpr int kSubtreeGuard     = 200;
        constexpr int kChainDepth       = 12;
        constexpr int kChainCap         = 200;
        constexpr int kChainReserve     = 40;
        constexpr int kTreeLineCap      = 1400;
        constexpr int kTreeLineReserve  = 90;
        constexpr int kCrossMinDirs    = 3;

        enum DirBit : uint8_t {
            kDirLeft  = 1,
            kDirRight = 2,
            kDirUp    = 4,
            kDirDown  = 8,
        };

        DirBit DirOf(const char* name)
        {
            if (!std::strcmp(name, "left"))  return kDirLeft;
            if (!std::strcmp(name, "right")) return kDirRight;
            if (!std::strcmp(name, "up"))    return kDirUp;
            if (!std::strcmp(name, "down"))  return kDirDown;
            return static_cast<DirBit>(0);
        }

        constexpr char kCanvasPath[]   = "canvas";
        constexpr char kHudRootPath[]  = "canvas.hudRoot";

        struct Wheel {
            uint64_t paths[kWheelSlots];
            char     names[kWheelSlots][kWheelNameLen];
            WidgetStateBits st[kWheelSlots];
            uint64_t gs[kWheelSlots];
            int      n = 0;
            uint64_t root = 0;
            uint64_t tried = 0;
            int      open = 0;
            int      namesLogged = 0;
        } g_dpw;

        bool DpwFind()
        {
            if (!engine::gui2_low::Available())
                return false;
            const uint64_t root = engine::gui2_low::Widget(SID(kCanvasPath))
                ? SID(kCanvasPath) : SID(kHudRootPath);

            struct QE { uint64_t p; int parent; int depth; uint8_t dirs; };
            static QE queue[kWalkQueue];
            int qh = 0, qt = 0, best = -1;
            char cand[kCandidateCap];
            int co = 0, nc = 0;
            queue[qt++] = { root, -1, 0, 0 };
            while (qh < qt) {
                const int pi = qh;
                const QE e = queue[qh++];
                if (e.depth >= kWalkDepth)
                    continue;
                uint64_t c = 0;
                engine::gui2_low::FirstChild(e.p, &c);
                for (int guard = 0; c && guard < kWalkChildGuard && qt < kWalkQueue; ++guard) {
                    const char* nm = engine::gui2_low::Name(c);
                    const DirBit bit = DirOf(nm);
                    if (bit) {
                        queue[pi].dirs |= static_cast<uint8_t>(bit);
                        if (__builtin_popcount(queue[pi].dirs) >= kCrossMinDirs && best < 0)
                            best = pi;
                    }
                    if (!g_dpw.namesLogged && nc < kCandidateMax
                        && co < static_cast<int>(sizeof cand) - kCandidateReserve
                        && (std::strstr(nm, "over") || std::strstr(nm, "heel") || std::strstr(nm, "adial")
                            || std::strstr(nm, "ross") || std::strstr(nm, "eapon"))) {
                        co += std::snprintf(cand + co, sizeof cand - static_cast<size_t>(co), " d%d %s[%llx]",
                            e.depth + 1, nm, static_cast<unsigned long long>(c));
                        nc++;
                    }
                    queue[qt++] = { c, pi, e.depth + 1, 0 };
                    uint64_t nx = 0;
                    engine::gui2_low::NextSibling(c, &nx);
                    if (!nx || nx == c)
                        break;
                    c = nx;
                }
            }
            if (!g_dpw.namesLogged) {
                g_dpw.namesLogged = 1;
                TO1_LOG("dpad: ui names like a wheel / cross (%d walked):%s", qt, nc ? cand : " none");
            }
            if (best < 0) {
                static int nl;
                if (nl++ < kNoCrossLogCap)
                    TO1_LOG("dpad: ui - no widget with left / right / up / down children under the canvas (%d walked)", qt);
                return false;
            }
            if (queue[best].parent >= 0) {
                const uint64_t pp = queue[queue[best].parent].p;
                const char* pn = engine::gui2_low::Name(pp);
                if (pn && std::strstr(pn, "cross"))
                    best = queue[best].parent;
            }
            g_dpw.root = queue[best].p;
            {
                char chain[kChainCap];
                int k = 0, idx = best, n = 0;
                const char* nm[kChainDepth];
                while (idx >= 0 && n < kChainDepth) {
                    nm[n++] = engine::gui2_low::Name(queue[idx].p);
                    idx = queue[idx].parent;
                }
                for (int i = n - 1; i >= 0 && k < static_cast<int>(sizeof chain) - kChainReserve; --i)
                    k += std::snprintf(chain + k, sizeof chain - static_cast<size_t>(k), "%s%s",
                        nm[i], i ? "." : "");
                TO1_LOG("dpad: ui cross root = %s [%llx] (depth %d)", chain,
                    static_cast<unsigned long long>(g_dpw.root), queue[best].depth);
            }

            // its subtree, dotted names relative to the root
            struct SE { uint64_t p; int parent; int depth; };
            static SE sq[kSubtreeQueue];
            int h = 0, t = 0;
            g_dpw.n = 0;
            sq[t++] = { g_dpw.root, -1, 0 };
            while (h < t) {
                const SE e = sq[h++];
                if (e.depth >= kSubtreeDepth)
                    continue;
                uint64_t c = 0;
                engine::gui2_low::FirstChild(e.p, &c);
                for (int guard = 0; c && guard < kSubtreeGuard && t <= kSubtreeQueue - 1 && g_dpw.n < kWheelSlots; ++guard) {
                    const int i = g_dpw.n++;
                    g_dpw.paths[i] = c;
                    g_dpw.st[i] = WidgetStateBits::From(detail::kNoState);
                    g_dpw.gs[i] = detail::kUnset;
                    const char* nm = engine::gui2_low::Name(c);
                    std::snprintf(g_dpw.names[i], sizeof g_dpw.names[i], "%s%s%s",
                        e.parent >= 0 ? g_dpw.names[e.parent] : "", e.parent >= 0 ? "." : "",
                        nm ? nm : "?");
                    sq[t++] = { c, i, e.depth + 1 };
                    uint64_t nx = 0;
                    engine::gui2_low::NextSibling(c, &nx);
                    if (!nx || nx == c)
                        break;
                    c = nx;
                }
            }
            char b[kTreeLineCap];
            int o = 0, part = 1;
            for (int i = 0; i < g_dpw.n; ++i) {
                o += std::snprintf(b + o, sizeof b - static_cast<size_t>(o), " %s", g_dpw.names[i]);
                if (o > static_cast<int>(sizeof b) - kTreeLineReserve || i == g_dpw.n - 1) {
                    TO1_LOG("dpad: ui tree (%d widgets) part %d:%s", g_dpw.n, part++, b);
                    o = 0;
                    b[0] = 0;
                }
            }
            return true;
        }

        bool DpwIsSlot(const char* p)
        {
            constexpr char kListPrefix[] = "listView.";
            constexpr char kLinesName[]  = "lines";
            const char* q = !std::strncmp(p, kListPrefix, sizeof kListPrefix - 1)
                ? p + sizeof kListPrefix - 1 : p;
            const char* d = std::strchr(q, '.');
            if (!d || std::strchr(d + 1, '.'))
                return false;
            return (!std::strncmp(q, "left.", sizeof "left." - 1)
                    || !std::strncmp(q, "right.", sizeof "right." - 1)
                    || !std::strncmp(q, "up.", sizeof "up." - 1)
                    || !std::strncmp(q, "down.", sizeof "down." - 1))
                && std::strcmp(d + 1, kLinesName);
        }

        // ext ui_rect_ss: a widget's screen rect in canvas units, shifted into
        // the centred 16:9 layout at wider aspects (t2r-uw-rect-old.txt =
        // unshifted). The pinned 4-corner reader is engine::widget::WidgetRect's;
        // only the ultrawide shift is this logger's.
        constexpr float kCanvasW = 3840.0f;
        constexpr float kCanvasH = 2160.0f;
        constexpr float kBaseAspect = 16.0f / 9.0f;
        constexpr float kAspectEpsilon = 0.01f;

        bool RectSs(uint64_t w, float* x0, float* y0, float* x1, float* y1)
        {
            if (!engine::widget::WidgetRect(w, x0, y0, x1, y1))
                return false;
            if (!engine::flag::Present("t2r-uw-rect-old.txt")) {
                float asp = kBaseAspect;
                RECT rc{};
                const HWND hw = GetForegroundWindow();
                if (hw && GetClientRect(hw, &rc) && rc.bottom > 0)
                    asp = static_cast<float>(rc.right) / static_cast<float>(rc.bottom);
                if (asp > kBaseAspect + kAspectEpsilon) {
                    const float xo = (kCanvasH * asp - kCanvasW) * 0.5f;
                    *x0 -= xo;
                    *x1 -= xo;
                }
            }
            return *x1 > *x0 && *y1 > *y0;
        }

        constexpr float kNoArea = 1e30f;

        // The slot widget whose screen rect holds (x, y), else -1.
        int DpwSlotAt(float x, float y)
        {
            int best = -1;
            float barea = kNoArea;
            for (int i = 0; i < g_dpw.n; ++i) {
                if (!DpwIsSlot(g_dpw.names[i]))
                    continue;
                float x0, y0, x1, y1;
                if (!RectSs(g_dpw.paths[i], &x0, &y0, &x1, &y1))
                    continue;
                if (x < x0 || x > x1 || y < y0 || y > y1)
                    continue;
                const float a = (x1 - x0) * (y1 - y0);
                if (a < barea) {
                    barea = a;
                    best = i;
                }
            }
            return best;
        }

        const char* const kHoverWords[] = {
            "over", "rompt", "ine", "abel", "ext", "umber", "ighlight", "elect", "ocus",
        };

        bool DpwHoverish(const char* p)
        {
            const char* l = std::strrchr(p, '.');
            l = l ? l + 1 : p;
            for (const char* w : kHoverWords)
                if (std::strstr(l, w))
                    return true;
            return false;
        }

        constexpr uint64_t kWantHoldMs     = 8000;
        constexpr uint64_t kFindRetryMs    = 3000;
        constexpr uint64_t kPollEveryFrames = 3;
        constexpr int      kWidgetLogCap   = 3000;
        constexpr int      kHighlightLogCap = 800;
        constexpr float    kNoCoord        = -1.0f;

        void DpwTick(uint64_t now, bool want)
        {
            static int gsOk = -1, nl = 0, nh = 0;
            static uint64_t wantUntil = 0;
            if (want)
                wantUntil = now + kWantHoldMs;
            uint8_t* rw = g_dpw.root
                ? reinterpret_cast<uint8_t*>(engine::gui2_low::Widget(g_dpw.root)) : nullptr;
            if (!rw && want && now - g_dpw.tried > kFindRetryMs) {
                g_dpw.tried = now;
                g_dpw.root = 0;
                if (DpwFind())
                    rw = reinterpret_cast<uint8_t*>(engine::gui2_low::Widget(g_dpw.root));
            }
            if (!rw || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(rw), sizeof(engine::types::WidgetView))) {
                g_dpw.open = 0;
                return;
            }
            if (now > wantUntil || engine::frame::Count() % kPollEveryFrames)
                return;
            if (gsOk < 0) {
                const uint64_t r = detail::DcName("gui2-get-widget-state", 1, g_dpw.root);
                gsOk = r != detail::kNoAnswer ? 1 : 0;
                TO1_LOG("dpad: ui gui2-get-widget-state %s",
                    gsOk ? "answers" : "is NOT a native (states not read)");
            }
            for (int i = 0; i < g_dpw.n; ++i) {
                uint8_t* w = reinterpret_cast<uint8_t*>(engine::gui2_low::Widget(g_dpw.paths[i]));
                if (!w || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(w), sizeof(engine::types::WidgetView)))
                    continue;
                const WidgetSnapshot s = Snapshot(reinterpret_cast<uintptr_t>(w));
                const WidgetStateBits st = s.state;
                uint64_t gs = 0;
                if (gsOk > 0)
                    gs = detail::DcName("gui2-get-widget-state", 1, g_dpw.paths[i]);
                if (st.raw == g_dpw.st[i].raw && gs == g_dpw.gs[i])
                    continue;
                const WidgetStateBits was = g_dpw.st[i];
                const uint64_t wgs = g_dpw.gs[i];
                g_dpw.st[i] = st;
                g_dpw.gs[i] = gs;
                if (was.raw == detail::kNoState)
                    continue;   // the first read is the baseline
                if (nl++ < kWidgetLogCap)
                    TO1_LOG("dpad: ui %s vis %u own %.2f draw %.2f hover %u (was vis %u own-level %u draw-level %u hover %u)",
                        g_dpw.names[i], st.visible, static_cast<double>(s.own), static_cast<double>(s.draw),
                        st.hovered, was.visible, was.own, was.draw, was.hovered);
                const bool shown = st.visible && st.own && st.draw;
                const bool wshown = was.visible && was.own && was.draw;
                if ((shown && !wshown && DpwHoverish(g_dpw.names[i]))
                    || (st.hovered && !was.hovered)
                    || (gsOk > 0 && gs != wgs)) {
                    int sl = -1;
                    for (int k = i; k >= 0 && sl < 0; --k) {
                        const size_t pl = std::strlen(g_dpw.names[k]);
                        if (DpwIsSlot(g_dpw.names[k]) && !std::strncmp(g_dpw.names[i], g_dpw.names[k], pl)
                            && (g_dpw.names[i][pl] == '.' || !g_dpw.names[i][pl]))
                            sl = k;
                    }
                    float x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f, cx = kNoCoord, cy = kNoCoord;
                    if (RectSs(g_dpw.paths[i], &x0, &y0, &x1, &y1)) {
                        cx = (x0 + x1) * 0.5f;
                        cy = (y0 + y1) * 0.5f;
                    }
                    if (sl < 0 && cx >= 0.0f) {   // no ancestor slot: the slot under its centre
                        const int k = DpwSlotAt(cx, cy);
                        if (k >= 0)
                            sl = k;
                    }
                    const char* hn = detail::ItemName(HeldItem());
                    const char* tx = nullptr;
                    if (sl >= 0) {   // the slot's subtree: the first widget with a texture path names the item
                        const size_t pl = std::strlen(g_dpw.names[sl]);
                        for (int k = sl; k < g_dpw.n && !tx; ++k) {
                            if (std::strncmp(g_dpw.names[k], g_dpw.names[sl], pl) != 0)
                                continue;
                            if (g_dpw.names[k][pl] != '.' && g_dpw.names[k][pl])
                                continue;
                            uint8_t* cw = reinterpret_cast<uint8_t*>(engine::gui2_low::Widget(g_dpw.paths[k]));
                            if (cw)
                                tx = DpwTex(cw);
                        }
                    }
                    if (nh++ < kHighlightLogCap)
                        TO1_LOG("dpad: HIGHLIGHT %s via %s (%s) icon %s - in the hand %s",
                            sl >= 0 ? g_dpw.names[sl] : "slot ?", g_dpw.names[i],
                            st.hovered && !was.hovered ? "hovered"
                                : gsOk > 0 && gs != wgs ? "state change" : "shown",
                            tx ? tx : "-", hn ? hn : "?");
                }
            }
        }

    } // namespace

    float WidgetAlpha(uint64_t path) noexcept
    {
        const uintptr_t w = engine::gui2_low::Widget(path);
        return w ? engine::gui2_low::Alpha(w) : 0.0f;
    }

    uint32_t WidgetState(uint64_t path) noexcept
    {
        const uintptr_t w = engine::gui2_low::Widget(path);
        if (!w || !engine::ptr::Readable(w, sizeof(engine::types::WidgetView)))
            return detail::kNoState;
        return Snapshot(w).state.raw;
    }

    bool WidgetHovered(uint64_t path) noexcept
    {
        const uintptr_t w = engine::gui2_low::Widget(path);
        if (!w)
            return false;
        const auto* view = reinterpret_cast<const engine::types::WidgetView*>(w);
        return engine::types::WidgetHovered(view);
    }

    namespace detail {

        void TickWidgets(uint64_t nowMs, bool want)
        {
            DpwTick(nowMs, want);
        }

        void ResetWidgets()
        {
            g_dpw = Wheel{};
        }

    } // namespace detail

} // namespace gameplay::dpadlog
