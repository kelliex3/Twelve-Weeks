// Pure profile/file/wire core for build-191 CUSTOMIZE (ported from
// tools/ext/customize_core.h). No engine/Windows dependency; standalone-tested by
// mod/tests/customize_core_test.cpp. Item tables live in customize-items.hpp.
// Append-only indexes and save/wire rules are preserved exactly.
#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string_view>

#include "customize-items.hpp"

namespace net::ui::customize::core {

inline constexpr int kVer = 2;                 // + MASK category, one more index per faction
inline constexpr int kWearCats = 7;            // hat torso lower backpack face melee mask
inline constexpr int kMsgLen = 4 + 2 * (1 + kWearCats);
inline constexpr int kHideMax = 256;
inline constexpr int kGrantMax = 24;

// Compile-time gate for the UNLOCKED ONLY filter. The profile flag and its file
// round-trip always exist (saved indexes are append-only); this controls the
// page input/filter so a shipping build can drop the feature without changing
// the file or wire format.
#ifndef TO1_CZ_UONLY
#define TO1_CZ_UONLY 1
#endif
inline constexpr bool kUonlyEnabled = TO1_CZ_UONLY != 0;

// Page geometry from tools/features/customize_widgets.py (3840 x 2160 canvas).
// Kept beside the row helpers so hover / focus tests can run without the owner.
inline constexpr int   kCols = 3;
inline constexpr int   kRows = 4;
inline constexpr int   kCards = kCols * kRows;
inline constexpr float kHeadX = 146.0f;
inline constexpr float kHeadCy = 166.0f;
inline constexpr float kHeadPt = 66.0f;
inline constexpr float kHeadRuleX1 = 3700.0f;
inline constexpr float kFacY = kHeadCy + 20.0f;
inline constexpr float kFacH = 72.0f;
inline constexpr float kFacPad = 32.0f;
inline constexpr float kFacW = 1240.0f;
inline constexpr float kBarCy = 361.0f;
inline constexpr float kBarIcX0 = 372.0f;
inline constexpr float kBarCell = 88.0f;
inline constexpr float kBarGap = 34.0f;
inline constexpr float kTabAlphaOff = 84.0f / 255.0f;
inline constexpr float kItemX = 191.0f;
inline constexpr float kItemCy = 497.0f;
inline constexpr float kItemPt = 56.0f;
inline constexpr float kItemRuleX1 = 1310.0f;
inline constexpr float kGridX = 205.0f;
inline constexpr float kGridY = 615.0f;
inline constexpr float kCardW = 300.0f;
inline constexpr float kCardH = 275.0f;
inline constexpr float kCardGap = 32.0f;
inline constexpr float kSbX = kGridX + kCols * kCardW + (kCols - 1) * kCardGap + 30.0f;
inline constexpr float kCardTextW = 190.0f;
inline constexpr float kReqDsY = kGridY + kRows * kCardH + (kRows - 1) * kCardGap + 36.0f + 56.0f;
inline constexpr float kReqPt = 32.0f;
inline constexpr float kReqNPt = 28.0f;
inline constexpr float kReqLineH = 60.0f;
inline constexpr int   kReqMaxLines = 3;
inline constexpr float kReqBarH = 6.0f;

// Compatibility names used by existing callers/tests.

struct Fstat {
    std::array<uint32_t, CZK_N> st{};
    std::array<uint32_t, CZ_NUMAP> mw{};
    std::array<uint32_t, CZ_NLBL> cnt{};
    std::array<uint32_t, CZ_NLBL> best{};
};

// Worn item index per [faction][sex][category]. Nested std::array keeps the
// existing p.it[f][s][c] indexing while carrying its dimensions in the type.
using WornTable = std::array<std::array<std::array<uint8_t, CZ_NCAT>, CZ_NSEX>, CZ_NFAC>;

union ProfileFlags {
    uint32_t raw;
    struct Bits {
        uint32_t chTip : 1;   // kFlagChTip
        uint32_t uonly : 1;   // kFlagUonly
        uint32_t rest  : 30;
    } bits;
};
static_assert(sizeof(ProfileFlags) == 4);

struct Profile {
    std::array<uint8_t, CZ_NFAC> sex{};
    WornTable it{};                           // [..][CZ_SEX] unused (sex[] holds it)
    std::array<Fstat, CZ_NFAC> fs{};
    ProfileFlags flags{};                        // one-time UI state
    std::array<const char*, kGrantMax> grant{};  // labels into item tables (or nullptr)
};


inline constexpr uint32_t kFlagChTip = 1u;
inline constexpr uint32_t kFlagUonly = 2u;

inline constexpr std::array<const char*, 2> kFlagKeys{{"chtip", "uonly"}};
inline constexpr int kFlagCount = static_cast<int>(kFlagKeys.size());

inline constexpr std::array<const char*, CZ_NFAC> kFacKeys{{"wlf", "scar"}};
inline constexpr std::array<const char*, CZ_NSEX> kSexKeys{{"m", "f"}};
inline constexpr std::array<const char*, kWearCats> kWearKeys{
    {"hat", "torso", "lower", "backpack", "face", "melee", "mask"}};

[[nodiscard]] constexpr bool IsScalarKind(int k) noexcept
{
    return k > 0 && k < CZK_N && k != CZK_MAPWINS && k != CZK_COUNT && k != CZK_BEST;
}

[[nodiscard]] inline int Count(int fac, int sex, int cat) noexcept
{
    if (fac < 0 || fac >= CZ_NFAC || sex < 0 || sex >= CZ_NSEX || cat < 0 || cat >= CZ_NCAT)
        return 0;
    return CZ_LISTS[fac][sex][cat].n;
}

[[nodiscard]] inline const cz_item_t* Item(int fac, int sex, int cat, int i) noexcept
{
    return i >= 0 && i < Count(fac, sex, cat) ? &CZ_LISTS[fac][sex][cat].items[i] : nullptr;
}

[[nodiscard]] inline int WearIndex(int f, int s, int c, const char* label) noexcept;
[[nodiscard]] inline int ConflictCat(int fac, int sex, const uint8_t* worn, int cat, int k) noexcept;

// The saved category order stays append-only; the tab bar puts MASK next to
// HEADWEAR. `tabIc<i>` uses the saved category but is drawn at `TabPos(cat)`.
inline constexpr std::array<int, CZ_NCAT> kTabOrder{{
    CZ_HAT, CZ_MASK, CZ_TORSO, CZ_LOWER, CZ_BACKPACK, CZ_FACE, CZ_MELEE, CZ_SEX}};
inline constexpr std::array<const char*, CZ_NCAT> kCatIcon{{
    "cz-hat", "cz-torso", "cz-lower", "cz-backpack", "cz-face", "cz-melee", "cz-mask", "cz-sex"}};
inline constexpr std::array<const char*, CZ_NFAC> kFacName{{"WLF", "SERAPHITES"}};
inline constexpr const char* const kFacLogo[CZ_NFAC] = {
    "streaming/photo-mode/logos/wlf-wolf-logo.png",
    "streaming/photo-mode/logos/scar-logo.png"};

[[nodiscard]] inline int TabPos(int cat) noexcept
{
    for (int i = 0; i < CZ_NCAT; ++i) if (kTabOrder[i] == cat) return i;
    return 0;
}

[[nodiscard]] inline int TabStep(int cat, int d) noexcept
{
    const int at = TabPos(cat) + d;
    return kTabOrder[(at % CZ_NCAT + CZ_NCAT) % CZ_NCAT];
}

// Faction whose list holds item it (progress is that faction's).
[[nodiscard]] inline int ItemFac(const cz_item_t* it) noexcept
{
    if (!it) return 0;
    for (int f = 0; f < CZ_NFAC; ++f)
        for (int s = 0; s < CZ_NSEX; ++s)
            for (int c = 0; c < CZ_NCAT; ++c) {
                const cz_list_t& L = CZ_LISTS[f][s][c];
                if (it >= L.items && it < L.items + L.n) return f;
            }
    return 0;
}

[[nodiscard]] inline uint32_t Progress(const Profile& p, const cz_item_t* it) noexcept
{
    if (!it || !it->uk || it->uk >= CZ_NCHAL) return 0;
    const cz_chal_t& c = CZ_CHAL[it->uk];
    const Fstat& q = p.fs[ItemFac(it)];
    switch (c.kind) {
    case CZK_MAPWINS: return it->um < CZ_NUMAP ? q.mw[it->um] : 0;
    case CZK_COUNT:   return c.arg < CZ_NLBL ? q.cnt[c.arg] : 0;
    case CZK_BEST:    return c.arg < CZ_NLBL ? q.best[c.arg] : 0;
    default:          return IsScalarKind(c.kind) ? q.st[c.kind] : 0;
    }
}

[[nodiscard]] inline bool Granted(const Profile& p, const cz_item_t* it) noexcept
{
    if (!it) return false;
    if (it->uk < CZ_NCHAL && (CZ_CHAL[it->uk].kind == CZK_OG || CZ_CHAL[it->uk].kind == CZK_KELLIE))
        return false;
    for (const char* g : p.grant)
        if (g && std::strcmp(g, it->label) == 0) return true;
    return false;
}

// The list label a "grant" line names (first row of any list with that label).
[[nodiscard]] inline const char* Label(const char* name) noexcept
{
    if (!name) return nullptr;
    for (int f = 0; f < CZ_NFAC; ++f)
        for (int s = 0; s < CZ_NSEX; ++s)
            for (int c = 0; c < CZ_NCAT; ++c) {
                const cz_list_t& L = CZ_LISTS[f][s][c];
                for (int i = 0; i < L.n; ++i)
                    if (std::strcmp(L.items[i].label, name) == 0) return L.items[i].label;
            }
    return nullptr;
}

// 1 = added, 0 = already there / no such label / no room.
[[nodiscard]] inline bool GrantAdd(Profile& p, const char* label) noexcept
{
    const char* lb = Label(label);
    if (!lb) return false;
    for (const char* g : p.grant) if (g == lb) return false;
    for (auto& g : p.grant) if (!g) { g = lb; return true; }
    return false;
}

[[nodiscard]] inline bool Unlocked(const Profile& p, const cz_item_t* it) noexcept
{
    return it && (!it->uk || Granted(p, it) || (it->uk < CZ_NCHAL && Progress(p, it) >= it->un));
}

// Plain rows have a title / line but no challenge bar.
[[nodiscard]] inline bool PlainKind(int kind) noexcept
{
    return kind == CZK_OG || kind == CZK_KELLIE || kind == CZK_ACH;
}

// The story gas masks (card pictures from wlf_gasmasks) hide the whole body;
// release builds never list them. Their saved indexes stay valid and fall back
// to GAS MASK on load.
[[nodiscard]] inline bool StoryMask(const cz_item_t* it) noexcept
{
    return it && it->pic && std::strstr(it->pic, "-grp-t2r-gm-") != nullptr;
}

[[nodiscard]] inline int StoryMaskFallback(Profile& p) noexcept
{
    int changed = 0;
    for (int f = 0; f < CZ_NFAC; ++f)
        for (int s = 0; s < CZ_NSEX; ++s) {
            const cz_item_t* it = Item(f, s, CZ_MASK, p.it[f][s][CZ_MASK]);
            if (!StoryMask(it)) continue;
            const int gas = WearIndex(f, s, CZ_MASK, "GAS MASK");
            if (gas < 0) continue;
            p.it[f][s][CZ_MASK] = static_cast<uint8_t>(gas);
            ++changed;
        }
    return changed;
}

// One row of a category list the CUSTOMIZE page actually draws. `owner` is the
// hidden-row account (KELLIE); the native port has no such privileged account.
// `storyMasks` is the dev opt-in sidecar (release builds always pass false).
// reference cz_tier_hidden: an item that cannot be worn in a match (tier > 1) is not listed
// at all. `showTier` = t2r-cz-show-tier.txt next to the exe (cached by the owner; pure core
// takes it as an arg). tier<=1 or showTier -> listed.
[[nodiscard]] inline bool CzTierHidden(const cz_item_t* it, bool showTier) noexcept
{
    return it && it->tier > 1 && !showTier;
}

[[nodiscard]] inline bool Unlisted(const cz_item_t* it, bool owner,
                                    bool storyMasks, bool tierHidden = false) noexcept
{
    return !it || (it->hid != 0 && !owner) || (StoryMask(it) && !storyMasks) || tierHidden;
}
// reference cz_story_mask_off: story mask not offered. `storyMasks` = cz_story_masks_shown.

// reference cz_unlisted(it): hidden || cz_story_mask_off || cz_tier_hidden.
// `showTier` = t2r-cz-show-tier.txt (cz_tier_hidden's cached `show`); `storyMasks`=cz_story_masks_shown.

// UNLOCKED ONLY: keep the worn item listed so the grid never loses its check;
// SEX is never filtered. Locked rows are hidden, hidden/story rows stay hidden.
[[nodiscard]] inline bool RowOut(const Profile& p, int fac, int sex, int cat,
                                 int k, bool owner, bool storyMasks, bool showTier = false) noexcept
{
    const cz_item_t* it = Item(fac, sex, cat, k);
    if (Unlisted(it, owner, storyMasks, CzTierHidden(it, showTier))) return true;
    if (!kUonlyEnabled || !p.flags.bits.uonly || cat == CZ_SEX) return false;
    const int worn = p.it[fac][sex < CZ_NSEX ? sex : 0][cat];
    if (k == worn) return false;
    return !Unlocked(p, it);
}

[[nodiscard]] inline int Listed(const Profile& p, int fac, int sex, int cat,
                                 bool owner, bool storyMasks, bool showTier = false) noexcept
{
    int n = 0;
    for (int k = 0; k < Count(fac, sex, cat); ++k)
        n += !RowOut(p, fac, sex, cat, k, owner, storyMasks, showTier);
    return n;
}

// Page row position -> table index (and back). Unlisted indexes map to row 0 so
// a saved look that is no longer shown still has a safe focus / check slot.
[[nodiscard]] inline int R2K(const Profile& p, int fac, int sex, int cat, int r,
                             bool owner, bool storyMasks, bool showTier = false) noexcept
{
    if (r < 0) return -1;
    for (int k = 0; k < Count(fac, sex, cat); ++k)
        if (!RowOut(p, fac, sex, cat, k, owner, storyMasks, showTier) && r-- == 0) return k;
    return -1;
}

[[nodiscard]] inline int K2R(const Profile& p, int fac, int sex, int cat, int k,
                             bool owner, bool storyMasks, bool showTier = false) noexcept
{
    int r = 0;
    const int n = Count(fac, sex, cat);
    for (int i = 0; i < n && i < k; ++i)
        r += !RowOut(p, fac, sex, cat, i, owner, storyMasks, showTier);
    return k >= 0 && k < n && !RowOut(p, fac, sex, cat, k, owner, storyMasks, showTier) ? r : 0;
}

[[nodiscard]] inline int Equipped(const Profile& p, int fac, int sex, int cat) noexcept
{
    return cat == CZ_SEX ? (sex < CZ_NSEX ? p.sex[fac] : 0)
                         : p.it[fac][sex < CZ_NSEX ? sex : 0][cat];
}

[[nodiscard]] inline int EquippedRow(const Profile& p, int fac, int sex, int cat,
                                     bool owner, bool storyMasks) noexcept
{
    return K2R(p, fac, sex, cat, Equipped(p, fac, sex, cat), owner, storyMasks);
}

// Fill an unlock requirement without the engine / locale layer. The caller
// applies loc_tr() to the completed title and line, as the ext does.
struct LockParts {
    const char* title = "";
    char line[160]{};
    uint32_t done = 0;
    uint32_t need = 0;
};

[[nodiscard]] inline LockParts LockTextFor(const Profile& p, const cz_item_t* it) noexcept
{
    LockParts out;
    if (!it || !it->uk || it->uk >= CZ_NCHAL) return out;
    const cz_chal_t& c = CZ_CHAL[it->uk];
    char t[112];
    out.need = it->un;
    if (c.kind == CZK_SAFES && out.need == 1)
        std::snprintf(t, sizeof t, "CRACK A SAFE IN INTERROGATION");
    else if (c.kind == CZK_MAPWINS && out.need == 1)
        std::snprintf(t, sizeof t, "WIN A MATCH ON %s",
                      it->um < CZ_NUMAP ? CZ_UMAP_NAME[it->um] : "?");
    else if (c.kind == CZK_WEEKS && out.need == 1)
        std::snprintf(t, sizeof t, "SURVIVE A WEEK");
    else if (c.kind == CZK_FLAWLESS && out.need == 1)
        std::snprintf(t, sizeof t, "WIN A MATCH WITHOUT DYING");
    else if (c.kind == CZK_MAPWINS)
        std::snprintf(t, sizeof t, c.line, out.need,
                      it->um < CZ_NUMAP ? CZ_UMAP_NAME[it->um] : "?");
    else
        std::snprintf(t, sizeof t, c.line, out.need);
    std::snprintf(out.line, sizeof out.line, "%s", t);
    out.title = c.title;
    const uint32_t got = Progress(p, it);
    out.done = got < out.need ? got : out.need;
    return out;
}

inline void LockLine(const Profile& p, const cz_item_t* it, char* out, int cap) noexcept
{
    if (!out || cap <= 0) return;
    out[0] = 0;
    const LockParts lp = LockTextFor(p, it);
    if (!lp.title[0] && !lp.line[0]) return;
    std::snprintf(out, static_cast<size_t>(cap), "%s:  %s  %u / %u",
                  lp.title, lp.line, lp.done, lp.need);
}

// cz_req_lines from the generator: greedy wrap on the kill-feed glyph widths.
[[nodiscard]] inline float ReqCharWidth(unsigned char c) noexcept
{
    return c == ' ' ? 0.40f : (c >= 'a' && c <= 'z') ? 0.62f : 0.80f;
}

[[nodiscard]] inline int ReqLines(const char* text, float pt, float width) noexcept
{
    const float sp = ReqCharWidth(' ') * pt * 1.06f;
    const float lim = width * 0.96f;
    float x = 0.0f;
    int lines = 1;
    const unsigned char* q = reinterpret_cast<const unsigned char*>(text ? text : "");
    while (*q) {
        while (*q == ' ') ++q;
        if (!*q) break;
        float ww = 0.0f;
        for (; *q && *q != ' '; ++q)
            if ((*q & 0xC0) != 0x80) ww += ReqCharWidth(*q) * pt * 1.06f;
        if (x > 0.0f && x + sp + ww > lim) { ++lines; x = ww; }
        else x += (x > 0.0f ? sp : 0.0f) + ww;
    }
    return lines;
}

// The equip checks shared by CUSTOMIZE and CHALLENGES.
struct EquipCheck {
    bool ok = false;
    bool locked = false;
    bool tier = false;
    int  conflictCat = -1;
};

[[nodiscard]] inline EquipCheck CheckEquip(const Profile& p, int fac, int sex,
                                           int cat, int k) noexcept
{
    EquipCheck out;
    const cz_item_t* it = Item(fac, sex, cat, k);
    if (!it) return out;
    if (!Unlocked(p, it)) { out.locked = true; return out; }
    if (it->tier > 1) { out.tier = true; return out; }
    if (cat != CZ_SEX && ConflictCat(fac, sex, p.it[fac][sex < CZ_NSEX ? sex : 0].data(), cat, k) >= 0)
        out.conflictCat = ConflictCat(fac, sex, p.it[fac][sex < CZ_NSEX ? sex : 0].data(), cat, k);
    out.ok = out.conflictCat < 0;
    return out;
}

// Focus/offset window over the shown rows (3 x 4 cards).
inline void KeepVisibleRows(int& foc, int& off, int n) noexcept
{
    if (foc >= n) foc = n ? n - 1 : 0;
    if (foc < 0) foc = 0;
    const int row = foc / kCols, top = off / kCols;
    if (row < top) off = row * kCols;
    else if (row >= top + kRows) off = (row - kRows + 1) * kCols;
}

inline void Defaults(Profile& p) noexcept
{
    p = Profile{};
    for (int f = 0; f < CZ_NFAC; ++f)
        for (int s = 0; s < CZ_NSEX; ++s)
            for (int c = 0; c < CZ_NCAT; ++c)
                p.it[f][s][c] = CZ_DEFAULT[f][s][c];
}

// Every index in range (out of range -> default); returns how many were fixed.
inline int Clamp(Profile& p) noexcept
{
    int bad = 0;
    for (int f = 0; f < CZ_NFAC; ++f) {
        if (p.sex[f] >= CZ_NSEX) { p.sex[f] = 0; ++bad; }
        for (int s = 0; s < CZ_NSEX; ++s)
            for (int c = 0; c < CZ_NCAT; ++c)
                if (c != CZ_SEX && p.it[f][s][c] >= Count(f, s, c)) {
                    p.it[f][s][c] = CZ_DEFAULT[f][s][c];
                    ++bad;
                }
    }
    return bad;
}

// Default is always unlocked; locked index -> default.
inline int ClampLocked(Profile& p) noexcept
{
    int bad = 0;
    for (int f = 0; f < CZ_NFAC; ++f)
        for (int s = 0; s < CZ_NSEX; ++s)
            for (int c = 0; c < CZ_NCAT; ++c) {
                const cz_list_t& L = CZ_LISTS[f][s][c];
                if (c != CZ_SEX && p.it[f][s][c] < L.n && !Unlocked(p, &L.items[p.it[f][s][c]])) {
                    p.it[f][s][c] = CZ_DEFAULT[f][s][c];
                    ++bad;
                }
            }
    return bad;
}

} // namespace net::ui::customize::core

// the wire and the selection rules (split out of this header)
#include "net/ui/customize/customize-wire.hpp"
#include "net/ui/customize/customize-select.hpp"
