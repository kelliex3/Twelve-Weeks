#pragma once

#include <cstdint>

#include "gameplay/diag/throwtest.hpp"

// Shared between the throwtest TUs. The public surface is throwtest.hpp; this
// is the private seam: the harness state, the clock and the target-side half.
namespace gameplay::throwtest {

    namespace detail {

        // The harness state (one instance across the TUs).
        struct State {
            int n = 0, cur = 0, st = 0, slotDefault = -1;
            uint64_t pollFrame = 0, nextMs = 0, waitUntil = 0, stMs = 0, logMs = 0;
            uint64_t kFrame = 0, stableMs = 0;
            float stablePos[3] = {};
            Job job[kMaxJob];
            uint64_t ray[8][3] = {};
            float basePos[3] = {};
            int baseAng = 0, targetSlot = -1;
        };
        inline State g;

        // engine::frame::Ms as ms.
        uint64_t Ms();

        // The target side (throwtest-target.cpp): the 2 s side-file poll, the
        // heal / spot handling and the verdict line state.
        void TargetTick(uint64_t now);
        void ResetTarget();

    } // namespace detail

    using detail::g;

} // namespace gameplay::throwtest
