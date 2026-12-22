// melee_duel_contact.c transcribed to native engine conventions.
// DUEL CONTACT: every duel blow visibly connects; victim reaction starts on the
// frame the fist / blade touches, on BOTH screens. Mechanics untouched. Log "mct:".
// Opt-OUT `t2r-duel-no-contact.txt`; `t2r-duel-contact-no-yaw.txt`;
// `t2r-duel-contact-no-xfade.txt`; `t2r-duel-contact-no-own-xfade.txt`.
// `t2r-mct-*`. Native `gameplay::melee_dodge`, `net::anim::{paired,psync}`,
// `engine::anim`, `engine::raycast`, `LOCATOR`, `DC::Call`, `gameplay::ctxdown`,
// `gameplay::melee_duel`. No raw VA, no fabricated bytes. Not runtime-verified.

#include "engine/core/math.hpp"
#include "gameplay/melee/duel/melee-duel-contact.hpp"

#include "gameplay/melee/duel/melee-duel-contact-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/script/script.hpp"
#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/duel/melee-beat.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/online/session/net-session.hpp"
#include "gameplay/melee/env/meleeenv.hpp"
#include "engine/core/time/perf.hpp"
#include "gameplay/melee/take/ctxdown.hpp"
#include "gameplay/melee/env/motion.hpp"
#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "net/game/hooks/net-hooks.hpp"
#include "net/game/session/net-engine.hpp"
#include "sid/sid.hpp"

#include "gameplay/melee/duel/melee-duel-sptl.hpp"

#include <bit>
#include <cmath>
#include <cstring>

namespace gameplay::melee_duel_contact {






    bool DuelPair() noexcept {
        return PsyncKind() == static_cast < int > (net::anim::psync::kCtxdown) && PsyncNseg() <= 1 && MduMove(PsyncMove());
    }

    float HandDist(uint64_t att, uint64_t vic, const char** jn)
    {
        const char* H[2] = { kHandJoints[0], kHandJoints[1] };
        const char* V[2] = { kVicJoints[0], kVicJoints[1] };
        float hp[2][3], vp[2][3];
        bool okh[2], okv[2];
        float best = -1.0f;
        for (int i = 0; i < 2; ++i) {
            okh[i] = GxJointPos(att, H[i], hp[i]);
            okv[i] = GxJointPos(vic, V[i], vp[i]);
        }
        for (int i = 0; i < 2; ++i) {
            for (int j = 0; j < 2; ++j) {
                if (!okh[i] || !okv[j])
                    continue;
                const float d = ::engine::math::Distance(hp[i], vp[j]);
                if (best < 0.0f || d < best) {
                    best = d;
                    if (jn)
                        *jn = j ? (i ? "chest (right hand)" : "chest (left hand)")
                                : (i ? "head (right hand)" : "head (left hand)");
                }
            }
        }
        return best;
    }

    float ReachDist(uint64_t att, uint64_t vic, uint64_t wpn, const char** jn)
    {
        float best = HandDist(att, vic, jn);
        if (!wpn || wpn == ~0ULL || wpn == SID("abby-unarmed")
            || (!MeleeClassOf(wpn) && !MeleeClassOf(BaseWeapon(wpn))))
            return best;
        const char* V[2] = { kVicJoints[0], kVicJoints[1] };
        float eb[3], wr[3];
        if (!GxJointPos(att, "r_elbow", eb) || !GxJointPos(att, "r_wrist", wr))
            return best;
        const float arm[3] = { wr[0] - eb[0], wr[1] - eb[1], wr[2] - eb[2] };
        const float al = ::engine::math::Length(arm);
        if (!(al > 0.05f))
            return best;
        const float ax = arm[0] / al, ay = arm[1] / al, az = arm[2] / al;
        for (int j = 0; j < 2; ++j) {
            float vp[3];
            if (!GxJointPos(vic, V[j], vp))
                continue;
            const float off[3] = { vp[0] - wr[0], vp[1] - wr[1], vp[2] - wr[2] };
            const float t = ::engine::math::Clamp(off[0] * ax + off[1] * ay + off[2] * az,
                                               0.0f, kWpnLenM);
            const float miss[3] = { off[0] - ax * t, off[1] - ay * t, off[2] - az * t };
            const float d = ::engine::math::Length(miss);
            if (best < 0.0f || d < best) {
                best = d;
                if (jn)
                    *jn = j ? "chest (weapon segment, est.)" : "head (weapon segment, est.)";
            }
        }
        return best;
    }

    namespace {
        void Fade(const char * why) {
            (void)why;   // logged only
            Warp & w = g.w;
            if (!w.on || w.state == 2) return;
            w.state = 2;
            w.fadeT0 = PsyncMs();
            w.oF[0] = w.o[0];
            w.oF[1] = w.o[1];
            w.oyF = w.oy;
        }

        // mct_carry_at: carried puppet pose. `h`, `l8`, `o8_out`. 1 = carried.
        // The path ray of a new carry (ext mct_arm_swing): one cast at shin
        // height from 0.6 m off the puppet to 0.7 m short of us, in the shot
        // mask. raySt stays pending (0) until it answers.
        void WarpKickRays(Warp& w, uint64_t h, const float* pl, const float* me)
        {
            w.raySt = 1;
            w.rj[1] = 0;
            if (!pl || !me || !PsLocOk(pl))
                return;
            const float ddx = me[0] - pl[0], ddz = me[2] - pl[2];
            const float dd = ::engine::math::Len2(ddx, ddz);
            if (!(dd > 1.5f))
                return;   // closer: nothing that blocks a body fits between the two capsules
            const float k = (dd - 0.7f) / dd, k0 = 0.6f / dd;
            constexpr float kShinY = 0.3f;   // under the arms, still stops on crates / walls
            const float a[3] = { pl[0] + ddx * k0, pl[1] + kShinY, pl[2] + ddz * k0 };
            const float b[3] = { pl[0] + ddx * k, me[1] + kShinY, pl[2] + ddz * k };
            w.rj[0] = WorldRayKickM(a, b, h, engine::raycast::kMaskShot);
            w.raySt = w.rj[0] ? 0 : 1;
        }

        int CarryAt(uint64_t h, const float* l, float* o8out)
        {
            Warp& w = g.w;
            if (!h || !w.on || h != w.h || !g.on)
                return 0;
            float mb[16];
            if (!l || !PlayerLocator(mb) || !PsLocOk(l))
                return 0;
            const float* me = mb;
            const double t = PsyncMs();
            const uint64_t now = Ms();
            const float P[3] = { l[0], l[1], l[2] };
            const float yaw0 = engine::anim::YawDeg(l);

            const float dx = P[0] - me[0], dz = P[2] - me[2];
            const float d = ::engine::math::HDistance(P, me);
            if (d > 4.0f || d < 0.05f) {
                w.on = 0;
                return 0;
            }

            // Path rays (t2r-mct-path-rays.txt): the carry waits for the ray and
            // refuses a blocked path. Without the file the reach check alone
            // decides (the carry is capped at kMaxPull). The warp arm is not
            // ported, so the ray is kicked on the first carried frame instead
            // of at the swing message - the endpoints depend only on the two
            // bodies, which do not move in between.
            if (!engine::flag::Present("t2r-mct-path-rays.txt"))
                w.raySt = 1;
            if (w.state == 1 && w.raySt == 0 && !w.rj[0] && !w.rj[1]) {
                float pb[16];
                const float* pl = PsyncLoc(w.h, pb) ? pb : nullptr;
                WarpKickRays(w, w.h, pl, me);
            }
            if (w.state == 1 && w.raySt == 0) {   // rays still out: no carry yet (one or two frames)
                int blocked = 0, pending = 0;
                for (uint64_t job : w.rj) {
                    if (!job)
                        continue;
                    const int r = RayBlocked(job);
                    if (r < 0)
                        pending = 1;
                    else if (r)
                        blocked = 1;
                }
                if (blocked) {
                    w.raySt = 2;
                    TO1_LOG("mct: slot %u's carry path is BLOCKED (geometry between its puppet and us, %.2f m) - not carried",
                        w.slot, static_cast<double>(d));
                    if (w.o[0] != 0.0f || w.o[1] != 0.0f)
                        Fade("path blocked");
                    else
                        w.on = 0;
                    return 0;
                }
                if (pending && now - w.tArm < 150)
                    return 0;
                w.raySt = 1;
            }
            if (t - w.lastT > 0.5) {
                w.lastT = t;
                if (w.state == 1) {
                    const bool freeze = MduSwingOn() || PsyncRole() == 1 || MdgIframesNow(now) || (MduPressMs() && now - MduPressMs() < 700);
                    if (!freeze || !w.nset) {
                        float gap = w.D - d;
                        if (gap < -kMaxPull) gap = -kMaxPull;
                        if (gap > kMaxPull) gap = kMaxPull;
                        w.os[0] = dx / d * gap;
                        w.os[1] = dz / d * gap;
                        const float px = P[0] + w.os[0], pz = P[2] + w.os[1];
                        w.dys = ::engine::math::WrapDegrees(std::atan2(me[0] - px, me[2] - pz) * ::engine::math::kRadToDeg + w.da - yaw0);
                        if (!engine::flag::Present("t2r-mct-yaw-old.txt") && (w.dys > kDyawCap || w.dys < -kDyawCap)) w.dys = w.dys > 0 ? kDyawCap : -kDyawCap;
                        w.nset = 1;
                    }
                    const float s = w.T > w.tArm ? Smooth((float)((int64_t) now - (int64_t) w.tArm) / (float)(w.T - w.tArm)) : 1.0f;
                    const float on0 = w.oArm[0] * (1.0f - s) + w.os[0] * s;
                    const float on1 = w.oArm[1] * (1.0f - s) + w.os[1] * s;
                    const float oyn = w.oyArm * (1.0f - s) + w.dys * s;
                    float ex = on0 - w.o[0], ez = on1 - w.o[1], el = ::engine::math::Len2(ex, ez);
                    if (el > kStep) {
                        ex *= kStep / el;
                        ez *= kStep / el;
                    }
                    w.o[0] += ex;
                    w.o[1] += ez;
                    float ey = ::engine::math::WrapDegrees(oyn - w.oy);
                    if (ey > kYStep) ey = kYStep;
                    else if (ey < -kYStep) ey = -kYStep;
                    w.oy = ::engine::math::WrapDegrees(w.oy + ey);
                    const float ol = ::engine::math::Len2(w.o[0], w.o[1]);
                    if (ol > w.pullMax) w.pullMax = ol;
                } else {
                    const float s = Smooth((float)((t - w.fadeT0) / kFadeMs));
                    if (s >= 1.0f) {
                        w.on = 0;
                        return 0;
                    }
                    w.o[0] = w.oF[0] * (1.0f - s);
                    w.o[1] = w.oF[1] * (1.0f - s);
                    w.oy = w.oyF * (1.0f - s);
                }
            }
            const float y = (yaw0 + w.oy) * (::engine::math::kDegToRad * 0.5f);
            float o8[8] = {
                P[0] + w.o[0], P[1], P[2] + w.o[1], 1.0f,
                0.0f, std::sin(y), 0.0f, std::cos(y),
            };
            if (!PsLocOk(o8)) return 0;
            std::memcpy(o8out, o8, sizeof o8);
            return 1;
        }

        // ext mct_cancel_carry44: the pair's loser-cut drops the carried warp.
        int CancelCarry(uint32_t slot, const char * why) {
            (void)slot; (void)why;   // logged only
            Warp & w = g.w;
            if (!w.on) return 0;
            w.on = 0;
            w.o[0] = w.o[1] = 0.0f;
            w.oy = 0.0f;
            TO1_LOG("mct: carry on slot %u cancelled (%s)", slot, why ? why : "?");
            return 1;
        }

        // mct_replica_tick: victim-screen replica timing + warp + plain-blow + metrics half.
        void ReplicaTick(uint64_t now) {
            Warp & w = g.w;
            if (!w.on) return;
            if (MduSlot() != (int) w.slot || PuppetHandle(w.slot) != w.h) {
                Fade("the duel / puppet changed");
                return;
            }
            if (w.state == 1 && !w.taken && now > w.T + (uint64_t) kWaitMs + 60) {
                if (!w.plain) ++g.nNoStart;
                Fade(w.plain ? "a plain blow: its -hit follow-through played, no pair" : "no pair START: a miss here");
            }
            // plain-blow `mct_note_plain` -hit clip on puppet + reach
            if (w.plainT0 && !w.plainDone) {
                const char * jn = "?";
                float hd = ReachDist(w.h, SIDPlayer(), MduVicMelee((int) w.slot), & jn);
                const int pel = (int)(now - w.plainT0);
                if (hd >= 0.0f && (w.plainMin < 0.0f || hd < w.plainMin)) {
                    w.plainMin = hd;
                    w.plainAt = pel;
                    w.plainJn = jn;
                }
                if (pel > (int) kWinMs) {
                    w.plainDone = 1;
                }
            }
            if (w.released || !(w.dur > 0.2f)) return;
            // the replica's live phase on the pair clock (ext psync_phase)
            const uint64_t phRaw = PsyncPhase(w.h, w.sid);
            if (phRaw == ~0ULL) return;
            const float ph = std::bit_cast<float>(static_cast<uint32_t>(phRaw));
            if (ph < 0.0f) return;
            const float ct = ph * w.dur;
            float rate = w.rate;
            if (!w.reached && ct >= w.tcS - 0.004f) {
                w.reached = 1;
                w.reachedAt = now;
                const char * jn = "?";
                w.hdReach = ReachDist(w.h, SIDPlayer(), MduVicMelee(static_cast<int>(w.slot)), & jn);
                float vb[16], mb[16];
                const bool plOk = PsyncLoc(w.h, vb) != 0, meOk = PlayerLocator(mb);
                const float * pl = plOk ? vb : nullptr;
                const float * me = meOk ? mb : nullptr;
                w.rdReach = pl && me ? ::engine::math::HDistance(pl, me) : -1.0f;
                TO1_LOG("mct: slot %u's replica on its contact frame %+lld ms vs the planned START arrival: hand %.2f m from our %s, roots %.2f m (authored %.2f)%s",
                w.slot, static_cast<long long>(static_cast<int64_t>(now) - static_cast<int64_t>(w.T)),
                static_cast<double>(w.hdReach), jn, static_cast<double>(w.rdReach), static_cast<double>(w.D),
                w.hdReach > kFarM ? (w.rdReach >= 0.0f && ::engine::math::Abs(w.rdReach - w.D) <= 0.15f
                    ? " - the fist is not in yet at the swing's last frame (roots on the authored distance; the -hit pair's CONTACT line is the verdict)"
                    : " - NO VISIBLE CONTACT (roots off the authored distance)") : "");
            }
            if (!w.reached) {
                // closed loop onto the START: the rate that puts the contact frame on its arrival
                const float rem = static_cast<float>(static_cast<int64_t>(w.T) - static_cast<int64_t>(now)) / 1000.0f;
                rate = rem > 0.02f ? (w.tcS - ct) / rem : 1.0f;
                rate = rate < 0.35f ? 0.35f : rate > 1.4f ? 1.4f : rate;
            } else if (now < w.T + static_cast<uint64_t>(kWaitMs) && !w.taken && !w.plain &&
                   !(MdgOwnClipOn() && !engine::flag::Present("t2r-mct-hold-on-dodge.txt"))) {
                // hit-stop on the contact frame for the START (at most kWaitMs)
                rate = kHoldRate;
                w.held++;
            } else {
                // no START: a miss here, the follow-through plays at 1.0
                rate = 1.0f;
                w.released = 1;
                TO1_LOG("mct: slot %u's replica waited %d frames on its contact - %s: it plays its follow-through (a miss on this screen)",
                w.slot, w.held, w.plain ? "a plain blow whose -hit clip could not start" : "no START");
            }
            if (w.nset < 4 || ::engine::math::Abs(rate - w.rate) > 0.015f) {
                DtlSpeed(w.h, w.sid, rate);
                w.rate = rate;
                w.nset++;
            }
        }

        // mct_measure_tick: contact metrics on both halves (CONTACT + 30s summary). Native seams.
        void MeasureTick() {
            Meas & m = g.m;
            const bool run = (PsyncRole() == 1 || PsyncRole() == 2) && DuelPair() && PsyncEntAtt() && PsyncEntVic();
            const double t = PsyncMs();
            if (run && PsyncUid() != m.uid) {
                m = Meas {};
                m.uid = PsyncUid();
                m.role = PsyncRole();
                m.t0 = t;
                m.ct[0] = m.ct[1] = -1.0f;
                m.dmin = -1.0f;
                m.dur[0] = static_cast<float>(PsyncDur(PsyncEntAtt(), PsyncAttSid())) / 1000.0f;
                m.dur[1] = static_cast<float>(PsyncDur(PsyncEntVic(), PsyncVicSid())) / 1000.0f;
                float ca[8], cv[8];
                m.auth = PsyncOffset(PsyncEntAtt(), PsyncAttSid(), ca) && PsyncOffset(PsyncEntVic(), PsyncVicSid(), cv)
                ? ::engine::math::HDistance(ca, cv) : -1.0f;
            }
            if (!m.uid || m.done) return;
            if (!run || PsyncUid() != m.uid) {
                m.done = 1;
                return;
            }
            // per-half contact scan
            for (int k = 0; k < 2; ++k) {
                const uint64_t ent = k ? PsyncEntVic() : PsyncEntAtt();
                const uint64_t sid = k ? PsyncVicSid() : PsyncAttSid();
                const uint64_t phRaw = PsyncPhase(ent, sid);
                if (phRaw == ~0ULL || !(m.dur[k] > 0.0f)) continue;
                const float ph = std::bit_cast<float>(static_cast<uint32_t>(phRaw));
                if (ph < 0.0f) continue;
                const float ct = ph * m.dur[k] * 1000.0f;
                if (t - m.t0 < 400.0) {
                    if (m.ct[k] >= 0.0f && ct - m.ct[k] < 1.0f && ct < m.dur[k] * 1000.0f - 20.0f) { m.still[k]++; if (++m.run[k] > m.runmax[k]) m.runmax[k] = m.run[k]; } else m.run[k] = 0;
                }
                m.ct[k] = ct;
                if (k == 0 && ct <= static_cast<float>(kWinMs)) {
                    const char * jn = "?";
                    const int subReach = engine::perf::SubReg("contact.reach");
                    const int64_t qReach = engine::perf::Qpc();
                    const float hd = ReachDist(PsyncEntAtt(), PsyncEntVic(), net::anim::paired::Get().weapon, & jn);
                    engine::perf::SubCost(subReach, engine::perf::Qpc() - qReach);
                    float a[16], v[16];
                    const bool pa = PsyncLoc(PsyncEntAtt(), a) != 0, pv = PsyncLoc(PsyncEntVic(), v) != 0;
                    const float rd0 = pa && pv ? ::engine::math::HDistance(a, v) : -1.0f;
                    if (hd >= 0.0f && (m.dmin < 0.0f || hd < m.dmin)) { m.dmin = hd; m.jn = jn; m.cmin = ct; m.rmin = rd0; }
                    if (m.ai <= 0.0 && ct >= kImpactMs) { m.ai = t; m.d35 = hd; m.j35 = jn; m.roots = rd0; }
                } else if (k == 0 && m.ai <= 0.0 && ct >= kImpactMs) { m.ai = t; m.d35 = -1.0f; m.roots = -1.0f; }
                if (k == 1 && m.vi <= 0.0 && ct >= kImpactMs) m.vi = t;
            }
            // both impacts reached (or 700 ms): the CONTACT line
            if ((m.ai > 0.0 && m.vi > 0.0 && m.ct[0] > static_cast<float>(kWinMs)) || t - m.t0 > 700.0) {
                m.done = 1;
                const float rd = m.ai > 0.0 && m.vi > 0.0 ? static_cast<float>(m.vi - m.ai) : 9999.0f;
                g.nBlows++; g.stillSum += static_cast<uint32_t>(m.still[0] + m.still[1]);
                // ps31 / ps32 / ps33: a landed blow of ours arms the opener rule's ender memory
                if (m.role == 1) {
                    const int mrow = gameplay::melee_duel::RowOf(PsyncMove());
                    if (mrow >= 0)
                    gameplay::meleeenv::NoteLandedRow(mrow, static_cast<uint64_t>(t * 1000.0));
                }
                if (m.dmin >= 0.0f) { g.distSum += m.dmin; if (m.dmin > kFarM) g.nFar++; }
                if (rd < 9000.0f) g.reactSum += ::engine::math::Abs(rd);
                TO1_LOG("mct: u%08x r%d CONTACT: closest %.2f m to the victim's %s at +%.0f ms clip (roots %.2f m there), %.2f m at the +%.0f ms impact frame, roots %.2f m (authored %.2f); victim impact %+.0f ms vs the attacker's; frames not advancing in the first 400 ms: attacker %d (longest %d), victim %d (longest %d)%s",
            m.uid, m.role, static_cast<double>(m.dmin), m.jn ? m.jn : "?", static_cast<double>(m.cmin), static_cast<double>(m.rmin),
            static_cast<double>(m.d35), static_cast<double>(kImpactMs), static_cast<double>(m.roots), static_cast<double>(m.auth),
            static_cast<double>(rd), m.still[0], m.runmax[0], m.still[1], m.runmax[1],
            m.dmin > kFarM ? " - NO VISIBLE CONTACT" : "");
            }
        }

        // mct_reach_tick + `mct_reach_hold` (victim decides reach-miss; no damage; `MDG_SEND_RES`).
        void ReachTick(uint64_t now) {
            if (!gMrh.on) return;
            const Warp & rw = g.w;
            const bool live = On() && MduSlot() == (int) gMrh.slot && rw.on && rw.slot == gMrh.slot && !rw.taken;
            const bool outr = live && rw.reached && rw.hdReach > kFarM && rw.rdReach > rw.D + kReachRootM;
            if (live && !(outr && rw.released) && now - gMrh.t0 < (uint64_t) kReachHoldMs && !(rw.reached && !outr)) return;
            ReachHold h = gMrh;
            gMrh.on = 0;
            if (outr && rw.released) {
                TO1_LOG("DUEL: blow from slot %u refused - out of reach on our screen (hand %.2f m / roots %.2f m, contact %.2f m): damage %.0f dropped, the attacker is told it whiffed",
            h.slot, static_cast<double>(rw.hdReach), static_cast<double>(rw.rdReach), static_cast<double>(rw.D), static_cast<double>(h.dmg));
                MdgSendRes();
                return;
            } // refused: no damage, attacker told it whiffed
            // replay the held blow through the engine hit path (recv_hit_hook)
            if (h.me && h.att) {
                net::hooks::PuppetTeleportScope allow;
                net::engine::FireAttack(h.me, h.att, h.w, h.ammo, h.dmg, false);
            }
            gMrhReplay = 0;
        }
    }

    // ---- psync lifecycle hooks (registered below) ------------------------------------
    // mct_note_pair: paired.c psync_play took the attacker puppet - the START of the
    // blow the replica was swinging (victim screen).
    void Tick() // mct_tick
    {
        // register our pair-lifecycle hooks once
        static bool hooksSet = false;
        if (!hooksSet) {
            hooksSet = true;
            net::anim::psync::Callbacks cb;
            cb.notePair = &NotePair;
            cb.pinFrom0 = &PinFrom0;
            cb.hitstopArm = &HitstopArm;
            net::anim::psync::SetCallbacks(cb);
        }
        const uint64_t now = Ms();
        if (!On()) {
            g.w.on = 0;
            ReachTick(now);
            return;
        }
        if (!g.sumAt) g.sumAt = now;
        ReplicaTick(now); // mct_replica_tick
        ReachTick(now); // mct_reach_tick
        MeasureTick(); // mct_measure_tick
        if (now - g.sumAt >= (uint64_t) kSumMs) {
            if (g.nBlows || g.nRep || g.nNoStart)
            TO1_LOG("mct: 30 s summary - %u blows: hand -> victim closest in the impact window avg %.2f m, %u farther than %.2f m (no visible contact); |victim impact - attacker impact| avg %.0f ms; %u frames of a half not advancing; victim screen: %u STARTs avg |%.0f| ms off the replica's contact frame, %u replicas without a START",
                g.nBlows, g.nBlows ? g.distSum / g.nBlows : 0.0, g.nFar, static_cast<double>(kFarM),
                g.nBlows ? g.reactSum / g.nBlows : 0.0, g.stillSum,
                g.nRep, g.nRep ? g.repSum / g.nRep : 0.0, g.nNoStart);
            g.nBlows = g.nFar = g.nRep = g.nNoStart = g.stillSum = 0;
            g.distSum = g.reactSum = g.repSum = 0.0;
            g.sumAt = now;
        }
    }

    void Reset() {
        g = State {};
        gMrh = ReachHold {};
        gMrhReplay = 0;
    }

} // namespace gameplay::melee_duel_contact