#pragma once

// The dodge cooldown bar's text fallback (ext mdg_bar_draw without the
// t2rDodgeBar widget): a thin line of '-' glyphs that shortens to the centre
// over the cooldown and fades in / out. The widget itself is generated HUD data
// that is not in this checkout, so this is the drawn form.
// t2r-no-dodge-bar.txt = off.
namespace net::ui::dodge_bar {

    void Draw();
    void Reset();

} // namespace net::ui::dodge_bar
