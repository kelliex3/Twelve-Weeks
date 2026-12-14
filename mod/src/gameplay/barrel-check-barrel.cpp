// barrel-check-barrel.cpp - the line-of-fire half of the barrel check: the hand
// ray, the projectile latch and the blocked answer the reticle follows.
// Part of the barrel check (tools/ext/barrel_check.c); the public surface is
// barrel-check.hpp.

#include "barrel-check-internal.hpp"

#include "engine/script/script.hpp"
#include "engine/script/entity/joints.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/render/vfx.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/types/process.hpp"
#include "engine/render/draw.hpp"
#include "engine/render/debugdraw.hpp"
#include "engine/script/world/meshray.hpp"
#include "sid/sid.hpp"
#include "sid/sidbase.hpp"
#include "net-gui2.hpp"
#include "log.hpp"

#include <safetyhook.hpp>

#include <atomic>
#include <bit>
#include <cmath>
#include <intrin.h>
#include <iterator>
#include <mutex>

namespace gameplay::barrelcheck {
    namespace detail {

        constexpr float    kCamRayLength   = 1000.0f;
        constexpr float    kAlignTolerance = 0.5f;

        constexpr uint32_t kColBlocked = _rgb(255, 64, 64);
        constexpr uint32_t kColClear   = _rgb(96, 255, 128);
        constexpr uint32_t kColTarget  = _rgb(255, 224, 96);

        constexpr StringId64 kImpactSquib = SID("squib-metal-rifle");
        constexpr int        kMaxFxPerTick = 4;

        std::atomic<bool> s_blocked{ false };
        std::atomic<int>  s_pendingFx{ 0 };

        uint64_t s_camRayId    = 0;
        uint64_t s_barrelRayId = 0;
        bool     s_barrelPending = false;
        Vector3  s_barrelFrom;
        Vector3  s_barrelTarget;
        uint64_t s_targetObj = 0;

        bool    s_lastBlockValid = false;
        Vector3 s_lastBlockPos;
        Vector3 s_lastBlockDir;

        constexpr float kXSmoothTau = 0.12f;
        constexpr float kXSnapDist  = 1.5f;
        constexpr float kXHoldTime  = 0.15f;

        constexpr float kMinBlockDistanceDrawMarker = 5.0f;


        bool    s_xActive = false;
        Vector3 s_xSmoothed;
        float   s_xHold = 0.0f;
        float   s_xBlockDist = 0.0f;

        bool ReadLocatorPos(uint64_t locator, Vector3& out)
        {
            if (!locator) return false;
            out = LOCATOR::GET_LOCATOR_POSITION(locator);
            return std::isfinite(out.x) && std::isfinite(out.y) && std::isfinite(out.z);
        }

        float Dist(const Vector3& a, const Vector3& b)
        {
            const Vector3 d = a - b;
            return std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        }

        bool WorldToScreen(const Vector3& p, Vector2& out)
        {
            const Vector2* f = DC::Call<"world-space-to-screen-space", const Vector2>(0, MEMORY::ALLOC_VECTOR(p));
            if (!f) return false;
            out = *f;
            return std::isfinite(out.x) && std::isfinite(out.y) &&
                   out.x >= 0.0f && out.x <= 1280.0f &&
                   out.y >= 0.0f && out.y <= 720.0f;
        }

        void DrawMarker2D(const Vector2& c, float half, uint32_t color)
        {
            DebugDrawCommon::DrawRectangle(c.x - half, c.y - half,
                                           c.x + half, c.y + half, color);
        }

        Quaternion QuatFromZTo(const Vector3& d)
        {
            const float w = 1.0f + d.z;
            if (w < 1e-4f)
                return { 1.0f, 0.0f, 0.0f, 0.0f };
            Quaternion q(-d.y, d.x, 0.0f, w);
            engine::math::QNormalize(&q.x);
            return q;
        }

        void SpawnImpactFx(const Vector3& pos, const Vector3& dir, int count)
        {
            const Quaternion rot = QuatFromZTo(dir);
            for (int i = 0; i < count; i++) {
                const uint64_t frame = MEMORY::ALLOC_BOUND_FRAME(pos, rot);
                if (!frame) return;
                const uint64_t handle = engine::vfx::SpawnParticlesAtBoundFrame(kImpactSquib, frame);
                (void)handle;   // logged only
                TO1_LOG("[BARREL] impact fx at (%.2f %.2f %.2f) handle=%llx\n",
                    pos.x, pos.y, pos.z, static_cast<unsigned long long>(handle));
            }
        }

        void ResetPending()
        {
            s_camRayId = 0;
            s_barrelRayId = 0;
            s_barrelPending = false;
            s_targetObj = 0;
        }

        bool RayHit(uint64_t rayId)
        {
            return engine::raycast::RayT(rayId) >= 0.0f;
        }

        uint64_t RightHandLocator(Vector3& outPos)
        {
            Vector3 rootPos{};
            const uint64_t rootLoc = LOCATOR::GET_LOCATOR(SID("player"));
            if (!ReadLocatorPos(rootLoc, rootPos)) return 0;

            const uint64_t loc = LOCATOR::GET_JOINT_LOCATOR(SID("player"),
                SID("r_hand_prop_attachment"));
            if (!loc || !engine::joints::Position(SID("player"), "r_hand_prop_attachment",
                    &outPos.x))
                return 0;

            if (g_rHandVOffset > 0.0f) {
                Vector3 lifted = outPos;
                Vector3 side{};
                const uint64_t sv  = MEMORY::ALLOC_VECTOR({ g_rHandHOffset, 0.0f, 0.0f });
                const uint64_t off = sv ? LOCATOR::OFFSET_LOCATOR(rootLoc, sv) : 0;
                if (off && ReadLocatorPos(off, side)) {
                    lifted.x += side.x - rootPos.x;
                    lifted.z += side.z - rootPos.z;
                }
                lifted.y += g_rHandVOffset;
                lifted.x += g_rHandHOffset;
                const uint64_t pt = MEMORY::ALLOC_POINT(lifted.x, lifted.y,
                    lifted.z, 0);
                if (pt && pt != static_cast<uint64_t>(-1)) {
                    LOCATOR::SET_LOCATOR_POSITION(loc, pt);
                    Vector3 check{};
                    if (ReadLocatorPos(loc, check))
                        outPos = check;
                }
            }

            return loc;
        }

    namespace {
        bool ShotBlocked() { return g_enabled && s_blocked.load(std::memory_order_relaxed); }

    struct LatchedProjectile {
            uint32_t id = 0;
            bool     blocked = false;
        };
        constexpr uintptr_t kProjectileBulletArgs = 0x6C0;
        constexpr unsigned  kLatchedSlots = 8;
        // The bullet args' process: the Process prefix starts at +0x6C0.
        struct BulletArgs {
            std::uint8_t        reserved000[kProjectileBulletArgs];
            engine::types::Process process;   // +0x6C0
        };
        static_assert(offsetof(BulletArgs, process) == kProjectileBulletArgs);
        std::mutex        s_latchLock;
        LatchedProjectile s_latched[kLatchedSlots];
        unsigned          s_latchNext = 0;
    }

    void LatchProjectile(uintptr_t process)
    {
        if (!process) return;
        const auto* p = reinterpret_cast<const engine::types::Process*>(process);
        if (!engine::ptr::Readable(&p->id, sizeof p->id)) return;
        const uint32_t id = p->id;
        if (!id) return;
        const bool blocked = ShotBlocked();
        std::lock_guard<std::mutex> g(s_latchLock);
        s_latched[s_latchNext] = { id, blocked };
        s_latchNext = (s_latchNext + 1) % std::size(s_latched);
    }

    bool ImpactBlocked(uintptr_t bulletArgs)
    {
        const auto* args = reinterpret_cast<const BulletArgs*>(bulletArgs);
        if (args && engine::ptr::Readable(&args->process.id, sizeof args->process.id)) {
            const uint32_t id = args->process.id;
            std::lock_guard<std::mutex> g(s_latchLock);
            for (const LatchedProjectile& e : s_latched)
                if (id && e.id == id)
                    return e.blocked;
        }
        return ShotBlocked();
    }

    void NotifyDeniedImpact()
    {
        s_pendingFx.fetch_add(1, std::memory_order_relaxed);
    }

    void BarrelTick()
    {
        if (!g_enabled || !ENTITY::DOES_EXIST(SID("player"))) {
            ResetPending();
            s_pendingFx.store(0, std::memory_order_relaxed);
            s_lastBlockValid = false;
            s_xActive = false;
            ClearReticleOverride();
            UpdateReticleGrey(false);
            s_blocked.store(false, std::memory_order_relaxed);
            return;
        }

        if (const int fx = s_pendingFx.exchange(0, std::memory_order_relaxed);
            fx > 0 && s_lastBlockValid)
            SpawnImpactFx(s_lastBlockPos, s_lastBlockDir,
                fx < kMaxFxPerTick ? fx : kMaxFxPerTick);

        if (!PLAYER::IS_AIMING()) {
            ResetPending();
            s_xActive = false;
            ClearReticleOverride();
            UpdateReticleGrey(false);
            s_blocked.store(false, std::memory_order_relaxed);
            return;
        }

        uint64_t camHitLoc = 0;
        uint64_t camHitObj = 0;
        Vector3  camHit{};
        bool     camHitValid = false;
        if (s_camRayId) {
            const bool camMissed = !RayHit(s_camRayId);
            camHitLoc = engine::raycast::HitLocator(s_camRayId);
            if (!camMissed && camHitLoc) {
                camHitValid = ReadLocatorPos(camHitLoc, camHit);
                camHitObj = RAYCAST::WAIT_GET_OBJECT(s_camRayId);
            }
        }

        bool    blocked = false;
        Vector3 blockPos{};
        float   blockMiss = 0.0f;
        float   blockDist = 0.0f;
        if (s_barrelRayId && s_barrelPending) {
            const bool barrelMissed = !RayHit(s_barrelRayId);
            if (!barrelMissed) {
                if (const uint64_t loc = engine::raycast::HitLocator(s_barrelRayId)) {
                    Vector3 q;
                    if (ReadLocatorPos(loc, q)) {
                        const uint64_t hitObj =
                            RAYCAST::WAIT_GET_OBJECT(s_barrelRayId);
                        blockMiss = Dist(q, s_barrelTarget);
                        const bool sameObject = hitObj && hitObj == s_targetObj;
                        if (!sameObject && blockMiss > kAlignTolerance) {
                            blocked = true;
                            blockPos = q;
                            const Vector3 back = s_barrelFrom - q;
                            blockDist= Dist(s_barrelFrom, q);
                            if (blockDist > 1e-3f) {
                                s_lastBlockPos = q;
                                s_lastBlockDir = back / blockDist;
                                s_lastBlockValid = true;
                            }
                        }
                    }
                }
            }
        }

        const bool wasBlocked = s_blocked.exchange(blocked, std::memory_order_relaxed);
        if (wasBlocked != blocked) {
            if (blocked) {
                TO1_LOG("[BARREL] BLOCKED  ray origin=r-hand (%.2f %.2f %.2f) stopped at "
                        "(%.2f %.2f %.2f), %.2fm short of camera hit (%.2f %.2f %.2f)\n",
                    s_barrelFrom.x, s_barrelFrom.y, s_barrelFrom.z,
                    blockPos.x, blockPos.y, blockPos.z, blockMiss,
                    s_barrelTarget.x, s_barrelTarget.y, s_barrelTarget.z);
            }
            else {
                TO1_LOG("[BARREL] clear\n");
            }
        }

        const float dt = TIME::GET_DELTA_TIME();
        if (blocked) {
            if (!s_xActive || Dist(blockPos, s_xSmoothed) > kXSnapDist) {
                s_xSmoothed = blockPos;
            } else {
                const float a = 1.0f - std::exp(-dt / kXSmoothTau);
                s_xSmoothed = s_xSmoothed + (blockPos - s_xSmoothed) * a;
            }
            s_xActive = true;
            s_xHold = kXHoldTime;
            s_xBlockDist = blockDist;
        } else if (s_xActive) {
            s_xHold -= dt;
            if (s_xHold <= 0.0f)
                s_xActive = false;
        }

        bool    wantOverride = false;
        Vector2 overrideS{};
        if (s_xActive) {
            Vector2 s;
            if (WorldToScreen(s_xSmoothed, s) &&
                s_xBlockDist <= kMinBlockDistanceDrawMarker) {
                const net::gui2::ReticleMode mode = net::gui2::GetReticleMode();
                if (mode == net::gui2::ReticleMode::MovingReticle) {
                    EnsureReticleHook();
                    EnsureReticleNodeHooks();
                    if (ReticleHookInstalled()) {
                        wantOverride = true;
                        overrideS = s;
                    }
                }
#ifdef TO1_DEBUG
                if (g_drawDebug) {
                    constexpr float kXScale = 1.2f;
                    const vec2 sz = DebugDrawCommon::GetTextWidthHeight("X", kXScale);
                    DebugDrawCommon::DrawTextPrintV(s.x - sz.x * 0.5f, s.y - sz.y * 0.5f,
                        kXScale, kColBlocked, "X - %.2f", s_xBlockDist);
                }
                else
#endif
                if (mode == net::gui2::ReticleMode::MarkerWidget) {
                    constexpr float kXScale = 1.2f;
                    const vec2 sz = DebugDrawCommon::GetTextWidthHeight("X", kXScale);
                    DebugDrawCommon::DrawTextPrintV(s.x - sz.x * 0.5f, s.y - sz.y * 0.5f,
                        kXScale, kColBlocked, "X");
                }
            }
        }
        UpdateReticleBlend(dt, wantOverride, overrideS);
        UpdateReticleGrey(s_xActive &&
            net::gui2::GetReticleMode() == net::gui2::ReticleMode::GreyReticle);

#ifdef TO1_DEBUG
        if (g_drawDebug) {
            Vector2 s;
            if (camHitValid && WorldToScreen(camHit, s))
                DrawMarker2D(s, 3.0f, kColTarget);
            if (camHitValid)
                engine::debugdraw::Line(s_barrelFrom, s_barrelTarget,
                    blocked ? kColBlocked : kColClear);
            const char* status = blocked ? "<color=red>BARREL BLOCKED</color>"
                                         : "<color=green>BARREL CLEAR</color>";
            DebugDrawCommon::DrawTextPrintV(600.0f, 420.0f, 0.8f,
                blocked ? kColBlocked : kColClear, "%s", status);
            if (blocked)
                DebugDrawCommon::DrawTextPrintV(600.0f, 440.0f, 0.7f, kColBlocked,
                    "miss %.2fm", blockMiss);
            DebugDrawCommon::DrawTextPrintV(600.0f, 460.0f, 0.7f, kColTarget,
                "origin r-hand (%.2f %.2f %.2f)",
                s_barrelFrom.x, s_barrelFrom.y, s_barrelFrom.z);
            if (const uint64_t surfSid = engine::meshray::LastSurfaceSid()) {
                const std::string surf =
                    NdGameSdk::Sidbase::StringIdToStringInternal(surfSid);
                DebugDrawCommon::DrawTextPrintV(600.0f, 480.0f, 0.7f, kColTarget,
                    "surface %s", surf.c_str());
            }
            else if (engine::meshray::LastHitValid()) {
                DebugDrawCommon::DrawTextPrintV(600.0f, 480.0f, 0.7f, kColTarget,
                    "surface <passthrough>");
            }
        }
#endif

        s_camRayId = 0;
        const uint64_t camFrom = RAYCAST::CAMERA_THROUGH_RETICLE_LOCATOR();
        if (camFrom) {
            const uint64_t fwd = MEMORY::ALLOC_VECTOR({ 0.0f, 0.0f, kCamRayLength });
            const uint64_t camTo = fwd ? LOCATOR::OFFSET_LOCATOR(camFrom, fwd) : 0;
            if (camTo)
                s_camRayId = engine::raycast::KickRaycast(camFrom, camTo,
                    SID("player"), engine::raycast::kMaskShot);
#ifdef TO1_DEBUG
            if (g_drawDebug && camHitValid) {
                Vector3 camPos{};
                if (ReadLocatorPos(camFrom, camPos)) {
                    const Vector3 d = camHit - camPos;
                    const float len = engine::math::Length(&d.x);
                    if (len > 0.1f)
                        engine::meshray::Kick(camPos, camHit + d / len * 0.5f);
                }
            }
#endif
        }

        s_barrelRayId = 0;
        s_barrelPending = false;
        s_targetObj = 0;
        if (camHitValid && camHitLoc) {
            Vector3 castFromPos{};
            const uint64_t castFrom = RightHandLocator(castFromPos);
            if (castFrom) {
                s_barrelRayId = engine::raycast::KickRaycast(castFrom, camHitLoc,
                    SID("player"), engine::raycast::kMaskShot);
                if (s_barrelRayId) {
                    s_barrelPending = true;
                    s_barrelFrom = castFromPos;
                    s_barrelTarget = camHit;
                    s_targetObj = camHitObj;
                }
            }
        }
    }

    } // namespace detail

    bool ShotBlocked() { return detail::ShotBlocked(); }

} // namespace gameplay::barrelcheck
