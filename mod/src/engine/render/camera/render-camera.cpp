// ported from tools/ext/t2r-ext.c (InstallIntroCamHook / t2r_icam_thunk / icam_filter /
// rcam_capture / RcamGet / CamPosDir / SfxSpatial listener)

#include "engine/render/camera/render-camera.hpp"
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

        // The camera manager the engine reaches through the icam slot.
        constexpr uintptr_t kMainCamera  = 0x130;    // main view destination in the manager
        struct CameraManager {
            uint8_t reserved000[0x94];
            int     generation;              // +0x94
            uint8_t reserved098[kMainCamera - 0x98];
        };
        static_assert(offsetof(CameraManager, generation) == 0x94);

        // The ext writes a 15-byte prologue detour; our observer hooks the byte right
        // after it so it sees RDX = icam_filter's final camera when ext is loaded, or
        // RDX = the engine's blended location when it is not. We never touch f..f+15,
        // so installation order relative to ext does not matter.
        constexpr uintptr_t kExtDetourBytes = 15;
        constexpr uintptr_t kObserverRva = kRvaRcamSet + kExtDetourBytes;

        // Seqlock read attempts before giving up.
        constexpr int kGetTries = 4;

        std::atomic<uint32_t> g_seq{ 0 };   // even = stable, odd = write in progress
        float                 g_pos[3] = {};
        float                 g_fwd[3] = {};
        uint64_t              g_stampMs = 0;
        safetyhook::MidHook   g_hook;
        bool                  g_installed = false;

        // Render thread. Read-only: never modify dst or the camera block.
        void OnRenderCameraSet(SafetyHookContext& ctx)
        {
            if (!IsMainView(reinterpret_cast<void*>(ctx.rcx)))
                return;                         // main view only (ext rcam_capture)

            const auto* r = reinterpret_cast<const float*>(ctx.rdx);
            if (!r || !engine::ptr::Readable(r, 32))
                return;
            const float q[4] = { r[4], r[5], r[6], r[7] };
            if (!QuaternionOk(q) || !engine::math::Bounded3(r))
                return;

            float fwd[3];
            ForwardFromQuaternion(q, fwd);
            if (!engine::math::Finite3(fwd))
                return;

            // Seqlock publish.
            const uint32_t s = g_seq.load(std::memory_order_relaxed);
            g_seq.store(s + 1, std::memory_order_relaxed);
            std::atomic_thread_fence(std::memory_order_release);
            g_pos[0] = r[0]; g_pos[1] = r[1]; g_pos[2] = r[2];
            g_fwd[0] = fwd[0]; g_fwd[1] = fwd[1]; g_fwd[2] = fwd[2];
            g_stampMs = ::engine::frame::Ms();
            g_seq.store(s + 2, std::memory_order_release);
        }

    } // namespace

    // = ext IcamManager(): local player's camera manager, without the asserts.
    uint8_t* Manager()
    {
        uint8_t* const base = engine::exe::Bytes();
        if (!base)
            return nullptr;
        uint8_t* slot = *reinterpret_cast<uint8_t**>(base + addresses::kRenderCameraManagerSlot);
        const int gen = *reinterpret_cast<int*>(base + addresses::kRenderCameraManagerGen);
        if (!slot || !gen || !engine::ptr::Readable(slot, 16))
            return nullptr;
        auto* m = *reinterpret_cast<CameraManager**>(slot + 8);
        if (!m || !engine::ptr::Readable(m) || m->generation != gen)
            return nullptr;
        return reinterpret_cast<uint8_t*>(m);
    }

    bool IsMainView(const void* dst)
    {
        uint8_t* m = Manager();
        return m && dst == m + kMainCamera;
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
        const uint64_t now = ::engine::frame::Ms();
        for (int tries = 0; tries < kGetTries; ++tries) {
            const uint32_t s0 = g_seq.load(std::memory_order_acquire);
            if (s0 & 1)
                continue;
            const float p[3] = { g_pos[0], g_pos[1], g_pos[2] };
            const float f[3] = { g_fwd[0], g_fwd[1], g_fwd[2] };
            const uint64_t stamp = g_stampMs;
            if (s0 != g_seq.load(std::memory_order_acquire))
                continue;
            if (!Fresh(now, stamp))
                return false;
            pos[0] = p[0]; pos[1] = p[1]; pos[2] = p[2];
            fwd[0] = f[0]; fwd[1] = f[1]; fwd[2] = f[2];
            return true;
        }
        return false;
    }

    void Reset()
    {
        g_seq.store(0, std::memory_order_relaxed);
        g_pos[0] = g_pos[1] = g_pos[2] = 0.0f;
        g_fwd[0] = g_fwd[1] = g_fwd[2] = 0.0f;
        g_stampMs = 0;
    }

} // namespace engine::render_camera
