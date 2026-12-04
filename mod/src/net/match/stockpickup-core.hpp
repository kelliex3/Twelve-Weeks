#pragma once

#include <cstdint>

// Pure core of tools/ext/stockpickup.c (ps50).
namespace net::match::stockpickup::core {

    inline constexpr int kSpxN = 4;                 // spawn-item-pickup-* hooks
    inline constexpr int kSpxQ = 24;                // queue
    inline constexpr uint64_t kCheckMs = 100;       // check after 100 ms
    inline constexpr uint64_t kProbeMs = 1000;      // container probe 1 s
    inline constexpr uint64_t kLiveMs = 2000;
    inline constexpr int kMaxCount = 60;

    inline constexpr const char* kNames[kSpxN] = {
        "spawn-item-pickup-by-spawn-type", "spawn-item-pickup-dynamic",
        "spawn-item-pickup-static", "spawn-item-pickup-by-obj-id"
    };

} // namespace net::match::stockpickup::core
