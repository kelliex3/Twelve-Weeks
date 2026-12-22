#include "engine/script/world/meshray.hpp"

#ifdef TO1_DEBUG

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/math.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"

#include "log.hpp"
#include "sid/sid.hpp"

#include <Windows.h>

#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace engine::meshray {

    bool g_enabled = false;

    namespace {

        constexpr uint64_t kSidWaterWetness = SID("water-wetness");
        constexpr uint64_t kSidPassthrough  = SID("passthrough");

        constexpr float    kMaxRayLength    = 900.0f;
        constexpr float    kMaxRayLengthSq  = kMaxRayLength * kMaxRayLength;

        constexpr uint64_t kMinKickIntervalMs = 250;
        constexpr uint64_t kPendingTimeoutMs  = 1000;

        using CastRayJobFn      = void(__fastcall*)(void* caster, void* job,
            const char* file, int line, const char* func);
        using GameFrameNumberFn = uint64_t(*)();

        // The cast job the engine fills in (320 bytes). Only the fields this
        // module writes are named; everything else is reserved.
        struct alignas(16) CastRayJob {
            std::uint8_t  reserved000[0x10];
            std::int32_t  kind;             // +0x10
            std::uint8_t  reserved014[0x0c];
            float         from[4];          // +0x20
            float         to[4];            // +0x30
            std::uint64_t frame;            // +0x40
            std::uint8_t  reserved048[0x70 - 0x48];
            std::uint64_t invalid1;         // +0x70
            std::uint8_t  reserved078[0xa0 - 0x78];
            std::uint64_t invalid2;         // +0xa0
            std::uint8_t  reserved0A8[0xd0 - 0xa8];
            std::uint64_t invalid3;         // +0xd0
            std::uint8_t  reserved0D8[0xe0 - 0xd8];
            std::int32_t  mode;             // +0xe0
            std::int32_t  shape;            // +0xe4
            std::uint8_t  flags[4];         // +0xe8
            std::int32_t  mask;             // +0xec
            std::uint8_t  collision[24];    // +0xf0
            std::uint8_t  reserved108[0x128 - 0x108];
            void*         callback;         // +0x128
            void*         context;          // +0x130
            std::uint8_t  reserved138[0x140 - 0x138];
        };
        static_assert(sizeof(CastRayJob) == 320);
        static_assert(offsetof(CastRayJob, from) == 0x20);
        static_assert(offsetof(CastRayJob, to) == 0x30);
        static_assert(offsetof(CastRayJob, frame) == 0x40);
        static_assert(offsetof(CastRayJob, mode) == 0xe0);
        static_assert(offsetof(CastRayJob, flags) == 0xe8);
        static_assert(offsetof(CastRayJob, callback) == 0x128);
        static_assert(offsetof(CastRayJob, context) == 0x130);

        // The ray result the callback reads.
        struct RayResult {
            std::uint8_t  reserved000[0x178];
            std::uint8_t  valid;            // +0x178
            std::uint8_t  reserved179[0x180 - 0x179];
            std::uint64_t surfaceA;         // +0x180
            std::uint64_t surfaceB;         // +0x188
            float         blendA;           // +0x190
        };
        static_assert(offsetof(RayResult, valid) == 0x178);
        static_assert(offsetof(RayResult, surfaceA) == 0x180);
        static_assert(offsetof(RayResult, surfaceB) == 0x188);
        static_assert(offsetof(RayResult, blendA) == 0x190);

        // Opaque context handed to the engine callback (208 bytes).
        alignas(16) unsigned char s_callbackContext[208];
        std::atomic<uint64_t> s_lastSurface{ 0 };
        std::atomic<bool>     s_lastHitValid{ false };
        std::atomic<bool>     s_rayPending{ false };
        uint64_t s_lastKickMs = 0;
        uint64_t s_pendingSinceMs = 0;

        uint64_t PickSurface(uint64_t sidA, uint64_t sidB, float blendA)
        {
            if (sidA == kSidWaterWetness && sidB)
                return sidB;
            if (sidA == kSidPassthrough || !sidA)
                return 0;
            if (sidB && sidB != kSidPassthrough)
                return blendA > 0.5f ? sidA : sidB;
            return sidA;
        }

        void __fastcall SurfaceTypeCallback(void* results, void* /*context*/)
        {
            const auto* r = static_cast<const RayResult*>(results);
            uint64_t sid = 0;
            bool valid = false;
            if (r && engine::ptr::Readable(r) && r->valid) {
                valid = true;
                sid = PickSurface(r->surfaceA, r->surfaceB, r->blendA);
            }
            s_lastSurface.store(sid, std::memory_order_relaxed);
            s_lastHitValid.store(valid, std::memory_order_relaxed);
            s_rayPending.store(false, std::memory_order_release);
        }

        void WriteVec4(float dst[4], const Vector3& v)
        {
            dst[0] = v.x;
            dst[1] = v.y;
            dst[2] = v.z;
            dst[3] = 1.0f;
        }

    }

    bool Kick(const Vector3& from, const Vector3& to)
    {
        if (!g_enabled)
            return false;
        void* const caster = *engine::exe::At<void*>(addresses::kMeshRayCasterPtr);
        if (!caster)
            return false;

        const uint64_t now = engine::frame::Ms();
        if (now - s_lastKickMs < kMinKickIntervalMs)
            return false;
        if (s_rayPending.load(std::memory_order_acquire) &&
            now - s_pendingSinceMs < kPendingTimeoutMs)
            return false;

        const Vector3 d = to - from;
        const float lenSq = d.lengthSquared();
        if (!::engine::math::IsFinite(lenSq) || lenSq < 1e-6f || lenSq > kMaxRayLengthSq)
            return false;

        const uint64_t frame =
            engine::exe::Function<GameFrameNumberFn>(addresses::kMeshRayGameFrameNumber)();

        CastRayJob job{};
        job.kind = -1;
        WriteVec4(job.from, from);
        WriteVec4(job.to, to);
        job.frame = frame;
        job.invalid1 = job.invalid2 = job.invalid3 = ~0ull;
        job.mode = 1;
        job.shape = 2;
        job.flags[0] = 0;
        job.flags[1] = 1;
        job.flags[2] = 1;
        job.flags[3] = 0;
        job.mask = 4;
        std::memset(job.collision, 0xFF, sizeof job.collision);
        job.callback = reinterpret_cast<void*>(SurfaceTypeCallback);
        job.context = s_callbackContext;

        s_lastKickMs = now;
        s_pendingSinceMs = now;
        s_rayPending.store(true, std::memory_order_release);
        engine::exe::Function<CastRayJobFn>(addresses::kMeshRayCastRayJob)(
            caster, &job, "", 0, "");
        return true;
    }

    uint64_t LastSurfaceSid()
    {
        return s_lastSurface.load(std::memory_order_relaxed);
    }

    bool LastHitValid()
    {
        return s_lastHitValid.load(std::memory_order_relaxed);
    }

} // namespace engine::meshray

#endif // TO1_DEBUG
