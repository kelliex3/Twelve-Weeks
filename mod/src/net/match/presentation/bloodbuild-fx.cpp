#include "net/match/presentation/bloodbuild-internal.hpp"

namespace net::match::bloodbuild::detail {
    void BbSet(BbFx* f, uint64_t clip, uint64_t nm_sid, const char* nm,
                const char* jn, int n, const uint64_t (*pp)[2], float frame)
    {
        (void)nm_sid;
        f->e.type = engine::clipfx::kType;
        f->e.frame = frame;
        f->e.n = static_cast<uint32_t>(n);
        f->e.pairs = pp;
        f->clip = clip;
        f->nm = nm;
        f->jn = jn;
        f->ok = (pp && n > 0) ? 1 : 0;
        if (f->ok)
            g_bbNfx++;
    }

    void BbQueue(int who, int kind, int zone, double delayMs)
    {
        for (int i = 0; i < kQueue; i++)
            if (!g_bbQ[i].kind) {
                g_bbQ[i].due = PsyncMs() + delayMs;
                g_bbQ[i].who = who;
                g_bbQ[i].kind = kind;
                g_bbQ[i].zone = zone;
                g_bbQ[i].tries = 0;
                g_bbQ[i].tag = nullptr;
                g_bbQ[i].at = 0;
                return;
            }
    }

    void BbInit()
    {
        if (g_bbInit)
            return;
        g_bbInit = 1;
        const uint64_t wound = SID("bm-knife-wound-cloth");
        const uint64_t body = SID("bm-blood-splatter-body");
        const uint64_t mouth = SID("bm-ellie-melee-mouth");
        const uint64_t hand = SID("bm-bloody-hand");
        for (int k = 0; k < kMaxWounds; k++)
            for (int i = 0; i < kKnifeHitFxCount; i++)
                if (!g_bbW[k].ok && kKnifeHitFx[i].name == wound
                    && kKnifeHitFx[i].jn
                    && !std::strcmp(kKnifeHitFx[i].jn, kZoneJoint[k]))
                    BbSet(&g_bbW[k], SID(kKnifeHitFx[i].clip), wound,
                            kKnifeHitFx[i].pn, kKnifeHitFx[i].jn,
                            kKnifeHitFx[i].n, kKnifeHitFx[i].pp,
                            kKnifeHitFx[i].frame);
        const uint64_t clip0 = SID("ellie-knife-combo-slash-1-hit--npc-m");
        for (int i = 0; i < kCtxFxCount; i++) {   // victim half rows (role 1: NPC body UVs)
            if (kCtxFx[i].role != 1)
                continue;
            if (!g_bbBody.ok && kCtxFx[i].name == body
                && kCtxFx[i].jn && !kCtxFx[i].jn[0])
                BbSet(&g_bbBody, clip0, body, kCtxFx[i].pn, kCtxFx[i].jn,
                        kCtxFx[i].n, kCtxFx[i].pp, kCtxFx[i].frame);
            if (!g_bbMouth.ok && kCtxFx[i].name == mouth
                && kCtxFx[i].jn && !std::strcmp(kCtxFx[i].jn, "headb"))
                BbSet(&g_bbMouth, clip0, mouth, kCtxFx[i].pn, kCtxFx[i].jn,
                        kCtxFx[i].n, kCtxFx[i].pp, kCtxFx[i].frame);
            if (!g_bbFace.ok && kCtxFx[i].name == SID("bm-face")
                && kCtxFx[i].jn && !std::strcmp(kCtxFx[i].jn, "headb"))
                BbSet(&g_bbFace, clip0, kCtxFx[i].name, kCtxFx[i].pn,
                        kCtxFx[i].jn, kCtxFx[i].n, kCtxFx[i].pp, kCtxFx[i].frame);
            if (!g_bbNose.ok && kCtxFx[i].name == SID("bm-ellie-melee-nose")
                && kCtxFx[i].jn && !std::strcmp(kCtxFx[i].jn, "headb"))
                BbSet(&g_bbNose, clip0, kCtxFx[i].name, kCtxFx[i].pn,
                        kCtxFx[i].jn, kCtxFx[i].n, kCtxFx[i].pp, kCtxFx[i].frame);
            if (!g_bbHand.ok && kCtxFx[i].name == hand
                && kCtxFx[i].jn && !kCtxFx[i].jn[0])
                BbSet(&g_bbHand, clip0, hand, kCtxFx[i].pn, kCtxFx[i].jn,
                        kCtxFx[i].n, kCtxFx[i].pp, kCtxFx[i].frame);
        }
        // the THROAT SLASH mask: SP's own bm-knife-wound-cloth at the "neck" joint.
        for (int i = 0; i < kCtxFxCount && !g_bbThroat.ok; i++)
            if (kCtxFx[i].role == 1 && kCtxFx[i].name == wound
                && kCtxFx[i].jn && !std::strcmp(kCtxFx[i].jn, "neck"))
                BbSet(&g_bbThroat, clip0, wound, kCtxFx[i].pn, kCtxFx[i].jn,
                        kCtxFx[i].n, kCtxFx[i].pp, kCtxFx[i].frame);
        // the SHIV neck-slash blood: SP's own victim rows of its neck kills, with the
        // relative time of each row from the cut.
        for (int i = 0; i < kCtxFxCount && g_bbNsp < kMaxShivFx; i++) {
            if (kCtxFx[i].role != 1 || !kCtxFx[i].pair || !kCtxFx[i].pn
                || !kCtxFx[i].jn || !std::strncmp(kCtxFx[i].pn, "bm-", 3))
                continue;
            int rel = -1;
            if (!std::strcmp(kCtxFx[i].pair, "wpn-machete-wall-neck-slice")
                && kCtxFx[i].ms == 1667 && !std::strcmp(kCtxFx[i].jn, "neck"))
                rel = 0;
            else if (!std::strcmp(kCtxFx[i].pair, "wpn-blade-wall-neck-chop")
                        && kCtxFx[i].ms == 1433
                        && !std::strcmp(kCtxFx[i].pn, "melee-blood-gore-minimal-eff"))
                rel = 100;
            else if (!std::strcmp(kCtxFx[i].pair, "wpn-blade-wall-neck-chop")
                        && kCtxFx[i].ms >= 2633 && kCtxFx[i].ms <= 3167)
                rel = kCtxFx[i].ms - 1333;
            if (rel < 0)
                continue;
            BbSet(&g_bbSp[g_bbNsp], clip0, kCtxFx[i].name, kCtxFx[i].pn,
                    kCtxFx[i].jn, kCtxFx[i].n, kCtxFx[i].pp, kCtxFx[i].frame);
            g_bbSpRel[g_bbNsp++] = rel;
        }
        // the Interrogation: the wall-combo-head-smash victim half + the floor pool.
        g_bbIg0 = g_bbNsp;
        for (int i = 0; i < kCtxFxCount && g_bbIg0 + g_bbNig < kMaxSpurt; i++) {
            if (kCtxFx[i].role != 1 || !kCtxFx[i].pair || !kCtxFx[i].pn
                || !kCtxFx[i].jn)
                continue;
            const int pool = !std::strcmp(kCtxFx[i].pn, "blood-splatter-pool-eff")
                && !std::strcmp(kCtxFx[i].jn, "root");
            const int smash = !std::strcmp(kCtxFx[i].pair, "wall-combo-head-smash")
                && kCtxFx[i].seg == 2 && kCtxFx[i].ms == 1067
                && !std::strcmp(kCtxFx[i].jn, "headb")
                && std::strncmp(kCtxFx[i].pn, "bm-", 3);
            if (!pool && !smash)
                continue;
            int dup = 0;
            for (int k = 0; k < g_bbNig; k++)
                if (!std::strcmp(g_bbSp[g_bbIg0 + k].nm, kCtxFx[i].pn))
                    dup = 1;
            if (dup)
                continue;
            const int k = g_bbNig++;
            BbSet(&g_bbSp[g_bbIg0 + k], clip0, kCtxFx[i].name, kCtxFx[i].pn,
                    kCtxFx[i].jn, kCtxFx[i].n, kCtxFx[i].pp, kCtxFx[i].frame);
            g_bbIg2[k] = static_cast<uint8_t>(pool
                || !std::strcmp(kCtxFx[i].pn, "melee-blood-gore-minimal-eff")
                || !std::strcmp(kCtxFx[i].pn, "blood-drops-burst-eff"));
        }
        TO1_LOG("[BLOOD] interrogation blood: %d SP head-smash rows loaded "
            "(t2r-no-int-blood.txt = off)\n", g_bbNig);
        int nw = 0;
        for (int k = 0; k < kMaxWounds; k++)
            nw += g_bbW[k].ok;
        TO1_LOG("[BLOOD] shiv blood: %d SP neck-kill part-effect rows loaded "
            "(t2r-no-shiv-blood.txt = off)\n", g_bbNsp);
        TO1_LOG("[BLOOD] build-up tables: %d wound zones, body splatter %d, mouth %d, "
            "hand %d, melee face %d nose %d\n",
            nw, g_bbBody.ok, g_bbMouth.ok, g_bbHand.ok, g_bbFace.ok, g_bbNose.ok);
    }

    void BbEscalate(int who)
    {
        BbBody* b = &g_bb[who];
        // The clamp / thresholds are pure; the flags, queue slots and delays
        // stay here with the engine-facing owner.
        const core::Escalation e = core::Escalate(b->blood, b->body != 0,
                                                    b->mouth != 0, b->hand != 0);
        b->blood = e.blood;
        if (e.body) {
            b->body = 1;
            BbQueue(who, kBkBody, 0, core::kBodyDelayMs);
        }
        if (e.mouth) {
            b->mouth = 1;
            BbQueue(who, kBkMouth, 0, core::kMouthDelayMs);
        }
        if (e.hand) {
            b->hand = 1;
            BbQueue(who, kBkHand, 0, core::kHandDelayMs);
        }
    }

    // a hit taken: `drop` health lost, `hpAfter` = the health after it (same on every screen)
    void BbHit(int who, float drop, float hpAfter)
    {
        BbBody* b = &g_bb[who];
        b->blood += drop * core::kBloodPerDamage;
        static int nl;
        const int n = core::HitWoundCount(drop, b->wounds);
        for (int i = 0; i < n && b->wounds < kWoundMax; i++) {
            const int z = core::PickZone(core::HitZoneSeed(hpAfter, i));
            if (g_bbW[z].ok) {
                b->wounds++;
                BbQueue(who, kBkWound, z, core::HitWoundDelay(i));
            }                   // 250 ms: the melee blow note lands first
        }
        if (LogCap(nl, 60))
            TO1_LOG("[BLOOD] hit on %s: -%.1f hp (now %.1f) -> blood %.0f, wounds %d\n",
                BbName(who), static_cast<double>(drop), static_cast<double>(hpAfter),
                static_cast<double>(b->blood), b->wounds);
        BbEscalate(who);
    }

    const float* BbPos(int who, float* buf)
    {
        if (who == kUs)
            return ::engine::object::LocalPlayerWorld(buf) ? buf : nullptr;
        return g_bb[who].h && ::engine::object::EntityWorld(g_bb[who].h, buf) ? buf : nullptr;
    }

    // a body died / was executed: bystanders within 5 m get a light splatter.
    void BbNearby(int src, const char* why)
    {
        float sb[8], ob[8];
        const float* sp = BbPos(src, sb);
        if (!sp)
            return;
        for (int w = 0; w < kBodies; w++) {
            if (w == src || !g_bb[w].seen || g_bb[w].dead
                || (w < kMaxNetPlayers && !g_bb[w].h))
                continue;
            const float* op = BbPos(w, ob);
            if (!op)
                continue;
            const float dx = op[0] - sp[0], dz = op[2] - sp[2];
            if (!core::NearbyHit(dx, dz))
                continue;
            g_bb[w].blood += core::kNearbyBlood;
            if (!g_bb[w].bysplat) {
                g_bb[w].bysplat = 1;
                BbQueue(w, kBkBody, 0, core::kNearbyBodyDelayMs);
                g_bb[w].body = 1;
            }
            BbEscalate(w);
            static int nl;
            if (LogCap(nl, 30))
                TO1_LOG("[BLOOD] %s near %s (%s): blood %.0f\n", BbName(w),
                    BbName(src), why, static_cast<double>(g_bb[w].blood));
        }
    }

} // namespace net::match::bloodbuild::detail
