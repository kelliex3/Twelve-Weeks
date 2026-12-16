#pragma once

// Part of net-core.hpp (include that, not this): control queue, session messages, INPUT / SNAP senders, BEGIN-master.
// Relies on the parts before it being included first.
#include "net-core-types.hpp"

namespace melee::mv3 {
static void Mv3nCtl(Mv3nCtx *c, uint32_t dest, uint8_t *b, int len,
                     int ts_off, uint64_t now)
{
    if (dest >= MV3N_SLOTS || len > MV3N_PKT || len < 5)
        return;
    uint16_t cq = ++c->cseq;
    if (!cq)
        cq = ++c->cseq;
    Mv3nW16(b + CtlWire::kSeq, cq);
    if (ts_off)
        Mv3nW64(b + ts_off, static_cast<uint64_t>( Mv3nShared(c, now)));
    c->io.send(c->io.user, dest, b, len);
    for (int i = 0; i < MV3N_CTLQ; i++)
        if (!c->q[i].on) {
            c->q[i].on = 1;
            c->q[i].dest = static_cast<uint8_t>( dest);
            c->q[i].len = static_cast<uint8_t>( len);
            c->q[i].ts_off = static_cast<uint8_t>( ts_off);
            c->q[i].cq = cq;
            c->q[i].tries = 0;
            c->q[i].next_us = now + 100000;
            memcpy(c->q[i].b, b, static_cast<size_t>( len));
            return;
        }
}

static void Mv3nCtlTick(Mv3nCtx *c, uint64_t now)
{
    for (int i = 0; i < MV3N_CTLQ; i++) {
        if (!c->q[i].on || now < c->q[i].next_us)
            continue;
        if (++c->q[i].tries > 12) {
            static uint32_t nl;
            if (MV3N_LOGCAP(nl, 20))
                Mv3nLog(c,
                         "mv3 net: control op %u to slot %u never acked - given up",
                         c->q[i].b[0], c->q[i].dest);
            c->q[i].on = 0;
            continue;
        }
        if (c->q[i].ts_off)
            Mv3nW64(c->q[i].b + c->q[i].ts_off, static_cast<uint64_t>( Mv3nShared(c, now)));       // a resent START / JOIN carries the time it really left
        c->io.send(c->io.user, c->q[i].dest, c->q[i].b, c->q[i].len);
        int64_t rtt =
            c->p[c->q[i].dest].have_d ? c->p[c->q[i].dest].rtt_us : 200000;
        int64_t iv = rtt + rtt / 4;
        if (iv < 80000)
            iv = 80000;
        c->q[i].next_us = now + static_cast<uint64_t>( iv);
    }
}

static void Mv3nCtlDrop(Mv3nCtx *c, int keep_end)
{
    for (int i = 0; i < MV3N_CTLQ; i++)
        if (c->q[i].on && !(keep_end && c->q[i].b[0] == MV3N_OP_END))
            c->q[i].on = 0;
}

static int Mv3nCtlSeen(Mv3nCtx *c, uint32_t from, uint16_t cq)
{                               // 1 = a duplicate (the CACK went out anyway)
    Mv3nPeer *p = &c->p[from];
    for (int i = 0; i < 32; i++)
        if (p->seen[i] == cq)
            return 1;
    p->seen[p->seen_i++ % kSeenRing] = cq;
    return 0;
}

static int Mv3nPutInit(Mv3nCtx *c, uint8_t *b, Mv3In *in_out)
{                               // [u8 team][i16 hp][in 20]
    Mv3In in;
    memset(&in, 0, sizeof in);
    if (c->io.input)
        c->io.input(c->io.user, &in);
    in.btn = 0;
    Mv3nCanon(&in, NULL);
    b[InitWire::kTeam] =
        static_cast<uint8_t>( (c->io.team_of ? c->io.team_of(c->io.user, c->me) : 0));
    int16_t hp = c->io.hp ? c->io.hp(c->io.user) : 1000;
    Mv3nW16(b + InitWire::kHp, static_cast<uint16_t>( hp));
    Mv3nInPut(b + InitWire::kIn, &in);
    if (in_out)
        *in_out = in;
    return InitWire::kSize;
}

static void Mv3nSendInput(Mv3nCtx * c, uint32_t s, uint64_t now);
// ---------------------------------------------------------------- session lifecycle
static void Mv3nSessionClear(Mv3nCtx *c)
{
    uint8_t me = c->me;
    Mv3nIo io = c->io;
    uint16_t pc = c->prop_ctr, cq = c->cseq;
    // control queue survives (an END in flight)
    uint8_t q[sizeof c->q];
    memcpy(q, c->q, sizeof q);
    uint32_t nl[16];
    memcpy(nl, c->n_logs, sizeof nl);
    uint16_t seen[MV3N_SLOTS][32];
    uint8_t seen_i[MV3N_SLOTS];
    for (int s = 0; s < MV3N_SLOTS; s++) {
        memcpy(seen[s], c->p[s].seen, sizeof seen[s]);
        seen_i[s] = c->p[s].seen_i;
    }
    memset(c, 0, sizeof *c);
    c->me = me;
    c->io = io;
    c->prop_ctr = pc;
    c->cseq = cq;
    memcpy(c->q, q, sizeof q);
    memcpy(c->n_logs, nl, sizeof nl);
    for (int s = 0; s < MV3N_SLOTS; s++) {
        memcpy(c->p[s].seen, seen[s], sizeof seen[s]);
        c->p[s].seen_i = seen_i[s];
    }
    for (int i = 0; i < MV3_HIST; i++)
        c->snap_f[i] = 0xffffffffu;
    for (int i = 0; i < 8; i++)
        c->myh[i].f = 0xffffffffu;
    c->next_hf = MV3N_HASH_EVERY;
    c->own_hp = c->hp_sent = -1;
}

static void Mv3nPeerFresh(Mv3nCtx *c, uint32_t s, uint32_t first,
                            const Mv3In *base)
{
    Mv3nPeer *p = &c->p[s];
    uint16_t seen[32];
    uint8_t si = p->seen_i;
    memcpy(seen, p->seen, sizeof seen);
    memset(p, 0, sizeof *p);
    memcpy(p->seen, seen, sizeof seen);
    p->seen_i = si;
    p->first = first;
    p->contig = first - 1;
    p->hi = first - 1;
    for (int i = 0; i < MV3N_IH; i++)
        p->r[i].f = 0xffffffffu;
    if (base) {
        p->base = *base;
        p->has_base = 1;
    }
    p->cmp_hf = 0;
    p->cmp_floor = 0;
    p->rx_hf = 0xffffffffu;
}

static void Mv3nOwnFill(Mv3nCtx *c, uint32_t upto, const Mv3In *in)
{                               // our own inputs up to frame upto (never past our leave frame)
    Mv3nPeer *p = &c->p[c->me];
    while (c->own_hi < upto) {
        if (c->leave_f && c->own_hi >= c->leave_f)
            break;
        uint32_t f = c->own_hi + 1;
        Mv3In x;
        Mv3nIent *prev = Mv3nEnt(c, c->me, f - 1, 0);
        if (in)
            x = *in;
        else {
            memset(&x, 0, sizeof x);
            if (c->io.input)
                c->io.input(c->io.user, &x);
        }
        Mv3nCanon(&x, prev && prev->known ? &prev->in : NULL);
        int lv = 0, hs = 0;
        if (c->leave_why[0] && !c->leave_f) {
            c->leave_f = f;
            lv = 1;
            if (prev && prev->known)
                x = prev->in;
        }
        if (c->own_hp >= 0 && c->own_hp != c->hp_sent
            && (!c->hp_chg_f || f >= c->hp_chg_f + MV3N_K)) {
            hs = 1;
            c->hp_sent = c->own_hp;
            c->hp_chg_f = f;
        }
        Mv3nInpSet(c, c->me, f, &x, lv, hs, c->hp_sent);
        c->own_hi = f;
        (void) p;
    }
}

static void Mv3nActivate(Mv3nCtx *c, uint64_t now)
{
    c->state = MV3N_ACTIVE;
    c->act_us = now;
    c->w_us = now;
    c->conf = c->cur;
    c->floor = c->cur;
    Mv3nSnapPut(c);
    for (uint32_t s = 0; s < MV3N_SLOTS; s++)
        if (c->p[s].dest && !c->p[s].last_rx_us)
            c->p[s].last_rx_us = now;
    uint32_t n = (c->cur / MV3N_HASH_EVERY + 1) * MV3N_HASH_EVERY;
    c->next_hf = n;
}

static void Mv3nFinish(Mv3nCtx *c, int why, const char *detail,
                        int send_end, uint64_t now)
{
    int nf = 0;
    for (int i = 0; i < MV3_MAX_F; i++)
        if (c->w.f[i].slot != 0xff)
            nf++;
    uint32_t ef =
        why == MV3N_END_LEFT ? c->leave_f : why ==
        MV3N_END_OVER ? c->end_f : c->cur;
    Mv3nLog(c,
             "mv3 net: sess %04x END (%s%s%s) at frame %u (now %u, confirmed %u), %.1f s: %u steps, rollbacks %u (%u frames, max %u), stalls %u, desyncs %u / resyncs %u, %d fighters left",
             c->sess, MV3N_END_NAME[why], detail
             && *detail ? ": " : "", detail ? detail : "", ef, c->cur,
             c->conf, static_cast<double>( (now - c->act_us)) / 1e6, c->s_steps,
             c->s_rb, c->s_rbf, c->s_rbmax, c->s_stall, c->s_desync,
             c->s_resync, nf);
    Mv3nCtlDrop(c, 0);
    if (c->state == MV3N_ACTIVE)        // one last INPUT each: its ack lets a lingering leaver stop at once
        for (uint32_t s = 0; s < MV3N_SLOTS; s++)
            if (c->p[s].dest && s != c->me)
                Mv3nSendInput(c, s, now);
    if (send_end) {
        for (uint32_t s = 0; s < MV3N_SLOTS; s++) {
            if (!c->p[s].dest || s == c->me)
                continue;
            uint8_t b[EndWire::kSize] = { MV3N_OP_END };
            Mv3nW16(b + CtlWire::kSess, c->sess);
            b[EndWire::kWhy] = static_cast<uint8_t>( why);
            Mv3nCtl(c, s, b, EndWire::kSize, 0, now);
        }
    }
    if (why == MV3N_END_LEFT && c->leave_f) {
        c->state = MV3N_LINGER;
        c->linger_us = now;
        return;
    }                           // the tail of our inputs (the leave bit) still has to reach them
    Mv3nSessionClear(c);
}

static void Mv3nStartWorld(Mv3nCtx *c, int n, const uint8_t *slots,
                             const uint8_t *teams, const int16_t *hps,
                             const Mv3In *ins)
{
    Mv3SimInit(&c->w, c->seed);
    c->w.frame = 0;
    c->cur = 0;
    for (int i = 0; i < n; i++) {
        int idx = Mv3SimAdd(&c->w, slots[i], teams[i], &ins[i]);
        if (idx >= 0 && idx < MV3_MAX_F && hps[i] >= 0)
            c->w.f[idx].hp = hps[i];
        if (slots[i] == c->me) {
            c->own_hp = c->hp_sent = hps[i];
        }
        Mv3nPeerFresh(c, slots[i], 1, &ins[i]);
        if (slots[i] != c->me)
            c->p[slots[i]].dest = 1;
    }
}

// ---------------------------------------------------------------- API
static void Mv3nInit(Mv3nCtx *c, const Mv3nIo *io, uint8_t me)
{
    memset(c, 0, sizeof *c);
    c->io = *io;
    c->me = me;
    Mv3nSessionClear(c);
}

static int Mv3nActive(const Mv3nCtx *c)
{
    return c->state == MV3N_ACTIVE;
}

static uint32_t Mv3nMaster(const Mv3nCtx *c)
{                               // the lowest slot in the bubble: arbitrates joins, sends the joiner its world
    uint32_t m = 0xff;
    for (int i = 0; i < MV3_MAX_F; i++)
        if (c->w.f[i].slot < m)
            m = c->w.f[i].slot;
    return m;
}

static int Mv3nPropose(Mv3nCtx *c, uint32_t slot, uint64_t now)
{
    if (slot >= MV3N_SLOTS || slot == c->me)
        return 0;
    if (c->state == MV3N_ACTIVE) {
        if (Mv3nIdxOf(&c->w, slot) >= 0)
            return 1;
        for (int k = 0; k < MV3_MAX_F; k++)
            if (c->j[k].on && c->j[k].slot == slot)
                return 1;
        if (c->leave_f)
            return 0;
        Mv3nPeer *p = &c->p[slot];
        if (p->invite_us && now - p->invite_us < 500000)
            return 1;           // invite already out
        uint8_t b[MV3N_PKT];
        memset(b, 0, sizeof b);
        b[CtlWire::kOp] = MV3N_OP_PROPOSE;
        Mv3nW16(b + CtlWire::kSess, c->sess);
        b[OfferWire::kFlag] = 1;
        b[OfferWire::kDelay] = c->delay;
        int n = OfferWire::kInit + Mv3nPutInit(c, b + OfferWire::kInit, NULL);
        b[n++] = static_cast<uint8_t>( Mv3nMaster(c));
        Mv3nW16(b + n, c->sess);
        n += 2;
        Mv3nCtl(c, slot, b, n, 0, now);
        p->invite_us = now;
        Mv3nLog(c,
                 "mv3 net: sess %04x invites slot %u to join (master %u)",
                 c->sess, slot, Mv3nMaster(c));
        return 1;
    }
    if (c->state == MV3N_PROPOSING || c->state == MV3N_ACCEPTED
        || c->state == MV3N_JOINREQ || c->state == MV3N_JOINWAIT)
        return c->prop_slot == slot;
    if (c->state != MV3N_IDLE)
        return 0;
    if (c->io.team_of
        && c->io.team_of(c->io.user, slot) == c->io.team_of(c->io.user,
                                                            c->me))
        return 0;
    c->state = MV3N_PROPOSING;
    c->prop_slot = static_cast<uint8_t>( slot);
    c->prop_us = now;
    c->prop_id = static_cast<uint16_t>((c->me << kPropCtrBits) | (++c->prop_ctr & kPropCtrMask));
    c->my_delay = static_cast<uint8_t>( Mv3nDelayFor(c, slot));
    uint8_t b[MV3N_PKT];
    memset(b, 0, sizeof b);
    b[CtlWire::kOp] = MV3N_OP_PROPOSE;
    Mv3nW16(b + CtlWire::kSess, c->prop_id);
    b[OfferWire::kFlag] = 0;
    b[OfferWire::kDelay] = c->my_delay;
    int n = OfferWire::kInit + Mv3nPutInit(c, b + OfferWire::kInit, NULL);
    b[n++] = 0xff;
    Mv3nW16(b + n, 0);
    n += 2;
    Mv3nCtl(c, slot, b, n, 0, now);
    Mv3nLog(c,
             "mv3 net: propose %04x to slot %u (delay wish %u, rtt %.0f ms)",
             c->prop_id, slot, c->my_delay,
             c->io.rtt_ms ? static_cast<double>( c->io.rtt_ms(c->io.user, slot)) : 0.0);
    return 1;
}

static void Mv3nEnd(Mv3nCtx *c, const char *why, uint64_t now)
{                               // our own leave: a bit in our input stream at an agreed frame
    (void) now;
    if (c->state == MV3N_PROPOSING || c->state == MV3N_ACCEPTED
        || c->state == MV3N_JOINREQ || c->state == MV3N_JOINWAIT) {
        Mv3nLog(c, "mv3 net: %s cancelled (%s)",
                 c->state ==
                 MV3N_PROPOSING ? "proposal" : "pending bubble",
                 why ? why : "?");
        Mv3nCtlDrop(c, 1);
        Mv3nSessionClear(c);
        return;
    }
    if (c->state != MV3N_ACTIVE || c->leave_why[0])
        return;
    snprintf(c->leave_why, sizeof c->leave_why, "%s", why
             && *why ? why : "glue");
}

static void Mv3nSetHp(Mv3nCtx *c, int16_t hp10)
{                               // our engine hp x10: goes into our input stream at the next frame we sample (>= K frames after the last change)
    if (hp10 < 0)
        return;
    c->own_hp = hp10;
}

static void Mv3nHardEnd(Mv3nCtx *c, int why, const char *detail,
                          uint64_t now)
{                               // no agreed frame: match end, peer silent, desync storm
    if (c->state == MV3N_IDLE)
        return;
    if (c->state == MV3N_LINGER) {
        Mv3nSessionClear(c);
        return;
    }
    if (c->state != MV3N_ACTIVE) {
        Mv3nCtlDrop(c, 1);
        Mv3nSessionClear(c);
        return;
    }
    Mv3nFinish(c, why, detail, 1, now);
}

// ---------------------------------------------------------------- sending
static void Mv3nSendInput(Mv3nCtx *c, uint32_t s, uint64_t now)
{
    Mv3nPeer *p = &c->p[s], *mp = &c->p[c->me];
    uint32_t newest = c->own_hi, lo = mp->first;
    uint32_t a = p->acked + 1 > lo ? p->acked + 1 : lo;
    uint32_t f0 = a, n = 0;
    if (newest + 1 > a) {
        uint32_t span = newest - a + 1;
        if (span <= MV3N_K)
            n = span;
        else {
            n = MV3N_K;
            f0 = (p->alt++ & 1) ? a : newest - MV3N_K + 1;
        }                       // a hole older than K frames: every other packet repairs it from the oldest end
    }
    uint8_t b[MV3N_PKT];
    b[InputWire::kOp] = MV3N_OP_INPUT;
    Mv3nW16(b + InputWire::kSess, c->sess);
    Mv3nW16(b + InputWire::kF0, static_cast<uint16_t>( f0));
    b[InputWire::kCount] = static_cast<uint8_t>( n);
    Mv3nW16(b + InputWire::kAck, static_cast<uint16_t>( p->contig));
    Mv3nW16(b + InputWire::kCur, static_cast<uint16_t>( c->cur));
    b[InputWire::kAdv] = static_cast<uint8_t>( p->my_adv);
    uint32_t hf = 0xffff, hh = 0;
    for (int i = 0; i < 8; i++)
        if (c->myh[i].f != 0xffffffffu
            && (hf == 0xffff || c->myh[i].f > hf)) {
            hf = c->myh[i].f;
            hh = c->myh[i].h;
        }
    Mv3nW16(b + InputWire::kHashFrame, static_cast<uint16_t>( (hf == 0xffff ? 0xffff : hf)));
    Mv3nW32(b + InputWire::kHash, hh);
    Mv3In prev;
    memset(&prev, 0, sizeof prev);
    Mv3nIent *e0 = n ? Mv3nEnt(c, c->me, f0, 0) : NULL;
    if (e0 && e0->known)
        prev = e0->in;
    Mv3nW32(b + InputWire::kPrevPx, static_cast<uint32_t>( prev.px));
    Mv3nW32(b + InputWire::kPrevPz, static_cast<uint32_t>( prev.pz));
    Mv3nW32(b + InputWire::kPrevPy, static_cast<uint32_t>( prev.py));
    Mv3nW16(b + InputWire::kPrevYaw, static_cast<uint16_t>( prev.yaw));
    Mv3nW16(b + InputWire::kHp, 0);
    b[InputWire::kHpIdx] = 0xff;
    int len = MV3N_HDR;
    for (uint32_t i = 0; i < n; i++) {
        Mv3nIent *e = Mv3nEnt(c, c->me, f0 + i, 0);
        if (!e || !e->known) {
            n = i;
            break;
        }
        uint8_t *q = b + len;
        q[InputWire::kEntBtn] = e->in.btn;
        q[InputWire::kEntSx] = static_cast<uint8_t>( e->in.sx);
        q[InputWire::kEntSy] = static_cast<uint8_t>( e->in.sy);
        q[InputWire::kEntBits] = static_cast<uint8_t>(
            (e->in.wset & kInWsetMask)
            | ((e->in.flags & kInFlagsMask) << kInFlagsShift)
            | (e->leave ? kInLeaveBit : 0));
        Mv3nW16(q + InputWire::kEntDpx, static_cast<uint16_t>( static_cast<int16_t>( (e->in.px - prev.px))));
        Mv3nW16(q + InputWire::kEntDpz, static_cast<uint16_t>( static_cast<int16_t>( (e->in.pz - prev.pz))));
        Mv3nW16(q + InputWire::kEntDpy, static_cast<uint16_t>( static_cast<int16_t>( (e->in.py - prev.py))));
        Mv3nW16(q + InputWire::kEntDyaw, static_cast<uint16_t>( static_cast<int16_t>( (e->in.yaw - prev.yaw))));
        if (e->hp_set && b[InputWire::kHpIdx] == 0xff) {
            b[InputWire::kHpIdx] = static_cast<uint8_t>( i);
            Mv3nW16(b + InputWire::kHp, static_cast<uint16_t>( e->hp));
        }
        prev = e->in;
        len += InputWire::kEnt;
    }
    b[InputWire::kCount] = static_cast<uint8_t>( n);
    c->io.send(c->io.user, s, b, len);
    p->last_tx_us = now;
    if (n && f0 + n - 1 > p->sent_hi)
        p->sent_hi = f0 + n - 1;
}

static void Mv3nSendPing(Mv3nCtx *c, uint32_t s, uint64_t now)
{
    uint8_t b[PingWire::kOff];
    b[PingWire::kOp] = MV3N_OP_PING;
    Mv3nW16(b + PingWire::kSess, c->sess);
    Mv3nW64(b + PingWire::kT1, now);
    Mv3nW64(b + PingWire::kNow, static_cast<uint64_t>( c->off));
    c->io.send(c->io.user, s, b, sizeof b);
    c->p[s].last_ping_us = now;
}

// ---------------------------------------------------------------- receiving
static void Mv3nRxInput(Mv3nCtx *c, uint32_t s, const uint8_t *b,
                          uint64_t len, uint64_t now)
{
    if (len < MV3N_HDR)
        return;
    Mv3nPeer *p = &c->p[s];
    uint32_t n = b[InputWire::kCount];
    if (n > 16 || len < static_cast<uint64_t>(InputWire::kHdr) + static_cast<uint64_t>(InputWire::kEnt) * n)
        return;
    int16_t hpv = static_cast<int16_t>( Mv3nR16(b + InputWire::kHp));
    uint8_t hpi = b[InputWire::kHpIdx];
    uint32_t ref =
        c->state == MV3N_ACTIVE ? c->cur : (p->contig >
                                            c->own_hi ? p->contig : c->
                                            own_hi);
    uint32_t f0 = Mv3nRec16(Mv3nR16(b + InputWire::kF0), ref);
    uint32_t ack = Mv3nRec16(Mv3nR16(b + InputWire::kAck), c->own_hi);
    uint32_t their_cur = Mv3nRec16(Mv3nR16(b + InputWire::kCur), ref);
    int8_t their_adv = static_cast<int8_t>( b[InputWire::kAdv]);
    p->last_rx_us = now;
    if (ack > p->acked && ack <= c->own_hi)
        p->acked = ack;
    Mv3In in;
    memset(&in, 0, sizeof in);
    in.px = static_cast<int32_t>( Mv3nR32(b + InputWire::kPrevPx));
    in.pz = static_cast<int32_t>( Mv3nR32(b + InputWire::kPrevPz));
    in.py = static_cast<int32_t>( Mv3nR32(b + InputWire::kPrevPy));
    in.yaw = static_cast<int16_t>( Mv3nR16(b + InputWire::kPrevYaw));
    for (uint32_t i = 0; i < n; i++) {
        const uint8_t *q = b + InputWire::kHdr + InputWire::kEnt * i;
        in.btn = q[InputWire::kEntBtn];
        in.sx = static_cast<int8_t>( q[InputWire::kEntSx]);
        in.sy = static_cast<int8_t>( q[InputWire::kEntSy]);
        in.wset = q[InputWire::kEntBits] & kInWsetMask;
        in.flags = static_cast<uint16_t>( ((q[InputWire::kEntBits] >> kInFlagsShift) & kInFlagsMask));
        in.px += static_cast<int16_t>( Mv3nR16(q + InputWire::kEntDpx));
        in.pz += static_cast<int16_t>( Mv3nR16(q + InputWire::kEntDpz));
        in.py += static_cast<int16_t>( Mv3nR16(q + InputWire::kEntDpy));
        in.yaw =
            static_cast<int16_t>( static_cast<uint16_t>( (static_cast<uint16_t>( in.yaw) + Mv3nR16(q + InputWire::kEntDyaw))));
        Mv3nInpSet(c, s, f0 + i, &in, q[InputWire::kEntBits] & kInLeaveBit, hpi == i, hpv);
    }
    if (c->state == MV3N_ACTIVE) {
        // GGPO frame advantage: where we are vs where they are now (their frame + the one-way); they report the same from their side
        float ow_f =
            p->have_d ? static_cast<float>( p->rtt_us) / 2.0f / 16666.7f : 0.0f;
        float la = static_cast<float>( static_cast<int32_t>( (c->cur - their_cur))) - ow_f;
        int ila = static_cast<int>( (la + (la >= 0 ? 0.5f : -0.5f)));
        if (ila > 127)
            ila = 127;
        if (ila < -127)
            ila = -127;
        p->my_adv = static_cast<int8_t>( ila);
        p->adv_e =
            p->adv_e * 0.9f + 0.1f * (la - static_cast<float>( their_adv)) * 0.5f;
        uint16_t hf16 = Mv3nR16(b + InputWire::kHashFrame);
        if (hf16 != 0xffff) {
            p->rx_hf = Mv3nRec16(hf16, c->conf);
            p->rx_h = Mv3nR32(b + InputWire::kHash);
            p->rx_have = 1;
        }
    }
}

static void Mv3nSendSnap(Mv3nCtx *c, uint32_t s, uint32_t f, int reason,
                           uint64_t now)
{
    if (c->snap_f[f % MV3_HIST] != f)
        return;
    const uint8_t *d = reinterpret_cast<const uint8_t *>(&c->snap[f % MV3_HIST]);
    int total = static_cast<int>( sizeof(Mv3World)), cnt =
        (total + MV3N_CHUNK - 1) / MV3N_CHUNK;
    for (int i = 0; i < cnt; i++) {
        uint8_t b[MV3N_PKT];
        int l = total - i * MV3N_CHUNK;
        if (l > MV3N_CHUNK)
            l = MV3N_CHUNK;
        b[SnapWire::kOp] = MV3N_OP_SNAP;
        Mv3nW16(b + SnapWire::kSess, c->sess);
        Mv3nW32(b + SnapWire::kFrame, f);
        b[SnapWire::kIdx] = static_cast<uint8_t>( i);
        b[SnapWire::kCnt] = static_cast<uint8_t>( cnt);
        b[SnapWire::kReason] = static_cast<uint8_t>( reason);
        memcpy(b + SnapWire::kData, d + i * MV3N_CHUNK, static_cast<size_t>( l));
        Mv3nCtl(c, s, b, SnapWire::kData + l, 0, now);
    }
    c->p[s].last_snap_us = now;
}

static void Mv3nAdopt(Mv3nCtx *c, uint32_t f, const Mv3World *w,
                       uint64_t now)
{
    uint32_t old = c->cur;
    c->w = *w;
    c->w.frame = f;
    c->cur = f;
    for (int i = 0; i < MV3_HIST; i++)
        if (c->snap_f[i] != 0xffffffffu && c->snap_f[i] < f)
            c->snap_f[i] = 0xffffffffu; // never roll back into the old (wrong) past
    Mv3nSnapPut(c);
    c->floor = f;
    c->rb_pending = 0;
    if (c->end_f && c->end_f <= f)
        c->end_f = 0;
    if (!Mv3nContested(&c->w) && !c->end_f)
        c->end_f = f;
    for (uint32_t s = 0; s < MV3N_SLOTS; s++) {
        Mv3nPeer *p = &c->p[s];
        if (p->contig < f) {
            p->contig = f;
            while (1) {
                Mv3nIent *n = Mv3nEnt(c, s, p->contig + 1, 0);
                if (!n || !n->known)
                    break;
                p->contig++;
            }
        }
        if (p->cmp_floor < f)
            p->cmp_floor = f;
    }
    for (int i = 0; i < 8; i++)
        if (c->myh[i].f != 0xffffffffu && c->myh[i].f <= f)
            c->myh[i].f = 0xffffffffu;
    c->next_hf = (f / MV3N_HASH_EVERY + 1) * MV3N_HASH_EVERY;
    if (c->io.rolled_back)
        c->io.rolled_back(c->io.user, f);
    while (c->cur < old)
        Mv3nStep(c, 1);
    (void) now;
}

static void Mv3nRxSnap(Mv3nCtx *c, uint32_t s, const uint8_t *b,
                         uint64_t len, uint64_t now)
{
    if (len < static_cast<uint64_t>(SnapWire::kData) + 1)
        return;
    uint32_t f = Mv3nR32(b + SnapWire::kFrame);
    uint8_t idx = b[SnapWire::kIdx], cnt = b[SnapWire::kCnt], reason = b[SnapWire::kReason];
    int total = static_cast<int>( sizeof(Mv3World));
    if (cnt != (total + MV3N_CHUNK - 1) / MV3N_CHUNK || idx >= cnt
        || cnt > 31)
        return;
    if (c->srx.from != s || c->srx.f != f || c->srx.cnt != cnt) {
        c->srx.from = static_cast<uint8_t>( s);
        c->srx.f = f;
        c->srx.cnt = cnt;
        c->srx.mask = 0;
        c->srx.reason = reason;
    }
    int l = static_cast<int>( len) - SnapWire::kData;
    if (idx * MV3N_CHUNK + l > total)
        l = total - idx * MV3N_CHUNK;
    if (l <= 0)
        return;
    memcpy(c->srx.d + idx * MV3N_CHUNK, b + SnapWire::kData, static_cast<size_t>( l));
    c->srx.mask |= 1u << idx;
    if (c->srx.mask != (1u << cnt) - 1)
        return;
    c->srx.mask = 0;
    Mv3World w;
    memcpy(&w, c->srx.d, sizeof w);
    if (c->state == MV3N_JOINWAIT && reason == 0) {
        uint32_t jf = 0;
        for (int k = 0; k < MV3_MAX_F; k++)
            if (c->j[k].on && c->j[k].slot == c->me)
                jf = c->j[k].f;
        if (!jf || f != jf - 1)
            return;
        c->w = w;
        c->w.frame = f;
        c->cur = f;
        for (int i = 0; i < MV3_MAX_F; i++) {
            uint32_t ss = w.f[i].slot;
            if (ss >= MV3N_SLOTS || ss == c->me)
                continue;
            Mv3In base;
            Mv3nBaseFromFighter(&base, &w.f[i]);
            if (!c->p[ss].first)
                Mv3nPeerFresh(c, ss, f + 1, &base);
            else {
                c->p[ss].base = base;
                c->p[ss].has_base = 1;
                if (c->p[ss].contig < f)
                    c->p[ss].contig = f;
            }
            c->p[ss].dest = 1;
        }
        Mv3nActivate(c, now);
        Mv3nLog(c,
                 "mv3 net: sess %04x JOINED at frame %u (world from slot %u, delay %u, %u fighters before us)",
                 c->sess, jf, s, c->delay, static_cast<unsigned>( w.n));
        return;
    }
    if (c->state == MV3N_ACTIVE && reason == 1) {
        if (f + MV3N_IH / 2 < c->cur)
            return;             // far too old
        Mv3nLog(c,
                 "mv3 net: sess %04x RESYNC: adopting slot %u's world at frame %u (we are at %u, confirmed %u)",
                 c->sess, s, f, c->cur, c->conf);
        c->s_resync++;
        Mv3nAdopt(c, f, &w, now);
    }
}

static void Mv3nBeginMaster(Mv3nCtx *c, uint32_t s,
                              const uint8_t *init_b, int their_delay,
                              uint64_t now)
{                               // we proposed, s accepted: START
    uint8_t slots[2], teams[2];
    int16_t hps[2];
    Mv3In ins[2];
    uint8_t my_init[InitWire::kSize];
    Mv3nPutInit(c, my_init, &ins[0]);
    // canonical order: lower slot first (every machine adds the fighters in the same order)
    int lo = c->me < s ? 0 : 1;
    slots[lo] = c->me;
    teams[lo] = my_init[InitWire::kTeam];
    hps[lo] = static_cast<int16_t>( Mv3nR16(my_init + InitWire::kHp));
    Mv3nInGet(&ins[lo], my_init + InitWire::kIn);
    slots[1 - lo] = static_cast<uint8_t>( s);
    teams[1 - lo] = init_b[InitWire::kTeam];
    hps[1 - lo] = static_cast<int16_t>( Mv3nR16(init_b + InitWire::kHp));
    Mv3nInGet(&ins[1 - lo], init_b + InitWire::kIn);
    uint16_t sess = c->prop_id;
    unsigned my_delay = c->my_delay;
    int delay = c->my_delay > their_delay ? c->my_delay : their_delay;
    if (delay < MV3_DELAY_MIN)
        delay = MV3_DELAY_MIN;
    if (delay > MV3_DELAY_MAX)
        delay = MV3_DELAY_MAX;
    uint32_t seed =
        ::engine::math::KnuthHash32(static_cast<uint32_t>(now), 32)
            ^ (static_cast<uint32_t>(sess) << 8) ^ ::engine::math::kGolden32;
    if (!seed)
        seed = 1;
    int64_t ow = Mv3nOnewayUs(c, s);
    Mv3nCtlDrop(c, 1);
    Mv3nSessionClear(c);
    c->sess = sess;
    c->delay = static_cast<uint8_t>( delay);
    c->seed = seed;
    c->off = 0;
    c->t0 = Mv3nShared(c, now) + ow + 8000;    // frame 0 when START has just landed on their side
    Mv3nStartWorld(c, 2, slots, teams, hps, ins);
    Mv3In me_in = ins[lo];
    Mv3nOwnFill(c, delay, &me_in);
    uint8_t b[MV3N_PKT];
    memset(b, 0, sizeof b);
    b[StartWire::kOp] = MV3N_OP_START;
    Mv3nW16(b + StartWire::kSess, sess);
    Mv3nW64(b + StartWire::kT0, static_cast<uint64_t>( c->t0));
    Mv3nW32(b + StartWire::kSeed, seed);
    b[StartWire::kDelay] = static_cast<uint8_t>( delay);
    b[StartWire::kCount] = 2;
    int n = StartWire::kFirst;
    for (int i = 0; i < 2; i++) {
        b[n + StartWire::kSlot] = slots[i];
        b[n + StartWire::kTeam] = teams[i];
        Mv3nW16(b + n + StartWire::kHp, static_cast<uint16_t>( hps[i]));
        Mv3nInPut(b + n + StartWire::kIn, &ins[i]);
        n += StartWire::kFighter;
    }
    Mv3nCtl(c, s, b, n, 5, now);
    Mv3nActivate(c, now);
    Mv3nLog(c,
             "mv3 net: sess %04x START with slot %u: delay %d frames (wishes: ours %u, theirs %d), t0 in %.0f ms, seed %08x",
             sess, s, delay, my_delay, their_delay,
             static_cast<double>( (c->t0 - Mv3nShared(c, now))) / 1000.0, seed);
}

} // namespace melee::mv3
