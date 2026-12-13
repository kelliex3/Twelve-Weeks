#pragma once

// Helpers shared by the widget owner TUs (widget.cpp, widget-page.cpp).
// Included inside each TU before its own definitions; the anonymous
// namespace keeps every instance private to its TU.

#include "engine/script/ui/widget.hpp"

#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"

#include <windows.h>

#include <atomic>
#include <cstdint>
#include <cstring>

namespace engine::widget {

    namespace {

        // ext FeedTextW constants (clan_widgets.FEED_*)
        constexpr float kFeedPt    = 30.0f;

        // Caps of the small caches in this module.
        constexpr int      kHudCacheCap = 24;    // the ext cached 24 Hud handles by name
        constexpr size_t   kHudNameCap  = 40;    // one cached widget path
        constexpr size_t   kPathCap     = 96;    // a built widget path
        constexpr uint64_t kDueTtlMs    = 5000;  // a throttled write is served from the cache this long
        constexpr float kFeedGain  = 1.08f;
        constexpr float kFeedTrack = 1.5f;

        constexpr uintptr_t kInvalid = ~static_cast<uintptr_t>(0);

        // ---- Hud handle cache (the ext cached 24 by name) ----------------------
        struct HudEntry {
            char     rel[kHudNameCap];
            uint64_t w;
        };
        HudEntry g_hudCache[kHudCacheCap];
        int      g_hudCacheN = 0;

        // ---- Visible()/Pivot() dedup (the ext's UiPropDue) ---------------------
        struct DueEntry {
            uint64_t w;
            uint64_t v;
            uint64_t at;
        };
        constexpr int kDueCap = 64;
        DueEntry g_due[2][kDueCap];     // 0 = visible, 1 = pivot
        uint64_t g_duePage = 0;

        // The ext's LoR3(): is the R3 gear-up / picker page on top this frame? (A write of
        // the same value every frame on those pages made the engine miss draws.) Cached per
        // frame like the ext.
        bool OnR3()
        {
            const uint64_t f = ::engine::frame::Count();
            static uint64_t at = ~static_cast<uint64_t>(0);
            static bool     v  = false;
            if (f != at) {
                at = f;
                v  = Page("anim-group.t3Lines") != 0;
            }
            return v;
        }

        // "Skip a write that repeats the widget's last value" -- 5 s re-assert, cache
        // restarted when the top page changes. Returns true when the write should go out.
        bool Due(int kind, uint64_t w, uint64_t v)
        {
            const uint64_t now = ::engine::frame::Ms();
            const uint64_t tp  = TopPage();
            if (tp != g_duePage) {
                g_duePage = tp;
                memset(g_due, 0, sizeof g_due);
            }
            DueEntry* C = g_due[kind];
            for (int i = 0; i < kDueCap; i++) {
                if (C[i].w == w) {
                    if (C[i].v == v && now - C[i].at < kDueTtlMs)
                        return false;
                    C[i].v  = v;
                    C[i].at = now;
                    return true;
                }
                if (!C[i].w) {
                    C[i].w  = w;
                    C[i].v  = v;
                    C[i].at = now;
                    return true;
                }
            }
            int oldest = 0;                      // full: overwrite the stalest
            for (int i = 1; i < kDueCap; i++)
                if (C[i].at < C[oldest].at)
                    oldest = i;
            C[oldest].w  = w;
            C[oldest].v  = v;
            C[oldest].at = now;
            return true;
        }

    }

    namespace {

        // The engine widget transform the gui2 accessors hand back.
        struct WidgetTransform {
            std::uint8_t reserved000[0x20];
            float        pivot[2];      // +0x20
            std::uint8_t reserved028[0x30 - 0x28];
            float        scale[4];      // +0x30 (the first two are x / y)
            std::uint8_t reserved040[0x60 - 0x40];
        };
        static_assert(offsetof(WidgetTransform, pivot) == 0x20);
        static_assert(offsetof(WidgetTransform, scale) == 0x30);

        const WidgetTransform* TransformOf(uint64_t widget)
        {
            const uint64_t xf = DC::Call<"gui2-get-widget-transform">(widget);
            return xf && xf != kInvalid ? reinterpret_cast<const WidgetTransform*>(xf) : nullptr;
        }

    }

} // namespace engine::widget
