#pragma once

#include <cstdint>

// Host upload budget (ext tools/ext/hostbw.h): paces the host's RELAYED anim
// lists when the measured upload demand exceeds a budget. Default OFF.
//   near pair (<= 12 m)  never touched
//   mid  pair            level 2: 30 Hz, level 3: 20 Hz
//   far  pair            level 1: 30 Hz, level 2: 20 Hz, level 3: 15 Hz
// The host's own list and every position state are never touched.
namespace net::netsmooth::hostbw {

    inline constexpr int    kSlots    = 8;
    inline constexpr float  kNearM    = 12.0f;
    inline constexpr float  kFarM     = 25.0f;
    inline constexpr double kWindowMs = 500.0;

    // [level][near, mid, far]
    inline constexpr double kIvMs[4][3] = {
        { 0.0, 0.0, 0.0 }, { 0.0, 0.0, 33.3 },
        { 0.0, 33.3, 50.0 }, { 0.0, 50.0, 66.7 },
    };

    struct State {
        bool     on = false;
        double   budgetBps = 0.0;
        int      level = 0;
        double   last[kSlots][kSlots]{};   // [dst][src] ms of the last forwarded list
        double   winT = 0.0, demandBps = 0.0;
        uint64_t winTx0 = 0, winDrop = 0;
        int      quiet = 0;
        // stats
        uint32_t nOffered = 0, nSent = 0, nDropped = 0;
        uint64_t bDropped = 0;
        int      lvlChanges = 0;
        double   lvlTime[4]{}, lvlT0 = 0.0;
    };

    inline void Init(State& h, bool on, double budgetKBps) noexcept
    {
        h = State{};
        h.on = on;
        h.budgetBps = budgetKBps * 1024.0;
    }

    inline int LevelFor(int cur, double r) noexcept
    {
        static const double up[3] = { 1.00, 1.25, 1.60 };
        int want = r >= up[2] ? 3 : r >= up[1] ? 2 : r >= up[0] ? 1 : 0;
        if (want > cur) return want;
        if (cur > 0 && want < cur && r >= up[cur - 1] * 0.95) want = cur;
        return want;
    }

    // txTotal = cumulative bytes the host really put on the wire.
    inline void Tick(State& h, double now, uint64_t txTotal) noexcept
    {
        if (h.winT == 0.0) { h.winT = now; h.winTx0 = txTotal; h.lvlT0 = now; return; }
        const double dt = now - h.winT;
        if (dt < kWindowMs) return;
        const double sent = static_cast<double>(txTotal - h.winTx0);
        const double drop = static_cast<double>(h.winDrop);
        const double d = (sent + drop) / (dt * 0.001);
        h.demandBps = h.demandBps > 0.0 ? h.demandBps + (d - h.demandBps) * 0.5 : d;
        h.winT = now;
        h.winTx0 = txTotal;
        h.winDrop = 0;
        int nl = LevelFor(h.level, h.demandBps / h.budgetBps);
        if (nl < h.level) { if (++h.quiet < 2) nl = h.level; }
        else h.quiet = 0;
        if (nl != h.level) {
            h.lvlTime[h.level] += now - h.lvlT0;
            h.lvlT0 = now;
            h.level = nl;
            h.quiet = 0;
            ++h.lvlChanges;
        }
    }

    // Decide one relayed anim list: src = origin slot, dst = receiving client,
    // dist in metres (< 0 unknown), wire = datagram bytes.
    inline bool Msg7(State& h, double now, int src, int dst, float dist,
                     uint32_t wire, uint64_t txTotal) noexcept
    {
        if (!h.on) return true;
        Tick(h, now, txTotal);
        ++h.nOffered;
        if (h.level == 0 || src < 0 || src >= kSlots || dst < 0 || dst >= kSlots
            || !(dist >= 0.0f)) {
            ++h.nSent;
            return true;
        }
        const int tier = dist < kNearM ? 0 : dist < kFarM ? 1 : 2;
        const double iv = kIvMs[h.level][tier];
        double* l = &h.last[dst][src];
        if (iv > 0.0 && now - *l < iv - 1.5) {
            ++h.nDropped;
            h.bDropped += wire;
            h.winDrop += wire;
            return false;
        }
        *l = now;
        ++h.nSent;
        return true;
    }

} // namespace net::netsmooth::hostbw
