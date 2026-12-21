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


// Net-player registry + local/remote state helpers (split of the former single TU).

namespace {
    using namespace net::match::npdetail;
}

uintptr_t NetPlayer::Ptr() const
{
    if (isLocal)
        return static_cast<uintptr_t>(DcManager::LookupObject(SID("player")));
    if (!spawned || !npcSid)
        return 0;
    return static_cast<uintptr_t>(DcManager::LookupObject(npcSid));
}

StringId64 NetPlayer::UserSid() const
{
    return isLocal ? SID("player") : npcSid;
}

const char* NetPlayer::LookOrDefault() const
{
    return look[0] ? look : NetPlayers::DefaultLook(netSlot);
}

float NetPlayer::InterpAlpha() const
{
    return (interpDuration > 0.0f)
        ? fminf(interpTimer / interpDuration, 1.0f)
        : 1.0f;
}

bool NetPlayer::IsSprinting() const { return stateNew.isSprinting != 0; }


bool NetPlayer::PushState(const PlayerNetState& s, uint32_t sequence, float now)
{
    if (hasSequence) {
        int32_t delta = static_cast<int32_t>(sequence - lastSequence);
        if (delta <= 0) {
            if (delta > -1024)
                return false;
            lastSequence = sequence;
            stateOld = s;
            stateNew = s;
            stateNew.eventBytes = 0;
            interpTimer = 0.0f;
            lastPacketTime = now;
            hasState = true;
            return true;
        }
    }
    lastSequence = sequence;
    hasSequence = true;

    stateOld = stateNew;
    stateNew = s;
    stateNew.eventBytes = 0;

    interpTimer = 0.0f;
    if (lastPacketTime > 0.0f) {
        float measured = fminf(fmaxf(now - lastPacketTime, 0.008f), 0.2f);
        interpDuration = interpDuration * 0.8f + measured * 0.2f;
    }
    lastPacketTime = now;
    hasState = true;
    return true;
}
namespace NetPlayers {

    NetPlayer& BySlot(int netSlot)
    {
        EnsureInit();
        if (netSlot < 0) netSlot = 0;
        if (netSlot >= kMaxNetPlayers) netSlot = kMaxNetPlayers - 1;
        return Players()[netSlot];
    }

    bool SlotIsFriendly(int netSlot)
    {
        if (netSlot < 0 || netSlot >= kMaxNetPlayers) return false;
        const int myTeam = net::match::Get().MyTeam();
        if (myTeam < 0) return false;
        const int t = net::match::Get().TeamOf(netSlot);
        return t >= 0 && t == myTeam;
    }

    bool OwnFemale()
    {
        const char* look = net::session::LocalLook();
        if (!look) return false;
        // scar-* / militia-* are faction picks; the base name carries the sex.
        const char* name = look;
        while (*name == ' ') ++name;
        const bool female = std::strstr(look, "female") != nullptr;
        (void)name;
        return female;
    }

    NetPlayer* Local()
    {
        EnsureInit();
        for (int i = 0; i < kMaxNetPlayers; i++)
            if (Players()[i].active && Players()[i].isLocal)
                return &Players()[i];
        return nullptr;
    }

    uintptr_t LocalPtr()
    {
        if (NetPlayer* l = Local())
            return l->Ptr();
        return static_cast<uintptr_t>(DcManager::LookupObject(SID("player")));  // pre-session
    }

    NetPlayer* FromEnginePtr(uintptr_t playerPtr)
    {
        if (!playerPtr) return nullptr;
        EnsureInit();
        for (int i = 0; i < kMaxNetPlayers; i++) {
            NetPlayer& p = Players()[i];
            if (!p.active) continue;
            if (p.Ptr() == playerPtr)
                return &p;
        }
        return nullptr;
    }

    int ActiveCount()
    {
        EnsureInit();
        int n = 0;
        for (int i = 0; i < kMaxNetPlayers; i++)
            if (Players()[i].active) n++;
        return n;
    }

    void CountActivePerTeam(int& team0, int& team1)
    {
        EnsureInit();
        team0 = 0;
        team1 = 0;
        for (int i = 0; i < kMaxNetPlayers; i++) {
            if (!Players()[i].active) continue;
            int t = net::match::Get().TeamOf(Players()[i].netSlot);
            if (t == MM_TEAM_SERAPHITES) team0++;
            else if (t == MM_TEAM_WLF)   team1++;
        }
    }

    void RemoteRange::It::Advance()
    {
        while (slot < kMaxNetPlayers && !BySlot(slot).IsActiveRemote())
            slot++;
    }

    void Reset()
    {
        EnsureInit();
        for (int i = 0; i < kMaxNetPlayers; i++) {
            NetPlayer& p = Players()[i];
            if (p.IsActiveRemote() && p.spawned)
                p.Despawn();
            p.active = false;
            p.isLocal = false;
            p.spawned = false;
            p.ResetRuntime();
            p.team = -1;
            p.tamperFlags = 0;
            p.tamperPid = 0;
            memset(p.tamperProcess, 0, sizeof(p.tamperProcess));
        }
    }

    void SetupLocal(int netSlot, const char* localName, const char* localLook)
    {
        EnsureInit();
        NetPlayer& p = BySlot(netSlot);
        p.active = true;
        p.isLocal = true;
        p.spawned = true;
        strncpy_s(p.name, localName && localName[0] ? localName : "Player", _TRUNCATE);
        strncpy_s(p.look, localLook ? localLook : "", _TRUNCATE);
    }

    void ApplyRoster(const RosterPayload& roster, int mySlot)
    {
        EnsureInit();
        for (uint8_t i = 0; i < roster.count && i < kMaxNetPlayers; i++) {
            const RosterEntry& e = roster.players[i];
            if (e.slot >= kMaxNetPlayers) continue;
            NetPlayer& p = BySlot(e.slot);

            bool wasActive = p.active;
            bool nowActive = e.active != 0;
            bool isMe = (e.slot == mySlot);

            bool occupantChanged = wasActive && nowActive && !isMe &&
                strncmp(p.name, e.name, kNetNameLen) != 0;

            if (nowActive) {
                strncpy_s(p.name, e.name, _TRUNCATE);
                strncpy_s(p.look, e.look, _TRUNCATE);
                p.team = (e.team == kTeamUnknown) ? -1 : static_cast<int>(e.team);
            }

            p.isLocal = isMe;
            if (isMe) {
                p.active = true;
                p.spawned = true;
                continue;
            }

            if (wasActive && !nowActive) {
                TO1_LOG("[NET] roster: \"%s\" (slot %d) left\n", p.name, e.slot);
                const std::string msg = std::format("{} disconnected", p.name);
                HUD::SHOW_NOTIFICATION(msg.c_str(), 5.0f);
                p.Despawn();
                p.active = false;
                p.team = -1;
            }
            else if (!wasActive && nowActive) {
                TO1_LOG("[NET] roster: \"%s\" joined as slot %d\n", p.name, e.slot);
                p.active = true;
                p.ResetRuntime();
            }
            else {
                p.active = nowActive;
                if (occupantChanged) {
                    TO1_LOG("[NET] roster: slot %d occupant changed -> \"%s\"\n", e.slot, e.name);
                    p.Despawn();
                }
            }
        }
    }

    void OnPeerDropped(int netSlot)
    {
        NetPlayer& p = BySlot(netSlot);
        if (!p.active || p.isLocal) return;
        TO1_LOG("[NET] \"%s\" (slot %d) dropped\n", p.name, netSlot);
        const std::string msg = std::format("{} disconnected", p.name);
        HUD::SHOW_NOTIFICATION(msg.c_str(), 5.0f);
        p.Despawn();
        p.active = false;
    }
}

namespace NetPlayers {

    static const char* kSeraphiteLooks[] = { "scar-male-13" };
    static const char* kWlfLooks[] = { "militia-male-11-backpack" };

    const char* RandomLookForTeam(int team)
    {
        const char** pool = kSeraphiteLooks;
        int count = static_cast<int>(sizeof(kSeraphiteLooks) / sizeof(kSeraphiteLooks[0]));
        if (team == MM_TEAM_WLF) {
            pool = kWlfLooks;
            count = static_cast<int>(sizeof(kWlfLooks) / sizeof(kWlfLooks[0]));
        }
        if (count <= 1) return pool[0];
        static std::mt19937 rng{ std::random_device{}() };
        std::uniform_int_distribution<int> dist(0, count - 1);
        return pool[dist(rng)];
    }

    const char* DefaultLook(int netSlot)
    {
        int team = net::matchmaking::SlotTeam(netSlot);
        return RandomLookForTeam(team < 0 ? MM_TEAM_SERAPHITES : team);
    }

}
