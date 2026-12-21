#pragma once

// customize-core: the selection / conflict / equip rules.
// Included at the end of customize-core.hpp.

#include "net/ui/customize/customize-core.hpp"

namespace net::ui::customize::core {

inline int PushedName(const char* n, char* out, int cap) noexcept
{
    if (!n || !out || cap <= 0) return 0;
    static constexpr const char* kRep[][2] = {
        {"-t2r-bp-rigged", "-t2r-bp-armour"},
        {"-male-", "-arm1-"},
        {"-female-", "-farm01-"},
    };
    if (std::strncmp(n, "t2r-fh-f-h", 10) == 0 && n[10] && std::strncmp(n + 11, "ale-head-", 9) == 0) {
        const int k = std::snprintf(out, static_cast<size_t>(cap), "militia-farm01-head-%s", n + 20);
        return k > 0 && k < cap;
    }
    if (std::strncmp(n, "t2r-wh-f-hhale-", 15) == 0 && std::strstr(n, "-torso") && !std::strstr(n, "arm-")) {
        const int k = std::snprintf(out, static_cast<size_t>(cap), "militia-farm01-%s", n + 15);
        return k > 0 && k < cap;
    }
    if (std::strncmp(n, "t2r-wh-m-hhe-", 13) == 0 && std::strstr(n, "-torso") && !std::strstr(n, "arm-")) {
        const int k = std::snprintf(out, static_cast<size_t>(cap), "militia-arm1-%s", n + 13);
        return k > 0 && k < cap;
    }
    if (std::strncmp(n, "t2r-fh-m-h", 10) == 0 && n[10] && std::strncmp(n + 11, "e-head-", 7) == 0) {
        const int k = std::snprintf(out, static_cast<size_t>(cap), "militia-arm1-head-%s", n + 18);
        return k > 0 && k < cap;
    }
    for (const auto& r : kRep) {
        const char* at = std::strstr(n, r[0]);
        if (!at) continue;
        const int k = std::snprintf(out, static_cast<size_t>(cap), "%.*s%s%s",
                                    static_cast<int>(at - n), n, r[1], at + std::strlen(r[0]));
        return k > 0 && k < cap;
    }
    return 0;
}

[[nodiscard]] inline bool IsPushed(const char* n) noexcept
{
    return n && (std::strstr(n, "-arm1-") || std::strstr(n, "-farm01-")
                 || std::strstr(n, "-bp-armour") || std::strstr(n, "-pushed-"));
}

[[nodiscard]] inline bool InList(const char* const* l, const char* n) noexcept
{
    for (; l && *l; ++l) if (std::strcmp(*l, n) == 0) return true;
    return false;
}

[[nodiscard]] inline int ConflictCat(int fac, int sex, const uint8_t* worn, int cat, int k) noexcept
{
    const cz_item_t* x = cat >= 0 && cat < kWearCats ? Item(fac, sex, cat, k) : nullptr;
    if (!x || !worn || !x->parts || !x->parts[0]) return -1;
    for (int c = 0; c < kWearCats; ++c) {
        if (c == cat) continue;
        const cz_item_t* w = Item(fac, sex, c, worn[c]);
        if (!w || !w->hide || !w->hide[0]) continue;
        bool all = true;
        for (const char* const* p = x->parts; *p && all; ++p) all = InList(w->hide, *p);
        if (all) return c;
    }
    return -1;
}

[[nodiscard]] inline bool ItemPart(int fac, int sex, const char* n) noexcept
{
    if (!n) return false;
    for (int c = 0; c < kWearCats; ++c)
        for (int k = 0; k < Count(fac, sex, c); ++k) {
            const cz_item_t* it = Item(fac, sex, c, k);
            if (InList(it->parts, n) || InList(it->hide, n)) return true;
        }
    return false;
}

[[nodiscard]] inline bool IsSlotPart(const char* n) noexcept
{
    if (!n) return false;
    static constexpr const char* kSlots[] = {
        "-head-", "-torso", "-legs", "backpack", "-bp-", "-hat-", "-mask-", "-hood"};
    for (const char* s : kSlots) if (std::strstr(n, s)) return true;
    return false;
}

[[nodiscard]] inline bool Kept(const Part* sup, const uint8_t* keep, int n, const char* name) noexcept
{
    for (int i = 0; i < n; ++i) if (keep[i] && std::strcmp(sup[i].name, name) == 0) return true;
    return false;
}

inline bool Take(const Part* sup, uint8_t* keep, int n, const char* name, int hidden) noexcept
{
    if (Kept(sup, keep, n, name)) return true;
    for (int i = 0; i < n; ++i)
        if (!keep[i] && std::strcmp(sup[i].name, name) == 0 && (hidden < 0 || sup[i].hidden == hidden)) {
            keep[i] = 1;
            return true;
        }
    return false;
}

inline void Effective(int fac, int sex, const uint8_t* it, uint8_t* out) noexcept
{
    std::memcpy(out, it, CZ_NCAT);
    for (int c = 0; c < kWearCats; ++c)
        if (ConflictCat(fac, sex, it, c, it[c]) >= 0) out[c] = CZ_DEFAULT[fac][sex][c];
}

inline int Select(int fac, int sex, const uint8_t* it0, const Part* sup, int n,
                  const char* const* tx, const char* const* lx, uint8_t* keep) noexcept
{
    uint8_t it[CZ_NCAT];
    Effective(fac, sex, it0, it);
    std::memset(keep, 0, static_cast<size_t>(n));

    const char* hide[kHideMax];
    int nh = 0;
    for (int c = 0; c < kWearCats; ++c) {
        const cz_item_t* x = Item(fac, sex, c, it[c]);
        for (const char* const* h = x ? x->hide : nullptr; h && *h && nh < kHideMax; ++h)
            hide[nh++] = *h;
    }
    for (int c = 0; c < kWearCats; ++c) {
        const cz_item_t* x = Item(fac, sex, c, it[c]);
        for (const char* const* p = x ? x->parts : nullptr; p && *p; ++p) {
            bool hid = false;
            for (int h = 0; h < nh; ++h) if (std::strcmp(hide[h], *p) == 0) { hid = true; break; }
            if (hid) { Take(sup, keep, n, *p, 1); continue; }
            if (!Take(sup, keep, n, *p, 0)) return -1;
        }
    }
    for (int i = 0; i < n; ++i) {
        char q[0x40];
        if (keep[i] && !IsPushed(sup[i].name) && PushedName(sup[i].name, q, sizeof q))
            Take(sup, keep, n, q, -1);
    }
    for (int i = 0; i < n; ++i) {
        const char* nm = sup[i].name;
        if (keep[i] || Kept(sup, keep, n, nm)) continue;
        if (std::strncmp(nm, "slaver-", 7) == 0) { keep[i] = 1; continue; }
        if (IsPushed(nm) || ItemPart(fac, sex, nm) || IsSlotPart(nm)) continue;
        if (std::strstr(nm, "-holster-")) continue;
        if (InList(std::strstr(nm, "chestrig") ? tx : lx, nm)) keep[i] = 1;
    }
    int k = 0;
    for (int i = 0; i < n; ++i) k += keep[i];
    return k;
}

inline int g_noPushedProps = 0;
inline int& cz_no_pushed_props = g_noPushedProps;

inline int SelectProps(int fac, int sex, const uint8_t* it0, const char* const* names, int n, uint8_t* keep) noexcept
{
    uint8_t it[CZ_NCAT];
    Effective(fac, sex, it0, it);
    std::memset(keep, 0, static_cast<size_t>(n));
    int k = 0;
    for (int c = 0; c < kWearCats; ++c) {
        const cz_item_t* x = Item(fac, sex, c, it[c]);
        for (const char* const* p = x ? x->props : nullptr; p && *p; ++p) {
            char q[0x40];
            const bool pq = !g_noPushedProps && PushedName(*p, q, sizeof q) != 0;
            for (int i = 0; i < n; ++i)
                if (!keep[i] && (std::strcmp(names[i], *p) == 0 || (pq && std::strcmp(names[i], q) == 0))) {
                    keep[i] = 1;
                    ++k;
                }
        }
    }
    return k;
}

inline int ArmourPairs(const Part* sup, const uint8_t* keep, int n,
                       const char** orig, const char** copy, int* mask, int cap) noexcept
{
    int k = 0;
    for (int i = 0; i < n && k < cap; ++i) {
        char q[0x40];
        if (!keep[i] || IsPushed(sup[i].name) || !PushedName(sup[i].name, q, sizeof q)
            || !Kept(sup, keep, n, q))
            continue;
        if (std::strstr(sup[i].name, "-uparm-") || std::strstr(sup[i].name, "-loarm-")) continue;
        if (sup[i].hidden && !std::strstr(sup[i].name, "-head-")) continue;
        int j = 0;
        while (j < n && !(keep[j] && std::strcmp(sup[j].name, q) == 0)) ++j;
        orig[k] = sup[i].name;
        copy[k] = sup[j].name;
        mask[k] = std::strstr(sup[i].name, "hooddown") ? 3 : std::strstr(sup[i].name, "-head-") ? 1 : 2;
        ++k;
    }
    return k;
}

inline int FaceLook(const char* head, char* out, int cap) noexcept
{
    const char* at = head ? std::strstr(head, "-head-") : nullptr;
    if (!at) return 0;
    const int k = std::snprintf(out, static_cast<size_t>(cap), "%.*s-%s",
                                static_cast<int>(at - head), head, at + 6);
    return k > 0 && k < cap;
}

inline int LookName(int fac, int sex, int body, char* out, int cap) noexcept
{
    if (fac < 0 || fac >= CZ_NFAC || sex < 0 || sex >= CZ_NSEX) return 0;
    return std::snprintf(out, static_cast<size_t>(cap), "t2r-cz-%c%c-%d",
                         fac ? 's' : 'w', sex ? 'f' : 'm', body) < cap;
}



} // namespace net::ui::customize::core
