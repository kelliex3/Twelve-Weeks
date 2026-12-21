// Native twin of tools/ext/t2r-ext.c's two settext hooks. Only installed when
// t2r-ext is absent; exact prologue + executable-memory checks make a different
// game build fail closed instead of detouring a moved address.

#include "settext-hook.hpp"
#include "settext-core.hpp"

#include <windows.h>

#include "log.hpp"
#include "boot.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/config/locale.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/ui/widget.hpp"
#include "net/online/daemon/requeue.hpp"

#include <safetyhook.hpp>

#include <cstddef>
#include <cstdio>
#include <cstring>

namespace net::ui::settext_hook {

    namespace {

        namespace core = net::ui::settext::core;


        SafetyHookInline s_menuHook{};
        SafetyHookInline s_hudHook{};

        uint64_t g_lobbyCountWidget = 0;
        char     g_lobbyCountText[core::kTextCap]{};

        thread_local char g_free[64];
        thread_local char g_waiting[core::kTextCap];
        thread_local bool g_inMenu = false;
        thread_local bool g_inHud = false;

        bool PrologueMatches(uintptr_t fn, const Patterns::Pattern& pat)
        {
            return engine::ptr::Executable(fn, pat.size)
                && engine::scan::Pinned(pat, fn);
        }

        template <typename Fn>
        bool TryHook(const char* what, uintptr_t address, const Patterns::Pattern& pat,
            Fn handler, SafetyHookInline& hook)
        {
            if (!PrologueMatches(address, pat)) {
                TO1_LOG("[settext] %s: prologue differs / not executable, not hooked\n", what);
                return false;
            }
            try {
                hook = safetyhook::create_inline(reinterpret_cast<void*>(address),
                    reinterpret_cast<void*>(handler));
            }
            catch (...) {
                hook = SafetyHookInline{};
                TO1_LOG("[settext] %s: safetyhook threw, not hooked\n", what);
                return false;
            }
            if (!hook) {
                TO1_LOG("[settext] %s: safetyhook returned no hook\n", what);
                return false;
            }
            TO1_LOG("[settext] %s: native hook installed\n", what);
            return true;
        }

        // Exact ordering of the ext's settext_hook: row rewrite first (the
        // shared observers), then foreign-writer swaps, then localisation.
        const char* Rewrite(const char* text, bool menu)
        {
            if (!text || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(text), 1))
                return text;

            if (core::FreeLp(text, g_free, sizeof g_free))
                text = g_free;

            bool waiting = false;
            if (menu && net::requeue::TicketHeld() && core::WaitingLabel(text)) {
                text = "WAITING FOR PLAYERS...";
                waiting = true;
            }
            text = engine::locale::Translate(text);
            if (waiting) {
                int left = 0, back = 0, post = 0;
                net::requeue::LobbyCounts(left, back, post);
                core::AppendLobbyCounts(g_waiting, sizeof g_waiting, text, left, back, post);
                text = g_waiting;
            }
            return text;
        }

        void __fastcall MenuText(uint64_t widget, const char* text)
        {
            if (g_inMenu) {                       // ext's g_settext_in guard
                s_menuHook.fastcall<void>(widget, text);
                return;
            }
            g_inMenu = true;
            const char* out = text;
            if (widget && out) {
                engine::widget::NotifyRawText(widget, &out);
                if (g_lobbyCountWidget && widget == g_lobbyCountWidget && g_lobbyCountText[0])
                    out = g_lobbyCountText;
                else
                    out = Rewrite(out, true);
            }
            s_menuHook.fastcall<void>(widget, out);
            g_inMenu = false;
        }

        void __fastcall HudText(uint64_t widget, const char* text)
        {
            if (g_inHud) {
                s_hudHook.fastcall<void>(widget, text);
                return;
            }
            g_inHud = true;
            const char* out = text;
            if (widget && out) {
                engine::widget::NotifyRawText(widget, &out);
                out = Rewrite(out, false);
            }
            s_hudHook.fastcall<void>(widget, out);
            g_inHud = false;
        }

    } // namespace

    void Install()
    {
        static bool tried = false;
        if (tried)
            return;
        tried = true;
        const uintptr_t base = reinterpret_cast<uintptr_t>(::GetModuleHandleW(nullptr));
        if (!base)
            return;
        TryHook("menu setter", base + ::engine::addresses::kSetTextMenu,
            Patterns::SetText_Menu, &MenuText, s_menuHook);
        // Same sidecar the ext reads for its HUD twin. Native does not copy the
        // hidden-twin banner routing, but a player who opted out of the HUD
        // setter hook should not get a native one instead.
        if (!engine::flag::Absent("t2r-no-hud-settext-twin.txt")) {
            TO1_LOG("[settext] hud setter off (t2r-no-hud-settext-twin.txt)\n");
            return;
        }
        TryHook("hud setter", base + ::engine::addresses::kSetTextHud,
            Patterns::SetText_Hud, &HudText, s_hudHook);
    }

    void SetLobbyCount(uint64_t widget, const char* text)
    {
        g_lobbyCountWidget = widget;
        if (widget && text && text[0])
            std::snprintf(g_lobbyCountText, sizeof g_lobbyCountText, "%s", text);
        else
            g_lobbyCountText[0] = 0;
    }

    void ClearLobbyCount()
    {
        g_lobbyCountWidget = 0;
        g_lobbyCountText[0] = 0;
    }

    void Reset()
    {
        ClearLobbyCount();
    }

} // namespace net::ui::settext_hook
