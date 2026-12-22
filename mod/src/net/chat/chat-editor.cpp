#include "net/chat/chat-internal.hpp"

namespace net::chat::detail {


    void ScrollBy(int d)
    {
        const int was = g_scroll;
        g_scroll += d;
        if (g_scroll < 0) g_scroll = 0;
        if (g_scroll != was) g_store.gen++;
    }


    int PrevCh(const Editor& e, int i)
    {
        if (i > 0) i--;
        while (i > 0 && (static_cast<unsigned char>(e.buf[i]) & 0xC0) == 0x80) i--;
        return i;
    }


    int NextCh(const Editor& e, int i)
    {
        if (i < e.len) i++;
        while (i < e.len && (static_cast<unsigned char>(e.buf[i]) & 0xC0) == 0x80) i++;
        return i;
    }


    void Cut(Editor& e, int from, int to)
    {
        from = std::max(from, 0);
        to = std::min(to, e.len);
        if (from >= to) return;
        std::memmove(e.buf + from, e.buf + to,
            static_cast<size_t>(e.len - to) + 1);
        e.len -= to - from;
        e.caret = from;
        e.nch = 0;
        for (int i = 0; i < e.len; i++)
            if ((static_cast<unsigned char>(e.buf[i]) & 0xC0) != 0x80) e.nch++;
        e.edit = Now();
    }


    void Put(Editor& e, uint32_t cp)
    {
        if (!core::Drawable(cp) || e.nch >= static_cast<int>(core::kMaxChars)) return;
        char u[4];
        size_t k = 0;
        if (!core::PutUtf8(u, sizeof u, &k, cp) || e.len + static_cast<int>(k) >= static_cast<int>(kLineBytes) - 1)
            return;
        std::memmove(e.buf + e.caret + k, e.buf + e.caret,
            static_cast<size_t>(e.len - e.caret) + 1);
        std::memcpy(e.buf + e.caret, u, k);
        e.len += static_cast<int>(k);
        e.caret += static_cast<int>(k);
        e.nch++;
        e.edit = Now();
    }


    void Paste(Editor& e)
    {
        char text[512];
        if (!engine::text_input::Paste(text, sizeof text)) return;
        const unsigned char* s = reinterpret_cast<const unsigned char*>(text);
        const size_t n = std::strlen(text);
        for (size_t i = 0; i < n;) {
            int l = 0;
            uint32_t cp = core::Utf8Next(s + i, n - i, &l);
            if (l <= 0) break;
            i += static_cast<size_t>(l);
            if (cp == '\n' || cp == '\r' || cp == '\t') cp = ' ';
            Put(e, cp);
        }
    }


    void StartEditor(int where, uint64_t now)
    {
        g_ed = Editor{};
        g_ed.on = true;
        g_ed.t0 = g_ed.edit = now;
        g_where = where;
        if (!engine::text_input::Begin(engine::text_input::Owner::Chat)) {
            // The FRIENDS line owns the shared gate: do not steal its keys.
            g_ed.on = false;
            g_where = 0;
            return;
        }
        engine::text_input::Key key;      // keys before the field opened are dropped
        while (engine::text_input::Next(key)) {}
        g_scroll = 0;                     // every box starts at the newest
        g_store.dot[g_store.tab] = 0;
        g_store.gen++;
        TO1_LOG("chat: typing (%s, tab %s)\n",
            where == 1 ? "HUD" : where == 2 ? "ESC menu" : "MP menu", TabName(g_store.tab));
    }


    void StopEditor(const char* why)
    {
        (void)why;
        if (!g_ed.on) return;
        g_ed.on = false;
        g_where = 0;
        g_scroll = 0;
        engine::text_input::End(engine::text_input::Owner::Chat);
        g_store.gen++;
        TO1_LOG("chat: typing closed (%s)\n", why);
    }


    void SwitchTab(int dir)
    {
        g_store.tab = (g_store.tab + kTabCount + dir) % kTabCount;
        g_store.dot[g_store.tab] = 0;
        g_scroll = 0;
        g_store.gen++;
        Sfx("sfx-cycle");
    }


    EditResult EditTick(uint64_t now)
    {
        if (!g_ed.on) return EditResult::None;
        EditResult result = EditResult::None;
        const bool ctrl = engine::text_input::Down(engine::window::kControl);
        engine::text_input::Key key;
        while (result == EditResult::None && engine::text_input::Next(key)) {
            switch (key.vk) {
            case engine::window::kReturn: result = EditResult::Send; break;
            case engine::window::kEscape: result = EditResult::Cancel; break;
            case engine::window::kTab:    result = EditResult::Tab; break;
            case engine::window::kUp:     result = EditResult::Up; break;     // scroll back a row
            case engine::window::kDown:   result = EditResult::Down; break;   // scroll forward a row
            case engine::window::kPrior:  result = EditResult::PgUp; break;   // scroll back a box
            case engine::window::kNext:   result = EditResult::PgDn; break;   // scroll forward a box
            case engine::window::kBack:
                if (ctrl) {
                    int to = g_ed.caret;
                    while (to > 0 && g_ed.buf[to - 1] == ' ') to--;
                    while (to > 0 && g_ed.buf[to - 1] != ' ') to--;
                    Cut(g_ed, to, g_ed.caret);
                } else Cut(g_ed, PrevCh(g_ed, g_ed.caret), g_ed.caret);
                break;
            case engine::window::kDelete: Cut(g_ed, g_ed.caret, NextCh(g_ed, g_ed.caret)); break;
            case engine::window::kLeft:  g_ed.caret = PrevCh(g_ed, g_ed.caret); g_ed.edit = now; break;
            case engine::window::kRight: g_ed.caret = NextCh(g_ed, g_ed.caret); g_ed.edit = now; break;
            case engine::window::kHome:  g_ed.caret = 0; g_ed.edit = now; break;
            case engine::window::kEnd:   g_ed.caret = g_ed.len; g_ed.edit = now; break;
            default:
                if (ctrl && key.vk == 'V') Paste(g_ed);
                else if (!ctrl && key.ch >= 0x20) Put(g_ed, key.ch);
                break;
            }
        }
        return result;
    }


    bool HandleEditor(uint64_t now)
    {
        const EditResult r = EditTick(now);
        if (r == EditResult::Send) {
            if (g_ed.len) Send(g_store.tab, g_ed.buf, now);
            StopEditor("Enter");
            return true;
        }
        if (r == EditResult::Cancel) {
            StopEditor("Esc");
            return true;
        }
        // scrolled-back (5c1f540): Up / Down a row, Page Up / Down a box
        if (r == EditResult::Up) ScrollBy(1);
        else if (r == EditResult::Down) ScrollBy(-1);
        else if (r == EditResult::PgUp) ScrollBy(4);
        else if (r == EditResult::PgDn) ScrollBy(-4);
        // The same scroll from the mouse wheel and the pad (the ext's CED
        // wheel / d-pad): one notch a row, bumpers a box.
        if (const int wheel = engine::menu_input::WheelNotches())
            ScrollBy(wheel);
        {
            const auto pad = engine::menu_input::PadButtons();
            static bool hUp = true, hDown = true, hLb = true, hRb = true;
            if (pad.up && !hUp) ScrollBy(1);
            if (pad.down && !hDown) ScrollBy(-1);
            if (pad.lb && !hLb) ScrollBy(4);
            if (pad.rb && !hRb) ScrollBy(-4);
            hUp = pad.up; hDown = pad.down; hLb = pad.lb; hRb = pad.rb;
        }
        if (r == EditResult::Tab) {
            if (g_where != 3) SwitchTab(engine::text_input::Down(engine::window::kShift) ? -1 : 1);
            else if (InParty() && InLobby()) {
                g_store.tab = g_store.tab == Channel::kLobby ? Channel::kParty : Channel::kLobby;
                g_store.dot[g_store.tab] = 0;
                g_scroll = 0;
                g_store.gen++;
                Sfx("sfx-cycle");
            }
        }
        if (g_ed.on) g_store.gen++;   // caret blink
        return g_ed.on;
    }


    void EditorView(char* out, size_t cap, uint64_t now, float maxw, float pt)
    {
        maxw *= kFitField;
        const float cw = Width("|", pt);
        if (g_ed.scroll > g_ed.caret) g_ed.scroll = g_ed.caret;
        if (g_ed.scroll > g_ed.len) g_ed.scroll = g_ed.len;
        while (g_ed.scroll < g_ed.caret
            && WidthN(g_ed.buf + g_ed.scroll, static_cast<size_t>(g_ed.caret - g_ed.scroll), pt) + cw > maxw)
            g_ed.scroll = NextCh(g_ed, g_ed.scroll);
        while (g_ed.scroll > 0) {
            const int p = PrevCh(g_ed, g_ed.scroll);
            if (WidthN(g_ed.buf + p, static_cast<size_t>(g_ed.len - p), pt) + cw > maxw) break;
            g_ed.scroll = p;
        }
        int end = g_ed.caret;
        while (end < g_ed.len) {
            const int nx = NextCh(g_ed, end);
            if (WidthN(g_ed.buf + g_ed.scroll, static_cast<size_t>(nx - g_ed.scroll), pt) + cw > maxw) break;
            end = nx;
        }
        const bool caret = now - g_ed.edit < 450 || ((now - g_ed.edit) / 530) % 2 == 0;
        std::snprintf(out, cap, "%.*s%s%.*s", g_ed.caret - g_ed.scroll,
            g_ed.buf + g_ed.scroll, caret ? "|" : "<font color=\"#262626\">|</font>",
            end - g_ed.caret, g_ed.buf + g_ed.caret);
    }

} // namespace net::chat::detail
