#pragma once

// The peer-trust owner for the mod: per-check modes, the master switch, and the
// log-only "would drop" rate limit. The pure rules are in peertrust-core.hpp;
// this file adds the exe-side config and the one-per-check log gate.
//
// Default is ON with the core's per-check modes (the same as the ext). The
// master switch is t2r-no-peertrust.txt next to the exe, or env T2R_PEERTRUST=0.
// t2r-peertrust.txt overrides per-check modes ("name=drop|log|off", "all=...").
// Re-read at most once per second.

#include "peertrust-core.hpp"

#include "engine/core/config/exe_side.hpp"
#include "log.hpp"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>

namespace net::peertrust {

    namespace detail {
        inline core::Cfg  g_cfg{};
        inline bool       g_master = true;
        inline bool       g_init = false;
        inline uint64_t   g_chk = 0;
        inline uint64_t   g_logMs[core::kKindN]{};
    }

    // Re-read config at most once per second; log once on change.
    inline void Refresh(uint64_t nowMs)
    {
        if (detail::g_init && nowMs - detail::g_chk < 1000) return;
        detail::g_chk = nowMs;

        bool master = true;
        if (::engine::exe_side::Exists("t2r-no-peertrust.txt")) master = false;
        else if (const char* e = std::getenv("T2R_PEERTRUST"); e && !std::strcmp(e, "0"))
            master = false;

        core::Cfg c;
        core::CfgDefault(&c);
        if (FILE* f = ::engine::exe_side::Open("t2r-peertrust.txt", "r")) {
            char b[2048];
            const size_t n = std::fread(b, 1, sizeof(b) - 1, f);
            b[n] = 0;
            std::fclose(f);
            core::CfgParse(&c, b);
        }

        const bool changed = !detail::g_init || master != detail::g_master
            || std::memcmp(&c, &detail::g_cfg, sizeof(c)) != 0;
        detail::g_master = master;
        detail::g_cfg = c;
        detail::g_init = true;
        if (changed) {
            char drop[640] = "", logo[960] = "";
            for (int k = 0; k < core::kKindN; k++) {
                char* d = c.mode[k] == core::Mode::Drop ? drop
                        : c.mode[k] == core::Mode::Log  ? logo : nullptr;
                if (d) {
                    const size_t l = std::strlen(d);
                    const size_t cap = (d == drop ? sizeof(drop) : sizeof(logo));
                    if (l + 40 < cap)
                        std::snprintf(d + l, 40, "%s%s", l ? " " : "", core::Name(static_cast<core::Kind>(k)));
                }
            }
            if (!master)
                TO1_LOG("peertrust: OFF (t2r-no-peertrust.txt / T2R_PEERTRUST=0) - no peer message check is applied\n");
            else
                TO1_LOG("peertrust: ON - enforced: %s | log-only (\"would drop\" lines): %s\n", drop, logo);
        }
    }

    // A check found a violation: true = drop the message, false = let it through
    // (log-only, off, or the master switch off). Log-only logs "would drop" at
    // most once per 5 s per check.
    inline bool Deny(core::Kind k, uint32_t slot, uint64_t nowMs)
    {
        Refresh(nowMs);
        bool lg = false;
        const bool drop = core::Decide(detail::g_master, detail::g_cfg, k, &lg);
        if (lg && core::LogDue(&detail::g_logMs[k], nowMs))
            TO1_LOG("peertrust: would drop (%s) from slot %u - log-only, t2r-peertrust.txt \"%s=drop\" enforces it\n",
                core::Name(k), slot, core::Name(k));
        return drop;
    }

    // The mode of a check (after refresh).
    inline core::Mode GetMode(core::Kind k, uint64_t nowMs)
    {
        Refresh(nowMs);
        return (k < core::kKindN) ? detail::g_cfg.mode[k] : core::Mode::Log;
    }

    // Per-(sender,type) receive rate limit (ext PtLimit / PtRate). Returns true
    // when the message should be dropped (rate_flood DROP, or rate LOG-only when
    // configured to drop). Log-only "rate" logs and lets it through, matching ext.
    inline bool RateDeny(uint32_t senderSlot, uint8_t type, uint64_t nowMs)
    {
        if (senderSlot >= core::kSlots) return false; // gate_slot handles it
        Refresh(nowMs);
        if (!detail::g_master) return false;
        static core::Rl rl[core::kSlots][256]{};
        static uint64_t logMs[core::kSlots]{};
        core::Rl* r = &rl[senderSlot][type];
        const uint32_t lim = core::Limit(type);
        // flood = > 8x the per-second limit in the same window
        if (!core::Rate(r, nowMs, lim * 8u)) {
            // over the flood cap: consult rate_flood
            if (core::LogDue(&logMs[senderSlot], nowMs))
                TO1_LOG("peertrust: slot %u floods type 0x%02x (over %u/s): dropped (%u so far)\n",
                    senderSlot, type, lim * 8u, r->dropped);
            return Deny(core::kRateFlood, senderSlot, nowMs);
        }
        // within flood cap but over the normal limit?
        // (Rate() already counted it; detect the normal overage by count > lim)
        if (r->n > lim) {
            bool lg = false;
            const bool drop = core::Decide(detail::g_master, detail::g_cfg, core::kRate, &lg);
            if (lg && core::LogDue(&logMs[senderSlot], nowMs))
                TO1_LOG("peertrust: would drop (rate) from slot %u type 0x%02x (%u/s, lim %u) - log-only\n",
                    senderSlot, type, r->n, lim);
            if (drop) return true; // rate=drop
            // log/off: let through (matches ext PT_LOG default)
        }
        return false;
    }

} // namespace net::peertrust
