// melee_spcam.cpp - SP's melee camera framing on the free-swing melee camera
// (the ps25 core of tools/ext/melee_spcam.c).
//
// RIG: target-relative in the LINE frame (player -> partner). The lens keeps the
// shoulder side the camera was already on, sits 1.26 m from our root at 43 deg
// off straight-behind, and looks 58 % of the way from us to the partner. HEIGHT
// follows our melee activity (1.69 m in a move, 1.55 m idle, tau 0.40 in / 0.20
// out). A contact adds the measured 13 Hz positional hit shake. The fov widening
// is meleefov.cpp's (it reads Weight()).
//
// The ext's pin / takedown / xcam / victim-finisher / cam2 blocks belong to
// cameras this checkout does not have; their owners stay separate. Opt-out
// t2r-no-sp-melee-cam.txt. Log "spcam:". Not runtime-verified.

#include "gameplay/melee/melee-spcam.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/match/downed-state.hpp"
#include "sid/sid.hpp"

#include <algorithm>
#include <cmath>

namespace gameplay::melee_spcam {

    namespace {

        uint64_t ClockMs()
        {
            const double m = engine::frame::NowMs();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        struct State {
            float yaw = 0.0f, pitch = 0.0f, dist = kDistM;
            float w = 0.0f, yw = 0.0f;      // eased framing / look-at weights (camcont sources)
            float up = kUpIdleM;            // lens height above our root
            int   side = 0;                // kept shoulder side (-1 left, +1 right); 0 = decide
            uint64_t actMs = 0;            // our melee move last ran
            uint64_t evMs = 0;             // last activity (move or blow)
            float shakeAmp = 0.0f;
            float shakeDur = kShakeS;
            float shakeHz = kShakeHz;
            uint64_t shakeT0 = 0;
            uint64_t bmJob = 0;            // the head-to-lens ray in flight
            float    bmLen = 0.0f;
            float    bmClear = -1.0f;       // the answered clear length (-1 = none yet)
            uint64_t cfgAt = 0;
            bool     on = true;
        } g;

        bool Cfg()
        {
            const uint64_t now = ClockMs();
            if (!g.cfgAt || now - g.cfgAt >= 2000) {
                g.cfgAt = now ? now : 1;
                const bool o = !engine::flag::Present("t2r-no-sp-melee-cam.txt");
                if (o != g.on) {
                    TO1_LOG("spcam: %s", o ? "on (SP melee camera framing on the free-swing camera)"
                                          : "off (t2r-no-sp-melee-cam.txt)");
                    g.on = o;
                }
            }
            return g.on;
        }

        void Ease(float& v, float tgt, float tau, float dt)
        {
            v += (tgt - v) * (1.0f - std::exp(-dt / tau));
            if (tgt > 0.0f ? v > 0.998f : v < 0.002f) v = tgt;
        }

    } // namespace

    bool On() noexcept { return Cfg(); }

    void NoteShake(float amp, float dur, float hz) noexcept
    {
        if (!(g.w > 0.15f) || !(amp > 0.0f) || !(dur > 0.0f)) return;   // only inside the melee framing
        g.shakeAmp = amp > 1.9f ? 1.9f : amp;
        g.shakeDur = dur;
        g.shakeHz = hz > 0.0f ? hz : kShakeHz;
        g.shakeT0 = ClockMs();
        g.evMs = g.shakeT0;
    }

    void NoteHit(float amp) noexcept { NoteShake(amp, kShakeS, kShakeHz); }

    void NoteMeleeActivity() noexcept
    {
        const uint64_t now = ClockMs();
        g.actMs = now;
        g.evMs = now;
    }

    bool Active() noexcept { return g.w > 0.001f; }
    uint64_t EventMs() noexcept { return g.evMs; }

    void Target(float outYawPitch[2]) noexcept
    {
        outYawPitch[0] = g.yaw;
        outYawPitch[1] = g.pitch;
    }

    void Apply(uint64_t att, uint64_t vic, float dt)
    {
        if (!(dt > 0.0f)) dt = 1.0f / 60.0f;
        const uint64_t now = ClockMs();

        const bool on = Cfg();
        if (!on) {
            Ease(g.w, 0.0f, 0.08f, dt);
            Ease(g.yw, 0.0f, 0.08f, dt);
            return;
        }

        const uint64_t me = SID("player");
        const uint64_t partner = att == me ? vic : (vic == me ? att : vic);
        const Transform tp = LOCATOR::GET_TRANSFORM(me);
        const Transform tq = LOCATOR::GET_TRANSFORM(partner);
        if (!std::isfinite(tp.Position.x) || !std::isfinite(tq.Position.x)) {
            Ease(g.w, 0.0f, 0.08f, dt);
            Ease(g.yw, 0.0f, 0.08f, dt);
            return;
        }

        // is our own melee move running? (the ext's is-current-camera-melee / attack)
        const uint64_t rc = DC::Call<"is-current-camera-melee?">();
        const uint64_t ra = DC::Call<"is-in-melee-attack">(me);
        if ((rc != ~0ULL && (rc & 0xff)) || (ra != ~0ULL && (ra & 0xff)))
            NoteMeleeActivity();

        const bool recentAct = g.actMs && now - g.actMs < kActMs;
        const bool recentBlow = g.evMs && now - g.evMs < kFollowMs;
        const bool want = recentAct || recentBlow;

        Ease(g.w, want ? 1.0f : 0.0f, want ? 0.07f : 0.08f, dt);
        Ease(g.yw, want ? 1.0f : 0.0f, want ? 0.07f : 0.08f, dt);
        if (g.w < 0.02f) return;

        // the line frame
        float ux = tq.Position.x - tp.Position.x, uz = tq.Position.z - tp.Position.z;
        const float ul = std::sqrt(ux * ux + uz * uz);
        if (ul < 0.2f) { ux = 0.0f; uz = 1.0f; } else { ux /= ul; uz /= ul; }
        // right of the line (+x is the body's LEFT when facing +z, the ext handedness,
        // so with u = forward the right is (-uz, ux))
        const float rx = -uz, rz = ux;

        // the kept shoulder side: decide once from the engine camera's side of the line
        if (!g.side) {
            float cp[3], cd[3];
            if (engine::render_camera::Get(cp, cd)) {
                const float cx = cp[0] - tp.Position.x, cz = cp[2] - tp.Position.z;
                const float lat = cx * rx + cz * rz;
                g.side = (lat >= -kSideDeadM) ? 1 : -1;
            } else {
                g.side = 1;   // SP: 34 of 43 episodes right
            }
        }
        const float side = static_cast<float>(g.side);

        // lens: behind us along the line, to the kept side, at the ext azimuth
        const float ca = std::cos(kAzimuthRad), sa = std::sin(kAzimuthRad);
        const float back = ca * kDistM, lat = sa * kDistM * side;
        float camX = tp.Position.x - ux * back + rx * lat;
        float camZ = tp.Position.z - uz * back + rz * lat;

        // height: 1.69 m in a move, 1.55 idle
        const float upTgt = want ? kUpMoveM : kUpIdleM;
        Ease(g.up, upTgt, upTgt > g.up ? kUpTauIn : kUpTauOut, dt);
        float camY = tp.Position.y + g.up;

        // head-to-lens clearance (ext g_spm.bmax): one async ray at a time
        {
            if (g.bmJob) {
                const float t = engine::raycast::RayT(g.bmJob);
                g.bmJob = 0;
                if (t >= 0.0f) {
                    const float hit = (t < 1.0f ? t : 1.0f) * g.bmLen;
                    g.bmClear = hit - kCamMargin > 0.0f ? hit - kCamMargin : 0.0f;
                }
            } else {
                const Vector3 head{ tp.Position.x, tp.Position.y + 1.60f, tp.Position.z };
                const Vector3 lens{ camX, camY, camZ };
                const float dx = lens.x - head.x, dy = lens.y - head.y, dz = lens.z - head.z;
                g.bmLen = std::sqrt(dx * dx + dy * dy + dz * dz);
                if (g.bmLen > 0.2f)
                    g.bmJob = engine::raycast::KickWorldRay(head, lens,
                        engine::raycast::kMaskStaticWorld, SID("player"));
            }
            // a clear answer shortens the lens distance
            if (g.bmClear >= 0.0f && g.bmClear < std::sqrt((camX - tp.Position.x) * (camX - tp.Position.x)
                    + (camZ - tp.Position.z) * (camZ - tp.Position.z))) {
                const float cur = std::sqrt((camX - tp.Position.x) * (camX - tp.Position.x)
                                          + (camZ - tp.Position.z) * (camZ - tp.Position.z));
                if (cur > 0.1f) {
                    const float k = g.bmClear / cur;
                    camX = tp.Position.x + (camX - tp.Position.x) * k;
                    camZ = tp.Position.z + (camZ - tp.Position.z) * k;
                }
            }
        }

        // positional hit shake (13 Hz, 0.35 s, peak 0.045 m x class, capped)
        if (g.shakeAmp > 0.0f) {
            const float el = static_cast<float>(now - g.shakeT0) / 1000.0f;
            if (el >= g.shakeDur) {
                g.shakeAmp = 0.0f;
            } else {
                const float env = 1.0f - el / g.shakeDur;
                const float peak = std::min(kShakePeak * g.shakeAmp, kShakeCap);
                const float s = std::sin(el * 6.2831853f * g.shakeHz) * env * peak;
                camX += rx * s;
                camY += s * 0.5f;
                camZ += rz * s;
            }
        }

        // look-at: SPM25_AIM of the way from us to the partner (in angle), chest height
        const float lx = tq.Position.x - camX;
        const float lz = tq.Position.z - camZ;
        const float ly = (tp.Position.y + 1.25f) - camY;
        const float targetYaw = std::atan2(lx, lz);
        const float hl = std::sqrt(lx * lx + lz * lz);
        const float targetPitch = std::atan2(ly, hl > 0.2f ? hl : 0.2f);

        // slew at SP's rates (2 rad/s azimuth, 2.3 rad/s look)
        const float maxStep = 2.0f * dt;
        const float dyaw = std::remainder(targetYaw - g.yaw, 6.2831853f);
        g.yaw += std::clamp(dyaw, -maxStep, maxStep);
        const float dp = targetPitch - g.pitch;
        g.pitch += std::clamp(dp, -2.3f * dt, 2.3f * dt);
        g.dist = kDistM;

        // build a look-at quaternion from (0,0,1) to fwd
        Vector3 fwd;
        fwd.x = std::sin(g.yaw);
        fwd.y = std::sin(g.pitch);
        fwd.z = std::cos(g.yaw) * std::cos(g.pitch);
        const float fl = std::sqrt(fwd.x * fwd.x + fwd.y * fwd.y + fwd.z * fwd.z);
        if (fl > 0.001f) { fwd.x /= fl; fwd.y /= fl; fwd.z /= fl; }

        const float upx = 0.0f, upy = 1.0f, upz = 0.0f;
        Vector3 right;
        right.x = upy * fwd.z - upz * fwd.y;
        right.y = upz * fwd.x - upx * fwd.z;
        right.z = upx * fwd.y - upy * fwd.x;
        const float rlen = std::sqrt(right.x * right.x + right.y * right.y + right.z * right.z);
        if (rlen > 0.001f) { right.x /= rlen; right.y /= rlen; right.z /= rlen; }
        Vector3 up;
        up.x = fwd.y * right.z - fwd.z * right.y;
        up.y = fwd.z * right.x - fwd.x * right.z;
        up.z = fwd.x * right.y - fwd.y * right.x;

        Quaternion q;
        const float m00 = right.x, m01 = up.x, m02 = -fwd.x;
        const float m10 = right.y, m11 = up.y, m12 = -fwd.y;
        const float m20 = right.z, m21 = up.z, m22 = -fwd.z;
        const float trace = m00 + m11 + m22;
        if (trace > 0.0f) {
            const float s = std::sqrt(trace + 1.0f) * 2.0f;
            q.w = 0.25f * s; q.x = (m21 - m12) / s; q.y = (m02 - m20) / s; q.z = (m10 - m01) / s;
        } else if (m00 > m11 && m00 > m22) {
            const float s = std::sqrt(1.0f + m00 - m11 - m22) * 2.0f;
            q.w = (m21 - m12) / s; q.x = 0.25f * s; q.y = (m01 + m10) / s; q.z = (m02 + m20) / s;
        } else if (m11 > m22) {
            const float s = std::sqrt(1.0f + m11 - m00 - m22) * 2.0f;
            q.w = (m02 - m20) / s; q.x = (m01 + m10) / s; q.y = 0.25f * s; q.z = (m12 + m21) / s;
        } else {
            const float s = std::sqrt(1.0f + m22 - m00 - m11) * 2.0f;
            q.w = (m10 - m01) / s; q.x = (m02 + m20) / s; q.y = (m12 + m21) / s; q.z = 0.25f * s;
        }

        Vector3 camPos{ camX, camY, camZ };
        CAMERA::SET_CAMERA_POSITION(camPos, q);
        TO1_LOG("spcam: w=%.2f side=%.0f dist=%.2f yaw=%.1f pitch=%.1f cam=(%.2f %.2f %.2f)",
            static_cast<double>(g.w), static_cast<double>(side), static_cast<double>(g.dist),
            static_cast<double>(g.yaw * 57.2957795f), static_cast<double>(g.pitch * 57.2957795f),
            static_cast<double>(camPos.x), static_cast<double>(camPos.y), static_cast<double>(camPos.z));
    }

    void Reset()
    {
        // the fov is meleefov.c's; this camera only owns the pose
        g = State{};
    }

    // ---- native seams (engine / camera) --------------------------------
    bool GetTransform(uint64_t ent, float outPos[3]) noexcept
    {
        if (!ent) return false;
        const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ent));
        if (!std::isfinite(t.Position.x) || !std::isfinite(t.Position.y) || !std::isfinite(t.Position.z)) return false;
        outPos[0] = t.Position.x; outPos[1] = t.Position.y; outPos[2] = t.Position.z;
        return true;
    }
    void SetLookAt(float yaw, float pitch, float dist) noexcept
    {
        g.yaw = yaw; g.pitch = pitch; g.dist = dist;
    }

    float Weight() noexcept { return g.w; }
    float LookWeight() noexcept { return g.yw; }
    float Bmax() noexcept { return g.bmClear; }   // head-to-lens clear length, -1 = no ray answer yet

} // namespace gameplay::melee_spcam
