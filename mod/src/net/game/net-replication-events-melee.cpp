// net-replication-events-melee.cpp - the melee-bridge receive events (the
// melee domain of the net-replication registry split).

#include "net-replication-events.hpp"

#include "net/match/flow/match.hpp"
#include "net/match/melee/melee-bridge.hpp"
#include "net-protocol.hpp"
#include "net-session.hpp"
#include "net/game/peertrust.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "net-engine.hpp"

#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "gameplay/melee/melee.hpp"

namespace net::replication::events {

    namespace {

        // One live bridge fans these out to the ported cores; its still-gated
        // branches (MV3, PSYNC) no-op, so an ext client on the wire keeps its
        // own behaviour (no cutover).
        void EvtMeleeBridge(Ctx& c)
        {
            net::match::melee_bridge::OnEvent(c.senderSlot, c.type, c.data, c.size);
        }

        void EvtExecutionRequest(Ctx& c)
        {
            if (!gameplay::melee::tuning::kExecutionEnabled) return;
            ExecutionRequestEvent req;
            if (!ReadPod(c.data, c.size, req)) return;
            NetPlayer* local = NetPlayers::Local();
            if (!local || local->netSlot != static_cast<int>(req.victimSlot)) return;
            // peertrust exec_enemy (LOG): an execution request should come from an enemy.
            if (NetPlayers::SlotIsFriendly(static_cast<int>(c.senderSlot))) {
                if (net::peertrust::Deny(net::peertrust::core::kExecEnemy, c.senderSlot, c.ptNow)) return;
            }

            NetPlayer& sender = *c.sender;
            const int code = (sender.spawned && sender.npcSid)
                ? gameplay::melee::AcceptIncomingExecution(sender.netSlot)
                : gameplay::melee::kExecReplyRefused;
            const bool ok = (code == gameplay::melee::kExecReplyAccepted);

            ExecutionReplyEvent reply{};
            reply.attackerSlot = static_cast<uint8_t>(sender.netSlot);
            reply.accepted = static_cast<uint8_t>(code);
            net::session::SendEvent(NEVT_EXECUTION_REPLY, reply,
                static_cast<uint8_t>(sender.netSlot));

            TO1_LOG("[MELEE] execution request from %s -> %s\n", sender.name,
                ok ? "accepted" : "refused");
        }

        void EvtExecutionReply(Ctx& c)
        {
            if (!gameplay::melee::tuning::kExecutionEnabled) return;
            ExecutionReplyEvent reply;
            if (!ReadPod(c.data, c.size, reply)) return;
            NetPlayer* local = NetPlayers::Local();
            if (!local || local->netSlot != static_cast<int>(reply.attackerSlot)) return;
            gameplay::melee::OnExecutionReply(c.sender->netSlot, static_cast<int>(reply.accepted));
        }

        void EvtPlayerExecution(Ctx& c)
        {
            if (!gameplay::melee::tuning::kExecutionEnabled) return;
            ExecutionEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            NetPlayer* local = NetPlayers::Local();
            if (!local || local->netSlot != static_cast<int>(evt.victimSlot)) return;
            NetPlayer& sender = *c.sender;
            if (!sender.spawned || !sender.npcSid) return;

            if (gameplay::melee::AcceptIncomingExecution(sender.netSlot) !=
                gameplay::melee::kExecReplyAccepted) return;

            net::engine::StopMeleeAction(SID("player"));
            sender.StopMelee();
            gameplay::melee::ExemptMeleeTarget(sender.npcSid,
                gameplay::melee::tuning::kExecutionMaxHoldSec + gameplay::melee::tuning::kExecutionMinHoldSec);

            uint64_t playedMove = evt.moveSID;
            uint64_t started = MELEE::START_ACTION(sender.npcSid, SID("player"), playedMove, 0ull, 0ull, 1ull, 0ull, 0ull);
            if (!started && playedMove != gameplay::melee::tuning::kExecutionMove) {
                playedMove = gameplay::melee::tuning::kExecutionMove;
                started = MELEE::START_ACTION(sender.npcSid, SID("player"), playedMove, 0ull, 0ull, 1ull, 0ull, 0ull);
                TO1_LOG("[MELEE] executed by %s: %llx refused, retried canonical %llx -> %s\n",
                    sender.name, static_cast<unsigned long long>(evt.moveSID),
                    static_cast<unsigned long long>(playedMove),
                    started ? "playing" : "refused by engine");
            }
            else {
                TO1_LOG("[MELEE] executed by %s: sync half %llx -> %s\n", sender.name,
                    static_cast<unsigned long long>(playedMove),
                    started ? "playing" : "refused by engine");
            }
            if (started) {
                auto& L = net::match::Get().local;
                L.firstLethalSlot = sender.netSlot;
                L.firstLethalWeapon = playedMove;
                L.firstLethalHead = false;
                L.lastDamagerSlot = sender.netSlot;
                L.lastDamageWeapon = playedMove;
                L.lastDamageHead = false;
                L.lastDamageAt = net::replication::NowSec();

                gameplay::melee::OnExecutedBy(sender.netSlot, sender.npcSid, playedMove);
            }
            else
                gameplay::melee::ExemptMeleeTarget(0, 0.0f);
        }

        void EvtPlayerMeleeAttack(Ctx& c)
        {
            uint64_t actionSid;
            if (!ReadPod(c.data, c.size, actionSid)) return;
            NetPlayer& sender = *c.sender;
            sender.StopMelee();
            sender.ForceMelee(actionSid);
            // The swing also opens our dodge window (ext MdgRecvSwing). Use the same frame
            // clock the bridge uses for its core ticks so the two timestamps compare.
            if (net::match::melee_bridge::Installed()) {
                const double ms = ::engine::frame::NowMs();
                gameplay::melee_dodge::NoteSwing(static_cast<int>(c.senderSlot),
                                                 ms > 0.0 ? static_cast<uint64_t>(ms) : 0ull, 0);
            }
        }

    } // namespace

    void RegisterMeleeEvents()
    {
        Register(static_cast<uint8_t>(NEVT_HIT_REL),      EvtMeleeBridge, "hit_rel");
        Register(static_cast<uint8_t>(NEVT_DODGE_SWING),  EvtMeleeBridge, "dodge_swing");
        Register(static_cast<uint8_t>(NEVT_DODGE_RES),    EvtMeleeBridge, "dodge_res");
        Register(static_cast<uint8_t>(NEVT_DODGE_PRESS),  EvtMeleeBridge, "dodge_press");
        Register(static_cast<uint8_t>(NEVT_HITREACT2),    EvtMeleeBridge, "hitreact2");
        Register(static_cast<uint8_t>(NEVT_MEX),          EvtMeleeBridge, "mex");
        Register(static_cast<uint8_t>(NEVT_MV3),          EvtMeleeBridge, "mv3");
        Register(static_cast<uint8_t>(NEVT_PSYNC),        EvtMeleeBridge, "psync");
        Register(static_cast<uint8_t>(NEVT_EXECUTION_REQUEST), EvtExecutionRequest, "execution_request");
        Register(static_cast<uint8_t>(NEVT_EXECUTION_REPLY),   EvtExecutionReply,   "execution_reply");
        Register(static_cast<uint8_t>(NEVT_PLAYER_EXECUTION),  EvtPlayerExecution,  "player_execution");
        Register(static_cast<uint8_t>(NEVT_PLAYER_MELEE_ATTACK), EvtPlayerMeleeAttack, "player_melee_attack");
    }

} // namespace net::replication::events
