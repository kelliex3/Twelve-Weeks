#include "first-aid-training.hpp"
#include "../perk-registry.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/ptr.hpp"
#include "net-common.hpp"
#include "net-gui2.hpp"
#include "net-debug.hpp"

#include <safetyhook.hpp>

namespace gameplay {

    static constexpr uint64_t kHealSpeedUpgrade = SID("health-kit-speed-increase");
    static constexpr float kHealSpeed = 2.5f; // 1.0 = stock

    static SafetyHookInline s_hkHasUpgrade{};
    static bool s_installed = false;

    static char __fastcall hk_HasUpgrade(uint64_t id, char noSuppressMask)
    {
        if (id == kHealSpeedUpgrade && perks::IsActive(PerkId::FIRSTAIDTRAINING)) {
            const uintptr_t at = engine::exe::GameModule() + engine::addresses::kHealthKitSpeedGlobal;
            if (engine::ptr::Writable(at, sizeof(float)))
                *reinterpret_cast<float*>(at) = kHealSpeed;
            return 1;
        }
        return s_hkHasUpgrade.unsafe_fastcall<char>(id, noSuppressMask);
    }

    void FirstAidTrainingTick(float dt)
    {
        (void)dt;   // the registry owns the delta
        if (s_installed) return;
        s_hkHasUpgrade = safetyhook::create_inline(
            engine::exe::At(engine::addresses::kHasUpgrade), reinterpret_cast<void*>(hk_HasUpgrade));
        s_installed = true;
        TO1_LOG("[firstaidtraining] heal speed hook installed\n");
    }

    void FirstAidTrainingReset()
    {
        if (!s_installed) return;
        s_hkHasUpgrade.reset();
        s_installed = false;
        TO1_LOG("[firstaidtraining] heal speed hook removed\n");
    }
}