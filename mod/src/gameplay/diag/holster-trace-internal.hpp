#pragma once

// The seam between the holster tracer's files (holster-trace.hpp stays the
// public surface):
//
//   holster-trace.cpp         the private SID table, the event ring and the
//                             paired-move window / rate-limited dump
//   holster-trace-sites.cpp   symbol resolution and the trace-only engine-entry
//                             mid hooks (patterns + addresses, no local bytes)
//   holster-trace-natives.cpp the DC native handler thunks
//
// Only what those files share lives here: the event-kind enum, the body tags
// and the one symbolizer the dump calls.

#include "gameplay/diag/holster-trace.hpp"

#include "engine/core/time/frame.hpp"

#include <cstddef>
#include <cstdint>

namespace gameplay::holster_trace::detail {

    // HK_NAME index: what a record is. Site hooks use 1..8, the native thunks
    // 18, and 0 is the unknown bucket KindName prints as "?".
    enum class Kind : std::uint8_t {
        kUnknown = 0,
        kPutInHolster = 1,
        kPutWeaponInHolster = 2,
        kReparentWeapons = 3,
        kNpcGripHolster = 4,
        kNpcGripSet = 5,
        kNpcHolsterGesture = 6,
        kNpcUnholsterGesture = 7,
        kNpcQuickSlowHolster = 8,
        kPlayerBeginHolster = 9,
        kHolsterFromAnimPhase1 = 10,
        kHolsterFromAnimPhase2 = 11,
        kHolsterStateRequest = 12,
        kItemStateRequest = 13,
        kHolsterAnimActionBody = 14,
        kHolsterAnimActionBegin = 15,
        kAnimEvent = 16,
        kWeaponAttach = 17,
        kNative = 18,
        kWinmmGive = 19,
        kOverlayLookup = 20,
        kPeerWeapon = 21,
        kOwnHeld = 22,
        kPuppetWeapon = 23,
        kMove = 24,
    };
    inline constexpr int kKindCount = static_cast<int>(Kind::kMove) + 1;

    // The body a record belongs to: the two "not a puppet slot" tags, plus the
    // 0..7 puppet slots stored as-is.
    inline constexpr std::int8_t kBodyOwn = -1;         // our Player
    inline constexpr std::int8_t kBodyEngineSite = -2;  // an engine entry, body unknown

    // The record flag byte (ext HF_*).
    enum TraceFlags : std::uint8_t {
        kFlagNone = 0,
        kFlagOurs = 1,
    };

    // Monotonic milliseconds on the paired-move clock, 0 when unavailable.
    inline std::uint64_t NowMs() noexcept
    {
        const double ms = engine::frame::NowMs();
        return ms > 0.0 ? static_cast<std::uint64_t>(ms) : 0;
    }

    // exe+off / mod+off(~name+off) / raw hex into `out`.
    void Symbolize(std::uint64_t address, char* out, std::size_t n) noexcept;

} // namespace gameplay::holster_trace::detail
