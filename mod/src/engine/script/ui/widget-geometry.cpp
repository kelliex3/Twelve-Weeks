// ported from the widget helpers in tools/ext/t2r-ext.c

#include "engine/core/math.hpp"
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
#include "engine/script/script.hpp"
#include "engine/core/config/window.hpp"

#include <windows.h>

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "engine/script/ui/widget-internal.hpp"

namespace engine::widget {

    bool WidgetRect(uint64_t w, float* x0, float* y0, float* x1, float* y1)
    {
        if (!w || !x0 || !y0 || !x1 || !y1)
            return false;
        // ext UiRectSs: pinned exe function that fills a transform's four corners.
        // The prologue check makes a game update fail closed instead of calling a
        // moved RVA (the ext pins tlou-ii.exe 1.6.10721).
        constexpr uintptr_t kRva = addresses::kWidgetCorners;
        if (!engine::scan::Pinned(Patterns::WidgetCornersPrologue,
                engine::exe::GameModule() + kRva))
            return false;

        const WidgetTransform* xf = TransformOf(w);
        if (!xf || !::engine::ptr::Readable(xf))
            return false;

        using FnCorners = void(__fastcall*)(void*, float*);
        const auto corners = engine::exe::Function<FnCorners>(kRva);
        alignas(32) float c[16];
        corners(const_cast<WidgetTransform*>(xf), c);

        *x0 = *x1 = c[0];
        *y0 = *y1 = c[1];
        for (int k = 1; k < 4; k++) {
            const float x = c[k * 4], y = c[k * 4 + 1];
            if (!::engine::math::IsFinite(x) || !::engine::math::IsFinite(y))
                return false;
            if (x < *x0) *x0 = x;
            if (x > *x1) *x1 = x;
            if (y < *y0) *y0 = y;
            if (y > *y1) *y1 = y;
        }
        return *x1 > *x0 && *y1 > *y0;
    }

    bool MouseOver(uint64_t w, bool arm)
    {
        static int off = -1;
        if (off < 0)
            off = ::engine::exe_side::Exists("t2r-no-mouse-nav.txt") ? 1 : 0;
        if (off || !w)
            return false;

        if (arm)
            DC::Call<"gui2-set-widget-hoverable">(w, 1);
        const uint64_t hov = DC::Call<"gui2-widget-is-currently-mouse-hovered?">(w);
        // The engine hover answer's low byte: 1 = under the cursor.
        constexpr uint64_t kAnswerByteMask = 0xff;
        constexpr uint64_t kAnswerHovered = 1;
        if ((hov & kAnswerByteMask) == kAnswerHovered)
            return true;

        // ext "escape bounds": the engine's hover answer is often too tight for a
        // row widget, so a hit inside the transform's screen-space rect also counts.
        float cx = 0.0f, cy = 0.0f, x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f;
        if (::engine::window::CursorCanvas(&cx, &cy)
            && WidgetRect(w, &x0, &y0, &x1, &y1))
            return cx >= x0 && cx <= x1 && cy >= y0 && cy <= y1;
        return false;                 // unknown bounds never ADD a hit
    }

    bool OverViewport(uint64_t w)
    {
        // ext UiOverViewport: unknown rect / cursor never blocks (return true).
        float cx = 0.0f, cy = 0.0f, x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f;
        if (!::engine::window::CursorCanvas(&cx, &cy)
            || !WidgetRect(w, &x0, &y0, &x1, &y1))
            return true;
        return cx >= x0 && cx <= x1 && cy >= y0 && cy <= y1;
    }

} // namespace engine::widget
