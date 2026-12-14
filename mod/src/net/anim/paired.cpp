// ported from tools/ext/paired.c (the g_ps surface bloodbuild reads; the wire / placement are
// not ported -- the mod's own execution system drives the halves)

#include "paired.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/config/flag.hpp"
#include "net/match/net-player.hpp"
#include "net/anim/psync.hpp"
#include <cstring>
#include <windows.h>

namespace net::anim::paired {

    namespace {

        State  g_ps;            // ext g_ps (the subset above)
        uint32_t g_counter;     // ext g_psCounter

        AbortFn g_abortFn;      // ext paired.c: psync_abort -> the consumer's cancel (BbCancelPair)

        // ext g_ps.t0 / g_frame at the move's start. Both clocks are advanced by
        // boot::FrameTick before any producer below runs.
        void StampStart(State& s)
        {
            s.t0Ms = Ms();
            s.playMs = s.t0Ms;
            s.startFrame = engine::frame::Count();
            s.shotI = 0;
            // ext g_ps.start_loc / start_ok: each body before the start
            for (int k = 0; k < 2; ++k) {
                const uint64_t ent = k ? s.entVic : s.entAtt;
                s.startOk[k] = ent && engine::object::EntityWorld(static_cast<StringId64>(ent), s.startLoc[k]);
                if (!s.startOk[k]) s.startLoc[k][0] = s.startLoc[k][1] = s.startLoc[k][2] = 0.0f;
            }
        }

        void CopyShots(State& s, const uint16_t* shots, const uint8_t* aim, int nshot)
        {
            s.nshot = 0;
            s.shotI = 0;
            if (!shots || !aim)
                return;
            if (nshot < 0)
                nshot = 0;
            if (nshot > 6)
                nshot = 6;
            for (int i = 0; i < nshot; ++i) {
                s.shots[i] = shots[i];
                s.aim[i] = aim[i];
            }
            s.nshot = nshot;
        }

    }

    const State& Get()
    {
        return g_ps;
    }

    double Ms()
    {
        return engine::frame::NowMs();
    }

    bool Active()
    {
        return g_ps.role != 0;
    }

    uint32_t NextUidSeed() noexcept
    {
        return ++g_counter;
    }

    void SetKind(int kind) noexcept { g_ps.kind = kind; }

    void BeginAttacker(int attSlot, int vicSlot, uint64_t vicSid, uint64_t weapon, uint64_t move, float killS)
    {
        g_ps = State{};
        g_ps.role = 1;
        g_ps.kind = kMeleeExec;
        g_ps.uid = ++g_counter;
        g_ps.att = attSlot;             // our own slot (ext g_ps.att)
        g_ps.vic = vicSlot;
        g_ps.entAtt = SID("player");
        g_ps.entVic = vicSid;
        g_ps.flags = kFLethal;          // the mod's execution kills the victim
        g_ps.weapon = weapon;
        g_ps.move = move;
        g_ps.killS = killS;
        StampStart(g_ps);
    }

    void BeginRevive(int attSlot, int vicSlot, uint64_t vicSid, uint64_t move, float killS)
    {
        g_ps = State{};
        g_ps.role = 1;
        g_ps.kind = kRevive;
        g_ps.uid = ++g_counter;
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;
        g_ps.entAtt = SID("player");
        g_ps.entVic = vicSid;
        g_ps.flags = 0;                 // revive is not lethal
        g_ps.move = move;
        g_ps.killS = killS;
        StampStart(g_ps);
    }

    void BeginVictim(int attSlot, int vicSlot, uint64_t attSid, uint64_t move, float killS)
    {
        g_ps = State{};
        g_ps.role = 2;
        g_ps.kind = kMeleeExec;
        g_ps.uid = ++g_counter;
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;             // our own slot (ext g_ps.vic)
        g_ps.entAtt = attSid;
        g_ps.entVic = SID("player");
        g_ps.flags = kFLethal;          // we are being executed: the attacker's half kills us
        g_ps.weapon = 0;                // not carried on the sync event
        g_ps.move = move;
        g_ps.killS = killS;
        StampStart(g_ps);
    }

    void BeginPulloutAttacker(int attSlot, int vicSlot, uint64_t vicSid,
                              uint64_t uid, uint64_t move)
    {
        g_ps = State{};
        g_ps.role = 1;
        g_ps.kind = kCtxdown;
        g_ps.uid = static_cast<uint32_t>(uid ? uid : ++g_counter);
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;
        g_ps.entAtt = SID("player");
        g_ps.entVic = vicSid;
        g_ps.flags = 0;                 // the counter, not a lethal execution
        g_ps.move = move;
        StampStart(g_ps);
    }

    void BeginPulloutVictim(int attSlot, int vicSlot, uint64_t attSid,
                            uint64_t uid, uint64_t move)
    {
        g_ps = State{};
        g_ps.role = 2;
        g_ps.kind = kCtxdown;
        g_ps.uid = static_cast<uint32_t>(uid ? uid : ++g_counter);
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;
        g_ps.entAtt = attSid;
        g_ps.entVic = SID("player");
        g_ps.flags = 0;
        g_ps.move = move;
        StampStart(g_ps);
    }

    void BeginCtxdown(int attSlot, int vicSlot, uint64_t vicSid, uint64_t move, float killS)
    {
        BeginAttacker(attSlot, vicSlot, vicSid, 0, move, killS);
        g_ps.kind = kCtxdown;
    }

    void BeginBodyShieldAttacker(int attSlot, int vicSlot, uint64_t vicSid,
                                 uint32_t uid, uint64_t move)
    {
        g_ps = State{};
        g_ps.role = 1;
        g_ps.kind = kBodyShield;
        g_ps.uid = uid ? uid : ++g_counter;
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;
        g_ps.entAtt = SID("player");
        g_ps.entVic = vicSid;
        g_ps.flags = 0;
        g_ps.move = move;
        StampStart(g_ps);
    }

    void BeginBodyShieldVictim(int attSlot, int vicSlot, uint64_t attSid,
                               uint32_t uid, uint64_t move)
    {
        g_ps = State{};
        g_ps.role = 2;
        g_ps.kind = kBodyShield;
        g_ps.uid = uid ? uid : ++g_counter;
        g_ps.att = attSlot;
        g_ps.vic = vicSlot;
        g_ps.entAtt = attSid;
        g_ps.entVic = SID("player");
        g_ps.flags = 0;
        g_ps.move = move;
        StampStart(g_ps);
    }

    void BeginGunExec(int attSlot, int vicSlot, uint64_t vicSid, uint64_t weapon,
                      uint64_t move, float killS,
                      const uint16_t* shots, const uint8_t* aim, int nshot)
    {
        BeginAttacker(attSlot, vicSlot, vicSid, weapon, move, killS);
        g_ps.kind = kGunExec;
        CopyShots(g_ps, shots, aim, nshot);
    }

    void BeginGunExecVictim(int attSlot, int vicSlot, uint64_t attSid, uint64_t move,
                            float killS,
                            const uint16_t* shots, const uint8_t* aim, int nshot)
    {
        BeginVictim(attSlot, vicSlot, attSid, move, killS);
        g_ps.kind = kGunExec;
        CopyShots(g_ps, shots, aim, nshot);
    }

    void SetDurations(float attDur, float vicDur) noexcept
    {
        g_ps.attDur = attDur > 0.0f ? attDur : 0.0f;
        g_ps.vicDur = vicDur > 0.0f ? vicDur : 0.0f;
    }

    void SetShotSchedule(const uint16_t* shots, const uint8_t* aim, int nshot)
    {
        CopyShots(g_ps, shots, aim, nshot);
    }

    int NextShot()
    {
        if (g_ps.role == 0 || g_ps.nshot <= 0)
            return -1;
        if (g_ps.shotI < 0)
            g_ps.shotI = 0;
        for (int i = g_ps.shotI; i < g_ps.nshot && i < 6; ++i) {
            if (g_ps.shots[i] & 0x8000)
                continue;
            g_ps.shotI = i + 1;
            return i;
        }
        g_ps.shotI = g_ps.nshot;
        return -1;
    }

    void End(bool aborted)
    {
        if (aborted && g_abortFn)
            g_abortFn(g_ps.att, g_ps.vic);
        g_ps.lastEndMs = Ms();
        g_ps.lastEndVicEnt = g_ps.entVic;
        g_ps.role = 0;
        g_ps.kind = 0;
        g_ps.att = -1;
        g_ps.vic = -1;
        g_ps.entAtt = 0;
        g_ps.entVic = 0;
        g_ps.flags = 0;
        g_ps.weapon = 0;
        g_ps.move = 0;
        g_ps.killS = 0.0f;
        g_ps.t0Ms = 0.0;
        g_ps.startFrame = 0;
        g_ps.attDur = 0.0f;
        g_ps.vicDur = 0.0f;
        g_ps.nshot = 0;
        g_ps.shotI = 0;
        for (int i = 0; i < 6; ++i) {
            g_ps.shots[i] = 0;
            g_ps.aim[i] = 0;
        }
        // uid is kept: a consumer dedupes on it and a cleared uid must not re-fire the same
        // move. The next Begin* bumps it.
    }

    void SetAbortHandler(AbortFn fn)
    {
        g_abortFn = fn;
    }

    void Reset()
    {
        g_ps = State{};
        g_counter = 0;
    }

    namespace { uint64_t g_pupTakeMs[kMaxNetPlayers]{}; uint32_t g_pupTakeMsCur=0; }

    bool HandoffYawOld(){ return engine::flag::Present("t2r-handoff-yaw-old.txt"); }
    void KeepShownFacing(const float l0[8], float tgt[8]){ if(!l0||!tgt||HandoffYawOld())return; std::memcpy(tgt+4,l0+4,4*sizeof(float)); }
    void NotePupTake(int slot){ if(slot<0||slot>=kMaxNetPlayers)return; g_pupTakeMs[slot]=::GetTickCount64(); }
    uint64_t PupTakeMs(int slot){ return slot>=0&&slot<kMaxNetPlayers?g_pupTakeMs[slot]:0; }
    void SendAttOut(){ net::anim::psync::SendAttOut(); }
    void OnAttOut(uint32_t uid,uint32_t from){ net::anim::psync::OnAttOut(uid,from); }
    void AttOut(double){ /* `psync_att_out`: net replay under fading clip */ }

}
