#pragma once

#include "sid/sid.hpp"

#include <cstdint>

// The engine's real throwable spawn chain (ext throwtest.c / placedbomb2013.c):
// spawn the projectile process, cast it to the throwable, set its velocity.
// The addresses live in engine/addresses.hpp; callers never see them.
namespace engine::spawn {

    struct ThrowableHandle {
        void* object = nullptr;      // the spawned process (null = spawn failed)
        void* projectile = nullptr;  // the cast throwable (null = cast failed)

        explicit operator bool() const noexcept { return object != nullptr; }
    };

    // Spawn `throwable` at `from`, aimed at `to`, then apply `velocity` to the
    // projectile. The three arrays are 4 floats each (xyz + pad), exactly what
    // the engine wrapper takes. Non-finite / absurd inputs are refused (no
    // engine call is made) because the spawn and physics asserts on them.
    ThrowableHandle Throw(StringId64 throwable, const float from[4],
                          const float to[4], const float velocity[4]) noexcept;

} // namespace engine::spawn
