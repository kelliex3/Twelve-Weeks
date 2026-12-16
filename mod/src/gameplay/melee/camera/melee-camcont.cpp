// melee_camcont.c v5 transcribed to native engine conventions.
// CAMERA CONTINUITY: one filter on the final render camera. A source switch
// (ours or the engine's) is moved into a critically-damped residual spring
// (~0.4-0.6 s ease) instead of a one-frame cut. Opt-out `t2r-v5-no-cam.txt`
// (measure only), `t2r-cam-tp-old.txt`.
// Native `engine::render_camera` observer feeds the camera; camera-source
// globals (xcam / framing / pin / down / hand-back / hand-over) are seams.
// No raw VA, no fabricated bytes. Not runtime-verified.
//
// This TU is the filter itself; the source seams are melee-camcont-src.cpp,
// the duel-camera blend melee-camcont-cam2.cpp and the lens guard
// melee-camcont-clg.cpp.

#include "gameplay/melee/camera/melee-camcont.hpp"

#include "gameplay/melee/camera/melee-camcont-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/render/camera/free-camera.hpp"
#include "log.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace gameplay::melee_camcont {

    bool Enabled() { return !engine::flag::Present("t2r-v5-no-cam.txt"); }

    void Filter(const float outQuat[4], const float outPos[3],
                float dt, bool inDuel, float resPos[3], float resRot[3])
    {
        resPos[0] = resPos[1] = resPos[2] = 0.0f;
        resRot[0] = resRot[1] = resRot[2] = 0.0f;
        if (!outQuat || !outPos) return;
        // the debug free camera owns the lens: every filter stands aside
        if (engine::free_camera::Active()) return;
        gTpOff = engine::flag::Present("t2r-cam-tp-old.txt");
        const bool absorb = Enabled();

        View& S = gS[0];
        float Ep[3] = { outPos[0], outPos[1], outPos[2] };
        float Eq[4] = { outQuat[0], outQuat[1], outQuat[2], outQuat[3] };
        float Up[3] = { outPos[0], outPos[1], outPos[2] };
        float Uq[4] = { outQuat[0], outQuat[1], outQuat[2], outQuat[3] };
        if (!::engine::math::QNormalize(Eq, 0.5f, 2.0f) || !::engine::math::QNormalize(Uq, 0.5f, 2.0f)) return;
        if (ExecShown()) RollClamp(Uq);

        float root[3] = {0, 0, 0};
        const bool rok = RootPos(root);
        const float rawRoot[3] = { root[0], root[1], root[2] };
        root[1] += 1.5f;

        // v5-cam2: one duel camera - blend a state switch of the shown camera over SP's time
        Cam2Frame(Up, Uq, root, rok, dt);

        float rin[3] = { root[0], root[1], root[2] };
        {
            float qx = 0.0f, qz = 0.0f;
            if (SpmPivot(&qx, &qz) && qx == qx && qz == qz &&
                (qx - root[0]) * (qx - root[0]) + (qz - root[2]) * (qz - root[2]) < 1.0f) {
                rin[0] = qx; rin[2] = qz;
            }
        }

        // our offset this frame
        float dp[3] = { Up[0] - Ep[0], Up[1] - Ep[1], Up[2] - Ep[2] };
        float eqc[4], dq[4];
        ::engine::math::QConj(Eq, eqc);
        ::engine::math::QMul(Uq, eqc, dq);
        ::engine::math::QNormalize(dq, 0.5f, 2.0f);

        const double now = NowS();
        const float fdt = S.ok ? static_cast<float>(now - S.t) : 0.0f;
        Src cs;
        Snap(cs, outPos, outPos);

        bool reset = !S.ok || fdt > 0.25f || fdt < 0.0f;
        if (!reset && rok) {
            const float rd[3] = { root[0]-S.root[0], root[1]-S.root[1], root[2]-S.root[2] };
            if (::engine::math::Length(rd) > 2.0f) reset = true;
        }
        if (reset) {
            S = View{};
            S.ok = 1; S.t = now;
            std::memcpy(S.ep, Ep, 12); std::memcpy(S.eq, Eq, 16);
            std::memcpy(S.tp, dp, 12); std::memcpy(S.tq, dq, 16);
            std::memcpy(S.root, root, 12); S.src = cs;
            std::memcpy(S.dp, Up, 12); std::memcpy(S.dq, Uq, 16);
            std::memcpy(S.up, Up, 12); std::memcpy(S.uq, Uq, 16);
            std::memcpy(S.rin, rin, 12);
            return;
        }
        if (fdt < 0.0005f) return;   // another copy of the same frame's camera
        S.t = now;

        const bool duel = inDuel;
        const bool authored = XcamOn() && XcamAuthored() && !duel;
        const float f60 = fdt * 60.0f < 1.0f ? 1.0f : fdt * 60.0f;
        const float limOd = std::max(kOurDeg, kOurRate * fdt);
        const float limOm = std::max(kOurM, kOurMps * fdt);
        const float limEd = duel ? std::max(kEngDeg, kEngRate * fdt) : kGlitchDeg * f60;
        const float limEm = duel ? std::max(kEngM, kEngMps * fdt) : kGlitchM * f60;

        // ---- attribution: the step of OUR offset this frame --------------------------
        if (dq[0]*S.tq[0] + dq[1]*S.tq[1] + dq[2]*S.tq[2] + dq[3]*S.tq[3] < 0.0f)
            for (int i = 0; i < 4; ++i) dq[i] = -dq[i];
        float tqc[4], so[4];
        ::engine::math::QConj(S.tq, tqc);
        ::engine::math::QMul(dq, tqc, so);
        const float aO = ::engine::math::QuatAngle(so) * ::engine::math::kRadToDeg;
        (void)aO;   // logged only

        // ---- the engine camera's step ----------------------------------------------
        float epc[4], se[4];
        ::engine::math::QConj(S.eq, epc);
        ::engine::math::QMul(Eq, epc, se);
        ::engine::math::QNormalize(se, 0.5f, 2.0f);
        const float aE = ::engine::math::QuatAngle(se) * ::engine::math::kRadToDeg;
        float off0[3] = { S.ep[0]-S.root[0], S.ep[1]-S.root[1], S.ep[2]-S.root[2] }, offr[3];
        ::engine::math::QRotate(se, off0, offr);
        float ue[3], de[3], rdl[3];
        for (int i = 0; i < 3; ++i) {
            ue[i] = Ep[i] - (root[i] + offr[i]);
            de[i] = Ep[i] - S.ep[i];
            rdl[i] = rok ? root[i] - S.root[i] : 0.0f;
        }
        const float mE = rok ? ::engine::math::Length(ue) : 0.0f;
        bool inwardE;
        {
            float c[3], e[3];
            for (int i = 0; i < 3; ++i) { c[i] = S.ep[i] - S.root[i]; e[i] = Ep[i] - root[i]; }
            inwardE = rok && ::engine::math::Length(e) < ::engine::math::Length(c) - 0.10f;
        }
        const bool inExc = S.exc > 0;
        bool engROk = aE <= limEd;
        bool engPOk = mE <= limEm || (inwardE && mE < kInwardMax && !inExc);
        bool engInEase = false;
        if (duel && absorb && engROk && engPOk && mE > limEm && inwardE) {
            float sh[3];
            for (int i = 0; i < 3; ++i) sh[i] = S.dp[i] + (rok ? root[i] - S.root[i] : 0.0f);
            if (LensClear(sh)) { engPOk = false; engInEase = true; }
        }
        if (!engROk) engPOk = false;
        const bool engJump = !engROk || !engPOk;
        const bool glitch = engJump && !duel;

        float sa[4] = { 0, 0, 0, 1 }, ma[3];
        if (engROk) std::memcpy(sa, se, 16);
        for (int i = 0; i < 3; ++i) ma[i] = engPOk ? de[i] : rdl[i];

        // ---- the raw output's step beyond the allowed motion -----------------------
        float uq[4] = { Uq[0], Uq[1], Uq[2], Uq[3] };
        if (uq[0]*S.uq[0] + uq[1]*S.uq[1] + uq[2]*S.uq[2] + uq[3]*S.uq[3] < 0.0f)
            for (int i = 0; i < 4; ++i) uq[i] = -uq[i];
        float upc[4], su[4], sac[4], sx[4], mX[3], mX2[3];
        ::engine::math::QConj(S.uq, upc);
        ::engine::math::QMul(uq, upc, su);
        ::engine::math::QConj(sa, sac);
        ::engine::math::QMul(su, sac, sx);
        float aX = ::engine::math::QuatAngle(sx) * ::engine::math::kRadToDeg;
        const float aS = ::engine::math::QuatAngle(su) * ::engine::math::kRadToDeg;
        if (aS < aX) { aX = aS; sa[0] = sa[1] = sa[2] = 0.0f; sa[3] = 1.0f; ::engine::math::QConj(sa, sac); }
        for (int i = 0; i < 3; ++i) {
            mX[i] = (Up[i] - S.up[i]) - ma[i];
            mX2[i] = (Up[i] - S.up[i]) - rdl[i];
        }
        float mXl = ::engine::math::Length(mX);
        if (::engine::math::Length(mX2) < mXl) { mXl = ::engine::math::Length(mX2); std::memcpy(mX, mX2, 12); std::memcpy(ma, rdl, 12); }
        {
            const float mX3[3] = { Up[0]-S.up[0], Up[1]-S.up[1], Up[2]-S.up[2] };
            if (::engine::math::Length(mX3) < mXl) {
                mXl = ::engine::math::Length(mX3);
                std::memcpy(mX, mX3, 12);
                std::memset(ma, 0, 12);
            }
        }
        bool absR = aX > limOd, absP = mXl > limOm;

        if (authored) absR = absP = false;
        else if (absP && !engJump && !inExc && mXl < kInwardMax) {
            float a[3], b[3];
            for (int i = 0; i < 3; ++i) { a[i] = S.up[i] + ma[i] - root[i]; b[i] = Up[i] - root[i]; }
            const float al = ::engine::math::Length(a);
            const float along = al > 0.05f ? -(mX[0]*a[0] + mX[1]*a[1] + mX[2]*a[2]) / al : 0.0f;
            float shw[3];
            for (int i = 0; i < 3; ++i) shw[i] = S.dp[i] + ma[i];
            const bool clear = duel && absorb && aX <= 20.0f && LensClear(shw);
            if (clear && rok && ::engine::math::Length(b) < al - 0.10f && along > 0.7f * mXl) {
                engInEase = true;
            } else if (rok && ::engine::math::Length(b) < al - 0.10f && along > 0.7f * mXl) {
                absP = false;
                if (aX > 20.0f) absR = false;
            }
        }

        // excursion watch
        if (S.exc > 0) {
            ++S.excN;
            float bq[4], sb[4];
            ::engine::math::QConj(S.exq, bq);
            ::engine::math::QMul(Eq, bq, sb);
            ::engine::math::QNormalize(sb, 0.5f, 2.0f);
            float back[3];
            for (int i = 0; i < 3; ++i) back[i] = Ep[i] - S.exp_[i] - (root[i] - S.exroot[i]);
            if (::engine::math::QuatAngle(sb) * ::engine::math::kRadToDeg < 15.0f && ::engine::math::Length(back) < 0.5f) S.exc = 0;
            else if (--S.exc <= 0) S.exc = 0;
        }
        if (glitch && !S.exc) {
            std::memcpy(S.exp_, S.ep, 12); std::memcpy(S.exq, S.eq, 16); std::memcpy(S.exroot, S.root, 12);
            S.exc = 8; S.excN = 0;
        }

        if (absR || absP) {
            if (absorb) {
                if (absR) {
                    float R[4], t1[4], t2[4], ucq[4], Rn[4];
                    ::engine::math::RotVecToQuat(S.rr, R);
                    ::engine::math::QMul(sa, R, t1); ::engine::math::QMul(t1, S.uq, t2);
                    ::engine::math::QConj(uq, ucq); ::engine::math::QMul(t2, ucq, Rn);
                    ::engine::math::QNormalize(Rn, 0.5f, 2.0f);
                    ::engine::math::QuatToRotVec(Rn, S.rr);
                }
                if (absP) for (int i = 0; i < 3; ++i) S.rp[i] -= mX[i];
                if (glitch) S.hold = kHoldFrames;
                if (::engine::math::Length(S.rp) > 4.0f) { std::memset(S.rp, 0, 12); std::memset(S.vp, 0, 12); }
            }
        }

        if (engInEase)
            gNInEase.fetch_add(1, std::memory_order_relaxed);   // the lens eased the step in

        // cam-tp
        if (duel && absorb && !gTpOff) {
            const int32_t sq = gTpSeq.load();
            if (sq != S.tpseq) {
                S.tpseq = sq;
                for (int i = 0; i < 3; ++i) S.tpd[i] += gTp[i];
                S.tpn = 8;
            }
            if (S.tpn > 0) {
                --S.tpn;
                const float dl2 = S.tpd[0]*S.tpd[0] + S.tpd[1]*S.tpd[1] + S.tpd[2]*S.tpd[2];
                if (dl2 > 1e-6f) {
                    const float os[3] = { Up[0]-S.up[0], Up[1]-S.up[1], Up[2]-S.up[2] };
                    float f = (os[0]*S.tpd[0] + os[1]*S.tpd[1] + os[2]*S.tpd[2]) / dl2;
                    f = f < 0.0f ? 0.0f : f > 1.0f ? 1.0f : f;
                    if (f > 0.02f) for (int i = 0; i < 3; ++i) { const float a = S.tpd[i] * f; S.rp[i] -= a; S.tpd[i] -= a; }
                } else S.tpn = 0;
            } else std::memset(S.tpd, 0, 12);
        }

        // the residual eases back
        if (S.hold > 0) {
            --S.hold;
            std::memset(S.vp, 0, 12); std::memset(S.vr, 0, 12);
        } else {
            ::engine::math::SpringToZero(S.rr, S.vr, fdt, kOmega, kResRate);
            ::engine::math::SpringToZero(S.rp, S.vp, fdt, kOmega, kResMps);
        }
        if (!absorb) { std::memset(S.rr, 0, 12); std::memset(S.vr, 0, 12); std::memset(S.rp, 0, 12); std::memset(S.vp, 0, 12); }

        // final inward limit in a duel
        if (duel && rok && absorb) {
            float a[3], b[3], pw[3];
            for (int i = 0; i < 3; ++i) { a[i] = Up[i] + S.rp[i] - rin[i]; b[i] = S.dp[i] - S.rin[i]; pw[i] = rin[i] + b[i]; }
            const float la = ::engine::math::Length(a), lb = ::engine::math::Length(b);
            float lim = 6.0f * fdt;
            if (lim < 0.10f) lim = 0.10f;
            if (lb > 0.2f && la > 0.05f && la < lb - lim) {
                if (LensClear(pw)) {
                    const float f = (lb - lim) / la;
                    for (int i = 0; i < 3; ++i) S.rp[i] += a[i] * (f - 1.0f);
                }
            }
        }

        // publish the residual
        resPos[0] = S.rp[0]; resPos[1] = S.rp[1]; resPos[2] = S.rp[2];
        resRot[0] = S.rr[0]; resRot[1] = S.rr[1]; resRot[2] = S.rr[2];

        // the lens guard is the LAST stage: its correction is part of the displayed
        // position, so it is folded into the residual boot applies (shown = pos - residual).
        if (!g_clg.off && rok && inDuel) {
            ClgBodies();
            float U2[3] = { Up[0], Up[1], Up[2] };
            ClgFrame(U2, rawRoot, fdt > 0.0f ? fdt : 1.0f / 60.0f);
            for (int i = 0; i < 3; ++i) resPos[i] += Up[i] - U2[i];
        }

        // update the previous camera
        std::memcpy(S.ep, Ep, 12); std::memcpy(S.eq, Eq, 16);
        std::memcpy(S.tp, dp, 12); std::memcpy(S.tq, dq, 16);
        std::memcpy(S.root, root, 12);
        std::memcpy(S.up, Up, 12); std::memcpy(S.uq, Uq, 16);
        std::memcpy(S.dp, Up, 12); std::memcpy(S.dq, Uq, 16);
        std::memcpy(S.rin, rin, 12);
        S.src = cs;

        if (duel) gSumAt = static_cast<uint64_t>(now * 1000.0);
    }

    void Reset()
    {
        for (auto& v : gS) v = View{};
        gTp[0] = gTp[1] = gTp[2] = 0;
        gTpSeq = 0; gTpN = 0;
        gSumAt = 0;
        g_clg = Clg{};
        Cam2Reset();
    }

} // namespace gameplay::melee_camcont
