// The netsmooth public API: forwards to the pure core (net-smooth-core.hpp).
// The Win32 send-cap / clock bridge is net-smooth-bridge.cpp.

#include "net-smooth-core.hpp"

namespace net::netsmooth {

using namespace core;


    void Reset(uint8_t slot)
    {
        EnsureInit();
        if (slot < kSlots) { ResetSlot(g_slot[slot]); g_nsAnim[slot].valid = 0; }
    }

    void ResetAll()
    {
        EnsureInit();
        for (auto& s : g_slot) s = Slot{};
        for (auto& r : g_rb)  r = RebaseState{};
        for (auto& d : g_dq)  d = DqState{};
        for (auto& a : g_nsAnim) { a.tgt = 0.0f; a.valid = 0; }
    }

    void OnState(uint8_t slot, uint32_t seq, const float pos[3], const float quat[4], double nowMs)
    {
        EnsureInit();
        OnStateBody(slot, seq, pos, quat, nowMs);
    }

    void OnAnim(uint8_t slot, uint32_t seq, uint32_t sendMs, double nowMs)
    {
        EnsureInit();
        if (slot >= kSlots) return;
        uint32_t t = Rebase(slot, sendMs);
        if (!t) return;
        t = Dequant(slot, seq, t);
        OnAnimBody(slot, seq, static_cast<double>(t), nowMs);
    }

    bool Sample(uint8_t slot, double nowMs, double onewayMs, Transform& out,
                const Transform* handover)
    {
        EnsureInit();
        if (slot >= kSlots) return false;
        return SampleBody(slot, nowMs, onewayMs, out, handover);
    }

    const Stats& StatsFor(uint8_t slot)
    {
        EnsureInit();
        return g_slot[slot < kSlots ? slot : 0].st;
    }

    void ResetStats(uint8_t slot)
    {
        EnsureInit();
        if (slot < kSlots) g_slot[slot].st = Stats{};
    }

    bool Primed(uint8_t slot) noexcept
    {
        return slot < kSlots && g_init && g_slot[slot].synced && g_slot[slot].n >= 2;
    }

    bool Enabled(uint8_t slot) noexcept { return Primed(slot); }

} // namespace net::netsmooth
