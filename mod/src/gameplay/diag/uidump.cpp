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
#include "engine/types/widget.hpp"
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
        constexpr int kF6Key = 0x75;

        // Raw bytes after the widget's vtable copied into each line.
        constexpr int kRawBytes = 0x40;
        // A native's string answer is shown up to this many characters.
        constexpr int kStrMax = 120;
        // The ext's "no answer" sentinel (a missing native).
        constexpr uint64_t kNoAnswer = ~0ULL;

        // The printable C string at v, or nullptr: v must be a plausible user
        // pointer to at least kStrMax readable bytes, NUL-terminated or exactly
        // kStrMax long, and every byte printable (newline / tab allowed).
        const char* AsString(uint64_t v)
        {
            if (!engine::ptr::Plausible(v))
                return nullptr;
            const char* s = reinterpret_cast<const char*>(v);
            for (int n = 0; n < kStrMax; ++n) {
                if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(s + n), 1))
                    return nullptr;
                if (!s[n])
                    return n > 0 ? s : nullptr;
                const unsigned char c = static_cast<unsigned char>(s[n]);
                if (c < 0x20 && c != '\n' && c != '\t')
                    return nullptr;
            }
            return s;   // exactly kStrMax: shown as a prefix
        }

        // A native's answer: a readable printable string pointer is quoted, else hex.
        void Val(char* o, size_t on, uint64_t v)
        {
            if (v == kNoAnswer) {
                std::snprintf(o, on, "-");
                return;
            }
            const char* s = AsString(v);
            if (!s) {
                std::snprintf(o, on, "%llx", static_cast<unsigned long long>(v));
                return;
            }
            char t[kStrMax + 1];
            int k = 0;
            while (k < kStrMax && s[k]) {
                t[k] = s[k] == '\n' ? '|' : s[k] == '"' ? '\'' : s[k];
                ++k;
            }
            t[k] = 0;
            std::snprintf(o, on, "\"%s%s\"", t, k == kStrMax ? "..." : "");
        }

        // One widget on the walk's stack: its id and depth.
        struct Frame { uint64_t id; int depth; };

        // The direct children of `id`, in order, up to `cap`. Stops on a null,
        // a self-sibling or a cycle guard hit. Returns the count in `out`.
        int Children(uint64_t id, uint64_t* out, int cap)
        {
            int n = 0;
            uint64_t c = 0;
            engine::gui2_low::FirstChild(id, &c);
            for (; c && n < cap; ++n) {
                out[n] = c;
                uint64_t next = 0;
                engine::gui2_low::NextSibling(c, &next);
                if (!next || next == c) break;
                c = next;
            }
            return n;
        }

        int Walk(FILE* f, uint64_t root, int maxn)
        {
            const uintptr_t exe = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
            static Frame stack[kMaxWidgets];
            int sp = 0, n = 0;
            stack[sp++] = { root, 0 };
            while (sp > 0 && n < maxn) {
                const Frame fr = stack[--sp];
                const uint64_t id = fr.id;
                const int d = fr.depth;
                const uintptr_t w = engine::gui2_low::Widget(id);
                const engine::types::WidgetBase head = w
                    ? engine::ptr::Load<engine::types::WidgetBase>(reinterpret_cast<const void*>(w))
                    : engine::types::WidgetBase{};
                const uint64_t vt = head.vtable ? static_cast<uint64_t>(head.vtable - exe) : 0;
                float x0 = 0, y0 = 0, x1 = 0, y1 = 0;
                const int rok = w ? (engine::widget::WidgetRect(id, &x0, &y0, &x1, &y1) ? 1 : 0) : 0;
                char raw[kRawBytes * 3 + 1] = {0};
                if (w && engine::ptr::Readable(w + sizeof(engine::types::WidgetBase), kRawBytes))
                    for (int i = 0; i < kRawBytes; i++)
                        std::snprintf(raw + i * 3, 4, "%02x ",
                            *reinterpret_cast<uint8_t*>(w + sizeof(engine::types::WidgetBase) + i));
                char cls[160] = "-", txt[160] = "-", img[160] = "-", sta[160] = "-", flg[40] = "-", z[40] = "-", vis[40] = "-";
                if (w) {
                    Val(cls, sizeof cls, DC::Call<"gui2-get-widget-class">(id));
                    Val(txt, sizeof txt, DC::Call<"gui2-get-widget-text">(id));
                    Val(img, sizeof img, DC::Call<"gui2-get-widget-image">(id));
                    Val(sta, sizeof sta, DC::Call<"gui2-get-widget-state">(id));
                    std::snprintf(flg, sizeof flg, "%llx", static_cast<unsigned long long>(DC::Call<"gui2-get-widget-flags">(id)));
                    {
                        const uint64_t zv = DC::Call<"gui2-get-widget-z">(id);
                        union { uint32_t u; float f; } zz = { static_cast<uint32_t>(zv) };
                        std::snprintf(z, sizeof z, "%llx/%.2f", static_cast<unsigned long long>(zv), static_cast<double>(zz.f));
                    }
                    std::snprintf(vis, sizeof vis, "%llx", static_cast<unsigned long long>(DC::Call<"gui2-widget-visible">(id)));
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
                const int nk = Children(id, kids, kMaxChildren);
                // children pushed in reverse so the walk prints them in order
                for (int i = nk - 1; i >= 0 && sp < kMaxWidgets; i--)
                    stack[sp++] = { kids[i], d + 1 };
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
        const uint64_t now = engine::frame::Ms();
        const uint64_t m = engine::widget::TopPage(MenuStack::hudMenuStack);
        const uint64_t t = engine::widget::TopPage(MenuStack::main);
        if (m != g_lastM || t != g_lastT) { g_lastM = m; g_lastT = t; if (m || t) g_due = now + 800; }
        const int k = engine::window::Focused() && engine::window::KeyDown(kF6Key);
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
