// net-hooks-shoulder.cpp - the shoulder-swap / pistol-hand / hip-camera owner
// (split from net-hooks.cpp).

#include "log.hpp"            // TO1_LOG must precede net-common.hpp -> engine/script.hpp
#include "net-hooks-internal.hpp"

#include "net/online/session/net-session.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/types/anim-layer.hpp"
#include "engine/types/process.hpp"
#include "engine/types/weapon.hpp"

namespace net::hooks {

    namespace {

        using ::engine::types::AimController;
        using ::engine::types::AnimParamBlob;
        using ::engine::types::HandleSlot;
        using ::engine::types::ItemController;
        using ::engine::types::Player;
        using ::engine::types::PlayerAnimParamsView;
        using ::engine::types::PlayerGunSideView;
        using ::engine::types::Process;
        using ::engine::types::WeaponView;

        const StringId64 leftHand = SID("leftHand");
        const StringId64 rightHand = SID("rightHand");

        volatile long g_pistolHandFix = 1;
        volatile long g_hipCameraFollowsSwap = 1;
        volatile long g_camSwapped = 0;

        uint8_t* AllocParamSlot(uintptr_t blob)
        {
            return ::engine::exe::Function<uint8_t* (__fastcall*)(uintptr_t)>(
                ::engine::addresses::kAnimParamAllocSlot)(blob);
        }

        void SetAnimParam(uintptr_t blob, uint64_t sid, void* slot)
        {
            ::engine::exe::Function<void(__fastcall*)(uintptr_t, uint64_t, void*)>(
                ::engine::addresses::kAnimParamSet)(blob, sid, slot);
        }

        void PushParam(AnimParamBlob* blob, uint64_t sid, uint8_t value)
        {
            uint8_t* slot = AllocParamSlot(reinterpret_cast<uintptr_t>(&blob->slotAlloc));
            uint64_t t = blob->paramHigh2;
            if (blob->paramHigh > t) t = blob->paramHigh;
            blob->paramHigh = t;
            if (slot) *slot = value;
            SetAnimParam(reinterpret_cast<uintptr_t>(blob), sid, slot);
        }

        void ApplyMirror(uintptr_t player, bool mirror)
        {
            ::engine::exe::Function<void(__fastcall*)(uintptr_t, char)>(
                ::engine::addresses::kPlayerSetMirrored)(player, static_cast<char>(mirror));
            ::engine::exe::Function<void(__fastcall*)(uintptr_t, char)>(
                ::engine::addresses::kPlayerSetMirrorCopies)(player, static_cast<char>(mirror));
            auto* blob = reinterpret_cast<AnimParamBlob*>(
                reinterpret_cast<PlayerAnimParamsView*>(player)->animParams);
            if (blob) {
                PushParam(blob, SID("MotionMatchMirror"), static_cast<uint8_t>(mirror));
                PushParam(blob, SID("MotionMatchForceRefresh"), 1);
            }
        }

        int       g_lastWantArm = -1;
        int       g_lastCommanded = -1;
        uintptr_t g_lastWeapon = 0;

        void ResetPistolHandState()
        {
            g_lastWantArm = -1; g_lastCommanded = -1; g_lastWeapon = 0;
        }

        uintptr_t HeldWeapon(uintptr_t player)
        {
            auto* ic = reinterpret_cast<ItemController*>(
                reinterpret_cast<Player*>(player)->itemController);
            return ic
                ? ::engine::exe::Function<uintptr_t(__fastcall*)(uintptr_t)>(
                      ::engine::addresses::kItemCtrlHeldWeapon)(reinterpret_cast<uintptr_t>(ic))
                : 0;
        }

        void ReassertPistolHand(uintptr_t player, bool mirrored)
        {
            if (!g_pistolHandFix) return;

            auto* ic = reinterpret_cast<ItemController*>(
                reinterpret_cast<Player*>(player)->itemController);
            if (!ic || !ic->owner) return;

            const uintptr_t weapon = HeldWeapon(player);
            if (!weapon) return;
            if (::engine::exe::Function<uint32_t(__fastcall*)(uintptr_t)>(
                    ::engine::addresses::kWeaponAnimType)(weapon) != 1) return; // pistols only

            const uintptr_t hA = ic->handle;
            const uint32_t  idA = ic->id;
            if (!hA || !idA || ic->valid < 0) return;
            const uintptr_t procA = reinterpret_cast<uintptr_t>(
                reinterpret_cast<HandleSlot*>(hA)->process);
            if (!procA || reinterpret_cast<Process*>(procA)->id != idA) return;

            const uint64_t wsid = reinterpret_cast<WeaponView*>(weapon)->artDefSid;
            const bool     baseRight =
                ::engine::exe::Function<bool(__fastcall*)(uint64_t, uintptr_t)>(
                    ::engine::addresses::kWeaponArmIndex)(wsid, 0);
            const uint32_t wantArm = static_cast<uint32_t>(mirrored ? !baseRight : baseRight);

            uint64_t cur = 0;
            ::engine::exe::Function<uint64_t* (__fastcall*)(uintptr_t, uint64_t*)>(
                ::engine::addresses::kAttachPointOf)(weapon, &cur);
            if (cur != leftHand && cur != rightHand) return;
            const uint32_t curArm = (cur == rightHand) ? 1u : 0u;

            const bool weaponChanged = (weapon != g_lastWeapon);
            const bool wantChanged = (g_lastWantArm != static_cast<int>(wantArm));
            const bool weOwnIt = (g_lastCommanded >= 0 &&
                curArm == static_cast<uint32_t>(g_lastCommanded));
            g_lastWeapon = weapon;
            g_lastWantArm = static_cast<int>(wantArm);

            if (curArm == wantArm) {
                g_lastCommanded = static_cast<int>(wantArm);
                return;
            }
            if (!weaponChanged && !wantChanged && !weOwnIt) {
                g_lastCommanded = -1;
                return;
            }

            ic->arm = static_cast<uint32_t>(curArm != ic->mirror);
            ::engine::exe::Function<void(__fastcall*)(uintptr_t, uint32_t)>(
                ::engine::addresses::kSwitchItemHand)(reinterpret_cast<uintptr_t>(ic), wantArm);
            g_lastCommanded = static_cast<int>(wantArm);
            TO1_LOG("[SHOULDER] pistol -> %s hand\n", wantArm ? "right" : "left");
        }

        SafetyHookInline g_hkStrafeShoulderOffset;
        float __fastcall hk_StrafeShoulderOffset(uintptr_t cam, const void* vec)
        {
            const float v = g_hkStrafeShoulderOffset.fastcall<float>(cam, vec);
            if (g_hipCameraFollowsSwap && g_camSwapped)
                return -v;
            return v;
        }

        SafetyHookInline g_hkTryShoulderSwap;

        char __fastcall hk_TryShoulderSwap(uintptr_t player)
        {
            uint8_t* aim = nullptr;
            uint8_t  saved = 0;
            if (net::session::IsRunning() && player) {
                if (auto* ac = reinterpret_cast<AimController*>(
                        reinterpret_cast<Player*>(player)->aimController)) {
                    aim = &ac->scopeZoomedIn;
                    saved = *aim;
                    *aim = 0;
                }
            }

            const char r = g_hkTryShoulderSwap.fastcall<char>(player);

            if (aim) *aim = saved;

            if (!net::session::IsRunning() || !player) {
                g_camSwapped = 0;
                if (player && g_lastCommanded >= 0)
                    ReassertPistolHand(player, false);
                return r;
            }

            const uintptr_t weapon = HeldWeapon(player);
            const uint32_t  gunSide = reinterpret_cast<PlayerGunSideView*>(player)->gunSide;
            const uint32_t  animTy = weapon
                ? ::engine::exe::Function<uint32_t(__fastcall*)(uintptr_t)>(
                      ::engine::addresses::kWeaponAnimType)(weapon) : 0;
            const bool want = (gunSide == 0) && (weapon == 0 || animTy != 8);

            // One source of truth for all three followers: mirror, pistol hand, hip camera.
            g_camSwapped = (gunSide == 0) ? 1 : 0;

            if (::engine::exe::Function<bool(__fastcall*)(uintptr_t)>(
                    ::engine::addresses::kPlayerIsMirrored)(player) != want)
                ApplyMirror(player, want);

            ReassertPistolHand(player, want);
            return r;
        }

    } // namespace

    void InstallShoulderHooks()
    {
        ResetPistolHandState();
        g_camSwapped = 0;
        g_hkTryShoulderSwap = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookTryShoulderSwap),
            reinterpret_cast<void*>(hk_TryShoulderSwap));
        g_hkStrafeShoulderOffset = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookStrafeShoulderOffset),
            reinterpret_cast<void*>(hk_StrafeShoulderOffset));
    }

    void RemoveShoulderHooks()
    {
        g_hkTryShoulderSwap.reset();
        g_hkStrafeShoulderOffset.reset();
        ResetPistolHandState();
        g_camSwapped = 0;
    }

} // namespace net::hooks
