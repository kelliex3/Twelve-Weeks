#include "net/ui/customize/customize-stage-internal.hpp"

namespace net::ui::customize::stage {


    void SetFreecam(bool on, const Vector3& cam, float viewYawDeg, const char* why)
    {
        if (on == g.fc.on) return;
        g.fc.on = on;
        g.fc.look = false;
        g.fc.rayWait = 0;
        g.fc.lastMs = 0;
        if (on) {
            g.fc.p = cam;
            g.fc.yaw = WrapDegrees(viewYawDeg);
            g.fc.pitch = g.derived.pitch;
            g.fc.fov = g.derived.fov;
            PoseExtra();
            g.browser.sel = g.front;
            char text[320];
            std::snprintf(text, sizeof text,
                "FREECAM (%s): WASD / QE fly, hold mouse to look, F9 print, F10 place, PGUP / PGDN poses, HOME other model, END save, F8 exit",
                why);
            Notify(text, 6.0f);
        }
    }


    void SaveFreecamShot(int sc)
    {
        Spot ground;
        float feetY = g.fc.p.y - kFrontY;
        if (SpotFor(sc, ground)) feetY = ground.pos.y;
        const Spot spot = SpotFromCamera(g.fc.p, g.fc.yaw, feetY);
        char text[512], lines[256], msg[200];
        std::snprintf(lines, sizeof lines, "spot %d %.3f %.3f %.3f %.2f\ncam %.1f %.1f\n",
                     sc, spot.pos.x, spot.pos.y, spot.pos.z, spot.yaw, g.fc.fov, g.fc.pitch);
        std::snprintf(text, sizeof text,
            "# camera %.3f %.3f %.3f yaw %.2f pitch %.2f fov %.2f\n%s",
            g.fc.p.x, g.fc.p.y, g.fc.p.z, g.fc.yaw, g.fc.pitch, g.fc.fov, lines);
        AppendSaved(text);
        std::snprintf(msg, sizeof msg,
            "CAMERA %.2f %.2f %.2f YAW %.1f PITCH %.1f FOV %.0f (saved to t2r-cz-stage-saved.txt)",
            g.fc.p.x, g.fc.p.y, g.fc.p.z, g.fc.yaw, g.fc.pitch, g.fc.fov);
        Notify(msg, 6.0f);
    }


    bool FreecamTick(int sc, const Vector3& cam, float viewYawDeg, float pose[6], uint64_t now)
    {
        if (!g.fc.chk || now >= g.fc.chk) {
            g.fc.chk = now + 2000;
            const bool allowed = engine::exe_side::Exists("t2r-freecam.txt");
            if (allowed != g.fc.allowed) g.fc.allowed = allowed;
        }
        const auto pad = engine::menu_input::PadButtons();
        const engine::menu_input::PadButtonBits pressed{
            static_cast<uint16_t>(pad.raw & ~g.fc.pbLast.raw) };
        g.fc.pbLast = pad;
        bool toggle = Edge(engine::window::kF8) || Edge(engine::window::kScroll);
        if (pad.l3 && pad.r3) {
            if (!g.fc.l3r3) {
                g.fc.l3r3 = true;
                toggle = true;
            }
        } else if (!pad.l3 && !pad.r3) {
            g.fc.l3r3 = false;
        }
        if (!g.fc.allowed) {
            if (g.fc.on) SetFreecam(false, cam, viewYawDeg, "t2r-freecam.txt removed");
            return false;
        }
        if (g.fc.on && Edge(engine::window::kEscape)) {
            SetFreecam(false, cam, viewYawDeg, "Esc");
            g.fcShield = 1; // let the page latch Esc before it sees the camera return
            return false;
        }
        if (toggle) {
            SetFreecam(!g.fc.on, cam, viewYawDeg, "F8");
            if (!g.fc.on) return false;
        }
        if (!g.fc.on) return false;

        float dt = g.fc.lastMs ? static_cast<float>(now - g.fc.lastMs) / 1000.0f : 0.016f;
        g.fc.lastMs = now;
        dt = std::clamp(dt, 0.001f, 0.1f);
        const float speedKey = Edge(engine::window::kShift) || engine::window::KeyDown(engine::window::kShift) ? 4.0f
            : engine::window::KeyDown(engine::window::kControl) ? 0.15f : 1.0f;

        const bool mouse = engine::window::Focused()
            && ((engine::window::KeyDown(engine::window::kLButton) || engine::window::KeyDown(engine::window::kRButton)));
        POINT cursor{};
        if (mouse && ::GetCursorPos(&cursor)) {
            if (!g.fc.look) {
                g.fc.look = true;
                g.fc.anchor = cursor;
            } else {
                g.fc.yaw -= static_cast<float>(cursor.x - g.fc.anchor.x) * kFreecamLookPx;
                g.fc.pitch += static_cast<float>(cursor.y - g.fc.anchor.y) * kFreecamLookPx;
                ::SetCursorPos(g.fc.anchor.x, g.fc.anchor.y);
            }
        } else {
            g.fc.look = false;
        }
        float rsx = 0.0f, rsy = 0.0f, lsx = 0.0f, lsy = 0.0f, lt = 0.0f, rt = 0.0f;
        engine::menu_input::RightStick(rsx, rsy);
        engine::menu_input::LeftStick(lsx, lsy);
        engine::menu_input::Triggers(lt, rt);
        if (rsx * rsx + rsy * rsy < 0.24f * 0.24f) rsx = rsy = 0.0f;
        if (lsx * lsx + lsy * lsy < 0.24f * 0.24f) lsx = lsy = 0.0f;
        g.fc.yaw += (((engine::window::KeyDown(engine::window::kLeft) ? 1.0f : 0.0f)
                    - (engine::window::KeyDown(engine::window::kRight) ? 1.0f : 0.0f)) * 40.0f * speedKey
                    - rsx * 90.0f) * dt;
        g.fc.pitch += (((engine::window::KeyDown(engine::window::kDown) ? 1.0f : 0.0f)
                     - (engine::window::KeyDown(engine::window::kUp) ? 1.0f : 0.0f)) * 40.0f * speedKey
                     - rsy * 60.0f) * dt;
        g.fc.pitch = ClampPitch(g.fc.pitch);
        g.fc.yaw = WrapDegrees(g.fc.yaw);

        if (engine::window::KeyDown('Z')) g.fc.fov = FovZoom(g.fc.fov, 1, dt);
        if (engine::window::KeyDown('X')) g.fc.fov = FovZoom(g.fc.fov, -1, dt);
        const float rtByte = rt * 255.0f, ltByte = lt * 255.0f;
        if (rtByte > 30.0f)
            g.fc.fov = FovZoom(g.fc.fov, 1, dt * (rtByte - 30.0f) / 225.0f);
        if (ltByte > 30.0f)
            g.fc.fov = FovZoom(g.fc.fov, -1, dt * (ltByte - 30.0f) / 225.0f);

        const float forward = (engine::window::KeyDown('W') ? 1.0f : 0.0f)
            - (engine::window::KeyDown('S') ? 1.0f : 0.0f) + lsy;
        const float right = (engine::window::KeyDown('D') ? 1.0f : 0.0f)
            - (engine::window::KeyDown('A') ? 1.0f : 0.0f) + lsx;
        const float up = (engine::window::KeyDown('E') ? 1.0f : 0.0f)
            - (engine::window::KeyDown('Q') ? 1.0f : 0.0f)
            + (pad.up ? 1.0f : 0.0f) - (pad.down ? 1.0f : 0.0f);
        FreecamMove(g.fc.p, g.fc.yaw, g.fc.pitch, forward, right, up,
                    3.0f * speedKey * dt);

        if (Edge(engine::window::kF9) || pressed.r3) SaveFreecamShot(sc);

        if (!g.fc.rayWait && (Edge(engine::window::kF10) || pressed.y)) {
            const Spot spot = SpotFromCamera(g.fc.p, g.fc.yaw, g.fc.p.y - kFrontY);
            g.fc.gx = spot.pos.x;
            g.fc.gz = spot.pos.z;
            g.fc.ry1 = g.fc.p.y - 30.0f;
            static const float starts[3] = {1.0f, 0.1f, -1.2f};
            float ry0[3] = { g.fc.ry0.x, g.fc.ry0.y, g.fc.ry0.z };
            for (int k = 0; k < 3; ++k) {
                ry0[k] = g.fc.p.y + starts[k];
                g.fc.ray[k] = engine::raycast::KickWorldRay(
                    Vector3(g.fc.gx, ry0[k], g.fc.gz),
                    Vector3(g.fc.gx, g.fc.ry1, g.fc.gz));
            }
            g.fc.ry0 = Vector3{ ry0[0], ry0[1], ry0[2] };
            g.fc.rayWait = 2;
        }
        if (g.fc.rayWait && --g.fc.rayWait == 0) {
            float t = -3.0f;
            float ty[3] = {-1e9f, -1e9f, -1e9f};
            const float ry0[3] = { g.fc.ry0.x, g.fc.ry0.y, g.fc.ry0.z };
            for (int k = 0; k < 3; ++k) {
                const float tk = engine::raycast::RayT(g.fc.ray[k]);
                g.fc.ray[k] = 0;
                ty[k] = tk > 0.002f && tk <= 1.0f
                    ? ry0[k] + (g.fc.ry1 - ry0[k]) * tk : -1e9f;
                if (ty[k] > -1e8f && t < 0.0f) t = ty[k];
            }
            // g.fc.ry1 now carries the chosen ground height for the save.
            const float feet = t >= 0.0f ? t : g.fc.p.y - kFrontY;
            const Spot spot = SpotFromCamera(g.fc.p, g.fc.yaw, feet);
            Vector3 cam, front, back;
            LayoutFromSpot(spot, cam, front, back);
            g.fc.p = cam;
            g.fc.pitch = g.derived.pitch;
            g.fc.fov = g.derived.fov;
            g.tuning.spot[sc] = spot;
            char spotLine[160], text[256], msg[160];
            std::snprintf(spotLine, sizeof spotLine, "spot %d %.3f %.3f %.3f %.2f\n",
                         sc, spot.pos.x, spot.pos.y, spot.pos.z, spot.yaw);
            std::snprintf(text, sizeof text, "# placed (F10)%s\n%s",
                         t >= 0.0f ? "" : " - no ground found under it", spotLine);
            AppendSaved(text);
            std::snprintf(msg, sizeof msg,
                "CHARACTERS PLACED: SPOT %.2f %.2f %.2f YAW %.1f%s",
                spot.pos.x, spot.pos.y, spot.pos.z, spot.yaw, t >= 0.0f ? "" : " (NO GROUND FOUND)");
            Notify(msg, 5.0f);
        }
        PoseBrowse(pressed, now);

        pose[0] = g.fc.p.x;
        pose[1] = g.fc.p.y;
        pose[2] = g.fc.p.z;
        pose[3] = g.fc.yaw;
        pose[4] = g.fc.pitch;
        pose[5] = g.fc.fov;
        return true;
    }


    void ApplyZoom(float pose[6], const Vector3& front, const Vector3& cam,
                    uint64_t now)
    {
        static const struct { float y, w, turn; } framing[CZ_NCAT] = {
            {1.70f, 1.25f, 0}, {1.24f, 2.30f, 0}, {0.52f, 2.30f, 0},
            {1.26f, 2.00f, 180.0f}, {1.63f, 1.00f, 0}, {0.90f, 1.80f, 0},
            {1.63f, 1.00f, 0}, {0, 0, 0}};
        const float baseYaw = pose[3], basePitch = pose[4], baseFov = pose[5];
        float tf = baseFov, tp = 0.0f, ty = 0.0f, tm = 0.0f;
        const int cat = EditingCategory();
        if (Zoomed() && cat >= 0 && cat < CZ_NCAT && framing[cat].w > 0
            && baseFov > 1.0f) {
            const float hy = framing[cat].y * (g.m[g.front].sex ? 0.955f : 1.0f);
            const float dx = front.x - cam.x, dz = front.z - cam.z;
            const float dy = front.y + hy - cam.y;
            const float d = ::engine::math::Len2(dx, dz);
            if (d > 0.5f) {
                float feet = WrapDegrees(std::atan2(dx, dz) / kRad - baseYaw);
                const float part = std::tan(feet * kRad)
                    / std::tan(baseFov * 0.5f * kRad);
                tf = 2.0f * std::atan(framing[cat].w * 0.5f
                    / ::engine::math::Len2(d, dy)) / kRad;
                if (tf > baseFov) tf = baseFov;
                tf = baseFov * std::pow(tf / baseFov, ZoomUse());
                if (tf < 3.0f) tf = 3.0f;
                ty = feet - std::atan(part * std::tan(tf * 0.5f * kRad)) / kRad;
                tp = -std::atan2(dy, d) / kRad - basePitch;
                tm = framing[cat].turn;
            }
        }
        float dt = g.zMs ? static_cast<float>(now - g.zMs) : 0.0f;
        if (dt > 100.0f) dt = 100.0f;
        g.zMs = now;
        const float k = 1.0f - std::exp(-dt / 110.0f);
        if (g.zFov < 1.0f) g.zFov = baseFov;
        g.zFov += (tf - g.zFov) * k;
        g.zDp += (tp - g.zDp) * k;
        g.zDy += (ty - g.zDy) * k;
        g.zMy += (tm - g.zMy) * k;
        pose[4] += g.zDp;
        pose[3] += g.zDy;
        pose[5] = g.zFov;
    }


    void WriteCamera(const float pose[6])
    {
        float quat[4] = {};
        CameraQuat(pose[3] * kRad, pose[4] * kRad, quat);
        CAMERA::SET_CAMERA_POSITION(
            Vector3(pose[0], pose[1], pose[2]),
            Quaternion(quat[0], quat[1], quat[2], quat[3]));
        CAMERA::OVERRIDE_FOV(pose[5]);
    }

} // namespace net::ui::customize::stage
