// The camera-write owner: publishes the correction inputs from the game thread
// and applies them to the final render camera on the render thread.

#include "net/audio/world/xcam.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/script/world/raycast.hpp"
#include "net/anim/paired.hpp"

#include <atomic>
#include <cstring>
#include <cmath>
#include <cstring>

namespace net::audio::xcam {

namespace {

    // The camera inputs the game thread publishes to the render-thread filter.
    struct CameraIn {
        float head[3]{};
        float pivot[3]{};
        float weight = 0.0f;
        float clear = 9.0f;
        float dt = 0.0f;
        float framePos[3]{};
        float frameLook[3]{};
        bool  useFrame = false;
        bool  fresh = false, fanValid = false, valid = false;
    };
    std::atomic<uint32_t> g_camSeq{ 0 };
    CameraIn              g_camIn{};
    xcam_track::core::LensState g_lens;   // render thread only

    bool WriteOn()
    {
        return engine::flag::Present("t2r-xcam-write.txt", 120);
    }

    // Render-thread cut guard: absorb an engine camera jump, hold, then ease
    // the residual back (the residual spring + hold ported in the core).
    struct GuardState {
        bool  have = false;
        float ep[3]{}, eq[4]{ 0, 0, 0, 1 };
        float rr[3]{}, vr[3]{}, rp[3]{}, vp[3]{};
        float dpPrev[3]{};
        int   hold = 0;
    };
    GuardState g_guard;

    void RunCutGuard(float loc[8], const CameraIn& c)
    {
        const float ep[3] = { loc[0], loc[1], loc[2] };
        const float eq[4] = { loc[4], loc[5], loc[6], loc[7] };
        if (!g_guard.have) {
            std::memcpy(g_guard.ep, ep, sizeof ep);
            std::memcpy(g_guard.eq, eq, sizeof eq);
            g_guard.have = true;
            return;
        }
        float eqc[4], se[4];
        ::engine::math::QConj(g_guard.eq, eqc);
        ::engine::math::QMul(eq, eqc, se);
        if (!::engine::math::QNormalize(se)) return;
        const float aE = 2.0f * std::acos(std::fmin(1.0f, std::fabs(se[3])))
            * ::engine::math::kRadToDeg;
        float de[3];
        for (int i = 0; i < 3; ++i) de[i] = ep[i] - g_guard.ep[i];
        const float mE = std::sqrt(de[0] * de[0] + de[1] * de[1] + de[2] * de[2]);
        const auto lim = xcam_track::core::LimitsFor(c.dt, c.weight > 0.5f);
        const auto cl = xcam_track::core::Classify(aE, mE, false, false, lim);
        if (cl.glitch) {
            float R[4], Rn[4];
            ::engine::math::RotVecToQuat(g_guard.rr, R);
            ::engine::math::QMul(se, R, Rn);
            if (::engine::math::QNormalize(Rn))
                ::engine::math::QuatToRotVec(Rn, g_guard.rr);
            for (int i = 0; i < 3; ++i) g_guard.rp[i] += de[i];
            g_guard.hold = xcam_track::core::kCutHoldFrames;
        }
        if (g_guard.hold > 0) {
            --g_guard.hold;
            for (int i = 0; i < 3; ++i) g_guard.vr[i] = g_guard.vp[i] = 0.0f;
        } else {
            xcam_track::core::ResidualSpring(g_guard.rr, g_guard.vr, c.dt,
                                             xcam_track::core::kResidualRate);
            xcam_track::core::ResidualSpring(g_guard.rp, g_guard.vp, c.dt,
                                             xcam_track::core::kResidualMps);
            xcam_track::core::ResidualSettled(g_guard.rr, g_guard.vr);
            xcam_track::core::ResidualSettled(g_guard.rp, g_guard.vp);
        }
        // Final inward limit: never let the eased pull-in go further in than the
        // engine camera by more than the per-frame cap, unless the spot is in a wall.
        {
            const float shown[3] = { ep[0] + g_guard.rp[0], ep[1] + g_guard.rp[1],
                                     ep[2] + g_guard.rp[2] };
            const float sx = shown[0] - c.pivot[0], sy = shown[1] - c.pivot[1],
                        sz = shown[2] - c.pivot[2];
            const float sd = std::sqrt(sx * sx + sy * sy + sz * sz);
            const bool wantedClear = !c.fanValid || c.clear >= sd;
            xcam_track::core::InwardLimit(g_guard.rp, ep, g_guard.dpPrev,
                                          c.pivot, c.dt, wantedClear);
        }
        float op[3], oq[4];
        xcam_track::core::ComposeDisplayed(ep, eq, g_guard.rp, g_guard.rr, op, oq);
        std::memcpy(g_guard.dpPrev, op, sizeof op);
        std::memcpy(g_guard.ep, ep, sizeof ep);
        std::memcpy(g_guard.eq, eq, sizeof eq);
        for (int i = 0; i < 3; ++i) loc[i] = op[i];
        for (int i = 0; i < 4; ++i) loc[4 + i] = oq[i];
    }

    void CameraFilter(float loc[8], void*)
    {
        if (!WriteOn()) return;
        CameraIn c;
        for (int tries = 0; tries < 4; ++tries) {
            const uint32_t s0 = g_camSeq.load(std::memory_order_acquire);
            if (s0 & 1) continue;
            c = g_camIn;
            if (s0 == g_camSeq.load(std::memory_order_acquire)) break;
        }
        if (!c.valid) return;
        RunCutGuard(loc, c);
        CameraInput io;
        std::memcpy(io.loc, loc, sizeof io.loc);
        std::memcpy(io.head, c.head, sizeof io.head);
        std::memcpy(io.pivot, c.pivot, sizeof io.pivot);
        io.framingWeight = c.weight;
        io.headFresh = c.fresh;
        io.clearDist = c.clear;
        io.fanValid = c.fanValid;
        io.dt = c.dt;
        CameraState st;
        st.lens = g_lens;
        ApplyCamera(io, st);
        g_lens = st.lens;
        std::memcpy(loc, io.loc, sizeof io.loc);
    }

} // namespace

void CameraTick(uint64_t nowMs)
{
    CameraIn c;
    static uint64_t lastMs = 0;
    // The collision fan: one async static-world ray from the pivot to the
    // camera, read a frame later (the lens pull's `clear` answer).
    static uint64_t s_ray = 0;
    static float    s_rayDist = 0.0f;
    // The procedural victim framing (its own spring state across frames).
    static xcam_track::core::VictimFrame s_vf;
    static uint32_t s_vfUid = 0;
    static xcam_track::core::PhaseState s_phase;
    const uint64_t now = nowMs ? nowMs : engine::frame::Ms();
    c.dt = lastMs && now >= lastMs && now - lastMs < 250
        ? static_cast<float>(now - lastMs) / 1000.0f : 0.0f;
    lastMs = now;
    if (!WriteOn()) { c.valid = false; }
    else if (!net::anim::paired::Active()) { c.valid = false; }
    else {
        float w[8];
        if (engine::object::LocalPlayerWorld(w)) {
            c.pivot[0] = w[0]; c.pivot[1] = w[1] + 1.45f; c.pivot[2] = w[2];
            if (engine::object::JointLocator(SID("player"), "headb", c.head, nullptr)) {
                const auto& ps = net::anim::paired::Get();
                const float pairDur = ps.attDur > ps.vicDur ? ps.attDur : ps.vicDur;
                const auto ph = xcam_track::core::PhaseStep(s_phase,
                    engine::frame::Count(), true, pairDur);
                c.weight = ph.weight;
                c.fresh = true;
                c.valid = ph.active && ph.weight > 0.001f;

                // Procedural victim framing, when the pair's two bodies
                // resolve. Authored tracks would take priority here.
                if (ps.uid != s_vfUid) { s_vfUid = ps.uid; s_vf = xcam_track::core::VictimFrame{}; }
                const bool iAmAtt = ps.role == 1;
                const StringId64 att = iAmAtt ? SID("player")
                    : static_cast<StringId64>(ps.entAtt);
                const StringId64 vic = iAmAtt ? static_cast<StringId64>(ps.entVic)
                    : SID("player");
                float ac[3], vc[3], ap[3], vp[3], wj[8];
                bool ok = att && vic
                    && engine::object::JointLocator(att, "spined", ac, nullptr)
                    && engine::object::JointLocator(vic, "spined", vc, nullptr)
                    && engine::object::EntityWorld(att, wj);
                if (ok) { std::memcpy(ap, wj, sizeof ap); ok = engine::object::EntityWorld(vic, wj); }
                if (ok) { std::memcpy(vp, wj, sizeof vp); }
                if (ok) {
                    xcam_track::core::VictimInput vi;
                    std::memcpy(vi.attChest, ac, sizeof ac);
                    std::memcpy(vi.vicChest, vc, sizeof vc);
                    std::memcpy(vi.attPelvis, ap, sizeof ap);
                    std::memcpy(vi.vicPelvis, vp, sizeof vp);
                    vi.dt = c.dt;
                    vi.t = static_cast<float>(net::anim::paired::Ms()) / 1000.0f;
                    float rp[3], rf[3];
                    if (engine::render_camera::Get(rp, rf))
                        vi.startYawDeg = std::atan2(rf[0], rf[2]) *
                            ::engine::math::kRadToDeg;
                    vi.sideDeg = 30.0f;
                    const float gy = ap[1] < vp[1] ? ap[1] : vp[1];
                    float ac2[2], at2[2];
                    xcam_track::core::T1ArcEval(xcam_track::core::kT1MeleeArc,
                        xcam_track::core::kT1Pitch, ac2, at2);
                    vi.minY = gy + xcam_track::core::kT1PivotY + ac2[1];
                    xcam_track::core::VictimOut vo;
                    xcam_track::core::VictimFrameStep(s_vf, vi, vo);
                    std::memcpy(c.framePos, vo.pos, sizeof c.framePos);
                    std::memcpy(c.frameLook, vo.look, sizeof c.frameLook);
                    c.useFrame = true;
                }
            }
        }
    }
    const uint32_t s = g_camSeq.load(std::memory_order_relaxed);
    g_camSeq.store(s + 1, std::memory_order_relaxed);
    std::atomic_thread_fence(std::memory_order_release);
    g_camIn = c;
    g_camSeq.store(s + 2, std::memory_order_release);
}

void InstallCameraFilter()
{
    engine::render_camera::SetFilter(&CameraFilter, nullptr);
}

} // namespace net::audio::xcam
