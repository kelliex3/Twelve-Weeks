// net-replication-events-melee.cpp - the melee-bridge receive events (the
// melee domain of the net-replication registry split).

#include "net/anim/paired.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net-replication-events.hpp"

#include "net/match/flow/match.hpp"
#include "net/protocol/features/melee-bridge.hpp"
#include "net-protocol.hpp"
#include "net/online/session/net-session.hpp"
#include "net/game/session/peertrust.hpp"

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

        // ext MSG_DMELEE 0x4E: [u8 victim][u8 side 0 front-back / 1 left / 2 right]
        // [u8 1 = strike started] the ground strike on a downed victim.
#pragma pack(push, 1)
        struct DmeleeMsg {
            uint8_t victim;
            uint8_t side;
            uint8_t started;
        };
#pragma pack(pop)
        static_assert(sizeof(DmeleeMsg) == 3);

        uint64_t g_dmRecvMs = 0;
        uint8_t  g_dmRecvSide = 0xFF;
        bool     g_dmRecvOn = false;
        bool     g_dmRecvCls = false;                 // the attacker swings a melee weapon
        uint64_t g_dmTpFlinchMs[kMaxNetPlayers] = {}; // third-party flinch window per victim

        void EvtDmelee(Ctx& c)
        {
            if (c.size < sizeof(DmeleeMsg)) return;
            DmeleeMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            if (m.victim != static_cast<uint8_t>(net::session::MySlot()))
                return;                    // the victim's client
            const uint64_t now = ::engine::frame::Ms();
            g_dmRecvMs = now;
            g_dmRecvSide = m.side;
            g_dmRecvOn = m.started != 0;
            g_dmRecvCls = c.size >= 4 && c.data[3] == 1;   // 4th byte: a melee weapon
            if (m.victim < kMaxNetPlayers)
                g_dmTpFlinchMs[m.victim] = now + 400;      // the flinch lands with the contact
            TO1_LOG("[DMELEE] slot %u side %u %s\n",
                static_cast<unsigned>(c.senderSlot), static_cast<unsigned>(m.side),
                m.started ? "strike" : "end");
        }

        // ext MSG_MARKPT 0x77: [u8 enemy slot] a teammate marked an enemy - its
        // puppet points. The first candidate whose probe clip is loaded plays
        // (the ext's MARKPT_CAND); none loaded = a logged no-op, as in the ext.
        void EvtMarkPt(Ctx& c)
        {
            if (c.size < 1) return;
            const uint8_t marked = c.data[0];
            const int from = c.senderSlot;
            if (from < 0 || from >= kMaxNetPlayers) return;
            const uint64_t puppet = NetPlayers::BySlot(from).npcSid;
            if (!puppet) return;
            static const struct { const char* gesture; const char* probe; } kCand[] = {
                { "hero-point-hand-l-gesture", "hero-point-hand-l-fw--part" },
                { "ellie-uneasy-raised-point-left-arm-gesture", "ellie-uneasy-raised-point-hand-lt--part" },
                { "abby-marina-point-at-boats-gesture", "sle-marina-gestures-point-at-boats--abby--part" },
            };
            for (const auto& cand : kCand) {
                if (!(::engine::anim::Len(puppet, cand.probe) > 0.0f))
                    continue;
                (void)ANIMATION::GESTURE(puppet, SID(cand.gesture));
                TO1_LOG("[MARKPT] slot %d points (marked %u): %s\n",
                    from, static_cast<unsigned>(marked), cand.gesture);
                return;
            }
            TO1_LOG("[MARKPT] slot %d marked %u - no point clip loaded (no-op)\n",
                from, static_cast<unsigned>(marked));
        }

        // ext MSG_GUN_EXEC 0x48: the gun-execution pair anchor for the victim's
        // client: [u8 victim][u8 pair kind][f32 ap pos 3][f32 ap quat 4].
#pragma pack(push, 1)
        struct GunExecHeader {
            uint8_t victim;
            uint8_t pair;
            float   ap[3];
        };
        struct GunExecMsg {
            GunExecHeader h;
            float         apQuat[4];
        };
#pragma pack(pop)
        static_assert(sizeof(GunExecHeader) == 14);
        static_assert(sizeof(GunExecMsg) == 30);

        void EvtGunExec(Ctx& c)
        {
            if (c.size < sizeof(GunExecMsg)) return;
            GunExecMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            if (m.h.victim != static_cast<uint8_t>(net::session::MySlot()))
                return;                    // the victim's client
            if (!(m.h.ap[0] == m.h.ap[0]) || !(m.h.ap[1] == m.h.ap[1])
                || !(m.h.ap[2] == m.h.ap[2]))
                return;                    // NaN anchor: the sound math would see it
            // hand the anchor to the running pair (the attacker half's placement)
            if (net::anim::paired::Get().role) {
                const float loc8[8] = { m.h.ap[0], m.h.ap[1], m.h.ap[2], 1.0f,
                                        m.apQuat[0], m.apQuat[1],
                                        m.apQuat[2], m.apQuat[3] };
                net::anim::paired::SetPlace(0, loc8);
            }
            TO1_LOG("[GUNEXEC] slot %u pair %u ap %.2f %.2f %.2f
",
                static_cast<unsigned>(c.senderSlot), static_cast<unsigned>(m.h.pair),
                static_cast<double>(m.h.ap[0]), static_cast<double>(m.h.ap[1]),
                static_cast<double>(m.h.ap[2]));
        }

        // ext MSG_KNOCKDOWN 0x4C: [u8 victim][u64 strike move sid] the attacker's
        // knockdown strike starts (sent just before winmm's 0x10).
#pragma pack(push, 1)
        struct KnockdownMsg {
            uint8_t  victim;
            uint64_t strikeMove;
        };
#pragma pack(pop)
        static_assert(sizeof(KnockdownMsg) == 9);

        uint64_t g_kdRecvMs = 0;      // the frame it arrived
        uint64_t g_kdRecvMove = 0;    // the strike move sid
        uint8_t  g_kdRecvSlot = 0xFF; // the attacker

        void EvtKnockdown(Ctx& c)
        {
            if (c.size < sizeof(KnockdownMsg))
                return;
            KnockdownMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            if (m.victim != static_cast<uint8_t>(net::session::MySlot()))
                return;                                // it names us as the victim
            g_kdRecvMs = ::engine::frame::Ms();
            g_kdRecvSlot = static_cast<uint8_t>(c.senderSlot);
            g_kdRecvMove = m.strikeMove;
            TO1_LOG("[KNOCKDOWN] slot %u strikes us with %llx\n",
                static_cast<unsigned>(c.senderSlot),
                static_cast<unsigned long long>(m.strikeMove));
        }

        // ext MSG_EXEC_E 0x49: an E melee execution of us follows. The victim
        // keeps the downed execution path on for 7 s (700 ms of it "special").
        uint64_t g_execEUntilMs = 0;
        uint64_t g_specialExecUntilMs = 0;

        void EvtExecE(Ctx& c)
        {
            if (c.size < 1)
                return;
            if (!net::match::downed::IsDown())
                return;                                // the victim is lying downed
            const uint8_t me = static_cast<uint8_t>(net::session::MySlot());
            if (c.data[0] != me)
                return;                                // it names us
            if (c.senderSlot < kMaxNetPlayers
                && NetPlayers::SlotIsFriendly(c.senderSlot))
                return;                                // executions come from an enemy
            const uint64_t now = ::engine::frame::Ms();
            g_execEUntilMs = now + 7000;
            g_specialExecUntilMs = now + 700;
            TO1_LOG("[REVIVE2013] E execution of us from slot %u - path on 7 s\n",
                static_cast<unsigned>(c.senderSlot));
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

            {
                // ext finisher-on-us: the kill happens inside the paired animation
                // (no lethal hit arrives) - survive it at 1 hp, and keep the guard
                // window: 0.83 s when the attacker's knockdown strike was seen,
                // else 0.67 s (kd_seen).
                (void)DC::Call<"character-set-invincibility-cannot-die-threshold">(
                    SID("player"), 1);
                const uint64_t now = ::engine::frame::Ms();
                const bool kdSeen = g_kdRecvMs && now - g_kdRecvMs < 1000
                    && g_kdRecvSlot == static_cast<uint8_t>(sender.netSlot);
                net::match::downed::NoteFinisherGuard(now + (kdSeen ? 830u : 670u));
                TO1_LOG("[FINISHER] on us from slot %d: kd_seen %d -> guard %u ms\n",
                    sender.netSlot, kdSeen ? 1 : 0, kdSeen ? 830u : 670u);
            }

            uint64_t playedMove = evt.moveSid;
            uint64_t started = MELEE::START_ACTION(sender.npcSid, SID("player"), playedMove, 0ull, 0ull, 1ull, 0ull, 0ull);
            if (!started && playedMove != gameplay::melee::tuning::kExecutionMove) {
                playedMove = gameplay::melee::tuning::kExecutionMove;
                started = MELEE::START_ACTION(sender.npcSid, SID("player"), playedMove, 0ull, 0ull, 1ull, 0ull, 0ull);
                TO1_LOG("[MELEE] executed by %s: %llx refused, retried canonical %llx -> %s\n",
                    sender.name, static_cast<unsigned long long>(evt.moveSid),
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
                const double ms = ::engine::frame::Ms();
                gameplay::melee_dodge::NoteSwing(static_cast<int>(c.senderSlot),
                                                 ms > 0.0 ? static_cast<uint64_t>(ms) : 0ull, 0);
            }
        }

    } // namespace

        // ext MSG_FIN_POS 0x46: the attacker's view of the pair - we stand where
        // the attacker has us.
        void EvtFinPos(Ctx& c)
        {
            if (c.size < sizeof(FinPosMsg)) return;
            FinPosMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            if (m.magic != 0x46504f53u) return;            // "FPOS"
            for (const float v : { m.vicPos[0], m.vicPos[1], m.vicPos[2],
                                   m.attPos[0], m.attPos[1], m.attPos[2] })
                if (!(v == v)) return;                      // not finite
            if (net::anim::paired::Get().role) {
                const float loc8[8] = { m.vicPos[0], m.vicPos[1], m.vicPos[2], 1.0f,
                                        m.vicQuat[0], m.vicQuat[1],
                                        m.vicQuat[2], m.vicQuat[3] };
                net::anim::paired::SetPlace(1, loc8);       // the victim half
            }
        }

        // ext MSG_KNIFE 0x64: the sender's knife selection (kept per slot).
        uint8_t g_knife[kMaxNetPlayers] = {};

        void EvtKnife(Ctx& c)
        {
            if (c.size < sizeof(KnifeMsg)) return;
            if (c.senderSlot < 0 || c.senderSlot >= kMaxNetPlayers) return;
            KnifeMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            g_knife[c.senderSlot] = m.which;
        }

        // ext MSG_GORE_SYNC 0x74: the shooter's killing shot on a downed player.
        // The victim's client stashes it for the own-gore path; a bystander
        // reports the gore on that player's puppet.
        struct GoreIn { uint8_t head = 0; uint64_t w = 0; int from = -1; uint64_t ms = 0; };
        GoreIn g_goreIn;

        void EvtGoreSync(Ctx& c)
        {
            if (c.size < kGoreSyncMin) return;
            if (c.senderSlot < 0 || c.senderSlot >= kMaxNetPlayers) return;
            uint8_t  head = 0;
            uint64_t w = 0;
            std::memcpy(&head, c.data, 1);
            std::memcpy(&w, c.data + 1, 8);
            const uint8_t victim = c.size >= sizeof(GoreSyncMsg) ? c.data[9] : 0xFF;
            if (c.size >= sizeof(GoreSyncMsg)
                && victim != static_cast<uint8_t>(net::session::MySlot())) {
                TO1_LOG("[GORESYNC] slot %u reports the kill of slot %u (w %llx head %u)\n",
                    static_cast<unsigned>(c.senderSlot), static_cast<unsigned>(victim),
                    static_cast<unsigned long long>(w), static_cast<unsigned>(head));
                return;   // a bystander: the gore belongs to that puppet
            }
            g_goreIn = { head, w, static_cast<int>(c.senderSlot), ::engine::frame::Ms() };
        }

    void RegisterMeleeEvents()
    {
        Register(static_cast<uint8_t>(NEVT_GORE_SYNC), EvtGoreSync, "gore_sync");
        Register(static_cast<uint8_t>(NEVT_HIT_REL),      EvtMeleeBridge, "hit_rel");
        Register(static_cast<uint8_t>(NEVT_DODGE_SWING),  EvtMeleeBridge, "dodge_swing");
        Register(static_cast<uint8_t>(NEVT_DODGE_RES),    EvtMeleeBridge, "dodge_res");
        Register(static_cast<uint8_t>(NEVT_DODGE_PRESS),  EvtMeleeBridge, "dodge_press");
        Register(static_cast<uint8_t>(NEVT_HITREACT2),    EvtMeleeBridge, "hitreact2");
        Register(static_cast<uint8_t>(NEVT_KNIFE), EvtKnife, "knife");
        Register(static_cast<uint8_t>(NEVT_MEX),          EvtMeleeBridge, "mex");
        Register(static_cast<uint8_t>(NEVT_MV3),          EvtMeleeBridge, "mv3");
        Register(static_cast<uint8_t>(NEVT_PSYNC),        EvtMeleeBridge, "psync");
        Register(static_cast<uint8_t>(NEVT_EXECUTION_REQUEST), EvtExecutionRequest, "execution_request");
        Register(static_cast<uint8_t>(NEVT_EXECUTION_REPLY),   EvtExecutionReply,   "execution_reply");
        Register(static_cast<uint8_t>(NEVT_DMELEE),            EvtDmelee,           "dmelee");
        Register(static_cast<uint8_t>(NEVT_MARKPT),            EvtMarkPt,           "markpt");
        Register(static_cast<uint8_t>(NEVT_FIN_POS), EvtFinPos, "fin_pos");
        Register(static_cast<uint8_t>(NEVT_GUN_EXEC),          EvtGunExec,          "gun_exec");
        Register(static_cast<uint8_t>(NEVT_KNOCKDOWN),         EvtKnockdown,        "knockdown");
        Register(static_cast<uint8_t>(NEVT_EXEC_E),            EvtExecE,            "exec_e");
        Register(static_cast<uint8_t>(NEVT_PLAYER_EXECUTION),  EvtPlayerExecution,  "player_execution");
        Register(static_cast<uint8_t>(NEVT_PLAYER_MELEE_ATTACK), EvtPlayerMeleeAttack, "player_melee_attack");
    }

} // namespace net::replication::events
