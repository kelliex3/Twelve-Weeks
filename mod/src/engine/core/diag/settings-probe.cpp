// settings-probe.cpp - the SettingsControl slot-pool probe and the public
// surface (port of tools/ext/settings_probe.c, same game build).
//
// The control object is the exe global at addresses::kSettingsControl; its
// layout (one 0x200-byte used bitmap per pool, the header with the slot limit)
// is engine/types/settings.hpp, every offset static_assert-pinned. Every 5 s
// the bitmap popcounts are compared and a changed set is logged.
//
// The fail-soft lives in settings-failsoft.cpp, the NewSetting guard in
// settings-guard.cpp; this file only dispatches and runs the probe.
//
// Log "settings probe:". Not runtime-verified.

#include "engine/core/diag/settings-probe.hpp"
#include "engine/core/diag/settings-probe-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/types/settings.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstdint>
#include <cstdio>
#include <cstring>

namespace gameplay::settings_probe {

    namespace {

        constexpr int      kPools   = static_cast<int>(engine::types::kSettingsBuckets);
        constexpr uint64_t kProbeMs = 5000;

        // Popcount every pool bitmap and log the pools that changed.
        void PoolReport()
        {
            static uint64_t at = 0;
            static uint16_t last[kPools] = {};
            static int have = 0;
            const uint64_t now = ::engine::frame::Ms();
            if (now - at < kProbeMs) return;
            at = now;
            if (!engine::flag::Present("t2r-settings-probe.txt")) return;
            const auto* ctl = engine::exe::At<engine::types::SettingsControl>(
                engine::addresses::kSettingsControl);
            if (!engine::ptr::Readable(&ctl->header, sizeof ctl->header)) return;
            const uint32_t mx = engine::ptr::Load<uint32_t>(&ctl->header.maxSettings);
            uint16_t cur[kPools];
            int total = 0, changed = !have, np = 0;
            for (int p = 0; p < kPools; ++p) {
                const engine::types::SettingsPool& pool = ctl->pools[p];
                if (!engine::ptr::Readable(&pool, sizeof pool)) { cur[p] = 0; continue; }
                int n = 0;
                for (const uint64_t word : pool.used) n += __builtin_popcountll(word);
                cur[p] = static_cast<uint16_t>(n);
                total += n;
                np = p + 1;
                if (cur[p] != last[p]) changed = 1;
            }
            if (!changed) return;
            char b[900];
            size_t o = 0;
            for (int p = 0; p < np && o < sizeof b - 24; ++p)
                if (cur[p]) o += static_cast<size_t>(std::snprintf(b + o, sizeof b - o, " %d:%u", p, static_cast<unsigned>(cur[p])));
            std::memcpy(last, cur, sizeof cur);
            have = 1;
            TO1_LOG("settings probe: max %u, used total %d, pools (index:used)%s", mx, total, b);
        }

    } // namespace

    void Install()
    {
        static bool done = false;
        if (done) return;
        done = true;
        detail::InstallFailSoft();
        detail::InstallGuard();
    }

    void Tick()
    {
        detail::TickFailSoft();
        PoolReport();
    }

    void Reset() {}

} // namespace gameplay::settings_probe
