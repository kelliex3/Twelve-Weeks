#pragma once
#include <cstdint>
// Native `highlight_hook`: hook character-highlight (FUN_18000bd50) and apply
// helpcall glow / teammate outline. `engine::highlight`.
namespace engine::highlight {

    // t2r-lev-tint.txt default: the colour overlay strength on the Lev-style outline.
    inline constexpr float kLevTintDefault = 0.35f;

    void Install();
    void Reset();
    bool Installed();
    // `t2r-always-outline`, `t2r-no-mark-style`, `t2r-no-tags`.
    bool AlwaysOutline();
    bool NoMarkStyle();
    // The Lev-style outline's colour overlay strength: t2r-lev-tint.txt (0..1,
    // default kLevTintDefault, 0 = no overlay). Re-read at most every 2 s.
    float LevTintAlpha();
}
