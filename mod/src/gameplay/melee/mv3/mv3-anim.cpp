// mv3_anim.c - melee v3 presentation of the bodies: the sim's clip + phase + root motion
// on our body and the puppets, engine melee suppressed.
// Every frame each bubble fighter's body shows the clip of its move at the sim's phase,
// its root on the sim's position / yaw.
// Clip: animate_ on ANIM_LAYER with blend-in (key 28) + start phase (key 58).
// Root: set-object-locator on the body every frame overrides whatever the clip's align
// channel moved it by. Small errors fade with a critically damped spring; a jump >
// MV3A_SNAP_M snaps.
// Puppets: held with psync's channel suspension while out of MV3_S_IDLE; back in IDLE
// the hold ends: clip blended out, winmm's replay restarted, locator glides onto net pos.
// Engine melee off inside a bubble: player-disable-melee + player-disable-roll every frame,
// melee-attack input bit hidden, engine swing / dodge cancelled.
// Opt-out t2r-mv3-animtest.txt next to the exe = "<clip name> [pin]" - our body plays the
// clip frozen at phases 0..0.9, then runs it at speed 1 with a phase jump half way.
// Log prefix "mv3 anim:".
#include "gameplay/melee/mv3/mv3-anim.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "log.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "net/anim/paired.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "sid/sid.hpp"

namespace gameplay::mv3_anim {

    inline constexpr float MV3A_SEEK_F   = 2.0f;   // re-seek when layer off sim by > this (frames)
    inline constexpr float MV3A_SMOOTH_S = 0.08f;  // spring time of position / yaw error
    inline constexpr float MV3A_SNAP_M   = 1.0f;   // larger position error snaps
    inline constexpr float MV3A_VMAX     = 9.0f;   // m/s: per-frame sim motion up to this followed 1:1
    inline constexpr float MV3A_YMAX     = 900.0f; // deg/s, same for yaw
    inline constexpr float MV3A_IN_IDLE  = 0.12f;  // blend-in from locomotion (s)
    inline constexpr float MV3A_IN_MOVE  = 0.08f;  // blend-in from another bubble move
    inline constexpr float MV3A_OUT_OWN  = 0.20f;  // blend-out back to locomotion, our body
    inline constexpr float MV3A_OUT_PUP  = 0.15f;  // blend-out of a puppet onto streamed pose
    inline constexpr uint32_t MV3A_US    = 0xffffffffu;
    inline constexpr float MV3_MOVE_RATE(int) { return 1.0f; } // the move table has no playback rate yet

    inline constexpr int kMaxPeers = 8;

    // Runtime FNV-1a 64 (ext fnv64_rt): hashes runtime strings such as the clip name read from a file.
    static uint64_t Fnv64Rt(const char* s) noexcept
    {
        uint64_t h = 14695981039346656037ull;
        for (; s && *s; ++s) {
            h ^= static_cast<unsigned char>(*s);
            h *= 1099511628211ull;
        }
        return h;
    }

    enum State : int { MV3A_FREE, MV3A_B_NOMATCH, MV3A_B_OWN_BUSY, MV3A_B_MHR,
                       MV3A_B_DOWNED, MV3A_B_DEAD, MV3A_B_PSYNC, MV3A_B_HELD, MV3A_B_NOBODY };
    static const char* const MV3A_BUSY_N[] = {"free", "not in a match", "own body busy",
        "SP hit reaction running", "downed", "dead", "psync / ctxdown / finisher pair",
        "held by psync (corpse / pair)", "no body"};

    // ---- engine calls -----------------------------------------------------------
    static uint64_t Mv3aAnimate(uint64_t ent, uint64_t sid, float phase, float blend)
    {
        if (!ent || !sid) return ~0ULL;
        int n = phase > 0.0005f ? 2 : 1;
        uint64_t aa[4] = { SID("single-frame"), 16, (uint64_t)n, 1 };
        uint64_t arr = DC::Call<"#%alloc-array">(4, aa);
        if (!arr || arr == ~0ULL || IsBadReadPtr((void*)arr, 8)) return ~0ULL;
        uint64_t* tab = *(uint64_t**)arr;
        if (!tab || IsBadReadPtr(tab, 8 * (size_t)n)) return ~0ULL;
        for (int i = 0; i < n; ++i)
            if (!tab[i] || AllocEntryBad((void*)arr, (void*)tab[i], 16)) return ~0ULL;
        uint8_t* e0 = (uint8_t*)tab[0];
        *(int32_t*)e0 = 28; *(uint64_t*)(e0 + 8) = 0; std::memcpy(e0 + 8, &blend, 4);
        if (n == 2) {
            uint8_t* e1 = (uint8_t*)tab[1];
            *(int32_t*)e1 = 58; *(uint64_t*)(e1 + 8) = 0; std::memcpy(e1 + 8, &phase, 4);
        }
        uint64_t a[3] = { ent, sid, arr };
        uint64_t r = DC::Call<"animate_">(3, a);
        return r;
    }
    static uint64_t Mv3aSetF(const char* fn, uint64_t ent, uint64_t sid, float v)
    {
        uint64_t b[4] = { ent, 0, ANIM_LAYER, sid };
        std::memcpy(&b[1], &v, 4);
        if (std::strcmp(fn, "set-animation-phase") == 0)
            return DC::Call<"set-animation-phase">(4, b);
        else if (std::strcmp(fn, "set-animation-speed") == 0)
            return DC::Call<"set-animation-speed">(4, b);
        return ~0ULL;
    }
    static int Mv3aYawQ(float yaw_deg, float* q)   // uc4_yaw's convention: q = (0, sin y/2, 0, cos y/2)
    {
        float h = yaw_deg * 0.00872665f;
        q[0] = 0.0f; q[1] = std::sinf(h); q[2] = 0.0f; q[3] = std::cosf(h);
        return 1;
    }
    static float Mv3aWrap(float a) { while (a > 180.0f) a -= 360.0f; while (a < -180.0f) a += 360.0f; return a; }
    // critically damped spring of x toward 0
    static void Mv3aSpring(float* x, float* v, float st, float dt)
    {
        float om = 2.0f / st, k = om * dt, e = 1.0f / (1.0f + k + 0.48f * k * k + 0.235f * k * k * k);
        float tmp = (*v + om * *x) * dt;
        *v = (*v - om * tmp) * e;
        *x = (*x + tmp) * e;
    }

    // ---- who owns a body ----------------------------------------------------------
    static int Mv3aPsyncHas(uint32_t s) { return net::anim::paired::Get().role && (net::anim::paired::Get().att == (int)s || net::anim::paired::Get().vic == (int)s); }
    // 0 = free for the bubble; else a MV3A_B_* reason
    static int Mv3AnimBodyBusy(uint32_t slot_or_us)
    {
        uint32_t me = net::anim::paired::Get().att; // psync_self()
        if (slot_or_us == MV3A_US || slot_or_us == me) {
            const char* b = MdgBusy(); // match / downed / dying / stun / execution / psync_own / finisher / intro / revive / backpack
            if (b) return !net::match::liveness::Live() ? MV3A_B_NOMATCH : MV3A_B_OWN_BUSY;
            if (MhrRunning()) return MV3A_B_MHR;
            return MV3A_FREE;
        }
        uint32_t s = slot_or_us;
        if (s >= kMaxPeers) return MV3A_B_NOBODY;
        if (!net::match::liveness::Live()) return MV3A_B_NOMATCH;
        if (net::match::downed::IsDown()) return MV3A_B_DOWNED;
        if (PuppetDeadHere(s)) return MV3A_B_DEAD;
        if (Mv3aPsyncHas(s)) return MV3A_B_PSYNC;
        if (PsPupHeld(s) && !(PsPupHeld(s) && PsPupHandle(s) == PsPupEnt(s))) return MV3A_B_HELD;
        uint64_t h = PuppetHandle(s);
        if (!h) return MV3A_B_NOBODY;
        if (PsyncDead(h)) return MV3A_B_DEAD;
        return MV3A_FREE;
    }

    // ---- puppet hold (psync's channel suspension) ---------------------------------
    static int Mv3aHold(int s, uint64_t h)
    {
        if (PsPupHandle(s) && PsPupHandle(s) != h) return 0;
        if (Mv3aPsyncHas((uint32_t)s)) return 0;
        if (PsPupOn(s) && PsPupHandle(s) == h) return 1;
        PsPupCorpse(s) = 0;
        PsPupHandle(s) = h; PsPupRep(s) = PsPupRoot(s) = PsPupGate(s) = PsPupLoc(s) = PsPupDrv(s) = 0; PsPupEarly(s) = 0;
        PsPupCollOff(s) = PsPupHrOff(s) = 0;
        PsPupHbHandle(s) = 0;
        PsPupSince(s) = net::anim::paired::Ms();
        PsPupCache(s);
        PsPupOn(s) = !PsNoSuspend();
        return 1;
    }
    static void Mv3aUnhold(int s, uint64_t h, const char* why)
    {
        if (PsPupHandle(s) != h) return;
        long rep = PsPupRep(s), root = PsPupRoot(s), gate = PsPupGate(s), loc = PsPupLoc(s), drv = PsPupDrv(s);
        PsPupOn(s) = 0;
        if (s < T2R_ENGINE_PEERS) InterlockedOr((volatile LONG*)(PaSlot(s) + 0x77e4), 3); // winmm's replay restarts clean
        if (!PsyncDead(h)) PsPupHbArm(s, h, why); // locator glides onto the net position
        PsPupHandle(s) = 0; PsPupProc(s) = nullptr; PsPupAc(s) = nullptr;
        static int nl; if (LOGCAP(nl, 200)) TO1_LOG("mv3 anim: slot %d puppet hold released (%s): replay bypassed %ld, root %ld, gate %ld, net locator %ld, placed %ld",
            s, why, rep, root, gate, loc, drv);
    }

    // ---- one body ----------------------------------------------------------------
    static void Mv3aRelease(int s, const char* why)
    {
        auto* b = &g_mv3a.b[s];
        if (!b->on) return;
        int psync_took = !b->us && Mv3aPsyncHas((uint32_t)s);
        if (b->sid && b->ent && !psync_took) PsyncStop(b->ent, b->sid, b->us ? MV3A_OUT_OWN : MV3A_OUT_PUP);
        if (b->held && !psync_took) Mv3aUnhold(s, b->ent, why);
        TO1_LOG("mv3 anim: %s %d released (%s) after %.0f ms, %u frames: %u clips, %u re-seeks, %u snaps%s",
            b->us ? "our body, slot" : "puppet slot", s, why,
            net::anim::paired::Ms() - b->t0_ms, b->n_frames, b->n_clip, b->n_seek, b->n_snap,
            psync_took ? " - psync owns it now (its pair plays, its release hands it back)" : "");
        std::memset(b, 0, sizeof *b);
    }
    static void Mv3aHandoff(int s)
    {
        auto* b = &g_mv3a.b[s];
        if (!b->held || !Mv3aPsyncHas((uint32_t)s)) return;
        if (PsPupHandle(s) == b->ent && PsPupOn(s)) { PsPupOn(s) = 0; PsPupTake(s, b->ent, "mv3 bubble hand-off"); }
        b->held = 0;
        Mv3aRelease(s, "psync pair took the body");
    }
    static int Mv3aBegin(int s, uint64_t ent, int us)
    {
        auto* b = &g_mv3a.b[s];
        std::memset(b, 0, sizeof *b);
        b->ent = ent; b->us = us; b->move = -1; b->t0_ms = b->last_ms = net::anim::paired::Ms();
        if (!us && !Mv3aHold(s, ent)) { static int nl; if (LOGCAP(nl, 40)) TO1_LOG("mv3 anim: puppet slot %d - hold refused (psync / corpse owns it)", s); return 0; }
        b->held = !us;
        if (us) { uint64_t none = 0; b->wpn = DC::Call<"get-player-weapon-id">(0, &none); }
        b->on = 1;
        return 1;
    }
    // a new clip on the body (move changed, or the same move restarted / shifted by > MV3A_SEEK_F frames)
    static void Mv3aClip(int s, const mv3_move* m, int16_t mi, uint32_t start_f, float t_s)
    {
        auto* b = &g_mv3a.b[s];
        float dur = PsyncDur(b->us ? SID("player") : b->ent, m->sid), rate = MV3_MOVE_RATE(m);
        if (!(rate > 0.05f)) rate = 1.0f;
        float ph = dur > 0.0f ? t_s * rate / dur : 0.0f; if (ph > 0.98f) ph = 0.98f; if (ph < 0.0f) ph = 0.0f;
        float bl = b->sid ? MV3A_IN_MOVE : MV3A_IN_IDLE;
        uint64_t r = ~0ULL, ent = b->us ? SID("player") : b->ent;
        if (dur > 0.0f) {
            r = Mv3aAnimate(ent, m->sid, ph, bl);
            if (rate != 1.0f) Mv3aSetF("set-animation-speed", ent, m->sid, rate);
        }
        if (b->sid && b->sid != m->sid) PsyncStop(ent, b->sid, bl);
        b->sid = dur > 0.0f ? m->sid : 0; b->move = mi; b->start_f = start_f; b->dur = dur; b->rate = rate; b->skip = 2; b->frozen = 0; b->layer_lost = 0; ++b->n_clip;
        static int nl;
        if (dur <= 0.0f) { if (LOGCAP(nl, 120)) TO1_LOG("mv3 anim: %s %d move %d %s - clip NOT LOADED here (get-animation-duration 0): the body is placed, no clip",
            b->us ? "our body, slot" : "puppet slot", s, mi, m->name ? m->name : "?"); return; }
        if (LOGCAP(nl, 400)) TO1_LOG("mv3 anim: %s %d clip %s (move %d, start f%u) at phase %.3f (t %.0f ms, clip %.2f s, table %.2f s, rate %.2f, blend %.2f) -> %llx",
            b->us ? "our body, slot" : "puppet slot", s, m->name ? m->name : "?", mi, start_f, ph, t_s * 1000.0f, dur, m->dur_f / 60.0f, rate, bl, (unsigned long long)r);
    }
    // phase follow: the engine plays the clip; only a drift > MV3A_SEEK_F frames is written back
    static void Mv3aPhase(int s, const mv3_move* m, float t_s, float dt)
    {
        auto* b = &g_mv3a.b[s];
        if (!b->sid || b->dur <= 0.0f) return;
        uint64_t ent = b->us ? SID("player") : b->ent;
        float want = t_s * b->rate / b->dur;
        if (want >= 0.985f) {
            if (!b->frozen) { Mv3aSetF("set-animation-phase", ent, b->sid, 0.985f); Mv3aSetF("set-animation-speed", ent, b->sid, 0.0f); b->frozen = 1; }
            return;
        }
        if (b->skip > 0) { --b->skip; return; }
        float ph = PsyncPhase(ent, b->sid);
        if (ph < 0.0f) {
            uint64_t r = Mv3aAnimate(ent, b->sid, want, 0.05f);
            if (b->rate != 1.0f) Mv3aSetF("set-animation-speed", ent, b->sid, b->rate);
            b->skip = 2; ++b->layer_lost;
            static int nl; if (LOGCAP(nl, 60)) TO1_LOG("mv3 anim: %s %d clip %s layer lost at phase %.3f - re-applied (-> %llx, %d times)",
                b->us ? "our body, slot" : "puppet slot", s, m->name ? m->name : "?", want, (unsigned long long)r, b->layer_lost);
            return;
        }
        float exp_read = (t_s - dt) * b->rate / b->dur;
        float drift_f = (ph - exp_read) * b->dur / b->rate * 60.0f;
        if (std::fabs(drift_f) <= MV3A_SEEK_F) return;
        uint64_t r = Mv3aSetF("set-animation-phase", ent, b->sid, want);
        b->skip = 2; ++b->n_seek;
        static int nl; if (LOGCAP(nl, 200)) TO1_LOG("mv3 anim: %s %d re-seek %s: layer %.3f vs sim %.3f (%+.1f frames) -> phase %.3f (-> %llx, %u re-seeks)",
            b->us ? "our body, slot" : "puppet slot", s, m->name ? m->name : "?", ph, exp_read, drift_f, want, (unsigned long long)r, b->n_seek);
    }
    // root on the sim: followed 1:1 up to MV3A_VMAX, anything beyond is an error that the spring removes; > MV3A_SNAP_M snaps
    static void Mv3aPlace(int s, const mv3_fighter* f, float dt)
    {
        auto* b = &g_mv3a.b[s];
        float tx = (float)f->px * 0.001f, tz = (float)f->pz * 0.001f, ty = (float)f->py * 0.001f, tyaw = Mv3aWrap((float)f->yaw * 0.01f);
        float lb[16]; const float* l = b->us ? Uc4MyLoc(lb) : PsyncLoc(b->ent, lb);
        if (!l || !PsLocOk(l)) return;
        if (b->us) ty = l[1]; // our body keeps the engine's ground height
        else if (!(std::fabs(ty - l[1]) < 3.0f)) ty = l[1];
        if (!b->tgt_ok) {
            b->off[0] = l[0] - tx; b->off[1] = l[2] - tz; b->offy = Mv3aWrap(Uc4Yaw(l) - tyaw);
            b->ov[0] = b->ov[1] = b->ovy = 0.0f;
            if (b->us) b->y_own = l[1];
            else if (!(std::fabs(ty - b->tgt[2]) < 3.0f)) ty = b->tgt[2];
            b->tgt_ok = 1;
        } else {
            float dx = tx - b->tgt[0], dz = tz - b->tgt[1], d = std::sqrt(dx * dx + dz * dz), mx = MV3A_VMAX * dt;
            if (mx < 0.03f) mx = 0.03f;
            if (d > mx) { float k = (d - mx) / d; b->off[0] -= dx * k; b->off[1] -= dz * k; }
            float dy = Mv3aWrap(tyaw - b->tyaw), my = MV3A_YMAX * dt;
            if (my < 6.0f) my = 6.0f;
            if (dy > my) b->offy -= dy - my; else if (dy < -my) b->offy -= dy + my;
            b->offy = Mv3aWrap(b->offy);
            if (!b->us && !(std::fabs(ty - b->tgt[2]) < 3.0f)) ty = b->tgt[2];
        }
        float e = std::sqrt(b->off[0] * b->off[0] + b->off[1] * b->off[1]);
        if (e > MV3A_SNAP_M) {
            ++b->n_snap;
            static int nl; if (LOGCAP(nl, 100)) TO1_LOG("mv3 anim: %s %d snap - %.2f m off the sim (%.2f %.2f -> %.2f %.2f), %u snaps",
                b->us ? "our body, slot" : "puppet slot", s, e, tx + b->off[0], tz + b->off[1], tx, tz, b->n_snap);
            b->off[0] = b->off[1] = b->ov[0] = b->ov[1] = 0.0f;
        } else {
            Mv3aSpring(&b->off[0], &b->ov[0], MV3A_SMOOTH_S, dt);
            Mv3aSpring(&b->off[1], &b->ov[1], MV3A_SMOOTH_S, dt);
        }
        if (std::fabs(b->offy) > 90.0f) { b->offy = 0.0f; b->ovy = 0.0f; } else Mv3aSpring(&b->offy, &b->ovy, MV3A_SMOOTH_S, dt);
        b->tgt[0] = tx; b->tgt[1] = tz; b->tgt[2] = ty; b->tyaw = tyaw;
        float l8[8] = { tx + b->off[0], ty, tz + b->off[1], 1.0f, 0, 0, 0, 1 };
        float q[4]; Mv3aYawQ(tyaw + b->offy, q); std::memcpy(l8 + 4, q, 16);
        if (!PsLocOk(l8)) return;
        PsyncBfFromLoc(&g_mv3a_bf[s], l8);
        MoWrite(b->us ? SID("player") : b->ent, &g_mv3a_bf[s], MO_SRC("mv3.place"), 0);
        if (b->held) PsPupDrv(s)++;
    }

    // ---- engine melee suppression (leases, refreshed every frame) ---------------
    static void Mv3AnimSuppressEngine(int on)
    {
        if (on && !g_mv3a.sup) {
            g_mv3a.sup = 1; g_mv3a.sup_n = 0;
            uint64_t me = SID("player"), r = 0;
            int run = g_ms_atk || MdgIsDodgeMove(g_ms_curmove);
            if (run) { r = DC::Call<"cancel-melee-action">(1, &me); g_mv3a.sup_cancel_ms = GetTickCount64(); }
            TO1_LOG("mv3 anim: engine melee OFF (bubble) - %s", run ? "an engine swing / dodge was running: cancelled" : "no engine swing running");
            if (run) TO1_LOG("mv3 anim: cancel-melee-action on move %llx -> %llx", (unsigned long long)g_ms_curmove, (unsigned long long)r);
        } else if (!on && g_mv3a.sup) {
            g_mv3a.sup = 0;
            if (g_mv3a.sup_blk) PadInjectBlock("melee-attack", 0);
            g_mv3a.sup_blk = 0;
            TO1_LOG("mv3 anim: engine melee back ON (bubble over) after %u frames", g_mv3a.sup_n);
        }
    }
    static void Mv3aSuppressTick()
    {
        if (!g_mv3a.sup) return;
        uint64_t now = GetTickCount64(), none = 0;
        ++g_mv3a.sup_n;
        DC::Call<"player-disable-melee">(0, &none);
        DC::Call<"player-disable-roll">(0, &none);
        // hide the melee bit from the engine's C++ combo reader
        g_mv3a.sup_blk = PadInjectBlock("melee-attack", now + 120) || g_mv3a.sup_blk;
        if ((g_ms_atk || MdgIsDodgeMove(g_ms_curmove)) && now - g_mv3a.sup_cancel_ms > 250) {
            uint64_t me = SID("player"), r = DC::Call<"cancel-melee-action">(1, &me);
            g_mv3a.sup_cancel_ms = now;
            static int nl; if (LOGCAP(nl, 60)) TO1_LOG("mv3 anim: engine %s started inside the bubble (move %llx, atk %d) - cancelled (-> %llx)",
                g_ms_atk ? "swing" : "dodge", (unsigned long long)g_ms_curmove, g_ms_atk, (unsigned long long)r);
        }
    }

    // ---- per frame ----------------------------------------------------------------
    static void Mv3aRelease(uint32_t slot)
    {
        if (slot == MV3A_US) slot = net::anim::paired::Get().att;
        if (slot < T2R_MAX_PEERS) Mv3aRelease((int)slot, "released by the glue");
    }
    static void Mv3aApply(const mv3_world* w, int local_idx, uint32_t world_frame_frac_ms)
    {
        double now = net::anim::paired::Ms();
        float dt = g_mv3a.last_apply_ms > 0.0 ? (float)((now - g_mv3a.last_apply_ms) / 1000.0) : 1.0f / 60.0f;
        if (!(dt > 0.0f)) dt = 1.0f / 60.0f;
        if (dt > 0.1f) dt = 0.1f;
        g_mv3a.last_apply_ms = now;
        Mv3aSuppressTick();
        uint8_t seen[kMaxPeers] = { 0 };
        uint32_t me = net::anim::paired::Get().att;
        float frac_f = (float)world_frame_frac_ms * 0.06f; if (frac_f > 1.0f) frac_f = 1.0f;
        for (int i = 0; w && i < w->n && i < MV3_MAX_F; ++i) {
            const mv3_fighter* f = &w->f[i];
            if (f->slot == 0xff || f->slot >= kMaxPeers) continue;
            int s = f->slot, us = i == local_idx;
            if (us && (uint32_t)s != me) { static int nl; if (LOGCAP(nl, 5)) TO1_LOG("mv3 anim: local fighter %d has slot %d but we are slot %u - taken as ours", i, s, me); }
            seen[s] = 1;
            auto* b = &g_mv3a.b[s];
            if (b->on && b->held && Mv3aPsyncHas((uint32_t)s)) { Mv3aHandoff(s); continue; }
            int busy = Mv3AnimBodyBusy(us ? MV3A_US : (uint32_t)s);
            if (busy) {
                if (b->on) { char why[64]; std::snprintf(why, sizeof why, "busy: %s", MV3A_BUSY_N[busy]); Mv3aRelease(s, why); }
                continue;
            }
            int16_t mi = f->state == MV3_S_REACT && f->react >= 0 ? f->react : f->move;
            int active = f->state != MV3_S_IDLE && f->state != MV3_S_OUT && mi >= 0 && mi < MV3_MOVES_N;
            if (!active) { if (b->on) Mv3aRelease(s, f->state == MV3_S_IDLE ? "idle" : f->state == MV3_S_OUT ? "out of the bubble" : "no move"); continue; }
            uint64_t ent = us ? SID("player") : PuppetHandle((uint32_t)s);
            if (!ent) { if (b->on) Mv3aRelease(s, "no body"); continue; }
            if (b->on && b->ent != ent) Mv3aRelease(s, "body replaced (respawn)");
            if (b->on && b->held && (PsPupHandle(s) != ent || !PsPupOn(s))) {
                static int nl; if (LOGCAP(nl, 40)) TO1_LOG("mv3 anim: puppet slot %d hold lost (a psync pair of other bodies released it) - taken again", s);
                if (!Mv3aHold(s, ent)) { Mv3aRelease(s, "hold lost"); continue; }
            }
            if (!b->on && !Mv3aBegin(s, ent, us)) continue;
            if (b->held && net::anim::paired::Get().role) { uint64_t a = ent; DC::Call<"npc-enable-character-collider">(1, &a); } // psync_tick turns colliders off
            const mv3_move* m = &MV3_MOVES[mi];
            uint32_t start_f = w->frame - f->mf;
            float t_s = ((float)f->mf + frac_f) / 60.0f;
            int32_t sh = (int32_t)(start_f - b->start_f);
            if (b->move != mi || (sh > (int32_t)MV3A_SEEK_F || sh < -(int32_t)MV3A_SEEK_F))
                Mv3aClip(s, m, mi, start_f, t_s);
            else { b->start_f = start_f; Mv3aPhase(s, m, t_s, dt); }
            Mv3aPlace(s, f, dt);
            if (us && !(b->n_frames % 30)) {
                uint64_t none = 0, wp = DC::Call<"get-player-weapon-id">(0, &none);
                if (wp != b->wpn) { static int nl; if (LOGCAP(nl, 30)) TO1_LOG("mv3 anim: our held weapon changed mid move %s: %llx -> %llx (a clip action holstered / swapped it)",
                    m->name ? m->name : "?", (unsigned long long)b->wpn, (unsigned long long)wp); b->wpn = wp; }
            }
            ++b->n_frames; b->last_ms = now;
        }
        for (int s = 0; s < kMaxPeers; ++s) if (g_mv3a.b[s].on && !seen[s]) Mv3aRelease(s, "left the bubble");
    }
    static void Mv3aReleaseAll(const char* why)
    {
        for (int s = 0; s < kMaxPeers; ++s) if (g_mv3a.b[s].on) Mv3aRelease(s, why);
        Mv3AnimSuppressEngine(0);
        g_mv3a.last_apply_ms = 0.0;
    }
    static int Mv3AnimActive() { for (int s = 0; s < kMaxPeers; ++s) if (g_mv3a.b[s].on) return 1; return 0; }

    // ---- live test hook: t2r-mv3-animtest.txt = "<clip name> [pin]" ------------------
    static struct {
        bool on = false; int step = -1, pin = 0; char name[96] = {};
        uint64_t sid = 0, poll_ms = 0; double t0 = 0, step_ms = 0, play_ms = 0;
        float dur = 0.0f, from[8] = {}; int jumped = 0; uint32_t logs = 0;
    } g_mv3t;
    static void Mv3aTestStop(const char* why)
    {
        if (!g_mv3t.on) return;
        Mv3aSetF("set-animation-speed", SID("player"), g_mv3t.sid, 1.0f);
        PsyncStop(SID("player"), g_mv3t.sid, MV3A_OUT_OWN);
        TO1_LOG("mv3 animtest: %s stopped (%s)", g_mv3t.name, why);
        g_mv3t.on = false;
    }
    static float Mv3aTestMoved()
    {
        float lb[16]; const float* l = Uc4MyLoc(lb);
        if (!l) return -1.0f;
        float dx = l[0] - g_mv3t.from[0], dz = l[2] - g_mv3t.from[2];
        return std::sqrt(dx * dx + dz * dz);
    }
    static void Mv3AnimTestTick()
    {
        uint64_t now = GetTickCount64();
        if (now - g_mv3t.poll_ms >= 2000) {
            g_mv3t.poll_ms = now;
            char ln[128] = {}; FILE* fp = fopen("t2r-mv3-animtest.txt", "r");
            if (fp) { if (!std::fgets(ln, sizeof ln, fp)) ln[0] = 0; std::fclose(fp); }
            char nm[96] = {}, opt[16] = {};
            if (ln[0]) std::sscanf(ln, "%95s %15s", nm, opt);
            if (!nm[0]) { Mv3aTestStop("file gone"); g_mv3t.name[0] = 0; return; }
            if (std::strcmp(nm, g_mv3t.name)) { Mv3aTestStop("new clip"); std::snprintf(g_mv3t.name, sizeof g_mv3t.name, "%s", nm); g_mv3t.step = -1; g_mv3t.step_ms = 0; }
            g_mv3t.pin = !std::strcmp(opt, "pin");
        }
        if (!g_mv3t.name[0]) return;
        if (Mv3AnimActive() || MdgBusy()) { if (g_mv3t.on) Mv3aTestStop("bubble / busy"); return; }
        double t = net::anim::paired::Ms();
        if (!g_mv3t.on) {
            if (t < g_mv3t.step_ms) return;
            g_mv3t.sid = Fnv64Rt(g_mv3t.name); g_mv3t.dur = PsyncDur(SID("player"), g_mv3t.sid);
            if (g_mv3t.dur <= 0.0f) { TO1_LOG("mv3 animtest: %s (%016llx) not loaded here (get-animation-duration 0) - retry in 5 s", g_mv3t.name, (unsigned long long)g_mv3t.sid); g_mv3t.step_ms = t + 5000.0; return; }
            float lb2[16]; const float* l = Uc4MyLoc(lb2); if (!l) return;
            std::memcpy(g_mv3t.from, l, 32);
            g_mv3t.on = true; g_mv3t.step = 0; g_mv3t.t0 = t; g_mv3t.step_ms = 0; g_mv3t.jumped = false;
            TO1_LOG("mv3 animtest: %s (%.2f s) - phase sweep 0 .. 0.9 frozen 0.5 s each, then a speed-1 run with a +0.2 jump half way%s",
                g_mv3t.name, g_mv3t.dur, g_mv3t.pin ? ", body PINNED at the start spot" : ", body free (shows the engine's root motion)");
        }
        if (g_mv3t.pin) { static __attribute__((aligned(16))) psync_bf bf; PsyncBfFromLoc(&bf, g_mv3t.from); MoWrite(SID("player"), &bf, MO_SRC("mv3.pin"), 0); }
        if (g_mv3t.step < 10) {
            if (t < g_mv3t.step_ms) return;
            if (g_mv3t.step > 0) TO1_LOG("mv3 animtest: %s phase %.1f -> layer reads %.3f, body moved %.2f m", g_mv3t.name, (g_mv3t.step - 1) * 0.1, PsyncPhase(SID("player"), g_mv3t.sid), Mv3aTestMoved());
            float ph = g_mv3t.step * 0.1f;
            uint64_t r = g_mv3t.step == 0 ? Mv3aAnimate(SID("player"), g_mv3t.sid, ph, MV3A_IN_IDLE) : Mv3aSetF("set-animation-phase", SID("player"), g_mv3t.sid, ph);
            Mv3aSetF("set-animation-speed", SID("player"), g_mv3t.sid, 0.0f);
            if (g_mv3t.step == 0) TO1_LOG("mv3 animtest: animate_ -> %llx", (unsigned long long)r);
            ++g_mv3t.step; g_mv3t.step_ms = t + 500.0;
            if (g_mv3t.step == 10) {
                TO1_LOG("mv3 animtest: %s phase 0.9 -> layer reads %.3f, body moved %.2f m - now running at speed 1 from phase 0",
                    g_mv3t.name, PsyncPhase(SID("player"), g_mv3t.sid), Mv3aTestMoved());
                Mv3aSetF("set-animation-phase", SID("player"), g_mv3t.sid, 0.0f);
                Mv3aSetF("set-animation-speed", SID("player"), g_mv3t.sid, 1.0f);
                g_mv3t.play_ms = t; g_mv3t.logs = 0;
            }
            return;
        }
        float el = (float)((t - g_mv3t.play_ms) / 1000.0), want = el / g_mv3t.dur + (g_mv3t.jumped ? 0.2f : 0.0f);
        if (!g_mv3t.jumped && el >= g_mv3t.dur * 0.3f) {
            uint64_t r = Mv3aSetF("set-animation-phase", SID("player"), g_mv3t.sid, el / g_mv3t.dur + 0.2f);
            g_mv3t.jumped = true;
            TO1_LOG("mv3 animtest: %s phase jump +0.2 at %.0f ms on a PLAYING instance (-> %llx) - the next lines must read ~0.2 ahead of the clock",
                g_mv3t.name, el * 1000.0f, (unsigned long long)r);
        }
        if ((uint32_t)(el * 4.0f) >= g_mv3t.logs) {
            ++g_mv3t.logs;
            float ph = PsyncPhase(SID("player"), g_mv3t.sid);
            TO1_LOG("mv3 animtest: %s run t %.0f ms: layer %.3f, clock %.3f (drift %+.1f frames), body moved %.2f m",
                g_mv3t.name, el * 1000.0f, ph, want, (ph - want) * g_mv3t.dur * 60.0f, Mv3aTestMoved());
        }
        if (want >= 0.97f) { Mv3aTestStop("run done"); g_mv3t.step_ms = t + 2000.0; }
    }

} // namespace gameplay::mv3_anim

// ---- public API ----------------------------------------------------------------
namespace gameplay::mv3_anim {

    bool On() { return !engine::flag::Present("t2r-mv3-animtest.txt"); }

    void ApplySim(uint64_t ent, uint64_t clipSid, float phase, const float root[3])
    {
        if (!On() || !ent) return;
        int slot = -1;
        for (int i = 0; i < kMaxPeers; ++i) {
            if (!g_sims[i].active) { slot = i; break; }
            if (g_sims[i].ent == ent) { slot = i; break; }
        }
        if (slot < 0) return;
        auto& s = g_sims[slot];
        s.active = true; s.ent = ent; s.clipSid = clipSid; s.phase = phase;
        s.root[0] = root[0]; s.root[1] = root[1]; s.root[2] = root[2];
        s.untilMs = ClockMs() + 2000;
        Mv3aAnimate(ent, clipSid, phase, 0.10f);
        SetRootMotion(ent, root);
        TO1_LOG("mv3a: ent=%llu clip=%llu phase=%.2f",
            (unsigned long long)ent, (unsigned long long)clipSid, phase);
    }

    void SuppressEngineMelee(uint64_t ent, bool on)
    {
        if (!On() || !ent) return;
        EngineMeleeSuppress(ent, on);
    }

    void Tick()
    {
        if (!On()) return;
        uint64_t now = ClockMs();
        for (int i = 0; i < kMaxPeers; ++i) {
            auto& s = g_sims[i];
            if (!s.active) continue;
            if (now >= s.untilMs) { s.active = false; EngineMeleeSuppress(s.ent, false); }
        }
    }

    void Reset()
    {
        for (int i = 0; i < kMaxPeers; ++i) g_sims[i] = Sim{};
    }

    bool SimActive(uint64_t ent) noexcept
    {
        for (int i = 0; i < kMaxPeers; ++i)
            if (g_sims[i].active && g_sims[i].ent == ent) return true;
        return false;
    }

    // ---- native seams (engine / anim) ------------------------------------------
    uint64_t GetClipSid(const char* name) noexcept
    {
        if (!name) return 0;
        return SID(name);
    }
    void AnimateEx(uint64_t ent, uint64_t clipSid, float phase, float blend) noexcept
    {
        if (!ent || !clipSid) return;
        Mv3aAnimate(ent, clipSid, phase, blend);
    }
    void SetRootMotion(uint64_t ent, const float root[3]) noexcept
    {
        if (!ent) return;
        const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ent));
        if (!std::isfinite(t.Position.x) || !std::isfinite(t.Position.y) || !std::isfinite(t.Position.z)) return;
        Vector3 newPos = t.Position;
        newPos.x += root[0]; newPos.y += root[1]; newPos.z += root[2];
        LOCATOR::SET_OBJECT_LOCATOR(static_cast<StringId64>(ent), MEMORY::ALLOC_BOUND_FRAME(newPos, t.Rotation));
    }
    void EngineMeleeSuppress(uint64_t ent, bool on) noexcept
    {
        if (!ent) return;
        DC::Call<"suppress-melee-anim">(ent, on ? 1ull : 0ull, 0ull, 0ull, 0ull, 0ull);
    }

} // namespace gameplay::mv3_anim
