#include "net/match/presentation/bloodbuild-internal.hpp"

namespace net::match::bloodbuild::detail {
    // the Interrogation's head slams: second 0 = the slam into the ground (a small hit),
    // 1 = the final smash (the whole head-smash effect set).
    int BbIgSlam(uint64_t ent, int second)
    {
        static int nl;
        static int offC = -1;
        static uint64_t offK;
        BbInit();
        if (!g_bbNig || !ent || ent == ~0ULL
            || engine::clipfx::File("t2r-no-int-blood.txt", &offC, &offK))
            return 0;
        const int who = BbBodyOfEnt(ent);
        int n = 0;
        if (who < 0) {
            if (LogCap(nl, 20))
                TO1_LOG("[BLOOD] interrogation blood: slam %d - victim body not found\n",
                    second);
            return 0;
        }
        if (!second) {
            g_bb[who].blood += core::kInterrogateSlam1Blood;
            return 0;   // the blood belongs to the KILLING head smash, not the first slam
        }
        for (int k = 0; k < g_bbNig; k++) {
            BbPend p{};
            p.who = who;
            p.kind = kBkSpurt;
            p.zone = g_bbIg0 + k;
            p.tag = "interrogation final smash";
            p.at = 5000.0;
            BbDo(&p);
            n++;
        }
        g_bb[who].blood += core::kInterrogateSlam2Blood;
        return n;
    }

    // A finisher aborted before its kill frame left its queued masks to fire on a clean
    // dodge; cancel the two bodies' not-yet-due effects. t2r-bb-abort-keep.txt = old.
    void BbCancelPair(int a, int v)
    {
        if (engine::exe_side::Exists("t2r-bb-abort-keep.txt"))
            return;
        const double now = PsyncMs();
        int n = 0;
        for (int i = 0; i < kQueue; i++)
            if (g_bbQ[i].kind && core::AbortDue(g_bbQ[i].due, now)
                && (g_bbQ[i].who == a || g_bbQ[i].who == v)) {
                g_bbQ[i].kind = 0;
                n++;
            }
        if (n)
            TO1_LOG("[BLOOD] the move was aborted before its kill frame - %d queued blood "
                "effect(s) on slots %d / %d cancelled\n", n, a, v);
    }

    // paired moves = executions / takedowns on every screen (the same move on all of them).
    void BbPairTick()
    {
        const ::net::anim::paired::State& ps = ::net::anim::paired::Get();
        if (!ps.role || ps.kind == ::net::anim::paired::kRevive
            || ps.kind == ::net::anim::paired::kTackle) {
            g_bbUidWait = 0;
            return;
        }
        if (ps.uid == g_bbUidSeen)
            return;
        const int a = BbBodyOfEnt(ps.entAtt), v = BbBodyOfEnt(ps.entVic);
        if ((a < 0 || v < 0) && ++g_bbUidWait < 30)
            return;             // the halves are still being set up
        g_bbUidSeen = ps.uid;
        g_bbUidWait = 0;
        int lethal = (ps.flags & ::net::anim::paired::kFLethal) != 0;
        {
            // a blade finisher (ctxdown one-shot) kills its victim at the kill frame now:
            // lethal blood masks, as on the victim's screen. MeleeBladeKills is the exact
            // melee_hitfx blade rule (IntLive() is gated: no server 0xDD mode in the mod).
            if (!lethal && ps.kind == ::net::anim::paired::kCtxdown && ps.weapon
                && ps.weapon != ~0ULL && MeleeBladeKills(ps.weapon)
                && !engine::exe_side::Exists("t2r-melee-down-revivable.txt"))
                lethal = 1;
        }
        const double at = core::KillFrameDelayMs(ps.killS);
        static int nl;
        if (LogCap(nl, 40))
            TO1_LOG("[BLOOD] execution kind %d %s: attacker %s victim %s, masks at +%.0f ms\n",
                ps.kind, lethal ? "lethal" : "non-lethal",
                a >= 0 ? BbName(a) : "?", v >= 0 ? BbName(v) : "?", at);
        double tat;
        double sat = 0;
        if (v >= 0 && g_bbNsp && !BbNoShiv() && BbShivNeck(&sat)) {
            const int m = ::gameplay::melee2013::ByMove(ps.move);
            for (int k = 0; k < g_bbNsp; k++) {
                BbQueue(v, kBkSpurt, k, sat + g_bbSpRel[k]);
                for (int i = 0; i < kQueue; i++)
                    if (g_bbQ[i].kind == kBkSpurt && g_bbQ[i].zone == k
                        && g_bbQ[i].who == v && !g_bbQ[i].tag) {
                        g_bbQ[i].tag = m >= 0 ? ::gameplay::melee2013::At(m).name : "?";
                        g_bbQ[i].at = sat + g_bbSpRel[k];
                        break;
                    }
            }
            TO1_LOG("[BLOOD] shiv blood: %s neck slash on %s: %d SP part-effects queued "
                "from +%.0f ms\n", m >= 0 ? ::gameplay::melee2013::At(m).name : "?",
                BbName(v), g_bbNsp, sat);
        }
        if (v >= 0 && g_bbThroat.ok && BbThroatMove(&tat, at)) {
            if (sat > 0)
                tat = sat;
            BbQueue(v, kBkThroat, 0, tat);
            g_bb[v].blood += core::kThroatBlood;
            TO1_LOG("[BLOOD] throat slash on %s (move %016llx), mask at +%.0f ms\n",
                BbName(v), static_cast<unsigned long long>(ps.move), tat);
        }
        const core::PairAmounts amounts = core::PairAmountsFor(lethal);
        if (v >= 0) {
            BbBody* b = &g_bb[v];
            b->blood += amounts.victimBlood;
            if (b->wounds < kWoundMax) {
                const int z = core::PickZone(core::PairZoneSeed(ps.uid));
                if (g_bbW[z].ok) {
                    b->wounds++;
                    BbQueue(v, kBkWound, z, at);
                }
            }
            if (lethal) {
                if (!b->body) {
                    b->body = 1;
                    BbQueue(v, kBkBody, 0, at + core::kPairBodyDelayMs);
                }
                if (!b->mouth) {
                    b->mouth = 1;
                    BbQueue(v, kBkMouth, 0, at + core::kPairMouthDelayMs);
                }
            }
            BbEscalate(v);
        }
        if (a >= 0 && lethal) {
            BbBody* b = &g_bb[a];
            b->blood += amounts.attackerBlood;
            if (!b->body) {
                b->body = 1;
                BbQueue(a, kBkBody, 0, at + core::kPairAttackerBodyDelayMs);
            }                   // the executioner is splattered
            if (!b->hand) {
                b->hand = 1;
                BbQueue(a, kBkHand, 0, at + core::kPairAttackerHandDelayMs);
            }                   // bloody hands
            BbEscalate(a);
        }
        if (lethal && v >= 0)
            BbNearby(v, "execution");
    }

    // extra modules held while in a match (the mud interaction groups, the blood wipe):
    // the same module-reference API feel.c's blood_pin uses.
    void BbPin(int want)
    {
        if (want == g_bbPin || g_bbPinBad)
            return;
        uint8_t* exe = reinterpret_cast<uint8_t*>(engine::exe::GameModule());
        if (!exe) { g_bbPinBad = true; return; }
        const auto at = [exe](uintptr_t rva) { return reinterpret_cast<uintptr_t>(exe) + rva; };
        // build-202 `T2R_EXE_L` (tlou-ii-l.exe; private asset): the thunk's jmp target differs,
        // the pattern wildcards it.
        if (!engine::scan::Pinned(Patterns::BloodModulePool_Ref, at(engine::addresses::kBloodPoolRef))
            || !engine::scan::Pinned(Patterns::BloodModulePool_Ref, at(engine::addresses::kBloodPoolUnref))
            || !engine::scan::Pinned(Patterns::BloodModulePool_Thunk, at(engine::addresses::kBloodPoolThunk))) {
            g_bbPinBad = true;
            TO1_LOG("[BLOOD] particle module pool code differs - mud / wipe modules not held\n");
            return;
        }
        auto* slot = reinterpret_cast<engine::types::BloodPoolSlot*>(at(engine::addresses::kBloodPoolGlobal));
        auto* pool = slot ? slot->pool : nullptr;
        if (!pool || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(pool), 0x400)
            || pool->busy)
            return;
        uint8_t* const poolRaw = reinterpret_cast<uint8_t*>(pool);
        using FnRef = void(*)(uint8_t*, uint64_t);
        using FnHas = char(*)(uint8_t*, uint64_t);
        FnRef f = reinterpret_cast<FnRef>(at(want ? engine::addresses::kBloodPoolRef
                                                 : engine::addresses::kBloodPoolUnref));
        if (!want && poolRaw != g_bbPinPool) {
            g_bbPin = 0;
            return;
        }
        for (int i = 0; i < 2; i++) {
            const uint64_t sid = SID(kBbMods[i]);
            if (!want && !reinterpret_cast<FnHas>(at(engine::addresses::kBloodPoolHas))(poolRaw, sid))
                continue;
            f(poolRaw, sid);
            TO1_LOG("[BLOOD] module %s %s (requested %d, in a pool slot %d)\n",
                kBbMods[i], want ? "held" : "released",
                reinterpret_cast<FnHas>(at(engine::addresses::kBloodPoolHas))(poolRaw, sid) != 0,
                reinterpret_cast<FnHas>(at(engine::addresses::kBloodPoolSlotOf))(poolRaw, sid) != 0);
        }
        g_bbPin = want;
        g_bbPinPool = want ? poolRaw : nullptr;
    }

    // a new life for the body: clean.
    void BbReset(int who, uint64_t h, uint32_t life)
    {
        BbBody* b = &g_bb[who];
        const float keepHp = b->hp;
        const int hpOk = b->hpOk;
        *b = BbBody{};
        b->h = h;
        b->life = life;
        b->seen = 1;
        b->born = engine::frame::Count() ? engine::frame::Count() : 1;
        b->hp = keepHp;
        b->hpOk = hpOk;
        for (int i = 0; i < kQueue; i++)
            if (g_bbQ[i].kind && g_bbQ[i].who == who)
                g_bbQ[i].kind = 0;   // effects queued for the old life
    }

    void BbBodyTick(int who, int st, int dead, float hp, const float* pos,
                    uint64_t h, uint32_t life)
    {
        BbBody* b = &g_bb[who];
        if (!b->seen || b->h != h || b->life != life || (b->dead && !dead)) {
            const int had = b->seen;
            BbReset(who, h, life);
            if (had) {
                TO1_LOG("[BLOOD] %s starts a new life (%s): clean\n", BbName(who),
                    who == kUs ? "our own spawn" : "new character");
                if (who == kUs) {   // SP's own spawn: broadcast-event(clear-wetness) + wipe group
                    const uint64_t ev = SID("clear-wetness");
                    const uint64_t r = DC::Call<"broadcast-event">(ev);
                    TO1_LOG("[BLOOD] broadcast-event clear-wetness -> %llx\n",
                        static_cast<unsigned long long>(r));
                    BbQueue(who, kBkClear, 0, 700.0);
                }
            }
        }
        // hits: a health drop on a living body (the same sequence on every screen).
        if (hp >= 0.0f && !dead) {
            if (b->hpOk && hp < b->hp - 2.0f && b->hp > 0.0f)
                BbHit(who, b->hp - hp, hp);
            b->hp = hp;
            b->hpOk = 1;
        } else if (dead)
            b->hpOk = 0;
        // down / death: blood on the body, bystanders sprayed by a kill.
        if (st == 1 && !b->downed) {
            b->blood += core::kDownBlood;
            if (!b->body) {
                b->body = 1;
                BbQueue(who, kBkBody, 0, 150.0);
            }
            BbEscalate(who);
            TO1_LOG("[BLOOD] %s goes down: blood %.0f\n", BbName(who),
                static_cast<double>(b->blood));
        }
        if (dead && !b->dead)
            BbNearby(who, "death");
        b->downed = (st == 1 || st == 2) ? 1 : 0;
        b->dead = dead;
        // downed crawl: dirt (+ a little blood) per metre of drag.
        if (pos) {
            if (b->posOk) {
                // The EMA / teleport gate / metre gate are pure; the frame
                // clock, position cache and mud sidecar stay with the owner.
                const core::CrawlStep step = core::StepCrawl(
                    b->speed, b->crawlM, pos[0] - b->px, pos[2] - b->pz,
                    FrameMsC(), st == 1);
                b->speed = step.speed;
                b->crawlM = step.crawlM;
            }
            b->px = pos[0];
            b->pz = pos[2];
            b->posOk = 1;
        }
        while (st == 1 && core::CrawlDue(b->crawlM)) {
            b->crawlM -= core::kCrawlStepM;
            b->dirt = core::CrawlDirt(b->dirt);
            b->blood = core::CrawlBlood(b->blood);
            if (core::MudAllowed(b->mud) && !BbNoDirt()) {
                b->mud++;
                BbQueue(who, kBkMud, 0, 0.0);
            }
            BbEscalate(who);
        }
    }

} // namespace net::match::bloodbuild::detail
