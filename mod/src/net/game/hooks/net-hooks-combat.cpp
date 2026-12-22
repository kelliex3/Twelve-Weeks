// net-hooks-combat.cpp - shot / fire / projectile / door / damage receive hooks
// (split from net-hooks.cpp; ext's proc, winmm and recv_hit owners).

#include "log.hpp"            // TO1_LOG must precede net-common.hpp -> engine/script.hpp
#include "net-hooks-internal.hpp"

#include "net/match/flow/match.hpp"
#include "net-engine.hpp"
#include "net-gui2.hpp"
#include "net/match/player/net-player.hpp"
#include "net-protocol.hpp"
#include "net-replication.hpp"
#include "net-matchmaking.hpp"
#include "net/online/session/net-session.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/math.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/types/anim-layer.hpp"
#include "engine/types/process.hpp"
#include "engine/types/weapon.hpp"

#include "gameplay/barrel-check.hpp"
#include "gameplay/melee/melee.hpp"
#include "gameplay/perks/bodyshield.hpp"
#include "net/match/weapons/exec-gore.hpp"

#include <cmath>
#include <cstring>

namespace net::hooks {

    namespace {

        using ::engine::types::AnimLeafResult;
        using ::engine::types::AttackInfo;
        using ::engine::types::FireArgsView;
        using ::engine::types::HandleSlot;
        using ::engine::types::HealthController;
        using ::engine::types::PlayerBodyView;
        using ::engine::types::Process;
        using ::engine::types::ProcessAnim;
        using ::engine::types::WeaponView;

        constexpr float kPendingLaunchTtlSec = 1.0f;

        float Length3(const float* v)
        {
            return ::engine::math::Length(v);
        }

        SafetyHookMid g_hkShot;
        void hk_Shot(SafetyHookContext& ctx)
        {
            uintptr_t weapon = ctx.rdi;
            uintptr_t fireArgs = ctx.r14;
            if (!weapon || !fireArgs || !net::session::IsConnected()) return;

            uintptr_t local = NetPlayers::LocalPtr();
            if (!local) return;
            if (reinterpret_cast<FireArgsView*>(fireArgs)->ownerInstance !=
                reinterpret_cast<Process*>(local)->id)
                return;   // not our shot (e.g. a remote puppet re-firing)

            // The exec-gore producer learns the held weapon SID here (weapon+0x840,
            // guarded in NoteShot); the paired schedule supplies shot timing on its own.
            net::match::exec_gore::NoteShot(weapon);

            FireShotEvent evt{ 0 };
            // note: evt.ori and evt.org are never read back so its fine to pass a "dummy" empty event over the network. in the future, should anyone read back evt.ori and evt.org,
            // ShotBlocked should also set the ori/org correctly to the blocked shot data.
            // evt.launchVel IS read back: a zeroed one means "no charge latch", which is the correct
            // thing to replicate for a blocked shot.
            if (gameplay::barrelcheck::ShotBlocked()) {
                TO1_LOG("[BARREL] local shot while blocked -> NEVT_FIRE_SHOT dummy zeroed\n");
            }
            else {
                auto* w = reinterpret_cast<WeaponView*>(weapon);
                memcpy(evt.ori, w->launchOrigin, sizeof(evt.ori));
                memcpy(evt.org, w->launchDir, sizeof(evt.org));

                if (w->launchArmed) {
                    float launchVel[4];
                    memcpy(launchVel, w->launchVelocity, sizeof(launchVel));
                    if (::engine::math::IsFinite(launchVel[0]) && ::engine::math::IsFinite(launchVel[1]) &&
                        ::engine::math::IsFinite(launchVel[2]))
                        memcpy(evt.launchVel, launchVel, sizeof(evt.launchVel));
                }
            }

            net::session::SendEvent(NEVT_FIRE_SHOT, evt);
            // The shot-ray producer is near_miss::Tick(), not this hook: ext's ImmSraySendTick
            // detects a shot from the held gun's clip going down, so it must not double-fire on
            // this raw weapon hook (it would send a second 0xAF for every player shot).
            TO1_LOG("[FIRE] captured local shot -> broadcast NEVT_FIRE_SHOT\n");
        }

        SafetyHookMid g_hkFireCue;
        volatile long g_dFireCue = 0;   // shots where we forced the player cue
        void hk_FireCue(SafetyHookContext& ctx) // Allows npc puppets to play the player fire cue on their weapons, so that the player cue is heard on remote clients.
        {
            if (!net::session::IsConnected()) return;
            const uintptr_t slot = ctx.rbp - 0x50;   // stack slot holding the weapon holder
            if (slot < 0x10000) return;
            const uintptr_t holder = *reinterpret_cast<uintptr_t*>(slot);
            if (!detail::RemoteByPtr(holder)) return;   // not one of our puppets -> engine decides as normal

            ctx.rcx |= 1;   // cl = 1 -> "held by a Player" -> selects [settings+0x68], the player cue

            const long n = _InterlockedIncrement(&g_dFireCue);
            if (n == 1 || (n % 50) == 0)
                TO1_LOG("[FIRE] forced player fire cue on puppet weapon (%ld shots)\n", n);
        }

        SafetyHookInline g_hkProjectileThrow;
        bool __fastcall hk_ProjectileThrow(uintptr_t player, uintptr_t weapon,
            uintptr_t fromPos, uintptr_t toPos,
            uintptr_t velocity)
        {
            uintptr_t local = NetPlayers::LocalPtr();
            if (local && player == local && net::session::IsRunning()) {
                float* f = reinterpret_cast<float*>(fromPos);
                float* t = reinterpret_cast<float*>(toPos);
                float* v = reinterpret_cast<float*>(velocity);

                ProjectileThrowEvent evt{};
                if (f) { evt.fromPos[0] = f[0]; evt.fromPos[1] = f[1]; evt.fromPos[2] = f[2]; }
                if (t) { evt.toPos[0] = t[0]; evt.toPos[1] = t[1]; evt.toPos[2] = t[2]; }
                if (v) { evt.vel[0] = v[0]; evt.vel[1] = v[1]; evt.vel[2] = v[2]; }
                evt.throwableSid = net::engine::GetPlayerWeaponId(local);
                net::session::SendEvent(NEVT_THROWPROJECTILE, evt);
                TO1_LOG("[NET] threw projectile %llx\n",
                    static_cast<unsigned long long>(evt.throwableSid));
            }
            return g_hkProjectileThrow.call<bool>(player, weapon, fromPos, toPos, velocity);
        }

        SafetyHookInline g_hkDoorOpen;
        void __fastcall hk_DoorOpen(uintptr_t a1, uintptr_t door, uint64_t animKey, char a4, float a5, float a6, float a7)
        {
            if (door && net::session::IsRunning()) {
                DoorOpenEvent evt{};
                evt.doorSid = reinterpret_cast<Process*>(door)->objectHandle;
                evt.stateSid = 0;
                if (evt.doorSid) {
                    uintptr_t player = reinterpret_cast<uintptr_t>(
                        reinterpret_cast<HandleSlot*>(a1)->process);
                    uintptr_t playerAn = player
                        ? reinterpret_cast<uintptr_t>(reinterpret_cast<ProcessAnim*>(player)->anim) : 0;
                    uintptr_t doorAn =
                        reinterpret_cast<uintptr_t>(reinterpret_cast<ProcessAnim*>(door)->anim);
                    if (playerAn && doorAn) {
                        static const auto remap = ::engine::exe::Function<void* (__fastcall*)(uintptr_t, uint64_t*, uint64_t)>(::engine::addresses::kAnimRemapLeaf);
                        static const auto lookup = ::engine::exe::Function<uintptr_t(__fastcall*)(uintptr_t, void*, uint64_t)>(::engine::addresses::kAnimLookupLeaf);
                        uint64_t leaf = 0;
                        remap(playerAn, &leaf, animKey);
                        if (leaf) {
                            alignas(16) uint8_t buf[32] = {};
                            if (auto* res = reinterpret_cast<AnimLeafResult*>(
                                    lookup(doorAn, buf, leaf));
                                res && res->state)
                                evt.stateSid = leaf;
                        }
                    }
                    TO1_LOG("[DOOR] open sid=%llx state=%llx%s\n",
                        static_cast<unsigned long long>(evt.doorSid),
                        static_cast<unsigned long long>(evt.stateSid),
                        evt.stateSid ? "" : "  (unresolved -> receiver default)");
                    net::session::SendEvent(NEVT_OPEN_DOOR, evt);
                }
            }
            g_hkDoorOpen.call<void>(a1, door, animKey, a4, a5, a6, a7);
        }

        SafetyHookInline g_hkShouldSprint;
        char __fastcall hk_ShouldSprint(uintptr_t sprintCtrl)
        {
            uintptr_t player = reinterpret_cast<uintptr_t>(reinterpret_cast<HandleSlot*>(sprintCtrl)->process);
            if (NetPlayer* p = detail::RemoteByPtr(player); p && p->hasState && p->State().isSprinting)
                return 1;
            return g_hkShouldSprint.call<char>(sprintCtrl);
        }

        SafetyHookInline g_hkBulletHit;
        void __fastcall hk_BulletHitVictim(uintptr_t ctx, uintptr_t victim, uintptr_t attackInfo, char flags)
        {
            if (detail::DeathBlowVictimIs(victim)) {
                g_hkBulletHit.fastcall<void>(ctx, victim, attackInfo, flags);
                return;
            }
            auto* ai = reinterpret_cast<AttackInfo*>(attackInfo);
            if (attackInfo && flags != 0 && gameplay::barrelcheck::ImpactBlocked(ctx)) {
                uintptr_t denyLocal = NetPlayers::LocalPtr();
                if (denyLocal && detail::AttackerFromAttackInfo(attackInfo) == denyLocal) {
                    TO1_LOG("[BARREL] DENIED impact victim=%llx dmg=%.1f weapon=%llx\n",
                        static_cast<unsigned long long>(victim),
                        ai->damage,
                        static_cast<unsigned long long>(ai->weapon));
                    gameplay::barrelcheck::NotifyDeniedImpact();
                    return;
                }
            }

            NetPlayer* puppet = (victim && net::session::IsConnected()) ? detail::RemoteByPtr(victim) : nullptr;
            if (puppet && puppet->EngineReleasing()) puppet = nullptr;

            bool predictedLethal = false;   // our ledger says this shot kills -> force it + draw the red reticle

            if (puppet && attackInfo) {
                uintptr_t local = NetPlayers::LocalPtr();

                // Resolve the attacker process from the AttackInfo's handle (+8) + instance id (+16).
                uintptr_t attackerObj = detail::AttackerFromAttackInfo(attackInfo);

                // Friendly fire
                const int ffMyTeam = net::matchmaking::MyTeam();
                const int ffVicTeam = net::match::Get().TeamOf(puppet->netSlot);
                const bool ffTeammate = (ffMyTeam >= 0 && ffVicTeam >= 0 && ffVicTeam == ffMyTeam);

                if (ffTeammate && local && attackerObj == local)
                    return;

                if (local && attackerObj == local && !ffTeammate &&
                    gameplay::melee::ExecutionTargetSlot() != puppet->netSlot) {
                    uint64_t weapon = ai->weapon;
                    uint64_t ammo = ai->ammo;
                    float    damage = ai->damage;

                    if (uint64_t heldWeapon = net::engine::GetPlayerWeaponId(local))
                        weapon = heldWeapon;

                    // headshot: AttackInfo+2484 == 0x9.
                    const bool headshot = ai->hitFlags.Headshot();
                    predictedLethal = detail::ReportLocalHitOnPuppet(*puppet, weapon, ammo, damage, headshot);
                }
            }

            if (puppet && puppet->npcSid) {
                if (attackInfo) {
                    auto* ai2 = reinterpret_cast<AttackInfo*>(attackInfo);
                    const float   realDamage = ai2->damage;
                    const uint8_t realFlags = ai2->hitFlags.raw;

                    ai2->damage = 0.0f; // puppet takes no damage, so never dies

                    if (predictedLethal)
                        ai2->hitFlags.predictedLethal = 1;

                    g_hkBulletHit.fastcall<void>(ctx, victim, attackInfo, flags); // -> reticle + FX, no death

                    ai2->hitFlags.raw = realFlags;
                    ai2->damage = realDamage;
                }
                return;
            }

            g_hkBulletHit.fastcall<void>(ctx, victim, attackInfo, flags);
        }

        NetPlayer* PuppetOwningHealth(uintptr_t health)
        {
            if (!health || !net::session::IsConnected()) return nullptr;
            for (NetPlayer& p : NetPlayers::Remotes()) {
                if (p.EngineReleasing()) continue;   // released: its damage must reach the engine
                const uintptr_t npc = p.Ptr();
                if (npc && reinterpret_cast<PlayerBodyView*>(npc)->health ==
                    reinterpret_cast<HealthController*>(health))
                    return &p;
            }
            return nullptr;
        }

        SafetyHookInline g_hkHealthApplyDamage;
        char __fastcall hk_HealthApplyDamage(uintptr_t health, float amount,
            char a3, char a4, char a5, char a6)
        {
            if (detail::DeathBlowHealthIs(health))
                return g_hkHealthApplyDamage.fastcall<char>(health, amount, a3, a4, a5, a6);

            const int executed = gameplay::melee::ExecutionTargetSlot();
            if (amount > 0.0f) {
                if (NetPlayer* puppet = PuppetOwningHealth(health)) {
                    if (puppet->netSlot == executed) {
                        TO1_LOG("[NET] blocked %.1f local damage to executed puppet \"%s\"\n",
                            amount, puppet->name);
                        amount = 0.0f;
                    }
                    else if (amount >= gameplay::melee::tuning::kMeleeDamageMax) {
                        TO1_LOG("[NET] blocked leaked finisher damage %.1f on puppet \"%s\"\n",
                            amount, puppet->name);
                        amount = 0.0f;
                        puppet->lastSyncedHealth = -1.0f;
                    }
                    else {
                        TO1_LOG("[NET] %.1f local health damage to puppet \"%s\" (exec slot %d)\n",
                            amount, puppet->name, executed);
                    }
                }
            }


            return g_hkHealthApplyDamage.fastcall<char>(health, amount, a3, a4, a5, a6);
        }

        SafetyHookMid g_hkWeapon_EmitProjectile;
        void hkWeapon_EmitProjectile(SafetyHookContext& ctx)
        {
            const uintptr_t weapon = ctx.rcx;
            const uintptr_t owner = ctx.rdx;
            if (weapon < 0x10000 || !net::session::IsConnected()) return;

            NetPlayer* shooter = detail::RemoteByPtr(owner);
            if (!shooter) {
                for (NetPlayer& p : NetPlayers::Remotes()) {
                    if (!p.pendingLaunchValid) continue;
                    if (net::engine::GetHeldFirearm(p.Ptr()) == weapon) { shooter = &p; break; }
                }
            }
            if (!shooter || !shooter->pendingLaunchValid) return;

            const float age = net::replication::NowSec() - shooter->pendingLaunchAt;
            shooter->pendingLaunchValid = false;
            if (age < 0.0f || age > kPendingLaunchTtlSec) {
                TO1_LOG("[FIRE] dropped stale launch velocity (age %.2fs) for %s\n",
                    age, shooter->DisplayName());
                return;
            }

            if (net::engine::ArmLaunchVelocity(weapon, shooter->pendingLaunchVel))
                TO1_LOG("[FIRE] armed %.2f m/s on %s puppet arrow\n",
                    Length3(shooter->pendingLaunchVel), shooter->DisplayName());
        }

        SafetyHookInline g_hkSpawnProjectile;
        void __fastcall hk_SpawnProjectile(uintptr_t weapon, uintptr_t spawnInfo, uintptr_t* outProcess)
        {
            g_hkSpawnProjectile.fastcall<void>(weapon, spawnInfo, outProcess);
            if (!weapon || !outProcess || !*outProcess) return;
            const uintptr_t local = NetPlayers::LocalPtr();
            if (local && reinterpret_cast<WeaponView*>(weapon)->ownerInstance ==
                reinterpret_cast<Process*>(local)->id)
                gameplay::barrelcheck::LatchProjectile(*outProcess);
        }

    } // namespace

    void InstallCombatHooks()
    {
        g_hkShot = safetyhook::create_mid(
            ::engine::exe::At(::engine::addresses::kHookShot), hk_Shot);
        g_hkWeapon_EmitProjectile = safetyhook::create_mid(
            ::engine::exe::At(::engine::addresses::kHookWeaponEmitProjectile), hkWeapon_EmitProjectile);
        g_hkSpawnProjectile = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookSpawnProjectile),
            reinterpret_cast<void*>(hk_SpawnProjectile));
        g_dFireCue = 0;
        g_hkFireCue = safetyhook::create_mid(
            ::engine::exe::At(::engine::addresses::kHookFireCue), hk_FireCue);
        g_hkProjectileThrow = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookProjectileThrow),
            reinterpret_cast<void*>(hk_ProjectileThrow));
        g_hkDoorOpen = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookDoorOpen),
            reinterpret_cast<void*>(hk_DoorOpen));
        g_hkShouldSprint = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookShouldSprint),
            reinterpret_cast<void*>(hk_ShouldSprint));
        g_hkBulletHit = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookBulletHit),
            reinterpret_cast<void*>(hk_BulletHitVictim));
        g_hkHealthApplyDamage = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookHealthApplyDamage),
            reinterpret_cast<void*>(hk_HealthApplyDamage));
    }

    void RemoveCombatHooks()
    {
        g_hkShot.reset();
        g_hkFireCue.reset();
        g_hkWeapon_EmitProjectile.reset();
        g_hkSpawnProjectile.reset();
        g_hkProjectileThrow.reset();
        g_hkDoorOpen.reset();
        g_hkShouldSprint.reset();
        g_hkBulletHit.reset();
        g_hkHealthApplyDamage.reset();
    }

} // namespace net::hooks
