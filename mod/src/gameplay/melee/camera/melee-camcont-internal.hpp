#pragma once

#include "gameplay/melee/camera/melee-camcont.hpp"

#include "engine/core/math.hpp"
#include "sid/sid.hpp"
#include "engine/core/time/frame.hpp"

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>

// Shared between the melee-camcont TUs. The public surface is
// melee-camcont.hpp; this is the private seam: the pure camera math, the
// per-view / per-source state and the helpers one TU calls in another.
namespace gameplay::melee_camcont {

    // ---- event kinds (ext CCG_E_*) ------------------------------------------------
    enum EvKind {
        kEvOurRot = 1, kEvOurPos, kEvEngRot, kEvEngPos, kEvInPass, kEvCutPass, kEvExcur,
        kEvDisp, kEvReset, kEvInEase, kEvWall,
    };

    // ---- state -------------------------------------------------------------------
    // camera sources (ext ccg_src): what changed on this frame
    struct Src {
        uint8_t path = 0, xon = 0, auth = 0, ho = 0, gdn = 0, ehb = 0, spok = 0, out = 0;
        float xw = 0, sw = 0, yw = 0, pw = 0;
    };

    struct View {
        int ok = 0, hold = 0, exc = 0, excN = 0, tpn = 0;
        double t = 0.0;
        float ep[3] = {}, eq[4] = {0,0,0,1}, tp[3] = {}, tq[4] = {0,0,0,1}, up[3] = {}, uq[4] = {0,0,0,1};
        float root[3] = {}, rp[3] = {}, vp[3] = {}, rr[3] = {}, vr[3] = {};
        float dp[3] = {}, dq[4] = {0,0,0,1}, exp_[3] = {}, exq[4] = {0,0,0,1}, exroot[3] = {};
        float tpd[3] = {}, rin[3] = {};
        int32_t tpseq = 0;
        Src src;
    };
    inline View gS[2];

    // 30 s metrics (render thread accumulates; tearing is harmless).
    inline std::atomic<float> gDispDeg{0}, gDispM{0}, gRawDeg{0}, gRawM{0}, gResDeg{0}, gResM{0};
    inline std::atomic<uint32_t> gNFrames{0}, gNDisp{0}, gNRaw{0}, gNOurR{0}, gNOurP{0}, gNEngR{0}, gNEngP{0},
        gNIn{0}, gNCut{0}, gNExc{0}, gNHold{0}, gNInEase{0}, gNWall{0};
    inline uint64_t gSumAt = 0;

    // cam-tp: the own-body teleport the camera must follow smoothly.
    inline float gTp[3] = {};
    inline std::atomic<int32_t> gTpSeq{0};
    inline std::atomic<uint32_t> gTpN{0};
    inline bool gTpOff = false;

    inline double NowS() { const double m = engine::frame::NowMs(); return m > 0.0 ? m / 1000.0 : 0.0; }

    // the lens guard (melee-camcont-clg.cpp)
    inline constexpr float kClgR = 0.20f, kClgStart = 0.30f, kClgMin = 0.35f;
    inline constexpr float kClgTauIn = 0.06f, kClgOutMps = 1.0f;
    inline constexpr float kClgBodyExt = 0.45f, kClgBodyMax = 0.45f;
    inline constexpr float kClgBodyR = 0.37f, kClgHeadR = 0.29f;
    inline constexpr int   kClgNr = 5;

    struct Clg {
        bool     on = false, off = false, bg = true, pok = false;
        float    clear = 9.0f;
        uint64_t clearMs = 0;
        float    px = 0, py = 0, pz = 0;
        float    red = 0, sh = 0, bo = 0;
        Vector2  sdir{ 1.0f, 0.0f };
        uint64_t job[kClgNr] = {};
        Vector3  cs[kClgNr] = {}, ce[kClgNr] = {}, dir = {};
        int      njob = 0;
        Vector3  in = {};
        uint64_t inSeq = 0, kickSeq = 0;
        bool     bodOk = false;
        Vector3  bod[4] = {};   // root, pelvis, chest, head of our body
    };
    inline Clg g_clg;

    // ---- cross-TU helpers --------------------------------------------------------
    // melee-camcont-src.cpp
    bool  XcamOn();
    bool  XcamAuthored();
    bool  XcamOut();
    float XcamW();
    float SpmW();
    float SpmYw();
    float PcamW();
    bool  FcamOn();
    bool  SpmPivot(float* x, float* z);
    float SpmBmax();
    void  Snap(Src& s, const float* loc, const void* r);
    bool  LensClear(const float* w);
    bool  RootPos(float p[3]);
    void  RollClamp(float q[4]);
    bool  ExecShown();

    // melee-camcont-cam2.cpp
    void  Cam2Frame(float Up[3], float Uq[4], const float root[3], bool rok, float dt);
    void  Cam2Reset();

    // melee-camcont-clg.cpp
    float SegDist(const float p[3], const float a[3], const float b[3]);
    void  ClgFrame(float U[3], const float rootRaw[3], float dt);
    void  ClgBodies();

} // namespace gameplay::melee_camcont
