#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

// Pure core of tools/ext/customize_challenges.c (build 191). The native owner
// owns the page push/pop, widget writes, sfx, file save and network change;
// this header owns the grid, focus and the first-visit tip state so it can be
// compiled on its own in mod/tests/challenges_core_test.cpp. It consumes the
// shared build-191 item tables in customize-items.hpp / customize-core.hpp.

#include "customize-core.hpp"
#include "engine/core/math.hpp"

namespace net::ui::customize::challenges::core {

    // Reuse the build-191 profile / item tables without repeating their names.
    using namespace net::ui::customize::core;

    // Screen grid (6 x 3). The parent customize core has its own kCols/kRows
    // (3 x 4 cards); distinct names keep call sites unambiguous.
    constexpr int   kScreenCols = 6;
    constexpr int   kScreenRows = 3;
    constexpr int   kMaxItems  = 48;
    constexpr float kX0        = 148.0f;
    constexpr float kTileW     = 300.0f;
    constexpr float kTileH     = 275.0f;
    constexpr float kGap       = 24.0f;
    constexpr float kX1        = kX0 + kScreenCols * kTileW + (kScreenCols - 1) * kGap;
    constexpr float kRowY0     = 440.0f;
    constexpr float kRowPitch  = 440.0f;
    constexpr float kTileDY    = 46.0f;
    constexpr float kBarDY     = kTileH + 16.0f;
    constexpr float kSbX       = kX1 + 60.0f;
    constexpr float kDX0       = 2300.0f;
    constexpr float kDX1       = 3700.0f;
    constexpr float kDetailArtY = 400.0f;
    constexpr float kDetailArtH = 715.0f;
    constexpr float kDetailTitleY = kDetailArtY + kDetailArtH + 70.0f;
    constexpr float kTipX1     = 2870.0f;
    constexpr float kTipContY  = 1816.0f;
    constexpr uint64_t kEnterFadeMs = 220;
    constexpr uint64_t kEquipGateMs = 300;
    constexpr uint64_t kDenySoundMs = 300;   // ext ui_deny(): one menu-error sound per 300 ms
    constexpr uint64_t kBackFrames  = 6;

    // The generator puts P / I / L / Bg / N under the tile group, while the bar
    // (BT / BF) stays a sibling in `rows`. Hierarchical widget lookup makes that
    // distinction observable, so keep it in the pure core for tests.
    inline bool TileChildPath(char* dst, std::size_t cap, int r, int c,
                              const char* suffix) noexcept
    {
        if (!dst || !cap || !suffix) return false;
        const int n = std::snprintf(dst, cap, "anim-group.rows.t%d_%d.t%d_%d%s",
                                    r, c, r, c, suffix);
        return n > 0 && static_cast<std::size_t>(n) < cap;
    }

    // The notice is shown on every refusal; only the sound is de-duplicated.
    struct DenyFeedback {
        uint64_t lastSoundMs = 0;

        [[nodiscard]] bool AllowSound(uint64_t now) noexcept
        {
            if (lastSoundMs != 0 && now >= lastSoundMs
                && now - lastSoundMs < kDenySoundMs)
                return false;
            lastSoundMs = now;
            return true;
        }
    };

    using Profile = core::Profile;

    inline int Sex(const Profile& p, int fac)
    {
        return fac >= 0 && fac < CZ_NFAC && p.sex[fac] < CZ_NSEX ? p.sex[fac] : 0;
    }

    // PlainKind() comes from the parent customize core (the same CZK_* set).
    inline bool StoryMaskOff(const cz_item_t* it, bool storyMasksShown)
    {
        // The ext's cz_story_mask(it) is the picture slug check in
        // customize-core.hpp ("-grp-t2r-gm-"), not a label / hid heuristic.
        return StoryMask(it) && !storyMasksShown;
    }

    // nr_prompts() draws declaration order right-to-left but nr_prompt_hover()
    // returns the declaration index: SWITCH=0, EQUIP=1, BACK=2 (build 191).
    enum { kPromptSwitch = 0, kPromptEquip = 1, kPromptBack = 2 };

    // One category row: its category, visible item count and the list indexes
    // in draw order. Typed so the 2-D table cannot be indexed the wrong way.
    struct GridRow {
        int cat = -1;
        int n = 0;
        std::array<int, kMaxItems> items{};
    };

    struct Grid {
        int fac = 0;
        int nrow = 0;
        std::array<GridRow, kWearCats> rows{};

        [[nodiscard]] GridRow& operator[](int r) noexcept { return rows[r]; }
        [[nodiscard]] const GridRow& operator[](int r) const noexcept { return rows[r]; }
    };

    // Rows of a faction + sex: every category before SEX with at least one
    // real challenge item (OG / KELLIE / ACH are plain lines, not challenges).
    inline int RowsOf(int fac, int sex, const Profile& p, bool storyMasksShown,
                      Grid& out)
    {
        out.fac = fac;
        out.nrow = 0;
        for (int c = 0; c < kWearCats; ++c) {
            int n = 0;
            for (int k = 0; k < Count(fac, sex, c) && n < kMaxItems; ++k) {
                const cz_item_t* it = Item(fac, sex, c, k);
                if (it && it->uk && it->uk < CZ_NCHAL
                    && !PlainKind(CZ_CHAL[it->uk].kind)
                    && !StoryMaskOff(it, storyMasksShown))
                    out.rows[out.nrow].items[n++] = k;
            }
            if (n) {
                out.rows[out.nrow].cat = c;
                out.rows[out.nrow].n = n;
                ++out.nrow;
            }
        }
        (void)p;
        return out.nrow;
    }

    inline void Count(const Profile& p, int fac, bool both, bool storyMasksShown,
                      int& done, int& total)
    {
        done = total = 0;
        for (int s = 0; s < CZ_NSEX; ++s) {
            if (!both && s != Sex(p, fac)) continue;
            Grid g;
            const int nr = RowsOf(fac, s, p, storyMasksShown, g);
            for (int r = 0; r < nr; ++r)
                for (int i = 0; i < g[r].n; ++i) {
                    ++total;
                    if (Unlocked(p, Item(fac, s, g[r].cat, g[r].items[i])))
                        ++done;
                }
        }
    }

    // The page's focus / navigation state (CZC in customize_challenges.c).
    // The page's draw cache key. Named bitfields replace the hand-shifted
    // integer; itemMix carries the item-table hash that does not fit.
    struct FocusKey {
        uint64_t fac      : 2;
        uint64_t fr       : 4;
        uint64_t fc       : 8;
        uint64_t row0     : 4;
        uint64_t hvTab    : 2;
        uint64_t hvPb     : 3;
        uint64_t pad      : 1;
        uint64_t hvQ      : 1;
        uint64_t hvE      : 1;
        uint64_t progress : 7;
        uint64_t off      : 24;   // XOR of each row's visible offset
        uint64_t reserved : 7;
        uint64_t itemMix  = 0;
        bool operator==(const FocusKey&) const = default;
    };

    struct State {
        bool     up = false, quiet = false, closing = false;
        uint64_t enterMs = 0, backFrame = 0;
        FocusKey key{};
        bool     keyValid = false;
        int      fac = 0;
        Grid     grid;
        int      fr = 0, fc = 0, row0 = 0, want = 0;
        std::array<int, kWearCats> off{};
        int      hvR = -1, hvC = -1, hvTab = -1, hvQ = 0, hvE = 0, hvPb = -1;
    };

    inline void KeepVisible(State& s);

    inline void Enter(State& s, const Profile& p, int fac, bool storyMasksShown,
                      int openCat, uint64_t now)
    {
        s = State{};
        s.up = true;
        s.enterMs = now;
        s.fac = fac >= 0 && fac < CZ_NFAC ? fac : 0;
        RowsOf(s.fac, Sex(p, s.fac), p, storyMasksShown, s.grid);
        for (int r = 0; r < s.grid.nrow; ++r)
            if (s.grid[r].cat == openCat) s.fr = r;
        KeepVisible(s);
    }

    inline bool RowOk(const State& s, int r) { return r >= 0 && r < s.grid.nrow; }

    inline void KeepVisible(State& s)
    {
        if (!s.grid.nrow) { s.fr = s.fc = s.row0 = 0; return; }
        s.fr = std::clamp(s.fr, 0, s.grid.nrow - 1);
        s.fc = std::clamp(s.fc, 0, s.grid[s.fr].n - 1);
        s.row0 = std::clamp(std::min(s.fr, s.row0), 0, s.grid.nrow - kScreenRows);
        if (s.fr < s.row0) s.row0 = s.fr;
        if (s.fr >= s.row0 + kScreenRows) s.row0 = s.fr - kScreenRows + 1;
        int& o = s.off[s.fr];
        if (s.fc < o) o = s.fc;
        if (s.fc >= o + kScreenCols) o = s.fc - kScreenCols + 1;
    }

    // Up / down: the next row, the same screen column (or its last item).
    inline void MoveRow(State& s, int d)
    {
        const int r = s.fr + d;
        if (!RowOk(s, r)) return;
        s.fr = r;
        s.fc = std::min(s.off[r] + s.want, s.grid[r].n - 1);
    }

    // Q / E / bumpers: wrap around the two factions and rebuild the grid.
    inline bool SetFac(State& s, const Profile& p, int f, bool storyMasksShown)
    {
        f = (f % CZ_NFAC + CZ_NFAC) % CZ_NFAC;
        if (f == s.fac) return false;
        s.fac = f;
        RowsOf(f, Sex(p, f), p, storyMasksShown, s.grid);
        s.fr = s.fc = s.row0 = s.want = 0;
        s.off.fill(0);
        KeepVisible(s);
        return true;
    }

    struct EquipResult {
        bool     changed = false;
        bool     denied = false;
        const char* denyText = nullptr;
        int      cat = -1, item = -1;
    };

    // Validate a challenge item before the owner writes the profile and saves.
    inline EquipResult CanEquip(const State& s, const Profile& p, int fac,
                                int cat, int item)
    {
        EquipResult r;
        if (!RowOk(s, s.fr)) return r;
        const cz_item_t* it = Item(fac, Sex(p, fac), cat, item);
        if (!it || !Unlocked(p, it)) { r.denied = true; return r; }
        if (it->tier > 1) { r.denied = true; r.denyText = "NOT IN MULTIPLAYER YET"; return r; }
        if (p.it[fac][Sex(p, fac)][cat] == item) return r;
        r.changed = true;
        r.cat = cat;
        r.item = item;
        return r;
    }

    inline void TileXY(int r, int c, float& x, float& y)
    {
        x = kX0 + c * (kTileW + kGap);
        y = kRowY0 + r * kRowPitch + kTileDY;
    }

    inline void ScanHover(State& s, float cx, float cy, bool padMode, bool cursorValid)
    {
        s.hvR = s.hvC = s.hvTab = s.hvPb = -1;
        s.hvQ = s.hvE = 0;
        if (padMode || !cursorValid) return;
        for (int r = 0; r < kScreenRows; ++r) {
            const int ri = s.row0 + r;
            if (!RowOk(s, ri)) break;
            for (int c = 0; c < kScreenCols; ++c) {
                float x, y;
                TileXY(r, c, x, y);
                if (cx >= x && cx < x + kTileW && cy >= y && cy < y + kTileH
                    && s.off[ri] + c < s.grid[ri].n) {
                    s.hvR = ri;
                    s.hvC = s.off[ri] + c;
                }
            }
        }
    }

    inline bool ClickHit(const State& s)
    {
        if (!s.up || s.quiet) return false;
        return s.hvR >= 0 || s.hvTab >= 0 || s.hvQ || s.hvE || s.hvPb >= 0;
    }

    inline void ScrollRows(State& s, int notches)
    {
        if (!notches || s.grid.nrow <= kScreenRows) return;
        const int max = s.grid.nrow - kScreenRows;
        s.row0 = std::max(0, std::min(max, s.row0 - notches));
        if (s.fr < s.row0) MoveRow(s, s.row0 - s.fr);
        if (s.fr >= s.row0 + kScreenRows) MoveRow(s, s.row0 + kScreenRows - 1 - s.fr);
        KeepVisible(s);
    }

    inline void ScrollCols(State& s, int row, int notches)
    {
        if (!notches || !RowOk(s, row)) return;
        int& o = s.off[row];
        const int max = std::max(0, s.grid[row].n - kScreenCols);
        o = std::max(0, std::min(max, o - notches));
    }

    // The fade-in quantises to 24 steps of the anim-group's alpha.
    inline int FadeStep(const State& s, uint64_t now)
    {
        if (now < s.enterMs) return 0;
        const float f = ::engine::math::Clamp(
            static_cast<float>(now - s.enterMs) / static_cast<float>(kEnterFadeMs),
            0.0f, 1.0f);
        return static_cast<int>(f * 24.0f + 0.5f);
    }

    // ---- first-visit tip on the CUSTOMIZE page --------------------------------

    struct Tip {
        bool     up = false;
        uint64_t at = 0;
    };

    inline bool TipWanted(const Profile& p)
    {
        return (p.flags & kFlagChTip) == 0;
    }

    inline void TipShow(Tip& t, uint64_t now) { t.up = true; t.at = now; }
    inline void TipDone(Tip& t, Profile& p)
    {
        t.up = false;
        p.flags |= kFlagChTip;
    }

} // namespace net::ui::customize::challenges::core
