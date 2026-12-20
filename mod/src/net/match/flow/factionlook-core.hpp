#pragma once

#include "net/protocol/net-protocol.hpp"
#include "engine/core/math.hpp"

#include <cstdint>

// Faction look sync - the protocol part of tools/ext/faction_look_core.h:
// every player owns its look; the message says [team][cur][next][seq][FL_VER][ctr]
// and the counter drops stale / reordered copies. The puppet-look application
// is the owner's (it needs the look setter).
namespace net::match::factionlook::core {

    inline constexpr uint8_t kUnknown = 0xFF;   // FL_UNKNOWN
    inline constexpr int     kMaxPeers = kMaxNetPlayers;

    // One sender's last accepted look message.
    struct Peer {
        bool     valid = false;
        uint8_t  team = kUnknown;
        uint8_t  cur = kUnknown;
        uint8_t  next = kUnknown;
        uint8_t  ctr = 0;
        uint16_t seq = 0;
        uint64_t seqMs = 0;    // when its life began (the message)
        uint64_t lastMs = 0;   // its last accepted message
    };

    inline constexpr int kLookN = 8;   // FL_N
    inline constexpr int kMaleN = 6;   // FL_MALE_N

    // A shown puppet look (the ext's FlShownT, the fields the state rules read).
    struct Shown {
        bool     valid = false;
        uint8_t  team = kUnknown;
        uint8_t  idx = kUnknown;
        bool     died = false;
        bool     bound = false;
        uint8_t  heals = 0;
        uint16_t seq = 0;
        uint64_t ms = 0;
    };

    struct State {
        Peer  peer[kMaxPeers];
        Shown shown[kMaxPeers];
        uint8_t prevState = 0;      // the match state last seen
        bool    loadSpawned = false; // this match load already had its first own spawn
        uint8_t team = kUnknown, teamKnown = 0;
        uint8_t cur = kUnknown, next = kUnknown;
        uint8_t pickLo = 0, pickHi = kMaleN;   // our pool (ext pick_lo/pick_hi)
        uint64_t rng = 0x9e3779b97f4a7c15ULL;
        uint8_t warm[2] = {};      // per team: looks already spawned here (ext warm)
        uint16_t seq = 0;         // own spawns (lives) so far
        uint8_t  ctr = 0;         // own message counter
        uint64_t spawnMs = 0;     // the last own life start
    };

    // The one instance the owner and the spawn hook share.
    inline State g_state;

    // ext FlCoreRand: the 64-bit xorshift, in engine::math.
    inline uint64_t Rand(uint64_t& rng) { return ::engine::math::XorShift64(rng); }

    // ext FlCorePick: a look for one life, avoiding what is shown / announced
    // (relaxed in that order when the pool is too small).
    inline uint8_t Pick(State& s, int me, int team, uint8_t avoid)
    {
        int tc = 0, tn = 0;
        for (int i = 0; i < kMaxPeers; ++i) {
            if (i == me) continue;
            const Shown& sh = s.shown[i];
            const Peer&  p = s.peer[i];
            if (sh.valid && sh.team == team && sh.idx < kLookN && !sh.died) tc |= 1 << sh.idx;
            if (p.valid && p.team == team) {
                if (p.cur < kLookN) tc |= 1 << p.cur;
                if (p.next < kLookN) tn |= 1 << p.next;
            }
        }
        const int own = avoid < kLookN ? 1 << avoid : 0;
        const int masks[6] = { tc | tn | own, tc | tn, tc | own, tc, own, 0 };
        for (int m = 0; m < 6; ++m) {
            uint8_t cand[kLookN];
            int n = 0;
            for (int i = s.pickLo; i < s.pickHi && i < kLookN; ++i)
                if (!((masks[m] >> i) & 1)) cand[n++] = static_cast<uint8_t>(i);
            if (n) return cand[Rand(s.rng) % static_cast<uint64_t>(n)];
        }
        return 0;
    }

    // ext FlCoreWarm: a look was spawned on this client - its art is streamed in.
    inline void Warm(State& s, int team, int idx)
    {
        if (team >= 0 && team <= 1 && idx >= 0 && idx < kLookN)
            s.warm[team] |= static_cast<uint8_t>(1 << idx);
    }

    // ext FlCoreSetPool: which looks WE may pick; a coming life outside the
    // new range is re-picked. 1 = it changed.
    inline bool SetPool(State& s, int me, int lo, int hi)
    {
        if (lo < 0 || hi > kLookN || lo >= hi
            || (s.pickLo == lo && s.pickHi == hi))
            return false;
        s.pickLo = static_cast<uint8_t>(lo);
        s.pickHi = static_cast<uint8_t>(hi);
        if (s.teamKnown && (s.next < lo || s.next >= hi))
            s.next = Pick(s, me, s.team, s.cur);
        return true;
    }

    inline constexpr uint8_t kVer = 3;   // FL_VER

    // ext FlCoreMsg: fill the wire message from our state. 0 = not ready.
    inline int Msg(State& s, FactionLookMsg& m)
    {
        if (!s.teamKnown || s.next >= kLookN)
            return 0;
        m.team = s.team;
        m.cur = s.seq && s.cur < kLookN ? s.cur : kUnknown;
        m.next = s.next;
        m.seq = s.seq;
        m.ver = kVer;
        m.counter = ++s.ctr;
        return static_cast<int>(sizeof m);
    }

    // ext FlCoreOwnSpawn: an own spawn starts a life. START = one life per match
    // load; RESPAWN = always a new life (1.5 s guard). 1 = a new life (send the
    // message), -1 = team unknown, 0 = not a new life.
    inline int OwnSpawn(State& s, int me, int kind, uint64_t now)
    {
        enum { kStart = 0, kRespawn = 1 };   // FL_SPAWN_START / _RESPAWN
        if (!s.teamKnown || s.next >= kLookN)
            return -1;
        const bool same = kind == kStart
            ? (s.seq && s.loadSpawned)
            : (s.seq && now - s.spawnMs < 1500);
        s.loadSpawned = true;
        if (same)
            return 0;
        s.spawnMs = now;
        ++s.seq;
        s.cur = s.next;
        s.next = Pick(s, me, s.team, s.cur);
        return 1;
    }

    inline constexpr int kPupDead = -2;      // FL_PUP_DEAD
    inline constexpr int kPupNoMsg = -1;     // FL_PUP_NOMSG
    inline constexpr uint64_t kFreshMs = 2000;  // FL_FRESH_MS
    enum { kPupCreate = 0, kPupRespawn = 1 };   // FL_PUP_CREATE / _RESPAWN

    // ext FlCorePuppetSpawn: which look a puppet spawn shows. Returns the look
    // index, or kPupDead / kPupNoMsg. `how` names the decision.
    inline int PuppetSpawn(State& s, int me, int slot, int kind, bool peerDead,
                           uint64_t now, const char** how)
    {
        if (how) *how = "";
        if (slot >= kMaxPeers || slot == me) return kPupNoMsg;
        if (peerDead) return kPupDead;
        Peer&  m = s.peer[slot];
        Shown& sh = s.shown[slot];
        if (!m.valid) {
            if (!sh.valid || sh.died) {
                sh = Shown{};
                sh.valid = true;
                sh.idx = kUnknown;
                sh.team = 0xFF;
                sh.ms = now;
            }
            if (how) *how = "no message yet, winmm's string";
            return kPupNoMsg;
        }
        const bool ahead = static_cast<int16_t>(sh.seq - m.seq) >= 0;
        if (kind == kPupRespawn) {
            const bool shownOlder = !sh.valid || !sh.bound || !ahead;
            if (m.seq && m.cur < kLookN && shownOlder && now - m.seqMs <= kFreshMs) {
                sh.idx = m.cur; sh.seq = m.seq;
                if (how) *how = "respawn, their new life (message first)";
            } else {
                sh.idx = m.next; sh.seq = static_cast<uint16_t>(m.seq + 1);
                if (how) *how = "respawn, their coming life";
            }
            sh.valid = sh.bound = true;
            sh.team = m.team; sh.died = false; sh.heals = 0; sh.ms = now;
            return sh.idx;
        }
        if (sh.valid && !sh.died && sh.bound && sh.team == m.team
            && sh.idx < kLookN && ahead) {
            if (how) *how = "kept (same life)";
            return sh.idx;
        }
        if (sh.valid && sh.died && sh.bound && ahead) {
            sh.idx = m.next; sh.seq = static_cast<uint16_t>(m.seq + 1);
            if (how) *how = "their coming life";
        } else if (m.seq && m.cur < kLookN) {
            sh.idx = m.cur; sh.seq = m.seq;
            if (how) *how = "their current life";
        } else {
            sh.idx = m.next; sh.seq = static_cast<uint16_t>(m.seq + 1);
            if (how) *how = "their coming life (not spawned yet)";
        }
        sh.valid = sh.bound = true;
        sh.team = m.team; sh.died = false; sh.heals = 0; sh.ms = now;
        return sh.idx;
    }

    // ext FlCorePuppetDead: the puppet died - its shown look is stale.
    inline void PuppetDead(State& s, int slot)
    {
        if (slot < kMaxPeers && s.shown[slot].valid) s.shown[slot].died = true;
    }

    // ext FlCorePeerReset: the slot was reused - forget everything about it.
    inline void PeerReset(State& s, int slot)
    {
        if (slot < kMaxPeers) { s.peer[slot] = Peer{}; s.shown[slot] = Shown{}; }
    }

    // ext FlCoreHealWant: the heal look of the puppet, -1 when unknown.
    inline int HealWant(const State& s, int me, int slot)
    {
        if (slot >= kMaxPeers || slot == me) return -1;
        const Peer&  m = s.peer[slot];
        const Shown& sh = s.shown[slot];
        if (!m.valid || !sh.valid || sh.died || !sh.bound || !m.seq || m.cur >= kLookN)
            return -1;
        if (sh.seq == m.seq) return m.cur;
        if (sh.seq == static_cast<uint16_t>(m.seq + 1) && m.lastMs > sh.ms + 2000)
            return m.cur;      // predicted a life that never came
        return -1;
    }

    // ext FlCoreHealed: the healed look is on the puppet now.
    inline void Healed(State& s, int slot, uint64_t now)
    {
        if (slot >= kMaxPeers) return;
        Shown& sh = s.shown[slot];
        sh.idx = s.peer[slot].cur;
        sh.team = s.peer[slot].team;
        sh.seq = s.peer[slot].seq;
        sh.heals++;
        sh.ms = now;
    }

    // ext FlCoreRebind: the healed look is what the puppet already has - take
    // the sender's life as the one it shows.
    inline void Rebind(State& s, int slot)
    {
        if (slot >= kMaxPeers) return;
        Shown& sh = s.shown[slot];
        sh.idx = s.peer[slot].cur;
        sh.team = s.peer[slot].team;
        sh.seq = s.peer[slot].seq;
    }

    // ext FlCoreShown: what the puppet shows now (-1 = unknown).
    inline int ShownOf(const State& s, int slot, int* team)
    {
        if (slot >= kMaxPeers) return -1;
        const Shown& sh = s.shown[slot];
        if (!sh.valid || sh.idx >= kLookN || sh.team > 1) return -1;
        if (team) *team = sh.team;
        return sh.idx;
    }

    // The faction look pool names (ext FACTION_LOOKS): [team][index].
    // EMPTY until the game's look names are provided - an unknown index keeps
    // the roster look, so nothing is invented here.
    inline constexpr const char* kLooks[2][kLookN] = {
        { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr },
        { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr },
    };

    // The look name for a shown index, or nullptr (unknown / not provided).
    inline const char* LookName(int team, int idx)
    {
        if (team < 0 || team > 1 || idx < 0 || idx >= kLookN) return nullptr;
        return kLooks[team][idx];
    }

    // ext FlCoreNextFix: teammates' looks must differ - our coming look must
    // not be a teammate's current look, nor the coming look a LOWER-slot
    // teammate announced (the higher slot gives way, so both sides agree).
    // Returns 1 when `next` was re-picked.
    inline bool NextFix(State& s, int me)
    {
        if (!s.teamKnown || s.next >= kLookN) return false;
        for (int i = 0; i < kMaxPeers; ++i) {
            const Peer& p = s.peer[i];
            if (i == me || !p.valid || p.team != s.team) continue;
            if (p.cur == s.next || (i < me && p.next == s.next)) {
                const uint8_t old = s.next;
                s.next = Pick(s, me, s.team, s.seq ? s.cur : kUnknown);
                return s.next != old;
            }
        }
        return false;
    }

    // ext FlCoreSetTeam: 1 = the next look changed; the current look resets on a team change.
    inline bool SetTeam(State& s, int me, int raw)
    {
        if (raw != 0 && raw != 1) return false;
        if (s.teamKnown && s.team == raw && s.next < kLookN) return false;
        const bool changed = s.teamKnown && s.team != raw;
        s.team = static_cast<uint8_t>(raw);
        s.teamKnown = 1;
        s.next = Pick(s, me, s.team, kUnknown);
        if (changed) s.cur = kUnknown;
        return true;
    }

    // ext FlCoreState: match boundaries (leaving the load / match states 3..6, or
    // 6 -> not 6) start a new epoch: every shown puppet look is marked died.
    // Returns the edge.
    inline bool MatchState(State& s, uint8_t st)
    {
        const bool was = s.prevState >= 3 && s.prevState <= 6;
        const bool in  = st >= 3 && st <= 6;
        const bool edge = (was && !in) || (s.prevState == 6 && st != 6);
        s.prevState = st;
        if (edge) {
            s.loadSpawned = false;
            for (Shown& sh : s.shown)
                if (sh.valid) sh.died = true;
        }
        return edge;
    }

    // Accept a message from `slot`: false for a stale / reordered copy.
    inline bool Recv(State& s, int slot, const FactionLookMsg& m, uint64_t now = 0)
    {
        if (slot < 0 || slot >= kMaxPeers) return false;
        Peer& p = s.peer[slot];
        if (p.valid) {
            const int d = static_cast<int8_t>(static_cast<uint8_t>(m.counter - p.ctr));
            if (d <= 0) return false;      // stale / reordered
        }
        if (!p.valid || p.seq != m.seq)
            p.seqMs = now;          // its life began
        p.valid = true;
        p.team = m.team;
        p.cur = m.cur;
        p.next = m.next;
        p.seq = m.seq;
        p.ctr = m.counter;
        p.lastMs = now;
        return true;
    }

} // namespace net::match::factionlook::core
