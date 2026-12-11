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
#include "engine/script/script.hpp"
#include "engine/core/config/window.hpp"

#include <windows.h>

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "engine/script/ui/widget-internal.hpp"

namespace engine::widget {


    uint64_t Hud(const char* rel)
    {
        if (!rel)
            return 0;
        const size_t rl = strlen(rel);
        if (rl < sizeof g_hudCache[0].rel)
            for (int i = 0; i < g_hudCacheN; i++)
                if (!memcmp(g_hudCache[i].rel, rel, rl + 1))
                    return g_hudCache[i].w;

        // The handle is the hash of the full path, so a found one stays valid: cache it.
        const uint64_t w = DC::Call<"gui2-build-widget-path">(
            SID("canvas.hudRoot"), MEMORY::ALLOC_STRING(rel), 0, 0, 0, 0, 0, 0, 0);
        if (w == kInvalid)
            return 0;
        if (w && rl < sizeof g_hudCache[0].rel && g_hudCacheN < kHudCacheCap) {
            memcpy(g_hudCache[g_hudCacheN].rel, rel, rl + 1);
            g_hudCache[g_hudCacheN].w = w;
            g_hudCacheN++;
        }
        return w;
    }

    uint64_t Page(const char* rel)
    {
        if (!rel)
            return 0;
        return MENU2::GET_PATH_IN_CURRENT_PAGE(rel, MenuStack::hudMenuStack);
    }

    uint64_t TopPage()
    {
        return MENU2::GET_TOP_PAGE_IN_STACK(MenuStack::hudMenuStack);
    }

    uint64_t PageOnStack(const char* rel, MenuStack stack)
    {
        if (!rel) return 0;
        return MENU2::GET_PATH_IN_CURRENT_PAGE(rel, stack);
    }

    uint64_t TopPage(MenuStack stack)
    {
        return MENU2::GET_TOP_PAGE_IN_STACK(stack);
    }

    uint64_t PageId(const char* page)
    {
        char b[kPathCap];
        snprintf(b, sizeof b, "canvas.hudRoot.hudMenuStack.to1/%s", page ? page : "");
        return SID(b);
    }

    void Visible(uint64_t w, bool on)
    {
        if (!w)
            return;
        if (OnR3() && !Due(0, w, on ? 1u : 0u))
            return;
        DC::Call<"gui2-set-widget-visible">(w, on);
    }

    void Alpha(uint64_t w, float a)
    {
        if (!w)
            return;
        DC::Call<"gui2-set-widget-alpha">(w, a);
    }

    void Reset()
    {
        memset(g_due, 0, sizeof g_due);
        g_duePage = 0;
    }
}
