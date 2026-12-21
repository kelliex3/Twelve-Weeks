// net-replication-events-session.cpp - the session / match receive events
// (match state, join/leave, respawn, death, ping) of the net-replication
// registry split.

#include "net-replication-events.hpp"

#include "net-protocol.hpp"
#include "net/online/session/net-session.hpp"
#include "net-timer.hpp"
#include "net/game/session/peertrust.hpp"
#include "net/match/flow/match.hpp"
#include "net/match/player/net-player.hpp"
#include "net/audio/vox/net-vox.hpp"
#include "net/ui/net-gui2/net-gui2.hpp"

#include "gameplay/perks/definitions/hawk_eyed.hpp"

namespace net::replication::events {

    namespace {

        void EvtMatchOver(Ctx& c)
        {
            // Host says the match ended: scoreboard -> 10s -> to1 main menu.
            if (!net::peertrust::core::HostOk(c.senderSlot, 0 /*host*/,
                    net::session::IsHost() ? 1 : 2, static_cast<uint32_t>(net::session::MySlot()))) {
                if (net::peertrust::Deny(net::peertrust::core::kHostOnly, c.senderSlot, c.ptNow)) return;
            }
            MatchOverEvent mo{ -1 };
            ReadPod(c.data, c.size, mo);   // the ext also ignores a short body
            net::gui2::BeginMatchOver(mo.winner);
        }

        void EvtVoxLine(Ctx& c)
        {
            VoxLineEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            net::vox::HandleLine(evt.speakerSlot, evt.lineSid);
        }

        void EvtMarkPlayer(Ctx& c)
        {
            AimMarkEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            gameplay::ApplyNetMark(c.senderSlot, evt.markedSlot);
        }

        void EvtRespawnRequest(Ctx& c)
        {
            if (!net::session::IsHost()) return;
            net::replication::HostGrantRespawn(static_cast<int>(c.senderSlot));
        }

        void EvtDebugging(Ctx& c)
        {
            if (!net::session::IsHost()) return;
            DebuggingEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            c.sender->tamperFlags |= evt.flags.raw;
            TO1_LOG("[NET] tamper slot%u \"%s\" debugger flags=0x%04x\n",
                c.senderSlot, c.sender->name, evt.flags.raw);
        }

        void EvtSuspiciousProcess(Ctx& c)
        {
            if (!net::session::IsHost()) return;
            SuspiciousProcessEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            evt.processName[sizeof(evt.processName) - 1] = 0;
            for (char& ch : evt.processName) {
                if (ch == 0) break;
                if (ch < 0x20 || ch >= 0x7F) ch = '?';
            }
            c.sender->tamperPid = evt.pid;
            memcpy(c.sender->tamperProcess, evt.processName, sizeof(c.sender->tamperProcess));
            TO1_LOG("[NET] tamper slot%u \"%s\" process pid=%u name=%s\n",
                c.senderSlot, c.sender->name, evt.pid, evt.processName);
        }

        void EvtRespawnGrant(Ctx& c)
        {
            RespawnGrantEvent g;
            if (!ReadPod(c.data, c.size, g)) return;
            if (!net::peertrust::core::HostOk(c.senderSlot, 0,
                    net::session::IsHost() ? 1 : 2, static_cast<uint32_t>(net::session::MySlot()))) {
                net::peertrust::Deny(net::peertrust::core::kHostOnly, c.senderSlot, c.ptNow);
                TO1_LOG("[NET] ignoring respawn grant from non-host slot%u\n", c.senderSlot);
                return;
            }
            if (c.senderSlot != 0) { // the host is always slot 0
                TO1_LOG("[NET] ignoring respawn grant from non-host slot%u\n", c.senderSlot);
                return;
            }
            net::replication::ApplyRespawnGrant(static_cast<int>(g.slot), g.spawnerSid,
                                                static_cast<int>(g.team));
        }

        void EvtPlayerDeath(Ctx& c)
        {
            PlayerDeathEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;

            if (evt.victimSlot != c.senderSlot) {
                // peertrust death_victim (LOG): the sender must name themselves as victim.
                net::peertrust::Deny(net::peertrust::core::kDeathVictim, c.senderSlot, c.ptNow);
                TO1_LOG("[NET] ignoring death for slot%u sent by slot%u\n",
                    evt.victimSlot, c.senderSlot);
                return;
            }

            const int killerSlot = (evt.killerSlot == kInvalidSlot) ? -1 : static_cast<int>(evt.killerSlot);
            net::replication::ApplyConfirmedDeath(static_cast<int>(evt.victimSlot), killerSlot,
                                                  evt.weaponSid, evt.headshotKill != 0);
        }

        void EvtMatchTimerSync(Ctx& c)
        {
            if (!net::peertrust::core::HostOk(c.senderSlot, 0,
                    net::session::IsHost() ? 1 : 2, static_cast<uint32_t>(net::session::MySlot()))) {
                if (net::peertrust::Deny(net::peertrust::core::kHostOnly, c.senderSlot, c.ptNow)) return;
            }
            MatchStateSync ms;
            if (!ReadPod(c.data, c.size, ms)) return;
            NetTimerSync sync{ ms.timerRunning, ms.timerRemaining, ms.timerDuration };
            net::match::Get().ApplyMatchSync(sync);
            net::match::Get().SetLivesAbsolute(ms.teamLives[0], ms.teamLives[1]);
        }

        void EvtPing(Ctx& c)
        {
            PingEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            if (!evt.reply) {
                c.sender->reportedPingMs = evt.hostPingMs;
                evt.reply = 1;
                net::session::SendEvent(NEVT_PING, evt, c.senderSlot);
                return;
            }
            const int32_t rttMs = static_cast<int32_t>(net::replication::Ms() - evt.sendMs);
            if (rttMs < 0) return;
            c.sender->RecordPing(static_cast<uint32_t>(rttMs));
        }

    } // namespace

        // ext MSG_INTRO_GUARD 0x6F: the sender's intro runs (re-sent every 0.5 s)
        // or is over - kept per slot so the intro consumers can hold.
        uint8_t g_introRunning[kMaxNetPlayers] = {};

        void EvtIntroGuard(Ctx& c)
        {
            if (c.size < sizeof(IntroGuardMsg)) return;
            if (c.senderSlot < 0 || c.senderSlot >= kMaxNetPlayers) return;
            IntroGuardMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            g_introRunning[c.senderSlot] = m.running ? 1 : 0;
        }

    void RegisterSessionEvents()
    {
        Register(static_cast<uint8_t>(NEVT_INTRO_GUARD), EvtIntroGuard, "intro_guard");
        Register(static_cast<uint8_t>(NEVT_MATCH_OVER),        EvtMatchOver,         "match_over");
        Register(static_cast<uint8_t>(NEVT_VOX_LINE),          EvtVoxLine,           "vox_line");
        Register(static_cast<uint8_t>(NEVT_MARK_PLAYER),       EvtMarkPlayer,        "mark_player");
        Register(static_cast<uint8_t>(NEVT_RESPAWN_REQUEST),   EvtRespawnRequest,    "respawn_request");
        Register(static_cast<uint8_t>(NEVT_DEBUGGING),         EvtDebugging,         "debugging");
        Register(static_cast<uint8_t>(NEVT_SUSPICIOUS_PROCESS),EvtSuspiciousProcess, "suspicious_process");
        Register(static_cast<uint8_t>(NEVT_RESPAWN_GRANT),     EvtRespawnGrant,      "respawn_grant");
        Register(static_cast<uint8_t>(NEVT_PLAYER_DEATH),      EvtPlayerDeath,       "player_death");
        Register(static_cast<uint8_t>(NEVT_MATCH_TIMER_SYNC),  EvtMatchTimerSync,    "match_timer_sync");
        Register(static_cast<uint8_t>(NEVT_PING),              EvtPing,              "ping");
    }

} // namespace net::replication::events
