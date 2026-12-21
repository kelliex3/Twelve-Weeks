#include "net/social/friends/friends13-internal.hpp"

namespace net::friends13::detail {

        const char* Tr(const char* en, const char* pl) { return social::Tr(en, pl); }
        uint64_t Now() { return engine::frame::Ms(); }
        bool Pl() { return engine::locale::IsPolish(); }
        bool IsMessageLine(const char* t)
        {
            if (!t || !t[0]) return false;
            static const char* const kPrefix[] = {
                "MESSAGE FROM ", "WIADOMOŚĆ OD "
            };
            for (const char* p : kPrefix)
                if (!std::strncmp(t, p, std::strlen(p))) return true;
            return false;
        }
        void Sfx(const char* name) { AUDIO::PLAY_SOUND(SID(name)); }
        uint64_t PageId(const char* page);
        bool FeatureEnabled()
        {
            const uint64_t now = Now();
            if (g_off < 0 || now - g_offChk > kFlagMs) {
                g_offChk = now;
                const int o = engine::flag::Absent("t2r-no-ingame-friends.txt",
                    static_cast<int>(kFlagMs * 60 / 1000)) ? 0 : 1;
                if (g_off != o) {
                    g_off = o;
                    TO1_LOG("friendsui: in-game FRIENDS panel %s\n",
                        o ? "on" : "off (t2r-no-ingame-friends.txt)");
                }
            }
            return g_off == 0;
        }
        bool ToastCardEnabled()
        {
            if (g_toast.off < 0)
                g_toast.off = engine::flag::Absent("t2r-no-friend-toast.txt") ? 0 : 1;
            if (g_toast.off || g_toast.missing) return false;
            // The card lives in tools/features/friends13_widgets.py. Until those defs
            // are in the mod's pak the handle is 0: fall back to the plain toast path
            // exactly like the ext's t2r-no-friend-toast.txt does.
            const uint64_t top = engine::widget::TopPage();
            if (!g_toast.missing && (top == PageId("main-menu") || top == PageId("find-match-menu"))
                && !engine::widget::Page("anim-group.frToast")) {
                g_toast.missing = 1;
                TO1_LOG("friendsui: frToast widgets absent - plain toasts instead\n");
            }
            return !g_toast.missing;
        }
        void UiText(const char* path, const char* text)
        {
            engine::widget::SetText(engine::widget::Page(path), text ? text : "");
        }
        void UiVisible(const char* path, bool on)
        {
            engine::widget::Visible(engine::widget::Page(path), on);
        }
        void UiAlpha(const char* path, float a)
        {
            engine::widget::Alpha(engine::widget::Page(path), a);
        }
        void Fit(const char* path, const char* text, float box, float pt)
        {
            const char* t = engine::locale::Translate(text ? text : "");
            const uint64_t w = engine::widget::Page(path);
            if (!w) return;
            engine::widget::SetText(w, t);
            float est = engine::widget::TextWidth(t, 1.0f) * pt;
            if (est <= 0.0f) est = 1.0f;
            float sc = est > box ? box / est : 1.0f;
            if (sc < 0.6f) sc = 0.6f;
            engine::widget::Scale(w, sc, sc);
        }
        uint64_t PageId(const char* page) { return engine::widget::PageId(page); }
        void PushPage(const char* page)
        {
            if (!MENU2::IS_PAGE_ON_STACK(MenuStack::hudMenuStack, PageId(page)))
                MENU2::PUSH_PAGE(MenuStack::hudMenuStack, page);
        }
        void PopPage()
        {
            MENU2::POP_PAGE(MenuStack::hudMenuStack, 0);
        }
        void SampleKeys()
        {
            for (int i = 0; i < 256; i++) {
                g_keyPrev[i] = g_keyCur[i];
                g_keyCur[i] = engine::text_input::Down(i);   // one shared sampler (native hooks when ext absent)
            }
        }
        bool KeyHeld(int vk) { return g_keyCur[vk & 0xff]; }
        bool KeyEdge(int vk) { return g_keyCur[vk & 0xff] && !g_keyPrev[vk & 0xff]; }
        void SampleMenu()
        {
            MenuHeld h;
            h.sel   = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("menu-select"));
            h.up    = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("menu-up"));
            h.down  = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("menu-down"));
            h.left  = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("menu-left"));
            h.right = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("menu-right"));
            h.back  = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("menu-back"));
            h.prev  = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("menu-prev"));
            h.next  = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("menu-next"));
            h.act   = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("menu-action"));
            g_held = h;
        }

} // namespace net::friends13::detail
