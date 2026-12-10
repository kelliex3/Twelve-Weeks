// The real-input tracker of the virtual pad: padact sources + Steam Input
// answer flips, with the counters the AFK watchdog and diagnostics read.

#include "engine/input/pad/pad-activity.hpp"

#include "log.hpp"

#include <atomic>
#include <cstdint>

namespace engine::pad::track {

    namespace {

        activity::Sources     g_padact;
        std::atomic<uint64_t> g_actMs{ 0 };        // last real pad activity OR Steam Input flip
        std::atomic<int>      g_actSlot{ -1 };
        std::atomic<uint32_t> g_actCount{ 0 };
        std::atomic<uint32_t> g_sourcesSeen{ 0 };
        std::atomic<uint32_t> g_siReads{ 0 };
        std::atomic<uint32_t> g_siFlips{ 0 };
        std::atomic<void*>    g_firstSiJoypad{ nullptr };
        std::atomic<int>      g_siLog{ 0 };
        std::atomic<void*>    g_firstActJoypad{ nullptr };
        std::atomic<void*>    g_firstActPad{ nullptr };
        std::atomic<int>      g_actLog{ 0 };

    } // namespace

    void NotePad(void* joypad, const void* pad, uint64_t buttons,
                 const float stick[4], uint64_t nowMs)
    {
        if (activity::Note(g_padact, joypad, pad, buttons, stick, nowMs)) {
            g_actMs.store(nowMs, std::memory_order_relaxed);
            g_actSlot.store(g_padact.activitySlot, std::memory_order_relaxed);
            g_actCount.store(g_padact.activityCount, std::memory_order_relaxed);
            if (!g_actLog.load(std::memory_order_relaxed)) {
                void* expected = nullptr;
                if (g_firstActJoypad.compare_exchange_strong(expected, joypad,
                        std::memory_order_relaxed)) {
                    g_firstActPad.store(const_cast<void*>(pad), std::memory_order_relaxed);
                    g_actLog.store(1, std::memory_order_relaxed);
                }
            }
        }
        uint32_t seen = 0;
        for (const activity::Source& s : g_padact.slots)
            if (s.seen)
                ++seen;
        g_sourcesSeen.store(seen, std::memory_order_relaxed);
    }

    void NoteSteamRead(void* joypad, activity::AnswerSlot (*slots)[2],
                       int answer, uint64_t nowMs)
    {
        g_siReads.fetch_add(1, std::memory_order_relaxed);
        if (joypad && !g_firstSiJoypad.load(std::memory_order_relaxed)) {
            void* expected = nullptr;
            if (g_firstSiJoypad.compare_exchange_strong(expected, joypad,
                    std::memory_order_relaxed))
                g_siLog.store(1, std::memory_order_relaxed);
        }
        if (slots && activity::Answer(*slots, joypad, answer)) {
            g_siFlips.fetch_add(1, std::memory_order_relaxed);
            g_actMs.store(nowMs, std::memory_order_relaxed);
        }
    }

    uint64_t LastMs()
    {
        return g_actMs.load(std::memory_order_relaxed);
    }

    PadActivity Snapshot()
    {
        PadActivity out;
        out.lastMs = g_actMs.load(std::memory_order_relaxed);
        out.sourceSlot = g_actSlot.load(std::memory_order_relaxed);
        out.activityCount = g_actCount.load(std::memory_order_relaxed);
        out.sourcesSeen = g_sourcesSeen.load(std::memory_order_relaxed);
        out.steamReads = g_siReads.load(std::memory_order_relaxed);
        out.steamFlips = g_siFlips.load(std::memory_order_relaxed);
        out.steamJoypad = g_firstSiJoypad.load(std::memory_order_relaxed);
        return out;
    }

    void LogOnce(void* learnedJoypad, uint32_t steamRva)
    {
        if (g_siLog.exchange(0, std::memory_order_relaxed) == 1) {
            TO1_LOG("[padinj] commands are read on the Steam Input path (exe+0x%X, joypad %p) - the command reader learns nothing there; changed answers count as AFK input\n",
                steamRva, g_firstSiJoypad.load(std::memory_order_relaxed));
        }
        if (g_actLog.exchange(0, std::memory_order_relaxed) == 1) {
            void* jp = g_firstActJoypad.load(std::memory_order_relaxed);
            TO1_LOG("[padinj] first pad activity in Joypad::Update - joypad %p%s, pad %p (padact slot %d)\n",
                jp, jp == learnedJoypad ? " (the learned joypad)"
                   : learnedJoypad ? " (not the learned joypad)" : " (nothing learned)",
                g_firstActPad.load(std::memory_order_relaxed), g_padact.activitySlot);
        }
    }

} // namespace engine::pad::track
