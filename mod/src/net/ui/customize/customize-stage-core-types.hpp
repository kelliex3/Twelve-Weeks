#pragma once

// Stage layout / tuning / light data types.
// Part of customize-stage-core.hpp; include that umbrella header, not this file directly.

namespace net::ui::customize::stage::core {


    inline constexpr int      kScenes = 2;          // menu scene 1 WLF, 2 Seraphites
    inline constexpr uint64_t kFilePollMs = 1000;
    inline constexpr uint64_t kCamReadyMs = 180;    // camera cut under the fade
    inline constexpr int      kSwapMsDef = 800;
    inline constexpr int      kSwapMsMin = 100;
    inline constexpr int      kSwapMsMax = 5000;
    inline constexpr float    kFrontD = 4.24f;
    inline constexpr float    kFrontX = 0.586f;
    inline constexpr float    kFrontY = 0.636f;
    inline constexpr float    kBackD = 5.94f;
    inline constexpr float    kBackX = 2.92f;
    inline constexpr float    kSwapBlendMs = 500.0f;
    inline constexpr int      kRiseMs = 320;
    inline constexpr float    kHideY = 40.0f;
    inline constexpr float    kRad = 3.14159265f / 180.0f;
    inline constexpr float    kLightDef = 0.13f;
    inline constexpr float    kLightStep = 1.10f;
    inline constexpr float    kLightMin = 0.01f;
    inline constexpr float    kLightMax = 4.0f;
    inline constexpr int      kCineCount = 5;
    inline constexpr int      kCineDef = 3;         // C OVERCAST SOFTBOX on both stages

    // Model lifecycle / freecam / input timing from tools/ext/customize_stage.c.
    inline constexpr uint64_t kPreviewHoldMs = 220;     // focused row must rest before previewing
    inline constexpr uint64_t kMinLifeMs = 1200;       // a standing model is not replaced faster
    inline constexpr uint64_t kUnarmMs = 120;
    inline constexpr uint64_t kSpawnGapMs = 500;
    inline constexpr float    kFaceSecs = 4.0f;
    inline constexpr uint64_t kFaceEveryMs = 2000;
    inline constexpr uint64_t kCleanEveryMs = 1000;
    inline constexpr uint64_t kEyesDelayMs = 400;
    inline constexpr uint64_t kEyesEveryMs = 1000;
    inline constexpr float    kEyesSecs = 3.0f;
    inline constexpr float    kEyesDeg = 55.0f;
    inline constexpr float    kPoseDelayMs = 150.0f;
    inline constexpr float    kSwapBlendSecs = 0.5f;
    inline constexpr int      kGraveN = 20;
    inline constexpr int      kGraveRoom = 6;
    inline constexpr int      kPoolKeep = 10;
    inline constexpr uint64_t kKillAgeMs = 5000;
    inline constexpr uint64_t kKillQuietMs = 2000;
    inline constexpr uint64_t kKillGapMs = 800;
    inline constexpr int      kKillQ = 12;
    inline constexpr int      kKillClearFrames = 4;
    inline constexpr int      kHoldFrames = 6;
    inline constexpr float    kFreecamLookPx = 0.12f;
    inline constexpr float    kFreecamFovBase = 0.45f;
    inline constexpr float    kFreecamFovMin = 5.0f;
    inline constexpr float    kFreecamFovMax = 120.0f;

    // tools/ext/customize_stage_layout.h (build 191). Empty scenes use the
    // derived layout; the native owner parses these lines once and lets
    // t2r-cz-stage.txt override them per scene.
    inline constexpr const char* kShippedLayout =
        "model 1 0 -36.219 -8.994 1042.823 -177.86\n"
        "model 1 1 -38.389 -8.990 1046.211 176.20\n"
        "camera 1 -35.613 -7.829 1036.500 -1.80 0.60 40.00\n"
        "wlight 1 0 -36.755 -7.348 1038.831 -36.043 -7.878 1042.823 1.000 0.900 0.780 6.00 40.0 1\n"
        "wlight 1 1 -35.683 -7.098 1046.815 -36.219 -7.494 1042.823 0.700 0.820 1.000 8.00 35.0 0\n"
        "wlight 1 2 0 0 0 0 0 0 0 0 0 0 0 0\n"
        "spose 1 0 npc-mm-ambi-buddy-idle\n"
        "spose 1 1 cap-npc-m-ambi-idle-lean-wall-loop 0.031 0.000 -0.404 0.00\n"
        "model 2 0 280.207 20.064 61.801 -65.60\n"
        "model 2 1 282.777 20.095 62.427 -71.10\n"
        "camera 2 274.204 21.594 64.607 120.00 4.20 40.00\n"
        "wlight 2 0 278.218 21.913 64.311 280.340 21.314 61.022 1.000 0.900 0.780 2.35 40.0 1\n"
        "wlight 2 1 282.195 22.163 59.290 280.207 21.564 61.801 0.700 0.820 1.000 8.00 35.0 0\n"
        "wlight 2 2 0 0 0 0 0 0 0 0 0 0 0 0\n"
        "spose 2 0 npc-mm-ambi-buddy-idle\n"
        "spose 2 1 efj-lounging-idle--male-b -1.200 -0.061 5.393 -147.06\n";

    struct CineLight {
        float az, el, d;
        float r, g, b;
        float i, cone, sh, soft;
    };

    struct Cine {
        const char* name;
        CineLight l[3];
    };

    // ext CZS_CINE (build 191), in setup order A..E. Setup 0 is the layout's
    // own wlight lines, not an entry in this table.
    inline constexpr Cine kCine[kCineCount] = {
        {"A  BACKLIT SUN", {
            {-40, 35, 3.0f, 1.00f, 0.90f, 0.78f, 0.80f, 45, 1, 0.5f},
            {150, 40, 3.5f, 1.00f, 0.93f, 0.82f, 2.00f, 35, 0, 0},
            {55, 10, 3.5f, 0.70f, 0.82f, 1.00f, 0.20f, 60, 0, 0},
        }},
        {"B  SUN KEY", {
            {40, 45, 3.5f, 1.00f, 0.88f, 0.72f, 1.10f, 45, 1, 0},
            {-150, 35, 3.5f, 0.75f, 0.85f, 1.00f, 1.50f, 35, 0, 0},
            {-50, 5, 3.5f, 0.65f, 0.78f, 1.00f, 0.18f, 60, 0, 0},
        }},
        {"C  OVERCAST SOFTBOX", {
            {-15, 50, 3.0f, 0.86f, 0.92f, 1.00f, 0.70f, 70, 1, 1.0f},
            {-160, 45, 3.5f, 0.70f, 0.85f, 1.00f, 1.80f, 35, 0, 0},
            {100, -5, 2.5f, 1.00f, 0.72f, 0.45f, 0.40f, 50, 0, 0},
        }},
        {"D  LOW-KEY", {
            {70, 30, 3.0f, 1.00f, 0.96f, 0.90f, 1.30f, 35, 1, 0},
            {-140, 40, 3.5f, 0.85f, 0.90f, 1.00f, 1.60f, 35, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        }},
        {"E  STUDIO", {
            {-30, 35, 3.0f, 1.00f, 0.97f, 0.94f, 0.80f, 60, 1, 0.8f},
            {180, 50, 3.5f, 1.00f, 1.00f, 1.00f, 0.80f, 40, 0, 0},
            {40, 15, 3.5f, 0.95f, 0.97f, 1.00f, 0.45f, 60, 0, 0.8f},
        }},
    };

    struct Spot {
        Vector3 pos;
        float   yaw = 999.0f;   // degrees; >= 900 = unset
    };
    struct PoseOffset {
        Vector3 pos;
        float   yaw = 0.0f;     // radians
    };
    struct LightRow {
        Vector3 pos;
        Vector3 color{1.0f, 1.0f, 1.0f};
        float   intensity = 0.0f;
        float   cone = 30.0f;
        bool    shadows = false;
    };

    struct Tuning {
        Spot spot[3]{};
        float fov = 40.0f, pitch = 2.0f;
        int   swapMs = kSwapMsDef, swapDir = 1, swapMode = 1;
        bool  lights = true, eyes = true;
        float poseYaw = 0.0f;
        char  face[24] = "neutral";
        char  cls[2][32] = {"Pirate", "Pirate"};
        char  arch[2][40] = {"militia-pistol-light", "scar-light"};
        char  look[2][40] = {"", ""};
        char  fpose[2][2][48] = {{"", ""}, {"", ""}};
        char  spose[3][2][48] = {
            {{}, {}},
            {{"npc-mm-ambi-buddy-idle"}, {"cap-npc-m-ambi-idle-lean-wall-loop"}},
            {{"npc-mm-ambi-buddy-idle"}, {"efj-lounging-idle--male-b"}},
        };
        PoseOffset sapo[3][2] = {
            {{}, {}},
            {{}, {Vector3{0.031f, 0.0f, -0.404f}, 0.0f}},
            {{}, {Vector3{-1.2f, -0.061f, 5.393f}, -2.5674f}},
        };
        char  pose[2][4][40] = {
            {{"rogue-mode-rattler-factions"}, {"efj-lounging-idle--male-a"},
             {"gen-market-group-01-buyer-m"}, {}},
            {{"rogue-mode-scar-archer"}, {"npc-standing-ambi-idle"},
             {"efj-lounging-idle--female-a"}, {"gen-market-group-01-buyer-f"}},
        };
        LightRow light[3] = {
            {Vector3{-1.5f, 2.3f, 1.4f}, Vector3{1.00f, 0.90f, 0.78f}, 6.0f, 40.0f, true},
            {Vector3{3.4f, 2.1f, 7.6f}, Vector3{0.70f, 0.82f, 1.00f}, 8.0f, 35.0f, false},
            {Vector3{-0.6f, 2.6f, 3.6f}, Vector3{1.00f, 0.92f, 0.82f}, 3.0f, 30.0f, false},
        };
    };

    // Scene Editor absolute layout lines (customize_stage_layout.h /
    // t2r-cz-stage.txt). Missing parts stay unset so the derived layout can
    // fill them, exactly like czs_abs_line() / czs_abs_on().
    struct ModelRow {
        Vector3 pos;
        float   yaw = 0.0f;   // degrees
    };
    struct CameraRow {
        Vector3 pos;
        float   yaw = 0.0f, pitch = 0.0f, fov = 0.0f;
    };
    struct WorldLight {
        Vector3 pos, target, color;
        float   intensity = 0.0f, cone = 0.0f;
        bool    shadows = false;
    };

    struct Layout {
        int   scene = 0;              // the menu scene these absolute lines describe
        bool  model[2] = {false, false};
        bool  camera = false;
        bool  light[3] = {false, false, false};
        ModelRow  mv[2];
        CameraRow cv;
        WorldLight lv[3];

        [[nodiscard]] bool Complete(int sc) const noexcept
        {
            return sc >= 1 && sc <= kScenes && scene == sc && model[0] && camera;
        }
    };

    struct LightSettings {
        std::array<float, 2> strength{kLightDef, kLightDef};
        std::array<int, 2>   setup{kCineDef, kCineDef};
        std::array<std::array<float, kCineCount + 1>, 2> setupK{{
            {{0, 1, 1, 1, 1, 1}},
            {{0, 1, 1, 1, 1, 1}},
        }};
    };

    struct Derived {
        bool    valid = false;
        Vector3 cam;
        float   yaw = 0.0f;             // radians, the view direction
        Vector3 front;                 // feet
        Vector3 back;
        float   frontRest = 0.0f;       // radians, facing at rest
        float   backRest = 0.0f;
        float   pitch = 0.0f, fov = 0.0f;
    };

    struct SwapFrame {
        Vector3 front;
        Vector3 back;
        bool    done = false;
    };

} // namespace net::ui::customize::stage::core
