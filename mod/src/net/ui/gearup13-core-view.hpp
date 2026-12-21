#pragma once

// View helpers: fit / fade, text measurement and the detail panel data.
// Part of gearup13-core.hpp; include that umbrella header, not this file directly.

namespace net::ui::gearup13::core {

    // ---- fit / fade helpers shared by the two views ---------------------------
    inline float Ease(float t) noexcept
    {
        if (t <= 0.0f) return 0.0f;
        if (t >= 1.0f) return 1.0f;
        const float u = 1.0f - t;
        return 1.0f - u * u * u;
    }
    inline float FitScale(float est, float box) noexcept
    {
        if (est <= 0.0f) return 1.0f;
        const float sc = est > box ? box / est : 1.0f;
        return sc < 0.6f ? 0.6f : sc;
    }
    inline float FadeMax(const char* path) noexcept
    {
        if (!path) return 1.0f;
        if (std::strstr(path, "Fill")) return 14.0f / 255.0f;
        if (std::strstr(path, "Frame") || std::strstr(path, "Fo")) return 180.0f / 255.0f;
        if (std::strstr(path, "Arrow")) return 220.0f / 255.0f;
        return 1.0f;
    }

    // ---- text measurement (gu_cw / gu_est / gu_fit / gu_desc_fit) --------------
    // The caller passes the ALREADY TRANSLATED string: the native engine setter
    // translates an unmodified write itself, so only a truncated string is
    // written pre-translated. Colour / glyph tags and UTF-8 continuation bytes
    // are ignored, exactly as in the ext.
    inline float CharWidth(unsigned char c) noexcept
    {
        return c == ' ' ? 0.40f : ((c >= 'a' && c <= 'z') || c >= 0x80 ? 0.62f : 0.80f);
    }
    inline float Est(const char* translated, float pt) noexcept
    {
        if (!translated) return 0.0f;
        float w = 0.0f;
        bool tag = false;
        for (const unsigned char* p = reinterpret_cast<const unsigned char*>(translated); *p; ++p) {
            if (*p == '<') { tag = true; continue; }
            if (tag) { if (*p == '>') tag = false; continue; }
            if ((*p & 0xC0) == 0x80) continue;
            w += CharWidth(*p);
        }
        return w * pt;
    }

    // Returns the text to write. `out` holds either the original source or the
    // translated string cut at the ext's 0.6-scale budget with "..." appended.
    inline const char* FitText(char* out, size_t cap, const char* source,
        const char* translated, float box, float pt) noexcept
    {
        const char* src = source ? source : "";
        const char* tr = translated ? translated : src;
        if (!out || cap < 4 || pt <= 0.0f) return src;
        const float est = Est(tr, pt);
        const float sc = FitScale(est, box);
        if (est * sc > box * 1.02f && !std::strchr(tr, '<')) {
            const float lim = box / (pt * 0.6f) - 3 * 0.80f;
            float acc = 0.0f;
            size_t n = 0;
            for (const unsigned char* q = reinterpret_cast<const unsigned char*>(tr);
                *q && n + 4 < cap; ++q) {
                if ((*q & 0xC0) != 0x80) {
                    acc += CharWidth(*q);
                    if (acc > lim) break;
                }
                out[n++] = static_cast<char>(*q);
            }
            while (n > 0 && (static_cast<unsigned char>(out[n - 1]) & 0xC0) == 0x80) --n;
            if (n > 0 && (static_cast<unsigned char>(out[n - 1]) & 0x80)
                && (static_cast<unsigned char>(out[n - 1]) & 0xC0) == 0xC0) --n;
            while (n > 0 && out[n - 1] == ' ') --n;
            std::memcpy(out + n, "...", 4);
            return out;
        }
        std::snprintf(out, cap, "%s", src);
        return out;
    }

    inline int DescLines(const char* translated, float box, float pt) noexcept
    {
        const char* q = translated ? translated : "";
        int lines = 0;
        if (box <= 0.0f || pt <= 0.0f) return 1;
        for (;;) {
            const char* e = std::strchr(q, '\n');
            char tmp[400];
            size_t n = e ? static_cast<size_t>(e - q) : std::strlen(q);
            if (n >= sizeof tmp) n = sizeof tmp - 1;
            std::memcpy(tmp, q, n);
            tmp[n] = 0;
            const float w = Est(tmp, pt) * 1.12f;
            lines += n ? static_cast<int>(std::ceil(w / box)) : 1;
            if (!e) break;
            q = e + 1;
        }
        return lines > 0 ? lines : 1;
    }
    inline float DescScale(const char* translated, float box, float pt, float avail) noexcept
    {
        const int lines = DescLines(translated, box, pt);
        float sc = avail > 0.0f && pt > 0.0f
            ? avail / (static_cast<float>(lines) * pt * 1.7f) : 1.0f;
        if (sc > 1.0f) sc = 1.0f;
        if (sc < 0.72f) sc = 0.72f;
        return sc;
    }

    // ---- detail panel data (t2r-ext.c GUN_STATS / gu_ammo_icon) ---------------
    struct GunStats {
        const char* sid;
        uint8_t     rof, reload, damage, accuracy;
    };
    inline constexpr GunStats kGunStats[] = {
        { "rifle-vepr", 6, 5, 5, 7 }, { "rifle-remington-bolt", 3, 3, 9, 10 },
        { "rifle-mpx5", 7, 6, 3, 5 }, { "shotgun-baserri-over-under", 2, 3, 10, 2 },
        { "shotgun-remington-pump", 6, 3, 10, 3 }, { "bow-ellie", 3, 5, 8, 6 },
        { "crossbow", 2, 3, 8, 7 }, { "bow-explosive", 6, 3, 9, 3 },
        { "pistol-beretta", 7, 8, 3, 5 }, { "pistol-glock", 7, 7, 3, 4 },
        { "pistol-revolver-taurus", 4, 4, 5, 6 }, { "rifle-m14-semi", 5, 5, 5, 8 },
        { "rifle-burst", 7, 6, 4, 4 }, { "pistol-cz75-enforcer", 6, 7, 4, 7 },
        { "pistol-snubby", 7, 4, 4, 3 }, { "shotgun-tactical", 2, 4, 8, 6 },
        { "shotgun-shorty", 2, 3, 10, 1 }, { "pistol-el-diablo", 2, 4, 9, 9 },
        { "rifle-frontier", 1, 4, 9, 9 },
        { "rifle-assault-firefly-ellie-player", 9, 6, 3, 5 }, { "rifle-galil", 10, 6, 2, 4 },
        { "rifle-vintage", 2, 4, 8, 6 }, { "rifle-milsniper", 3, 3, 9, 10 },
        { "flamethrower", 10, 4, 10, 1 }, { "shotgun-dragon", 2, 3, 10, 2 },
        { "t2r-launcher", 6, 3, 9, 3 },
    };
    inline bool GunStatsFor(const char* sid, int out[4]) noexcept
    {
        if (!out || !sid) return false;
        for (const GunStats& s : kGunStats) {
            if (std::strcmp(s.sid, sid)) continue;
            out[0] = s.rof; out[1] = s.reload; out[2] = s.damage; out[3] = s.accuracy;
            return true;
        }
        return false;
    }
    inline const char* AmmoIcon(const char* sid) noexcept
    {
        if (!sid || !*sid) return "hud/weapons/ammo/ammo-rifle-light.png";
        if (std::strstr(sid, "explosive")) return "hud/weapons/ammo/ammo-arrow-explosive_small.png";
        if (std::strstr(sid, "bow")) return "hud/weapons/ammo/ammo-arrow_small.png";
        if (std::strstr(sid, "flame")) return "hud/weapons/ammo/ammo-firethrower_health-hud.png";
        if (std::strstr(sid, "shotgun")) return "hud/weapons/ammo/ammo-shotgun_small.png";
        if (std::strstr(sid, "pistol") || std::strstr(sid, "revolver"))
            return "hud/weapons/ammo/ammo-pistol-light.png";
        return "hud/weapons/ammo/ammo-rifle-light.png";
    }

} // namespace net::ui::gearup13::core
