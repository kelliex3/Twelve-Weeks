// The engine's real throwable spawn chain (addresses in engine/addresses.hpp).

#include "engine/script/spawn.hpp"

#include "engine/core/addresses.hpp"
#include "engine/core/ptr.hpp"

#include <windows.h>

#include <cmath>

namespace engine::spawn {

    namespace {

        // The engine wrapper's own signature (ext throwtest.c fn_spawn / fn_cast / fn_vel).
        using SpawnFn = void* (*)(float*, float*, StringId64, StringId64, float, void*);
        using CastFn  = void* (*)(void*);
        using VelFn   = void (*)(void*, float*);

        // The process type the throw wrapper registers the projectile under
        // (ext: 0xed417f0ec4a41b7eULL /* ProjectileThrowable */).
        constexpr StringId64 kProjectileThrowable = SID("ProjectileThrowable");

        std::uintptr_t Base() noexcept
        {
            static const std::uintptr_t base =
                reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
            return base;
        }

        template <typename Fn>
        Fn Function(std::uintptr_t rva) noexcept
        {
            return reinterpret_cast<Fn>(Base() + rva);
        }

        bool Sane(const float v[4]) noexcept
        {
            for (int i = 0; i < 3; ++i)
                if (!std::isfinite(v[i]) || std::fabs(v[i]) > 1e6f)
                    return false;
            return true;
        }

    }

    ThrowableHandle Throw(StringId64 throwable, const float from[4],
                          const float to[4], const float velocity[4]) noexcept
    {
        ThrowableHandle out;
        if (!throwable || !from || !to || !velocity)
            return out;
        if (!Sane(from) || !Sane(to) || !Sane(velocity))
            return out;
        const std::uintptr_t spawnAt = Base() + addresses::kSpawnThrowable;
        if (!engine::ptr::Readable(spawnAt, 1))
            return out;

        // The engine takes mutable points; hand it private copies so it can
        // never write back into the caller's arrays.
        float start[4] = { from[0], from[1], from[2], from[3] };
        float target[4] = { to[0], to[1], to[2], to[3] };
        float vel[4] = { velocity[0], velocity[1], velocity[2], velocity[3] };

        out.object = Function<SpawnFn>(addresses::kSpawnThrowable)(
            start, target, throwable, kProjectileThrowable, -1.0f, nullptr);
        if (!out.object)
            return out;
        out.projectile = Function<CastFn>(addresses::kCastThrowable)(out.object);
        if (out.projectile)
            Function<VelFn>(addresses::kSetThrowableVelocity)(out.projectile, vel);
        return out;
    }

} // namespace engine::spawn
