#pragma once

#include "gameplay/melee/duel/melee-duel-contact.hpp"

#include <cstdint>

// Shared between the melee-duel-contact TUs. The public surface is
// melee-duel-contact.hpp; this is the private seam: the warp / measure state and
// the helpers one TU calls in another.
namespace gameplay::melee_duel_contact {

    struct Warp {
        int      on = 0, state = 0, row = 0, reached = 0, released = 0, taken = 0;
        int      plain = 0, plainAt = 0, plainDone = 0;
        uint32_t slot = 0;
        uint64_t h = 0, sid = 0, tArm = 0, T = 0, reachedAt = 0, plainT0 = 0;
        float    hdReach = 0.0f, rdReach = 0.0f, D = 0.0f, dur = 0.0f, tcS = 0.0f, rate = 1.0f;
        float    plainMin = -1.0f;
        const char* plainJn = "?";
        float    o[2] = {}, oy = 0.0f;
        float    oArm[2] = {}, oyArm = 0.0f;
        float    os[2] = {}, dys = 0.0f, pullMax = 0.0f;
        float    oF[2] = {}, oyF = 0.0f, da = 0.0f;
        double   lastT = 0.0, fadeT0 = 0.0;
        int      nset = 0, held = 0, raySt = 0;   // raySt: 0 pending, 1 clear, 2 blocked
        uint64_t rj[2] = {};
    };

    struct Meas {
        uint32_t uid = 0;
        int      role = 0, done = 0, okImp = 0;
        int      still[2] = {}, run[2] = {}, runmax[2] = {};
        double   t0 = 0.0, ai = 0.0, vi = 0.0;
        float    ct[2] = { -1.0f, -1.0f }, dur[2] = {};
        float    dmin = -1.0f, roots = -1.0f, auth = -1.0f;
        float    d35 = -1.0f, cmin = 0.0f, rmin = -1.0f;
        const char* jn = "?";
        const char* j35 = "?";
        int      repOk = 0, repHeld = 0;
        float    repDelta = 0.0f, warp = 0.0f;
    };

    struct ReachHold {
        int      on = 0;
        uint32_t slot = 0;
        uint64_t me = 0, att = 0, w = 0, ammo = 0, t0 = 0;
        float    dmg = 0.0f;
        uint8_t  flag = 0;
    };

    struct State {
        bool     on = false, cfgLogged = false;
        int      noYaw = 0, noXfade = 0, noOwn = 0;
        uint64_t cfgAt = 0;
        Warp     w;
        Meas     m;
        struct Pend {
            uint32_t uid = 0;
            int      held = 0;
            float    delta = 0.0f, warp = 0.0f;
        } pend;
        uint32_t nBlows = 0, nFar = 0, nRep = 0, nNoStart = 0, stillSum = 0;
        double   distSum = 0.0, reactSum = 0.0, repSum = 0.0;
        uint64_t sumAt = 0;
    };

    inline State    g;
    inline ReachHold gMrh;
    inline int      gMrhReplay = 0;
    inline float    g_hsRate = 0.0f;   // g_ps.hs_rate: armed at the pair START's hit-confirm wait
    inline float    g_vlagMs = 0.0f;   // g_ps.vlag: that wait in ms
    inline uint64_t gCarriedF = 0, gCarriedH = 0;

    // ---- seams (melee-duel-contact-seams.cpp) ----
    int CdLocalMove(uint64_t move);
    int CdPairOfMove(uint64_t move);
    void DtlSpeed(uint64_t ent, uint64_t clipSid, float speed);
    bool MdgIframesNow(uint64_t now);
    bool MdgOwnClipOn();
    void MdgSendRes();
    uint64_t MduPressMs();
    int MduSlot();
    bool MduSwingOn();
    uint64_t MduVicMelee(int slot);
    uint64_t NowMs();
    bool PlayerLocator(float * buf);
    bool PsLocOk(const float * l8);
    uint64_t PsyncAttSid();
    uint64_t PsyncDur(uint64_t ent, uint64_t clipSid);
    uint64_t PsyncEntAtt();
    uint64_t PsyncEntVic();
    uint64_t PsyncLoc(uint64_t ent, float * buf);
    uint64_t PsyncMs();
    uint64_t PsyncOffset(uint64_t ent, uint64_t clipSid, float * buf);
    uint64_t PsyncPhase(uint64_t ent, uint64_t clipSid);
    int PsyncRole();
    uint32_t PsyncUid();
    uint64_t PsyncVicSid();
    int RayBlocked(uint64_t job);   // 1 blocked, 0 clear, -1 unknown
    uint64_t WorldRayKickM(const float a[3], const float b[3], uint64_t ignore, uint32_t mask);

    // ---- pair lifecycle hooks (melee-duel-contact-hooks.cpp) ----
    void NotePair(uint32_t slot);
    int  PinFrom0(uint64_t move, float skipMs);
    void HitstopArm(float vlagMs);

} // namespace gameplay::melee_duel_contact
