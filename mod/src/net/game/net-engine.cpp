// ported from the net-side engine calls (ext netengine.c / netdirect.c)
//
// net-engine is NET policy, not engine surface: it is the net owners' typed
// doorway into the game's own processes (kill / state / melee / weapon calls),
// and it depends on net-side owners (NetPlayer, net sids, net-patches). Moving
// it under engine/ would invert that dependency -- engine/ must not know about
// net -- and would mix match policy with the engine's own binary views. The
// object layouts it reads live in engine/types/*.hpp, the RVAs in
// engine/core/exec/addresses.hpp, and this file stays in net/game.

#include "net-engine.hpp"
#include "net/match/player/net-player.hpp"
#include "net-patches.hpp"
#include "net-debug.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/types/attack-info.hpp"
#include "engine/types/melee.hpp"
#include "engine/types/process.hpp"
#include "engine/types/weapon.hpp"

namespace net::engine {

    using ::engine::types::AttackInfo;
    using ::engine::types::IkController;
    using ::engine::types::Player;
    using ::engine::types::PlayerAnimParamsView;
    using ::engine::types::PlayerBodyView;
    using ::engine::types::PlayerGunSideView;
    using ::engine::types::PlayerIkView;
    using ::engine::types::PlayerInventoryView;
    using ::engine::types::PlayerMeleeView;
    using ::engine::types::PlayerVTable;
    using ::engine::types::Process;
    using ::engine::types::WeaponList;
    using ::engine::types::WeaponView;

    const char* KillProcess(uintptr_t process)
    {
        static const auto fn =
            ::engine::exe::Function<const char* (__fastcall*)(uintptr_t)>(::engine::addresses::kProcKill);
        return fn(process);
    }

    void ForceMeleeAction(uintptr_t player, StringId64 sid)
    {
        if (!player) return;
        auto* pl = reinterpret_cast<PlayerMeleeView*>(player);
        const ::engine::types::MeleeController* ctrl = pl->meleeController;
        if (!ctrl || !ctrl->vtable || !ctrl->vtable->stopAction) return;
        reinterpret_cast<void(__fastcall*)(uintptr_t, uint64_t)>(ctrl->vtable->stopAction)(
            reinterpret_cast<uintptr_t>(ctrl), sid);
    }

    void StopMeleeAction(StringId64 entity)
    {
        StringId64 currentMeleeAction = MELEE::GET_CURRENT_MELEE_ACTION(entity);
        if (currentMeleeAction != 0)
            DC::Call<"stop-melee-action">(entity);
    }

    void RequestState(uintptr_t player, uintptr_t descriptor)
    {
        static const auto fn =
            ::engine::exe::Function<__int64(*)(uintptr_t, uintptr_t)>(::engine::addresses::kProcRequestState);
        fn(player, descriptor);
    }

    StringId64 GetPlayerWeaponId(uintptr_t playerPtr)
    {
        if (playerPtr == 0) return 0;

        const auto* pl = reinterpret_cast<const Player*>(playerPtr);
        const uintptr_t itemCtrl = pl->itemController;
        if (itemCtrl == 0) return 0;

        static const auto getWeapon =
            ::engine::exe::Function<uintptr_t(__fastcall*)(uintptr_t)>(::engine::addresses::kItemCtrlHeldWeapon);
        const uintptr_t weapon = getWeapon(itemCtrl);
        if (weapon == 0) return 0;

        char out[24];
        static const auto getWeaponId =
            ::engine::exe::Function<uintptr_t(__fastcall*)(uintptr_t, char*)>(::engine::addresses::kWeaponDefId);
        const uintptr_t result = getWeaponId(weapon, out);
        return *reinterpret_cast<uint64_t*>(result);
    }

    uintptr_t GetHeldFirearm(uintptr_t process)
    {
        if (!process) return 0;

        const auto* inv = reinterpret_cast<const PlayerInventoryView*>(process);
        const WeaponList* list = inv->weapons;
        if (!list) return 0;

        const uint32_t count = list->count;
        if (!count || count > 64) return 0;

        static const auto listGetAt =
            ::engine::exe::Function<uintptr_t(__fastcall*)(uintptr_t, int)>(::engine::addresses::kProcessListGetAt);
        static const auto asWeapon =
            ::engine::exe::Function<uintptr_t(__fastcall*)(uintptr_t)>(::engine::addresses::kHeldAsWeapon);
        static const auto isFirearm =
            ::engine::exe::Function<uintptr_t(__fastcall*)(uintptr_t)>(::engine::addresses::kWeaponIsFirearm);

        for (uint32_t i = 0; i < count; ++i) {
            const uintptr_t held = listGetAt(reinterpret_cast<uintptr_t>(list), static_cast<int>(i));
            if (!held) continue;
            const uintptr_t weapon = asWeapon(held);
            if (weapon && isFirearm(weapon)) return weapon;
        }
        return 0;
    }

    bool ArmLaunchVelocity(uintptr_t weapon, const float* vel3)
    {
        if (!weapon || !vel3) return false;

        float lenSq = 0.0f;
        for (int i = 0; i < 3; ++i) {
            if (!std::isfinite(vel3[i])) return false;
            lenSq += vel3[i] * vel3[i];
        }
        if (lenSq <= 0.0f) return false;

        auto* w = reinterpret_cast<WeaponView*>(weapon);
        for (int i = 0; i < 3; ++i)
            w->launchVelocity[i] = vel3[i];
        w->launchVelocity[3] = 0.0f;
        w->launchArmed = 1;
        return true;
    }

    void ApplyWeaponSkeleton(uintptr_t player)
    {
        if (!player) return;

        // applies player skeleton based on the weapon they are holding. 1 = ellie, 2 = abby
        struct WeaponSkeleton { StringId64 weaponSid; uint8_t skeleton; };
        static const WeaponSkeleton kTable[] = {
            // primaries
            { SID("rifle-vepr"),                 2 },  // Abby
            { SID("rifle-galil"),                2 },  // Abby
            { SID("rifle-remington-bolt"),       1 },  // Ellie
            { SID("rifle-mpx5"),                 1 },  // Ellie
            { SID("shotgun-remington-pump"),     1 },  // Ellie
            { SID("shotgun-baserri-over-under"), 2 },  // Abby
            { SID("bow-ellie"),                  1 },  // Ellie
            { SID("crossbow"),                   2 },  // Abby
            // secondaries
            { SID("pistol-beretta"),             1 },  // Ellie
            { SID("pistol-glock"),               2 },  // Abby
            { SID("pistol-revolver-taurus"),     1 },  // Ellie
            { SID("pistol-xcaliber"),            2 },  // Abby
        };

        StringId64 weapon = GetPlayerWeaponId(player);

        uint8_t skeleton = 0;   // default rig unless the held weapon overrides it
        for (const auto& e : kTable) {
            if (e.weaponSid == weapon) { skeleton = e.skeleton; break; }
        }

        reinterpret_cast<PlayerBodyView*>(player)->skeleton = skeleton; // NOTE: skel override hooks will probably interfere
    }

    StringId64 GetMeleeAction(uintptr_t playerPtr)
    {
        if (playerPtr == 0) return 0;
        const auto* pl = reinterpret_cast<const Player*>(playerPtr);
        const auto* vt = reinterpret_cast<const PlayerVTable*>(pl->process.vtable);
        if (!vt || !vt->getMeleeAction) return 0;
        const uintptr_t result =
            reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t)>(vt->getMeleeAction)(playerPtr);
        if (!result) return 0;

        static const auto getSymbol =
            ::engine::exe::Function<uintptr_t(__fastcall*)(uintptr_t)>(::engine::addresses::kSymbolOf);
        return *reinterpret_cast<uint64_t*>(getSymbol(result));
    }

    bool FireAttack(uintptr_t target, uintptr_t attacker, uint64_t weapon, uint64_t ammo, float damage, bool headshot)
    {
        if (!target || !attacker) return false;

        static const auto ctor =
            ::engine::exe::Function<uintptr_t(__fastcall*)(uintptr_t, int)>(::engine::addresses::kAttackInfoCtor);
        static const auto fire =
            ::engine::exe::Function<uint8_t(__fastcall*)(uintptr_t, uintptr_t)>(::engine::addresses::kAttackInfoFire);

        auto* ai = reinterpret_cast<AttackInfo*>(calloc(1, ::engine::types::kAttackInfoBytes));
        ctor(reinterpret_cast<uintptr_t>(ai), 0);  // 0 = bullet

        const auto* att = reinterpret_cast<const Process*>(attacker);
        ai->attackerHandle = att->handleSlot;          // attacker handle
        ai->attackerInstance = att->id;                // attacker instance
        ai->weapon = weapon;
        ai->ammo = ammo;
        ai->damage = damage;
        memcpy(ai->targetXform, reinterpret_cast<void*>(target + 256), sizeof ai->targetXform);
        memcpy(ai->targetXform2, reinterpret_cast<void*>(target + 256), sizeof ai->targetXform2);
        memcpy(ai->attackerXform, reinterpret_cast<void*>(attacker + 256), sizeof ai->attackerXform);
        ai->projectileType = 1;                         // projectile type
        ai->weapon2 = weapon;
        ai->hitFlags.raw = headshot ? 0x01 : 0x00;

        uint8_t result = 0;
        __try { result = fire(reinterpret_cast<uintptr_t>(ai), target); }
        __except (EXCEPTION_EXECUTE_HANDLER) {}

        free(ai);
        return result != 0;
    }

    // Fix for puppet weapon in hands

    float GetWeaponIkFade(uintptr_t player)
    {
        if (!player) return 0.0f;
        const IkController* ctrl = reinterpret_cast<PlayerIkView*>(player)->ikController;
        if (!ctrl || !ctrl->vtable || !ctrl->vtable->getFade) return 0.0f;

        const float f =
            reinterpret_cast<float(__fastcall*)(uintptr_t)>(ctrl->vtable->getFade)(
                reinterpret_cast<uintptr_t>(ctrl));
        if (!(f > 0.0f)) return 0.0f;      // also rejects NaN
        return (f > 1.0f) ? 1.0f : f;
    }

    namespace {
        struct ProcessRef { uintptr_t handle; uint32_t instanceId; uint32_t pad; };

        using AttachFn = char(__fastcall*)(uintptr_t obj, const char* file, int line,
            const char* func, const ProcessRef* parent,
            StringId64 attachPoint, const float* offsetXform);

        StringId64 CurrentAttachPoint(uintptr_t obj)
        {
            if (!obj) return 0;
            static const auto getAp =
                ::engine::exe::Function<uint64_t * (__fastcall*)(uintptr_t, uint64_t*)>(::engine::addresses::kAttachPointOf);
            uint64_t sid = 0;
            getAp(obj, &sid);
            return sid;
        }
    }

    uintptr_t GetNpcWeapon(uintptr_t npc)
    {
        if (!npc) return 0;
        const auto* proc = reinterpret_cast<const Process*>(npc);
        const auto* vt = reinterpret_cast<const PlayerVTable*>(proc->vtable);
        if (!vt || !vt->getNpcWeapon) return 0;
        return reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t)>(vt->getNpcWeapon)(npc);
    }

    bool IsAimSideSwapped(uintptr_t player)
    {
        // Player::GunSide, DWORD at 0x4820. 1 = default, 0 = swapped.
        return player && reinterpret_cast<const PlayerGunSideView*>(player)->gunSide == 0;
    }

    bool AttachWeaponToCorrectHand(uintptr_t character, uint64_t weaponSid, bool mirrored)
    {
        if (!character || !weaponSid) return false;

        const uintptr_t weapon = GetNpcWeapon(character);
        if (!weapon) return false;

        static const auto getArmIndex =
            ::engine::exe::Function<bool(__fastcall*)(uint64_t, uintptr_t)>(::engine::addresses::kWeaponArmIndex);
        static const auto weaponAnimType =
            ::engine::exe::Function<uint32_t(__fastcall*)(uintptr_t)>(::engine::addresses::kWeaponAnimType);

        bool wantRight = getArmIndex(weaponSid, 0);

        if (mirrored && weaponAnimType(weapon) == 1)
            wantRight = !wantRight;

        const StringId64 want = wantRight ? SID("rightHand") : SID("leftHand");

        if (CurrentAttachPoint(weapon) == want) return true;

        const auto* proc = reinterpret_cast<const Process*>(character);
        const ProcessRef owner{ proc->handleSlot, proc->id, 0 };
        if (!owner.handle || !owner.instanceId) return false;

        alignas(16) static const float kIdentityXform[8] = { 0, 0, 0, 0, 0, 0, 0, 1.0f };

        static const auto attach = ::engine::exe::Function<AttachFn>(::engine::addresses::kWeaponAttach);
        const bool ok = attach(weapon, "", 0, "", &owner,
            want, kIdentityXform) != 0;
        if (!ok) {
            static uint32_t fails = 0;
            if ((fails++ % 120) == 0)
                TO1_LOG("[wpn] re-parent of %016llX to %s hand FAILED (%u)\n",
                    static_cast<unsigned long long>(weaponSid),
                    wantRight ? "right" : "left", fails);
        }
        return ok;
    }
}
