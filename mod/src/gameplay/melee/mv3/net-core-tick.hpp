#pragma once

// Part of net-core.hpp (include that, not this): clock, hash compare and the per-frame Mv3nTick.
// Relies on the parts before it being included first.
#include "net-core-types.hpp"

namespace melee::mv3 {
// ---------------------------------------------------------------- tick
static void Mv3nClock(Mv3nCtx *c)
{
    int n = 0;
    int64_t sum = 0;
    for (uint32_t s = 0; s < MV3N_SLOTS; s++) {
        Mv3nPeer *p = &c->p[s];
        if (!p->dest || !p->have_d || s == c->me)
            continue;
        sum += p->d_us + p->their_off - c->off; // their shared clock minus ours
        n++;
    }
    if (n) {
        int64_t want = sum / (n + 1);   // move to the mean of everybody's shared clock (they move toward it too)
        if (want > 100000 || want < -100000)
            c->off += want;     // way off (a bad first guess): jump
        else
            c->off += want > 120 ? 120 : want < -120 ? -120 : want;
    }
    float adv = 0.0f;
    int na = 0;
    for (uint32_t s = 0; s < MV3N_SLOTS; s++)
        if (c->p[s].dest && s != c->me && c->p[s].have_d) {
            adv += c->p[s].adv_e;
            na++;
        }
    if (na) {
        adv /= static_cast<float>( na);
        if (adv > 1.0f && c->trim > -60000)
            c->trim -= 40;      // we run ahead of them: a little slower
        else if (adv < -1.0f && c->trim < 60000)
            c->trim += 40;
    }
}

static void Mv3nHashes(Mv3nCtx *c, uint64_t now)
{
    while (c->next_hf <= c->conf) {
        uint32_t f = c->next_hf;
        c->next_hf += MV3N_HASH_EVERY;
        if (c->snap_f[f % MV3_HIST] != f || f <= c->floor)
            continue;
        uint32_t h = Mv3SimHash(&c->snap[f % MV3_HIST]);
        int k = static_cast<int>( (f / MV3N_HASH_EVERY % kHashRing));
        c->myh[k].f = f;
        c->myh[k].h = h;
        if (c->io.hash_note)
            c->io.hash_note(c->io.user, f, h);
    }
    for (uint32_t s = 0; s < MV3N_SLOTS; s++) {
        Mv3nPeer *p = &c->p[s];
        if (!p->dest || !p->rx_have || p->rx_hf <= p->cmp_hf
            || p->rx_hf <= p->cmp_floor)
            continue;
        int k = -1;
        for (int i = 0; i < 8; i++)
            if (c->myh[i].f == p->rx_hf)
                k = i;
        if (k < 0) {
            if (p->rx_hf + 8 * MV3N_HASH_EVERY < c->next_hf)
                p->cmp_hf = p->rx_hf;
            continue;
        }                       // ours not computed yet: later
        p->cmp_hf = p->rx_hf;
        if (c->myh[k].h == p->rx_h)
            continue;
        c->s_desync++;
        c->w_desync++;
        uint32_t nl = c->n_logs[0]++;
        if (nl < 20)
            Mv3nLog(c,
                     "mv3 net: sess %04x DESYNC with slot %u at frame %u (ours %08x, theirs %08x)%s",
                     c->sess, s, p->rx_hf, c->myh[k].h, p->rx_h,
                     c->me <
                     s ? " - sending our confirmed world" :
                     " - waiting for theirs");
        if (c->me < s && now - p->last_snap_us > 500000) {
            Mv3nSendSnap(c, s, c->conf, 1, now);
            p->cmp_floor = c->conf;
        }
    }
}

static void Mv3nTick(Mv3nCtx *c, uint64_t now)
{
    Mv3nCtlTick(c, now);
    switch (c->state) {
    case MV3N_IDLE:
        return;
    case MV3N_PROPOSING:
    case MV3N_ACCEPTED:
    case MV3N_JOINREQ:
        if (now - c->prop_us > 1500000) {
            Mv3nLog(c, "mv3 net: %s with slot %u timed out",
                     c->state == MV3N_PROPOSING ? "proposal" : c->state ==
                     MV3N_ACCEPTED ? "accepted proposal (no START)" :
                     "join request", c->prop_slot);
            Mv3nCtlDrop(c, 1);
            Mv3nSessionClear(c);
        }
        return;
    case MV3N_LINGER:{
            int left = 0;
            for (uint32_t s = 0; s < MV3N_SLOTS; s++) {
                Mv3nPeer *p = &c->p[s];
                if (!p->dest || s == c->me || p->acked >= c->leave_f)
                    continue;
                left++;
                if (now - p->last_tx_us > 30000)
                    Mv3nSendInput(c, s, now);
            }
            if (!left || now - c->linger_us > 700000)
                Mv3nSessionClear(c);
            return;
        }
    case MV3N_JOINWAIT:{
            int64_t T = Mv3nTarget(c, now);
            uint32_t J = c->j[0].f;
            if (T >= 0 && static_cast<uint32_t>( T) + c->delay >= J)
                Mv3nOwnFill(c, static_cast<uint32_t>( T) + c->delay, NULL);
            for (uint32_t s = 0; s < MV3N_SLOTS; s++) {
                if (!c->p[s].dest || s == c->me)
                    continue;
                if (c->own_hi > c->p[s].sent_hi
                    || now - c->p[s].last_tx_us > 50000)
                    Mv3nSendInput(c, s, now);
                if (now - c->p[s].last_ping_us > 200000)
                    Mv3nSendPing(c, s, now);
            }
            if (now - c->prop_us > 2500000) {
                Mv3nLog(c,
                         "mv3 net: sess %04x join: the world never came - given up",
                         c->sess);
                Mv3nCtlDrop(c, 1);
                Mv3nSessionClear(c);
            }
            return;
        }
    default:
        break;
    }
    // ---- ACTIVE
    Mv3nClock(c);
    if (c->rb_pending) {
        c->rb_pending = 0;
        if (!Mv3nRollback(c, c->rb_to)) {
            Mv3nFinish(c, MV3N_END_STALL, "rollback past the history", 1,
                        now);
            return;
        }
    }
    int64_t T = Mv3nTarget(c, now);
    int steps = 0, stalled = 0;
    while (T >= 0 && static_cast<int64_t>( c->cur) < T && steps < MV3N_CATCHUP) {
        Mv3nOwnFill(c, c->cur + 1 + c->delay, NULL);  // (stops by itself at our leave frame)
        c->conf = Mv3nConfirmedCalc(c);
        if (c->cur + 1 - c->conf > MV3_HIST - 1) {
            stalled = 1;
            break;
        }
        Mv3nStep(c, 0);
        steps++;
    }
    c->conf = Mv3nConfirmedCalc(c);
    if (stalled) {
        if (!c->stall_us) {
            c->stall_us = now;
            c->s_stall++;
            c->w_stall++;
        } else if (now - c->stall_us > MV3N_STALL_END_US) {
            Mv3nFinish(c, MV3N_END_STALL, "a member's inputs stopped", 1,
                        now);
            return;
        }
    } else
        c->stall_us = 0;
    Mv3nHashes(c, now);
    for (int i = 0; i < MV3_MAX_F; i++)
        if (c->jsnap[i].on && c->conf >= c->jsnap[i].f) {       // master: the joiner's world (confirmed J - 1)
            Mv3nSendSnap(c, c->jsnap[i].slot, c->jsnap[i].f, 0, now);
            c->jsnap[i].on = 0;
        }
    for (int k = 0; k < MV3_MAX_F; k++)
        if (c->j[k].on && c->j[k].f + MV3_HIST < c->conf)
            c->j[k].on = 0;     // applied and out of the rollback window
    // leave rule: our nearest enemy farther than 4 m for 1 s
    int mi = Mv3nIdxOf(&c->w, c->me);
    if (mi >= 0 && !c->leave_why[0]) {
        int64_t best = -1;
        for (int i = 0; i < MV3_MAX_F; i++) {
            if (i == mi || c->w.f[i].slot == 0xff
                || c->w.f[i].team == c->w.f[mi].team)
                continue;
            int64_t dx = c->w.f[i].px - c->w.f[mi].px, dz =
                c->w.f[i].pz - c->w.f[mi].pz, d2 = dx * dx + dz * dz;
            if (best < 0 || d2 < best)
                best = d2;
        }
        if (best > static_cast<int64_t>( MV3N_FAR_MM) * MV3N_FAR_MM)
            c->far_n += steps;
        else
            c->far_n = 0;
        if (c->far_n >= MV3N_FAR_FRAMES)
            Mv3nEnd(c, "distance > 4 m for 1 s", now);
    }
    // send
    for (uint32_t s = 0; s < MV3N_SLOTS; s++) {
        Mv3nPeer *p = &c->p[s];
        if (!p->dest || s == c->me)
            continue;
        int member = Mv3nIdxOf(&c->w, s) >= 0;
        for (int k = 0; k < MV3_MAX_F; k++)
            if (c->j[k].on && c->j[k].slot == s)
                member = 1;
        if (!member) {          // it left: keep feeding it until it holds our inputs to its leave frame (it waits for them to confirm), then stop
            if (!p->left_us)
                p->left_us = now;
            if (p->acked + 1 >= p->left_f || now - p->left_us > 1000000) {
                p->dest = 0;
                continue;
            }
        }
        if (c->own_hi > p->sent_hi || now - p->last_tx_us > 50000)
            Mv3nSendInput(c, s, now);
        if (now - p->last_ping_us > 200000)
            Mv3nSendPing(c, s, now);
        if (member && p->last_rx_us
            && now - p->last_rx_us > MV3N_SILENT_US) {
            char d[32];
            snprintf(d, sizeof d, "slot %u", s);
            Mv3nFinish(c, MV3N_END_SILENT, d, 1, now);
            return;
        }
    }
    if (c->io.frame)
        c->io.frame(c->io.user, &c->w);
    // end: the bubble is over on every machine at end_f (deterministic), or we left at our leave frame. Wait for the frames before it to confirm.
    uint32_t ef = c->end_f;
    int why = MV3N_END_OVER;
    if (c->leave_f && c->cur >= c->leave_f && (!ef || c->leave_f <= ef)) {
        ef = c->leave_f;
        why = MV3N_END_LEFT;
    }
    if (ef && c->cur >= ef && (c->conf + 1 >= ef || c->cur >= ef + 30)) {
        Mv3nFinish(c, why, why == MV3N_END_LEFT ? c->leave_why : NULL, 0,
                    now);
        return;
    }
    if (now - c->w_us >= 5000000) {
        float rtt = 0.0f;
        int nr = 0;
        for (uint32_t s = 0; s < MV3N_SLOTS; s++)
            if (c->p[s].dest && c->p[s].have_d) {
                rtt += static_cast<float>( c->p[s].rtt_us) / 1000.0f;
                nr++;
            }
        Mv3nLog(c,
                 "mv3 net: sess %04x f%u conf %u delay %u | 5 s: rollbacks %u (%u frames, max %u), late inputs %u, stalls %u, desyncs %u | rtt %.0f ms, clock %+.1f trim %+.1f ms",
                 c->sess, c->cur, c->conf, c->delay, c->w_rb, c->w_rbf,
                 c->w_rbmax, c->w_late, c->w_stall, c->w_desync,
                 nr ? static_cast<double>( (rtt / static_cast<float>( nr))) : 0.0,
                 static_cast<double>( c->off) / 1000.0, static_cast<double>( c->trim) / 1000.0);
        c->w_us = now;
        c->w_rb = c->w_rbf = c->w_rbmax = c->w_stall = c->w_desync =
            c->w_late = 0;
    }
}

} // namespace melee::mv3
