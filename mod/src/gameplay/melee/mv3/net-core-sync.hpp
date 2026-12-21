#pragma once

// Part of net-core.hpp (include that, not this): input ring, sim step, rollback and confirmed-hash bookkeeping.
// Relies on the parts before it being included first.
#include "net-core-types.hpp"

namespace melee::mv3 {
static void Mv3nLog(Mv3nCtx *c, const char *fmt, ...)
{
    char b[400];
    va_list a;
    va_start(a, fmt);
    vsnprintf(b, sizeof b, fmt, a);
    va_end(a);
    if (c->io.log)
        c->io.log(c->io.user, b);
}

static uint32_t Mv3nRec16(uint16_t x, uint32_t ref)
{
    return ref + static_cast<uint32_t>( static_cast<int32_t>( static_cast<int16_t>( static_cast<uint16_t>( (x -
                                                            static_cast<uint16_t>(
                                                            ref))))));
}

static void Mv3nW16(uint8_t *b, uint16_t v)
{
    memcpy(b, &v, 2);
}

static void Mv3nW32(uint8_t *b, uint32_t v)
{
    memcpy(b, &v, 4);
}

static void Mv3nW64(uint8_t *b, uint64_t v)
{
    memcpy(b, &v, 8);
}

static uint16_t Mv3nR16(const uint8_t *b)
{
    uint16_t v;
    memcpy(&v, b, 2);
    return v;
}

static uint32_t Mv3nR32(const uint8_t *b)
{
    uint32_t v;
    memcpy(&v, b, 4);
    return v;
}

static uint64_t Mv3nR64(const uint8_t *b)
{
    uint64_t v;
    memcpy(&v, b, 8);
    return v;
}

static void Mv3nInPut(uint8_t *b, const Mv3In *in)
{
    b[InWire::kBtn] = in->btn;
    b[InWire::kSx] = static_cast<uint8_t>( in->sx);
    b[InWire::kSy] = static_cast<uint8_t>( in->sy);
    b[InWire::kWset] = in->wset;
    Mv3nW32(b + InWire::kPx, static_cast<uint32_t>( in->px));
    Mv3nW32(b + InWire::kPz, static_cast<uint32_t>( in->pz));
    Mv3nW32(b + InWire::kPy, static_cast<uint32_t>( in->py));
    Mv3nW16(b + InWire::kYaw, static_cast<uint16_t>( in->yaw));
    Mv3nW16(b + InWire::kFlags, in->flags.raw);
}

static void Mv3nInGet(Mv3In *in, const uint8_t *b)
{
    memset(in, 0, sizeof *in);
    in->btn = b[InWire::kBtn];
    in->sx = static_cast<int8_t>( b[InWire::kSx]);
    in->sy = static_cast<int8_t>( b[InWire::kSy]);
    in->wset = b[InWire::kWset];
    in->px = static_cast<int32_t>( Mv3nR32(b + InWire::kPx));
    in->pz = static_cast<int32_t>( Mv3nR32(b + InWire::kPz));
    in->py = static_cast<int32_t>( Mv3nR32(b + InWire::kPy));
    in->yaw = static_cast<int16_t>( Mv3nR16(b + InWire::kYaw));
    in->flags.raw = Mv3nR16(b + InWire::kFlags);
}

static int Mv3nInEq(const Mv3In *a, const Mv3In *b)
{
    return a->btn == b->btn && a->sx == b->sx && a->sy == b->sy
        && a->wset == b->wset && a->px == b->px && a->pz == b->pz
        && a->py == b->py && a->yaw == b->yaw && a->flags.raw == b->flags.raw;
}

static int32_t Mv3nClamp16(int32_t d)
{
    return d > 32767 ? 32767 : d < -32767 ? -32767 : d;
}

// the canonical form of our own input: exactly what the receivers decode (wset 3 bits, flags 4 bits, pose delta <= 32 m per frame)
static void Mv3nCanon(Mv3In *in, const Mv3In *prev)
{
    in->wset &= 7;
    in->flags.bits.rest &= 3;   // the wire carries only four flag bits
    if (in->sx == -128)
        in->sx = -127;
    if (in->sy == -128)
        in->sy = -127;
    if (prev) {
        in->px = prev->px + Mv3nClamp16(in->px - prev->px);
        in->pz = prev->pz + Mv3nClamp16(in->pz - prev->pz);
        in->py = prev->py + Mv3nClamp16(in->py - prev->py);
    }
}

static int Mv3nIdxOf(const Mv3World *w, uint32_t slot)
{
    for (int i = 0; i < MV3_MAX_F; i++)
        if (w->f[i].slot == slot && slot != 0xff)
            return i;
    return -1;
}

static int Mv3nContested(const Mv3World *w)
{                               // >= 2 fighters on >= 2 teams
    int n = 0, t = -1, two = 0;
    for (int i = 0; i < MV3_MAX_F; i++) {
        if (w->f[i].slot == 0xff)
            continue;
        n++;
        if (t < 0)
            t = w->f[i].team;
        else if (w->f[i].team != t)
            two = 1;
    }
    return n >= 2 && two;
}

static int64_t Mv3nShared(const Mv3nCtx *c, uint64_t now)
{
    return static_cast<int64_t>( now) + c->off + c->trim;
}

static int64_t Mv3nTarget(const Mv3nCtx *c, uint64_t now)
{
    int64_t d = Mv3nShared(c, now) - c->t0;
    return d < 0 ? -1 : d * 3 / 50000;
}

static uint64_t Mv3nFrameLocalUs(const Mv3nCtx *c, uint32_t f)
{
    return static_cast<uint64_t>( (c->t0 + MV3N_FRAME_US(f) - c->off - c->trim));
}

static int Mv3nDelayFor(Mv3nCtx *c, uint32_t slot)
{
    float r = c->io.rtt_ms ? c->io.rtt_ms(c->io.user, slot) : 0.0f;
    if (slot < MV3N_SLOTS && c->p[slot].have_d)
        r = static_cast<float>( c->p[slot].rtt_us) / 1000.0f;
    if (!(r > 0.0f))
        r = 150.0f;
    int d = static_cast<int>( (r * 0.5f / (1000.0f / MV3_HZ) + 0.5f));
    return d < MV3_DELAY_MIN ? MV3_DELAY_MIN : d >
        MV3_DELAY_MAX ? MV3_DELAY_MAX : d;
}

static int64_t Mv3nOnewayUs(Mv3nCtx *c, uint32_t slot)
{
    if (slot < MV3N_SLOTS && c->p[slot].have_d)
        return c->p[slot].rtt_us / 2;
    float r = c->io.rtt_ms ? c->io.rtt_ms(c->io.user, slot) : 0.0f;
    return static_cast<int64_t>( ((r > 0.0f ? r : 150.0f) * 500.0f));
}

// ---------------------------------------------------------------- input history
static Mv3nIent *Mv3nEnt(Mv3nCtx *c, uint32_t s, uint32_t f, int create)
{
    Mv3nIent *e = &c->p[s].r[f % MV3N_IH];
    if (e->f == f && (e->known || e->used_ok))
        return e;
    if (!create)
        return NULL;
    memset(e, 0, sizeof *e);
    e->f = f;
    return e;
}

static void Mv3nInpSet(Mv3nCtx *c, uint32_t s, uint32_t f,
                         const Mv3In *in, int leave, int hp_set,
                         int16_t hp)
{
    Mv3nPeer *p = &c->p[s];
    if (f < p->first || f + MV3N_IH / 2 < p->contig + 1
        || f > p->contig + MV3N_IH / 2)
        return;                 // outside the ring window
    Mv3nIent *e = Mv3nEnt(c, s, f, 1);
    if (e->known)
        return;
    e->in = *in;
    e->leave = static_cast<uint8_t>( (leave != 0));
    e->known = 1;
    e->hp_set = static_cast<uint8_t>( (hp_set != 0));
    e->hp = hp_set ? hp : 0;
    if (f > p->hi)
        p->hi = f;
    while (1) {
        Mv3nIent *n = Mv3nEnt(c, s, p->contig + 1, 0);
        if (!n || !n->known)
            break;
        p->contig++;
    }
    if ((c->state == MV3N_ACTIVE) && f <= c->cur && f > c->floor
        && s != c->me) {
        int rb = 0;
        if (e->used_ok
            && (!Mv3nInEq(&e->used, in) || e->used_hp_set != e->hp_set
                || e->used_hp != e->hp))
            rb = 1;
        if (leave && Mv3nIdxOf(&c->w, s) >= 0)
            rb = 1;             // its fighter should have gone at f
        if (rb) {
            if (!c->rb_pending || f < c->rb_to)
                c->rb_to = f;
            c->rb_pending = 1;
            c->w_late++;
        }
    }
}

static void Mv3nPredict(Mv3nCtx *c, uint32_t s, uint32_t f, Mv3In *out)
{
    Mv3nPeer *p = &c->p[s];
    Mv3nIent *e = Mv3nEnt(c, s, f, 0);
    if (e && e->known) {
        *out = e->in;
        return;
    }
    int64_t lo = static_cast<int64_t>( f) - 48;
    if (lo < static_cast<int64_t>( p->first))
        lo = p->first;
    for (int64_t kk = static_cast<int64_t>( f) - 1; kk >= lo; kk--) {
        uint32_t k = static_cast<uint32_t>( kk);
        Mv3nIent *a = Mv3nEnt(c, s, k, 0);
        if (!a || !a->known)
            continue;
        *out = a->in;
        Mv3nIent *b = k ? Mv3nEnt(c, s, k - 1, 0) : NULL;
        if (b && b->known && f - k <= 10) {     // keep walking the way it walked
            int32_t n = static_cast<int32_t>( (f - k));
            out->px += (a->in.px - b->in.px) * n;
            out->pz += (a->in.pz - b->in.pz) * n;
            out->py += (a->in.py - b->in.py) * n;
        }
        return;
    }
    if (p->has_base)
        *out = p->base;
    else
        memset(out, 0, sizeof *out);
    out->btn = 0;
}

static void Mv3nBaseFromFighter(Mv3In *in, const Mv3Fighter *f)
{
    memset(in, 0, sizeof *in);
    in->wset = f->wset;
    in->px = f->px;
    in->pz = f->pz;
    in->py = f->py;
    in->yaw = f->yaw;
    in->flags = Mv3InFlags{};
    in->flags.bits.canMelee = 1;
}

// ---------------------------------------------------------------- the sim driver
static void Mv3nSnapPut(Mv3nCtx *c)
{
    c->snap[c->cur % MV3_HIST] = c->w;
    c->snap_f[c->cur % MV3_HIST] = c->cur;
}

static void Mv3nStep(Mv3nCtx *c, int resim)
{
    uint32_t f = c->cur + 1;
    for (int k = 0; k < MV3_MAX_F; k++) {       // joins agreed for this frame
        if (!c->j[k].on || c->j[k].f != f
            || Mv3nIdxOf(&c->w, c->j[k].slot) >= 0)
            continue;
        int idx =
            Mv3SimAdd(&c->w, c->j[k].slot, c->j[k].team, &c->j[k].in);
        if (idx >= 0 && idx < MV3_MAX_F && c->j[k].hp >= 0)
            c->w.f[idx].hp = c->j[k].hp;
    }
    for (uint32_t s = 0; s < MV3N_SLOTS; s++) { // leaves carried in the owner's input stream
        int idx = Mv3nIdxOf(&c->w, s);
        if (idx < 0)
            continue;
        Mv3nIent *e = Mv3nEnt(c, s, f, 0);
        if (e && e->known && e->leave) {
            Mv3SimRemove(&c->w, idx);
            int first_time = c->p[s].left_f != f;
            c->p[s].left_f = f;
            if (first_time && s != c->me)
                Mv3nLog(c,
                         "mv3 net: sess %04x slot %u left the bubble at frame %u",
                         c->sess, s, f);
        }
    }
    if (!c->end_f && !Mv3nContested(&c->w))
        c->end_f = f;
    Mv3In in[MV3_MAX_F];
    memset(in, 0, sizeof in);
    for (int i = 0; i < MV3_MAX_F; i++) {
        uint32_t s = c->w.f[i].slot;
        if (s >= MV3N_SLOTS)
            continue;
        Mv3nPredict(c, s, f, &in[i]);
        Mv3nIent *e = Mv3nEnt(c, s, f, 1);
        e->used = in[i];
        e->used_ok = 1;
        e->used_hp_set = e->known && e->hp_set;
        e->used_hp = e->used_hp_set ? e->hp : 0;
        if (e->used_hp_set)
            c->w.f[i].hp = e->hp;       // the owner's engine hp, at the same frame in every sim
    }
    c->ev.n = 0;
    Mv3SimStep(&c->w, in, &c->ev);
    if (c->w.frame != f) {
        static uint32_t nl;
        if (MV3N_LOGCAP(nl, 4))
            Mv3nLog(c,
                     "mv3 net: sim step left frame %u, expected %u - forced",
                     c->w.frame, f);
        c->w.frame = f;
    }
    c->cur = f;
    Mv3nSnapPut(c);
    c->s_steps++;
    if (c->io.events)
        c->io.events(c->io.user, &c->ev, resim);
}

static void Mv3nHashResetFrom(Mv3nCtx *c, uint32_t from)
{
    for (int i = 0; i < 8; i++)
        if (c->myh[i].f >= from)
            c->myh[i].f = 0xffffffffu;
    uint32_t n =
        (from + MV3N_HASH_EVERY - 1) / MV3N_HASH_EVERY * MV3N_HASH_EVERY;
    if (!n)
        n = MV3N_HASH_EVERY;
    if (c->next_hf > n)
        c->next_hf = n;
}

static int Mv3nRollback(Mv3nCtx *c, uint32_t to)
{                               // redo frames to..cur
    if (to > c->cur || to <= c->floor)
        return 1;
    uint32_t base = to - 1;
    if (c->snap_f[base % MV3_HIST] != base) {
        static uint32_t nl;
        if (MV3N_LOGCAP(nl, 10))
            Mv3nLog(c,
                     "mv3 net: sess %04x rollback to %u impossible (snapshot gone, cur %u conf %u)",
                     c->sess, to, c->cur, c->conf);
        return 0;
    }
    uint32_t old = c->cur;
    c->w = c->snap[base % MV3_HIST];
    c->cur = base;
    if (c->end_f > base)
        c->end_f = 0;
    if (base < c->next_hf)
        Mv3nHashResetFrom(c, to);
    if (c->io.rolled_back)
        c->io.rolled_back(c->io.user, base);
    while (c->cur < old)
        Mv3nStep(c, 1);
    uint32_t len = old - base;
    c->s_rb++;
    c->s_rbf += len;
    if (len > c->s_rbmax)
        c->s_rbmax = len;
    c->w_rb++;
    c->w_rbf += len;
    if (len > c->w_rbmax)
        c->w_rbmax = len;
    return 1;
}

static uint32_t Mv3nConfirmedCalc(Mv3nCtx *c)
{
    uint32_t cf = c->cur;
    for (int i = 0; i < MV3_MAX_F; i++) {
        uint32_t s = c->w.f[i].slot;
        if (s >= MV3N_SLOTS)
            continue;
        if (c->p[s].contig < cf)
            cf = c->p[s].contig;
    }
    for (int k = 0; k < MV3_MAX_F; k++) // a join agreed for a frame we simulated: its inputs count from there
        if (c->j[k].on && c->j[k].f <= c->cur
            && c->p[c->j[k].slot].contig < cf)
            cf = c->p[c->j[k].slot].contig;
    for (uint32_t s = 0; s < MV3N_SLOTS; s++)   // a leaver whose leave bit came before the frames ahead of it: those frames are not final yet
        if (c->p[s].left_f && c->p[s].contig + 1 < c->p[s].left_f
            && c->p[s].contig < cf)
            cf = c->p[s].contig;
    if (cf < c->floor)
        cf = c->floor;
    return cf;
}

// ---------------------------------------------------------------- control messages (reliable)

} // namespace melee::mv3
