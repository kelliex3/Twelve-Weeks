#pragma once

#include "gameplay/melee/melee-duel-tl.hpp"

#include <cstdint>

// Shared between the melee-duel-tl TUs. The public surface is
// melee-duel-tl.hpp; this is the private seam: the timeline run / queue state.
namespace gameplay::melee_duel_tl {

    struct PlayingClip { int src = 0; uint64_t ent = 0, sid = 0, t0 = 0, cancelAt = 0, end = 0; uint32_t slot = 0; };
    struct QueuedClip { int used = 0, src = 0; uint32_t slot = 0; uint64_t sid = 0, at = 0, staleAt = 0; uint32_t cut = 0; float age0 = 0; };
    struct SpeedRetarget { uint64_t ent = 0, sid = 0, at = 0; float base = 1.0f; };
    struct PredictedSwing { int on = 0, row = 0; uint32_t slot = 0; uint64_t ent = 0, sid = 0, t0 = 0, contact = 0, swingT0 = 0; };
    struct LocatorFilter {
        uint64_t h = 0;
        float d[3] = {}, v[3] = {}, np[3] = {}, nv[3] = {};
        float yaw = 0, maxe = 0;
        int ok = 0, npOk = 0, hb = 0;
        double t = 0;
        uint64_t tailUntil = 0, tailHard = 0;
        uint32_t n = 0, jumps = 0;
    };
    struct SnapSample { float p[3] = {}, v[3] = {}, pl[3] = {}; int ok = 0, plOk = 0; uint64_t h = 0; double t = 0; uint32_t plUid = 0; };

    struct TimelineState {
        bool on = false, camOn = false, cfgLogged = false;
        int nlog = 0;
        uint64_t cfgAt = 0, sumAt = 0, tailAny = 0;
        int hadDuel = 0;
        uint32_t snaps[2] = {}, cuts = 0, trims = 0, queued = 0, dropped = 0, xfades = 0, catchups = 0,
                 predicted = 0, confSame = 0, corrected = 0, lateN = 0, tradesWon = 0, tradesLost = 0,
                 reachSaves = 0, winTrims = 0;
        double lateSum = 0.0;
        SnapSample sd[2];
        LocatorFilter lf[kMaxPeers];
        PlayingClip run;
        QueuedClip q[6];
        SpeedRetarget rr[8];
        PredictedSwing pr;
    } g;

    inline int gSnapLatch = 0;
    inline uint64_t gRelMs[kMaxPeers] = {};
    inline int gTrimHold = 0;

    void DeadCut440(uint32_t slot, uint64_t h);

    bool HbTake0(int s, uint64_t h, const char* why);

    void LocReset0(int s);

    bool Locator0(uint64_t h, void* loc);

    void NoteAbort0(const char* why);

    void NotePair0(uint32_t slot);

    void PredFin0(uint32_t slot, int row, int fin, int tce, float ow);

    void PredSwing0(uint32_t slot, int row, int tce, float ow);

    float PullS0(int k, uint64_t ent, float dbl);

    int PupRoute0(uint32_t slot, int src, uint64_t sid, uint32_t cut, float age);

    float ReachBonus0(int s);

    int TradeYield0(uint32_t from, uint32_t kind, uint64_t sentMs, double theirT0, double clkShift, double skipMs, uint64_t move, uint64_t ourMove, int vic);

    int WindowTrim0(uint32_t slot);

    void Catchup(uint64_t ent, uint64_t sid, float lateMs, float windowS, float base, const char* what);

    bool DodgeAfterHit(uint32_t slot);

    void DtLog(const char* fmt, ...);

    bool MctOn();

    float MdgClipLen(uint64_t sid);

    void MdgDodgeSayAt(uint32_t, uint64_t, int);

    void MdgPdEnd(uint32_t, uint64_t);

    void MdgPpArm(uint32_t, uint64_t, uint64_t, float);

    uint64_t MdgSpHoldMs(int, uint64_t, uint64_t len);

    bool MdsFull();

    uint64_t MhrAnimate(uint64_t ent, uint64_t clipSid, float phase, float blend);

    uint64_t MhrExitMsOf(uint64_t sid, uint32_t cut);

    uint64_t NowMs();

    bool Partner0(uint32_t slot);

    int PsyncAtt();

    void PsyncAttOut(double t);

    uint64_t PsyncEntAtt();

    int PsyncKind();

    uint64_t PsyncMove();

    double PsyncMs();

    bool PsyncPupOn(uint32_t slot);

    int PsyncRole();

    double PsyncT0();

    void PupSwingHideArm(uint32_t slot);

    uint64_t PuppetHandle(uint32_t s);

    int RunningPrio(uint32_t slot, uint64_t now);

    void SetMdgPupAnimMs(uint32_t, uint64_t);

    void SpeedS(uint64_t ent, uint64_t sid, float v, int src);

    float StaleMs(int src, uint32_t cut);

    bool BodyOn0();

    bool Downed();

    float LocalHp();

    int MatchSubstate();

    bool MdgPpPos(int slot, uint64_t ent, const float* dir, float* x, float* y, float* z);

    uint64_t MdgPupAnimMs(uint32_t slot);

    int MduSlot();

    bool On0();

    bool PeerDowned(uint32_t s);

    bool PsyncDead(uint64_t ent);

    bool PsyncDriveEaseOut();

    void PsyncHbArm(int, uint64_t, const char*);

    float PsyncKillS();

    bool PsyncLoc(uint64_t h, float out8[8]);

    bool PsyncLocatorHandback(uint64_t ent, void* loc);

    float PsyncOneway(int slot);

    void PsyncPlace(int slot, float out3[3]);

    bool PsyncPlaceOk(int slot);

    uint32_t PsyncSelf();

    float PsyncStartLoc(int slot, float out3[3]);

    bool PsyncStartOk(int slot);

    void QueueTick0(uint64_t now);

    void RetargetTick(uint64_t now);

    void Trim(const char* what, int ms, const char* why);

} // namespace gameplay::melee_duel_tl
