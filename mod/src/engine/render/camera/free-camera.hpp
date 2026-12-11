#pragma once

#include <cstdint>

// Native debug FREE CAMERA (ext g_fcam_on). While t2r-freecam.txt sits next to the
// exe the camera is detached from the player and flown with the pad's left stick /
// WASD, Q/E yaw, R/F pitch, Space/Ctrl up/down. It writes the camera through
// CAMERA::SET_CAMERA_POSITION; every camera filter of the mod stands aside while it
// runs (as the ext's do under g_fcam_on). The camera starts where the game camera
// was and is handed back when the file goes.
namespace engine::free_camera {

    bool On() noexcept;        // t2r-freecam.txt (re-read every 2 s)
    bool Active() noexcept;    // On() and the state has been taken

    // per frame: read the input, move the camera, write it
    void Tick(float dt);

    // level reload / session reset: drop the state (the next On takes the camera again)
    void Reset();

    // the camera pose it currently shows (false when not active)
    bool Get(float pos[3], float quat[4]) noexcept;

} // namespace engine::free_camera
