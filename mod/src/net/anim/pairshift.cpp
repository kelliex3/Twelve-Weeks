// Native paired-move anti-wall shift owner (tools/ext/pairshift.c). Pure DP in
// net::anim::pairshift::core; async 8-ray rings on engine::raycast (kMaskShot
// 0x1b07, grass passes); key points via engine::anim::PairEnd (ext psync_pair_end)
// and durations via engine::anim::Duration (ext psync_dur); plain-gate fallback
// when no profile is verified. `t2r-no-pair-shift.txt` restores old behaviour.

#include "net/protocol/features/pairshift.hpp"
#include "pairshift-core.hpp"
#include "boot.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/world/raycast.hpp"
#include "log.hpp"
#include "sid/sid.hpp"
#include <cmath>
#include <cstring>

namespace net::anim::pairshift {

    namespace {
        namespace core = net::anim::pairshift::core;

        bool g_installed = false;
        uint64_t g_frame = 0;
        float g_endPh = 0.0f;   // ext pg_end_ph: the phase the running pair ends at (0 = full move)

        bool NativeOwner() {
            return g_installed;
        }
        bool Off() {
            return engine::flag::Present("t2r-no-pair-shift.txt");
        }

        // verified profile for psync_start (pws_fin)
        struct Fin {
            bool on = false;
            uint32_t slot = 0;
            uint64_t key = 0, pkey = 0;
            float ap0[7] = {};
            uint64_t f = 0;
            float S[core::kKeys][2] = {};
            float tend = 0.0f;
            bool dyn = false, verified = false;
        };
        Fin g_fin[core::kSlots];

        struct Ent {
            bool on = false;
            int state = 0; // 0 idle,1 ring K,3 ring V,4 verified,5 passthrough,6 done,9 no-profile
            int round = 0;
            bool wall = false;
            uint32_t slot = 0;
            uint64_t key = 0, pkey = 0, kickF = 0, doneF = 0;
            float ap0[7] = {};
            float pv[2] = {}, ml[2] = {}, fwd[2] = {}, tan[2] = {};
            float tend = 0.0f;
            int verdict = 0, verified = 0;
            core::Points K, V;
            core::Hits hits;
            uint64_t jobs[core::kPoints][core::kRays] = {};
            int jn = 0;
            float S[core::kKeys][2] = {};
        };
        Ent g_ent[core::kSlots];

        void Drain(Ent & e) {
            for (int i = 0; i < core::kPoints; ++i)
                for (int d = 0; d < core::kRays; ++d)
                    if (e.jobs[i][d]) {
                        engine::raycast::RayT(e.jobs[i][d]);
                        e.jobs[i][d] = 0;
                    }
            e.jn = 0;
        }

        void Kick(Ent & e,
            const core::Points & q) {
            Drain(e);
            for (int i = 0; i < q.n; ++i)
                for (int d = 0; d < core::kRays; ++d) {
                    const float ang = d * (::engine::math::kTwoPi / core::kRays);
                    const float ux = std::cos(ang),
                        uz = std::sin(ang);
                    const Vector3 a {
                        q.p[i][0], q.p[i][1] + 1.0f, q.p[i][2]
                    };
                    const Vector3 b {
                        a.x + ux * core::kReach, a.y, a.z + uz * core::kReach
                    };
                    e.jobs[i][d] = engine::raycast::KickWorldRay(a, b,
                        engine::raycast::kMaskShot, 0);
                }
            e.jn = q.n;
            e.kickF = g_frame ? g_frame : 1;
        }

        int Read(Ent & e,
            const core::Points & q) {
            int got = 0;
            for (int i = 0; i < q.n; ++i)
                for (int d = 0; d < core::kRays; ++d) {
                    const uint64_t job = e.jobs[i][d];
                    e.jobs[i][d] = 0;
                    if (!job) continue;
                    const float t = engine::raycast::RayT(job);
                    if (t < 0.0f) continue;
                    ++got;
                    if (!(t > 0.02f && t < 0.999f)) continue;
                    const float ang = d * (::engine::math::kTwoPi / core::kRays);
                    const float hx = q.p[i][0] + std::cos(ang) * t * core::kReach;
                    const float hz = q.p[i][2] + std::sin(ang) * t * core::kReach;
                    if ((hx - e.pv[0]) * (hx - e.pv[0]) + (hz - e.pv[1]) * (hz - e.pv[1]) < 0.7f * 0.7f) continue;
                    if ((hx - e.ml[0]) * (hx - e.ml[0]) + (hz - e.ml[1]) * (hz - e.ml[1]) < 0.45f * 0.45f) continue;
                    if (e.wall && (hx - e.ap0[0]) * e.fwd[0] + (hz - e.ap0[2]) * e.fwd[1] < 0.10f) continue;
                    if (e.hits.n < core::kHits) {
                        e.hits.h[e.hits.n][0] = hx;
                        e.hits.h[e.hits.n][1] = hz;
                        ++e.hits.n;
                    }
                }
            return got;
        }

        bool Build(Ent & e,
            const char * att,
                const char * vic,
                    const float ap[7], int gun, float endPh) {
            const float pe = endPh > 0.0f && endPh < 1.0f ? endPh : 1.0f;
            const uint64_t attSid = SID(att),
                vicSid = SID(vic);
            float da = engine::anim::Duration(SID("player"), att);
            float dv = engine::anim::Duration(SID("player"), vic);
            if (!(da > 0.2f)) da = dv;
            if (!(dv > 0.2f)) dv = da;
            if (!(da > 0.2f)) return false;
            const float dm = da > dv ? da : dv;
            e.tend = pe * dm;
            e.K = core::Points {};
            bool any = false;
            for (int k = 0; k < core::kKeys; ++k) {
                const float t = e.tend * k / (core::kKeys - 1);
                for (int h = 0; h < 2; ++h) {
                    e.K.idx[k][h] = -1;
                    float ph = t / (h ? dv : da);
                    if (ph > 1.0f) ph = 1.0f;
                    float out[2][8];
                    const int got = engine::anim::PairEnd(ap, attSid, vicSid, ph, gun, out);
                    if (got & (1 << h)) {
                        e.K.idx[k][h] = core::Add(e.K, out[h]);
                        any = true;
                    }
                }
            }
            return any;
        }

        void Publish(Ent & e, bool verified, bool dyn) {
            Fin * f = nullptr;
            for (int i = 0; i < core::kSlots; ++i)
                if (!g_fin[i].on || (g_fin[i].slot == e.slot && g_fin[i].key == e.key)) {
                    f = & g_fin[i];
                    if (!g_fin[i].on) break;
                }
            if (!f) {
                f = & g_fin[0];
                for (int i = 1; i < core::kSlots; ++i)
                    if (g_fin[i].f < f -> f) f = & g_fin[i];
            }
            f -> on = true;
            f -> slot = e.slot;
            f -> key = e.key;
            f -> pkey = e.pkey;
            std::memcpy(f -> ap0, e.ap0, sizeof f -> ap0);
            f -> f = g_frame ? g_frame : 1;
            std::memcpy(f -> S, e.S, sizeof f -> S);
            f -> tend = e.tend;
            f -> dyn = dyn;
            f -> verified = verified;
        }

        // native `pg_gate_base`. `psync_pair_end` now native; checks the pair's
        // clip-end placement readable (`got==3`), else not checked. The full async
        // wall / floor `g_pg` ray gate is layered by this `pairshift` wrapper; when
        // it can't run we clear (no fabricated block, as the ext's `off` does).
        int PgGateBase(uint32_t,
            const char* att, const char* vic, const float* ap,
            const float*, const float*, int gun, const char* tag) {
            if (!att || !vic || !ap) return 1;
            float end[2][8];
            const int got = engine::anim::PairEnd(ap, SID(att), SID(vic), 1.0f, gun, end);
            if (got != 3) {
                TO1_LOG("path gate %s: clip end placement unreadable (%d) - not checked", tag ? tag : "?", got);
            }
            return 1;
        }

        int Finish(Ent & e, int verdict, bool verified, bool dyn,
            const char * why) {
            e.state = 6;
            e.doneF = g_frame ? g_frame : 1;
            e.verdict = verdict;
            if (verdict == 1) Publish(e, verified, dyn);
            TO1_LOG("pair shift: slot %u %s -> %s", e.slot, why, verdict ? "clear" : "BLOCKED");
            return verdict;
        }

    } // namespace

    void Install() {
        if (g_installed) return;
        g_installed = true;
        TO1_LOG("[pairshift] native owner installed");
    }

    void Tick(uint64_t frame) {
        g_frame = frame;
    }

    void Reset() {
        for (auto & e: g_ent) {
            Drain(e);
            e = Ent {};
        }
        for (auto & f: g_fin) f = Fin {};
        g_endPh = 0.0f;
    }

    void SetEndPh(float ph) { g_endPh = ph > 0.0f && ph < 1.0f ? ph : 0.0f; }

    int PgGate(uint32_t slot,
        const char * att,
            const char * vic,
                const float ap[7],
                    const float pv[3],
                        const float ml[3], int gun,
                            const char * tag,
                                uint64_t keyx) {
        if (!NativeOwner() || Off() || !pv || !ml || !att || !vic || !ap)
            return PgGateBase(slot, att, vic, ap, pv, ml, gun, tag);

        const uint64_t pk = core::Key(att, vic);
        const uint64_t key = pk + keyx * 1000003ull;
        Ent * e = nullptr;
        Ent * fr = nullptr;
        for (int i = 0; i < core::kSlots; ++i) {
            Ent * c = & g_ent[i];
            if (c -> on && g_frame - (c -> state == 6 ? c -> doneF : c -> kickF) > 600) {
                Drain( * c);* c = Ent {};
            }
            if (c -> on && c -> slot == slot && c -> key == key) {
                const float dx = c -> ap0[0] - ap[0],
                    dz = c -> ap0[2] - ap[2];
                if (dx * dx + dz * dz < 0.6f * 0.6f) e = c;
            }
            if (!c -> on && !fr) fr = c;
        }
        if (e && e -> state == 6 && (g_frame - e -> doneF > 45 ||
                (pv[0] - e -> pv[0]) * (pv[0] - e -> pv[0]) + (pv[2] - e -> pv[1]) * (pv[2] - e -> pv[1]) > 0.25f * 0.25f)) {
            Drain( * e);* e = Ent {};
            fr = e;
            e = nullptr;
        }
        if (e && e -> state == 6) return e -> verdict;

        if (!e) {
            if (!fr) {
                fr = & g_ent[0];
                for (int i = 1; i < core::kSlots; ++i)
                    if (g_ent[i].kickF < fr -> kickF) fr = & g_ent[i];
                Drain( * fr);
            }
            e = fr;* e = Ent {};
            e -> on = true;
            e -> slot = slot;
            e -> key = key;
            e -> pkey = pk;
            std::memcpy(e -> ap0, ap, 28);
            e -> pv[0] = pv[0];
            e -> pv[1] = pv[2];
            e -> ml[0] = ml[0];
            e -> ml[1] = ml[2];
            e -> wall = core::WallPair(att, vic);
            if (!core::WallForward(ap + 3, e -> fwd, e -> tan)) e -> wall = false;
            const int g0 = PgGateBase(slot, att, vic, ap, pv, ml, gun, tag);
            // ext pg_end_ph: the phase the pair ends at (the caller's hand-off fraction)
            const float endPh = g_endPh;
            if (!Build( * e, att, vic, ap, gun, endPh > 0.0f && endPh < 1.0f ? endPh : 1.0f)) {
                e -> state = 9;
                TO1_LOG("pair shift: slot %u %s / %s: clip paths unreadable - old gate only", slot, att, vic);
                if (g0 != 2) {
                    e -> state = 6;
                    e -> doneF = g_frame ? g_frame : 1;
                    e -> verdict = g0;
                }
                return g0;
            }
            Kick( * e, e -> K);
            e -> state = 1;
            if (!e -> jn) e -> state = 9;
            if (e -> state == 9) {
                if (g0 != 2) {
                    e -> state = 6;
                    e -> doneF = g_frame ? g_frame : 1;
                    e -> verdict = g0;
                }
                return g0;
            }
            return 2;
        }
        if (e -> state == 9) {
            const int g = PgGateBase(slot, att, vic, ap, pv, ml, gun, tag);
            if (g != 2) {
                e -> state = 6;
                e -> doneF = g_frame ? g_frame : 1;
                e -> verdict = g;
            }
            return g;
        }
        if (e -> state == 5) {
            const int g = PgGateBase(slot, att, vic, ap, pv, ml, gun, tag);
            if (g != 2) {
                e -> state = 6;
                e -> doneF = g_frame ? g_frame : 1;
                e -> verdict = g;
                if (g == 1) {
                    std::memset(e -> S, 0, sizeof e -> S);
                    Publish( * e, e -> verified != 0, false);
                }
            }
            return g;
        }
        if (g_frame <= e -> kickF) return 2;
        if (e -> state == 1 || e -> state == 3) {
            core::Points * q = e -> state == 1 ? & e -> K : & e -> V;
            const int got = Read( * e, * q);
            if (!got) {
                e -> state = 5;
                e -> verified = 0;
                return 2;
            }
            if (e -> state == 1) {
                std::memset(e -> S, 0, sizeof e -> S);
                if (!core::Violates(e -> K, e -> hits, e -> S, core::kRVer)) {
                    e -> state = 5;
                    e -> verified = 1;
                    return 2;
                }
            } else if (!core::Violates(e -> V, e -> hits, e -> S, core::kRVer)) {
                e -> state = 4;
            }
            if (e -> state != 4) {
                const float tan[2] = {
                    e -> tan[0],
                    e -> tan[1]
                };
                core::Shift sh = core::Solve(e -> K, e -> hits, e -> wall, tan);
                if (e -> round >= core::kRounds || !sh.solved) {
                    std::memset(e -> S, 0, sizeof e -> S);
                    e -> state = 5;
                    e -> verified = 0;
                    return 2;
                }
                std::memcpy(e -> S, sh.S, sizeof e -> S);
                ++e -> round;
                e -> V = core::Shifted(e -> K, e -> S);
                Kick( * e, e -> V);
                e -> state = 3;
                return 2;
            }
        }
        if (e -> state == 4) {
            float ap1[7];
            std::memcpy(ap1, ap, sizeof ap1);
            ap1[0] += e -> S[0][0];
            ap1[2] += e -> S[0][1];
            const int g = PgGateBase(slot, att, vic, ap1, pv, ml, gun, tag);
            if (g == 2) return 2;
            if (g == 1) return Finish( * e, 1, true, core::Dynamic(e -> S), "shifted path verified");
            const int g0 = PgGateBase(slot, att, vic, ap, pv, ml, gun, tag);
            if (g0 == 2) return 2;
            std::memset(e -> S, 0, sizeof e -> S);
            return Finish( * e, g0, false, false, g0 ? "unshifted fallback" : "blocked");
        }
        return 2;
    }

    namespace {
    RxProfile g_rx;
}

void NoteProfile(uint32_t uid, bool dyn, float tend, const float S[6][2])
{
    g_rx.ok = true;
    g_rx.uid = uid;
    g_rx.dyn = dyn;
    g_rx.tend = tend;
    for (int k = 0; k < 6; ++k)
        for (int c = 0; c < 2; ++c)
            g_rx.S[k][c] = S[k][c];
}

RxProfile TakeProfile()
{
    const RxProfile p = g_rx;
    g_rx = RxProfile{};
    return p;
}

const RxProfile& PeekProfile() { return g_rx; }

int PackTrailer(uint8_t* o) noexcept
{
    if (!o || !g_rx.ok) return 0;
    PwsTrailer t{};
    t.magic[0] = 'W'; t.magic[1] = 'S';
    t.dyn = static_cast<uint8_t>(g_rx.dyn ? 1 : 0);
    t.nk = static_cast<uint8_t>(kPwsNk);
    const float te = g_rx.tend * 100.0f;
    t.tend100 = static_cast<uint16_t>(te > 65000.0f ? 65000.0f : te);
    for (int k = 0; k < kPwsNk; ++k) for (int c = 0; c < 2; ++c) {
        const float v = g_rx.S[k][c] * 1000.0f;
        t.keys[k][c] = static_cast<int16_t>(v > 32000.0f ? 32000.0f : v < -32000.0f ? -32000.0f : v);
    }
    std::memcpy(o, &t, sizeof t);
    return kPwsTrailerLen;
}

void ReadTrailer(uint32_t uid, const uint8_t* b, uint64_t len) noexcept
{
    g_rx = RxProfile{};
    if (!b || len < sizeof(PwsTrailer)) return;
    PwsTrailer t{};
    std::memcpy(&t, b, sizeof t);
    if (t.magic[0] != 'W' || t.magic[1] != 'S' || t.nk != kPwsNk) return;
    float S[kPwsNk][2] = {};
    for (int k = 0; k < kPwsNk; ++k) for (int c = 0; c < 2; ++c)
        S[k][c] = static_cast<float>(t.keys[k][c]) / 1000.0f;
    NoteProfile(uid, t.dyn != 0, static_cast<float>(t.tend100) / 100.0f, S);
}

bool PwsTake(uint32_t slot,
        const char * att,
            const char * vic, float apInOut[7],
                float S[6][2], float * tend, bool * dyn) {
        if (!NativeOwner() || Off() || !att || !vic || !apInOut) return false;
        const uint64_t key0 = core::Key(att, vic);
        Fin * b = nullptr;
        float bd = 0.8f * 0.8f;
        for (int i = 0; i < core::kSlots; ++i) {
            Fin * f = & g_fin[i];
            if (!f -> on || f -> slot != slot || f -> pkey != key0 || f -> f + 180 < g_frame) continue;
            const float dx = f -> ap0[0] - apInOut[0],
                dz = f -> ap0[2] - apInOut[2],
                d = ::engine::math::Len2(dx, dz);
            if (d < bd) {
                bd = d;
                b = f;
            }
        }
        if (!b || !b -> verified) return false;
        apInOut[0] += b -> S[0][0];
        apInOut[2] += b -> S[0][1];
        std::memcpy(S, b -> S, sizeof b -> S);
        if (tend) * tend = b -> tend;
        if (dyn) * dyn = b -> dyn;
        return true;
    }

    bool Installed() noexcept {
        return g_installed;
    }

} // namespace net::anim::pairshift