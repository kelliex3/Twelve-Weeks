#include "net/match/player/net-player.hpp"
#include "net/match/player/net-player-internal.hpp"
#include "net/match/flow/match.hpp"
#include "net-engine.hpp"
#include "net-patches.hpp"
#include "anim.hpp"        // NetClearRemoteAnim -- the clear-then-kill lifetime contract
#include "net-hooks.hpp"  // SetDeathBlowVictim -- lets the death blow past the damage hooks
#include <gameplay/melee/melee.hpp>   // NotifyPuppetGone -- tear down an execution before the process dies
#include "net-matchmaking.hpp"
#include "net-gui2.hpp"
#include "net-debug.hpp"
#include "net-replication.hpp"
#include "net-common.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/types/process.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/character/armor-rig.hpp"
#include "net/social/clan/clanperk.hpp"
#include "net/ui/customize/customize-compose.hpp"
#include "net/online/session/net-session.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>
#include <array>
#include <limits>
#include <format>
#include <string>
#include <random>
#include <cstring>
#include <gameplay/loadout/purchase.hpp>
#include <gameplay/loadout/loadout.hpp>

#undef max


// Death blow + dying tick + runtime reset (split of the former single TU).

namespace {
    using namespace net::match::npdetail;

    // ---- RAGDOLL HANDOFF, engine side ----------------------------------------------
    // Field offsets live in engine::types (NpcRagdoll / RagdollComposite /
    // RagdollCtrl), the call targets in engine::addresses; only the timings stay here.
    using PhysicalizeRagdollFn = char(__fastcall*)(uintptr_t npc, uint8_t full, uint64_t settings,
        uintptr_t unused, char noCollide);
    using RagdollSetOnFn = int64_t(__fastcall*)(uintptr_t ctrl, char on);

    static constexpr float kRagdollDelaySec = 0.05f;
    static constexpr uint64_t kRagdollForceMs = 400;
    static constexpr uint64_t kDeathSecondChanceMs = 1200;   // try npc-die after this
    static constexpr uint64_t kDeathGiveUpMs = 4000;   // destroy the body after this
}

void NetPlayer::Die()
{
    if (isLocal || dead) return;
    dead = true;                       // gate replication even if the NPC is already gone
    dyingSinceMs = engine::frame::Ms();   // stamped here so TickDeath's ladder always has a clock

    if (!spawned || !npcSid || !ENTITY::DOES_EXIST(npcSid)) {
        NetClearRemoteAnim(netSlot, /*dropLastGood=*/false);
        animDetached = true;
        npcSid = 0;
        spawned = false;
        return;
    }

    NetFreezePuppetOverlays(netSlot);

    const uintptr_t target = static_cast<uintptr_t>(DcManager::LookupObject(npcSid));
    const uintptr_t local = NetPlayers::LocalPtr();

    if (!target || !local) {
        TO1_LOG("[NetPlayer] slot %d (\"%s\") death blow unavailable -- destroying puppet\n",
            netSlot, name);
        NetClearRemoteAnim(netSlot);
        animDetached = true;
        ENTITY::KILL_ENTITY(npcSid);
        npcSid = 0;
        spawned = false;
        return;
    }

    DC::Call<"npc-set-ragdoll-allowed">(npcSid, 1ull, 0ull);

    if (const uintptr_t npNow = Ptr())
        reinterpret_cast<engine::types::NpcRagdoll*>(npNow)->delay = kRagdollDelaySec;

    uint64_t weapon = net::engine::GetPlayerWeaponId(local);
    if (!weapon) weapon = SID("pistol-beretta");

    net::hooks::SetDeathBlowVictim(target);
    const bool applied = net::engine::FireAttack(target, local, weapon, 0, 1.0e6f);
    net::hooks::SetDeathBlowVictim(0);

    lastSyncedHealth = 0.0f;
    ledger.Reset();

    dying = true;
    triedNpcKill = false;
    animDetached = false;

    TO1_LOG("[NetPlayer] slot %d (\"%s\") death blow: fire=%d, sid=0x%016llX\n",
        netSlot, name, applied ? 1 : 0, static_cast<unsigned long long>(npcSid));
}

void NetPlayer::TickDeath()
{
    if (!dead) return;
    if (EngineReleasing()) return;   // the engine is running this death; stay out of it entirely

    if (!npcSid || !ENTITY::DOES_EXIST(npcSid)) {
        if (!animDetached) { NetClearRemoteAnim(netSlot, /*dropLastGood=*/false); animDetached = true; }
        dying = false;
        return;
    }

    const uint64_t  elapsed = engine::frame::Ms() - dyingSinceMs;
    const uintptr_t np = Ptr();
    const auto* rdp  = np ? reinterpret_cast<const engine::types::NpcRagdoll*>(np) : nullptr;
    const auto* comp = rdp && rdp->composite
        ? reinterpret_cast<const engine::types::RagdollComposite*>(rdp->composite) : nullptr;
    const auto* ctrl = comp && comp->ctrl
        ? reinterpret_cast<const engine::types::RagdollCtrl*>(comp->ctrl) : nullptr;
    const uint32_t  motion = comp ? comp->motionType : 0u;
    const bool ragdollLive = (motion == engine::types::kMotionPhysicsDriven);

    if (dying && ENTITY::IS_DEAD(npcSid) != 0) {
        dying = false;
        TO1_LOG("[NetPlayer] slot %d (\"%s\") death latched in %llums -- corpse: allowed=%d "
            "comp=%p motion=%u ctrlOn=%d delay=%.2f\n",
            netSlot, name, static_cast<unsigned long long>(elapsed),
            (rdp && rdp->allowedFlags.allowed) ? 1 : 0,
            reinterpret_cast<const void*>(comp), motion,
            ctrl ? static_cast<int>(ctrl->flags.on) : -1,
            rdp ? rdp->delay : 0.0f);
    }

    if (!animDetached) {
        if (!ragdollLive && np) {
            DC::Call<"npc-set-ragdoll-allowed">(npcSid, 1ull, 0ull);
            if (!dying && elapsed > kRagdollForceMs) {
                if (ctrl && ctrl->flags.on)
                    reinterpret_cast<RagdollSetOnFn>(g_base + engine::addresses::kRagdollSetOn)(
                        reinterpret_cast<uintptr_t>(comp->ctrl), 0);
                const char rc = reinterpret_cast<PhysicalizeRagdollFn>(
                    g_base + engine::addresses::kPhysicalizeRagdoll)(np, 1, 0, 0, 0);
                TO1_LOG("[NetPlayer] slot %d (\"%s\") ragdoll did not take in %llums -- forced "
                    "PhysicalizeRagdoll rc=%d (motion was %u)\n",
                    netSlot, name, static_cast<unsigned long long>(elapsed),
                    static_cast<int>(rc), motion);
            }
        }

    }

    if (!dying) return;

    if (!triedNpcKill && elapsed > kDeathSecondChanceMs) {
        triedNpcKill = true;
        net::hooks::SetDeathBlowVictim(np);
        const uint64_t rc = DC::Call<"npc-die">(npcSid, 0ull, 0ull, 0ull, 0ull);
        net::hooks::SetDeathBlowVictim(0);
        TO1_LOG("[NetPlayer] slot %d (\"%s\") blow did not latch in %llums -- npc-die rc=%lld\n",
            netSlot, name, static_cast<unsigned long long>(elapsed),
            static_cast<long long>(rc));
        return;
    }

    if (elapsed > kDeathGiveUpMs) {
        dying = false;
        TO1_LOG("[NetPlayer] slot %d (\"%s\") never died in %llums -- destroying body\n",
            netSlot, name, static_cast<unsigned long long>(elapsed));
        NetClearRemoteAnim(netSlot);
        animDetached = true;
        ENTITY::KILL_ENTITY(npcSid);
        npcSid = 0;
        spawned = false;
    }
}

void NetPlayer::ResetRuntime()
{
    stateNew = {};
    stateOld = {};
    hasState = false;
    hasSequence = false;
    lastSequence = 0;
    interpTimer = 0.0f;
    interpDuration = 0.033f;
    lastPacketTime = 0.0f;
    announcedSpawn = false;
    dead = false;
    dying = false;
    triedNpcKill = false;
    animDetached = false;
    engineHold = EngineHold::None;
    lastSyncedHealth = -1.0f;
    ledger.Reset();
    puppetWeapon = 0;
    appliedTeamRel = -2;
    aimMarkActive = false;
    aimMarkAge = 0.0f;
    radarFade = 0.0f;
    pendingLaunchValid = false;
    memset(pendingLaunchVel, 0, sizeof(pendingLaunchVel));
    pendingLaunchAt = -1000.0f;
    for (int i = 0; i < kPingSamples; ++i) pingRing[i] = kPingUnknown;
    pingRingPos = 0;
    reportedPingMs = kPingUnknown;
}

void NetPlayer::RecordPing(uint32_t rttMs)
{
    pingRing[pingRingPos] = static_cast<uint16_t>((std::min)(rttMs, static_cast<uint32_t>(kPingUnknown - 1)));
    pingRingPos = (pingRingPos + 1) % kPingSamples;
}

int NetPlayer::PingMs() const
{
    uint16_t best = kPingUnknown;
    for (int i = 0; i < kPingSamples; ++i)
        best = (std::min)(best, pingRing[i]);
    return best == kPingUnknown ? -1 : static_cast<int>(best);
}

void NetPlayer::StopMelee() { net::engine::StopMeleeAction(UserSid()); }
void NetPlayer::ForceMelee(StringId64 actionSid) { net::engine::ForceMeleeAction(Ptr(), actionSid); }
