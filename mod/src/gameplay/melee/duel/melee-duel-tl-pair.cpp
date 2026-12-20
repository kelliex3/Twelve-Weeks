// melee-duel-tl-pair.cpp - a clip on the partner puppet: the play, the arbiter and the prediction.
// Part of the melee_duel_tl port (tools/ext/melee_duel_tl.c); the public
// surface is melee-duel-tl.hpp.

#include "gameplay/melee/duel/melee-duel-tl-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/math.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/script/script.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "sid/sid-name.hpp"
#include "sid/sid.hpp"

#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "net/protocol/features/melee-hit-react.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/duel/melee-duel-contact.hpp"
#include "gameplay/melee/take/ctxdown.hpp"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace gameplay::melee_duel_tl {

    namespace ps = engine::anim;

    // ---- play one entry now on the partner puppet (age = how late) ---------------
    int Play0(uint32_t slot, int src, uint64_t sid, uint32_t cut, float age, bool early)
    {
        const uint64_t ent = PuppetHandle(slot);
        const uint64_t now = Ms();
        if (!ent) return 0;
        const float dur = MdgClipLen(sid);
        if (!(dur > 0.2f)) {
            DtLog("dtl: %s clip %llx on slot %u not loaded here - the streamed pose only", SrcName(src),
                  static_cast<unsigned long long>(sid), slot);
            return 0;
        }
        const bool running = g.run.src && g.run.slot == slot && now < g.run.end;
        float bl = src == kDodge ? (MdsFull() ? 0.25f : 0.20f) : (running || early) ? kXfade : src == kReact ? 0.10f : 0.15f;
        if (src == kDodge && slot < kMaxPeers && gRelMs[slot] && now - gRelMs[slot] < 250 &&
            !engine::flag::Present("t2r-dtl-rel-blend-old")) {
            DtLog("dtl: dodge on slot %u %llu ms after its psync release - cut in (blend 0.03 s, no blend from the unfilled base pose)",
                  slot, static_cast<unsigned long long>(now - gRelMs[slot]));
            bl = 0.03f;
        }
        if (src == kReact && !engine::flag::Present("t2r-dtl-react-blend-old")) bl = 0.10f; // MEL_HIT_BLEND
        const uint64_t r = MhrAnimate(ent, sid, 0.0f, bl);
        if (r == ~0ULL) {
            DtLog("dtl: %s clip %llx on slot %u refused by animate_", SrcName(src),
                  static_cast<unsigned long long>(sid), slot);
            return 0;
        }
        if (running) ++g.xfades;
        const float win = src == kReact ? static_cast<float>(cut) / 2000.0f : dur * 0.5f;
        Catchup(ent, sid, age, win, 1.0f, SrcName(src));
        uint64_t end = 0, cutEnd = 0;
        if (src == kReact) {
            const uint64_t kx = MhrExitMsOf(sid, cut);
            cutEnd = now + (cut > static_cast<uint32_t>(age) + 60 ? cut - static_cast<uint32_t>(age) : 60);
            end = now + (kx > static_cast<uint64_t>(age) + 60 ? kx - static_cast<uint64_t>(age) : 60);
            // the ext's puppet-end table is g.run.end below; the weapon-hold
            // layer fade is opt-in (its write is unproven, see hit-react's WpPupBegin)
            gameplay::melee_hit_react::WpPupBegin(static_cast<uint8_t>(slot), ent, end - now);
        } else if (src == kDodge) {
            uint64_t len = static_cast<uint64_t>(dur * 0.85f * 1000.0f);   // MD_CLIP_FRAC
            if (len > 680) len = 680;                                      // MD_CLIP_MAX_MS
            len = MdgSpHoldMs(static_cast<int>(slot), sid, len);
            end = now + (len > static_cast<uint64_t>(age) + 60 ? len - static_cast<uint64_t>(age) : 60);
            SetMdgPupAnimMs(slot, now);
            MdgPpArm(slot, ent, sid, age);
            MdgPdEnd(slot, end);
            MdgDodgeSayAt(slot, ent, 150 - static_cast<int>(age));
        } else {
            end = now + static_cast<uint64_t>(dur * 1000.0f) -
                  static_cast<uint64_t>(age < dur * 900.0f ? age : 0.0f) - 150;
            if (src == kSwing && g.pr.on && g.pr.sid == sid && end < g.pr.contact + 200)
                end = g.pr.contact + 200;
        }
        if (src == kSwing) PupSwingHideArm(slot);
        g.run.src = src; g.run.slot = slot; g.run.ent = ent; g.run.sid = sid; g.run.t0 = now; g.run.end = end;
        {
            const uint64_t ce = cutEnd ? cutEnd : end;
            g.run.cancelAt = src == kSwing ? g.pr.contact : ce > now + 200 ? ce - 200 : now;
        }
        DtLog("dtl: %s clip %llx on slot %u's puppet from phase 0, %.0f ms late, blend-in %.2f s%s, blend-out at +%llu ms",
              SrcName(src), static_cast<unsigned long long>(sid), slot, static_cast<double>(age),
              static_cast<double>(bl), running ? " (crossfade over the running clip)" : "",
              static_cast<unsigned long long>(end - now));
        return 1;
    }

    // ---- the arbiter for a clip that wants the partner puppet ---------------------
    int PupRoute0(uint32_t slot, int src, uint64_t sid, uint32_t cut, float age)
    {
        if (!Partner0(slot) || !sid) return 0;
        const uint64_t now = Ms();
        if (src == kDodge && PsyncRole() == 2 && PsyncAtt() == static_cast<int>(slot) &&
            PsyncEntAtt() == PuppetHandle(slot) && PsyncPupOn(slot) &&
            PsyncKind() == net::anim::psync::kCtxdown && melee_duel::IsMduMove(PsyncMove()) &&
            !engine::flag::Present("t2r-dtl-dodge-att-out-ps39.txt")) {
            const double t40 = PsyncMs() - PsyncT0();
            PsyncAttOut(t40);
            DtLog("dtl: dodge of slot %u out of its -hit follow-through - the attacker half on its puppet let go at t=%.0f ms of the pair (age %.0f ms)",
                  slot, t40, static_cast<double>(age));
        }
        const int rp = RunningPrio(slot, now);
        if (src == kDodge && DodgeAfterHit(slot)) {
            ++g.dropped;
            DtLog("dtl: dodge clip %llx on slot %u dropped - our blow on it was already confirmed (its ACK), the press came after the contact",
                  static_cast<unsigned long long>(sid), slot);
            return 1;
        }
        if (rp == kPair && src == kReact) {
            ++g.dropped;
            DtLog("dtl: %s clip %llx on slot %u dropped - the duel pair owns the puppet (it is the reaction)",
                  SrcName(src), static_cast<unsigned long long>(sid), slot);
            return 1;
        }
        if (rp == kDown) {
            ++g.dropped;
            DtLog("dtl: %s on slot %u dropped - down / dead", SrcName(src), slot);
            return 1;
        }
        if (rp && src <= rp) {   // wait for the running clip's blend-out point
            for (int i = 0; i < 6; ++i)
                if (g.q[i].used && g.q[i].src <= src) {
                    g.q[i].used = 0;
                    ++g.dropped;
                    DtLog("dtl: queued %s superseded by a newer %s - dropped", SrcName(g.q[i].src), SrcName(src));
                }
            for (int i = 0; i < 6; ++i) {
                if (!g.q[i].used) {
                    g.q[i].used = 1; g.q[i].src = src; g.q[i].slot = slot; g.q[i].sid = sid;
                    g.q[i].cut = cut; g.q[i].age0 = age; g.q[i].at = now;
                    const float stale = StaleMs(src, cut);
                    g.q[i].staleAt = now + static_cast<uint64_t>(stale > age ? stale - age : 0.0f);
                    ++g.queued;
                    DtLog("dtl: %s clip %llx on slot %u QUEUED behind the running %s (its blend-out point in %lld ms)",
                          SrcName(src), static_cast<unsigned long long>(sid), slot, SrcName(rp),
                          rp == kPair ? -1LL : static_cast<long long>(g.run.cancelAt - now));
                    return 1;
                }
            }
            ++g.dropped;
            return 1;
        }
        if (src == kSwing && g.pr.on && g.pr.sid != sid) ++g.corrected;
        Play0(slot, src, sid, cut, age, rp != 0);
        return 1;
    }

    void QueueTick0(uint64_t now)
    {
        for (int i = 0; i < 6; ++i) {
            if (!g.q[i].used) continue;
            if (!Partner0(g.q[i].slot)) { g.q[i].used = 0; continue; }
            const float age = g.q[i].age0 + static_cast<float>(now - g.q[i].at);
            if (now >= g.q[i].staleAt) {
                g.q[i].used = 0; ++g.dropped;
                DtLog("dtl: queued %s clip %llx on slot %u dropped stale (%.0f ms late, never played out of order)",
                      SrcName(g.q[i].src), static_cast<unsigned long long>(g.q[i].sid), g.q[i].slot,
                      static_cast<double>(age));
                continue;
            }
            if (g.q[i].src == kDodge && DodgeAfterHit(g.q[i].slot)) {
                g.q[i].used = 0; ++g.dropped;
                DtLog("dtl: queued dodge clip on slot %u dropped - our blow was confirmed (ACK) before it played", g.q[i].slot);
                continue;
            }
            const int rp = RunningPrio(g.q[i].slot, now);
            if (rp && g.q[i].src <= rp) continue;
            g.q[i].used = 0;
            Play0(g.q[i].slot, g.q[i].src, g.q[i].sid, g.q[i].cut, age, false);
        }
    }

    // ---- prediction --------------------------------------------------------------
    void PredSwing0(uint32_t slot, int row, int tce, float ow)
    {
        if (!Partner0(slot) || row < 0) return;
        const uint64_t sid = melee_duel::RowSwingSid(row);
        if (!sid) return;
        const uint64_t now = Ms();
        const float tc = static_cast<float>(melee_duel::RowTcMs(row));
        float late = ow - (static_cast<float>(tce) - tc);
        if (late < 0.0f) late = 0.0f;
        g.pr.on = 1; g.pr.row = row; g.pr.slot = slot; g.pr.sid = sid; g.pr.t0 = now;
        g.pr.swingT0 = now - static_cast<uint64_t>(ow);
        g.pr.contact = now + static_cast<uint64_t>(tce);
        ++g.predicted;
        if (!PupRoute0(slot, kSwing, sid, 0, late)) { g.pr.on = 0; return; }
        DtLog("dtl: PREDICTED swing %s on slot %u's puppet from its SWING message: contact on our clock in %lld ms (one-way %.0f ms)%s",
              SrcName(kSwing), slot, static_cast<long long>(g.pr.contact - now),
              static_cast<double>(ow), late > 0.0f ? " - catch-up for the lateness" : "");
    }

    void PredFin0(uint32_t slot, int row, int fin, int tce, float ow)
    {
        (void)row;
        if (fin < 0 || fin >= ctxdown::Count() || !ctxdown::At(fin).nseg) return;
        const char* ic = ctxdown::At(fin).seg[0].att;
        const uint64_t sid = SID(ic);
        const uint64_t now = Ms();
        const uint64_t ph = PuppetHandle(slot);
        const float im = ctxdown::SegLen(fin, 0) * 1000.0f;
        if (!(im > 50.0f) || !ph || tce <= 0) return;
        if (!Partner0(slot)) {
            const uint64_t r = MhrAnimate(ph, sid, 0.0f, 0.15f);
            if (r != ~0ULL && static_cast<float>(tce) > im + 1.0f) SpeedS(ph, sid, im / static_cast<float>(tce), 0);
            TO1_LOG("dtl: (timeline off) finisher windup %s on slot %u's puppet from its SWING message -> %llx at x%.2f",
                    ic, slot, static_cast<unsigned long long>(r),
                    static_cast<double>(static_cast<float>(tce) > im + 1.0f ? im / static_cast<float>(tce) : 1.0f));
            return;
        }
        if (PsyncRole() == 2 && PsyncAtt() == static_cast<int>(slot) && PsyncEntAtt() == ph && PsyncPupOn(slot))
            PsyncAttOut(PsyncMs() - PsyncT0());
        const bool paced = MctOn();
        float late = ow - (static_cast<float>(tce) - im);
        if (late < 0.0f || paced) late = 0.0f;
        g.pr.on = 1; g.pr.row = row; g.pr.slot = slot; g.pr.sid = sid; g.pr.t0 = now;
        g.pr.swingT0 = now - static_cast<uint64_t>(ow);
        g.pr.contact = paced ? now + static_cast<uint64_t>(tce) : now - static_cast<uint64_t>(ow) + static_cast<uint64_t>(tce);
        ++g.predicted;
        if (!PupRoute0(slot, kSwing, sid, 0, late)) { g.pr.on = 0; return; }
        const bool played = g.run.sid == sid && g.run.slot == slot && g.run.t0 == now;
        if (played && paced && static_cast<float>(tce) > im + 1.0f) SpeedS(ph, sid, im / static_cast<float>(tce), 0);
        DtLog("dtl: PREDICTED finisher windup %s (SP intro %s, %.0f ms) on slot %u's puppet from its SWING message: %s, contact on our clock in %lld ms (sender windup +%.0f ms, one-way %.0f ms)%s",
              ctxdown::At(fin).name, ic, static_cast<double>(im), slot,
              played ? "playing" : "queued behind the running clip",
              static_cast<long long>(g.pr.contact - now), static_cast<double>(static_cast<float>(tce) - im),
              static_cast<double>(ow),
              played && paced && static_cast<float>(tce) > im + 1.0f ? " - paced to the START"
              : late > 0.0f ? " - catch-up for the lateness" : "");
    }

    void NotePair0(uint32_t slot)
    {
        if (!g.on) return;
        if (g.pr.on && g.pr.slot == slot) {
            ++g.confSame; g.pr.on = 0;
            DtLog("dtl: predicted swing on slot %u CONFIRMED by its pair (%lld ms vs the predicted contact) - crossfade into the pair",
                  slot, static_cast<long long>(Ms() - g.pr.contact));
        }
        for (int i = 0; i < 6; ++i)
            if (g.q[i].used && g.q[i].slot == slot && g.q[i].src < kDodge) { g.q[i].used = 0; ++g.dropped; }
        if (g.run.slot == slot) g.run.src = 0;
    }

} // namespace gameplay::melee_duel_tl
