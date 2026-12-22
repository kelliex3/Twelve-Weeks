// melee-duel-contact-hooks.cpp - the psync pair-lifecycle callbacks of the
// duel contact: a blow START on the victim screen, a pin blow from frame 0 and
// the attacker's hit-confirm wait.
//
// Part of the melee_duel_contact port (tools/ext/melee_duel_contact.c); the
// public surface is melee-duel-contact.hpp.

#include "engine/core/math.hpp"
#include "gameplay/melee/duel/melee-duel-contact-internal.hpp"

#include "engine/core/time/frame.hpp"
#include "gameplay/melee/take/ctxdown.hpp"
#include "gameplay/melee/duel/melee-duel-sptl.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "sid/sid.hpp"

#include <cmath>

namespace gameplay::melee_duel_contact {

    void NotePair(uint32_t slot) {
    // sptl: measure this exchange against SP's timeline.
        melee_duel_sptl::NotePairStart();
        Warp & w = g.w;
        if (!g.on || PsyncRole() != 2 || !DuelPair()) return;
        const uint64_t now = Ms();
        if (!(w.on && w.slot == slot && w.state == 1)) return;
        float mb[16], ab[16];
        const bool meOk = PlayerLocator(mb);
        const bool paOk = PsyncLoc(net::anim::paired::Get().entAtt, ab) != 0;
        const float d = meOk && paOk ? ::engine::math::HDistance(ab, mb) : -1.0f;
        (void)d;   // logged only
        g.pend.uid = PsyncUid();
        g.pend.held = w.held;
        g.pend.warp = w.pullMax;
        g.pend.delta = w.reached ? static_cast<float>(static_cast<int64_t>(now) - static_cast<int64_t>(w.reachedAt))
                             : -static_cast<float>(static_cast<int64_t>(w.T) - static_cast<int64_t>(now));
        g.nRep++;
        g.repSum += ::engine::math::Abs(g.pend.delta);
        TO1_LOG("mct: u%08x START of slot %u's blow arrived %+.0f ms vs its replica's contact frame (%s, %d frames hit-stopped there) - bodies %.2f m apart (authored %.2f), warp carried the puppet up to %.2f m",
        g.pend.uid, slot, static_cast<double>(g.pend.delta), w.reached ? "reached" : "not reached yet",
        w.held, static_cast<double>(d), static_cast<double>(w.D), static_cast<double>(w.pullMax));
        w.taken = 1;
        w.on = 0;   // psync owns the puppet from here
    }

    // mct_pin_from0: a duel pin blow START on us (surface frame) starts at frame 0.
    int PinFrom0(uint64_t move, float skipMs) {
    (void)skipMs;   // logged only
        if (!On()) return 0;
        const int p = CdPairOfMove(move);
        (void)p;   // logged only
        if (CdLocalMove(move)) return 0;
        TO1_LOG("mct: pin blow %s on us from frame 0 (was a %.0f ms skip): its replica reaches its contact on this arrival, the impact is shown",
        p >= 0 ? gameplay::ctxdown::At(p).name : "?", static_cast<double>(skipMs));
        return 1;
    }

    // mct_hitstop_arm: the attacker's hit-confirm wait plays both halves from frame 0 at
    // this rate (no frozen victim); 0 = no hold.
    void HitstopArm(float vlagMs) {
    if (!On() || !(vlagMs > 0.0f)) return;
        float r = kImpactMs / vlagMs;
        if (r < kHsMin) r = kHsMin;
        if (r > 0.9f) return;
        g_hsRate = r;
        g_vlagMs = vlagMs;
        net::anim::paired::SetHsRate(r);
        TO1_LOG("mct: hit-confirm wait %.0f ms: both halves from frame 0 at x%.2f (fist onto the face, the victim reaches its impact as the wait ends) - no frozen victim, no fist moving on",
        static_cast<double>(vlagMs), static_cast<double>(r));
    }

} // namespace gameplay::melee_duel_contact
