#pragma once

#include "net/protocol/net-protocol.hpp"
#include "engine/core/math.hpp"

#include <cstdint>

// Pure core of tools/ext/medkits.c.
namespace net::match::medkits::core {

    inline constexpr int kMkMax = 16;
    inline constexpr uint64_t kMkStartMs = 8000;
    inline constexpr uint64_t kMkStaggerMs = 250;
    inline constexpr int kMkMinS = 180;              // loot pass 180..240 s
    inline constexpr int kMkSpanS = 61;
    inline constexpr float kMkUp = 0.005f;           // origin at bottom; +0.5 cm
    inline constexpr uint64_t kMkSeenMs = 12000;
    inline constexpr int kMsgMedkit = NEVT_MEDKIT;
    inline constexpr uint64_t kHealthKitSid = 0xa4311670996f650aULL;
    inline constexpr float kPickupRange = 4.0f, kPickupY = 2.5f;

    enum St { kWait = 0, kHold, kCool, kEngine };

    struct Pt { float p[3]; };
    struct TableRow { int map; const Pt* pts; int n; };

    // SplitMix64: the golden add then the engine's finalizer (bit-identical).
    [[nodiscard]] inline uint64_t Mix(uint64_t x) noexcept
    {
        return ::engine::math::Mix64(x + 0x9E3779B97F4A7C15ULL);
    }

    // hash-derived 110..240 s (now kMkMinS + span); pure of kit + cycle.
    [[nodiscard]] inline uint64_t DelayMs(int kit, int cycle) noexcept
    {
        return 1000ULL * (kMkMinS + Mix(0x4D4B4954ULL ^ (static_cast<uint64_t>(kit + 1) << 20)
                                          ^ static_cast<uint64_t>(cycle + 1)) % kMkSpanS);
    }

    // ---- op 4: the host's cycle table for a newcomer -------------------------------
    // [4][n] then 4 bytes per kit: cycle, taken (i8), state 0 wait / 1 held /
    // 2 cooling / 3 the engine's untouched kit, seconds left.
    struct ResyncRow {
        uint8_t cycle = 0;
        int8_t  taken = -2;
        uint8_t st = 0;
        uint8_t leftSec = 0;
    };
    inline constexpr int kResyncHdr = 2;

    inline int BuildResyncFrame(const ResyncRow* rows, int n, uint8_t* out, int cap) noexcept
    {
        if (!rows || !out || n < 0 || n > kMkMax) return 0;
        const int total = kResyncHdr + 4 * n;
        if (cap < total) return 0;
        out[0] = 4;
        out[1] = static_cast<uint8_t>(n);
        for (int i = 0; i < n; ++i) {
            out[2 + 4 * i]     = rows[i].cycle;
            out[3 + 4 * i]     = static_cast<uint8_t>(rows[i].taken);
            out[4 + 4 * i]     = rows[i].st;
            out[5 + 4 * i]     = rows[i].leftSec;
        }
        return total;
    }

    // `held` is the kit count this client holds; a frame may never describe more.
    inline int ParseResyncFrame(const uint8_t* data, int len, int held,
                                ResyncRow* out, int cap) noexcept
    {
        if (!data || !out || len < kResyncHdr || data[0] != 4) return -1;
        int n = data[1];
        if (n > held) n = held;
        if (n > cap) n = cap;
        if (n < 0 || len < kResyncHdr + 4 * n) return -1;
        for (int i = 0; i < n; ++i) {
            out[i].cycle   = data[2 + 4 * i];
            out[i].taken   = static_cast<int8_t>(data[3 + 4 * i]);
            out[i].st      = data[4 + 4 * i];
            out[i].leftSec = data[5 + 4 * i];
        }
        return n;
    }

} // namespace net::match::medkits::core
