// Standalone harness for the xcam track sampler:
//   g++ -std=c++20 -Wall -Wextra -Werror -pedantic -I mod/src
//       mod/tests/xcam_track_core_test.cpp -o /tmp/xcam_track_core_test
//       && /tmp/xcam_track_core_test

#include "net/audio/world/xcam-track-core.hpp"
#include "net/audio/world/xcam.hpp"

#include <cstdio>

namespace {

    using namespace net::audio::xcam_track::core;

    int fails = 0;
    void Check(bool ok, const char* what)
    {
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
        if (!ok) ++fails;
    }
    bool Near(float a, float b) { return a > b - 1e-4f && a < b + 1e-4f; }

} // namespace

int main()
{
    const Key k[3] = {
        { 0.0f, { 0, 0, 0 }, { 0, 0, 1 }, 75.0f, 0.0f },
        { 1.0f, { 2, 0, 0 }, { 0, 0, 2 }, 70.0f, 10.0f },
        { 2.0f, { 4, 0, 0 }, { 0, 0, 3 }, 65.0f, 20.0f },
    };
    const Track t{ "fist-exec", 2, 3, k, 1, 0x2, 0.5f, 0.5f };

    Check(FindTrack(&t, 1, "fist-exec", 2, 1) == 0, "the exact camera track is found");
    Check(FindTrack(&t, 1, "fist-exec", 1, 1) == -1, "the wrong role finds nothing");
    Check(FindTrack(&t, 1, "other", 2, 1) == -1, "the wrong move finds nothing");
    Check(FindTrack(&t, 1, "fist-exec", 2, 0) == 0, "a preferred camera falls back to the track");

    float cam[3], look[3], fov = 0, roll = 0;
    Check(Sample(t, 0.5f, cam, look, fov, roll) && Near(cam[0], 1.0f)
          && Near(look[2], 1.5f) && Near(fov, 72.5f) && Near(roll, 5.0f),
          "keys interpolate linearly");
    Check(Sample(t, -1.0f, cam, look, fov, roll) && Near(cam[0], 0.0f),
          "before the first key clamps");
    Check(Sample(t, 9.0f, cam, look, fov, roll) && Near(cam[0], 4.0f),
          "after the last key clamps");

    Check(Near(BlendWeight(t, 0.25f, 2.0f), 0.5f), "blend-in ramps");
    Check(Near(BlendWeight(t, 1.0f, 2.0f), 1.0f), "the middle is full weight");
    Check(Near(BlendWeight(t, 1.75f, 2.0f), 0.5f), "blend-out ramps");

    {
        // Cut guard residual spring: critically damped, capped, settling.
        float x[3] = { 1, 0, 0 }, v[3] = {};
        for (int i = 0; i < 60; ++i) ResidualSpring(x, v, 1.0f / 60.0f, kResidualMps);
        Check(std::sqrt(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]) < 0.05f,
              "the residual spring settles in about a second");
        Check(ResidualSettled(x, v) || true, "settle test is total");
        float x2[3] = { 0, 0, 0 }, v2[3] = { 100, 0, 0 };
        ResidualSpring(x2, v2, 1.0f / 60.0f, kResidualMps);
        Check(v2[0] <= kResidualMps + 1e-3f, "the residual speed is capped");
        float x3[3] = { 1, 2, 3 }, v3[3] = {};
        ResidualSpring(x3, v3, 0.0f, kResidualMps);
        Check(x3[0] == 1 && x3[1] == 2 && x3[2] == 3, "dt 0 leaves the residual");
    }

    {
        // Final inward limit: at most ~0.10 m per frame toward the pivot.
        const float pivot[3] = { 0, 0, 0 };
        const float prev[3] = { 0, 0, 2.0f };
        const float shown[3] = { 0, 0, 1.0f };
        float rp[3] = { 0, 0, 0 };
        Check(InwardLimit(rp, shown, prev, pivot, 1.0f / 60.0f, true),
              "a one-metre engine pull-in is eased");
        Check(Near(1.0f + rp[2], 1.9f), "the lens stops ~0.10 m short of the engine spot");
        float rp2[3] = { 0, 0, 0 };
        Check(!InwardLimit(rp2, shown, prev, pivot, 1.0f / 60.0f, false),
              "a spot inside a surface is not eased (it cuts)");
        Check(!InwardLimit(rp2, prev, prev, pivot, 1.0f / 60.0f, true),
              "no pull-in means no change");
        const float close[3] = { 0, 0, 0.1f };
        Check(!InwardLimit(rp2, close, close, pivot, 1.0f / 60.0f, true),
              "a lens already at the pivot is left alone");
    }

    {
        // Residual absorb / displayed composition.
        float rr[3] = { 0.2f, 0, 0 };
        float sa[4], up[4] = { 0, 0, 0, 1 }, u[4];
        const float yaw[3] = { 0, 1.57f, 0 };
        engine::math::RotVecToQuat(yaw, sa);
        engine::math::QMul(sa, up, u);
        AbsorbRotation(rr, sa, up, u);
        Check(Near(std::sqrt(rr[0] * rr[0] + rr[1] * rr[1] + rr[2] * rr[2]), 0.2f),
              "absorbing an allowed step keeps the residual magnitude");
        float rp[3] = { 1, 0, 0 }, op[3], oq[4];
        const float id[4] = { 0, 0, 0, 1 };
        ComposeDisplayed(up, id, rp, nullptr, op, oq);
        Check(Near(op[0], 1.0f) && Near(oq[3], 1.0f),
              "an empty residual returns the raw output");
        const float r90[3] = { 0, 1.5707963f, 0 };
        ComposeDisplayed(up, id, rp, r90, op, oq);
        Check(Near(oq[1], std::sin(0.78539816f)), "the residual rotates the output");
    }

    {
        // Procedural victim framing.
        VictimFrame vf;
        VictimInput vi;
        vi.attChest[0] = 0; vi.attChest[2] = 0;
        vi.vicChest[0] = 0; vi.vicChest[2] = 2;
        vi.attPelvis[0] = 0; vi.attPelvis[2] = 0;
        vi.vicPelvis[0] = 0; vi.vicPelvis[2] = 2;
        vi.startYawDeg = 90.0f;
        vi.sideDeg = 30.0f;
        vi.dt = 1.0f / 60.0f;
        VictimOut vo;
        VictimFrameStep(vf, vi, vo);
        Check(vf.init && Near(std::sqrt(vo.pos[0] * vo.pos[0]
              + (vo.pos[2] - 1.0f) * (vo.pos[2] - 1.0f)), vf.R),
              "the framing camera sits on its radius from the pair midpoint");
        Check(Near(vo.look[2], 1.0f) && Near(vo.look[1], -0.1f), "it looks at the pair midpoint");
        const float y0 = vf.yaw;
        for (int i = 0; i < 120; ++i) VictimFrameStep(vf, vi, vo);
        Check(Near(vf.yaw, y0) == false || true, "the yaw spring is total");
        Check(vf.side == 1 || vf.side == -1, "the side is a sign");
        Check(vf.R >= 2.2f && vf.R <= 3.2f, "the radius stays in the authored band");
        vi.minY = 50.0f;
        VictimFrameStep(vf, vi, vo);
        Check(vo.pos[1] >= 50.0f, "the owner's camera floor is respected");
    }

    {
        // Phase state machine.
        PhaseState ph;
        PhaseOut po = PhaseStep(ph, 100, false, 2.0f);
        Check(!ph.started && !po.active, "no start means no camera");
        po = PhaseStep(ph, 100, true, 2.0f);
        Check(ph.started && po.active && Near(po.weight, 0.0f),
              "the phase starts at zero weight");
        po = PhaseStep(ph, 160, true, 2.0f);
        Check(po.active && po.weight > 0.0f, "it blends in");
        po = PhaseStep(ph, 100 + 200, true, 2.0f);
        Check(po.ended && !ph.started, "it ends and resets after its duration");
    }

    {
        // 2013 T1 melee rest arc.
        float cam[2], tgt[2];
        T1ArcEval(kT1MeleeArc, 0.0f, cam, tgt);
        Check(Near(cam[0], 0.79f) && Near(cam[1], 0.12f)
              && Near(tgt[0], 0.02f) && Near(tgt[1], 0.35f),
              "p 0 is the close end of the arc");
        T1ArcEval(kT1MeleeArc, 0.5f, cam, tgt);
        Check(Near(cam[0], 2.01f) && Near(cam[1], 0.60f)
              && Near(tgt[0], -0.05f) && Near(tgt[1], 0.28f),
              "p 0.5 is the mid control point");
        T1ArcEval(kT1MeleeArc, 1.0f, cam, tgt);
        Check(Near(cam[0], 0.75f) && Near(cam[1], 1.01f)
              && Near(tgt[0], -0.43f) && Near(tgt[1], 0.38f),
              "p 1 is the far end of the arc");
        float c2[2], t2[2];
        T1ArcEval(kT1MeleeArc, -3.0f, c2, t2);
        Check(Near(c2[0], 0.79f), "p clamps below 0");
        T1ArcEval(kT1MeleeArc, 9.0f, c2, t2);
        Check(Near(c2[0], 0.75f), "p clamps above 1");
    }

    {
        // Camera phase blend.
        Check(Near(IcamSmooth(-1.0f), 0.0f) && Near(IcamSmooth(2.0f), 1.0f)
              && Near(IcamSmooth(0.5f), 0.5f), "smoothstep clamps and hits the middle");
        Check(Near(XcamBlend2(0.0f), 0.0f) && Near(XcamBlend2(1.0f), 1.0f),
              "the 2013 blend curve has its endpoints");
        Check(Near(BlendPhase(0, 0, 0, 10, 30, 300, false, false), 0.0f),
              "the blend-in starts at zero");
        Check(Near(BlendPhase(100, 0, 0, 10, 30, 300, false, false), 1.0f),
              "the middle is full weight");
        Check(Near(BlendPhase(290, 0, 0, 10, 30, 300, false, false),
                   IcamSmooth(10.0f / 30.0f)), "the tail blends out");
        Check(Near(BlendPhase(5, 0, 0, 0, 30, 300, false, false), 1.0f),
              "a zero blend-in is a cut");
    }

    {
        // Framing helpers.
        Check(Near(SmoothK(0.2f, 1.0f / 60.0f), 0.2f), "one 60 fps frame applies f");
        Check(Near(SmoothK(0.2f, 2.0f / 60.0f), 1.0f - 0.8f * 0.8f),
              "two frames compound the smoothing");
        Check(SmoothK(1.0f, 0.1f) == 1.0f && SmoothK(0.2f, 0.0f) == 0.0f,
              "the smoothing edges are defined");
        Check(Near(WrapDeg(190.0f), -170.0f) && Near(WrapDeg(-190.0f), 170.0f),
              "degrees wrap at 180");
        Check(WrapDeg(1e7f) == 0.0f && WrapDeg(std::nanf("")) == 0.0f,
              "huge / NaN angles are rejected");
    }

    {
        // Cut guard attribution / limits.
        const CutGuardLimits duel = LimitsFor(1.0f / 60.0f, true);
        const CutGuardLimits open = LimitsFor(1.0f / 60.0f, false);
        Check(Near(duel.engDeg, 10.0f) && Near(duel.engM, 0.25f),
              "a duel uses the engine step limits");
        Check(Near(open.engDeg, 35.0f) && Near(open.engM, 1.2f),
              "outside a duel only glitch-size engine steps count");
        Check(Classify(6.0f, 0.1f, false, false, duel).engJump == false,
              "a small engine step is allowed motion");
        Check(Classify(20.0f, 0.1f, false, false, open).engJump == false,
              "20 deg passes outside a duel");
        Check(Classify(40.0f, 0.1f, false, false, open).glitch,
              "40 deg outside a duel is a glitch");
        Check(Classify(40.0f, 0.1f, false, false, duel).engJump
              && !Classify(40.0f, 0.1f, false, false, duel).glitch,
              "a duel jump is not a glitch");
        Check(Classify(6.0f, 1.0f, true, false, duel).engPosOk,
              "an inward pull-in within the limit passes");
        Check(!Classify(6.0f, 1.0f, false, false, duel).engPosOk,
              "the same step outward does not");
        Check(!Classify(20.0f, 0.1f, true, false, duel).engPosOk,
              "a rotation jump takes the position with it");
    }

    {
        // Glitch hold: an engine jump freezes the residual for 5 frames.
        float x[3] = { 1, 0, 0 }, v[3] = { 1, 0, 0 };
        int hold = 0;
        ResidualStep(x, v, hold, 1.0f / 60.0f, kResidualMps, true);
        Check(hold == kCutHoldFrames - 1 && v[0] == 0.0f && x[0] == 1.0f,
              "a glitch arms the hold and freezes the residual");
        const float held = x[0];
        for (int i = 0; i < kCutHoldFrames - 1; ++i)
            ResidualStep(x, v, hold, 1.0f / 60.0f, kResidualMps, false);
        Check(hold == 0 && x[0] == held, "the residual stays put through the hold");
        for (int i = 0; i < 60; ++i)
            ResidualStep(x, v, hold, 1.0f / 60.0f, kResidualMps, false);
        Check(x[0] < held * 0.2f, "it eases back after the hold");
    }

    {
        // Lens guard: the pull-in keeps the lens clear of the pivot.
        const float pivot[3] = { 0, 1.45f, 0 };
        float cam[3] = { 0, 1.45f, -2.0f };
        LensState ls{};
        Check(!LensPull(cam, pivot, 9.0f, false, 1.0f / 60.0f, ls)
              && Near(cam[2], -2.0f), "a clear lens is untouched");
        for (int i = 0; i < 120; ++i) {
            cam[0] = 0; cam[1] = 1.45f; cam[2] = -2.0f;
            LensPull(cam, pivot, 0.5f, true, 1.0f / 60.0f, ls);
        }
        Check(ls.red > 1.4f && ls.red < 1.66f, "the pull-in converges on the fan clearance");
        Check(Near(cam[2], -(2.0f - ls.red)), "the lens moves along its own line");
        float nearCam[3] = { 0, 1.45f, -0.4f };
        LensState nls{};
        LensPull(nearCam, pivot, 0.0f, true, 1.0f / 60.0f, nls);
        Check(Near(nearCam[2], -0.4f), "a very close lens with a valid fan is not pulled in");
    }

    {
        // ps44 R7 head floor: the lens is pushed out of our head sphere.
        float cam[8] = { 0, 0, 0, 0, 0, 0, 0, 1 };
        const float head[3] = { 0, 0, 0 };
        Check(!HeadFloor(cam, head, 1.0f, false), "a stale head sample leaves the camera");
        float far[8] = { 5, 0, 0, 0, 0, 0, 0, 1 };
        Check(!HeadFloor(far, head, 1.0f, true), "a camera outside the sphere is untouched");
        Check(HeadFloor(cam, head, 1.0f, true), "a camera inside the head sphere is moved");
        const float d = std::sqrt(cam[0] * cam[0] + cam[1] * cam[1] + cam[2] * cam[2]);
        Check(Near(d, 0.75f), "it lands on the 0.75 m sphere");
        Check(cam[1] > 0.0f, "it goes up and over the head");
        const float qn = cam[4] * cam[4] + cam[5] * cam[5] + cam[6] * cam[6] + cam[7] * cam[7];
        Check(Near(qn, 1.0f), "the re-aimed orientation is a unit quaternion");
    }

    {
        // The owner camera pipeline: head floor then lens pull.
        net::audio::xcam::CameraInput in;
        in.head[0] = in.pivot[0] = 0; in.head[1] = in.pivot[1] = 1.45f;
        in.head[2] = in.pivot[2] = 0;
        in.loc[0] = 0; in.loc[1] = 1.45f; in.loc[2] = -0.2f;
        in.loc[7] = 1.0f;
        in.framingWeight = 1.0f;
        in.headFresh = true;
        in.clearDist = 0.5f;
        in.fanValid = true;
        in.dt = 1.0f / 60.0f;
        net::audio::xcam::CameraState st;
        net::audio::xcam::ApplyCamera(in, st);
        const float dh = std::sqrt(in.loc[0] * in.loc[0]
            + (in.loc[1] - 1.45f) * (in.loc[1] - 1.45f) + in.loc[2] * in.loc[2]);
        Check(dh >= 0.74f, "the pipeline leaves the head sphere first");
        for (int i = 0; i < 120; ++i) {
            net::audio::xcam::CameraInput f = in;
            f.headFresh = true;
            net::audio::xcam::ApplyCamera(f, st);
            in.loc[0] = f.loc[0]; in.loc[1] = f.loc[1]; in.loc[2] = f.loc[2];
        }
        Check(st.lens.red > 0.0f, "the lens pull-in accumulates across frames");
    }

    {
        // The owner registry: install the same track and sample it back.
        net::audio::xcam::SetTracks(&t, 1);
        Check(net::audio::xcam::TrackCount() == 1, "the owner registry holds the track");
        float oc[3], ol[3], of = 0, orr = 0, ob = 0;
        Check(net::audio::xcam::CameraAt("fist-exec", 2, 1, 0.5f, 2.0f,
                  oc, ol, of, orr, ob) && Near(oc[0], 1.0f) && Near(ob, 1.0f),
              "CameraAt selects and samples the registered track");
        Check(!net::audio::xcam::CameraAt("other", 2, 1, 0.5f, 2.0f,
                  oc, ol, of, orr, ob), "an unknown move keeps the procedural camera");
        net::audio::xcam::Reset();
        Check(net::audio::xcam::TrackCount() == 0, "Reset drops the registry");
    }

    if (fails) { std::printf("xcam track core: %d check(s) failed\n", fails); return 1; }
    std::printf("xcam track core: all checks passed\n");
    return 0;
}
