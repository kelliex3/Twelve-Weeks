#include "net/match/flow/factionlook-core.hpp"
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
#include "engine/core/exec/addresses.hpp"
#include "engine/types/process.hpp"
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


// Puppet spawn / respawn / engine handoff (split of the former single TU).

namespace {
    using namespace net::match::npdetail;
}

static void ResolveLoadout(int slot, StringId64& primary, StringId64& secondary)
{
    primary = 0;
    secondary = SID("pistol-beretta");

    StringId64 mp = 0, ms = 0;
    if (net::matchmaking::SlotLoadout(slot, mp, ms)) {
        primary = mp; // 0 = that player chose no primary
        if (ms) secondary = ms;
    }
}

void NetPlayers::GiveLocalLoadout()
{
    // New life: bump the backpack hand-off's life token (ext g_spawnedFrame). GiveLocalLoadout
    // runs once per local life -- match start and every RespawnLocal -- so this is the mod's
    // equivalent of the ext's per-spawn give, and it lets the held-bag state be voided when the
    // body is replaced. See engine/backpack-prop.hpp.
    ::engine::backpack_prop::BumpLife();

    const StringId64 primary = net::gui2::PrimaryWeaponSid(); // 0 = no primary
    const int primaryStartingAmmo = net::gui2::PrimaryWeaponStartingAmmo();

    StringId64 secondary = net::gui2::SecondaryWeaponSid();
    const int secondaryStartingAmmo = net::gui2::SecondaryWeaponStartingAmmo();

    if (!secondary) secondary = SID("pistol-beretta");

    DC::Call<"player-remove-weapons">();
    ENTITY::KILL_ENTITY(DC::Call<"player-get-flashlight">());

    //weapons
    if (primary) PLAYER::GIVE_WEAPON(primary, primaryStartingAmmo, 0, 1);
    PLAYER::GIVE_WEAPON(secondary, secondaryStartingAmmo, 0, 1);

    //melee
    PLAYER::GIVE_WEAPON(SID("abby-unarmed"), 999, 0, 1);

    //consumables
    PLAYER::GIVE_WEAPON(SID("health-kit"), 0, 0, 1);
    PLAYER::SET_TOTAL_AMMO(SID("health-kit"), 0);

    //throwables
    PLAYER::GIVE_WEAPON(SID("smoke-bomb"), 0, 0, 1);
    PLAYER::SET_TOTAL_AMMO(SID("smoke-bomb"), 0);

    static auto GiveUpgrade = GameFn<void(__fastcall*)(uint64_t)>(0x0CB3060);
    GiveUpgrade(SID("long-gun-second-holster"));
    GiveUpgrade(SID("short-gun-second-holster"));

    if (gameplay::purchase::PurchasableOwned()) {
        const gameplay::weapons::View pw =
            gameplay::loadout::Selected(gameplay::weapons::Slot::Purchasable);
        if (pw.sid[0]) {
            const uint64_t ammo = static_cast<uint64_t>(gameplay::purchase::PurchasableAmmo());
            PLAYER::GIVE_WEAPON(SID(pw.sid), ammo, 0, 1);
            PLAYER::SET_TOTAL_AMMO(SID(pw.sid), ammo);
        }
    }

    // ext skills_on_spawn -> cp_on_spawn(): one clan-surplus item when this
    // player is struggling. Last, after the loadout and ammo are in place.
    net::clan::perk::OnSpawn();
}
// "spawn-player kill skip" byte: 0x75 while a remote spawn is in flight,
// restored to 0x74 afterwards.
static constexpr uint32_t kSpawnKillSkipRva = 0x0CADDD8; // deprecated

enum class PathfindHandleState { None, Live, Stale, Garbage };

static PathfindHandleState CheckPathfindHandle(uint32_t handle)
{
    const int16_t index = static_cast<int16_t>(handle & 0xFFFF);
    if (index == -1) return PathfindHandleState::None;
    if (index < 0) return PathfindHandleState::Garbage;
    const auto* mgr = reinterpret_cast<const engine::types::PathfindManager*>(
        g_base + engine::addresses::kPathfindManager);
    const uint32_t i = static_cast<uint32_t>(index);
    if (i >= mgr->capacity || (i >> 6) >= mgr->bitmapWords
        || !mgr->bitmap || !mgr->elements || !mgr->stride) return PathfindHandleState::Garbage;
    if (!((mgr->bitmap[i >> 6] >> (i & 63)) & 1)) return PathfindHandleState::Stale;
    const auto* req = reinterpret_cast<const engine::types::PathfindRequest*>(
        mgr->elements + static_cast<uintptr_t>(i) * mgr->stride);
    if (req->flags.stale) return PathfindHandleState::Stale;
    if (req->generation != static_cast<uint16_t>(handle >> 16)) return PathfindHandleState::Stale;
    return PathfindHandleState::Live;
}

static void InvalidatePathfindHandle(uintptr_t npc)
{
    if (!npc) { TO1_LOG("[NAV] pathfind-handle init skipped: no process yet\n"); return; }
    auto* npf = reinterpret_cast<engine::types::NpcPathfind*>(npc);
    uint32_t& handle = npf->requestHandle;
    switch (CheckPathfindHandle(handle)) {
    case PathfindHandleState::None:
        break;
    case PathfindHandleState::Live: {
        TO1_LOG("[NAV] pathfind handle %08X -> FFFFFFFF\n", handle);
        static auto removeRequest = GameFn<void(__fastcall*)(uintptr_t, const uint32_t*)>(
            engine::addresses::kPathfindManagerRemoveRequest);
        removeRequest(g_base + engine::addresses::kPathfindManager, &handle);
        break;
    }
    case PathfindHandleState::Stale:
        TO1_LOG("[NAV] pathfind handle %08X no longer live - not removed, cleared\n", handle);
        break;
    }
}


void NetPlayer::Spawn(Vector3 position, Quaternion rotation)
{
    if (isLocal) {
        TO1_LOG("[NetPlayer] Spawn() called on local player — use NetPlayers::RespawnLocal\n");
        return;
    }
    EnsureInit();

    // ext cz_spawn_field(): a CUSTOMIZE body replaces the pool look for this
    // spawn only; the wire keeps the base look. SpawnLook() publishes that
    // body's armour / bag registry entry alongside the name.
    const char* look = LookOrDefault();
    char composed[0x28];
    if (net::ui::customize::compose::SpawnLook(netSlot, look, composed))
        look = composed;

    // The faction look from its owner's sync (the ext FlCoreShown rule): the
    // index resolves through the one constant table; unknown keeps the roster look.
    {
        int team = -1;
        const int idx = net::match::factionlook::core::ShownOf(
            net::match::factionlook::core::g_state, netSlot, &team);
        const char* fl = net::match::factionlook::core::LookName(team, idx);
        if (fl) look = fl;
    }
    StringId64 npc = ENTITY::SPAWN_ENTITY(SID("starlight-mp-client-1"), // spawner with multispawn
        position, rotation, SID(look));
    if (!npc) {
        TO1_LOG("[NetPlayer] slot %d: NPC spawn failed\n", netSlot);
        return;
    }
    npcSid = npc;
    spawned = true;
    dead = false;
    dying = false;
    triedNpcKill = false;
    animDetached = false;
    engineHold = EngineHold::None;
    lastSyncedHealth = -1.0f;
    ledger.Reset();
    puppetWeapon = 0;
    appliedTeamRel = -2;

    NPC::SET_SCRIPT_MODE(npc, 0x2, 0x1); // disable npc ai

    DC::Call<"npc-set-ragdoll-allowed">(npc, 1ull, 0ull);
    DC::Call<"npc-set-ignore">(npc, 1ull);
    DC::Call<"set-object-invisible-to-ai">(npc, 1ull);
    DC::Call<"npc-enable-hit-reactions">(npc, 0ull);
    DC::Call<"npc-enable-stun">(npc, 0ull);
    DC::Call<"npc-enable-dodges">(npc, 0ull);
    DC::Call<"npc-set-blind">(npc, 1ull);
    DC::Call<"npc-set-deaf">(npc, 1ull);
    DC::Call<"npc-set-allow-adjust-to-other-chars">(npc, 0ull);

        const uint64_t  mode = DC::Call<"npc-get-script-mode">(npc);
        const uintptr_t np = Ptr();
        const auto* rdp = np
            ? reinterpret_cast<const engine::types::NpcRagdoll*>(np) : nullptr;
        TO1_LOG("[NetPlayer] slot %d puppet inert: scriptMode=%llu ragdollBody=%p ragdollAllowed=%d\n",
            netSlot, static_cast<unsigned long long>(mode),
            rdp ? reinterpret_cast<const void*>(rdp->composite) : nullptr,
            (rdp && rdp->allowedFlags.allowed) ? 1 : 0);

    NPC::SET_FACTION_ID(npc, Faction::NetTeam2);

    InvalidatePathfindHandle(Ptr());

        net::hooks::PuppetTeleportScope allow;   // ours, not the engine's fall watchdog
        NPC::TELEPORT_TO(npc, MEMORY::ALLOC_BOUND_FRAME(position, rotation));

    StringId64 primary, secondary;
    ResolveLoadout(netSlot, primary, secondary);
    const StringId64 spawnWeapon = primary ? primary : secondary;
    if (spawnWeapon) {
        NPC::GIVE_WEAPON(npc, spawnWeapon, 999, 0x1);
        net::engine::AttachWeaponToCorrectHand(Ptr(), spawnWeapon);
    }

    TO1_LOG("[NetPlayer] spawned slot %d (\"%s\") as NPC sid=0x%016llX\n",
        netSlot, name, static_cast<unsigned long long>(npc));
}
void NetPlayer::ReleaseToEngine()
{
    if (isLocal || EngineOwned()) return;

    NetClearRemoteAnim(netSlot, /*dropLastGood=*/false);
    animDetached = true;

    engineHold = EngineHold::Releasing;
    dead = true;    // stops ApplyRemote and keeps AutoSpawnRemote away from the slot
    dying = false;   // no death ladder: the engine owns this death end to end

    TO1_LOG("[NetPlayer] slot %d (\"%s\") released to the engine (sid=0x%016llX)\n",
        netSlot, name, static_cast<unsigned long long>(npcSid));
}

void NetPlayer::SuspendForEngineAction()
{
    if (isLocal || EngineOwned()) return;

    NetClearRemoteAnim(netSlot, /*dropLastGood=*/false);
    animDetached = true;

    if (npcSid && ENTITY::DOES_EXIST(npcSid)) {
        const Transform cur = LOCATOR::GET_TRANSFORM(npcSid);
        net::hooks::PuppetTeleportScope allow;   // ours, not the engine's fall watchdog
        NPC::TELEPORT_TO(npcSid, MEMORY::ALLOC_BOUND_FRAME(cur.Position, cur.Rotation));
    }

    engineHold = EngineHold::Suspended;

    TO1_LOG("[NetPlayer] slot %d (\"%s\") suspended for an engine melee action\n", netSlot, name);
}

void NetPlayer::ResumeFromEngineAction()
{
    if (isLocal || engineHold != EngineHold::Suspended) return;

    engineHold = EngineHold::None;
    animDetached = false;

    lastSyncedHealth = -1.0f;
    appliedTeamRel = -2;

    TO1_LOG("[NetPlayer] slot %d (\"%s\") resumed from engine melee action\n", netSlot, name);
}

void NetPlayer::ReclaimFromEngine()
{
    if (isLocal || engineHold != EngineHold::Releasing) return;

    if (!npcSid || !ENTITY::DOES_EXIST(npcSid) ||
        ENTITY::IS_DEAD(npcSid) != 0) {
        TO1_LOG("[NetPlayer] slot %d (\"%s\") NOT reclaimed -- the engine did kill it\n",
            netSlot, name);
        return;
    }

    engineHold = EngineHold::None;
    dead = false;
    dying = false;
    triedNpcKill = false;
    animDetached = false;

    lastSyncedHealth = -1.0f;
    appliedTeamRel = -2;

    TO1_LOG("[NetPlayer] slot %d (\"%s\") reclaimed -- our finisher never killed it\n",
        netSlot, name);
}

void NetPlayer::Respawn(Vector3 position, Quaternion rotation)
{
    if (isLocal) {
        NetPlayers::RespawnLocal(position, rotation);
        return;
    }

    gameplay::melee::NotifyPuppetGone(netSlot);

    if (npcSid) {
        NetClearRemoteAnim(netSlot);
        if (ENTITY::DOES_EXIST(npcSid)) {
            TO1_LOG("[NetPlayer] slot %d (\"%s\") destroying old puppet sid=0x%016llX\n",
                netSlot, name, static_cast<unsigned long long>(npcSid));
            ENTITY::KILL_ENTITY(npcSid);
        }
    }

    npcSid = 0;
    spawned = false;
    dead = false;
    Spawn(position, rotation);
}

void NetPlayer::Reanchor(Vector3 position, Quaternion rotation)
{
    if (isLocal) return;

    if (!npcSid || !spawned || !ENTITY::DOES_EXIST(npcSid)) {
        npcSid = 0; spawned = false;
        Spawn(position, rotation);
        return;
    }
    InvalidatePathfindHandle(Ptr());

        net::hooks::PuppetTeleportScope allow;
        NPC::TELEPORT_TO(npcSid, MEMORY::ALLOC_BOUND_FRAME(position, rotation));

    const Transform after = LOCATOR::GET_TRANSFORM(npcSid);
    if (after.Position.distance(position) > 1.0f)
        TO1_LOG("[NetPlayer][WARN] slot %d reanchor teleport ignored: asked (%.2f %.2f %.2f), puppet is at "
            "(%.2f %.2f %.2f) -- something still owns this NPC\n",
            netSlot, position.x, position.y, position.z,
            after.Position.x, after.Position.y, after.Position.z);

    lastSyncedHealth = -1.0f;   // force ApplyRemote to re-apply the owner's health
    ledger.Reset();             // drop our stale estimate + re-arm the kill reticle
    appliedTeamRel = -2;        // re-apply team faction next ApplyRemote
    TO1_LOG("[NetPlayer] re-anchored slot %d (\"%s\") NPC sid=0x%016llX (no destroy)\n",
        netSlot, name, static_cast<unsigned long long>(npcSid));
}

void NetPlayer::Despawn()
{
    if (!isLocal)
        gameplay::melee::NotifyPuppetGone(netSlot);

    if (!isLocal && spawned && npcSid) {
        TO1_LOG("[NetPlayer] despawning slot %d (\"%s\") NPC sid=0x%016llX\n",
            netSlot, name, static_cast<unsigned long long>(npcSid));
        NetClearRemoteAnim(netSlot);
        NetSetSlotStreamAlive(netSlot, false);
        ENTITY::KILL_ENTITY(npcSid);
    }
    spawned = false;
    npcSid = 0;
    ResetRuntime();
}

void NetPlayer::ApplyTeamFaction()
{
    if (!npcSid) return;
    const int myTeam = net::matchmaking::MyTeam();
    const int t = net::match::Get().TeamOf(netSlot);
    if (myTeam < 0 || t < 0) return;
    const int rel = (t == myTeam) ? 1 : 0;
    if (rel == appliedTeamRel) return;
    if (rel == 1) {
        NPC::SET_FACTION_ID(npcSid, Faction::NetTeam1);      // own team
    }
    else {
        NPC::SET_FACTION_ID(npcSid, Faction::NetTeam2);      // opponent
    }
    appliedTeamRel = rel;
}

namespace NetPlayers {
    void RespawnLocal(Vector3 position, Quaternion rotation)
    {
        const char* look = Local() ? Local()->LookOrDefault() : DefaultLook(0);
        char composed[0x28];
        if (net::ui::customize::compose::SpawnLook(engine::armor_rig::kUs, look, composed))
            look = composed;
        uintptr_t deadPlayerPtr = LocalPtr();

        FEDRA::SPAWN_PLAYER_AT(look, position, rotation);

        GiveLocalLoadout();

        if (deadPlayerPtr)
            net::engine::KillProcess(deadPlayerPtr);
    }

}
