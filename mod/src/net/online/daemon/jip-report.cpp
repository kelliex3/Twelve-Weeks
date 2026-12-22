// ported from tools/ext/t2r-ext.c (FeatureJoinInProgress, JipAsk, JipWorker; the
// g_srvTestFlags read in the 0xE5 reply section). Wire / clock / server settings only.

#include "engine/core/time/frame.hpp"
#include "engine/core/exec/thread.hpp"
#include "net/online/daemon/jip-report.hpp"
#include "net/online/session/net-session.hpp"
#include "net/match/flow/match.hpp"

#include <winsock2.h>
#include <windows.h>

#include "log.hpp"          // TO1_LOG must precede engine/script.hpp (it uses it in a template)
#include "net-protocol.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/script.hpp"
#include "net/anim/anim.hpp"
#include "net/online/daemon/daemon-rpc.hpp"
#include "net-account.hpp"
#include "net-gui2.hpp"
#include "net/online/session/net-session.hpp"
#include "net-timer.hpp"
#include "net/match/flow/afk.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "gameplay/armor.hpp"
#include "gameplay/loadout/purchase.hpp"
#include "net/game/replication/net-replication.hpp"
#include "net/match/flow/match.hpp"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace net::jip {

    namespace {

        constexpr size_t kEntryBytes = 0x32;   // one engine roster entry

        // ---- wire (tools/daemon.py) ------------------------------------------------
        constexpr uint8_t  kOpClock = static_cast<uint8_t>(NetDaemonOp::kJipClockReport);
        constexpr uint8_t  kOpReply = static_cast<uint8_t>(NetDaemonOp::kJipClockReply);
        constexpr size_t   kReqCap  = 80;                            // token 64 + header 9 + afk 4

        // The daemon frame: [u16 len][u8 op][body].
#pragma pack(push, 1)
        struct JipFrameHeader {
            uint16_t len;
            uint8_t  op;
        };
        // The clock-report request flags (one byte).
        union JipFlags {
            uint8_t raw;
            struct Bits {
                uint8_t clockValid : 1;   // 0x01 rem / dur fields are usable
                uint8_t matchOver  : 1;   // 0x02 end banner / fade hold
                uint8_t lateQuery  : 1;   // 0x04 "did we join a running match?"
                uint8_t reserved3  : 1;
                uint8_t teamSwap   : 1;   // 0x10 server sends the trailing [0xA7] block
                uint8_t requeue    : 1;   // 0x20 keep our requeue ticket
                uint8_t rest       : 2;
            } bits;
        };
        static_assert(sizeof(JipFlags) == 1);

        // The clock-report request body.
        struct JipRequest {
            char    token[64];       // +0x00
            JipFlags flags;          // +0x40
            float   remaining;       // +0x41
            float   duration;        // +0x45
            uint8_t myTeam;          // +0x49
            uint8_t ally;            // +0x4a
            uint8_t enemy;           // +0x4b
            uint8_t tail[4];         // +0x4c  net::afk::ReqTail
        };
#pragma pack(pop)
        static_assert(sizeof(JipFrameHeader) == 3);
        static_assert(offsetof(JipRequest, flags) == 64);
        static_assert(offsetof(JipRequest, remaining) == 65);
        static_assert(offsetof(JipRequest, duration) == 69);
        static_assert(offsetof(JipRequest, myTeam) == 73);
        constexpr size_t   kRepPayload = 2 + 8 * 0x32 + 1 + 2 + 8 * 2; // roster + wave + swap block
        constexpr size_t   kRepCap  = 3 + kRepPayload;                // [u16 len][op][payload]

        constexpr uint8_t  kClockValid = 0x01;   // rem / dur fields are usable
        constexpr uint8_t  kMatchOver  = 0x02;   // end banner / fade hold
        constexpr uint8_t  kLateQuery  = 0x04;   // ext JipAsk(4, ...): "did we join a running match?"
        constexpr uint8_t  kTeamSwap   = 0x10;   // server sends the trailing [0xA7] block
        constexpr uint8_t  kRequeue    = 0x20;   // net::requeue is ported: keep our ticket
        constexpr int      kLateTries  = 4;      // ext JipLateQuery
        constexpr uint64_t kLateMs     = 1500;   // ext: 4 tries, 1.5 s apart

        // Cutover gates. The roster merge / swap / reaper cores are native and observable,
        // but the ext still owns the engine lobby and the winmm peer table while it is the
        // bridge. kWriteLobby would write the three own-team fields (ctx+0x1c, roster +0x31,
        // record +0x48) and raise the swap banners; kApplyGhostPeers would call the session
        // drop path; kRequestTeamSwap would ask the daemon for the [0xA7] block. All stay
        // false until the feature is reviewed and cut over per t2r-*.txt sidecar.
        constexpr bool kWriteLobby      = false;
        constexpr bool kApplyGhostPeers = false;
        constexpr bool kRequestTeamSwap = false;

        constexpr uint8_t  kOpSwap     = static_cast<uint8_t>(NetDaemonOp::kJipTeamSwap);
        constexpr uint64_t kGhostSilentMs = 15000;  // ext GHOST_SILENT_MS
        constexpr uint64_t kListedMaxMs   = 10000;  // ext: stale listed mask is ignored

        constexpr uint64_t kHostMs   = 2000;     // ext: hosts poll every 2 s
        constexpr uint64_t kClientMs = 3000;     // ext: clients every 3 s
        constexpr uint64_t kRetryMs  = 20000;    // ext: after 3 unanswered asks, retry slowly

        std::atomic<int>      g_busy{ 0 };       // one worker at a time
        std::atomic<int>      g_have{ 0 };       // 1 = valid reply, 2 = reachable / no answer, 3 = no connection
        std::atomic<uint32_t> g_repGen{ 0 };     // match generation the published reply belongs to
        uint32_t              g_gen = 0;         // current match generation (bumped on (re)entry)
        uint8_t               g_req[kReqCap]{};  // static like the ext: the worker copies it
        uint8_t               g_rep[kRepCap]{};  // published reply (g_have publishes it to the tick)
        int                   g_repN = 0;
        char                  g_tok[65] = { 0 };
        uint64_t              g_nextAsk = 0;
        int                   g_fails = 0;
        int                   g_off = 0;         // server answered enabled = 0: stop for this match
        int                   g_inMatch = 0;
        uint8_t               g_lastTestFlags = 0xFF;

        // ext g_jipLateAns / g_jip_back_ans: the answer to the flag-0x04 query. late is
        // 0 = no answer yet, 1 = no, 2 = yes (the server put us into a running match);
        // back is 1 when the wave byte also has bit 2 (we returned to the match we left,
        // the kit-carry condition). These are WIRE answers only -- the inventory / upgrade
        // / armour / parts restoration in ext KitCarryGive is still ext-owned.
        std::atomic<int>      g_lateAns{ 0 };
        std::atomic<int>      g_backAns{ 0 };
        int                   g_lateTries = 0;
        bool                  g_lateAnswered = false;
        uint64_t              g_lateNext = 0;

        // Native roster shadow. The ext merges 0xE5 straight into LobbyObj(); we seed a
        // local copy from the read-only engine view each reply and merge there, so no
        // engine state is touched until kWriteLobby is flipped.
        // One roster entry as the lobby table holds it: [slot][name 0x30][team].
#pragma pack(push, 1)
        struct RosterRow {
            uint8_t slot;          // +0x00
            char    name[0x30];    // +0x01
            uint8_t team;          // +0x31
        };
#pragma pack(pop)
        static_assert(sizeof(RosterRow) == 0x32);

        struct RosterShadow {
            int     count = 0;
            uint8_t entry[kMaxNetPlayers][kEntryBytes]{};

            // The typed view of one row.
            RosterRow& Row(int i) { return *reinterpret_cast<RosterRow*>(entry[i]); }
            const RosterRow& Row(int i) const { return *reinterpret_cast<const RosterRow*>(entry[i]); }
        } g_shadow;
        uint8_t  g_own[kEntryBytes]{}; // our saved roster entry
        bool     g_ownHave = false;
        uint32_t g_listedMask = 0;                    // slots in the newest server roster
        uint64_t g_listedAt = 0;
        int      g_swapOwnTeam = -1;                  // own team from the 0xA7 block
        uint32_t g_ghostLogged = 0;                   // one candidate log per slot

        bool Off()
        {
            // ext: g_noJip, read at startup. engine::flag keeps the same file cached,
            // re-read every ~5 s so a toggle change during a session is honoured.
            return !engine::flag::Absent("t2r-no-jip.txt");
        }

        // ---- async request (ext JipWorker) ----------------------------------------
        DWORD WINAPI Worker(LPVOID arg)
        {
            const uint32_t gen = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arg));
            uint8_t req[kReqCap];
            memcpy(req, g_req, sizeof req);      // own copy: the next Ask may overwrite g_req

            int res = 3;                         // no daemon connection
            sockaddr_in a{};
            if (net::daemon::Addr(&a)) {
                uint8_t frame[sizeof(JipFrameHeader) + kReqCap];
                const int n = static_cast<int>(kReqCap) + 1;
                auto* fh = reinterpret_cast<JipFrameHeader*>(frame);
                fh->len = static_cast<uint16_t>(n);
                fh->op = kOpClock;
                memcpy(frame + sizeof(JipFrameHeader), req, kReqCap);

                char rep[kRepCap];
                int sent = 0;
                const int got = net::daemon::Rpc(a, frame, n + 2, rep,
                    static_cast<int>(sizeof rep), 3000, 1500, 1500, &sent);
                if (sent)
                    res = 2;                     // reachable, but no usable answer yet

                const auto* rh = reinterpret_cast<const JipFrameHeader*>(rep);
                const int want = got >= 3 ? 2 + static_cast<int>(rh->len) : 0;
                if (got >= 5 && got >= want && rh->op == kOpReply
                    && want >= 5 && want <= static_cast<int>(sizeof rep)) {
                    memcpy(g_rep, rep + sizeof(JipFrameHeader), static_cast<size_t>(want - 3));
                    g_repN = want - 3;
                    res = 1;
                    net::daemon::MarkAlive();

                    // ext JipWorker's flag-0x04 branch: bit 1 of the trailing wave byte
                    // answers "joined a running match", bit 2 "back into the match we
                    // left" (kit carry). Older servers send no wave byte -> late = 1.
                    if (reinterpret_cast<const JipRequest*>(req)->flags.bits.lateQuery) {
                        const int rn = g_rep[1] > 8 ? 8 : static_cast<int>(g_rep[1]);
                        const int at = 2 + rn * 0x32;
                        const uint8_t wave = g_repN > at ? g_rep[at] : 0;
                        g_lateAns.store((wave & 0x80) && (wave & 0x02) ? 2 : 1);
                        g_backAns.store((wave & 0x80) && (wave & 0x04) ? 1 : 0);
                    }
                }
            }

            // ext publishes the generation for every finished request, successful or
            // not: a failure from the previous match must not be mistaken for this
            // match's answer when the tick consumes g_have. A query's reply is NOT a
            // roster poll's reply, so it is never published to g_have.
            g_repGen.store(gen);
            g_have.store(reinterpret_cast<const JipRequest*>(req)->flags.bits.lateQuery ? 0 : res);
            g_busy.store(0);
            return 0;
        }

        void Ask(uint64_t now, uint8_t flags, float rem, float dur,
                 int myTeam, int ally, int enemy, bool cadence = true)
        {
            if (!g_tok[0]) {
                const char* tok = net::account::Token();
                if (!tok || strlen(tok) < 64)
                    return;                      // no account token yet: try next tick
                memcpy(g_tok, tok, 64);
                g_tok[64] = 0;
            }

            auto* jr = reinterpret_cast<JipRequest*>(g_req);
            memcpy(jr->token, g_tok, 64);
            jr->flags.raw = flags;
            jr->remaining = rem;
            jr->duration = dur;
            jr->myTeam = myTeam >= 0 && myTeam < 250 ? static_cast<uint8_t>(myTeam) : 0xFF;
            jr->ally   = ally   >= 0 && ally   < 250 ? static_cast<uint8_t>(ally)   : 0xFF;
            jr->enemy  = enemy  >= 0 && enemy  < 250 ? static_cast<uint8_t>(enemy)  : 0xFF;
            net::afk::ReqTail(jr->tail);         // [0xAF][u16 idle s][flags]

            if (cadence) {
                // The periodic clock report owns the poll cadence; the flag-0x04 late
                // query (ext JipAsk) is driven by its own 1.5 s tries instead.
                g_nextAsk = now + (net::session::IsHost() ? kHostMs : kClientMs);
                if (g_fails >= 3)
                    g_nextAsk = now + kRetryMs;
            }

            g_busy.store(1);
            ::engine::thread::Handle h = ::engine::thread::Start(Worker,
                reinterpret_cast<void*>(static_cast<uintptr_t>(g_gen)));
            if (!h) {
                g_busy.store(0);
                return;
            }
            ::engine::thread::Close(h);
        }

        // ---- late-join query (ext JipLateQuery, flags 0x04) -------------------------
        // ext asks once per match load while the engine substate is 4 / 5 / 6: up to four
        // tries 1.5 s apart, op 0xE3 with flags 0x04 | 0x10 | (requeue ? 0x20 : 0) and
        // neutral clock / team fields. JipAsk's reply is not a roster poll (g_have stays 0).
        void LateReset()
        {
            g_lateAns.store(0);
            g_backAns.store(0);
        }

        void LateQuery(uint64_t now)
        {
            // native stand-in for engine substates 4/5/6: matchmaking, loading or live.
            const auto& mt = net::match::Get();
            if (!mt.InLiveMatch() && mt.lobbyPhase < 0) {
                // ext also calls this BETWEEN matches: a "yes" from a JIP match must not
                // leak into the next, normal match.
                g_lateTries = 0;
                g_lateAnswered = false;
                g_lateNext = 0;
                LateReset();
                return;
            }
            if (g_lateAns.load()) {
                g_lateAnswered = true;
                return;                          // answered: 1 = no, 2 = yes
            }
            if (g_lateAnswered || g_lateTries >= kLateTries
                || g_busy.load() || now < g_lateNext)
                return;                          // -1 in ext: still asking / waiting
            ++g_lateTries;
            g_lateNext = now + kLateMs;
            uint8_t flags = kLateQuery | kTeamSwap;
            if (engine::flag::Absent("t2r-no-requeue.txt"))
                flags |= kRequeue;
            Ask(now, flags, 0.0f, 0.0f, 0xFF, 0xFF, 0xFF, false);
        }

        // ---- 0xE5 roster shadow (ext merge / TeamSwapSeen / TeamSwapApply) -----------
        constexpr size_t kEntry = kEntryBytes; // 0x32






        void SeedShadow()
        {
            // The lobby is read-only here: this is the ext's current table, copied into
            // our shadow. A menu-time / unreadable lobby yields an empty shadow.
            g_shadow.count = 0;
            std::memset(g_shadow.entry, 0, sizeof g_shadow.entry);
            const auto& mt = net::match::Get();
            for (int s = 0; s < kMaxNetPlayers && g_shadow.count < kMaxNetPlayers; ++s) {
                const auto& p = mt.players[s];
                if (!p.active) continue;
                RosterRow& e = g_shadow.Row(g_shadow.count++);
                e.slot = static_cast<uint8_t>(s);
                std::snprintf(e.name, sizeof e.name, "%s", p.name);
                e.team = static_cast<uint8_t>(p.team & 1);
            }
        }

        int FindSlot(int slot)
        {
            for (int i = 0; i < g_shadow.count; ++i)
                if (g_shadow.Row(i).slot == static_cast<uint8_t>(slot))
                    return i;
            return -1;
        }

        int TeamOfSlotLocal(int slot)
        {
            if (slot == net::session::MySlot() && g_swapOwnTeam >= 0)
                return g_swapOwnTeam;
            const int at = FindSlot(slot);
            return at >= 0 ? (g_shadow.Row(at).team & 1) : -1;
        }

        // A roster entry for the same name whose team changed: the banner the ext raises
        // from the merge, before the entry is overwritten.
        void TeamSwapSeen(const uint8_t* cur, const uint8_t* e, int me)
        {
            const auto& curE = *reinterpret_cast<const RosterRow*>(cur);
            const auto& ee = *reinterpret_cast<const RosterRow*>(e);
            const int nowTeam = ee.team & 1;
            if (ee.slot == static_cast<uint8_t>(me)
                || (curE.team & 1) == nowTeam
                || std::memcmp(curE.name, ee.name, sizeof ee.name) || !ee.name[0])
                return;
            const int mine = TeamOfSlotLocal(me);
            char text[96];
            std::snprintf(text, sizeof text,
                mine == nowTeam ? "%.24s JOINED YOUR TEAM"
                                : "%.24s MOVED TO THE ENEMY TEAM",
                reinterpret_cast<const char*>(e + 1));
            TO1_LOG("jip team swap: slot %u '%.24s' team %u -> %u (our team %d) - "
                    "banner '%s'%s\n", e[0], reinterpret_cast<const char*>(e + 1),
                cur[0x31], e[0x31], mine, text,
                kWriteLobby ? "" : " [engine banner gated]");
            if (kWriteLobby)
                HUD::SHOW_NOTIFICATION(text, 4.0f);
        }

        // ext's 0xE5 merge: prune entries the server no longer lists, replace known slots,
        // append new ones, keep our own entry and never take a fallback name over a real one.
        void ApplyRoster(int n)
        {
            const int me = net::session::MySlot();
            if (n > static_cast<int>(kMaxNetPlayers))
                n = static_cast<int>(kMaxNetPlayers);
            if (n < 0 || g_repN < 2 + static_cast<size_t>(n) * kEntry)
                return;

            // Listed mask / timestamp feed the ghost reaper; an empty reply is ignored so
            // an early server answer cannot wipe the shadow.
            uint32_t mask = 0;
            for (int i = 0; i < n; ++i) {
                const uint8_t sl = g_rep[2 + static_cast<size_t>(i) * kEntry];
                if (sl < 32)
                    mask |= 1u << sl;
            }
            g_listedMask = n > 0 ? mask : 0;
            g_listedAt = n > 0 ? engine::frame::Ms() : 0;

            if (me >= 0 && me < static_cast<int>(kMaxNetPlayers)) {
                for (int k = 0; k < g_shadow.count; ++k) {
                    if (g_shadow.Row(k).slot == static_cast<uint8_t>(me)) {
                        std::memcpy(g_own, g_shadow.entry[k], kEntry);
                        g_ownHave = true;
                        break;
                    }
                }
            }

            if (me >= 0 && me < static_cast<int>(kMaxNetPlayers) && n > 0) {
                for (int k = 0; k < g_shadow.count;) {
                    const uint8_t sl = g_shadow.entry[k][0];
                    bool listed = sl == static_cast<uint8_t>(me)
                        || (g_ownHave && !std::memcmp(g_shadow.entry[k] + 1, g_own + 1, 0x30));
                    for (int i = 0; i < n && !listed; ++i)
                        listed = g_rep[2 + static_cast<size_t>(i) * kEntry] == sl;
                    if (listed) {
                        ++k;
                        continue;
                    }
                    TO1_LOG("jip: roster slot %u '%.24s' not in the server's roster "
                            "- removed (shadow)\n", sl,
                        reinterpret_cast<const char*>(g_shadow.entry[k] + 1));
                    const int tail = g_shadow.count - k - 1;
                    if (tail > 0)
                        std::memmove(g_shadow.entry[k], g_shadow.entry[k + 1],
                            static_cast<size_t>(tail) * kEntry);
                    std::memset(g_shadow.entry[g_shadow.count - 1], 0, kEntry);
                    --g_shadow.count;
                }
            }

            for (int i = 0; i < n; ++i) {
                const uint8_t* e = g_rep + 2 + static_cast<size_t>(i) * kEntry;
                if (e[0] >= kMaxNetPlayers || e[0] == static_cast<uint8_t>(me))
                    continue;
                int at = FindSlot(e[0]);
                if (at < 0) {
                    if (g_shadow.count >= static_cast<int>(kMaxNetPlayers))
                        continue;
                    at = g_shadow.count++;
                    TO1_LOG("jip: roster +slot %u '%.24s' team %u (%d entries now)\n",
                        e[0], reinterpret_cast<const char*>(e + 1), e[0x31], g_shadow.count);
                } else if (std::memcmp(g_shadow.entry[at], e, kEntry)) {
                    uint8_t* cur = g_shadow.entry[at];
                    // The daemon's fallback name must not replace a real name we hold.
                    if (!std::strncmp(reinterpret_cast<const char*>(e + 1), "PLAYER ", 7)
                        && cur[1]
                        && std::strncmp(reinterpret_cast<const char*>(cur + 1), "PLAYER ", 7)) {
                        TO1_LOG("jip: roster slot %u name '%.24s' kept - server sent its "
                                "fallback '%.24s'\n", e[0],
                            reinterpret_cast<const char*>(cur + 1),
                            reinterpret_cast<const char*>(e + 1));
                        uint8_t keep[0x30];
                        std::memcpy(keep, cur + 1, sizeof keep);
                        std::memcpy(cur, e, kEntry);
                        std::memcpy(cur + 1, keep, sizeof keep);
                        continue;
                    }
                    TeamSwapSeen(cur, e, me);
                    TO1_LOG("jip: roster slot %u '%.24s' team %u updated\n",
                        reinterpret_cast<const RosterRow*>(e)->slot,
                        reinterpret_cast<const RosterRow*>(e)->name,
                        reinterpret_cast<const RosterRow*>(e)->team);
                } else {
                    continue;
                }
                std::memcpy(g_shadow.entry[at], e, kEntry);
            }

            // Put our own entry back if an early / partial reply removed it.
            if (g_ownHave && g_own[0] == static_cast<uint8_t>(me)
                && FindSlot(me) < 0
                && g_shadow.count < static_cast<int>(kMaxNetPlayers)) {
                std::memcpy(g_shadow.entry[g_shadow.count++], g_own, kEntry);
                TO1_LOG("jip: our own entry (slot %u '%.24s' team %u) was missing - "
                        "put back (%d entries now)\n", me,
                    reinterpret_cast<const char*>(g_own + 1), g_own[0x31], g_shadow.count);
            }
        }

        // Trailing [0xA7][k][k x (slot, team)] block. Only our own slot applies, and only
        // to the three places winmm keeps our team; all three writes stay gated here.
        void ParseSwap(int n)
        {
            if (n > static_cast<int>(kMaxNetPlayers))
                n = static_cast<int>(kMaxNetPlayers);
            const size_t at = 2 + static_cast<size_t>(n) * kEntry + 1; // after the wave byte
            if (g_repN < at + 2 || g_rep[at] != kOpSwap)
                return;
            int k = g_rep[at + 1] > 8 ? 8 : g_rep[at + 1];
            if (g_repN < at + 2 + static_cast<size_t>(k) * 2)
                k = static_cast<int>((g_repN - at - 2) / 2);
            if (k <= 0)
                return;

            const int me = net::session::MySlot();
            if (me < 0 || me >= static_cast<int>(kMaxNetPlayers)
                || net::match::Get().MatchExpired())
                return;                         // teams stay as they ended
            const uint8_t* blk = g_rep + at + 2;
            for (int i = 0; i < k; ++i) {
                const int slot = blk[i * 2];
                const int team = blk[i * 2 + 1];
                if (slot != me || (team != 0 && team != 1))
                    continue;
                const int pos = FindSlot(me);
                const int oldCtx = static_cast<int>(net::match::Get().MyTeam());
                const int oldRos = pos >= 0 ? g_shadow.entry[pos][0x31] : -1;
                const int have = oldRos;   // the peer record mirrored the roster team
                const int to0 = oldCtx;
                if (oldCtx == team && (pos < 0 || oldRos == team)
                    && (have < 0 || have == team))
                    return;                     // already on that team

                if (pos >= 0)
                    g_shadow.entry[pos][0x31] = static_cast<uint8_t>(team);
                if (g_ownHave && g_own[0] == static_cast<uint8_t>(me))
                    g_own[0x31] = static_cast<uint8_t>(team);
                g_swapOwnTeam = team;
                const int to1 = static_cast<int>(net::match::Get().MyTeam());
                TO1_LOG("jip team swap: WE moved to team %d (slot %u): ctx+0x1c %d -> %u, "
                        "roster[%d][0x31] %d -> %d, record +0x48 %d -> %d, TeamOf %d -> %d"
                        "%s\n", team, me, oldCtx, kWriteLobby ? team : oldCtx, pos, oldRos,
                    pos >= 0 ? team : -1, have, have >= 0 && kWriteLobby ? team : have,
                    to0, to1, kWriteLobby ? "" : " [engine writes gated]");
                if (!kWriteLobby)
                    continue;
                if (pos >= 0)
                    g_shadow.entry[pos][0x31] = static_cast<uint8_t>(team);
                if (oldCtx != team)
                    HUD::SHOW_NOTIFICATION("YOU WERE MOVED TO THE OTHER TEAM", 5.0f);
            }
        }

        // ---- ghost peer reaping (ext GhostPeerReap) --------------------------------------
        void ReapTick(uint64_t now)
        {
            static int off = -1;
            static uint64_t check = 0;
            static uint64_t since[kMaxNetPlayers]{};
            static uint32_t lastStamp[kMaxNetPlayers]{};
            static uint32_t reaped = 0;

            if (now - check > 2000) {
                check = now;
                const int o = engine::flag::Absent("t2r-ghost-peer-old.txt") ? 0 : 1;
                if (o != off) {
                    TO1_LOG("ghost peer: %s\n", o
                        ? "off (t2r-ghost-peer-old.txt)" : "on");
                    off = o;
                }
            }
            if (off || !g_listedAt || now - g_listedAt > kListedMaxMs
                || !net::match::Get().InLiveMatch()) {
                std::memset(since, 0, sizeof since);
                return;
            }
            const int me = net::session::MySlot();
            for (int s = 0; s < static_cast<int>(kMaxNetPlayers); ++s) {
                if (s == me)
                    continue;
                const bool listed = (g_listedMask >> s) & 1u;
                if (listed)
                    reaped &= ~(1u << s);
                const uint32_t stamp = NetAnimRxStampMs(s);
                const bool active = net::session::PeerActive(s);
                // The current host is never a ghost (slot 0 in this build's winmm table);
                // no active peer / a fresh anim publish also clears the silence clock.
                if (!active || s == 0 || listed || (reaped >> s) & 1u
                    || stamp != lastStamp[s]) {
                    lastStamp[s] = stamp;
                    since[s] = 0;
                    continue;
                }
                if (!since[s]) {
                    since[s] = now;
                    if (!((g_ghostLogged >> s) & 1u)) {
                        g_ghostLogged |= 1u << s;
                        TO1_LOG("ghost peer: slot %u is not in the server's roster and has "
                                "not published an anim - candidate (%.0f s silence window)%s\n",
                            s, static_cast<double>(kGhostSilentMs) / 1000.0,
                            kApplyGhostPeers ? "" : " [drop gated]");
                    }
                    continue;
                }
                if (now - since[s] < kGhostSilentMs)
                    continue;
                TO1_LOG("ghost peer: slot %u silent %.0f s - %s (puppet removed%s)\n", s,
                    static_cast<double>(now - since[s]) / 1000.0,
                    kApplyGhostPeers ? "dropped" : "drop gated (ext owns the peer table)",
                    net::session::IsHost() ? ", peer entry cleared" : "");
                if (kApplyGhostPeers)
                    net::session::DropPeerForReaper(s, "ghost roster");
                since[s] = 0;
                reaped |= 1u << s;
            }
        }

        // ---- reply (ext FeatureJoinInProgress's reply section) ----------------------
        void ApplyReply()
        {
            if (g_repN < 2)
                return;

            // Newer servers append one byte after the roster: 0x80 present, bit0 wave
            // respawn, bits 1-4 the test-server flags. Older servers send no such byte;
            // 0 then means "default" exactly as in the ext.
            const int n = g_rep[1] > 8 ? 8 : static_cast<int>(g_rep[1]);
            const int at = 2 + n * 0x32;
            const uint8_t tf = g_repN > at && (g_rep[at] & 0x80)
                ? static_cast<uint8_t>(g_rep[at] & 0x78) : 0;
            if (tf != g_lastTestFlags) {
                TO1_LOG("test server: flags %02x (free camera %s, Supply Raid clock %s, lives %s, AFK removal %s)\n",
                    tf, tf & 0x08 ? "allowed" : "off", tf & 0x10 ? "x2" : "normal",
                    tf & 0x20 ? "x2" : "normal", tf & 0x40 ? "OFF" : "on");
                g_lastTestFlags = tf;
                net::daemon::SetTestFlags(tf);
            }

            if (!g_rep[0]) {
                g_off = 1;
                TO1_LOG("jip: server has join in progress off - not asking again this match\n");
                return;                        // ext: no roster in a disabled reply
            }

            // The ext merges the reply into LobbyObj(). We do the identical algorithm
            // against a native shadow (seeded from the read-only engine view), then parse
            // the optional in-match team-swap block after the wave byte.
            SeedShadow();
            const int rosterN = n > static_cast<int>(kMaxNetPlayers)
                ? static_cast<int>(kMaxNetPlayers) : n;
            ApplyRoster(rosterN);
            ParseSwap(rosterN);
        }

    }

    void Tick()
    {
        const uint64_t now = engine::frame::Ms();
        // ext calls JipLateQuery() independently of the report sidecar (only its own
        // g_noJipSafe gate disables it). Outside states 4..6 it clears a stale "yes" so
        // the next, normal match does not inherit a JIP answer.
        LateQuery(now);

        if (Off())
            return;

        const bool live = net::session::Role() != NetRole::None && net::gui2::InMatch();
        if (!live) {
            if (g_inMatch)
                TO1_LOG("jip: left the match - clock report stopped\n");
            g_inMatch = 0;
            g_off = 0;
            g_nextAsk = 0;
            g_fails = 0;
            g_have.store(0);
            return;
        }
        if (!g_inMatch) {
            g_inMatch = 1;
            ++g_gen;
            g_off = 0;
            g_nextAsk = 0;
            g_fails = 0;
            g_have.store(0);
            TO1_LOG("jip: clock report on (%u s, AFK trailer via afk.c)\n",
                static_cast<unsigned>(net::session::IsHost() ? kHostMs / 1000 : kClientMs / 1000));
        }

        const int have = g_have.exchange(0);
        if (have == 1 && g_repGen.load() == g_gen) {
            g_fails = 0;
            ApplyReply();
        } else if (have == 1) {
            g_fails++;                            // reply from the previous match
        } else if (have == 2 || have == 3) {
            // ext: only an "enabled 0" answer stops the reports. A dead tunnel is
            // retried, slowly after three misses, so the daemon can come back.
            if (++g_fails == 3)
                TO1_LOG("jip: server did not answer 3 times - retrying every 20 s\n");
        }

        // ext calls GhostPeerReap() every in-match tick, before its `off` early return:
        // a server with JIP disabled can still leave a stale peer behind after a handover.
        ReapTick(now);

        if (g_off || now < g_nextAsk || g_busy.load())
            return;

        const NetTimerSync t = net::gui2::MatchSnapshot();
        uint8_t flags = 0;
        if (t.duration > 0.0f && t.duration < 36000.0f
            && t.remaining >= 0.0f && t.remaining <= t.duration + 1.0f)
            flags |= kClockValid;
        if (net::gui2::ScoreboardShowing() || net::gui2::MatchExpired())
            flags |= kMatchOver;
        // The server only issues a requeue ticket to clients that asked for it with the clock
        // report. Same sidecar file requeue.c reads, so a cutover disables both at once.
        if (engine::flag::Absent("t2r-no-requeue.txt", 300))
            flags |= kRequeue;
        // Asking for the [0xA7] swap block is a cutover: until kRequestTeamSwap flips, the
        // parser above only sees a block if an older / third-party daemon sends one anyway.
        if (kRequestTeamSwap && engine::flag::Absent("t2r-no-team-swap.txt", 300))
            flags |= kTeamSwap;

        const int myTeam = net::match::Get().TeamOf(net::session::MySlot());
        Ask(now, flags, t.remaining, t.duration,
            myTeam, net::gui2::GetBlueLives(), net::gui2::GetRedLives());
    }

    namespace {

        // The mod-owned subset of the ext's kit carry: armour and the parts balance.
        // Upgrades / purchasable / utilities need native state readers this port
        // does not have, so they are not carried (documented in jip-report.hpp).
        // The carried utilities, ext KEEP_UTIL (read / given through the
        // native player inventory).
        inline constexpr const char* const kKitUtil[] = {
            "health-kit", "molotov", "smoke-bomb", "pipe-bomb", "shiv" };
        inline constexpr int kKitUtilN = static_cast<int>(sizeof kKitUtil / sizeof kKitUtil[0]);

        struct Kit {
            bool     valid = false, given = false;
            uint64_t at = 0;
            float    helm = 0.0f, vest = 0.0f;
            int      parts = 0;
            int      util[kKitUtilN]{};
        };
        Kit g_kit;

        bool KitOff()
        {
            return engine::flag::Present("t2r-no-kit-carry.txt", 120);
        }
        void KitTake()
        {
            if (KitOff()) { g_kit = Kit{}; return; }
            g_kit = Kit{};
            g_kit.valid = true;
            g_kit.at = engine::frame::Ms();
            g_kit.helm = gameplay::armor::LocalHelm();
            g_kit.vest = gameplay::armor::LocalVest();
            g_kit.parts = gameplay::purchase::PartsBalance();
            for (int i = 0; i < kKitUtilN; ++i)
                g_kit.util[i] = static_cast<int>(PLAYER::ITEM_QTY(SID(kKitUtil[i])));
            TO1_LOG("kit carry: left the match - kept armour %.0f/%.0f, %d parts, utilities (5 min)\n",
                static_cast<double>(g_kit.helm), static_cast<double>(g_kit.vest),
                g_kit.parts);
        }
        void KitDrop(const char* why)
        {
            if (g_kit.valid)
                TO1_LOG("kit carry: dropped (%s)\n", why);
            g_kit = Kit{};
        }
        void KitGive()
        {
            if (!g_kit.valid || g_kit.given) return;
            if (engine::frame::Ms() - g_kit.at > 300000) { KitDrop("expired"); return; }
            g_kit.given = true;
            gameplay::armor::SetLocal(g_kit.helm, g_kit.vest);
            gameplay::armor::Broadcast();
            const int cur = gameplay::purchase::PartsBalance();
            if (g_kit.parts > cur)
                net::replication::AwardParts(g_kit.parts - cur, net::session::MySlot(),
                    "Parts Kept");
            for (int i = 0; i < kKitUtilN; ++i) {
                const int have = static_cast<int>(PLAYER::ITEM_QTY(SID(kKitUtil[i])));
                if (g_kit.util[i] > have)
                    PLAYER::GIVE_ITEM(SID(kKitUtil[i]),
                        static_cast<uint64_t>(g_kit.util[i] - have));
            }
            TO1_LOG("kit carry: back in the same match - armour %.0f/%.0f, parts %d -> %d\n",
                static_cast<double>(g_kit.helm), static_cast<double>(g_kit.vest), cur,
                g_kit.parts);
        }

    } // namespace

    void Reset()
    {
        // The mod-owned kit carry snapshot: taken while the leaving match is
        // still the live one (liveness resets later in ResetRuntime).
        if (net::match::liveness::Live())
            KitTake();
        ++g_gen;                                  // a reply from the old match is dropped
        g_inMatch = 0;
        g_off = 0;
        g_fails = 0;
        g_nextAsk = 0;
        g_repN = 0;
        g_have.store(0);
        g_repGen.store(0);
        g_shadow = RosterShadow{};
        g_ownHave = false;
        std::memset(g_own, 0, sizeof g_own);
        g_listedMask = 0;
        g_listedAt = 0;
        g_swapOwnTeam = -1;
        g_ghostLogged = 0;
        g_lateTries = 0;
        g_lateAnswered = false;
        g_lateNext = 0;
        LateReset();
        // g_busy is owned by the worker; it clears itself when the request finishes.
    }

    // ---- read-only view of the merged shadow ---------------------------------------------
    int RosterCount()
    {
        return g_shadow.count;
    }

    const uint8_t* RosterRow(int index)
    {
        return index >= 0 && index < g_shadow.count
            ? g_shadow.entry[index] : nullptr;
    }

    int TeamOfSlot(int slot)
    {
        return TeamOfSlotLocal(slot);
    }

    int OwnTeam()
    {
        return g_swapOwnTeam;
    }

    uint32_t ListedSlots()
    {
        return g_listedMask;
    }

    uint64_t ListedMs()
    {
        return g_listedAt;
    }

    // ---- flag-0x04 late-join answers (read-only) ------------------------------------
    int LateAnswer()
    {
        return g_lateAns.load();
    }

    int BackAnswer()
    {
        return g_backAns.load();
    }

    int KitCarryDecision()
    {
        // ext KitCarryGive's wire half only: 0 = wait for the answer, 1 = restore the
        // carried kit, 2 = drop it (a different match). The state restoration itself is
        // NOT ported: upgrades / armour / purchasable / utilities / parts have no mod
        // equivalent yet, so no code consumes this to write inventory state.
        const int late = g_lateAns.load();
        if (!late)
            return 0;
        const int decision = (late == 2 && g_backAns.load()) ? 1 : 2;
        if (decision == 1) KitGive();
        else               KitDrop("this is another match");
        return decision;
    }

}
