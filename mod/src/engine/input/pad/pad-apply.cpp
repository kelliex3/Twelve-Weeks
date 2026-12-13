// Injection half of the virtual pad (ext padinj_slot / Apply): queued button
// presses, held sticks and the melee block written into the engine Pad.

#include "engine/input/pad/pad-apply.hpp"

#include "engine/input/pad/pad.hpp"
#include "engine/input/pad/pad-commands.hpp"

#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"

#include <windows.h>

#include <atomic>
#include <cstdint>
#include <utility>

namespace engine::pad::apply {

    namespace {

        constexpr int      kMaxSlots     = 8;
        constexpr uint64_t kMinPressMs   = 20;
        constexpr uint64_t kPressGraceMs = 600;
        // The engine never sets bit 63 in an injectable mask (kMaskNotInjectable),
        // so it is a safe "claimed but not armed yet" sentinel for a slot.
        constexpr uint64_t kSlotClaimed = kMaskNotInjectable;

        // Pending injections from ext padinj_slot.
        struct InjectSlot {
            std::atomic<uint64_t> until{ 0 };
            std::atomic<uint64_t> hardUntil{ 0 };
            std::atomic<uint64_t> mask{ 0 };
            std::atomic<int>      phase{ 0 };
            std::atomic<uint32_t> applied{ 0 };
            int                   watch = -1;
            bool                  blockable = false;
        };

        InjectSlot            g_slots[kMaxSlots];
        std::atomic<uint64_t> g_activityUntil{ 0 };

        std::atomic<float>    g_stick[4]{};
        std::atomic<int>      g_stickSwap{ 0 };
        std::atomic<uint64_t> g_stickUntil{ 0 };

        std::atomic<uint64_t> g_blockMask{ 0 };
        std::atomic<uint64_t> g_blockUntil{ 0 };
        std::atomic<int>      g_rawBlock{ 0 };

        std::atomic<uint32_t> g_updatePrimary{ 0 };
        std::atomic<uint32_t> g_buttonApplied{ 0 };
        std::atomic<uint32_t> g_stickApplied{ 0 };
        std::atomic<uint32_t> g_blockApplied{ 0 };

        void OpenWindow(uint64_t until)
        {
            if (until > g_activityUntil.load(std::memory_order_relaxed))
                g_activityUntil.store(until, std::memory_order_relaxed);
        }

    } // namespace

    void Apply(void* jp, uint8_t* pad, uint64_t now, bool primary)
    {
        if (!jp || !primary || !engine::ptr::Readable(pad, kPadSize))
            return;
        g_updatePrimary.fetch_add(1, std::memory_order_relaxed);

        uint64_t* btn = reinterpret_cast<uint64_t*>(pad + kBtnOffset);
        const uint64_t block = g_blockMask.load(std::memory_order_relaxed);
        const uint64_t blockUntil = g_blockUntil.load(std::memory_order_relaxed);
        if (block && now < blockUntil) {
            g_rawBlock.store((*btn & block) != 0, std::memory_order_relaxed);
            if (g_rawBlock.load(std::memory_order_relaxed)) {
                *btn &= ~block;
                g_blockApplied.fetch_add(1, std::memory_order_relaxed);
            }
        } else {
            g_rawBlock.store(0, std::memory_order_relaxed);
        }

        for (InjectSlot& s : g_slots) {
            uint64_t mask = s.mask.load(std::memory_order_relaxed);
            if (!mask || (mask & kSlotClaimed))
                continue;   // free, or claimed by Press but not armed yet
            const uint64_t until = s.until.load(std::memory_order_relaxed);
            const uint64_t hard = s.hardUntil.load(std::memory_order_relaxed);
            if ((now >= until && s.applied.load(std::memory_order_relaxed) >= 2) ||
                now >= hard) {
                s.mask.store(0, std::memory_order_relaxed);
                continue;
            }

            int phase = s.phase.load(std::memory_order_relaxed);
            if (phase == 0) {
                phase = (*btn & mask) ? 1 : 2;
                s.phase.store(phase, std::memory_order_relaxed);
                if (phase == 1) {
                    *btn &= ~mask;   // force a fresh edge if the button was held
                    s.applied.fetch_add(1, std::memory_order_relaxed);
                    continue;
                }
            } else if (phase == 1) {
                s.phase.store(2, std::memory_order_relaxed);
            }
            *btn |= mask;
            s.applied.fetch_add(1, std::memory_order_relaxed);
            g_buttonApplied.fetch_add(1, std::memory_order_relaxed);
            if (s.blockable && block && now < blockUntil && (mask & block)) {
                g_rawBlock.store(1, std::memory_order_relaxed);
                *btn &= ~(mask & block);
                g_blockApplied.fetch_add(1, std::memory_order_relaxed);
            }
        }

        if (now < g_stickUntil.load(std::memory_order_relaxed)) {
            float* f = reinterpret_cast<float*>(pad);
            float lx = g_stick[0].load(std::memory_order_relaxed);
            float ly = g_stick[1].load(std::memory_order_relaxed);
            float rx = g_stick[2].load(std::memory_order_relaxed);
            float ry = g_stick[3].load(std::memory_order_relaxed);
            if (g_stickSwap.load(std::memory_order_relaxed)) {
                std::swap(lx, rx);
                std::swap(ly, ry);
            }
            f[0] = f[4] = lx;
            f[1] = f[5] = ly;
            f[2] = f[6] = rx;
            f[3] = f[7] = ry;
            g_stickApplied.fetch_add(1, std::memory_order_relaxed);
        }
    }

    bool QueuePress(const char* name, int ms, bool blockable)
    {
        if (!Installed())
            return false;
        CommandWatch* w = Watch(name);
        if (!w)
            return false;
        if (!w->mask.load(std::memory_order_relaxed) || !HavePrimaryJoypad()) {
            ProbeRead(name);
            if (!w->mask.load(std::memory_order_relaxed))
                return false;
        }

        const uint64_t now = ::engine::frame::Ms();
        const uint64_t until = now + static_cast<uint64_t>(ms < 20 ? kMinPressMs : ms);
        const uint64_t hard = until + kPressGraceMs;
        for (InjectSlot& s : g_slots) {
            // Claim a free slot, but arm `mask` LAST (after every other field is set),
            // exactly like the ext: the Apply hook runs on the game thread and must
            // never see a non-zero mask paired with stale timing fields.
            uint64_t expected = 0;
            if (!s.mask.compare_exchange_strong(expected, kSlotClaimed))
                continue;
            s.phase.store(0, std::memory_order_relaxed);
            s.applied.store(0, std::memory_order_relaxed);
            s.watch = commands::IndexOf(w);
            s.blockable = blockable;
            s.until.store(until, std::memory_order_relaxed);
            s.hardUntil.store(hard, std::memory_order_relaxed);
            w->readsTrue.store(0, std::memory_order_relaxed);
            w->readsAll.store(0, std::memory_order_relaxed);
            OpenWindow(hard);
            s.mask.store(w->mask.load(std::memory_order_relaxed),
                         std::memory_order_release);   // armed last
            return true;
        }
        return false;
    }

    void Stick(float lx, float ly, float rx, float ry, int ms, bool swap)
    {
        if (!Installed())
            return;
        g_stick[0].store(lx, std::memory_order_relaxed);
        g_stick[1].store(ly, std::memory_order_relaxed);
        g_stick[2].store(rx, std::memory_order_relaxed);
        g_stick[3].store(ry, std::memory_order_relaxed);
        g_stickSwap.store(swap ? 1 : 0, std::memory_order_relaxed);
        const uint64_t until = ::engine::frame::Ms()
            + static_cast<uint64_t>(ms < 20 ? kMinPressMs : ms);
        g_stickUntil.store(until, std::memory_order_relaxed);
        OpenWindow(until);
    }

    void StickOff()
    {
        g_stickUntil.store(0, std::memory_order_relaxed);
    }

    bool SetBlock(const char* name, uint64_t untilMs)
    {
        if (!Installed())
            return false;
        if (!untilMs) {
            g_blockUntil.store(0, std::memory_order_relaxed);
            g_rawBlock.store(0, std::memory_order_relaxed);
            return true;
        }
        CommandWatch* w = Watch(name);
        if (!w || !w->mask.load(std::memory_order_relaxed) || !HavePrimaryJoypad())
            return false;
        g_blockMask.store(w->mask.load(std::memory_order_relaxed), std::memory_order_relaxed);
        g_blockUntil.store(untilMs, std::memory_order_relaxed);
        OpenWindow(untilMs);
        return true;
    }

    uint64_t ActivityUntil() { return g_activityUntil.load(std::memory_order_relaxed); }
    void     ClearActivity() { g_activityUntil.store(0, std::memory_order_relaxed); }

    bool StickFrame(float& lx, float& ly, float& rx, float& ry, bool& swap, uint64_t nowMs)
    {
        if (nowMs >= g_stickUntil.load(std::memory_order_relaxed))
            return false;
        lx = g_stick[0].load(std::memory_order_relaxed);
        ly = g_stick[1].load(std::memory_order_relaxed);
        rx = g_stick[2].load(std::memory_order_relaxed);
        ry = g_stick[3].load(std::memory_order_relaxed);
        swap = g_stickSwap.load(std::memory_order_relaxed) != 0;
        return true;
    }

    bool BlockArmed(uint64_t nowMs, uint64_t mask)
    {
        const uint64_t until = g_blockUntil.load(std::memory_order_relaxed);
        return mask && until && nowMs < until
            && (g_blockMask.load(std::memory_order_relaxed) & mask) != 0;
    }

    bool BotMeleeInjected(uint64_t mask)
    {
        if (!mask)
            return false;
        for (const InjectSlot& s : g_slots)
            if ((s.mask.load(std::memory_order_relaxed) & mask) && s.blockable)
                return true;
        return false;
    }

    uint64_t BlockUntil() { return g_blockUntil.load(std::memory_order_relaxed); }
    uint64_t BlockMask() { return g_blockMask.load(std::memory_order_relaxed); }
    bool     RawBlocked() { return g_rawBlock.load(std::memory_order_relaxed) != 0; }

    uint32_t UpdatePrimary() { return g_updatePrimary.load(std::memory_order_relaxed); }
    uint32_t Applied() { return g_buttonApplied.load(std::memory_order_relaxed); }
    uint32_t StickApplied() { return g_stickApplied.load(std::memory_order_relaxed); }

} // namespace engine::pad::apply
