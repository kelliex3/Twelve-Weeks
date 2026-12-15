// The SfxProcess joint fallback and the engine spawn-cull logger of clipfx
// (ext clipfx.c install_sfx_joint_fallback / the cull tap). Split from
// clipfx.cpp: each owns its hook state.

#include "clipfx-hooks.hpp"

#include "clipfx-core.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "net/audio/world/voipspike.hpp"
#include "log.hpp"

#include <windows.h>
#include <safetyhook.hpp>

#include <atomic>
#include <cstdint>
#include <cstring>

namespace engine::clipfx {

    namespace {

        namespace core = engine::clipfx::core;

        std::atomic<bool> g_sjfTried{ false };
        std::atomic<bool> g_sjfBuildOk{ false };
        SafetyHookMid     g_sjfHook;

    } // namespace

    // ---- SfxProcess joint fallback owner (ext clipfx.c) ------------------------


    bool SjfBuildOk() noexcept
    {
        return engine::scan::Pinned(Patterns::ClipfxSjfSite, core::kSjfSiteRva)
            && engine::scan::Pinned(Patterns::ClipfxSjfLocator, core::kSjfLocatorRva)
            && engine::scan::Pinned(Patterns::ClipfxSjfOwner, addresses::kClipfxSjfOwner)
            && engine::scan::Pinned(Patterns::ClipfxSjfMode, addresses::kClipfxSjfMode)
            && engine::scan::Pinned(Patterns::ClipfxSjfMode2, addresses::kClipfxSjfMode2);
    }

    bool SjfOptedOut() noexcept
    {
        static int cache = -1;
        static uint64_t at = 0;
        const uint64_t now = ::engine::frame::Ms();
        if (cache < 0 || now - at > core::kSidecarMs) {
            at = now;
            cache = engine::exe_side::Exists("t2r-sfx-joint-fallback-off.txt") ? 1 : 0;
        }
        return cache != 0;
    }

    void SjfFallback(SafetyHookContext& ctx)
    {
        if (!g_sjfBuildOk.load(std::memory_order_acquire))
            return;
        const uintptr_t proc = ctx.rbx;
        if (!engine::ptr::Readable(proc + core::kSjfModeOffset, 4)
            || !engine::ptr::Writable(proc + core::kSjfModeOffset, 4)
            || !engine::ptr::Readable(proc + core::kSjfOwnerHandleOffset, 8))
            return;
        const uint32_t mode = *reinterpret_cast<const uint32_t*>(proc + core::kSjfModeOffset);
        const uintptr_t ownerHandle =
            *reinterpret_cast<const uintptr_t*>(proc + core::kSjfOwnerHandleOffset);
        const bool ownerValid = ownerHandle != 0
            && engine::ptr::Readable(ownerHandle + core::kSjfOwnerObjectOffset, 8);
        // r15 holds the engine's boolean lookup result in its low byte (r15b),
        // tested by the pinned `test r15b,r15b / je`: non-zero = the joint was
        // NOT found (take the mode-1 locator path), zero = keep the joint position.
        constexpr uintptr_t kBoolByte = 0xff;
        const bool jointFound = (ctx.r15 & kBoolByte) == 0;
        if (!core::ShouldJointFallback(mode, jointFound, ownerValid, true, SjfOptedOut()))
            return;
        *reinterpret_cast<uint32_t*>(proc + core::kSjfModeOffset) = core::kSjfModeOwner;
        ctx.rdi = *reinterpret_cast<const uintptr_t*>(ownerHandle + core::kSjfOwnerObjectOffset);
        ctx.rip = reinterpret_cast<uintptr_t>(engine::exe::Bytes()) + core::kSjfLocatorRva;
    }

    void InstallSfxJointFallback()
    {
        if (g_sjfTried.exchange(true, std::memory_order_acq_rel))
            return;
        uint8_t* exe = engine::exe::Bytes();
        if (!exe || !SjfBuildOk()) {
            TO1_LOG("[CLIPFX] SfxProcess joint-lookup bytes differ - fallback not installed\n");
            return;
        }
        if (SjfOptedOut()) {
            TO1_LOG("[CLIPFX] SfxProcess joint fallback off (t2r-sfx-joint-fallback-off.txt)\n");
            return;
        }
        try {
            g_sjfHook = safetyhook::create_mid(exe + core::kSjfSiteRva, &SjfFallback);
        }
        catch (...) {
            TO1_LOG("[CLIPFX] SfxProcess mid hook threw - fallback not installed\n");
            return;
        }
        if (!g_sjfHook) {
            TO1_LOG("[CLIPFX] SfxProcess mid hook failed - fallback not installed\n");
            return;
        }
        g_sjfBuildOk.store(true, std::memory_order_release);
        TO1_LOG("[CLIPFX] SfxProcess joint fallback at exe+%llx (safetyhook mid; mode 1 at "
                "the owner's locator)\n", static_cast<unsigned long long>(core::kSjfSiteRva));
    }

    SafetyHookInline g_cullHook;
    void CullLogWatch(void* mgr, uint32_t code, const char* params, uint64_t flags,
                      float value, float limit)
    {
        net::audio::voipspike::CullTap(code, reinterpret_cast<const uint8_t*>(params), value,
                                       limit);
        if (g_cullHook)
            g_cullHook.fastcall<void>(mgr, code, params, flags, value, limit);
    }

    void InstallCullLogger()
    {
        static bool tried = false;
        if (tried) return;
        tried = true;
        uint8_t* exe = engine::exe::Bytes();
        if (!exe) return;
        try {
            g_cullHook = safetyhook::create_inline(exe + addresses::kClipfxCullLogger,
                reinterpret_cast<void*>(&CullLogWatch));
        } catch (...) {
            TO1_LOG("[CLIPFX] cull logger inline hook threw - voipspike cull tap not installed\n");
            return;
        }
        if (!g_cullHook) {
            TO1_LOG("[CLIPFX] cull logger inline hook failed - voipspike cull tap not installed\n");
            return;
        }
        TO1_LOG("[CLIPFX] cull logger exe+%llx watched (safetyhook inline) - voipspike cull tap "
                "installed\n", static_cast<unsigned long long>(addresses::kClipfxCullLogger));
    }

} // namespace engine::clipfx
