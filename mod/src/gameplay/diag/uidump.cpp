// uidump.cpp - dev-only menu page dump (port of tools/ext/uidump.c).
//
// Every widget of the menu / title page and of the canvas tree is written to
// t2r-ui-dump-<n>.txt next to the exe: depth, name, path id, vtable rva, alpha,
// screen rect, the engine getters' answers and the raw fields after the vtable.
// Nothing is installed in a release build.
//
// Log "uidump:". Not runtime-verified.

#include "gameplay/diag/uidump.hpp"

#include "engine/core/config/exe_side.hpp"
#include "engine/script/ui/gui2-low.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/script/ui/widget.hpp"
#include "engine/core/config/window.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>

#ifndef T2R_RELEASE

namespace gameplay::uidump {

    namespace {

        constexpr int kMaxDumps    = 200;
        constexpr int kMaxWidgets  = 8000;
        constexpr int kMaxDepth    = 28;
        constexpr int kMaxChildren = 600;

        // A native's answer: a readable C string pointer is quoted, else hex.
        void Val(char* o, size_t on, uint64_t v)
        {
            if (v == ~0ULL) { std::snprintf(o, on, "-"); return; }
            if (v > 0x10000 && v < 0x7fffffffffffULL && engine::ptr::Readable(static_cast<uintptr_t>(v), 1)) {
                const char* s = reinterpret_cast<const char*>(v);
                int n = 0, ok = 1;
                while (n < 120 && engine::ptr::Readable(reinterpret_cast<uintptr_t>(s + n), 1) && s[n]) {
                    const unsigned char c = static_cast<unsigned char>(s[n]);
                    if (c < 0x20 && c != '\n' && c != '\t') { ok = 0; break; }
                    n++;
                }
                if (ok && n > 0 && (n == 120 || engine::ptr::Readable(reinterpret_cast<uintptr_t>(s + n), 1))) {
                    char t[128];
                    int k = 0;
                    for (int i = 0; i < n && k < 120; i++)
                        t[k++] = s[i] == '\n' ? '|' : s[i] == '"' ? '\'' : s[i];
                    t[k] = 0;
                    std::snprintf(o, on, "\"%s%s\"", t, n == 120 ? "..." : "");
                    return;
                }
            }
            std::snprintf(o, on, "%llx", static_cast<unsigned long long>(v));
        }

        // dc_call for a native addressed by name at run time (the ext's uid_dc caches
        // the sid; the mod's DC::Call is compile-time only).
        uint64_t Dc(const char* nm, uint64_t id)
        {
            const DcValue* rec = DcManager::Lookup(SID(nm));
            if (!rec || !rec->val[SCRIPT_FUNC_INDEX]) return ~0ULL;
            DcValue args{};
            args.val[0] = id;
            FUNCTION_PTR(DcValue, DcCallFunc, rec->val[SCRIPT_FUNC_INDEX], int, DcValue*, uint64_t);
            DcValue ret = DcCallFunc(1, &args, 0);
            return ret.val[0];
        }

        int Walk(FILE* f, uint64_t root, int maxn)
        {
            const uintptr_t exe = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
            static uint64_t st[kMaxWidgets];
            static uint8_t sd[kMaxWidgets];
            int sp = 0, n = 0;
            st[sp] = root; sd[sp++] = 0;
            while (sp > 0 && n < maxn) {
                const uint64_t id = st[--sp];
                const int d = sd[sp];
                const uintptr_t w = engine::gui2_low::Widget(id);
                const uint64_t vt = w && engine::ptr::Readable(w, 8)
                    ? static_cast<uint64_t>(reinterpret_cast<uintptr_t>(*reinterpret_cast<uint8_t**>(w)) - exe) : 0;
                float x0 = 0, y0 = 0, x1 = 0, y1 = 0;
                const int rok = w ? (engine::widget::WidgetRect(id, &x0, &y0, &x1, &y1) ? 1 : 0) : 0;
                char raw[0x40 * 3 + 1] = {0};
                if (w && engine::ptr::Readable(w + 8, 0x40))
                    for (int i = 0; i < 0x40; i++)
                        std::snprintf(raw + i * 3, 4, "%02x ", *reinterpret_cast<uint8_t*>(w + 8 + i));
                char cls[160] = "-", txt[160] = "-", img[160] = "-", sta[160] = "-", flg[40] = "-", z[40] = "-", vis[40] = "-";
                if (w) {
                    Val(cls, sizeof cls, Dc("gui2-get-widget-class", id));
                    Val(txt, sizeof txt, Dc("gui2-get-widget-text", id));
                    Val(img, sizeof img, Dc("gui2-get-widget-image", id));
                    Val(sta, sizeof sta, Dc("gui2-get-widget-state", id));
                    std::snprintf(flg, sizeof flg, "%llx", static_cast<unsigned long long>(Dc("gui2-get-widget-flags", id)));
                    {
                        const uint64_t zv = Dc("gui2-get-widget-z", id);
                        union { uint32_t u; float f; } zz = { static_cast<uint32_t>(zv) };
                        std::snprintf(z, sizeof z, "%llx/%.2f", static_cast<unsigned long long>(zv), static_cast<double>(zz.f));
                    }
                    std::snprintf(vis, sizeof vis, "%llx", static_cast<unsigned long long>(Dc("gui2-widget-visible", id)));
                }
                std::fprintf(f, "%2d %*s%s %016llx exe+%llx a%.2f", d, d * 2, "",
                    w ? engine::gui2_low::Name(w) : "-",
                    static_cast<unsigned long long>(id), static_cast<unsigned long long>(vt),
                    w ? static_cast<double>(engine::gui2_low::Alpha(w)) : -1.0);
                if (rok)
                    std::fprintf(f, " rect %.1f %.1f %.1f %.1f", static_cast<double>(x0), static_cast<double>(y0),
                        static_cast<double>(x1), static_cast<double>(y1));
                else
                    std::fprintf(f, " rect -");
                std::fprintf(f, " | class %s text %s image %s state %s flags %s z %s vis %s | %s\n",
                    cls, txt, img, sta, flg, z, vis, raw);
                n++;
                if (d >= kMaxDepth) continue;
                uint64_t kids[kMaxChildren];
                int nk = 0;
                uint64_t c = 0;
                engine::gui2_low::FirstChild(id, &c);
                for (int guard = 0; c && guard < kMaxChildren; guard++) {
                    kids[nk++] = c;
                    uint64_t nx = 0;
                    engine::gui2_low::NextSibling(c, &nx);
                    if (!nx || nx == c) break;
                    c = nx;
                }
                // children pushed in reverse so the walk prints them in order
                for (int i = nk - 1; i >= 0 && sp < kMaxWidgets; i--) { st[sp] = kids[i]; sd[sp++] = static_cast<uint8_t>(d + 1); }
            }
            return n;
        }

        int g_ndump = 0;

        void Dump(const char* why, int pageOnly)
        {
            if (g_ndump >= kMaxDumps || !engine::gui2_low::Available()) return;
            char fn[64];
            std::snprintf(fn, sizeof fn, "t2r-ui-dump-%03d.txt", g_ndump);
            FILE* f = engine::exe_side::Open(fn, "w");
            if (!f) { TO1_LOG("uidump: cannot write %s", fn); return; }
            g_ndump++;
            const uint64_t mt = engine::widget::TopPage(MenuStack::hudMenuStack);
            const uint64_t tt = engine::widget::TopPage(MenuStack::main);
            std::fprintf(f, "# %s | menu top %llx, title top %llx | columns: depth name id vtable alpha rect(x0 y0 x1 y1) | engine getters | raw[+8..+0x48]\n",
                why, static_cast<unsigned long long>(mt), static_cast<unsigned long long>(tt));
            int total = 0;
            struct { const char* what; uint64_t root; } R[3] = {
                { "MENU PAGE (menu stack top, anim-group)", mt ? engine::widget::PageOnStack("anim-group", MenuStack::hudMenuStack) : 0 },
                { "TITLE PAGE (title stack top, anim-group)", tt ? engine::widget::PageOnStack("anim-group", MenuStack::main) : 0 },
                { "CANVAS", engine::gui2_low::Widget(SID("canvas")) ? SID("canvas") : SID("canvas.hudRoot") },
            };
            for (int r = 0; r < (pageOnly ? 2 : 3); r++) {
                const uint64_t root = R[r].root;
                if (!root || root == ~0ULL || !engine::gui2_low::Widget(root)) {
                    std::fprintf(f, "## %s: none (%llx)\n", R[r].what, static_cast<unsigned long long>(root));
                    continue;
                }
                std::fprintf(f, "## %s root %llx\n", R[r].what, static_cast<unsigned long long>(root));
                total += Walk(f, root, kMaxWidgets);
            }
            std::fclose(f);
            TO1_LOG("uidump: %s -> %s (%d widgets)", why, fn, total);
        }

        int g_on = -1;
        uint64_t g_lastM = 0, g_lastT = 0, g_due = 0, g_burstAt = 0;
        int g_fk = 0, g_burstN = 0;

    } // namespace

    void Tick()
    {
        if (g_on < 0) {
            FILE* f = engine::exe_side::Open("t2r-ui-dump.txt", "r");
            g_on = f != nullptr;
            if (f) std::fclose(f);
            if (g_on) TO1_LOG("uidump: on (t2r-ui-dump.txt): every new menu / title page and F6 -> t2r-ui-dump-NNN.txt");
        }
        if (!g_on) return;
        const uint64_t now = GetTickCount64();
        const uint64_t m = engine::widget::TopPage(MenuStack::hudMenuStack);
        const uint64_t t = engine::widget::TopPage(MenuStack::main);
        if (m != g_lastM || t != g_lastT) { g_lastM = m; g_lastT = t; if (m || t) g_due = now + 800; }
        const int k = engine::window::Focused() && engine::window::KeyDown(VK_F6);
        // (F6 while a rebind prompt is open would be bound as the new key.) F6 = a burst: 12
        // page-only dumps 400 ms apart, the first 1 s after the press - press it on the row,
        // then click the cell and hold the new key: the prompt, the fill and the result are caught.
        if (k && !g_fk) { g_burstN = 12; g_burstAt = now + 1000; TO1_LOG("uidump: F6 - burst of 12 page dumps, 400 ms apart, starting in 1 s"); }
        g_fk = k;
        if (g_burstN > 0 && now >= g_burstAt) {
            char why[64];
            std::snprintf(why, sizeof why, "F6 burst %d/12 (menu top %llx)", 13 - g_burstN, static_cast<unsigned long long>(m));
            Dump(why, 1);
            g_burstN--;
            g_burstAt = now + 400;
        }
        if (g_due && now >= g_due) {
            g_due = 0;
            char why[96];
            std::snprintf(why, sizeof why, "page change: menu top %llx, title top %llx",
                static_cast<unsigned long long>(m), static_cast<unsigned long long>(t));
            Dump(why, 0);
        }
    }

    void Reset()
    {
        g_on = -1;
        g_lastM = g_lastT = g_due = g_burstAt = 0;
        g_fk = g_burstN = 0;
        g_ndump = 0;
    }

} // namespace gameplay::uidump

#else

namespace gameplay::uidump {
    void Tick() {}
    void Reset() {}
}

#endif
