// dodge-bar.cpp - the dodge cooldown bar's text fallback (ext mdg_bar_draw,
// the branch for a page without the t2rDodgeBar widget).
//
// A thin white line of overlapping '-' glyphs at y 580 of the 1280x720 HUD box,
// full width at the press and shortening symmetrically to the centre as the
// cooldown runs out; it fades in over 60 ms and out over the last 180 ms. The
// bar shows only once the last charge is used (melee-dodge's Cadence::barT0).

#include "engine/core/math.hpp"
#include "dodge-bar.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/render/draw.hpp"
#include "engine/script/entity/local-player.hpp"
#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "gameplay/melee/dodge/melee-qte.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "sid/sid.hpp"

#include <cmath>

namespace net::ui::dodge_bar {

    namespace {

        // The ext's text bar: 173 segments at 3 px pitch (each '-' glyph is
        // wider than the pitch, so they overlap into one solid line), the ends
        // tapered over 6 segments, the whole line centred at x 640.
        constexpr int   kSegN = 173;     // MDG_BAR_N
        constexpr float kPitch = 3.0f;   // MDG_BAR_PITCH
        constexpr float kTaper = 6.0f;   // MDG_BAR_TAPER
        constexpr float kY = 580.0f;     // MDG_BAR_Y
        constexpr float kFont = 16.0f;
        constexpr float kCentreX = 640.0f;

        bool Off() { return engine::flag::Present("t2r-no-dodge-bar.txt"); }

    } // namespace

    namespace {
        // One bar: a centred line of overlapping '-' glyphs, tapered ends, the
        // fractional end segment carrying the length.
        void DrawLine(float frac, float a)
        {
            const float x0 = kCentreX - (kSegN - 1) * kPitch * 0.5f;
            const float half = frac * (kSegN - 1) * 0.5f;
            for (int i = 0; i < kSegN; ++i) {
                const float dc = ::engine::math::Abs(static_cast<float>(i) - (kSegN - 1) * 0.5f);
                if (dc > half)
                    continue;
                float sa = 1.0f;
                const float edge = half - dc;
                if (edge < 1.0f)
                    sa = edge;                              // the fractional end segment
                if (dc > half - kTaper) {
                    const float tp = (half - dc) / kTaper;   // soft ends
                    if (tp < sa) sa = tp;
                }
                const uint8_t alpha = static_cast<uint8_t>(255.0f * a * sa);
                if (!alpha)
                    continue;
                const float x = x0 + static_cast<float>(i) * kPitch;
                // the ext draws a faint dark copy 1 px lower as a shadow
                DebugDrawCommon::DrawTextPrintV(x, kY + 1.0f, kFont,
                    _rgba(0, 0, 0, static_cast<uint8_t>(alpha / 3)), "-");
                DebugDrawCommon::DrawTextPrintV(x, kY, kFont, _rgba(255, 255, 255, alpha), "-");
            }
        }
    } // namespace

    void Draw()
    {
        // hidden: not in a match, dead / downed. (The ext also hides it under
        // the pause menu and the death fade; those owners' states are not
        // exposed here.)
        if (Off() || !net::match::liveness::Live() || net::match::downed::IsDown()
            || engine::local_player::Health() <= 0.0f)
            return;
        // a running QTE window takes the bar (ext mdg_bar_draw -> mqte_bar)
        float qf = 0.0f, qa = 0.0f;
        if (gameplay::melee_qte::BarState(&qf, &qa)) {
            if (qa > 0.0f)
                DrawLine(qf, qa);
            return;
        }
        const uint64_t now = engine::frame::Ms();
        const uint64_t t0 = gameplay::melee_dodge::CadenceState().barT0;
        float frac = 0.0f;
        const float a = gameplay::melee_dodge::BarState(
            now, t0, gameplay::melee_dodge::CooldownMs(), &frac);
        if (!(a > 0.0f))
            return;
        DrawLine(frac, a);
    }

    void Reset() {}

} // namespace net::ui::dodge_bar
