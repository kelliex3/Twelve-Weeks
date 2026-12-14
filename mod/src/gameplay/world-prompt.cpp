// world_prompt.c - native in-world prompt over an object (Revive / Execute /
// Shiv / Dodge / Interact ...). Spawns the engine's interactable widget over
// the target's head joint and sets its text / hold progress, falling back to a
// plain text message when the widget cannot come up. Log prefix "world prompt:".
// Opt-out t2r-no-world-prompt.txt next to the exe (re-read every 2 s).
#include "gameplay/world-prompt.hpp"

#include <cstring>

#include "log.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "engine/script/ui/widget.hpp"
#include "sid/sid.hpp"

namespace gameplay::world_prompt {

    static uint64_t ClockMs()
    {
        const double m = engine::frame::NowMs();
        return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
    }

    // world_prompt_render_inner: spawns hud-interactable/world-space-button on
    // the target's puppet head joint and sets its textAction label + hold-ring
    // progress through the native widget owner.
    static void WorldPromptRenderInner(uint64_t h, const char* label, float hold)
    {
        if (!h || !label) return;

        const uint64_t inst = engine::widget::AttachWidgetOnHead(
            h, "hud-interactable/world-space-button", kHeadOffsetY, -1,
            SID("*dodge-reminder-right-attach-params*"));
        if (!inst || inst == ~0ULL) return;

        const uint64_t ta = engine::widget::AttachChild(inst, "textAction");
        if (ta && ta != ~0ULL) engine::widget::SetText(ta, label);

        // hold ring: buttonHold child + progress bar
        if (hold >= 0.0f) {
            const uint64_t bh = engine::widget::AttachChild(inst, "buttonHold");
            if (bh && bh != ~0ULL) {
                engine::widget::Visible(bh, true);
                const uint64_t pc = engine::widget::AttachChild(bh, "percent");
                if (pc && pc != ~0ULL) {
                    // the progress bar's four arguments (the ext passed them as
                    // one argv buffer: dc_call(fn, 4, pb))
                    const struct ProgressBar {
                        StringId64 widget;
                        float      percent;
                        float      z;
                        uint32_t   flags;
                    } bar{ pc, hold, 0.0f, 12 };
                    GUI2::SET_PROGRESS_BAR_PERCENT(bar.widget, bar.percent, bar.z, bar.flags);
                }
            }
        }

        TO1_LOG("world prompt: '%s'%s over %llx -> widget %llx", label,
                hold >= 0.0f ? " (hold)" : "",
                (unsigned long long)h, (unsigned long long)inst);
    }

    // world_prompt: records the request; render runs from Tick each frame.
    static struct {
        bool   active = false;
        uint64_t h = 0;
        char   label[64] = {};
        float  hold = -1.0f;   // < 0 = single press, 0..1 = hold progress
        uint64_t frame = 0;
    } g_wpr;

    bool On() noexcept { return !engine::flag::Present("t2r-no-world-prompt.txt"); }

    int Prompt(uint64_t h, const char* label, float hold) noexcept
    {
        if (!On() || !h || !label) return 0;

        const uint64_t now = ClockMs();
        const uint64_t frame = engine::frame::Count();

        g_wpr.active = true;
        g_wpr.h = h;
        std::strncpy(g_wpr.label, label, sizeof g_wpr.label - 1);
        g_wpr.label[sizeof g_wpr.label - 1] = 0;
        g_wpr.hold = hold;
        g_wpr.frame = frame;

        // render immediately this frame
        WorldPromptRenderInner(h, label, hold);
        return 1;
    }

    void Grey(uint64_t h, const char* label, int icon) noexcept
    {
        GreyP(h, label, icon, 0.0f);
    }

    void GreyP(uint64_t h, const char* label, int icon, float prog) noexcept
    {
        if (!On() || !h || !label) return;

        const uint64_t now = ClockMs();
        const uint64_t frame = engine::frame::Count();

        g_wpr.active = true;
        g_wpr.h = h;
        std::strncpy(g_wpr.label, label, sizeof g_wpr.label - 1);
        g_wpr.label[sizeof g_wpr.label - 1] = 0;
        g_wpr.hold = prog >= 0.0f ? prog : 0.0f;
        g_wpr.frame = frame;

        // render immediately this frame
        WorldPromptRenderInner(h, label, g_wpr.hold);
        TO1_LOG("world prompt: grey '%s' icon=%d prog=%.2f over %llx",
                g_wpr.label, icon, g_wpr.hold,
                (unsigned long long)h);
    }

    void Withdraw(uint64_t h) noexcept
    {
        if (!h) return;
        g_wpr.active = false;
        g_wpr.h = 0;
        g_wpr.label[0] = 0;
        g_wpr.hold = -1.0f;
        g_wpr.frame = 0;
    }

    void Tick() noexcept
    {
        if (!On()) {
            g_wpr.active = false;
            return;
        }
        if (!g_wpr.active) return;

        const uint64_t frame = engine::frame::Count();
        // expire prompts older than ~2 s
        if (frame - g_wpr.frame > 120) {
            g_wpr.active = false;
            g_wpr.h = 0;
            g_wpr.label[0] = 0;
            g_wpr.hold = -1.0f;
            g_wpr.frame = 0;
        } else {
            // re-render held prompts each frame
            WorldPromptRenderInner(g_wpr.h, g_wpr.label, g_wpr.hold);
        }
    }

    void Reset() noexcept
    {
        g_wpr.active = false;
        g_wpr.h = 0;
        g_wpr.label[0] = 0;
        g_wpr.hold = -1.0f;
        g_wpr.frame = 0;
    }

} // namespace gameplay::world_prompt
