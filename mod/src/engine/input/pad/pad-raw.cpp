// The real device state the Update hook reads before injection, and the raw
// readers built on it (ext ObserveReal / g_raw*).

#include "engine/input/pad/pad-raw.hpp"

#include "engine/input/pad/pad.hpp"
#include "engine/input/pad/pad-apply.hpp"
#include "engine/input/pad/pad-commands.hpp"
#include "engine/input/pad/pad-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"

#include <windows.h>

#include <atomic>
#include <cstdint>

namespace engine::pad::raw {

    namespace {

        constexpr uint64_t kRawFrameWindow = 30;   // a fact this many frames old still counts

        std::atomic<float>    g_rawLx{ 0.0f };
        std::atomic<float>    g_rawLy{ 0.0f };
        std::atomic<uint64_t> g_rawStickFrame{ 0 };
        std::atomic<uint64_t> g_rawBtnMask{ 0 };
        std::atomic<uint64_t> g_rawBtnFrame{ 0 };

        std::atomic<int>      g_rawMelee{ 0 };
        std::atomic<uint32_t> g_meleePresses{ 0 };
        std::atomic<uint64_t> g_rawMeleeFrame{ 0 };
        std::atomic<uint64_t> g_rawMeleeMs{ 0 };

        std::atomic<uint64_t> g_dodgeMask{ 0 };
        std::atomic<int>      g_rawDodge{ 0 };
        std::atomic<uint64_t> g_rawDodgeFrame{ 0 };

    } // namespace

    // Read the engine's real device state BEFORE any injection. Kept separate from
    // Apply so an injected press can never masquerade as player activity.
    void Observe(void* jp, uint8_t* pad, uint64_t now)
    {
        if (!jp || jp != g_primaryJoypad.load(std::memory_order_relaxed)
            || !engine::ptr::Readable(pad, sizeof(Pad)))
            return;

        const Pad* pd = reinterpret_cast<const Pad*>(pad);
        const uint64_t bm = engine::ptr::Load<uint64_t>(&pd->buttons);
        g_rawLx.store(pd->stick[0], std::memory_order_relaxed);
        g_rawLy.store(pd->stick[1], std::memory_order_relaxed);
        g_rawStickFrame.store(engine::frame::Count(), std::memory_order_relaxed);
        g_rawBtnMask.store(bm, std::memory_order_relaxed);
        g_rawBtnFrame.store(engine::frame::Count(), std::memory_order_relaxed);

        if (CommandWatch* mw = commands::Melee()) {
            const uint64_t mm = mw->mask.load(std::memory_order_relaxed);
            const int on = mm && (bm & mm) != 0;
            if (on && !g_rawMelee.load(std::memory_order_relaxed)) {
                g_meleePresses.fetch_add(1, std::memory_order_relaxed);
                g_rawMeleeMs.store(now, std::memory_order_relaxed);
            }
            g_rawMelee.store(on, std::memory_order_relaxed);
            g_rawMeleeFrame.store(engine::frame::Count(), std::memory_order_relaxed);
        }

        const uint64_t dm = commands::DodgeMask();
        if (dm != g_dodgeMask.load(std::memory_order_relaxed)) {
            g_dodgeMask.store(dm, std::memory_order_relaxed);
            static int logged = 0;
            if (logged++ < 12)
                TO1_LOG("[padinj] dodge input bits %016llx (all keyboard/pad entries)\n",
                    static_cast<unsigned long long>(dm));
        }
        if (dm) {
            g_rawDodge.store((bm & dm) != 0, std::memory_order_relaxed);
            g_rawDodgeFrame.store(engine::frame::Count(), std::memory_order_relaxed);
        }
    }

    bool LeftStick(float& x, float& y)
    {
        if (!apply::Installed())
            return false;
        const uint64_t seen = g_rawStickFrame.load(std::memory_order_relaxed);
        if (!seen || engine::frame::Count() - seen > kRawFrameWindow)
            return false;
        x = g_rawLx.load(std::memory_order_relaxed);
        y = g_rawLy.load(std::memory_order_relaxed);
        return true;
    }

    bool Held(const char* name)
    {
        CommandWatch* w = Watch(name);
        if (!w || !apply::Installed())
            return false;
        const uint64_t mask = w->mask.load(std::memory_order_relaxed);
        const uint64_t seen = g_rawBtnFrame.load(std::memory_order_relaxed);
        return mask && seen && engine::frame::Count() - seen <= kRawFrameWindow &&
               (g_rawBtnMask.load(std::memory_order_relaxed) & mask) != 0;
    }

    bool MeleeHeld()
    {
        const uint64_t seen = g_rawMeleeFrame.load(std::memory_order_relaxed);
        return apply::Installed()
            && g_rawMelee.load(std::memory_order_relaxed)
            && seen && engine::frame::Count() - seen <= kRawFrameWindow;
    }

    uint32_t MeleePresses()
    {
        return g_meleePresses.load(std::memory_order_relaxed);
    }

    bool DodgeHeld()
    {
        static int old = -1;
        static uint64_t checked = 0;
        const uint64_t now = ::engine::frame::Ms();
        if (old < 0 || now - checked > 2000) {
            checked = now;
            const int v = !engine::flag::Absent("t2r-dodge-pad-ps53-old.txt") ? 1 : 0;
            if (v != old) {
                old = v;
                TO1_LOG("[padinj] raw dodge input %s\n",
                    v ? "off (t2r-dodge-pad-ps53-old.txt): engine commands only"
                      : "on: every evade / dodge / evade-start input bit");
            }
        }
        const uint64_t seen = g_rawDodgeFrame.load(std::memory_order_relaxed);
        return !old && apply::Installed()
            && g_rawDodge.load(std::memory_order_relaxed) && seen
            && engine::frame::Count() - seen <= kRawFrameWindow;
    }

} // namespace engine::pad::raw
