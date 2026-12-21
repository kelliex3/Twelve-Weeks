#pragma once

// Pure stage rules: geometry, light slots, derive and swap.
// Part of customize-stage-core.hpp; include that umbrella header, not this file directly.

namespace net::ui::customize::stage::core {

    // A world locator packed the way the engine's animate_ ap-reference expects:
    // position xyz + quaternion xyzw. apReference is relative to the stand
    // place's rotation, exactly like ext's CZS.sapo / czs_pose_play().
    [[nodiscard]] inline float WrapRadians(float a) noexcept
    {
        while (a > 3.14159265f) a -= 6.2831853f;
        while (a < -3.14159265f) a += 6.2831853f;
        return a;
    }

    inline void ApReference7(const Vector3& place, float yaw, const PoseOffset& apo,
                             float poseYawRad, float out[7]) noexcept
    {
        if (!out) return;
        const float y = yaw + poseYawRad;
        float rot[2];
        ::engine::math::RotateXZ(apo.pos.x, apo.pos.z, -y, rot);   // the ext's (x*c+z*s, -x*s+z*c)
        out[0] = place.x + rot[0];
        out[1] = place.y + apo.pos.y;
        out[2] = place.z + rot[1];
        const float apYaw = y + apo.yaw;
        float qy[4];
        ::engine::math::QuatFromYaw(apYaw, qy);
        out[3] = 0.0f;
        out[4] = qy[1];
        out[5] = 0.0f;
        out[6] = qy[3];
    }

    // Camera quaternion: yaw(Y) * pitch(X). With +Z forward this produces the
    // ext's view vector (sin yaw cos pitch, -sin pitch, cos yaw cos pitch).
    inline void CameraQuat(float yawRad, float pitchRad, float out[4]) noexcept
    {
        if (!out) return;
        ::engine::math::QuatFromYawPitch(yawRad, pitchRad, out);
    }

    [[nodiscard]] inline float WrapDegrees(float a) noexcept
    {
        while (a > 180.0f) a -= 360.0f;
        while (a < -180.0f) a += 360.0f;
        return a;
    }

    [[nodiscard]] inline float ClampPitch(float pitch) noexcept
    {
        return std::clamp(pitch, -89.0f, 89.0f);
    }

    // Exponential fov zoom. `dir` is +1 for Z / RT (closer) and -1 for X / LT.
    [[nodiscard]] inline float FovZoom(float fov, int dir, float seconds) noexcept
    {
        const float dt = std::clamp(seconds, 0.0f, 0.1f);
        const float k = std::pow(kFreecamFovBase, dt);
        const float next = dir > 0 ? fov * k : fov / k;
        return std::clamp(next, kFreecamFovMin, kFreecamFovMax);
    }

    // The pose browser steps over only playable clips. -1 is "not picked yet";
    // from there forward starts at 0 and backward starts at the last entry.
    [[nodiscard]] inline int NextPoseIndex(int current, int count, int dir) noexcept
    {
        if (count <= 0) return -1;
        const int from = current < 0 ? (dir > 0 ? -1 : 0) : current;
        int i = (from + dir + count * 4) % count;
        if (i < 0) i += count;
        return i;
    }

    // Free-flight along the view and its right vector, with world-up on E / Q.
    // `speed` already includes Shift / Ctrl and the frame delta.
    inline void FreecamMove(Vector3& pos, float yawDeg, float pitchDeg,
                            float forward, float right, float up,
                            float speed) noexcept
    {
        const float y = yawDeg * kRad, p = pitchDeg * kRad;
        const float cp = std::cos(p);
        float fwd[2];
        ::engine::math::YawForwardXZ(y, fwd);
        const float fx = fwd[0] * cp, fz = fwd[1] * cp;
        const float rx = -std::cos(y), rz = std::sin(y);
        pos.x += (fx * forward + rx * right) * speed;
        pos.y += (-std::sin(p) * forward + up) * speed;
        pos.z += (fz * forward + rz * right) * speed;
    }

    // Inverse of LayoutFromSpot(): put the front feet back in front of a camera.
    inline Spot SpotFromCamera(const Vector3& cam, float yawDeg,
                               float feetY) noexcept
    {
        const float y = yawDeg * kRad;
        float fwd[2];
        ::engine::math::YawForwardXZ(y, fwd);
        const float fx = fwd[0], fz = fwd[1];
        const float rx = std::cos(y), rz = -std::sin(y);
        Spot spot;
        spot.pos = Vector3{cam.x + fx * kFrontD + rx * kFrontX, feetY,
                           cam.z + fz * kFrontD + rz * kFrontX};
        spot.yaw = WrapDegrees(yawDeg);
        return spot;
    }

    // The menu scene is not exposed by a native; the current faction is the
    // closest available proxy, with the edited faction as the fallback.
    [[nodiscard]] inline int SceneFor(int currentSide, int editFac) noexcept
    {
        if (currentSide >= 0 && currentSide < kScenes) return currentSide + 1;
        if (editFac >= 0 && editFac < kScenes) return editFac + 1;
        return 0;
    }

    // One photo-mode runtime light slot, before the byte-level write.
    struct LightSlot {
        Vector3 pos{0, 0, 0};
        float   posW = 1.0f;
        Vector3 target{0, 0, 0};
        float   targetW = 1.0f;
        Vector3 color;
        float   intensity = 0.0f;
        float   cone = 0.0f;
        float   soft = 0.0f;
        bool    shadows = false;
        bool    enabled = false;
    };

    // Cinematic setup i around the front model's chest, relative to the
    // camera's ground-plane direction. Setup 0 is the layout's own lights.
    inline void CineSlots(int setup, const Vector3& front, const Vector3& cam,
                          float strength, LightSlot out[3]) noexcept
    {
        if (!out) return;
        for (int i = 0; i < 3; ++i) out[i] = LightSlot{};
        if (setup < 1 || setup > kCineCount) return;
        const Vector3 chest{front.x, front.y + 1.35f, front.z};
        float hx = cam.x - front.x, hz = cam.z - front.z;
        float hl = ::engine::math::Len2(hx, hz);
        if (hl < 0.01f) { hx = front.x - cam.x; hz = front.z - cam.z; hl = 1.0f; }
        hx /= hl; hz /= hl;
        for (int i = 0; i < 3; ++i) {
            const CineLight& p = kCine[setup - 1].l[i];
            LightSlot& q = out[i];
            q = LightSlot{};
            if (p.i <= 0.0f) continue;
            const float az = p.az * kRad, el = p.el * kRad;
            float rot[2];
            ::engine::math::RotateXZ(hx, hz, az, rot);
            const float dx = rot[0];
            const float dz = rot[1];
            float dir3[3];
            ::engine::math::ElevateXZ(dx, dz, el, dir3);
            q.pos = Vector3{chest.x + p.d * dir3[0],
                            chest.y + p.d * dir3[1],
                            chest.z + p.d * dir3[2]};
            q.target = Vector3{chest.x, chest.y + (i == 1 ? 0.15f : 0.0f), chest.z};
            q.color = Vector3{p.r, p.g, p.b};
            q.intensity = p.i * strength;
            q.cone = p.cone;
            q.soft = p.soft;
            q.shadows = p.sh > 0.5f;
            q.enabled = true;
        }
    }

    // The layout's three world lights. Slot 2 stays dark; slot 1 mirrors the
    // key across the front chest when the Scene Editor gave a key line.
    inline void LayoutSlots(const Layout& layout, int scene, const Vector3& cam,
                            const Vector3& front, const Vector3& back,
                            const LightRow relative[3], float strength,
                            LightSlot out[3]) noexcept
    {
        if (!relative || !out) return;
        const bool abs = layout.Complete(scene);
        const float yaw = abs ? layout.cv.yaw * kRad : 0.0f;
        float fwd[2];
        ::engine::math::YawForwardXZ(yaw, fwd);
        const float fx = fwd[0], fz = fwd[1];
        const float rx = fwd[1], rz = -fwd[0];
        const Vector3 chest{front.x, front.y + 1.35f, front.z};
        for (int i = 0; i < 3; ++i) {
            out[i] = LightSlot{};
            if (i == 2) continue;
            const Vector3& aim = i == 0 ? front : back;
            LightRow l = relative[i];
            if (abs && i == 1) {
                if (!layout.light[0]) continue;
                const WorldLight& k = layout.lv[0];
                out[i].pos = Vector3{2.0f * chest.x - k.pos.x, k.pos.y + 0.25f,
                                     2.0f * chest.z - k.pos.z};
                out[i].target = Vector3{chest.x, chest.y + 0.15f, chest.z};
                if (layout.light[1] && layout.lv[1].intensity > 0.0f) {
                    l.color = layout.lv[1].color;
                    l.intensity = layout.lv[1].intensity;
                    l.cone = layout.lv[1].cone;
                    l.shadows = layout.lv[1].shadows;
                }
            } else if (abs) {
                if (!layout.light[i]) continue;
                const WorldLight& w = layout.lv[i];
                out[i].pos = w.pos;
                out[i].target = w.target;
                l.color = w.color;
                l.intensity = w.intensity;
                l.cone = w.cone;
                l.shadows = w.shadows;
            } else {
                out[i].pos = Vector3{cam.x + rx * l.pos.x + fx * l.pos.z,
                                     aim.y + l.pos.y,
                                     cam.z + rz * l.pos.x + fz * l.pos.z};
                out[i].target = Vector3{aim.x, aim.y + 1.25f, aim.z};
            }
            out[i].color = l.color;
            out[i].intensity = l.intensity * strength;
            out[i].cone = l.cone;
            out[i].soft = 0.0f;
            out[i].shadows = l.shadows;
            out[i].enabled = l.intensity > 0.0f;
        }
    }

    // Graveyard / kill queue decisions. The ext holds removals back until the
    // stage has been quiet from spawns and earlier removals.
    [[nodiscard]] inline bool CanSpawn(uint64_t now, uint64_t lastSpawn,
                                       bool killPending, uint64_t framesSinceKill) noexcept
    {
        return !killPending && framesSinceKill > static_cast<uint64_t>(kKillClearFrames)
            && (lastSpawn == 0 || now >= lastSpawn + kSpawnGapMs);
    }

    [[nodiscard]] inline bool CanRetire(uint64_t now, uint64_t spawnAt,
                                        uint64_t lastSpawn, uint64_t lastKill,
                                        bool killPending, int parked,
                                        bool pageUp) noexcept
    {
        const int keep = pageUp ? kPoolKeep : 0;
        return now >= spawnAt + kKillAgeMs && parked > keep && !killPending
            && (lastSpawn == 0 || now - lastSpawn >= kKillQuietMs)
            && (lastKill == 0 || now - lastKill >= kKillGapMs);
    }

    [[nodiscard]] inline bool SceneForFactionIsValid(int scene) noexcept
    {
        return scene >= 1 && scene <= kScenes;
    }

    [[nodiscard]] inline int ClampSwapMs(int ms) noexcept
    {
        return std::clamp(ms, kSwapMsMin, kSwapMsMax);
    }

    [[nodiscard]] inline int SwapDir(int dir) noexcept { return dir < 0 ? -1 : 1; }

    // ext czs_ease(): smoothstep, clamped before the cubic.
    [[nodiscard]] inline float Ease(float t) noexcept
    {
        t = std::clamp(t, 0.0f, 1.0f);
        return ::engine::math::SmoothStep(t);
    }

    [[nodiscard]] inline float PercentToStrength(float percent) noexcept
    {
        return std::clamp(percent / 100.0f, kLightMin, kLightMax);
    }

    [[nodiscard]] inline float StepStrength(float k, int dir) noexcept
    {
        return std::clamp(dir > 0 ? k * kLightStep : k / kLightStep,
                          kLightMin, kLightMax);
    }

    [[nodiscard]] inline int NextSetup(int setup) noexcept
    {
        return (setup + 1) % (kCineCount + 1);
    }

    [[nodiscard]] inline const char* SetupName(int setup) noexcept
    {
        return setup >= 1 && setup <= kCineCount ? kCine[setup - 1].name : "YOUR LAYOUT";
    }

    [[nodiscard]] inline float ActiveStrength(const LightSettings& s, int stage) noexcept
    {
        if (stage != 0 && stage != 1) return kLightDef;
        const int n = s.setup[stage];
        return n >= 0 && n <= kCineCount ? s.setupK[stage][n] : kLightDef;
    }

    // ext czs_face(): atan2(camera - model), radians; 0 = +Z toward the camera.
    [[nodiscard]] inline float FaceYaw(const float from[3], const float cam[3]) noexcept
    {
        if (!from || !cam) return 0.0f;
        return ::engine::math::YawXZ(cam[0] - from[0], cam[2] - from[2]);
    }

    // ext czs_layout(): camera behind / above the front feet, back model along
    // the view line and to the right. forward = (sin yaw, 0, cos yaw).
    inline void LayoutFromSpot(const Spot& spot, Vector3& cam,
                               Vector3& front, Vector3& back) noexcept
    {
        const float yaw = spot.yaw * kRad;
        float fwd[2];
        ::engine::math::YawForwardXZ(yaw, fwd);
        const float fx = fwd[0], fz = fwd[1];
        const float rx = fwd[1], rz = -fwd[0];
        cam = Vector3{spot.pos.x - fx * kFrontD - rx * kFrontX,
                      spot.pos.y + kFrontY,
                      spot.pos.z - fz * kFrontD - rz * kFrontX};
        front = spot.pos;
        back = Vector3{spot.pos.x + fx * (kBackD - kFrontD) + rx * (kBackX - kFrontX),
                       spot.pos.y,
                       spot.pos.z + fz * (kBackD - kFrontD) + rz * (kBackX - kFrontX)};
    }

    // The absolute layout wins per scene; otherwise a configured spot is used.
    // The engine's hidden menu player locator is unavailable natively, so an
    // unset spot leaves the stage inert instead of deriving one.
    [[nodiscard]] inline Derived MakeDerived(const Layout& layout, int scene,
                                             const Tuning& t) noexcept
    {
        Derived d;
        if (scene < 1 || scene > kScenes) return d;
        if (layout.Complete(scene)) {
            d.valid = true;
            d.cam = layout.cv.pos;
            d.front = layout.mv[0].pos;
            d.yaw = layout.cv.yaw * kRad;
            d.pitch = layout.cv.pitch;
            d.fov = layout.cv.fov;
            d.frontRest = layout.mv[0].yaw * kRad;
            if (layout.model[1]) {
                d.back = layout.mv[1].pos;
                d.backRest = layout.mv[1].yaw * kRad;
            } else if (t.spot[scene].yaw < 900.0f) {
                // ext keeps the derived back place when the editor gave only
                // the front model and camera; that model still faces the camera.
                Vector3 spotCam, spotFront, spotBack;
                LayoutFromSpot(t.spot[scene], spotCam, spotFront, spotBack);
                d.back = spotBack;
                d.backRest = FaceYaw(&spotBack.x, &d.cam.x);
            } else {
                d.backRest = d.yaw;
            }
            return d;
        }
        if (t.spot[scene].yaw >= 900.0f) return d;
        Vector3 cam, front, back;
        LayoutFromSpot(t.spot[scene], cam, front, back);
        if (!layout.model[1]) {
            // ext keeps the derived back place when the editor only gave the
            // front model and camera.
            d.back = back;
        }
        d.valid = true;
        d.cam = cam;
        d.front = front;
        d.yaw = t.spot[scene].yaw * kRad;
        d.pitch = t.pitch;
        d.fov = t.fov;
        d.frontRest = FaceYaw(&d.front.x, &d.cam.x);
        d.backRest = FaceYaw(&d.back.x, &d.cam.x);
        return d;
    }

    // ext czs_tick()'s two-circle exchange. The incoming model rises on its
    // old clip for CZS_RISE_MS before it starts moving; both arrive together.
    [[nodiscard]] inline SwapFrame SwapPositions(const Vector3& fp, const Vector3& bp,
                                                 uint64_t elapsedMs, int swapMs,
                                                 int dir, bool rise) noexcept
    {
        SwapFrame f;
        const int ms = ClampSwapMs(swapMs);
        const uint64_t el = std::min<uint64_t>(elapsedMs, static_cast<uint64_t>(ms));
        if (elapsedMs >= static_cast<uint64_t>(ms)) {
            // ext snaps to the destination SLOTS (front <- fp, back <- bp) and
            // flips the displayed faction only after the circle is complete.
            f.front = fp; f.back = bp;
            f.done = true;
            return f;
        }
        const uint64_t riseMs = rise ? static_cast<uint64_t>(kRiseMs) : 0;
        const float t = Ease(static_cast<float>(el) / static_cast<float>(ms));
        const uint64_t denom = static_cast<uint64_t>(ms) > riseMs + 100
                             ? static_cast<uint64_t>(ms) - riseMs : 100;
        const float t2 = el <= riseMs ? 0.0f
            : Ease(static_cast<float>(el - riseMs) / static_cast<float>(denom));
        const float mx = (fp.x + bp.x) * 0.5f, mz = (fp.z + bp.z) * 0.5f;
        const float ox = fp.x - mx, oz = fp.z - mz;
        const float a = -static_cast<float>(SwapDir(dir)) * 3.14159265f * t;
        const float c = std::cos(a), s = std::sin(a);
        f.front.x = mx + ox * c + oz * s;
        f.front.z = mz - ox * s + oz * c;
        f.front.y = fp.y + (bp.y - fp.y) * t;
        const float a2 = -static_cast<float>(SwapDir(dir)) * 3.14159265f * t2;
        const float c2 = std::cos(a2), s2 = std::sin(a2);
        f.back.x = mx - ox * c2 - oz * s2;
        f.back.z = mz + ox * s2 - oz * c2;
        f.back.y = bp.y + (fp.y - bp.y) * t2;
        return f;
    }

} // namespace net::ui::customize::stage::core
