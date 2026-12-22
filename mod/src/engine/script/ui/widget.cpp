// ported from the widget helpers in tools/ext/t2r-ext.c

#include "engine/script/ui/widget.hpp"
#include "engine/core/exec/exe.hpp"

#include "log.hpp"          // TO1_LOG must precede engine/script.hpp (it uses it in a template)
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/math.hpp"
#include "engine/script/script.hpp"
#include "engine/core/config/window.hpp"

#include <windows.h>

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "engine/script/ui/widget-internal.hpp"

namespace engine::widget {



    void Scale(uint64_t w, float sx, float sy)
    {
        if (!w)
            return;
        const WidgetTransform* xf = TransformOf(w);
        if (!xf || !::engine::ptr::Readable(&xf->scale))
            return;
        float v[4] = { sx, sy, 0.0f, 0.0f };
        DC::Call<"gui2-rxfm-set-scale-ps">(xf, reinterpret_cast<uint64_t>(v));
    }

    void Pivot(uint64_t w, float x, float y)
    {
        if (!w)
            return;
        union { float f; uint32_t u; } qx = { x }, qy = { y };
        const uint64_t key = engine::math::Pack32(qx.u, qy.u);
        if (OnR3() && !Due(1, w, key))
            return;
        const WidgetTransform* xf = TransformOf(w);
        if (!xf || !::engine::ptr::Readable(&xf->pivot))
            return;
        float v[4] = { x, y, 0.0f, 0.0f };
        DC::Call<"gui2-rxfm-set-pivot-as">(xf, reinterpret_cast<uint64_t>(v));
    }

    bool PivotGet(uint64_t w, float* x, float* y)
    {
        if (!w)
            return false;
        const WidgetTransform* xf = TransformOf(w);
        if (!xf || !::engine::ptr::Readable(&xf->pivot))
            return false;
        const float* p = xf->pivot;
        if (!::engine::math::IsFinite(p[0]) || !::engine::math::IsFinite(p[1]))
            return false;
        if (x) *x = p[0];
        if (y) *y = p[1];
        return true;
    }

    bool ScaleGet(uint64_t w, float* sx, float* sy)
    {
        if (!w)
            return false;
        const WidgetTransform* xf = TransformOf(w);
        if (!xf || !::engine::ptr::Readable(&xf->scale))
            return false;
        const float* p = xf->scale;
        if (!::engine::math::IsFinite(p[0]) || !::engine::math::IsFinite(p[1]))
            return false;
        if (p[0] <= 0.05f || p[0] >= 20.0f || p[1] <= 0.05f || p[1] >= 20.0f)
            return false;
        if (sx) *sx = p[0];
        if (sy) *sy = p[1];
        return true;
    }

    namespace {

        struct ObserverEntry {
            int          id = 0;
            int          priority = 0;
            TextObserver fn = nullptr;
            void*        user = nullptr;
        };

        constexpr int kObserverCap = 16;
        ObserverEntry g_observers[kObserverCap];
        int           g_observerN = 0;
        int           g_nextObserverId = 1;
        std::atomic_flag g_textLock = ATOMIC_FLAG_INIT;

        thread_local int  g_dispatchDepth = 0;
        thread_local bool g_ownEngineWrite = false;

        // Ext order is meaningful (the SEARCHING rewrite must run before the
        // localisation / header swaps), so insert by priority and keep insertion
        // order inside one priority.
        void Dispatch(uint64_t w, const char** text)
        {
            if (!w || !text || !*text || g_dispatchDepth > 0)
                return;
            while (g_textLock.test_and_set(std::memory_order_acquire))
                ::YieldProcessor();
            g_dispatchDepth = 1;
            const int n = g_observerN;
            for (int i = 0; i < n && *text; ++i) {
                TextObserver fn = g_observers[i].fn;
                if (fn)
                    fn(w, text, g_observers[i].user);
            }
            g_dispatchDepth = 0;
            g_textLock.clear(std::memory_order_release);
        }

    } // namespace

    int AddTextObserver(TextObserver fn, void* user, int priority)
    {
        if (!fn || g_observerN >= kObserverCap)
            return 0;
        const int id = g_nextObserverId++;
        int at = g_observerN;
        for (int i = 0; i < g_observerN; ++i)
            if (g_observers[i].priority > priority) { at = i; break; }
        for (int i = g_observerN; i > at; --i)
            g_observers[i] = g_observers[i - 1];
        g_observers[at] = ObserverEntry{ id, priority, fn, user };
        ++g_observerN;
        return id;
    }

    void RemoveTextObserver(int id)
    {
        for (int i = 0; i < g_observerN; ++i) {
            if (g_observers[i].id != id)
                continue;
            for (int k = i; k + 1 < g_observerN; ++k)
                g_observers[k] = g_observers[k + 1];
            g_observers[--g_observerN] = ObserverEntry{};
            return;
        }
    }

    void NotifyRawText(uint64_t widget, const char** text)
    {
        if (g_ownEngineWrite)
            return;
        Dispatch(widget, text);
    }

    void SetText(uint64_t w, const char* text)
    {
        if (!w)
            return;
        const char* value = text ? text : "";
        Dispatch(w, &value);
        // The raw setter hook sees this GUI2 call too. Tag it so the hook does not
        // dispatch the same write to every observer a second time.
        g_ownEngineWrite = true;
        GUI2::SET_WIDGET_TEXT(w, value);
        g_ownEngineWrite = false;
    }

    void SetImage(uint64_t w, const char* path)
    {
        if (!w || !path)
            return;
        GUI2::SET_WIDGET_IMAGE(w, path);
    }

    // ---- mouse navigation (ext UiRectSs / UiMouseOver / UiOverViewport) ---------------


    namespace {

        // UTF-8 byte tests for the width estimate.
        constexpr unsigned char kUtf8ContinuationMask = 0xC0;
        constexpr unsigned char kUtf8Continuation = 0x80;
        constexpr unsigned char kUtf8NonAscii = 0x80;

        // Inline-markup delimiters (<tag>).
        constexpr char kTagOpen = '<';
        constexpr char kTagClose = '>';

        // Estimated advance width in em per character class.
        constexpr float kEmSpace       = 0.34f;
        constexpr float kEmNarrowPunct = 0.30f;
        constexpr float kEmNarrow      = 0.40f;
        constexpr float kEmWideLower   = 0.92f;
        constexpr float kEmWideUpper   = 1.00f;
        constexpr float kEmUpper       = 0.80f;
        constexpr float kEmDigit       = 0.72f;
        constexpr float kEmNonAscii    = 0.66f;
        constexpr float kEmDefault     = 0.64f;

        float EmWidth(unsigned char c)
        {
            if (c == ' ')                      return kEmSpace;
            if (strchr(".,:;'!|`", c))          return kEmNarrowPunct;
            if (strchr("ilIjtfr()-/", c))       return kEmNarrow;
            if (c == 'm' || c == 'w')           return kEmWideLower;
            if (c == 'M' || c == 'W')           return kEmWideUpper;
            if (c >= 'A' && c <= 'Z')           return kEmUpper;
            if (c >= '0' && c <= '9')           return kEmDigit;
            if (c >= kUtf8NonAscii)             return kEmNonAscii;
            return kEmDefault;
        }

    }

    float TextWidth(const char* s, float scale)
    {
        if (!s)
            return 0.0f;
        float w = 0.0f;
        int tag = 0;
        for (const unsigned char* p = reinterpret_cast<const unsigned char*>(s); *p; p++) {
            const unsigned char c = *p;
            if (c == kTagOpen) { tag = 1; continue; }
            if (tag) { if (c == kTagClose) tag = 0; continue; }
            if ((c & kUtf8ContinuationMask) == kUtf8Continuation) continue;
            w += EmWidth(c) * kFeedPt * kFeedGain * scale + kFeedTrack;
        }
        return w;
    }

    namespace {

        // Wrap's buffers and output guards.
        constexpr size_t kWordCap = 100;    // one word
        constexpr size_t kOutReserve = 8;   // room kept for a newline + NUL
        constexpr size_t kOutTail = 2;      // room kept for one char + NUL

    }

    int Wrap(const char* s, char* out, size_t cap, float wrapWidth, float scale, int maxLines)
    {
        if (!s || !out || cap == 0)
            return 0;
        if (maxLines < 1)
            maxLines = 1;

        size_t o = 0;
        int    lines = 1;
        float  lw = 0.0f;
        const char* p = s;
        while (*p && o + kOutReserve < cap) {
            const char* e = p;
            while (*e && *e != ' ' && *e != '\n')
                e++;
            char word[kWordCap];
            size_t wl = static_cast<size_t>(e - p);
            if (wl > sizeof word - 1)
                wl = sizeof word - 1;
            memcpy(word, p, wl);
            word[wl] = 0;

            const float ww = TextWidth(word, scale);
            const float sp = TextWidth(" ", scale);
            if (lw > 0.0f && lw + sp + ww > wrapWidth && lines < maxLines) {
                out[o++] = '\n';
                lines++;
                lw = 0.0f;
            }
            else if (lw > 0.0f) {
                out[o++] = ' ';
                lw += sp;
            }
            for (size_t i = 0; i < wl && o + kOutTail < cap; i++)
                out[o++] = word[i];
            lw += ww;

            p = e;
            if (*p == '\n') {
                if (lines < maxLines) {
                    out[o++] = '\n';
                    lines++;
                    lw = 0.0f;
                }
                p++;
            }
            else {
                while (*p == ' ')
                    p++;
            }
        }
        out[o] = 0;
        return lines;
    }




}
