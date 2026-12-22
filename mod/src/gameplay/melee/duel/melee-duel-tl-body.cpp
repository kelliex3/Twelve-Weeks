// melee-duel-tl-body.cpp - the trade yield, the window trim / reach, the body and the locator.
// Part of the melee_duel_tl port (tools/ext/melee_duel_tl.c); the public
// surface is melee-duel-tl.hpp.

#include "gameplay/melee/duel/melee-duel-tl-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/math.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/script/script.hpp"
#include "engine/types/bound-frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/handback.hpp"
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

    // ---- trade yield ---------------------------------------------------------------
    int TradeYield0(uint32_t from, uint32_t kind, uint64_t sentMs, double theirT0,
                   double clkShift, double skipMs, uint64_t move, uint64_t ourMove, int vic)
    {
        if (!On0() || PsyncRole() != 1 || kind != static_cast<uint32_t>(net::anim::psync::kCtxdown) ||
            PsyncKind() != net::anim::psync::kCtxdown || !melee_duel::IsMduMove(move) ||
            !melee_duel::IsMduMove(ourMove) || vic != static_cast<int>(from))
            return 0;
        const double now = PsyncMs();
        const double theirs = now - static_cast<double>(PsyncOneway(static_cast<int>(from))) - static_cast<double>(sentMs);
        const double ours = theirT0 - clkShift + skipMs;
        const double diff = theirs - ours;
        const uint32_t self = PsyncSelf();
        if (diff > kTradeWinMs) {
            DtLog("dtl: slot %u's blow %+.0f ms after ours - not a trade, our pair is in its tail: it yields, theirs plays (was a BUSY refusal = a lost blow)",
                  from, diff);
            return 1;
        }
        const int yield = diff < -kTieMs || (diff <= kTieMs && from < self);
        if (yield) ++g.tradesLost; else ++g.tradesWon;
        DtLog("dtl: TRADE with slot %u: its contact %+.0f ms vs ours (one-way %.0f) - %s", from, diff,
              static_cast<double>(PsyncOneway(static_cast<int>(from))),
              yield ? (diff < -kTieMs ? "theirs was first: our pair yields, theirs plays (crossfade)"
                                     : "a tie: the lower slot wins - theirs plays")
                    : (diff > kTieMs ? "ours was first: theirs is refused" : "a tie: the lower slot wins - ours stays"));
        return yield ? 1 : 0;
    }

    // ---- window trim / reach --------------------------------------------------------
    int WindowTrim0(uint32_t slot)
    {
        if (!Partner0(slot)) return 0;
        const int need = static_cast<int>(2.0f * PsyncOneway(static_cast<int>(slot))) + 34;
        int t = need - gTrimHold;
        if (t <= 0) return 0;
        if (t > 120) t = 120;
        ++g.winTrims;
        return t;
    }

    float ReachBonus0(int s)
    {
        if (!On0() || s < 0 || s >= kMaxPeers || !g.lf[s].npOk) return 0.0f;
        const float v = ::engine::math::Len2(g.lf[s].nv[0], g.lf[s].nv[2]);
        const float b = v * (static_cast<float>(PsyncOneway(s)) + 50.0f) / 1000.0f;
        return b > 0.9f ? 0.9f : b;
    }

    void NoteReach(int s, float d, float lim, float bonus)
    {
        ++g.reachSaves;
        DtLog("dtl: reach - slot %d at %.2f m was past %.2f m, inside with its latency motion +%.2f m: contact kept",
              s, static_cast<double>(d), static_cast<double>(lim), static_cast<double>(bonus));
    }

    void NoteAbort0(const char* why)
    {
        if (!g.on || PsyncKind() != net::anim::psync::kCtxdown || !melee_duel::IsMduMove(PsyncMove()) ||
            !(PsyncKillS() > 0.0f)) return;
        const double left = static_cast<double>(PsyncKillS()) * 1000.0 - (PsyncMs() - PsyncT0());
        if (left > 350.0)
            Trim(PsyncRole() == 2 ? "our victim half of a duel pair"
                                 : PsyncRole() == 1 ? "our attacker pair (both halves)" : "a duel pair",
                 static_cast<int>(left), why);
    }

    // ---- body ----------------------------------------------------------------------

    bool HbTake0(int s, uint64_t h, const char* why)
    {
        if (s < 0 || s >= kMaxPeers || !h || !BodyOn0() || PeerDowned(static_cast<uint32_t>(s)) || PsyncDead(h)) return false;
        const uint64_t now = Ms();
        if (MduSlot() != s && now >= g.lf[s].tailUntil) return false;
        g.lf[s].ok = 0; g.lf[s].hb = 1;
        if (now + static_cast<uint64_t>(kTailMs) > g.lf[s].tailUntil) g.lf[s].tailUntil = now + kTailMs;
        if (g.lf[s].tailUntil > g.tailAny) g.tailAny = g.lf[s].tailUntil;
        gRelMs[s] = now;
        DtLog("dtl: slot %d released by psync (%s) - the duel spring glides it onto the net (no raw net hand-back)", s, why);
        return true;
    }

    float PullS0(int k, uint64_t ent, float dbl)
    {
        if (k < 0 || k > 1 || !ent || ent == SID("player") || !PsyncDriveEaseOut() ||
            !PsyncStartOk(k) || !PsyncPlaceOk(k) || PsyncKind() != net::anim::psync::kCtxdown ||
            !melee_duel::IsMduMove(PsyncMove()) || !BodyOn0())
            return dbl;
        float a[3], b[3];
        PsyncStartLoc(k, a);
        PsyncPlace(k, b);
        const float d = ::engine::math::Len2(b[0] - a[0], b[2] - a[2]);
        float T = dbl;
        const float need = std::max(2.0f * d / kPullV, 0.0f);
        if (need > T) T = need > kPullMax ? (kPullMax > dbl ? kPullMax : dbl) : need;
        if (T > dbl + 0.01f) {
                TO1_LOG("dtl: %s half's start pull on the puppet %.2f -> %.2f s (%.2f m off its spot)", k ? "victim" : "attacker",
                    static_cast<double>(dbl), static_cast<double>(T), static_cast<double>(d));
        }
        return T;
    }

    void Sep(int s, LocatorFilter& f, float dt, const float* net)
    {
        float me[8];
        const bool haveMe = PsyncLoc(SID("player"), me);
        if (!haveMe || !ps::PsLocOk(me) || LocalHp() <= 0.0f || Downed()) return;
        const float dx = f.d[0] - me[0], dz = f.d[2] - me[2], dy = f.d[1] - me[1];
        const float dist = ::engine::math::Len2(dx, dz);
        if (dist >= kMinSep || ::engine::math::Abs(dy) > 1.0f) return;
        float ux, uz;
        if (dist > 0.02f) { ux = dx / dist; uz = dz / dist; }
        else {
            const float nx = net[0] - me[0], nz = net[2] - me[2], nl = ::engine::math::Len2(nx, nz);
            if (nl > 0.02f) { ux = nx / nl; uz = nz / nl; }
            else { const float y = ps::YawDeg(me) * ::engine::math::kDegToRad; ux = std::sin(y); uz = std::cos(y); }
        }
        const float push = kMinSep - dist, st0 = kSepV * dt;
        const float st = st0 > push ? push : st0;
        f.d[0] += ux * st; f.d[2] += uz * st;
        const float vr = f.v[0]*ux + f.v[2]*uz;
        if (vr < 0.0f) { f.v[0] -= ux * vr; f.v[2] -= uz * vr; }
        (void)s;
    }

    // ---- locator ---------------------------------------------------------------------
    bool Locator0(uint64_t h, void* loc)
    {
        if (!h || !g.on) return false;
        if (MduSlot() < 0 && Ms() >= g.tailAny) return false;
        int s = -1;
        for (int i = 0; i < kMaxPeers; ++i) if (PuppetHandle(static_cast<uint32_t>(i)) == h) { s = i; break; }
        if (s < 0) return false;
        const uint64_t now = Ms();
        const bool duel = MduSlot() == s;
        const bool body = BodyOn0();
        if (duel) {
            g.lf[s].tailUntil = now + kTailMs;
            g.lf[s].tailHard = now + kTailMaxMs;
            const uint64_t ta = body ? g.lf[s].tailHard : g.lf[s].tailUntil;
            if (ta > g.tailAny) g.tailAny = ta;
        }
        if (!duel && now >= g.lf[s].tailUntil && !(body && g.lf[s].ok && now < g.lf[s].tailHard)) {
            const bool was = g.lf[s].ok && body;
            g.lf[s].ok = 0; g.lf[s].npOk = 0; g.lf[s].hb = 0;
            if (was) {
                DtLog("dtl: slot %d tail limit (%u frames, max offset %.2f m) - psync's hand-back glide finishes it",
                      s, g.lf[s].n, static_cast<double>(g.lf[s].maxe));
                g.lf[s].tailHard = 0;
                if (!PeerDowned(static_cast<uint32_t>(s)) && !PsyncDead(h)) {
                    PsyncHbArm(s, h, "duel spring tail limit");
                    return PsyncLocatorHandback(h, loc);
                }
            }
            return false;
        }
        const auto* nb = static_cast<const engine::types::BoundFrame*>(loc);
        if (!nb || nb->magic[0] != engine::types::kBoundFrameMagic || nb->binding)
            return false;
        float net[8];
        std::memcpy(net, nb->local, sizeof net);
        net[3] = 1.0f;
        if (!ps::PsLocOk(net) || PsyncDead(h) || PeerDowned(static_cast<uint32_t>(s))) {
            const bool was = g.lf[s].ok != 0;
            g.lf[s].ok = 0; g.lf[s].hb = 0;
            if (was && body && ps::PsLocOk(net) && !PsyncDead(h)) {
                PsyncHbArm(s, h, "downed in the duel spring");
                return PsyncLocatorHandback(h, loc);
            }
            return false;
        }
        const double t = PsyncMs();
        LocatorFilter& f = g.lf[s];
        if (f.h != h) { f.ok = 0; f.npOk = 0; f.h = h; }
        float dt = f.ok ? static_cast<float>((t - f.t) / 1000.0) : 0.0f;
        if (f.ok && dt <= 0.0005f) return false;
        if (dt > 0.1f) dt = 0.1f;
        f.t = t;
        // dodger puppet travel cap
        if (!engine::flag::Present("t2r-dodge-puppet-cap-old.txt") && MdgPupAnimMs(static_cast<uint32_t>(s)) &&
            now - MdgPupAnimMs(static_cast<uint32_t>(s)) < 1300) {
            // held to kDodgeCap from the press spot (net = dodger's controller on the unscaled root)
        }
        // net velocity
        if (f.npOk && dt > 0.0f) {
            const float sx = net[0]-f.np[0], sy = net[1]-f.np[1], sz = net[2]-f.np[2];
            const float sp = ::engine::math::Len2(sx, sz) / dt;
            if (sp <= kVmax) {
                const float kk = 1.0f - std::exp(-dt / 0.06f);
                f.nv[0] += (sx/dt - f.nv[0]) * kk;
                f.nv[1] += (sy/dt - f.nv[1]) * kk;
                f.nv[2] += (sz/dt - f.nv[2]) * kk;
            } else ++f.jumps;
        } else f.nv[0] = f.nv[1] = f.nv[2] = 0.0f;
        std::memcpy(f.np, net, 12); f.npOk = 1;
        const float ny = ps::YawDeg(net);
        if (!f.ok) {
            float l8[8];
            const bool have = PsyncLoc(h, l8);
            if (!have || !ps::PsLocOk(l8)) return false;
            std::memcpy(f.d, l8, 12);
            std::memcpy(f.v, f.nv, 12);
            f.yaw = ps::YawDeg(l8); f.ok = 1; f.n = 0; f.maxe = 0.0f;
            const float e0 = ::engine::math::HDistance(net, l8);
            DtLog("dtl: slot %d puppet position owned by the timeline (%s%s): starts %.2f m / %.0f deg off the net, spring %.1f rad/s, drift <= %.1f m/s",
                  s, duel ? "duel" : "tail", f.hb ? ", psync release" : "", static_cast<double>(e0),
                  static_cast<double>(::engine::math::Abs(ps::WrapDeg(ny - f.yaw))), static_cast<double>(kOmega),
                  static_cast<double>(body ? kDriftMax : kDrift));
            f.hb = 0;
            if (e0 > kTeleport) { std::memcpy(f.d, net, 12); f.yaw = ny; }
            dt = 0.0f;
        }
        {
            float ppx = 0.0f, ppz = 0.0f, pyaw = 0.0f;
            if (MdgPpPos(s, now, net, &ppx, &ppz, &pyaw)) {
                if (dt > 0.0f) {
                    f.v[0] = (ppx - f.d[0]) / dt; f.v[2] = (ppz - f.d[2]) / dt;
                    const float vl = ::engine::math::Len2(f.v[0], f.v[2]);
                    if (vl > kVmax) { f.v[0] *= kVmax / vl; f.v[2] *= kVmax / vl; }
                }
                f.d[0] = ppx; f.d[2] = ppz;
                if (dt > 0.0f) {
                    f.d[1] += (net[1] - f.d[1]) * (1.0f - std::exp(-dt / 0.08f));
                    const float dy = ps::WrapDeg(pyaw - f.yaw), mx = kYawRate * dt;
                    float st = dy * (1.0f - std::exp(-dt / 0.08f));
                    if (st > mx) st = mx; else if (st < -mx) st = -mx;
                    f.yaw = ps::WrapDeg(f.yaw + st);
                }
                ++f.n;
                return true;
            }
        }
        float e[3] = { f.d[0]-net[0], f.d[1]-net[1], f.d[2]-net[2] };
        float el = ::engine::math::Len2(e[0], e[2]);
        if (el > kTeleport) {
            DtLog("dtl: slot %d net position %.1f m away (respawn / teleport) - taken as is", s, static_cast<double>(el));
            std::memcpy(f.d, net, 12); std::memcpy(f.v, f.nv, 12); f.yaw = ny; el = 0.0f; dt = 0.0f;
        }
        if (el > f.maxe) f.maxe = el;
        {
            const auto& ps = net::anim::paired::Get();
            const int hk = ps.role ? (s == ps.vic ? 1 : 0) : 0;
            const double tMs = ps.t0Ms > 0.0 ? net::anim::paired::Ms() - ps.t0Ms : 0.0;
            net::anim::paired::NoteErr(hk, el, tMs, net::match::downed::PeerState(static_cast<uint8_t>(s)) != net::match::downed::kStateUp);
        }
        if (dt > 0.0f) {
            const bool clip = g.run.src && g.run.slot == static_cast<uint32_t>(s) && now < g.run.end && el < 1.2f;
            const float w = kOmega;
            for (int i = 0; i < 3; ++i) {
                float rv = f.v[i] - f.nv[i];
                const float acc = clip ? -2.0f * w * rv : -w * w * e[i] - 2.0f * w * rv;
                rv += acc * dt;
                f.v[i] = f.nv[i] + rv;
            }
            float cx = f.v[0]-f.nv[0], cz = f.v[2]-f.nv[2];
            const float cl = ::engine::math::Len2(cx, cz);
            const float cap = body ? std::min(kDrift + kDriftK * el, kDriftMax) : kDrift;
            if (cl > cap) { f.v[0] = f.nv[0] + cx*cap/cl; f.v[2] = f.nv[2] + cz*cap/cl; }
            const float cy = f.v[1]-f.nv[1];
            if (cy > 4.0f) f.v[1] = f.nv[1] + 4.0f; else if (cy < -4.0f) f.v[1] = f.nv[1] - 4.0f;
            for (int i = 0; i < 3; ++i) f.d[i] += f.v[i] * dt;
            const float dy = ps::WrapDeg(ny - f.yaw), mx = kYawRate * dt;
            float st = dy * (1.0f - std::exp(-dt / 0.05f));
            if (st > mx) st = mx; else if (st < -mx) st = -mx;
            f.yaw = ps::WrapDeg(f.yaw + st);
            if (body) Sep(s, f, dt, net);
        }
        ++f.n;
        if (!duel && el < 0.05f && (!body || (::engine::math::Abs(ps::WrapDeg(ny - f.yaw)) < 3.0f))) {
            DtLog("dtl: slot %d puppet back on the net position after the duel (%u frames, max offset %.2f m, %u net jumps absorbed)",
                  s, f.n, static_cast<double>(f.maxe), f.jumps);
            f.ok = 0; f.tailUntil = 0;
            return false;
        }
        // write the displayed locator
        {
            const auto& ps = net::anim::paired::Get();
            const int hk = ps.role ? (s == ps.vic ? 1 : 0) : 0;
            net::anim::paired::NotePut(true, static_cast<uint64_t>(t), f.jumps, hk);
        }
        return true;
    }

    void LocReset0(int s) { if (s >= 0 && s < kMaxPeers) g.lf[s].ok = 0; }

    bool PlacedLocator(int slot, float out8[8]) noexcept
    {
        if (!out8 || slot < 0 || slot >= kMaxPeers)
            return false;
        const LocatorFilter& f = g.lf[slot];
        if (!f.ok)
            return false;
        out8[0] = f.d[0]; out8[1] = f.d[1]; out8[2] = f.d[2]; out8[3] = 1.0f;
        const float h = ::engine::math::DegToRad(f.yaw) * 0.5f;
        out8[4] = 0.0f; out8[5] = std::sin(h); out8[6] = 0.0f; out8[7] = std::cos(h);
        return true;
    }

    void GapTick(int s)
    {
        // ext gap_tick: the gap between duel swings - the victim regains control.
        // No gap-state tracking yet -> no-op.
        (void)s;
    }

    void SnapTick(double t)
    {
        const uint32_t self = PsyncSelf();
        for (int k = 0; k < 2; ++k) {
            const uint64_t h = k == 0 ? SID("player") : (MduSlot() >= 0 ? PuppetHandle(static_cast<uint32_t>(MduSlot())) : 0);
            SnapSample& d = g.sd[k];
            if (!h || (k == 1 && MduSlot() < 0)) { d.ok = 0; continue; }
            float l8[8];
            if (!PsyncLoc(h, l8) || !ps::PsLocOk(l8)) { d.ok = 0; continue; }
            if (d.ok && d.h == h) {
                float dt = static_cast<float>((t - d.t) / 1000.0);
                if (dt <= 0.0f || dt > 0.1f) dt = 1.0f / 60.0f;
                const float m[3] = { l8[0]-d.p[0], l8[1]-d.p[1], l8[2]-d.p[2] };
                float ex[3] = { d.v[0]*dt, d.v[1]*dt, d.v[2]*dt };
                const float rx = m[0]-ex[0], rz = m[2]-ex[2];
                const float r = ::engine::math::Len2(rx, rz);
                const float ml = ::engine::math::Len2(m[0], m[2]);
                if (r > kSnapM && ml < kTeleport) {
                    ++g.snaps[k];
                    DtLog("dtl: SNAP slot %u %.2f m in 1 frame (moved %.2f m, velocity explains %.2f m; %s)",
                          k == 0 ? self : static_cast<uint32_t>(MduSlot()), static_cast<double>(r),
                          static_cast<double>(ml), static_cast<double>(::engine::math::Len2(ex[0], ex[2])),
                          k == 0 ? "us" : "the partner's puppet");
                }
            } else { d.v[0] = d.v[1] = d.v[2] = 0.0f; }
            std::memcpy(d.p, l8, 12);
            d.t = t; d.h = h; d.ok = 1;
        }
    }

    void BodySummary(bool log)
    {
        if (log && BodyOn0())
            TO1_LOG("dtl: body 30 s - max unexplained step us %.2f / partner %.2f m/frame, max yaw us %.0f / partner %.0f deg/frame",
                    static_cast<double>(g.sd[0].p[0]), static_cast<double>(g.sd[1].p[0]),
                    static_cast<double>(g.sd[0].p[2]), static_cast<double>(g.sd[1].p[2]));
    }

    void DeadCut440(uint32_t slot, uint64_t h)
    {
        const bool old = engine::flag::Present("t2r-dead-replica-cut-old.txt");
        const bool had = g.run.src && g.run.slot == slot && g.run.ent == h && g.run.sid && Ms() - g.run.t0 < 2000;
        TO1_LOG("fling: slot %u died here - duel replica on its puppet: %s clip %llx - %s (ps44 T5)", slot,
                had ? SrcName(g.run.src) : "none", static_cast<unsigned long long>(had ? g.run.sid : 0ULL),
                old ? "old: left to its blend-out" : had ? "stopped at once (no clip align on the corpse)" : "nothing to stop");
        if (old) return;
        if (had) { gameplay::melee_hit_react::MhrStop(h, g.run.sid, 0.0f); g.run.end = Ms(); g.run.cancelAt = g.run.end; }
    }

 // namespace

void Tick()
{
    if (!On0()) return;
    const uint64_t now = Ms();
    if (!g.sumAt) g.sumAt = now;
    if (MduSlot() >= 0) g.hadDuel = 1;
    RetargetTick(now);
    QueueTick0(now);
    if (g.run.src && now >= g.run.end + 400) g.run.src = 0;
    if (g.pr.on && now > g.pr.contact + 600) {
        g.pr.on = 0; ++g.confSame;
        DtLog("dtl: predicted swing on slot %u confirmed as a miss / plain blow (no pair) - it played to its end", g.pr.slot);
    }
    if (MatchSubstate() == 6) SnapTick(PsyncMs());
    if (now - g.sumAt >= static_cast<uint64_t>(kSumMs)) {
        if (g.hadDuel || g.snaps[0] || g.snaps[1] || g.cuts || g.trims)
            TO1_LOG("dtl: 30 s summary - snaps %u (us %u, partner %u), cuts %u, trims %u, queued %u, dropped stale %u, crossfades %u, catch-ups %u, predicted %u / confirmed-same %u / corrected %u, avg start lateness %.0f ms over %u remote clips, trades won %u / lost %u, reach saves %u, dodge windows shortened %u",
                    g.snaps[0] + g.snaps[1], g.snaps[0], g.snaps[1], g.cuts, g.trims, g.queued, g.dropped, g.xfades,
                    g.catchups, g.predicted, g.confSame, g.corrected,
                    g.lateN ? g.lateSum / g.lateN : 0.0, g.lateN, g.tradesWon, g.tradesLost, g.reachSaves, g.winTrims);
        if (g.hadDuel || g.sd[0].p[0] > kSnapM || g.sd[1].p[0] > kSnapM) BodySummary(true);
        else BodySummary(false);
        g.snaps[0] = g.snaps[1] = 0; g.cuts = g.trims = g.queued = g.dropped = g.xfades = g.catchups = g.predicted = g.confSame = g.corrected = 0;
        g.lateN = 0; g.lateSum = 0.0; g.tradesWon = g.tradesLost = g.reachSaves = g.winTrims = 0; g.hadDuel = 0;
        g.sumAt = now;
    }
}

void Reset()
{
    net::anim::handback::Reset();
    const int nlog = g.nlog;
    g = TimelineState{};
    g.nlog = nlog;
    gSnapLatch = 0;
    gTrimHold = 0;
    for (auto& r : gRelMs) r = 0;
}

} // namespace gameplay::melee_duel_tl
