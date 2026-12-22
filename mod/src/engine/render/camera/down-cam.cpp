// Native owner of the authored downed camera (tools/ext/downcam.c + the xcam
// render filter's down-camera branch). See down-cam.hpp for the ownership /
// cutover rules. Every rule number here comes from the ext; no private track
// data or ext source is required to compile this file.

#include "engine/core/math.hpp"
#include "engine/render/camera/down-cam.hpp"
#include "engine/core/exec/exe.hpp"

#include "engine/render/camera/down-cam-core.hpp"
#include "engine/render/camera/down-cam-tracks.hpp"
#include "engine/render/camera/render-camera.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/script/world/raycast.hpp"
#include "log.hpp"
#include "engine/script/script.hpp"
#include "engine/core/time/frame.hpp"
#include "loader/boot.hpp"
#include "net/game/session/player-status.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/player/net-player.hpp"
#include "net/protocol/net-protocol.hpp"

#include <safetyhook.hpp>
#include <windows.h>

#include <atomic>
#include <cmath>
#include <cstring>
#include <array>
#include <iterator>
#include <vector>

namespace engine::down_cam {
namespace {

    namespace core = engine::down_cam::core;

    // Pinned to the ext's verified build (t2r-ext.c install_intro_cam_hook).
    constexpr uintptr_t kRvaRenderSet = addresses::kRenderCameraSet;   // FUN_141477750(RenderCamera*, CameraLocation*, ...)
    constexpr uintptr_t kRvaCallSite  = addresses::kRenderCameraCallSite;   // lea rcx,[rdi+130h]; call FUN_141477750
    constexpr float     kDownCutS     = 0.7f;        // ext's default g_down_cut

    // The call's rel32 operand sits 8 bytes into the `lea rcx,[rdi+130h]; call`
    // sequence (the call opcode is at +7, the operand at +8).
    constexpr std::size_t kCallRel32At = 8;

    safetyhook::MidHook g_hook;
    bool g_installed = false;

    // Camera block published on the gameplay thread, consumed on the render
    // thread. [0..2] position, [4..7] quaternion xyzw, +Z is the view axis.
    alignas(16) float g_outBlock[32] = {};
    std::atomic<uint32_t> g_outSeq{ 0 };
    std::atomic<bool>     g_outReady{ false };

    // The RAW engine camera at this frame (read before our override), kept
    // separate from engine::render_camera's observer so the blend target is
    // never our own previous frame.
    float g_rawBlock[8] = {};
    std::atomic<uint32_t> g_rawSeq{ 0 };

    // ---- owning state ------------------------------------------------------
    struct State {
        core::State st = core::State::Off;
        core::Variant variant = core::Variant::Front;
        const core::Track* cand[core::kMaxCandidates] = {};
        const core::Track* trk = nullptr;
        uint64_t job[core::kMaxCandidates][2] = {};
        int rayState = 0;
        uint64_t ray = 0;
        float rayLen = 0.0f;

        Vector3 root0{};
        Vector2 fwd{ 0.0f, 1.0f };
        Vector2 left{ 1.0f, 0.0f };
        float fov0 = core::kDefaultGameFov;
        float fovT = core::kDefaultGameFov;
        double ms0 = 0.0, msb = 0.0, blendS = 0.0;
        bool abort = false;

        Vector3 look{}, lookV{};
        Vector3 pos{}, posV{};
        Vector3 O{}, T{}, Tv{};
        Vector3 shake{};
        float arm = 1.0f, armTarget = 1.0f;
        bool init = false, oinit = false;

        uint8_t downer = 0;
        float peakSpeed = 0.0f;
        float vel[2] = {};
    } g;

    struct SpeedSample { uint64_t ms; float x, z; };
    SpeedSample g_speed[16] = {};
    int g_speedN = 0;

    // ---- small helpers -----------------------------------------------------


    // xv_body: pelvis / spined chest / headb with the ext's locator fallbacks.
    bool BodyPoints(float pel[3], float chest[3], float head[3])
    {
        float loc[8];
        if (!engine::object::LocalPlayerWorld(loc) || !engine::math::Bounded3(loc))
            return false;
        if (!engine::object::JointLocator(SID("player"), "pelvis", pel, nullptr)
            || !engine::math::Bounded3(pel)
            || (pel[0] - loc[0]) * (pel[0] - loc[0]) + (pel[2] - loc[2]) * (pel[2] - loc[2]) > 2.5f * 2.5f) {
            pel[0] = loc[0]; pel[1] = loc[1] + 0.5f; pel[2] = loc[2];
        }
        if (!engine::object::JointLocator(SID("player"), "spined", chest, nullptr)
            || !engine::math::Bounded3(chest)
            || ::engine::math::Abs(chest[0] - pel[0]) + ::engine::math::Abs(chest[2] - pel[2]) > 1.5f) {
            chest[0] = pel[0]; chest[1] = pel[1] + 0.3f; chest[2] = pel[2];
        }
        if (!engine::object::JointLocator(SID("player"), "headb", head, nullptr)
            || !engine::math::Bounded3(head)
            || ::engine::math::Abs(head[0] - pel[0]) + ::engine::math::Abs(head[2] - pel[2]) > 1.8f) {
            head[0] = chest[0]; head[1] = chest[1] + 0.3f; head[2] = chest[2];
        }
        return true;
    }

    void DrainRays()
    {
        for (size_t i = 0; i < core::kMaxCandidates; ++i)
            for (int k = 0; k < 2; ++k)
                if (g.job[i][k]) { engine::raycast::RayT(g.job[i][k]); g.job[i][k] = 0; }
        if (g.ray) { engine::raycast::RayT(g.ray); g.ray = 0; }
        g.rayState = 0;
    }

    void ClearPublish()
    {
        g_outReady.store(false, std::memory_order_release);
        g_outSeq.store(0, std::memory_order_relaxed);
    }

    void PublishCamera(const float pos[3], const float quat[4])
    {
        const uint32_t s = g_outSeq.load(std::memory_order_relaxed);
        g_outSeq.store(s + 1, std::memory_order_relaxed);
        std::atomic_thread_fence(std::memory_order_release);
        for (int i = 0; i < 3; ++i) g_outBlock[i] = pos[i];
        for (int i = 0; i < 4; ++i) g_outBlock[4 + i] = quat[i];
        g_outReady.store(true, std::memory_order_release);
        g_outSeq.store(s + 2, std::memory_order_release);
    }

    bool RawCamera(float loc[8])
    {
        const uint32_t s0 = g_rawSeq.load(std::memory_order_acquire);
        if (s0 & 1) return false;
        for (int i = 0; i < 8; ++i) loc[i] = g_rawBlock[i];
        return s0 != 0 && s0 == g_rawSeq.load(std::memory_order_acquire);
    }

    // Render thread: the NEW write-capable filter. It replaces RDX with our
    // camera block for the main view only. The read-only observer at +15 bytes
    // still runs afterwards and captures exactly what we show.
    void OnRenderCamera(SafetyHookContext& ctx)
    {
        if (!g_outReady.load(std::memory_order_acquire))
            return;
        if (!engine::render_camera::IsMainView(reinterpret_cast<void*>(ctx.rcx)))
            return;
        const float* loc = reinterpret_cast<const float*>(ctx.rdx);
        if (!loc || IsBadReadPtr(loc, 32))
            return;

        const uint32_t r0 = g_rawSeq.load(std::memory_order_relaxed);
        g_rawSeq.store(r0 + 1, std::memory_order_relaxed);
        std::atomic_thread_fence(std::memory_order_release);
        for (int i = 0; i < 8; ++i) g_rawBlock[i] = loc[i];
        g_rawSeq.store(r0 + 2, std::memory_order_release);

        uint32_t outSeq = g_outSeq.load(std::memory_order_acquire);
        if (outSeq & 1) return;
        alignas(16) thread_local float shown[32];
        for (int i = 0; i < 32; ++i) shown[i] = g_outBlock[i];
        if (outSeq != g_outSeq.load(std::memory_order_acquire))
            return;
        ctx.rdx = reinterpret_cast<uintptr_t>(shown);
    }

    float ReadGameFov()
    {
        const float f = CAMERA::GET_FOV_DEGREES();
        return f > 20.0f && f < 130.0f ? f : core::kDefaultGameFov;
    }

    void SampleSpeed(const float loc[8], uint64_t now)
    {
        SpeedSample s{ now, loc[0], loc[2] };
        if (g_speedN && g_speed[g_speedN - 1].ms == now)
            return;
        if (g_speedN == static_cast<int>(std::size(g_speed))) {
            for (int i = 0; i < g_speedN - 1; ++i) g_speed[i] = g_speed[i + 1];
            --g_speedN;
        }
        g_speed[g_speedN++] = s;
        float peak = 0.0f;
        float vx = 0.0f, vz = 0.0f;
        for (int i = 1; i < g_speedN; ++i) {
            const uint64_t dtMs = g_speed[i].ms - g_speed[i - 1].ms;
            if (dtMs == 0 || dtMs > 250) continue;
            const float dx = g_speed[i].x - g_speed[i - 1].x;
            const float dz = g_speed[i].z - g_speed[i - 1].z;
            const float dt = static_cast<float>(dtMs) / 1000.0f;
            const float v = std::hypot(dx, dz) / dt;
            if (v > peak) {
                peak = v;
                vx = dx / dt; vz = dz / dt;
            }
        }
        g.peakSpeed = peak;
        if (peak > 0.5f) { g.vel[0] = vx; g.vel[1] = vz; }
    }

    void KickCandidateRays()
    {
        const Vector3 S{ g.root0.x, g.root0.y + 1.1f, g.root0.z };
        for (size_t i = 0; i < core::kMaxCandidates; ++i) {
            if (!g.cand[i]) break;
            Vector3 C; float fv;
            core::WorldAt(*g.cand[i], 0.0f, g.root0, g.left, g.fwd, C, &fv);
            g.job[i][0] = engine::raycast::KickWorldRay(S, C, engine::raycast::kMaskShot, 0);
            const float t1 = g.cand[i]->dur < 1.0f ? g.cand[i]->dur : 1.0f;
            core::WorldAt(*g.cand[i], t1, g.root0, g.left, g.fwd, C, &fv);
            g.job[i][1] = engine::raycast::KickWorldRay(S, C, engine::raycast::kMaskShot, 0);
        }
    }

    bool ChooseRayCandidate()
    {
        float scores[core::kMaxCandidates] = {};
        int n = 0;
        for (size_t i = 0; i < core::kMaxCandidates && g.cand[i]; ++i) {
            float sum = 0.0f;
            for (int k = 0; k < 2; ++k) {
                const float t = g.job[i][k] ? engine::raycast::RayT(g.job[i][k]) : -2.0f;
                g.job[i][k] = 0;
                sum += core::RayFractionScore(t);
            }
            scores[n++] = sum;
        }
        const int best = core::ChooseCandidate(scores, n);
        if (best < 0) return false;
        g.trk = g.cand[best];
        return true;
    }

    // One authored frame. Returns false when the geometry / springs are not
    // usable; the caller keeps the previous camera (ext dcam_frame contract).
    bool Frame(float loc[8], const float pel[3], const float chest[3],
               const float head[3], float dt, float t)
    {
        Vector3 C; float trackFov;
        const Vector3 rootV{ loc[0], loc[1], loc[2] };
        core::WorldAt(*g.trk, t, rootV, g.left, g.fwd, C, &trackFov);
        (void)trackFov;   // the final lens is the authored push-in, not the key's

        if (!g.oinit) {
            Vector3 o{ C.x - chest[0], C.y - chest[1], C.z - chest[2] };
            float oh = engine::math::HLength(&o.x);
            if (oh < 0.1f) { o.x = g.fwd.x; o.z = g.fwd.y; oh = 1.0f; }
            float el = std::atan2(o.y, oh);
            el = core::Clamp(el, core::kAimElevMin, core::kAimElevMax);
            g.O = Vector3{ o.x / oh * std::cos(el), std::sin(el), o.z / oh * std::cos(el) };
            g.T = Vector3{ chest[0], chest[1], chest[2] };
            g.Tv = Vector3{};
            g.oinit = true;
        }
        {
            const Vector3 mid{ (chest[0] + pel[0]) * 0.5f, head[1] - 0.15f,
                               (chest[2] + pel[2]) * 0.5f };
            core::Spring3(g.T, g.Tv, mid, 30.0f, 0.05f, dt);
        }
        const float D = core::LensDistance(t);
        g.fovT = core::CapFov(core::LensFov(t));
        C = g.T + g.O * D;

        core::ShakeAt(t, g.shake);

        // Collision: chest -> lens shot-mask ray, only ever shortens the arm.
        const Vector3 S{ chest[0], chest[1], chest[2] };
        if (g.rayState == 0) {
            const Vector3 v = C - S;
            g.rayLen = engine::math::Length(&v.x);
            g.ray = g.rayLen > 0.1f ? engine::raycast::KickWorldRay(
                S, C, engine::raycast::kMaskShot, 0) : 0;
            g.rayState = 1;
        } else {
            const float tr = g.ray ? engine::raycast::RayT(g.ray) : -1.0f;
            float fr = 1.0f;
            if (tr >= 0.0f && tr < core::kRayClear && g.rayLen > 0.1f)
                fr = (tr * g.rayLen - core::kWallMarginM) / g.rayLen;
            g.armTarget = fr < core::kArmMin ? core::kArmMin : fr;
            if (g.ray) engine::raycast::RayT(g.ray);
            g.ray = 0;
            g.rayState = 0;
        }
        if (!g.init) g.arm = 1.0f;
        g.arm = core::ApproachArm(g.arm, g.armTarget, dt);
        Vector3 Cd = S + (C - S) * g.arm;

        // Never inside our own four capsules, never under the floor.
        float root[3] = { loc[0], loc[1] + 0.15f, loc[2] };
        float top[3] = { head[0], head[1] + core::kBodyMarginM, head[2] };
        struct Capsule { const float *a, *b; float r; };
        std::vector<Capsule> caps = {
            { head,  top,   0.17f + core::kBodyMarginM },
            { chest, head,  0.25f + core::kBodyMarginM },
            { pel,   chest, 0.25f + core::kBodyMarginM },
            { root,  pel,   0.28f + core::kBodyMarginM }
        };

        // build-202 (mvid1126 / dlg_filter): other players' bodies within 3 m of our upper body
        // also push the lens out; opt-out t2r-down-lens-others-old.txt restores the old guard.
        // `S` is our upper body. Require readable pelvis / chest / head joints on the other body.
        // Collect storage first, then point capsules at it (no reallocation while referencing).
        std::vector<std::array<float, 3>> extra;
        if (!engine::flag::Present("t2r-down-lens-others-old.txt")) {
            for (int s = 0; s < kMaxNetPlayers; ++s) {
                NetPlayer& p = NetPlayers::BySlot(s);
                if (!p.Exists() || !p.npcSid || p.npcSid == SID("player") || p.dead) continue;
                float plw[8];
                if (!engine::object::EntityWorld(p.npcSid, plw)) continue;
                float pl[3] = { plw[0], plw[1], plw[2] };
                if (!engine::math::Bounded3(pl)) continue;
                // skip our own body
                if (engine::math::HDistance(pl, loc) < 0.05f
                    && ::engine::math::Abs(pl[1] - loc[1]) < 0.05f)
                    continue;
                // within 3 m of our upper body (S = chest)
                if (engine::math::SqDistance(pl, &S.x) > 3.0f * 3.0f) continue;
                float opel[3], ochest[3], ohead[3];
                if (!engine::object::JointLocator(p.npcSid, "pelvis", opel, nullptr)) continue;
                if (!engine::object::JointLocator(p.npcSid, "spined", ochest, nullptr)) continue;
                if (!engine::object::JointLocator(p.npcSid, "headb", ohead, nullptr)) continue;
                if (!engine::math::Bounded3(opel) || !engine::math::Bounded3(ochest) || !engine::math::Bounded3(ohead)) continue;
                // joints readable sanity (as for our own body)
                if (engine::math::SqDistance(ohead, pl) > 2.5f * 2.5f) continue;
                std::array<float, 3> oroot = { pl[0], pl[1] + 0.15f, pl[2] };
                std::array<float, 3> op = { opel[0], opel[1], opel[2] };
                std::array<float, 3> oc = { ochest[0], ochest[1], ochest[2] };
                std::array<float, 3> oh = { ohead[0], ohead[1], ohead[2] };
                std::array<float, 3> otop = { ohead[0], ohead[1] + core::kBodyMarginM, ohead[2] };
                extra.push_back(oroot); extra.push_back(op); extra.push_back(oc);
                extra.push_back(oh);    extra.push_back(otop);
            }
            // append other-player capsules now that `extra` storage is stable
            for (size_t base = 0; base + 5 <= extra.size(); base += 5) {
                caps.push_back({ &extra[base + 0].data()[0], &extra[base + 1].data()[0], 0.28f + core::kBodyMarginM });
                caps.push_back({ &extra[base + 1].data()[0], &extra[base + 2].data()[0], 0.25f + core::kBodyMarginM });
                caps.push_back({ &extra[base + 2].data()[0], &extra[base + 3].data()[0], 0.25f + core::kBodyMarginM });
                caps.push_back({ &extra[base + 3].data()[0], &extra[base + 4].data()[0], 0.17f + core::kBodyMarginM });
            }
        }

        Vector3 dir{ Cd.x - chest[0], Cd.y - chest[1], Cd.z - chest[2] };
        float dl = engine::math::Length(&dir.x);
        if (dl > 1e-3f) {
            dir = dir * (1.0f / dl);
            for (int it = 0; it < 24; ++it) {
                bool inside = false;
                for (const Capsule& c : caps)
                    if (core::SegmentDistance(Cd, Vector3{ c.a[0], c.a[1], c.a[2] },
                            Vector3{ c.b[0], c.b[1], c.b[2] }) < c.r) { inside = true; break; }
                if (!inside) break;
                Cd = Cd + dir * 0.05f;
            }
        }
        const float fy = core::FloorY(loc[1]);
        if (Cd.y < fy) Cd.y = fy;

        const Vector3 target{
            (chest[0] * 2.0f + head[0] + pel[0]) * 0.25f,
            (chest[1] + head[1] * 3.0f) * 0.25f,
            (chest[2] * 2.0f + head[2] + pel[2]) * 0.25f };
        if (!g.init) {
            g.look = target; g.lookV = Vector3{};
            g.pos = Cd; g.posV = Vector3{};
            g.init = true;
        } else {
            core::Spring3(g.look, g.lookV, target, 28.0f, 0.1f, dt);
            core::Spring3(g.pos, g.posV, Cd, 24.0f, 0.1f, dt);
        }
        if (!engine::math::Bounded3(&g.pos.x) || !engine::math::Bounded3(&g.look.x)) { g.init = false; return false; }
        Vector3 f = g.look - g.pos;
        const float fl = engine::math::Length(&f.x);
        if (fl < 0.25f) return false;
        f = f * (1.0f / fl);
        core::ClampPitch(f, g.fwd.x, g.fwd.y);
        Vector3 fwd, up, right;
        engine::math::BasisFromForward(&f.x, &fwd.x, &up.x, &right.x);
        core::ApplyShake(fwd, up, g.shake);
        float q[4];
        engine::math::QuatFromBasis(&right.x, &up.x, &fwd.x, q);
        loc[0] = g.pos.x; loc[1] = g.pos.y; loc[2] = g.pos.z;
        for (int i = 0; i < 4; ++i) loc[4 + i] = q[i];
        return true;
    }

    void BeginDown(uint64_t now)
    {
        if (!net::player_status::MatchLive() || net::player_status::LocalInPairedMove()
            || net::player_status::LocalAlive() == false
            || net::match::downed::LocalState() == net::match::downed::kStateDying)
            return;
        float loc[8];
        if (!engine::object::LocalPlayerWorld(loc) || !engine::math::Bounded3(loc)
            || ::engine::math::Abs(loc[4]) > 1.01f)
            return;
        const uint64_t prone = PLAYER::IS_PRONE();
        if (DC::AnswerTrue(prone))
            return;

                const float axis[3] = { 0.0f, 0.0f, 1.0f };
        float facing[3];
        engine::math::QRotate(loc + 4, axis, facing);
        const float fl = std::hypot(facing[0], facing[2]);
        const float facingX = fl > 1e-3f ? facing[0] / fl : 0.0f;
        const float facingZ = fl > 1e-3f ? facing[2] / fl : 1.0f;

        const bool running = g.peakSpeed >= core::kRunSpeedMs;
        g.variant = core::VariantFor(running, -1);
        if (running && std::hypot(g.vel[0], g.vel[1]) > 0.5f) {
            g.fwd.x = g.vel[0]; g.fwd.y = g.vel[1];
        } else {
            g.fwd.x = facingX; g.fwd.y = facingZ;
        }
        const float vl = std::hypot(g.fwd.x, g.fwd.y);
        if (vl > 1e-3f) { g.fwd.x /= vl; g.fwd.y /= vl; }
        else { g.fwd.x = 0.0f; g.fwd.y = 1.0f; }
        g.left.x = g.fwd.y; g.left.y = -g.fwd.x;

        g.downer = net::match::downed::DownerSlot();
        // The wire carries the ext's dir + 1 (0 = unknown). Without the ext's
        // t2r_peer handle lookup this is the closest native source of the
        // shot side; unknown falls back to the front variant.
        int dir = -1;
        if (g.downer < net::match::downed::kMaxPeers) {
            const uint8_t wired = net::match::downed::PeerKnockDir(g.downer);
            if (wired >= 1 && wired <= 4) dir = static_cast<int>(wired) - 1;
        }
        if (!running) g.variant = core::VariantFor(false, dir);

        size_t count = 0;
        const core::Track* table = data::Tracks(&count);
        const char* clips[8] = {};
        int nclips = 0;
        for (size_t i = 0; i < count; ++i) {
            if (table[i].variant != static_cast<int>(g.variant) || !table[i].clip)
                continue;
            bool seen = false;
            for (int j = 0; j < nclips; ++j) seen |= std::strcmp(clips[j], table[i].clip) == 0;
            if (!seen && nclips < 8) clips[nclips++] = table[i].clip;
        }
        if (!nclips)
            return;   // private data absent: stay inert (default shake/dip path)

        const char* clip = clips[0];   // deterministic pick; ext also used a down counter
        for (size_t i = 0; i < core::kMaxCandidates; ++i) g.cand[i] = nullptr;
        const size_t ncand = core::OrderCandidates(table, count, g.variant, clip,
                                                   g.cand, core::kMaxCandidates);
        if (!ncand)
            return;
        std::memset(g.job, 0, sizeof g.job);
        g.root0 = Vector3{ loc[0], loc[1], loc[2] };
        g.fov0 = ReadGameFov();
        g.ms0 = static_cast<double>(now);
        g.init = g.oinit = false;
        g.ray = 0; g.rayState = 0;
        g.arm = g.armTarget = 1.0f;
        g.st = core::State::Choosing;
        TO1_LOG("[DCAM] choose %s variant %d; %zu candidate cameras\n", clip,
                static_cast<int>(g.variant), ncand);
    }

    void HardReset()
    {
        if (g.ray) { engine::raycast::RayT(g.ray); g.ray = 0; }
        DrainRays();
        g = State{};
        ClearPublish();
    }

    void BeginBlend(uint64_t now, float seconds, bool abort)
    {
        if (g.st != core::State::Hold)
            return;
        g.st = core::State::Blend;
        g.msb = static_cast<double>(now);
        g.blendS = seconds;
        g.abort = abort;
        TO1_LOG("[DCAM] %s -> blend over %.1f s\n", abort ? "abort" : "control", seconds);
    }

} // namespace

void Install()
{
    if (g_installed)
        return;
    uint8_t* base = engine::exe::Bytes();
    if (!base)
        return;
    if (!engine::scan::Pinned(Patterns::RenderCameraSet, reinterpret_cast<uintptr_t>(base) + kRvaRenderSet)
        || !engine::scan::Pinned(Patterns::RenderCameraCallSite, reinterpret_cast<uintptr_t>(base) + kRvaCallSite)
        || !engine::scan::Rel32Targets(reinterpret_cast<uintptr_t>(base) + kRvaCallSite,
               kCallRel32At, reinterpret_cast<uintptr_t>(base) + kRvaRenderSet)) {
        TO1_LOG("[DCAM] render camera build mismatch at 0x%llx; not hooked\n",
                static_cast<unsigned long long>(kRvaRenderSet));
        return;
    }
    g_hook = safetyhook::create_mid(reinterpret_cast<void*>(base + kRvaRenderSet), OnRenderCamera);
    if (!g_hook) {
        TO1_LOG("[DCAM] write filter hook failed at 0x%llx\n",
                static_cast<unsigned long long>(kRvaRenderSet));
        return;
    }
    g_installed = true;
    TO1_LOG("[DCAM] write filter installed at 0x%llx (observer at +15 remains)\n",
            static_cast<unsigned long long>(kRvaRenderSet));
}

void Tick()
{
    if (!g_installed) {
        if (g.st != core::State::Off) HardReset();
        return;
    }
    if (!engine::flag::Absent("t2r-no-down-cam.txt")) {
        if (g.st != core::State::Off) HardReset();
        return;
    }
    // Default (no sidecar) keeps the ext's shake / torso dip. We only own the
    // authored camera when the player opts into it.
    if (!engine::flag::Present("t2r-sp-down-cam.txt")) {
        if (g.st != core::State::Off) HardReset();
        return;
    }

    const uint64_t now = engine::frame::Ms();
    float loc[8];
    if (engine::object::LocalPlayerWorld(loc) && engine::math::Bounded3(loc))
        SampleSpeed(loc, now);

    const bool down = net::match::downed::IsDown() && net::player_status::MatchLive();
    if (!down) {
        if (g.st == core::State::Choosing) HardReset();
        else if (g.st == core::State::Hold)
            BeginBlend(now, core::kAbortBlendS, true);
        // Blend continues to the game camera before we let go.
    }
    if (g.st == core::State::Off) {
        if (down) BeginDown(now);
        if (g.st != core::State::Choosing)
            return;
    }

    static uint64_t lastTick = 0;
    float dt = lastTick && now > lastTick ? static_cast<float>(now - lastTick) / 1000.0f : 1.0f / 60.0f;
    dt = engine::math::Clamp(dt, 0.002f, 0.05f);
    lastTick = now;

    float pel[3], chest[3], head[3];
    if (g.st == core::State::Choosing) {
        if (!BodyPoints(pel, chest, head)) { HardReset(); return; }
        if (g.job[0][0] == 0 && g.job[0][1] == 0)
            KickCandidateRays();
        else {
            if (!ChooseRayCandidate()) { HardReset(); return; }
            if (!Frame(loc, pel, chest, head, dt, 0.0f)) { HardReset(); return; }
            g.st = core::State::Hold;
            g.ms0 = static_cast<double>(now);
            PublishCamera(loc, loc + 4);
        }
        return;
    }

    if ((g.st == core::State::Hold || g.st == core::State::Blend)
        && (!engine::object::LocalPlayerWorld(loc) || !engine::math::Bounded3(loc))) {
        return;   // keep the last published camera for a frame with no body
    }
    if (g.st == core::State::Hold) {
        const uint64_t held = now - static_cast<uint64_t>(g.ms0);
        const core::HoldDecision decision = core::DecideHold(
            down, net::match::downed::LocalDying(), net::player_status::LocalInPairedMove(),
            net::match::downed::DownMs(), kDownCutS, held, false);
        if (decision == core::HoldDecision::HardStop) { HardReset(); return; }
        if (decision == core::HoldDecision::BlendControl || decision == core::HoldDecision::BlendAbort) {
            BeginBlend(now, decision == core::HoldDecision::BlendAbort
                            ? core::kAbortBlendS : core::kControlBlendS,
                       decision == core::HoldDecision::BlendAbort);
        }
    }

    if (!BodyPoints(pel, chest, head))
        return;
    const float t = static_cast<float>(now - static_cast<uint64_t>(g.ms0)) / 1000.0f;
    if (!Frame(loc, pel, chest, head, dt, t))
        return;

    float w = 1.0f;
    if (g.st == core::State::Blend) {
        w = core::BlendWeight(now, static_cast<uint64_t>(g.msb), g.blendS);
        if (w <= 0.0f) { HardReset(); return; }
        g.shake = g.shake * w;

        // Hand-back: orbit around our head (position) + nlerp (orientation),
        // both with the ext's smoothstep weight.
        float raw[8];
        if (RawCamera(raw)) {
            float a[3] = { loc[0] - head[0], loc[1] - head[1], loc[2] - head[2] };
            float b[3] = { raw[0] - head[0], raw[1] - head[1], raw[2] - head[2] };
            const float la = engine::math::Length(a);
            const float lb = engine::math::Length(b);
            if (la > 0.05f && lb > 0.05f) {
                for (int i = 0; i < 3; ++i) { a[i] /= la; b[i] /= lb; }
                const float c = engine::math::Clamp(engine::math::Dot(a, b), -1.0f, 1.0f);
                const float theta = std::acos(c), sn = std::sin(theta), r = lb + (la - lb) * w;
                for (int i = 0; i < 3; ++i) {
                    float d;
                    if (sn > 1e-3f)
                        d = b[i] * std::sin((1.0f - w) * theta) / sn + a[i] * std::sin(w * theta) / sn;
                    else
                        d = b[i] + (a[i] - b[i]) * w;
                    loc[i] = head[i] + d * r;
                }
            }
            float aq[4], bq[4];
            for (int i = 0; i < 4; ++i) { aq[i] = loc[4 + i]; bq[i] = raw[4 + i]; }
            const float sgn = engine::math::Dot4(aq, bq) < 0.0f ? -1.0f : 1.0f;
            for (int i = 0; i < 4; ++i) {
                bq[i] *= sgn;
                aq[i] = bq[i] + (aq[i] - bq[i]) * w;
            }
            if (engine::math::QNormalize(aq))
                for (int i = 0; i < 4; ++i) loc[4 + i] = aq[i];
        }
    }

    const float fov = g.fov0 + (core::ScaleFov(g.fovT, core::FovRatio(g.fov0)) - g.fov0) * w;
    if (w > 0.001f)
        CAMERA::OVERRIDE_FOV(fov);
    PublishCamera(loc, loc + 4);
}

void Reset()
{
    HardReset();
}

} // namespace engine::down_cam
