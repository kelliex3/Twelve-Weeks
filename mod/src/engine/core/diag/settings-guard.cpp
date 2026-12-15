// settings-guard.cpp - the NewSetting bucket guard (port of
// tools/ext/settings_probe.c, same game build).
//
// NewSetting (addresses::kSettingsNewSetting) keeps one bucket per distinct
// priority: the priority list is header.priority[], its count
// header.bucketCount, max kSettingsBuckets (75). A value address inside
// [kSettingsValueRangeBegin, kSettingsValueRangeEnd) gets +0x791a on its
// priority first. The hook:
//  - logs once past 40 buckets: the new priority, the caller and the list;
//  - when all 75 buckets are taken and the priority is new, redirects the
//    setting into the nearest existing priority instead of the engine's assert.
//
// Opt-out: t2r-settings-guard-off.txt. Log "settings guard:".

#include "engine/core/diag/settings-probe.hpp"
#include "engine/core/exec/thread.hpp"
#include "engine/core/diag/settings-probe-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/types/settings.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstdint>
#include <cstdio>
#include <utility>

namespace gameplay::settings_probe::detail {

    namespace {

        // The address-range priority bump (an in-range value only reaches
        // buckets >= this).
        constexpr std::uint32_t kPriorityAdjust = 0x791a;
        // Start logging once more than this many buckets are in use.
        constexpr std::uint32_t kGuardLogAt = 40;
        // One guard line per this many ms.
        constexpr std::uint64_t kGuardLogMs = 2000;

        using FnNewset = uint64_t (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t,
                                      uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
        safetyhook::InlineHook g_newsetHook;
        volatile LONG g_guardRedirects = 0;
        uint64_t g_lastGuardLog = 0;

        uint64_t NewsetHook(uint64_t obj, uint64_t a2, uint64_t val, uint64_t a4, uint64_t a5,
                            uint64_t a6, uint64_t a7, uint64_t a8, uint64_t prio, uint64_t a10,
                            uint64_t a11, uint64_t a12)
        {
            const auto* ctl = reinterpret_cast<const engine::types::SettingsControl*>(obj);
            if (engine::ptr::Readable(&ctl->header.bucketCount, sizeof ctl->header.bucketCount)
                && engine::ptr::Readable(&ctl->header.priority, sizeof ctl->header.priority)) {
                const uint32_t n = engine::ptr::Load<uint32_t>(&ctl->header.bucketCount);
                if (n > kGuardLogAt && n <= engine::types::kSettingsBuckets) {
                    const std::uint8_t* exe = engine::exe::Bytes();
                    const uint32_t adj = static_cast<uint32_t>(prio)
                        + (val >= reinterpret_cast<uint64_t>(engine::exe::At(engine::addresses::kSettingsValueRangeBegin))
                           && val < reinterpret_cast<uint64_t>(engine::exe::At(engine::addresses::kSettingsValueRangeEnd))
                           ? kPriorityAdjust : 0);
                    const std::uint32_t* pl = ctl->header.priority;
                    bool found = false;
                    for (uint32_t i = 0; i < n; ++i)
                        if (pl[i] == adj) { found = true; break; }
                    if (!found) {
                        const uint64_t now = ::engine::frame::Ms();
                        uint32_t best = adj;
                        bool redirect = false;
                        if (n >= engine::types::kSettingsBuckets) {   // full: the nearest existing priority this address can reach
                            const uint32_t off = adj - static_cast<uint32_t>(prio);
                            uint64_t bd = ~0ULL;
                            for (uint32_t i = 0; i < n; ++i) {
                                if (pl[i] < off) continue;
                                const uint64_t d = pl[i] > adj ? pl[i] - adj : adj - pl[i];
                                if (d < bd) { bd = d; best = pl[i]; }
                            }
                            if (bd != ~0ULL) {
                                prio = (prio & ~0xffffffffULL) | (best - off);
                                redirect = true;
                                InterlockedIncrement(&g_guardRedirects);
                            }
                        }
                        if (now - g_lastGuardLog >= kGuardLogMs) {
                            g_lastGuardLog = now;
                            char b[760];
                            size_t k = 0;
                            for (uint32_t i = 0; i < n && k < sizeof b - 12; ++i)
                                k += static_cast<size_t>(std::snprintf(b + k, sizeof b - k, " %u", pl[i]));
                            const uintptr_t rr = reinterpret_cast<uintptr_t>(__builtin_return_address(0)) - reinterpret_cast<uintptr_t>(exe);
                            TO1_LOG("settings guard: %u of 75 buckets in use, new priority %u (value at exe+%llx, caller exe+%llx, thread %lu)%s%s; priorities:%s",
                                n, adj, static_cast<unsigned long long>(val - reinterpret_cast<uint64_t>(exe)),
                                static_cast<unsigned long long>(rr), static_cast<unsigned long>(engine::thread::CurrentId()),
                                redirect ? " - FULL, REDIRECTED to " : "", redirect ? "the nearest bucket" : "", b);
                            if (redirect)
                                TO1_LOG("settings guard: redirected to priority %u (%ld redirects so far)",
                                    best, static_cast<long>(g_guardRedirects));
                        }
                    }
                }
            }
            const uint64_t r = g_newsetHook.call<uint64_t>(obj, a2, val, a4, a5, a6, a7, a8, prio, a10, a11, a12);
            if (!r) {   // no setting (the fail-soft, or the engine's own null path): note who asked
                g_nullRa = reinterpret_cast<uint64_t>(__builtin_return_address(0));
                g_nullVal = val;
                g_nullPrio = static_cast<uint32_t>(prio);
                InterlockedIncrement(&g_nullSettings);
            }
            return r;
        }

        void GuardInstall()
        {
            static bool done = false;
            if (done) return;
            done = true;
            if (engine::flag::Present("t2r-settings-guard-off.txt")) {
                TO1_LOG("settings guard: off (t2r-settings-guard-off.txt)");
                return;
            }
            std::uint8_t* site = engine::exe::At(engine::addresses::kSettingsNewSetting);
            if (!engine::scan::Pinned(Patterns::SettingsNewSettingPrologue, reinterpret_cast<std::uintptr_t>(site))) {
                TO1_LOG("settings guard: NewSetting prologue mismatch, NOT installed");
                return;
            }
            auto r = safetyhook::InlineHook::create(reinterpret_cast<void*>(site),
                reinterpret_cast<void*>(&NewsetHook));
            if (!r) {
                TO1_LOG("settings guard: NewSetting hook FAILED");
                return;
            }
            g_newsetHook = std::move(*r);
            TO1_LOG("settings guard: NewSetting hook installed (log past 40 buckets, redirect at 75)");
        }

    } // namespace

    void InstallGuard() { GuardInstall(); }

} // namespace gameplay::settings_probe::detail
