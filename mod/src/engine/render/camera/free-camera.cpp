// Native debug FREE CAMERA (ext g_fcam_on), see free-camera.hpp.

#include "engine/render/camera/free-camera.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/script.hpp"
#include "engine/core/config/window.hpp"
#include "engine/input/pad/pad.hpp"
#include "log.hpp"

#include <windows.h>

#include <cmath>

namespace engine::free_camera {

    namespace {

        struct State {
            bool     taken = false;
            float    pos[3] = {};
            float    yaw = 0.0f;      // rad
            float    pitch = 0.0f;    // rad
            uint64_t lastMs = 0;
        };
        State g;

        // t2r-freecam.txt, re-read every 2 s
        bool Sidecar()
        {
            static int v = -1;
            static uint64_t at = 0;
            const uint64_t now = static_cast<uint64_t>(frame::NowMs());
            if (v < 0 || now - at >= 2000) {
                at = now ? now : 1;
                const int o = flag::Present("t2r-freecam.txt") ? 1 : 0;
                if (o != v && v >= 0)
                    TO1_LOG("freecam: %s", o ? "ON (t2r-freecam.txt) - the camera is detached" : "off - the camera is handed back");
                v = o;
            }
            return v != 0;
        }

        float Clamp(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

    } // namespace

    bool On() noexcept { return Sidecar(); }
    bool Active() noexcept { return g.taken; }

    void Tick(float dt)
    {
        if (!On()) {
            if (g.taken) {
                g = State{};
            }
            return;
        }
        if (!(dt > 0.0f)) dt = 1.0f / 60.0f;

        if (!g.taken) {
            // take the camera where the game camera stands now
            float p[3], f[3];
            if (!render_camera::Get(p, f)) return;
            g.pos[0] = p[0]; g.pos[1] = p[1]; g.pos[2] = p[2];
            const float fl = engine::math::Len2(f[0], f[2]);
            g.yaw = std::atan2(f[0], f[2]);
            g.pitch = std::atan2(f[1], fl > 1e-4f ? fl : 1e-4f);
            g.taken = true;
            TO1_LOG("freecam: camera taken at %.2f %.2f %.2f yaw %.0f pitch %.0f",
                static_cast<double>(g.pos[0]), static_cast<double>(g.pos[1]),
                static_cast<double>(g.pos[2]), static_cast<double>(g.yaw * 57.2958f),
                static_cast<double>(g.pitch * 57.2958f));
        }

        // input: pad left stick + keyboard
        float lx = 0.0f, ly = 0.0f;
        pad::LeftStick(lx, ly);
        float fwd = (window::KeyDown('W') ? 1.0f : 0.0f) - (window::KeyDown('S') ? 1.0f : 0.0f) + ly;
        float strafe = (window::KeyDown('D') ? 1.0f : 0.0f) - (window::KeyDown('A') ? 1.0f : 0.0f) + lx;
        float rise = (window::KeyDown(engine::window::kSpace) ? 1.0f : 0.0f) - (window::KeyDown(engine::window::kControl) ? 1.0f : 0.0f);
        if (window::KeyDown('Q')) g.yaw += 1.6f * dt;
        if (window::KeyDown('E')) g.yaw -= 1.6f * dt;
        if (window::KeyDown('R')) g.pitch += 1.2f * dt;
        if (window::KeyDown('F')) g.pitch -= 1.2f * dt;
        g.pitch = Clamp(g.pitch, -1.45f, 1.45f);

        const float speed = window::KeyDown(engine::window::kShift) ? 18.0f : 6.0f;
        const float sn = std::sin(g.yaw), cs = std::cos(g.yaw);
        g.pos[0] += (sn * fwd + cs * strafe) * speed * dt;
        g.pos[2] += (cs * fwd - sn * strafe) * speed * dt;
        g.pos[1] += rise * speed * dt;

        const float cy = std::cos(g.yaw * 0.5f), sy = std::sin(g.yaw * 0.5f);
        const float cp = std::cos(g.pitch * 0.5f), sp = std::sin(g.pitch * 0.5f);
        const Quaternion q{ sp * cy, cp * sy, -sp * sy, cp * cy };
        CAMERA::SET_CAMERA_POSITION(Vector3{ g.pos[0], g.pos[1], g.pos[2] }, q);
    }

    void Reset() { g = State{}; }

    bool Get(float pos[3], float quat[4]) noexcept
    {
        if (!g.taken || !pos || !quat) return false;
        pos[0] = g.pos[0]; pos[1] = g.pos[1]; pos[2] = g.pos[2];
        const float cy = std::cos(g.yaw * 0.5f), sy = std::sin(g.yaw * 0.5f);
        const float cp = std::cos(g.pitch * 0.5f), sp = std::sin(g.pitch * 0.5f);
        quat[0] = sp * cy; quat[1] = cp * sy; quat[2] = -sp * sy; quat[3] = cp * cy;
        return true;
    }

} // namespace engine::free_camera
