#pragma once

#include <cstdint>
#include <functional>
#include <type_traits>
#include <utility>

// ---------------------------------------------------------------------------
// Feature registry - boot.cpp no longer names individual features.
//
// A feature registers its per-frame Tick() (and optional one-time Install())
// here; boot::FrameTick runs each phase in order. Ordering inside a phase is
// registration order, so an owner that must run first registers first.
//
// Register() accepts any callable: with a uint64_t parameter it receives the
// frame's millisecond clock, with none it is called as-is.
// ---------------------------------------------------------------------------
namespace engine::feature {

    enum class Phase : uint8_t {
        kPreNet,      // installs + pre-net ticks (before NetTick)
        kNet,         // after NetTick; hook installs that need the session state
        kHudAndStun,  // menu / HUD owners
        kAudio,       // audio producers / consumers
        kSession,     // session / gameplay / 2013 owners
        kLate,        // late frame (vfx, pcm voices, barrel check)

        kCount
    };

    using TickFn = std::function<void(uint64_t nowMs)>;

    // Phase runner. Called once per frame by boot.cpp.
    void RunPhase(Phase phase, uint64_t nowMs);

    namespace detail {
        void RegisterFn(Phase phase, TickFn fn, const char* name);
    }

    template <typename Fn>
    void Register(Phase phase, Fn&& fn, const char* name)
    {
        if constexpr (std::is_invocable_v<Fn&, uint64_t>) {
            detail::RegisterFn(phase, TickFn(std::forward<Fn>(fn)), name);
        } else {
            detail::RegisterFn(phase, TickFn(
                [f = std::forward<Fn>(fn)](uint64_t) mutable { f(); }), name);
        }
    }

} // namespace engine::feature
