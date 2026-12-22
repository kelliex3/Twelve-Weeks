// ported from tools/ext/t2r-ext.c (InstallIntroCamHook / t2r_icam_thunk / icam_filter /
// rcam_capture / RcamGet / CamPosDir / SfxSpatial listener)

#include "engine/render/camera/render-camera.hpp"
#include "sid/sid.hpp"
#include "engine/core/exec/exe.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"

#include <safetyhook.hpp>

#include <windows.h>

#include <atomic>
#include <cmath>
#include <cstring>

namespace engine::render_camera {

    namespace {

        // Pinned to the ext's exact RVAs (image base 0x140000000).
        constexpr uintptr_t kRvaRcamSet   = addresses::kRenderCameraSet;   // FUN_141477750
        constexpr uintptr_t kRvaCallSite  = addresses::kRenderCameraCallSite;   // lea rcx,[rdi+130h]; call FUN_141477750

        // The ext writes a 15-byte prologue detour; our observer hooks the byte right
        // after it so it sees RDX = icam_filter's final camera when ext is loaded, or
        // RDX = the engine's blended location when it is not. We never touch f..f+15,
        // so installation order relative to ext does not matter.
        constexpr uintptr_t kExtDetourBytes = 15;
        constexpr uintptr_t kObserverRva = kRvaRcamSet + kExtDetourBytes;

        // Seqlock read attempts before giving up.
        constexpr int kGetTries = 4;

        std::atomic<uint32_t> g_seq{ 0 };   // even = stable, odd = write in progress
        Vector3               g_pos{};
        Vector3               g_fwd{};
        uint64_t              g_stampMs = 0;
        safetyhook::MidHook   g_hook;
        bool                  g_installed = false;
        std::atomic<CameraFilter> g_filter{ nullptr };
        std::atomic<void*>    g_filterUser{ nullptr };

        // Render thread. Read-only: never modify dst or the camera block.
        void OnRenderCameraSet(SafetyHookContext& ctx)
        {
            if (!IsMainView(reinterpret_cast<void*>(ctx.rcx)))
                return;                         // main view only (ext rcam_capture)

            const auto* r = reinterpret_cast<const float*>(ctx.rdx);
            if (!r || !engine::ptr::Readable(r, 32))
                return;
            const Quaternion q{ r[4], r[5], r[6], r[7] };
            if (!QuaternionOk(&q.x) || !engine::math::Bounded3(r))
                return;

            Vector3 fwd;
            ForwardFromQuaternion(&q.x, &fwd.x);
            if (!engine::math::Finite3(&fwd.x))
                return;

            // The opt-in camera filter sees a copy and may write it back.
            if (const CameraFilter fn = g_filter.load(std::memory_order_acquire);
                fn && engine::flag::Absent("t2r-no-render-camera-filter.txt", 120)) {
                float loc[8];
                std::memcpy(loc, r, sizeof loc);
                fn(loc, g_filterUser.load(std::memory_order_relaxed));
                if (std::memcmp(loc, r, sizeof loc) != 0
                    && QuaternionOk(loc + 4) && engine::math::Bounded3(loc)
                    && engine::math::Finite3(loc + 4))
                    std::memcpy(const_cast<float*>(r), loc, sizeof loc);
            }

            // Seqlock publish.
            const uint32_t s = g_seq.load(std::memory_order_relaxed);
            g_seq.store(s + 1, std::memory_order_relaxed);
            std::atomic_thread_fence(std::memory_order_release);
            g_pos = Vector3{ r[0], r[1], r[2] };
            g_fwd = fwd;
            g_stampMs = engine::frame::Ms();
            g_seq.store(s + 2, std::memory_order_release);
        }

    } // namespace

    // = ext IcamManager(): local player's camera manager, without the asserts.
    IcamManager* Manager()
    {
        uint8_t* const base = engine::exe::Bytes();
        if (!base)
            return nullptr;
        auto* slot = *reinterpret_cast<IcamSlot**>(base + addresses::kRenderCameraManagerSlot);
        const int gen = *reinterpret_cast<int*>(base + addresses::kRenderCameraManagerGen);
        if (!slot || !gen || !engine::ptr::Readable(slot, sizeof *slot))
            return nullptr;
        IcamManager* m = slot->manager;
        if (!m || !engine::ptr::Readable(m) || m->generation != gen)
            return nullptr;
        return m;
    }

    bool IsMainView(const void* dst)
    {
        IcamManager* m = Manager();
        return m && dst == reinterpret_cast<const void*>(&m->mainCamera);
    }

    bool Install()
    {
        if (g_installed)
            return true;
        uint8_t* base = engine::exe::Bytes();
        if (!base)
            return false;

        // Stable build check: the call site is the same bytes ext verifies, and our
        // hook never patches it. (The callee prologue at f may already be ext's detour.)
        constexpr std::size_t kCallRel32At = 8;   // the operand inside the lea+call sequence
        if (!engine::scan::Pinned(Patterns::RenderCameraCallSite,
                reinterpret_cast<uintptr_t>(base) + kRvaCallSite)
            || !engine::scan::Rel32Targets(reinterpret_cast<uintptr_t>(base) + kRvaCallSite,
                   kCallRel32At, reinterpret_cast<uintptr_t>(base) + kRvaRcamSet)) {
            TO1_LOG("[RCAM] call-site signature mismatch at 0x%llx; render camera not hooked\n",
                static_cast<unsigned long long>(kRvaCallSite));
            return false;
        }

        g_hook = safetyhook::create_mid(
            reinterpret_cast<void*>(base + kObserverRva), OnRenderCameraSet);
        if (!g_hook) {
            TO1_LOG("[RCAM] observer hook failed at 0x%llx\n",
                static_cast<unsigned long long>(kObserverRva));
            return false;
        }
        g_installed = true;
        TO1_LOG("[RCAM] final render camera observer installed at 0x%llx\n",
            static_cast<unsigned long long>(kObserverRva));
        return true;
    }

    bool Get(float pos[3], float fwd[3])
    {
        if (!engine::flag::Absent("t2r-no-render-camera.txt"))
            return false;
        const uint64_t now = engine::frame::Ms();
        for (int tries = 0; tries < kGetTries; ++tries) {
            const uint32_t s0 = g_seq.load(std::memory_order_acquire);
            if (s0 & 1)
                continue;
            const Vector3 p = g_pos;
            const Vector3 f = g_fwd;
            const uint64_t stamp = g_stampMs;
            if (s0 != g_seq.load(std::memory_order_acquire))
                continue;
            if (!Fresh(now, stamp))
                return false;
            pos[0] = p.x; pos[1] = p.y; pos[2] = p.z;
            fwd[0] = f.x; fwd[1] = f.y; fwd[2] = f.z;
            return true;
        }
        return false;
    }

    void SetFilter(CameraFilter fn, void* user)
    {
        g_filterUser.store(user, std::memory_order_relaxed);
        g_filter.store(fn, std::memory_order_release);
    }

    void Reset()
    {
        g_seq.store(0, std::memory_order_relaxed);
        g_pos = Vector3{};
        g_fwd = Vector3{};
        g_stampMs = 0;
    }

} // namespace engine::render_camera
