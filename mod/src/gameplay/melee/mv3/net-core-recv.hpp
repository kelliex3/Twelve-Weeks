#pragma once

// Part of net-core.hpp (include that, not this): the per-opcode receive handlers and the Mv3nRecv dispatch.
// Relies on the parts before it being included first.
#include "net-core-types.hpp"

namespace melee::mv3 {
// ---- receive: the per-opcode handlers of Mv3nRecv ----------------------

// the reliable-control messages, one handler each (the switch below calls them)
static void Mv3nRxPropose(Mv3nCtx *c, uint32_t s, const uint8_t *b, uint64_t len, uint64_t now, uint16_t sess)
{
        if (len < static_cast<uint64_t>(OfferWire::kMin) + 3)
            return;
        int come_join = b[OfferWire::kFlag] & kOfferJoinBit, their_delay = b[OfferWire::kDelay];
        const uint8_t *init = b + OfferWire::kInit;
        if (come_join) {    // s is in a bubble and asks us in
            if (c->state != MV3N_IDLE)
                return;
            uint8_t master = b[OfferWire::kMaster];
            uint16_t rs = Mv3nR16(b + OfferWire::kMasterSess);
            if (master >= MV3N_SLOTS || master == c->me)
                return;
            c->state = MV3N_JOINREQ;
            c->prop_slot = master;
            c->prop_us = now;
            c->sess = rs;
            uint8_t r[MV3N_PKT];
            r[0] = MV3N_OP_JOINREQ;
            Mv3nW16(r + CtlWire::kSess, rs);
            int n = JoinReqWire::kInit + Mv3nPutInit(c, r + JoinReqWire::kInit, NULL);
            Mv3nCtl(c, master, r, n, 0, now);
            Mv3nLog(c,
                     "mv3 net: slot %u invited us into sess %04x - join request to master %u",
                     s, rs, master);
            return;
        }
        if (c->state == MV3N_ACTIVE) {
            if (Mv3nIdxOf(&c->w, s) >= 0)
                return;
            uint8_t r[8];
            r[CtlWire::kOp] = MV3N_OP_REDIRECT;
            Mv3nW16(r + CtlWire::kSess, sess);
            r[RedirectWire::kMaster] = static_cast<uint8_t>( Mv3nMaster(c));
            Mv3nW16(r + RedirectWire::kSess, c->sess);
            Mv3nCtl(c, s, r, RedirectWire::kSize, 0, now);
            return;
        }
        int ok = 1;
        if (c->state == MV3N_PROPOSING && c->prop_slot == s) {
            if (c->me < s)
                return;     // both proposed: the lower slot's proposal stands, ours is answered
            Mv3nCtlDrop(c, 1);
        } else if (c->state != MV3N_IDLE)
            ok = 0;
        if (c->io.team_of
            && c->io.team_of(c->io.user,
                             s) == c->io.team_of(c->io.user, c->me))
            ok = 0;
        uint8_t r[MV3N_PKT];
        memset(r, 0, sizeof r);
        r[CtlWire::kOp] = MV3N_OP_ACCEPT;
        Mv3nW16(r + CtlWire::kSess, sess);
        r[OfferWire::kFlag] = static_cast<uint8_t>( ok);
        if (ok) {
            c->my_delay = static_cast<uint8_t>( Mv3nDelayFor(c, s));
        }
        r[OfferWire::kDelay] = c->my_delay;
        int n = OfferWire::kInit + Mv3nPutInit(c, r + OfferWire::kInit, NULL);
        Mv3nCtl(c, s, r, n, 0, now);
        if (ok) {
            c->state = MV3N_ACCEPTED;
            c->prop_slot = static_cast<uint8_t>( s);
            c->prop_id = sess;
            c->prop_us = now;
        }
        Mv3nLog(c,
                 "mv3 net: proposal %04x from slot %u %s (their delay wish %d)",
                 sess, s,
                 ok ? "accepted" : "refused (busy / teammate)",
                 their_delay);
        (void) init;
        return;
    
}

static void Mv3nRxAccept(Mv3nCtx *c, uint32_t s, const uint8_t *b, uint64_t len, uint64_t now, uint16_t sess)
{
    if (len < static_cast<uint64_t>(OfferWire::kMin) || c->state != MV3N_PROPOSING
        || c->prop_slot != s || sess != c->prop_id)
        return;
    if (!b[OfferWire::kFlag]) {
        Mv3nLog(c, "mv3 net: proposal %04x refused by slot %u", sess,
                 s);
        Mv3nCtlDrop(c, 1);
        Mv3nSessionClear(c);
        return;
    }
    Mv3nBeginMaster(c, s, b + OfferWire::kInit, b[OfferWire::kDelay], now);
    return;
}

static void Mv3nRxStart(Mv3nCtx *c, uint32_t s, const uint8_t *b, uint64_t len, uint64_t now, uint16_t sess)
{
        if (len < 27 || c->state != MV3N_ACCEPTED || c->prop_slot != s
            || sess != c->prop_id)
            return;
        int n = b[StartWire::kCount];
        if (n < 2 || n > MV3_MAX_F
            || len < static_cast<uint64_t>(StartWire::kFirst)
                + static_cast<uint64_t>( n) * StartWire::kFighter)
            return;
        uint8_t slots[MV3_MAX_F], teams[MV3_MAX_F];
        int16_t hps[MV3_MAX_F];
        Mv3In ins[MV3_MAX_F];
        int mine = -1;
        for (int i = 0; i < n; i++) {
            const uint8_t *q = b + StartWire::kFirst + i * StartWire::kFighter;
            slots[i] = q[StartWire::kSlot];
            teams[i] = q[StartWire::kTeam];
            hps[i] = static_cast<int16_t>( Mv3nR16(q + StartWire::kHp));
            Mv3nInGet(&ins[i], q + StartWire::kIn);
            if (slots[i] >= MV3N_SLOTS)
                return;
            if (slots[i] == c->me)
                mine = i;
        }
        if (mine < 0)
            return;
        int64_t ts = static_cast<int64_t>( Mv3nR64(b + StartWire::kTs)), t0 =
            static_cast<int64_t>( Mv3nR64(b + StartWire::kT0));
        int64_t ow = Mv3nOnewayUs(c, s);
        Mv3nCtlDrop(c, 1);
        Mv3nSessionClear(c);
        c->sess = sess;
        c->delay = b[StartWire::kDelay];
        c->seed = Mv3nR32(b + StartWire::kSeed);
        c->t0 = t0;
        c->off = ts + ow - static_cast<int64_t>( now);   // our first guess at the shared clock; PING / PONG refine it
        Mv3nStartWorld(c, n, slots, teams, hps, ins);
        Mv3nOwnFill(c, c->delay, &ins[mine]);
        Mv3nActivate(c, now);
        Mv3nLog(c,
                 "mv3 net: sess %04x START from slot %u: delay %u frames, t0 %+.0f ms from now (one-way est %.0f ms), seed %08x",
                 sess, s, c->delay,
                 static_cast<double>( (t0 - Mv3nShared(c, now))) / 1000.0,
                 static_cast<double>( ow) / 1000.0, c->seed);
        return;
    
}

static void Mv3nRxRedirect(Mv3nCtx *c, uint32_t s, const uint8_t *b, uint64_t len, uint64_t now, uint16_t sess)
{
    if (len < RedirectWire::kSize || c->state != MV3N_PROPOSING || c->prop_slot != s
        || sess != c->prop_id)
        return;
    {
        uint8_t master = b[RedirectWire::kMaster];
        uint16_t rs = Mv3nR16(b + RedirectWire::kSess);
        if (master >= MV3N_SLOTS || master == c->me)
            return;
        Mv3nCtlDrop(c, 1);
        c->state = MV3N_JOINREQ;
        c->prop_slot = master;
        c->prop_us = now;
        c->sess = rs;
        uint8_t r[MV3N_PKT];
        r[CtlWire::kOp] = MV3N_OP_JOINREQ;
        Mv3nW16(r + CtlWire::kSess, rs);
        int n = JoinReqWire::kInit + Mv3nPutInit(c, r + JoinReqWire::kInit, NULL);
        Mv3nCtl(c, master, r, n, 0, now);
        Mv3nLog(c,
                 "mv3 net: slot %u is in sess %04x - join request to master %u",
                 s, rs, master);
    }
    return;
}

static void Mv3nRxJoinReq(Mv3nCtx *c, uint32_t s, const uint8_t *b, uint64_t len, uint64_t now, uint16_t sess)
{
        if (len < 5 + 3 + MV3N_INLEN || c->state != MV3N_ACTIVE
            || sess != c->sess || c->leave_f)
            return;
        if (Mv3nMaster(c) != c->me) {
            uint8_t r[8];
            r[CtlWire::kOp] = MV3N_OP_REDIRECT;
            Mv3nW16(r + CtlWire::kSess, sess);
            r[RedirectWire::kMaster] = static_cast<uint8_t>( Mv3nMaster(c));
            Mv3nW16(r + RedirectWire::kSess, c->sess);
            Mv3nCtl(c, s, r, RedirectWire::kSize, 0, now);
            return;
        }
        if (Mv3nIdxOf(&c->w, s) >= 0)
            return;
        int nf = 0, k = -1, enemy = 0, team = b[JoinReqWire::kInit + InitWire::kTeam];
        for (int i = 0; i < MV3_MAX_F; i++)
            if (c->w.f[i].slot != 0xff) {
                nf++;
                if (c->w.f[i].team != team)
                    enemy = 1;
            }
        for (int i = 0; i < MV3_MAX_F; i++) {
            if (c->j[i].on && c->j[i].slot == s)
                return;
            if (!c->j[i].on && k < 0)
                k = i;
        }
        if (nf >= MV3_MAX_F || k < 0 || !enemy) {
            Mv3nLog(c,
                     "mv3 net: sess %04x join request from slot %u refused (%s)",
                     c->sess, s,
                     !enemy ? "no enemy of theirs inside" : "full");
            return;
        }
        int64_t ow = 0;
        for (uint32_t m = 0; m < MV3N_SLOTS; m++)
            if (c->p[m].dest || m == s) {
                int64_t o = Mv3nOnewayUs(c, m);
                if (o > ow)
                    ow = o;
            }
        uint32_t J =
            c->cur + MV3N_JOIN_LEAD + static_cast<uint32_t>( (ow * 2 / 16667));
        c->j[k].on = 1;
        c->j[k].f = J;
        c->j[k].slot = static_cast<uint8_t>( s);
        c->j[k].team = b[JoinReqWire::kInit + InitWire::kTeam];
        c->j[k].hp = static_cast<int16_t>( Mv3nR16(b + JoinReqWire::kInit + InitWire::kHp));
        Mv3nInGet(&c->j[k].in, b + JoinReqWire::kInit + InitWire::kIn);
        Mv3nPeerFresh(c, s, J, &c->j[k].in);
        c->p[s].dest = 1;
        c->p[s].last_rx_us = now;
        c->p[s].acked = J - 1;      // it needs our inputs from J on only
        uint8_t mask = 0;
        for (uint32_t m = 0; m < MV3N_SLOTS; m++)
            if (c->p[m].dest || m == c->me)
                mask |= static_cast<uint8_t>( (1u << m));
        uint8_t r[MV3N_PKT];
        memset(r, 0, sizeof r);
        r[CtlWire::kOp] = MV3N_OP_JOIN;
        Mv3nW16(r + CtlWire::kSess, c->sess);
        Mv3nW32(r + JoinWire::kFrame, J);
        r[JoinWire::kSlot] = static_cast<uint8_t>( s);
        memcpy(r + JoinWire::kTeam, b + JoinReqWire::kInit,
            InitWire::kSize);                       // [team][hp][in]
        Mv3nW64(r + JoinWire::kTs, static_cast<uint64_t>( c->t0));
        Mv3nW32(r + JoinWire::kSeed, c->seed);
        r[JoinWire::kDelay] = c->delay;
        r[JoinWire::kMe] = c->me;
        r[JoinWire::kMask] = mask;
        for (uint32_t m = 0; m < MV3N_SLOTS; m++)
            if (c->p[m].dest && m != c->me)
                Mv3nCtl(c, m, r, 56, 33, now);
        for (int i = 0; i < MV3_MAX_F; i++)
            if (!c->jsnap[i].on) {
                c->jsnap[i].on = 1;
                c->jsnap[i].slot = s;
                c->jsnap[i].f = J - 1;
                break;
            }
        Mv3nLog(c,
                 "mv3 net: sess %04x slot %u JOINS at frame %u (now %u, team %u)",
                 c->sess, s, J, c->cur, b[JoinReqWire::kInit + InitWire::kTeam]);
        return;
    
}

static void Mv3nRxJoin(Mv3nCtx *c, uint32_t s, const uint8_t *b, uint64_t len, uint64_t now, uint16_t sess)
{
        if (len < 56)
            return;
        uint32_t J = Mv3nR32(b + JoinWire::kFrame);
        uint8_t js = b[JoinWire::kSlot];
        if (js >= MV3N_SLOTS)
            return;
        Mv3In jin;
        Mv3nInGet(&jin, b + JoinWire::kIn);
        if (js == c->me) {
            if (c->state != MV3N_JOINREQ || sess != c->sess)
                return;
            int64_t ts = static_cast<int64_t>( Mv3nR64(b + JoinWire::kTs));
            Mv3nSessionClear(c);
            c->sess = sess;
            c->t0 = static_cast<int64_t>( Mv3nR64(b + JoinWire::kT0));
            c->seed = Mv3nR32(b + JoinWire::kSeed);
            c->delay = b[JoinWire::kDelay];
            c->off = ts + Mv3nOnewayUs(c, s) - static_cast<int64_t>( now);
            c->state = MV3N_JOINWAIT;
            c->prop_slot = static_cast<uint8_t>( s);
            c->prop_us = now;
            c->j[0].on = 1;
            c->j[0].f = J;
            c->j[0].slot = js;
            c->j[0].team = b[JoinWire::kTeam];
            c->j[0].hp = static_cast<int16_t>( Mv3nR16(b + JoinWire::kHp));
            c->j[0].in = jin;
            Mv3nPeerFresh(c, c->me, J, &jin);
            c->own_hi = J - 1;
            c->own_hp = c->hp_sent = c->j[0].hp;
            for (uint32_t m = 0; m < MV3N_SLOTS; m++)
                if ((b[JoinWire::kMask] >> m) & 1 && m != c->me) {
                    Mv3nPeerFresh(c, m, J - 0, NULL);
                    c->p[m].dest = 1;
                    c->p[m].last_rx_us = now;
                    c->p[m].contig = J - 1;
                }
            Mv3nLog(c,
                     "mv3 net: sess %04x join granted by master %u: frame %u, delay %u - waiting for its world",
                     sess, s, J, c->delay);
            return;
        }
        if (c->state != MV3N_ACTIVE || sess != c->sess
            || Mv3nIdxOf(&c->w, js) >= 0)
            return;
        int k = -1;
        for (int i = 0; i < MV3_MAX_F; i++) {
            if (c->j[i].on && c->j[i].slot == js)
                return;
            if (!c->j[i].on && k < 0)
                k = i;
        }
        if (k < 0)
            return;
        c->j[k].on = 1;
        c->j[k].f = J;
        c->j[k].slot = js;
        c->j[k].team = b[JoinWire::kTeam];
        c->j[k].hp = static_cast<int16_t>( Mv3nR16(b + JoinWire::kHp));
        c->j[k].in = jin;
        Mv3nPeerFresh(c, js, J, &jin);
        c->p[js].dest = 1;
        c->p[js].last_rx_us = now;
        c->p[js].acked = J - 1;
        if (J <= c->cur) {
            static uint32_t nl;
            if (MV3N_LOGCAP(nl, 10))
                Mv3nLog(c,
                         "mv3 net: sess %04x join of slot %u at frame %u arrived late (we are at %u) - rollback",
                         c->sess, js, J, c->cur);
            if (!c->rb_pending || J < c->rb_to)
                c->rb_to = J;
            c->rb_pending = 1;
            if (J <= c->floor)
                c->floor = J - 1;
        }
        Mv3nLog(c,
                 "mv3 net: sess %04x slot %u joins at frame %u (master %u)",
                 c->sess, js, J, s);
        return;
    
}

static void Mv3nRxSnapPkt(Mv3nCtx *c, uint32_t s, const uint8_t *b, uint64_t len, uint64_t now, uint16_t sess)
{
    if (sess != c->sess)
        return;
    Mv3nRxSnap(c, s, b, len, now);
    return;
}

static void Mv3nRxEnd(Mv3nCtx *c, uint32_t s, const uint8_t *b, uint64_t len, uint64_t now, uint16_t sess)
{
    if (sess != c->sess || c->state == MV3N_IDLE)
        return;
    {
        char d[48];
        snprintf(d, sizeof d, "slot %u ended it: %s", s, len >= 6
                 && b[EndWire::kWhy] < 8 ? MV3N_END_NAME[b[EndWire::kWhy]] : "?");
        if (c->state == MV3N_ACTIVE) {
            int others = 0;
            for (int i = 0; i < MV3_MAX_F; i++)
                if (c->w.f[i].slot != 0xff && c->w.f[i].slot != c->me
                    && c->w.f[i].slot != s)
                    others++;
            (void) others;
            Mv3nFinish(c, MV3N_END_ABORT, d, 0, now);
        } else {
            Mv3nLog(c, "mv3 net: %s", d);
            Mv3nCtlDrop(c, 1);
            Mv3nSessionClear(c);
        }
    }
    return;
}

static void Mv3nRxInputPkt(Mv3nCtx *c, uint32_t s, const uint8_t *b, uint64_t len, uint64_t now, uint16_t sess, Mv3nPeer *p)
{

    if (c->state == MV3N_ACTIVE || c->state == MV3N_JOINWAIT
        || c->state == MV3N_LINGER) {
        if (sess != c->sess)
            return;
        if (c->state == MV3N_LINGER) {
            uint32_t ack = Mv3nRec16(Mv3nR16(b + InputWire::kAck), c->own_hi);
            if (len >= MV3N_HDR && ack > p->acked && ack <= c->own_hi)
                p->acked = ack;
            return;
        }
        Mv3nRxInput(c, s, b, len, now);
    }
    return;

}

static void Mv3nRxPingPong(Mv3nCtx *c, uint32_t s, const uint8_t *b, uint64_t len, uint64_t now, uint16_t sess, Mv3nPeer *p, uint8_t op)
{

    if (sess != c->sess
        || (c->state != MV3N_ACTIVE && c->state != MV3N_JOINWAIT))
        return;
    if (op == MV3N_OP_PING && len >= 19) {
        uint8_t r[PingWire::kOff + 8];
        r[PingWire::kOp] = MV3N_OP_PONG;
        Mv3nW16(r + PingWire::kSess, c->sess);
        memcpy(r + PingWire::kT1, b + PingWire::kT1, 8);
        Mv3nW64(r + PingWire::kNow, now);
        Mv3nW64(r + PingWire::kOff, static_cast<uint64_t>( c->off));
        c->io.send(c->io.user, s, r, sizeof r);
        p->their_off = static_cast<int64_t>( Mv3nR64(b + PingWire::kNow));
        return;
    }
    if (op == MV3N_OP_PONG && len >= 27) {
        uint64_t t1 = Mv3nR64(b + PingWire::kT1), t2 = Mv3nR64(b + PingWire::kNow);
        if (t1 > now || now - t1 > 2000000)
            return;
        int64_t rtt = static_cast<int64_t>( (now - t1)), d =
            static_cast<int64_t>( t2) - static_cast<int64_t>( (t1 + static_cast<uint64_t>( rtt) / 2));
        p->smp[p->smp_i++ % kSmpRing].d = d;
        p->smp[(p->smp_i - 1) % kSmpRing].rtt = rtt;
        if (p->smp_n < static_cast<int>(kSmpRing))
            p->smp_n++;
        int bi = 0;
        for (int i = 1; i < p->smp_n; i++)
            if (p->smp[i].rtt < p->smp[bi].rtt)
                bi = i;
        p->d_us = p->smp[bi].d;
        p->rtt_us = p->smp[bi].rtt;
        p->have_d = 1;
        p->their_off = static_cast<int64_t>( Mv3nR64(b + PingWire::kOff));
        p->last_rx_us = now;
    }
    return;

}

static void Mv3nRxCack(Mv3nCtx *c, uint32_t s, const uint8_t *b, uint64_t len)
{
    if (len < 5)
        return;
    uint16_t cq = Mv3nR16(b + CtlWire::kSeq);
    for (int i = 0; i < MV3N_CTLQ; i++)
        if (c->q[i].on && c->q[i].dest == s && c->q[i].cq == cq)
            c->q[i].on = 0;
    return;

}

static void Mv3nRecv(Mv3nCtx *c, uint32_t s, const uint8_t *b,
                      uint64_t len, uint64_t now)
{
    if (s >= MV3N_SLOTS || s == c->me || !b || len < 3)
        return;
    uint8_t op = b[CtlWire::kOp];
    uint16_t sess = Mv3nR16(b + CtlWire::kSess);
    Mv3nPeer *p = &c->p[s];
    Mv3nRxInputPkt(c, s, b, len, now, sess, p);
    Mv3nRxPingPong(c, s, b, len, now, sess, p, op);
    Mv3nRxCack(c, s, b, len);
    // ---- reliable control: ACK every copy, act on the first
    if (len < 5)
        return;
    uint16_t cq = Mv3nR16(b + CtlWire::kSeq);
    {
        uint8_t a[5] = { MV3N_OP_CACK };
        Mv3nW16(a + 1, sess);
        Mv3nW16(a + 3, cq);
        c->io.send(c->io.user, s, a, 5);
    }
    if (Mv3nCtlSeen(c, s, cq))
        return;
    p->last_rx_us = now;
    switch (op) {
    case MV3N_OP_PROPOSE:
            Mv3nRxPropose(c, s, b, len, now, sess);
            return;
        case MV3N_OP_ACCEPT:
            Mv3nRxAccept(c, s, b, len, now, sess);
            return;
        case MV3N_OP_START:
            Mv3nRxStart(c, s, b, len, now, sess);
            return;
        case MV3N_OP_REDIRECT:
            Mv3nRxRedirect(c, s, b, len, now, sess);
            return;
        case MV3N_OP_JOINREQ:
            Mv3nRxJoinReq(c, s, b, len, now, sess);
            return;
        case MV3N_OP_JOIN:
            Mv3nRxJoin(c, s, b, len, now, sess);
            return;
        case MV3N_OP_SNAP:
            Mv3nRxSnapPkt(c, s, b, len, now, sess);
            return;
        case MV3N_OP_END:
            Mv3nRxEnd(c, s, b, len, now, sess);
            return;
        }
}

} // namespace melee::mv3
