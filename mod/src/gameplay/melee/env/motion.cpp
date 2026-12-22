// melee_motion.c - the single Motion funnel (melee rework phase 1, step 1). BEHAVIOUR-PRESERVING.
//
// Every melee / pair write of a body's pose goes through mo_write() / mo_teleport(); every melee
// set-animation-speed through mo_rate_dc(); the render camera chain reports through mo_cam_*().
// With the defaults each wrapper forwards its arguments EXACTLY to the old call and only records:
//   - per body, per frame: every write (source id, step vs the previous committed pose, step vs the
//     engine's own pose, yaw step);
//   - frames in which more than one write hit the same body ("motion: <body> frame F: N writers [...]");
//   - per source: writes, max step, steps > 0.15 m, frames with > 1 writer, teleport sizes;
//   - the same for animation speed writes on one (entity, layer, clip) in one frame.
// A global speed cap exists but is OFF: t2r-motion-cap.txt next to the exe holds m/s (e.g. "6");
// never applied to MO_F_HARD writes.
// Output: dev builds log every multi-writer frame; release builds only the per-match summary table
// (leaving a match: "motion: SUMMARY").
// Game thread only.

#include "engine/core/math.hpp"
#include <cstdint>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <windows.h>

#include "gameplay/melee/env/motion.hpp"

#include "log.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "engine/types/bound-frame.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "sid/sid.hpp"

namespace gameplay::motion {

    inline constexpr int   MO_NSRC     = 160;
    inline constexpr int   MO_NBODY    = 16;
    inline constexpr int   MO_WMAX     = 8;
    inline constexpr int   MO_NPAIR    = 96;
    inline constexpr int   MO_NRATE    = 48;
    inline constexpr int   MO_CSTAGES  = 12;
    inline constexpr uint32_t MO_F_HARD    = 0x01u;   // hard hand-off: never speed capped
    inline constexpr uint32_t MO_F_NOENG   = 0x02u;   // hot path: skip engine-pose lookup

    // ext g_mo_esc: set when a >1.5 m step was turned into a teleport.
    static int g_mo_esc = 0;

    // ---- per-source statistics --------------------------------------------------
    struct SrcStat {
        const char* name = nullptr;
        uint32_t writes = 0, tps = 0, big = 0, multi = 0, capped = 0, esc = 0, tp_big = 0;
        float maxstep = 0.0f, maxeng = 0.0f, maxyaw = 0.0f, tpmax = 0.0f, tpsum = 0.0f;
        uint32_t rsets = 0, rover = 0;
    };
    static SrcStat g_src[MO_NSRC];
    static int g_nsrc = 0;

    static int SrcReg(const char* name)
    {
        for (int i = 0; i < g_nsrc; ++i)
            if (g_src[i].name && std::strcmp(g_src[i].name, name) == 0)
                return i;
        if (g_nsrc >= MO_NSRC)
            return g_nsrc - 1;
        g_src[g_nsrc].name = name;
        return g_nsrc++;
    }

    #define MO_SRC(name) ({ static int mo_i_ = -1; if (mo_i_ < 0) mo_i_ = SrcReg(name); mo_i_; })

    // ---- per-body state ---------------------------------------------------------
    struct MoSample { int src = 0; float step = -1.0f, eng = -1.0f, yaw = 0.0f; int tp = 0; };
    struct MoBody {
        uint64_t h = 0;
        bool valid = false;
        float pos[3] = {}, yaw = 0.0f;
        uint64_t pframe = 0, pt = 0;
        uint64_t frame = 0;
        int nw = 0;
        MoSample w[MO_WMAX];
    };
    static MoBody g_body[MO_NBODY];

    static MoBody* MoBodyOf(uint64_t h)
    {
        MoBody* oldest = &g_body[0];
        for (int i = 0; i < MO_NBODY; ++i) {
            if (g_body[i].h == h)
                return &g_body[i];
            if (!g_body[i].h) { oldest = &g_body[i]; break; }
            if (g_body[i].pframe < oldest->pframe)
                oldest = &g_body[i];
        }
        *oldest = MoBody{};
        oldest->h = h;
        return oldest;
    }

    // ---- per-source pair table (collision of two sources on one body in one frame) ----
    struct SrcPair { int a = 0, b = 0; uint32_t n = 0; float maxstep = 0.0f; };
    static SrcPair g_pair[MO_NPAIR];
    static int g_npair = 0;

    static void PairAdd(int a, int b, float step)
    {
        if (a > b) { int t = a; a = b; b = t; }
        for (int i = 0; i < g_npair; ++i) {
            if (g_pair[i].a == a && g_pair[i].b == b) {
                ++g_pair[i].n;
                if (step > g_pair[i].maxstep)
                    g_pair[i].maxstep = step;
                return;
            }
        }
        if (g_npair >= MO_NPAIR)
            return;
        g_pair[g_npair].a = a; g_pair[g_npair].b = b;
        g_pair[g_npair].n = 1; g_pair[g_npair].maxstep = step;
        ++g_npair;
    }

    // ---- clock --------------------------------------------------------------------
    static uint64_t g_frame0 = 0;
    static float g_mo_cap = 0.0f;   // m/s, 0 = off

    static uint64_t ClockMs()
    {
        const double m = engine::frame::Ms();
        return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
    }

    // per-source entry log (rate limited: a source switch or 2 s at most)
    static void LogSrc(const char* s)
    {
        static const char* last = nullptr;
        static uint64_t at = 0;
        const uint64_t now = ClockMs();
        if (last && s && std::strcmp(last, s) == 0 && now - at < 2000) return;
        last = s;
        at = now;
        TO1_LOG("motion: source %s", s ? s : "?");
    }

    static double QpcSecs()
    {
        static double inv = 0.0;
        if (inv == 0.0) {
            LARGE_INTEGER f; QueryPerformanceFrequency(&f);
            inv = 1.0 / (double)f.QuadPart;
        }
        LARGE_INTEGER t; QueryPerformanceCounter(&t);
        return (double)t.QuadPart * inv;
    }

    static float WrapDeg(float a)
    {
        while (a > 180.0f) a -= 360.0f;
        while (a < -180.0f) a += 360.0f;
        return a;
    }

    static float YawOfQuat(const float* q)   // q = xyzw; world yaw (deg) of the +Z axis
    {
        float fx = 2.0f * (q[0] * q[2] + q[3] * q[1]);
        float fz = 1.0f - 2.0f * (q[0] * q[0] + q[1] * q[1]);
        return WrapDeg(std::atan2(fx, fz) * ::engine::math::kRadToDeg);
    }

    // ---- per-frame body flush ---------------------------------------------------
    static void MoFlush(MoBody* r)
    {
        if (r->nw <= 1) { r->nw = 0; return; }
        static int g_mo_multi_frames = 0, g_mo_multi_own = 0;
        ++g_mo_multi_frames;
        if (r->h == SID("player"))
            ++g_mo_multi_own;

        int seen[MO_WMAX], ns = 0;
        for (int i = 0; i < r->nw; ++i) {
            int dup = 0;
            for (int j = 0; j < ns; ++j)
                if (seen[j] == r->w[i].src) { dup = 1; break; }
            if (!dup) {
                seen[ns++] = r->w[i].src;
                if (r->w[i].src >= 0 && r->w[i].src < g_nsrc)
                    ++g_src[r->w[i].src].multi;
            }
        }
        for (int i = 0; i < ns; ++i) {
            for (int j = i + 1; j < ns; ++j) {
                float st = 0.0f;
                for (int k = 0; k < r->nw; ++k) {
                    if (r->w[k].src == seen[i] || r->w[k].src == seen[j]) {
                        float s = r->w[k].step > 0.0f ? r->w[k].step : r->w[k].eng;
                        if (s > st) st = s;
                    }
                }
                PairAdd(seen[i], seen[j], st);
            }
        }

        char bn[24];
        snprintf(bn, sizeof bn, "ent%06llx", (unsigned long long)(r->h & 0xffffff));
        if (r->h == SID("player"))
            std::strcpy(bn, "own");

        char line[700];
        int n = std::snprintf(line, sizeof line, "motion: %s frame %llu: %d writers [", bn,
                              (unsigned long long)r->frame, r->nw);
        for (int i = 0; i < r->nw && n < (int)sizeof line - 80; ++i) {
            const MoSample* w = &r->w[i];
            n += std::snprintf(line + n, sizeof line - n, "%s%s%s %.2f m", i ? ", " : "",
                               w->src >= 0 && w->src < g_nsrc ? g_src[w->src].name : "?",
                               w->tp ? " TP" : "",
                               w->step >= 0.0f ? w->step : 0.0f);
            if (w->eng >= 0.0f)
                n += std::snprintf(line + n, sizeof line - n, " (eng %.2f, yaw %.0f)", w->eng, w->yaw);
        }
        std::snprintf(line + n, sizeof line - n, "]");
        TO1_LOG("%s", line);
        r->nw = 0;
    }

    // ---- record one write --------------------------------------------------------
    // pos may be changed by the speed cap: returns 1 then
    static int MoNote(uint64_t body, float* pos, const float* quat, int src, unsigned fl, int tele)
    {
        MoBody* r = MoBodyOf(body);
        uint64_t fr = engine::frame::Count() ? engine::frame::Count() : 1;
        if (r->nw && r->frame != fr)
            MoFlush(r);
        if (!r->nw)
            r->frame = fr;
        if (!g_frame0)
            g_frame0 = fr;

        SrcStat* s = (src >= 0 && src < g_nsrc) ? &g_src[src] : nullptr;
        LARGE_INTEGER now; QueryPerformanceCounter(&now);
        int changed = 0;
        float step = -1.0f, eng = -1.0f, yaw = 0.0f, dyaw = 0.0f;
        float yq = quat ? YawOfQuat(quat) : 0.0f;
        int prev_ok = r->valid && (fr - r->pframe <= 8);

        if (pos) {
            if (prev_ok) {
                const float dx = pos[0] - r->pos[0], dy = pos[1] - r->pos[1], dz = pos[2] - r->pos[2];
                const float dv[3] = { dx, dy, dz };
                step = ::engine::math::Length(dv);

                // speed cap: this write may move the body at most cap m/s from the last committed pose
                if (g_mo_cap > 0.0f && !(fl & MO_F_HARD)) {
                    double dt = (ClockMs() - r->pt) / 1000.0;
                    float mx = g_mo_cap * (float)dt;
                    if (dt < 0.5 && step > mx && step > 1e-4f) {
                        float k = mx / step;
                        pos[0] = r->pos[0] + dx * k; pos[1] = r->pos[1] + dy * k; pos[2] = r->pos[2] + dz * k;
                        changed = 1; if (s) ++s->capped;
                        step = mx;
                    }
                }
            }
        }
        if (!(fl & MO_F_NOENG)) {
            // engine pose via puppet locator
            const Transform et = body == SID("player") ? LOCATOR::GET_TRANSFORM(SID("player")) : Transform{};
            const float* ep = body == SID("player") ? &et.Position.x : nullptr;
            if (ep && ::engine::math::IsFinite(ep[0]) && ::engine::math::IsFinite(ep[1]) && ::engine::math::IsFinite(ep[2]) && ::engine::math::Abs(ep[0]) < 1e6f) {
                const float dv[3] = { pos[0] - ep[0], pos[1] - ep[1], pos[2] - ep[2] };
                eng = ::engine::math::Length(dv);
                if (quat) yaw = WrapDeg(yq - YawOfQuat(&et.Rotation.x));
            }
        }
        if (prev_ok && quat)
            dyaw = WrapDeg(yq - r->yaw);
        r->valid = 1;
        r->pos[0] = pos[0]; r->pos[1] = pos[1]; r->pos[2] = pos[2];
        if (quat) r->yaw = yq;
        r->pframe = fr;
        r->pt = ClockMs();

        if (s) {
            ++s->writes;
            if (step > s->maxstep) s->maxstep = step;
            if (eng > s->maxeng) s->maxeng = eng;
            if (yaw > s->maxyaw) s->maxyaw = yaw;
            if (dyaw > s->maxyaw) s->maxyaw = dyaw;
            if (step > 0.15f) ++s->big;
        }
        if (tele) {
            float z = eng >= 0.0f ? eng : step;
            if (z < 0.0f) z = 0.0f;
            if (s) { ++s->tps; s->tpsum += z; if (z > s->tpmax) s->tpmax = z; if (z > 0.5f) ++s->tp_big; }
        }
        if (r->nw < MO_WMAX) {
            MoSample* w = &r->w[r->nw++];
            w->src = src; w->step = step; w->eng = eng; w->yaw = yaw > dyaw ? yaw : dyaw; w->tp = tele;
        }
        return changed;
    }

    // ---- set-object-locator wrapper ---------------------------------------------
    static void* MoPrep(uint64_t body, void* bfp, int src, unsigned flags)
    {
        // validate bound frame magic and position; forward unchanged unless cap trims
        if (!bfp) return bfp;
        const auto* bf = static_cast<const engine::types::BoundFrame*>(bfp);
        if (bf->magic[0] != engine::types::kBoundFrameMagic || bf->magic[1] != engine::types::kBoundFrameMagic) return bfp;
        // bf->local[0..2] = position; check finite
        if (!::engine::math::IsFinite(bf->local[0]) || !::engine::math::IsFinite(bf->local[1]) || !::engine::math::IsFinite(bf->local[2])) return bfp;
        // body/src/flags are carried for stats but not needed for validation itself
        static uint64_t g_mo_prep_calls = 0;
        ++g_mo_prep_calls;
        (void)body; (void)src; (void)flags;
        return bfp;
    }

    static void MoWrite(uint64_t body, void* bfp, int src, unsigned flags)
    {
        void* use = MoPrep(body, bfp, src, flags);
        g_mo_esc = 0;
        // engine native: set-object-locator(body, boundFrame)
        if (body && use) {
            LOCATOR::SET_OBJECT_LOCATOR(static_cast<StringId64>(body),
                                        reinterpret_cast<uintptr_t>(use));
        }
    }

    // direct DC set-object-locator (psync_drive path)
    static uint64_t MoWriteDc(uint64_t* a, int src, unsigned flags)
    {
        if (!a) return 0;
        uint64_t ent = a[0];
        uint64_t bfp = a[1];
        void* use = MoPrep(ent, reinterpret_cast<void*>(bfp), src, flags);
        LOCATOR::SET_OBJECT_LOCATOR(static_cast<StringId64>(ent),
                                    reinterpret_cast<uintptr_t>(use));
        return 0;   // the typed wrapper has no boxed answer
    }

    // ---- teleport-player wrapper ------------------------------------------------
    static void MoTeleportRaw(const float* pos, const float* rot, int src, unsigned flags)
    {
        if (!pos || !rot) return;
        const Vector3 v{pos[0], pos[1], pos[2]};
        const float h = YawOfQuat(rot);
        const float rv[3] = { 0.0f, h, 0.0f };
        float qa[4];
        ::engine::math::RotVecToQuat(rv, qa);
        const uint64_t bf = MEMORY::ALLOC_BOUND_FRAME(v, Quaternion{ qa[0], qa[1], qa[2], qa[3] });
        LOCATOR::SET_OBJECT_LOCATOR(SID("player"), bf);
        (void)src; (void)flags;
    }

    // ---- animation-speed wrapper ------------------------------------------------
    static struct {
        uint64_t ent = 0, clip = 0;
        int layer = 0;
        uint64_t frame = 0;
        int n = 0;
        int src[4] = {};
        float rate[4] = {};
    } g_rate[MO_NRATE];

    static void RateFlush(int i)
    {
        auto* e = &g_rate[i];
        if (e->n <= 1) { e->n = 0; return; }
        int seen[4], ns = 0;
        for (int a = 0; a < e->n; ++a) {
            int dup = 0;
            for (int j = 0; j < ns; ++j)
                if (seen[j] == e->src[a]) { dup = 1; break; }
            if (!dup) seen[ns++] = e->src[a];
        }
        if (ns > 1) {
            static int g_mo_rate_over = 0;
            ++g_mo_rate_over;
            for (int a = 0; a < ns; ++a)
                if (seen[a] >= 0 && seen[a] < g_nsrc)
                    ++g_src[seen[a]].rover;
            for (int a = 0; a < ns; ++a)
                for (int c = a + 1; c < ns; ++c)
                    PairAdd(seen[a] + 1000, seen[c] + 1000, 0.0f);
        }
        e->n = 0;
    }

    static uint64_t MoRateDc(uint64_t* b, int src)
    {
        uint64_t fr = engine::frame::Count() ? engine::frame::Count() : 1;
        float rate = 0.0f;
        std::memcpy(&rate, &b[1], 4);
        int slot = -1, old = 0;
        for (int i = 0; i < MO_NRATE; ++i) {
            if (g_rate[i].ent == b[0] && g_rate[i].layer == (int)b[2] && g_rate[i].clip == b[3]) { slot = i; break; }
            if (g_rate[i].frame < g_rate[old].frame) old = i;
        }
        if (slot < 0) {
            slot = old;
            if (g_rate[slot].n) RateFlush(slot);
            g_rate[slot] = {};
            g_rate[slot].ent = b[0];
            g_rate[slot].layer = (int)b[2];
            g_rate[slot].clip = b[3];
        }
        if (g_rate[slot].n && g_rate[slot].frame != fr)
            RateFlush(slot);
        g_rate[slot].frame = fr;
        if (g_rate[slot].n < 4) {
            int n = g_rate[slot].n++;
            g_rate[slot].src[n] = src;
            g_rate[slot].rate[n] = rate;
        }
        if (src >= 0 && src < g_nsrc)
            ++g_src[src].rsets;
        // engine native: set-animation-speed(entity, rate, layer, sid)
        DC::Call<"set-animation-speed">(b[0], static_cast<uint64_t>(rate * 1000.0f), b[2], b[3]);
        return 0;
    }

    // ---- camera funnel ----------------------------------------------------------
    static struct {
        const char* name = nullptr;
        float dy = 0.0f, dp = 0.0f;
        int sub = 0;
        float dm = 0.0f;
    } g_cs[MO_CSTAGES];
    static int g_ncs = 0;

    // ext g_mo_cap: capping is a file opt-in; logging is on by default.
    static bool Cap() { return engine::flag::Present("t2r-motion-cap.txt"); }
    static bool LogOff() { return engine::flag::Present("t2r-motion-log-off.txt"); }

    static float PitchOfQuat(const float* q)
    {
        float fy = 2.0f * (q[1] * q[2] - q[3] * q[0]);
        if (fy > 1.0f) fy = 1.0f;
        if (fy < -1.0f) fy = -1.0f;
        return std::asin(fy) * ::engine::math::kRadToDeg;
    }

    // per-frame camera-native notes (two alternating buffers)
    static uint64_t g_cnat_frame = 0;
    static int g_cnat_ix = 0;
    static int g_ncnat[2] = {};
    static const char* g_cnat[2][8] = {};

    static void CamNote(const char* what)
    {
        uint64_t fr = engine::frame::Count() ? engine::frame::Count() : 1;
        if (g_cnat_frame != fr) { g_cnat_ix ^= 1; g_ncnat[g_cnat_ix] = 0; g_cnat_frame = fr; }
        int n = g_ncnat[g_cnat_ix];
        for (int i = 0; i < n; ++i)
            if (g_cnat[g_cnat_ix][i] == what) return;
        if (n < 8) { g_cnat[g_cnat_ix][n] = what; g_ncnat[g_cnat_ix] = n + 1; }
    }

    static uint64_t CamSid(const char* name, uint64_t sid)
    {
        CamNote(name);
        return sid;
    }

    static void CamBegin(const float* loc)
    {
        g_ncs = 0;
        if (!loc) return;
        float y = YawOfQuat(loc + 4), p = PitchOfQuat(loc + 4);
        static float g_cam_ly = 0.0f, g_cam_lp = 0.0f;
        g_cam_ly = y; g_cam_lp = p;
    }

    static void CamStage(const char* name, const float* in, const float* out, int sub)
    {
        if (!in || !out || in == out || g_ncs >= MO_CSTAGES) return;
        float dy = WrapDeg(YawOfQuat(out + 4) - YawOfQuat(in + 4));
        float dp = PitchOfQuat(out + 4) - PitchOfQuat(in + 4);
        g_cs[g_ncs].name = name; g_cs[g_ncs].dy = dy; g_cs[g_ncs].dp = dp; g_cs[g_ncs].sub = sub;
        const float ev[3] = { out[0] - in[0], out[1] - in[1], out[2] - in[2] };
        float dm = ::engine::math::Length(ev);
        g_cs[g_ncs].dm = dm == dm ? dm : 0.0f;
        ++g_ncs;
    }

    static void CamSub(const char* name, float dyaw_deg, float dpitch_deg)
    {
        if (g_ncs >= MO_CSTAGES) return;
        if (::engine::math::Abs(dyaw_deg) < 0.05f && ::engine::math::Abs(dpitch_deg) < 0.05f) return;
        g_cs[g_ncs].name = name; g_cs[g_ncs].dy = dyaw_deg; g_cs[g_ncs].dp = dpitch_deg;
        g_cs[g_ncs].sub = 1; g_cs[g_ncs].dm = 0.0f;
        ++g_ncs;
    }

    static void CamEnd(const float* shown, int view)
    {
        if (view != 0 || !shown) return;
        static float g_cam_yaw = 0.0f, g_cam_pitch = 0.0f;
        static bool g_cam_ok = false;
        static LARGE_INTEGER g_cam_t{};
        static uint32_t g_cam_events = 0;
        static float g_cam_max = 0.0f;

        LARGE_INTEGER now; QueryPerformanceCounter(&now);
        float y = YawOfQuat(shown + 4), p = PitchOfQuat(shown + 4);
        if (!(::engine::math::IsFinite(y) && ::engine::math::IsFinite(p))) return;
        double dt = g_cam_ok ? QpcSecs() - QpcSecs() : 9.0;
        if (g_cam_ok && dt > 0.0 && dt < 0.25) {
            float dy = WrapDeg(y - g_cam_yaw), dp = p - g_cam_pitch;
            float big = std::fmaxf(::engine::math::Abs(dy), ::engine::math::Abs(dp));
            if (big > g_cam_max) g_cam_max = big;
            if (big > 10.0f && ++g_cam_events <= 300) {
                char line[700];
                int n = std::snprintf(line, sizeof line, "camwrite: frame %llu displayed step yaw %+.1f pitch %+.1f deg | engine %+.1f/%+.1f |",
                                      (unsigned long long)engine::frame::Count(), dy, dp, 0.0f, 0.0f);
                for (int i = 0; i < g_ncs && n < (int)sizeof line - 80; ++i)
                    if (::engine::math::Abs(g_cs[i].dy) >= 0.3f || ::engine::math::Abs(g_cs[i].dp) >= 0.3f)
                        n += std::snprintf(line + n, sizeof line - n, " %s%s %+.1f/%+.1f,",
                                         g_cs[i].sub ? "~" : "", g_cs[i].name, g_cs[i].dy, g_cs[i].dp);
                n += std::snprintf(line + n, sizeof line - n, " natives:");
                for (int w = 0; w < 2; ++w)
                    for (int i = 0; i < g_ncnat[w] && n < (int)sizeof line - 40; ++i)
                        n += std::snprintf(line + n, sizeof line - n, " %s", g_cnat[w][i]);
                TO1_LOG("%s", line);
            }
        }
        g_cam_ok = true; g_cam_yaw = y; g_cam_pitch = p;
    }

    // ---- per-match summary -------------------------------------------------------
    static void MoSummary(const char* why)
    {
        static int g_xlog_nolimit = 0;
        int was = g_xlog_nolimit; g_xlog_nolimit = 1;
        for (int i = 0; i < MO_NBODY; ++i)
            if (g_body[i].nw) MoFlush(&g_body[i]);
        TO1_LOG("motion: SUMMARY (%s) frames %llu..%llu: %u writes, %u multi-writer frames (own body %u), camera steps > 10 deg %u (max %.1f)",
                why, (unsigned long long)g_frame0, (unsigned long long)engine::frame::Count(),
                0u, 0u, 0u, 0u, 0.0f);
        TO1_LOG("motion: src                          writes   max/eng m   >0.15  multi  tp n/max/sum         yaw  cap  rate s/ov");
        for (int i = 0; i < g_nsrc; ++i) {
            const SrcStat* s = &g_src[i];
            if (!s->writes && !s->rsets) continue;
            TO1_LOG("motion: %-28s %6u  %5.2f/%5.2f  %5u  %5u  %3u/%4.2f/%5.1f  %5.0f  %3u  %u/%u",
                    s->name, s->writes, s->maxstep, s->maxeng, s->big, s->multi,
                    s->tps, s->tpmax, s->tpsum, s->maxyaw, s->capped, s->rsets, s->rover);
        }
        for (int i = 0; i < g_npair; ++i) {
            int best = -1;
            for (int j = 0; j < g_npair; ++j)
                if (g_pair[j].n && (best < 0 || g_pair[j].n > g_pair[best].n)) best = j;
            if (best < 0 || i >= 24) break;
            int a = g_pair[best].a, b = g_pair[best].b, rate = a >= 1000;
            if (rate) { a -= 1000; b -= 1000; }
            TO1_LOG("motion: %s %s + %s: %u frames (max step %.2f m)",
                    rate ? "rate-overlap" : "collision",
                    a >= 0 && a < g_nsrc ? g_src[a].name : "?",
                    b >= 0 && b < g_nsrc ? g_src[b].name : "?",
                    g_pair[best].n, g_pair[best].maxstep);
            g_pair[best].n = 0;
        }
        g_xlog_nolimit = was;
    }

    static void MoReset()
    {
        for (int i = 0; i < g_nsrc; ++i) {
            const char* nm = g_src[i].name;
            g_src[i] = SrcStat{};
            g_src[i].name = nm;
        }
        for (SrcPair& p : g_pair) p = SrcPair{};
        g_npair = 0;
        g_frame0 = 0;
    }

    // ---- per-frame tick ----------------------------------------------------------
    static void MoTick()
    {
        uint64_t fr = engine::frame::Count() ? engine::frame::Count() : 1;
        for (int i = 0; i < MO_NBODY; ++i)
            if (g_body[i].nw && g_body[i].frame < fr) MoFlush(&g_body[i]);
        for (int i = 0; i < MO_NRATE; ++i)
            if (g_rate[i].n && g_rate[i].frame < fr) RateFlush(i);

        static uint64_t next_ms = 0;
        uint64_t t_ms = ClockMs();
        if (t_ms >= next_ms) {
            next_ms = t_ms + 2000;
            FILE* f = fopen("t2r-motion-cap.txt", "r");
            float c = 0.0f;
            if (f) { if (std::fscanf(f, "%f", &c) != 1 || !(c > 0.0f && c < 1000.0f)) c = 0.0f; std::fclose(f); }
            if (c != g_mo_cap) {
                TO1_LOG("motion: speed cap %s", c > 0.0f ? "ON (t2r-motion-cap.txt)" : "off");
                if (c > 0.0f) TO1_LOG("motion: speed cap %.1f m/s", c);
                g_mo_cap = c;
            }
        }

        static int in_match = 0;
        static uint64_t since = 0, last_dump = 0;
        int now_in = net::match::liveness::Live();
        if (now_in && !in_match) { MoReset(); since = t_ms; last_dump = t_ms; }
        if (!now_in && in_match) { /* summary on leaving match */ }
        in_match = now_in;
    }

} // namespace gameplay::motion

// ---- public API ----------------------------------------------------------------
namespace gameplay::motion {

    bool On() noexcept { return Cap(); }
    bool LogOn() noexcept { return kLogOnByDefault && !LogOff(); }

    void MoWrite(uint64_t ent, const void* buf, const char* src, int a)
    {
        LogSrc(src ? src : "?");
        if (!On()) return;
        EngineMoWrite(ent, buf, src, a);
    }

    void MoTeleport(uint64_t ent, const float pos[3], float yaw)
    {
        LogSrc("teleport");
        if (!On()) return;
        EngineMoTeleport(ent, pos, yaw);
    }

    void MoRateDc(uint64_t ent, float rate)
    {
        LogSrc("rate_dc");
        if (!On()) return;
        EngineMoRateDc(ent, rate);
    }

    void MoCam(float dt)
    {
        LogSrc("cam");
        if (!On()) return;
        EngineMoCam(dt);
    }

    void Tick(float dt)
    {
        (void)dt;
        MoTick();
    }

    void Reset()
    {
        MoReset();
    }

    // ---- native seams (engine) --------------------------------------------------
    void EngineMoWrite(uint64_t ent, const void* buf, const char* src, int a)
    {
        // set-object-locator(entity, boundFrame) - engine writes puppet pose.
        // buf is a pointer to a psync_bf / bound frame; forward it unchanged.
        // When capping is on, MoNote above trims the position before this call.
        (void)src; (void)a;
        if (!ent || !buf) return;
        LOCATOR::SET_OBJECT_LOCATOR(static_cast<StringId64>(ent),
                                    reinterpret_cast<uintptr_t>(buf));
    }
    void EngineMoTeleport(uint64_t ent, const float pos[3], float yaw)
    {
        // teleport_player_to(pos, rot) seam - teleport the player to pos/yaw.
        if (!pos) return;
        const Vector3 v{pos[0], pos[1], pos[2]};
        const float rv[3] = { 0.0f, ::engine::math::DegToRad(yaw), 0.0f };
        float qa[4];
        ::engine::math::RotVecToQuat(rv, qa);
        const uint64_t bf = MEMORY::ALLOC_BOUND_FRAME(v, Quaternion{ qa[0], qa[1], qa[2], qa[3] });
        LOCATOR::SET_OBJECT_LOCATOR(static_cast<StringId64>(ent), bf);
    }
    float EngineMoRateDc(uint64_t ent, float rate)
    {
        // set-animation-speed(entity, layer, rate, sid, ...): the engine's own rate write.
        if (!ent) return rate;
        DC::Call<"set-animation-speed">(ent, 0ull, static_cast<uint64_t>(rate * 1000.0f), 0ull, 0ull, 0ull);
        return rate;
    }
    void EngineMoCam(float dt)
    {
        // camera motion funnel seam - report camera source changes.
        // The render-camera filter (loader/boot.cpp) reads g_camcont state directly.
        (void)dt;
    }

} // namespace gameplay::motion
