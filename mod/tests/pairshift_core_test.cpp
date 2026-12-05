// Standalone C++17 test for the pure paired-move anti-wall shift (pairshift-core.hpp).

#include "net/anim/pairshift-core.hpp"

#include <cmath>
#include <cstdio>

namespace core = net::anim::pairshift::core;

namespace {
    int g_fails = 0;
    void Check(bool ok, const char* what)
    {
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
        if (!ok) ++g_fails;
    }
    bool Near(float a, float b, float eps = 1e-3f) { return std::fabs(a - b) < eps; }
}

int main()
{
    Check(core::kKeys == 6 && core::kPoints == 10 && core::kRays == 8 && core::kHits == 256,
          "PWS_NK / PWS_NP / PWS_RAYS / PWS_NH");
    Check(core::kRPlan == 0.40f && core::kRVer == 0.32f && core::kMax == 1.0f && core::kReach == 0.95f,
          "PWS_R_PLAN / PWS_R_VER / PWS_MAX / PWS_REACH");
    Check(core::kStep == 0.10f && core::kRounds == 3 && core::kSlots == 8, "PWS_STEP / 3 rounds / 8 slots");

    // key hash
    Check(core::Fnv64("") == 14695981039346656037ull, "FNV basis");
    Check(core::Key("a", "b") == core::Fnv64("a") * 31ull + core::Fnv64("b"), "pws_key att*31+vic");

    // pws_add dedupe / merge
    core::Points q;
    const float p0[3] = { 0, 0, 0 }, near[3] = { 0.1f, 0.1f, 0.1f }, far[3] = { 5, 0, 0 };
    Check(core::Add(q, p0) == 0 && q.n == 1, "first point");
    Check(core::Add(q, near) == 0 && q.n == 1, "dedupe within 0.25 / 0.6");
    Check(core::Add(q, far) == 1 && q.n == 2, "append distinct");

    // clearance + solve: a single obstacle on the path -> shifted clear
    core::Points k;
    for (int kk = 0; kk < core::kKeys; ++kk) {
        k.idx[kk][0] = 0; k.idx[kk][1] = -1;
    }
    k.p[0][0] = 0; k.p[0][1] = 0; k.p[0][2] = 0; k.n = 1;
    core::Hits hits; hits.n = 1; hits.h[0][0] = 0; hits.h[0][1] = 0;
    // open ground, no obstacles: solved with zero shift
    core::Hits none;
    core::Shift s0 = core::Solve(k, none, false);
    Check(s0.solved, "no obstacles -> solved");
    Check(Near(s0.S[0][0], 0) && Near(s0.S[0][1], 0) && Near(s0.S[5][0], 0), "no obstacles -> zero shift");
    Check(core::Violates(k, none, s0.S) == 0, "clear profile doesn't violate");

    // obstacle on top of the path: DP finds a shift that clears kRPlan
    core::Shift s1 = core::Solve(k, hits, false);
    bool clearAll = true;
    if (s1.solved) {
        const float zero[2] = { 0, 0 };
        // each key shifted must be >= kRPlan from obstacle
        for (int kk = 0; kk < core::kKeys; ++kk) {
            float sh[2] = { s1.S[kk][0], s1.S[kk][1] };
            float dx = k.p[0][0] + sh[0] - 0, dz = k.p[0][2] + sh[1] - 0;
            if (std::sqrt(dx * dx + dz * dz) < core::kRPlan - 1e-3f) clearAll = false;
        }
        (void)zero;
    } else clearAll = false;
    Check(clearAll, "obstacle -> a shift clears kRPlan");
    Check(!core::Violates(k, hits, s1.S), "shifted path verifies against kRVer");

    // shifted copy
    float S[core::kKeys][2] = {};
    S[0][0] = 0.2f; S[0][1] = 0.1f;
    core::Points v = core::Shifted(k, S);
    Check(Near(v.p[v.idx[0][0]][0], 0.2f) && Near(v.p[v.idx[0][0]][2], 0.1f), "shifted point +S_k");

    // Catmull-Rom endpoints
    float S2[core::kKeys][2] = {};
    S2[0][0] = 0; S2[core::kKeys - 1][0] = 1;
    float out[2];
    core::Sample(S2, 0.0f, out); Check(Near(out[0], 0), "sample t=0");
    core::Sample(S2, 1.0f, out); Check(Near(out[0], 1), "sample t=1");

    // dynamic detection
    float S3[core::kKeys][2] = {};
    Check(!core::Dynamic(S3), "all equal -> no dyn");
    S3[3][0] = 0.01f; Check(!core::Dynamic(S3), "<=0.02 -> no dyn");
    S3[3][0] = 0.1f;  Check(core::Dynamic(S3), "key differs -> dyn");

    // wall classification + forward
    Check(core::WallPair("x-wall", "y"), "wall in att name");
    Check(core::WallPair("x", "wall-y"), "wall in vic name");
    Check(!core::WallPair("x", "y"), "no wall");
    float fwd[2], tan[2];
    const float quat[4] = { 0, 0, 0, 1 };   // identity
    Check(core::WallForward(quat, fwd, tan) && Near(fwd[1], 1.0f) && Near(tan[0], 1.0f), "identity forward +Z");
    const float qbad[4] = { 0.70710678f, 0, 0, 0.70710678f }; // pitched 90 deg: no horizontal forward
    Check(!core::WallForward(qbad, fwd, tan), "degenerate quaternion -> wall off");

    if (g_fails == 0) std::printf("pairshift: all pass\n");
    return g_fails ? 1 : 0;
}
