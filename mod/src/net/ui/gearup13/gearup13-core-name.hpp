#pragma once

// UTF-8 loadout names.
// Part of gearup13-core.hpp; include that umbrella header, not this file directly.

namespace net::ui::gearup13::core {

    // ---- UTF-8 loadout names (t2r-ext.c lo_nm_clean / gearup13.c GN) -----------
    inline uint32_t NameUpper(uint32_t c) noexcept
    {
        if (c >= 'a' && c <= 'z') return c - 32;
        if (c == 0xB5) return 0;                       // micro sign maps outside the range
        if (c >= 0xE0 && c <= 0xFE && c != 0xF7) return c - 0x20;
        if (c == 0xFF) return 0x178;
        if (c == 0x131) return 'I';
        if (c == 0x149) return 'N';
        if (c == 0x17F) return 'S';
        if ((c >= 0x100 && c <= 0x137) || (c >= 0x14A && c <= 0x177))
            return c & 1 ? c - 1 : c;
        if ((c >= 0x139 && c <= 0x148) || (c >= 0x179 && c <= 0x17E))
            return c & 1 ? c : c - 1;
        return c;
    }
    inline const uint8_t* NameDecode(const uint8_t* p, uint32_t* c) noexcept
    {
        if (!p || !c) return p;
        if (p[0] < 0x80) { *c = p[0]; return p + 1; }
        if ((p[0] & 0xE0) == 0xC0 && (p[1] & 0xC0) == 0x80) {
            *c = (static_cast<uint32_t>(p[0] & 0x1F) << 6) | (p[1] & 0x3F);
            return p + 2;
        }
        if ((p[0] & 0xF0) == 0xE0 && (p[1] & 0xC0) == 0x80 && (p[2] & 0xC0) == 0x80) {
            *c = (static_cast<uint32_t>(p[0] & 0x0F) << 12)
               | (static_cast<uint32_t>(p[1] & 0x3F) << 6) | (p[2] & 0x3F);
            return p + 3;
        }
        if ((p[0] & 0xF8) == 0xF0 && (p[1] & 0xC0) == 0x80
            && (p[2] & 0xC0) == 0x80 && (p[3] & 0xC0) == 0x80) {
            *c = 0x10000; return p + 4;
        }
        *c = 0xFFFD;
        return p + 1;
    }
    inline int NamePut(char* out, int o, uint32_t x) noexcept
    {
        if (x < 0x80) out[o++] = static_cast<char>(x);
        else {
            out[o++] = static_cast<char>(0xC0 | (x >> 6));
            out[o++] = static_cast<char>(0x80 | (x & 0x3F));
        }
        return o;
    }
    inline bool NameAllowed(uint32_t x) noexcept
    {
        if (!x || x < 0x20 || (x >= 0x7F && x < 0xA0) || x > 0x17F) return false;
        return x != '<' && x != '>' && x != '"' && x != 92;
    }
    // idx >= 0 turns the default label "CUSTOM LOADOUT n" into "" (matching the
    // launcher's cleanName). Returns the letter count.
    inline int NameClean(const char* in, char* out, size_t cap, int idx) noexcept
    {
        if (!out || !cap) return 0;
        out[0] = 0;
        if (cap < static_cast<size_t>(kNameBytes + 2)) return 0;
        int n = 0, o = 0;
        bool full = false;
        const uint8_t* p = reinterpret_cast<const uint8_t*>(in ? in : "");
        while (*p && !full) {
            uint32_t c = 0;
            p = NameDecode(p, &c);
            uint32_t u[2] = { c, 0 };
            int nu = 1;
            if (c == 0xDF) { u[0] = u[1] = 'S'; nu = 2; }
            else u[0] = NameUpper(c);
            for (int k = 0; k < nu; ++k) {
                uint32_t x = u[k];
                if (x == 9 || x == 10 || x == 13 || x == 11 || x == 12 || x == 0xA0) x = ' ';
                if (!NameAllowed(x)) continue;
                if (x == ' ' && (!o || out[o - 1] == ' ')) continue;
                const int w = x < 0x80 ? 1 : 2;
                if (n >= kNameMax || o + w > kNameBytes) { full = true; break; }
                o = NamePut(out, o, x);
                ++n;
            }
        }
        while (o && out[o - 1] == ' ') { --o; --n; }
        out[o] = 0;
        if (idx >= 0 && idx < kCustomMax) {
            char d[32];
            std::snprintf(d, sizeof d, "CUSTOM LOADOUT %d", idx + 1);
            if (!std::strcmp(out, d)) { out[0] = 0; n = 0; }
        }
        return n;
    }

    struct NameEdit {
        uint32_t cp[kNameMax]{};
        int  n = 0, cur = 0;
        bool sel = false, dflt = false;
        int  mode = 0, slot = -1;
    };
    inline int NameBytes(const NameEdit& e) noexcept
    {
        int b = 0;
        for (int i = 0; i < e.n; ++i) b += e.cp[i] < 0x80 ? 1 : 2;
        return b;
    }
    inline void NameUtf8(char* out, size_t cap, const NameEdit& e, int from, int to) noexcept
    {
        if (!out || !cap) return;
        int o = 0;
        for (int i = from; i < to && i < e.n && o + 2 < static_cast<int>(cap); ++i)
            o = NamePut(out, o, e.cp[i]);
        out[o] = 0;
    }
    inline bool NameInsert(NameEdit& e, uint32_t cp) noexcept
    {
        const uint32_t x = NameUpper(cp);
        if (!x || !NameAllowed(x)) return false;
        if (e.n >= kNameMax || NameBytes(e) + (x < 0x80 ? 1 : 2) > kNameBytes) return false;
        for (int i = e.n; i > e.cur; --i) e.cp[i] = e.cp[i - 1];
        e.cp[e.cur++] = x;
        ++e.n;
        return true;
    }
    inline void NameDelete(NameEdit& e, bool before) noexcept
    {
        const int at = before ? e.cur - 1 : e.cur;
        if (at < 0 || at >= e.n) return;
        for (int i = at; i + 1 < e.n; ++i) e.cp[i] = e.cp[i + 1];
        --e.n;
        if (before) --e.cur;
    }
    inline void NameUnselect(NameEdit& e, bool clear) noexcept
    {
        if (!e.sel) return;
        e.sel = false;
        if (clear) { e.n = 0; e.cur = 0; }
    }
    // Pad letters are the ext's GN_PAD; callers may pass their own list. A new
    // letter at the end starts from 'A' (up) or '+' (down).
    inline void NamePadLetter(NameEdit& e, int dir, const uint32_t* pad, int npad) noexcept
    {
        if (!pad || npad <= 0) return;
        if (e.cur >= e.n) {
            if (NameInsert(e, NameUpper(dir > 0 ? 'A' : '+'))) --e.cur;
            return;
        }
        int k = 0;
        for (int i = 0; i < npad; ++i) if (pad[i] == e.cp[e.cur]) { k = i; break; }
        for (int t = 0; t < npad; ++t) {
            k = (k + (dir > 0 ? 1 : npad - 1)) % npad;
            const uint32_t c = pad[k];
            const int w = (c < 0x80 ? 1 : 2) - (e.cp[e.cur] < 0x80 ? 1 : 2);
            if (NameBytes(e) + w <= kNameBytes) { e.cp[e.cur] = c; return; }
        }
    }
    inline void NameText(char* out, size_t cap, const NameEdit& e, uint64_t now) noexcept
    {
        if (!out || !cap) return;
        const bool blink = ((now / 530) & 1) != 0;
        if (e.sel) {
            char a[128];
            NameUtf8(a, sizeof a, e, 0, e.n);
            std::snprintf(out, cap, "<font color=\"#8C8C8C\">%s</font>%s", a, blink ? " " : "_");
            return;
        }
        char a[128], c[8], z[128];
        NameUtf8(a, sizeof a, e, 0, e.cur);
        if (e.cur < e.n) {
            const int w = NamePut(c, 0, e.cp[e.cur]);
            c[w] = 0;
            NameUtf8(z, sizeof z, e, e.cur + 1, e.n);
        } else {
            std::snprintf(c, sizeof c, "%s", blink ? " " : "_");
            z[0] = 0;
        }
        std::snprintf(out, cap, "%s<font color=\"#8C8C8C\">%s</font>%s", a, c, z);
    }

} // namespace net::ui::gearup13::core
