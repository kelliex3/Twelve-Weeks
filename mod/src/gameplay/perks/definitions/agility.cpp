#include "agility.hpp"
#include "../perk-registry.hpp"

#include "engine/core/memory/ptr.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/types/anim-layer.hpp"
#include "net-common.hpp"
#include "net-gui2.hpp"
#include "net-debug.hpp"

#include <safetyhook.hpp>

namespace gameplay {

    static constexpr float kCrouchSpeedMult = 1.3f;
    static constexpr float kClimbMult = 1.4f;
    static constexpr uint64_t kClimbWindowMs = 120;

    static SafetyHookInline s_hkPhaseUpdate, s_hkClamberPost, s_hkLedgePost;
    static volatile uint64_t s_climbStampMs = 0;
    static bool s_installed = false;

    static void __fastcall hk_ClamberPost(uintptr_t self, uintptr_t player)
    {
        s_climbStampMs = engine::frame::Ms();
        s_hkClamberPost.fastcall<void>(self, player);
    }

    static void __fastcall hk_LedgePost(uintptr_t self, uintptr_t player)
    {
        s_climbStampMs = engine::frame::Ms();
        s_hkLedgePost.fastcall<void>(self, player);
    }

    static void __fastcall hk_PhaseUpdate(uintptr_t inst, float dt, bool isTop, uintptr_t fx)
    {
        using GetBaseLayerFn = uintptr_t(__fastcall*)(uintptr_t);
        const auto getBaseLayer =
            engine::exe::Function<GetBaseLayerFn>(engine::addresses::kAnimGetBaseLayer);
        if (perks::IsActive(PerkId::AGILITY) && dt > 0.0f && engine::ptr::Plausible(inst) &&
            engine::frame::Ms() - s_climbStampMs <= kClimbWindowMs && getBaseLayer)
        {
            const uintptr_t pl = DcManager::LookupObject(SID("player"));
            const uintptr_t ac = pl && engine::ptr::Readable(pl, sizeof(engine::types::ProcessAnim))
                ? reinterpret_cast<uintptr_t>(
                      reinterpret_cast<const engine::types::ProcessAnim*>(pl)->anim)
                : 0;
            const uintptr_t base = ac ? getBaseLayer(ac) : 0;
            const auto* pi = reinterpret_cast<const engine::types::AnimPhaseInstance*>(inst);
            if (base && engine::ptr::Readable(pi, sizeof *pi)
                && pi->layer == reinterpret_cast<const engine::types::AnimLayerBase*>(base))
                dt *= kClimbMult;
        }
        s_hkPhaseUpdate.unsafe_fastcall<void>(inst, dt, isTop, fx);
    }

    void AgilityTick(float dt)
    {
        (void)dt;   // the registry owns the delta
        DC::Call<"player-set-motion-match-crouch-speed-multiplier/f">(kCrouchSpeedMult);
        
        if (s_installed) return;
        s_hkPhaseUpdate = safetyhook::create_inline(engine::exe::At(engine::addresses::kAgilityPhaseUpdate), reinterpret_cast<void*>(hk_PhaseUpdate));
        s_hkClamberPost = safetyhook::create_inline(engine::exe::At(engine::addresses::kAgilityClamberPost), reinterpret_cast<void*>(hk_ClamberPost));
        s_hkLedgePost = safetyhook::create_inline(engine::exe::At(engine::addresses::kAgilityLedgePost), reinterpret_cast<void*>(hk_LedgePost));
        s_installed = true;
        TO1_LOG("[agility] climb hooks installed\n");
    }

    void AgilityReset()
    {
        if (!s_installed) return;
        s_hkPhaseUpdate.reset();
        s_hkClamberPost.reset();
        s_hkLedgePost.reset();
        s_installed = false;
        s_climbStampMs = 0;
        TO1_LOG("[agility] climb hooks removed\n");
    }
}