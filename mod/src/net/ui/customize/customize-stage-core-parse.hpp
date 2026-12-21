#pragma once

// Sidecar parsers and writers.
// Part of customize-stage-core.hpp; include that umbrella header, not this file directly.

namespace net::ui::customize::stage::core {

    namespace detail {

        inline void Copy(char* dst, size_t cap, const char* src) noexcept
        {
            if (!dst || cap == 0) return;
            if (!src || std::strcmp(src, "-") == 0) { dst[0] = 0; return; }
            std::snprintf(dst, cap, "%s", src);
        }

        inline bool ParseFpose(const char* ln, Tuning& t) noexcept
        {
            int fc = 0, sx = 0;
            char c[48];
            if (std::sscanf(ln, "fpose %d %d %47s", &fc, &sx, c) != 3
                || fc < 0 || fc > 1 || sx < 0 || sx > 1) return false;
            Copy(t.fpose[fc][sx], sizeof t.fpose[fc][sx], c);
            return true;
        }

        inline bool ParseSpose(const char* ln, Tuning& t) noexcept
        {
            int sc = 0, sl = 0;
            char c[48];
            float a[4] = {0, 0, 0, 0};
            const int n = std::sscanf(ln, "spose %d %d %47s %f %f %f %f",
                                      &sc, &sl, c, &a[0], &a[1], &a[2], &a[3]);
            if ((n != 3 && n != 7) || sc < 1 || sc > kScenes || sl < 0 || sl > 1)
                return false;
            Copy(t.spose[sc][sl], sizeof t.spose[sc][sl], c);
            a[3] *= kRad;
            t.sapo[sc][sl] = PoseOffset{Vector3{a[0], a[1], a[2]}, a[3]};
            return true;
        }

        inline bool ParsePoseList(const char* ln, Tuning& t) noexcept
        {
            if (std::strncmp(ln, "pose ", 5) != 0 || (ln[5] != '0' && ln[5] != '1'))
                return false;
            const int sx = ln[5] - '0';
            char buf[192];
            std::snprintf(buf, sizeof buf, "%s", ln + 6);
            for (int k = 0; k < 4; ++k) t.pose[sx][k][0] = 0;
            int n = 0;
            for (char* w = std::strtok(buf, " \t\r\n"); w && n < 4;
                 w = std::strtok(nullptr, " \t\r\n"))
                if (std::strcmp(w, "-") != 0) Copy(t.pose[sx][n++], 40, w);
            return true;
        }

    } // namespace detail

    // One t2r-cz-stage.txt line. Absolute model/camera/wlight lines are parsed
    // by ParseLayoutLine() into a separate Layout first, like ext's reader.
    inline bool ParseStageLine(const char* ln, Tuning& t) noexcept
    {
        if (!ln || !*ln) return false;
        if (detail::ParseFpose(ln, t) || detail::ParseSpose(ln, t)
            || detail::ParsePoseList(ln, t)) return true;

        int sc = 0, fc = 0, ms = 0, dir = 0;
        float v[4] = {0, 0, 0, 0}, w[9] = {0};
        char a[40] = "", b[40] = "";
        if (std::sscanf(ln, "spot %d %f %f %f %f", &sc, &v[0], &v[1], &v[2], &v[3]) == 5
            && sc >= 0 && sc < 3) {
            t.spot[sc] = Spot{Vector3{v[0], v[1], v[2]}, v[3]};
            return true;
        }
        if (std::sscanf(ln, "cam %f %f", &v[0], &v[1]) == 2
            && v[0] > 5.0f && v[0] < 120.0f) {
            t.fov = v[0]; t.pitch = v[1];
            return true;
        }
        if (std::sscanf(ln, "swap %d %d", &ms, &dir) == 2) {
            t.swapMs = ClampSwapMs(ms);
            t.swapDir = SwapDir(dir);
            return true;
        }
        if (std::sscanf(ln, "face %23s", a) == 1) { detail::Copy(t.face, sizeof t.face, a); return true; }
        if (std::sscanf(ln, "eyes %d", &fc) == 1) { t.eyes = fc != 0; return true; }
        if (std::sscanf(ln, "lights %d", &fc) == 1) { t.lights = fc != 0; return true; }
        if (std::sscanf(ln, "poseyaw %f", &v[0]) == 1) { t.poseYaw = v[0]; return true; }
        if (std::sscanf(ln, "swapmode %d", &fc) == 1) { t.swapMode = fc != 0; return true; }
        if (std::sscanf(ln, "npc %d %39s %39s", &fc, a, b) == 3 && (fc == 0 || fc == 1)) {
            detail::Copy(t.cls[fc], sizeof t.cls[fc], a);
            detail::Copy(t.arch[fc], sizeof t.arch[fc], b);
            return true;
        }
        if (std::sscanf(ln, "look %d %39s", &fc, a) == 2 && (fc == 0 || fc == 1)) {
            detail::Copy(t.look[fc], sizeof t.look[fc], a);
            return true;
        }
        if (std::sscanf(ln, "light %d %f %f %f %f %f %f %f %f %f", &fc,
                        &w[0], &w[1], &w[2], &w[3], &w[4], &w[5], &w[6], &w[7], &w[8]) == 10
            && fc >= 0 && fc < 3) {
            t.light[fc] = LightRow{Vector3{w[0], w[1], w[2]},
                                   Vector3{w[3], w[4], w[5]},
                                   w[6], w[7], w[8] > 0.5f};
            return true;
        }
        return false;
    }

    inline bool ParseLayoutLine(const char* ln, Layout& layout) noexcept
    {
        if (!ln || !*ln) return false;
        int sc = 0, k = 0;
        float v[12] = {0};
        if (std::sscanf(ln, "model %d %d %f %f %f %f", &sc, &k,
                        &v[0], &v[1], &v[2], &v[3]) == 6
            && sc >= 1 && sc <= kScenes && (k == 0 || k == 1)) {
            layout.mv[k] = ModelRow{Vector3{v[0], v[1], v[2]}, v[3]};
            layout.scene = sc;
            layout.model[k] = true;
            return true;
        }
        if (std::sscanf(ln, "camera %d %f %f %f %f %f %f", &sc,
                        &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]) == 7
            && sc >= 1 && sc <= kScenes && v[5] > 5.0f && v[5] < 120.0f) {
            layout.cv = CameraRow{Vector3{v[0], v[1], v[2]}, v[3], v[4], v[5]};
            layout.scene = sc;
            layout.camera = true;
            return true;
        }
        if (std::sscanf(ln, "wlight %d %d %f %f %f %f %f %f %f %f %f %f %f %f", &sc, &k,
                        &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7],
                        &v[8], &v[9], &v[10], &v[11]) == 14
            && sc >= 1 && sc <= kScenes && k >= 0 && k < 3) {
            layout.lv[k] = WorldLight{Vector3{v[0], v[1], v[2]},
                                      Vector3{v[3], v[4], v[5]},
                                      Vector3{v[6], v[7], v[8]},
                                      v[9], v[10], v[11] > 0.5f};
            layout.scene = sc;
            layout.light[k] = true;
            return true;
        }
        return false;
    }

    // One t2r-cz-light.txt line. The owner writes the same format back when L
    // or [ / ] changes the stage lights during a visit.
    inline bool ParseLightLine(const char* ln, LightSettings& s) noexcept
    {
        if (!ln || !*ln) return false;
        char key[16] = "";
        float v = 0.0f, w = 0.0f;
        const int n = std::sscanf(ln, "%15s %f %f", key, &v, &w);
        if (n == 3 && (!std::strcmp(key, "wlf-setup") || !std::strcmp(key, "scar-setup"))) {
            const int stage = key[0] == 's' ? 1 : 0;
            const int setup = static_cast<int>(v);
            if (setup < 0 || setup > kCineCount) return false;
            s.setup[stage] = setup;
            if (setup && w >= 1.0f && w <= 400.0f)
                s.setupK[stage][setup] = PercentToStrength(w);
            return true;
        }
        if (n == 2 && v >= 1.0f && v <= 400.0f) {
            if (!std::strcmp(key, "wlf")) s.strength[0] = PercentToStrength(v);
            else if (!std::strcmp(key, "scar")) s.strength[1] = PercentToStrength(v);
            else return false;
            return true;
        }
        if (std::sscanf(ln, "%f", &v) == 1 && v >= 1.0f && v <= 400.0f) {
            s.strength[0] = s.strength[1] = PercentToStrength(v);
            return true;
        }
        return false;
    }

    // Exact t2r-cz-light.txt write format; setup 0 prints 100 % because setup
    // strength has no meaning until a cinematic setup is selected.
    inline void FormatLightFile(const LightSettings& s, char* out, size_t cap) noexcept
    {
        if (!out || cap == 0) return;
        std::snprintf(out, cap,
                      "wlf %.1f\nscar %.1f\n"
                      "wlf-setup %d %.1f\n"
                      "scar-setup %d %.1f\n",
                      s.strength[0] * 100.0f, s.strength[1] * 100.0f,
                      s.setup[0], (s.setup[0] ? s.setupK[0][s.setup[0]] : 1.0f) * 100.0f,
                      s.setup[1], (s.setup[1] ? s.setupK[1][s.setup[1]] : 1.0f) * 100.0f);
    }

    // t2r-cz-stage-saved.txt lines written by the freecam F9 / F10 helpers.
    inline void FormatStageSpot(int scene, const Spot& spot, float fov, float pitch,
                                char* out, size_t cap) noexcept
    {
        if (!out || cap == 0 || !SceneForFactionIsValid(scene)) { if (out) out[0] = 0; return; }
        std::snprintf(out, cap, "spot %d %.3f %.3f %.3f %.2f\ncam %.1f %.1f\n",
                      scene, spot.pos.x, spot.pos.y, spot.pos.z, spot.yaw, fov, pitch);
    }

} // namespace net::ui::customize::stage::core
