#pragma once

// customize-core: the daemon wire.
// Included at the end of customize-core.hpp.

#include "net/ui/customize/customize-core.hpp"

namespace net::ui::customize::core {

[[nodiscard]] inline uint16_t TableId() noexcept
{
    uint32_t h = 2166136261u;
    for (int f = 0; f < CZ_NFAC; ++f)
        for (int s = 0; s < CZ_NSEX; ++s)
            for (int c = 0; c < CZ_NCAT; ++c) {
                const cz_list_t& L = CZ_LISTS[f][s][c];
                for (int i = 0; i < L.n; ++i) {
                    for (const unsigned char* q = reinterpret_cast<const unsigned char*>(L.items[i].label); *q; ++q)
                        h = (h ^ *q) * 16777619u;
                    h = (h ^ 0x1fu) * 16777619u;
                }
                h = (h ^ 0x1eu) * 16777619u;
            }
    return static_cast<uint16_t>(h ^ (h >> 16));
}

[[nodiscard]] inline int Key(const char* s, const char* const* keys, int n) noexcept
{
    if (!s) return -1;
    for (int i = 0; i < n; ++i)
        if (keys[i] && std::strcmp(s, keys[i]) == 0) return i;
    return -1;
}

template <std::size_t N>
[[nodiscard]] inline int Key(const char* s, const std::array<const char*, N>& keys) noexcept
{
    return Key(s, keys.data(), static_cast<int>(N));
}

inline constexpr uint8_t kLegacyDrop[][4] = {
    {1, 0, CZ_TORSO, 0}, // Seraphite male TAN RAINCOAT removed
};
inline const uint8_t CZ_LEGACY_DROP[][4] = {{1, 0, CZ_TORSO, 0}};

[[nodiscard]] inline int WearIndex(int f, int s, int c, const char* label) noexcept
{
    if (!label) return -1;
    const cz_list_t& L = CZ_LISTS[f][s][c];
    for (int i = 0; i < L.n; ++i)
        if (std::strcmp(L.items[i].label, label) == 0) return i;
    return -1;
}

inline int Parse(Profile& p, const char* txt) noexcept
{
    Defaults(p);
    bool wear = false;
    if (!txt || std::strncmp(txt, "T2RCZ1", 6) != 0) return 0;
    const char* ln = txt;
    while (ln && *ln) {
        char line[160];
        const char* e = std::strchr(ln, '\n');
        size_t n = e ? static_cast<size_t>(e - ln) : std::strlen(ln);
        if (n >= sizeof line) n = sizeof line - 1;
        std::memcpy(line, ln, n);
        line[n] = 0;
        ln = e ? e + 1 : nullptr;

        if (std::strncmp(line, "grant ", 6) == 0) {
            size_t e2 = std::strlen(line);
            while (e2 > 6 && (line[e2 - 1] == 13 || line[e2 - 1] == ' ')) line[--e2] = 0;
            const char* lb = Label(line + 6);
            for (int i = 0; lb && i < kGrantMax; ++i) {
                if (p.grant[i] == lb) break;
                if (!p.grant[i]) { p.grant[i] = lb; break; }
            }
            continue;
        }
        if (std::strncmp(line, "wear ", 5) == 0) {
            char wf[8]{}, ws[8]{}, wc[12]{};
            int at = 0;
            if (std::sscanf(line, "wear %7s %7s %11s %n", wf, ws, wc, &at) == 3 && at > 0) {
                size_t e2 = std::strlen(line);
                while (e2 > static_cast<size_t>(at) && (line[e2 - 1] == 13 || line[e2 - 1] == ' '))
                    line[--e2] = 0;
                const int f = Key(wf, kFacKeys);
                const int s = Key(ws, kSexKeys);
                const int c = Key(wc, kWearKeys);
                const int i = (f >= 0 && s >= 0 && c >= 0) ? WearIndex(f, s, c, line + at) : -1;
                if (f >= 0 && s >= 0 && c >= 0) wear = true;
                if (i >= 0) p.it[f][s][c] = static_cast<uint8_t>(i);
            }
            continue;
        }

        char kw[8]{}, fa[8]{}, fs[24]{}, ss[8]{};
        int v[kWearCats]{};
        unsigned long un = 0;
        int f0 = -1, f1 = -1;
        bool got = false;
        if (std::sscanf(line, "%7s %7s %23s %lu", kw, fa, fs, &un) == 4
            && Key(fa, kFacKeys) >= 0
            && (!std::strcmp(kw, "stat") || !std::strcmp(kw, "mapwin")
                || !std::strcmp(kw, "count") || !std::strcmp(kw, "best"))) {
            f0 = f1 = Key(fa, kFacKeys);
            got = true;
        } else if (std::sscanf(line, "%7s %23s %lu", kw, fs, &un) == 3
                   && (!std::strcmp(kw, "stat") || !std::strcmp(kw, "mapwin")
                       || !std::strcmp(kw, "count") || !std::strcmp(kw, "best")
                       || !std::strcmp(kw, "flag"))) {
            f0 = 0;
            f1 = CZ_NFAC - 1;
            got = true;
        }
        if (got) {
            if (un > 1000000UL) un = 1000000UL;
            if (!std::strcmp(kw, "flag")) {
                const int i = Key(fs, kFlagKeys);
                if (i >= 0 && un) p.flags.raw |= 1u << i;
                continue;
            }
            for (int f = f0; f <= f1; ++f) {
                Fstat& q = p.fs[f];
                if (!std::strcmp(kw, "stat")) {
                    const int i = Key(fs, CZK_KEY, CZK_N);
                    if (IsScalarKind(i)) q.st[i] = static_cast<uint32_t>(un);
                } else if (!std::strcmp(kw, "mapwin")) {
                    const int m = Key(fs, CZ_UMAP_KEY, CZ_NUMAP);
                    if (m >= 0) q.mw[m] = static_cast<uint32_t>(un);
                } else {
                    int i = 0;
                    while (i < CZ_NLBL && !(CZ_LBL_KEY[i] && std::strcmp(fs, CZ_LBL_KEY[i]) == 0))
                        ++i;
                    if (i < CZ_NLBL) (kw[0] == 'c' ? q.cnt : q.best)[i] = static_cast<uint32_t>(un);
                }
            }
            continue;
        }

        const int k = std::sscanf(line, "%7s %7s %7s %d %d %d %d %d %d %d",
                                  kw, fs, ss, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]);
        if (k < 3) continue;
        const int f = Key(fs, kFacKeys);
        const int s = Key(ss, kSexKeys);
        if (f < 0 || s < 0) continue;
        if (!std::strcmp(kw, "side")) p.sex[f] = static_cast<uint8_t>(s);
        else if (!std::strcmp(kw, "look"))
            for (int c = 0; c < kWearCats && c < k - 3; ++c)
                p.it[f][s][c] = static_cast<uint8_t>(v[c] >= 0 && v[c] < 256 ? v[c] : 255);
    }

    if (!wear)
        for (const auto& q : kLegacyDrop) {
            uint8_t& slot = p.it[q[0]][q[1]][q[2]];
            if (slot == 255) continue;
            if (slot == q[3]) slot = CZ_DEFAULT[q[0]][q[1]][q[2]];
            else if (slot > q[3]) --slot;
        }

    Clamp(p);
    ClampLocked(p);
    return 1;
}

inline int Format(const Profile& p, char* out, int cap) noexcept
{
    if (!out || cap <= 0) return 0;
    int n = std::snprintf(out, static_cast<size_t>(cap), "T2RCZ1\n");
    for (int f = 0; f < CZ_NFAC && n < cap; ++f)
        n += std::snprintf(out + n, static_cast<size_t>(cap - n), "side %s %s\n",
                           kFacKeys[f], kSexKeys[p.sex[f] < CZ_NSEX ? p.sex[f] : 0]);
    for (int f = 0; f < CZ_NFAC && n < cap; ++f)
        for (int s = 0; s < CZ_NSEX && n < cap; ++s) {
            n += std::snprintf(out + n, static_cast<size_t>(cap - n), "look %s %s", kFacKeys[f], kSexKeys[s]);
            for (int c = 0; c < kWearCats && n < cap; ++c)
                n += std::snprintf(out + n, static_cast<size_t>(cap - n), " %d", p.it[f][s][c]);
            if (n < cap) n += std::snprintf(out + n, static_cast<size_t>(cap - n), "\n");
        }
    for (int f = 0; f < CZ_NFAC && n < cap; ++f)
        for (int s = 0; s < CZ_NSEX && n < cap; ++s)
            for (int c = 0; c < kWearCats && n < cap; ++c) {
                const cz_item_t* x = Item(f, s, c, p.it[f][s][c]);
                if (x) n += std::snprintf(out + n, static_cast<size_t>(cap - n), "wear %s %s %s %s\n",
                                          kFacKeys[f], kSexKeys[s], kWearKeys[c], x->label);
            }
    for (int f = 0; f < CZ_NFAC; ++f) {
        const Fstat& q = p.fs[f];
        const char* fk = kFacKeys[f];
        for (int i = 1; i < CZK_N && n < cap; ++i)
            if (IsScalarKind(i))
                n += std::snprintf(out + n, static_cast<size_t>(cap - n), "stat %s %s %u\n",
                                   fk, CZK_KEY[i], static_cast<unsigned>(q.st[i]));
        for (int m = 0; m < CZ_NUMAP && n < cap; ++m)
            n += std::snprintf(out + n, static_cast<size_t>(cap - n), "mapwin %s %s %u\n",
                               fk, CZ_UMAP_KEY[m], static_cast<unsigned>(q.mw[m]));
        for (int i = 0; i < CZ_NLBL && n < cap; ++i)
            if (CZ_LBL_KEY[i] && q.cnt[i])
                n += std::snprintf(out + n, static_cast<size_t>(cap - n), "count %s %s %u\n",
                                   fk, CZ_LBL_KEY[i], static_cast<unsigned>(q.cnt[i]));
        for (int i = 0; i < CZ_NLBL && n < cap; ++i)
            if (CZ_LBL_KEY[i] && q.best[i])
                n += std::snprintf(out + n, static_cast<size_t>(cap - n), "best %s %s %u\n",
                                   fk, CZ_LBL_KEY[i], static_cast<unsigned>(q.best[i]));
    }
    for (int i = 0; i < kFlagCount && n < cap; ++i)
        if (p.flags.raw & (1u << i))
            n += std::snprintf(out + n, static_cast<size_t>(cap - n), "flag %s 1\n", kFlagKeys[i]);
    for (int i = 0; i < kGrantMax && n < cap; ++i)
        if (p.grant[i])
            n += std::snprintf(out + n, static_cast<size_t>(cap - n), "grant %s\n", p.grant[i]);
    return n < cap ? n : cap - 1;
}

inline int Msg(const Profile& p, uint8_t counter, uint8_t* b) noexcept
{
    if (!b) return 0;
    const uint16_t id = TableId();
    b[0] = kVer;
    b[1] = static_cast<uint8_t>(id);
    b[2] = static_cast<uint8_t>(id >> 8);
    b[3] = counter;
    for (int f = 0; f < CZ_NFAC; ++f) {
        uint8_t* q = b + 4 + f * (1 + kWearCats);
        const uint8_t s = p.sex[f] < CZ_NSEX ? p.sex[f] : 0;
        q[0] = s;
        for (int c = 0; c < kWearCats; ++c) q[1 + c] = p.it[f][s][c];
    }
    return kMsgLen;
}

// The wire frame: [u8 ver][u16 LE table id][u8 counter][per faction: u8 sex + the item bytes].
#pragma pack(push, 1)
struct WireHeader {
    uint8_t  ver;
    uint16_t tableId;
    uint8_t  counter;
};
struct WireFac {
    uint8_t sex;
    uint8_t it[kWearCats];
};
#pragma pack(pop)
static_assert(sizeof(WireHeader) == 4, "customize wire header");

struct Wire {
    uint8_t ok = 0;
    uint8_t counter = 0;
    std::array<uint8_t, CZ_NFAC> sex{};
    uint8_t it[CZ_NFAC][kWearCats]{};
};
using Wire = Wire;

inline int Recv(const uint8_t* b, int len, Wire& out) noexcept
{
    out = Wire{};
    const auto* h = reinterpret_cast<const WireHeader*>(b);
    if (!b || len < kMsgLen || h->ver != kVer || h->tableId != TableId())
        return 0;
    out.counter = h->counter;
    const auto* rows = reinterpret_cast<const WireFac*>(b + sizeof(WireHeader));
    for (int f = 0; f < CZ_NFAC; ++f) {
        const WireFac& q = rows[f];
        if (q.sex >= CZ_NSEX) return 0;
        out.sex[f] = q.sex;
        for (int c = 0; c < kWearCats; ++c) {
            if (q.it[c] >= Count(f, q.sex, c)) return 0;
            out.it[f][c] = q.it[c];
        }
    }
    out.ok = 1;
    return 1;
}

// ---- compose helpers -------------------------------------------------------

struct Part { const char* name = nullptr; uint8_t hidden = 0; };




} // namespace net::ui::customize::core
