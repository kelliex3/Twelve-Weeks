// net-replication-events-combat.cpp - door / projectile / shot receive events
// (the combat domain of the net-replication registry split).

#include "net-replication-events.hpp"

#include "net-protocol.hpp"
#include "net/game/session/peertrust.hpp"
#include "net/match/player/net-player.hpp"
#include "net/audio/world/bomb-roll.hpp"
#include "net-replication.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/math.hpp"
#include "engine/script/script.hpp"

namespace net::replication::events {

    namespace {

        void EvtOpenDoor(Ctx& c)
        {
            DoorOpenEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            if (evt.doorSid == 0) {
                net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow);
                return;
            }
            ENTITY::SEND_EVENT(SID("open-door"), evt.doorSid,
                MEMORY::NEW_BOXED_VALUE(BoxedValueType::kSymbol, evt.stateSid));
            TO1_LOG("[NET] %s opened door %llx state=%llx\n",
                c.sender ? c.sender->name : "?",
                static_cast<unsigned long long>(evt.doorSid),
                static_cast<unsigned long long>(evt.stateSid));
        }

        void EvtThrowProjectile(Ctx& c)
        {
            ProjectileThrowEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            if (!net::peertrust::core::V3Ok(evt.fromPos, 1e5f)
                || !net::peertrust::core::V3Ok(evt.toPos, 1e5f)
                || !net::peertrust::core::V3Ok(evt.vel, 1e5f)) {
                if (net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow)) return;
            }

            uint64_t fromVec = MEMORY::ALLOC_VECTOR({ evt.fromPos[0], evt.fromPos[1], evt.fromPos[2] });
            uint64_t toVec = MEMORY::ALLOC_VECTOR({ evt.toPos[0], evt.toPos[1], evt.toPos[2] });

            // The bomb-roll owner hooks this DC function itself, but a peer's
            // slot is only known here: publish it for the hook, and register the
            // returned handle as a fallback when that hook could not be installed.
            const int bombKind = net::audio::bomb_roll::KindFromSid(evt.throwableSid);
            net::audio::bomb_roll::SetNextFeedSlot(static_cast<int>(c.senderSlot));
            uint64_t projectileSID = DC::Call<"throw-projectile">(fromVec, toVec, evt.throwableSid, -1.0f);
            net::audio::bomb_roll::SetNextFeedSlot(-1);
            if (bombKind && projectileSID)
                net::audio::bomb_roll::Watch(projectileSID, bombKind, static_cast<int>(c.senderSlot));

            uintptr_t projectile = DcManager::LookupObject(projectileSID);
            if (projectile) {
                auto getPhysics = ::engine::exe::Function<uintptr_t(__fastcall*)(uint64_t)>(
                    ::engine::addresses::kCastThrowable);
                auto applyVel = ::engine::exe::Function<void(__fastcall*)(uintptr_t, float*)>(
                    ::engine::addresses::kSetThrowableVelocity);
                if (uintptr_t phys = getPhysics(projectile)) {
                    alignas(16) float vel[4] = { evt.vel[0], evt.vel[1], evt.vel[2], 0.0f };
                    applyVel(phys, vel);
                }
            }
        }

        void EvtFireShot(Ctx& c)
        {
            FireShotEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            NetPlayer& sender = *c.sender;
            const int exists = sender.npcSid ? (int)ENTITY::DOES_EXIST(sender.npcSid) : 0;
            const bool velFinite = net::peertrust::core::V3Ok(evt.launchVel, 1e5f);
            const float launchSpeed = velFinite
                ? ::engine::math::Length(evt.launchVel)
                : 0.0f;
            TO1_LOG("[FIRE] recv shot slot=%d npcSid=%llx exists=%d launch |v|=%.2f\n",
                c.senderSlot, static_cast<unsigned long long>(sender.npcSid), exists, launchSpeed);
            if (sender.npcSid && exists) {
                if (launchSpeed > 0.0f) {
                    memcpy(sender.pendingLaunchVel, evt.launchVel, sizeof(sender.pendingLaunchVel));
                    sender.pendingLaunchAt = net::replication::NowSec();
                    sender.pendingLaunchValid = true;
                }
                DC::Call<"npc-fire-weapon">(sender.npcSid);
            }
        }

    } // namespace

    void RegisterCombatEvents()
    {
        Register(static_cast<uint8_t>(NEVT_OPEN_DOOR),       EvtOpenDoor,        "open_door");
        Register(static_cast<uint8_t>(NEVT_THROWPROJECTILE), EvtThrowProjectile, "throw_projectile");
        Register(static_cast<uint8_t>(NEVT_FIRE_SHOT),       EvtFireShot,        "fire_shot");
    }

} // namespace net::replication::events
