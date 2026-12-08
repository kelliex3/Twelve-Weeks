#pragma once

#include <cstdint>

// melee_motion.c: melee rework phase 1 - the single Motion funnel.
// Intercepts mo_write / mo_teleport / mo_rate_dc / mo_cam_* calls, logs which
// sources call them (per-frame, rate-limited per source), and changes nothing
// by default. Opt-out `t2r-motion-log-off.txt` silences the log;
// `t2r-motion-cap.txt` enables capping (off by default). Log prefix "motion:".
// Transcribed to native engine conventions; not runtime-verified.
namespace gameplay::motion {

    inline constexpr bool kLogOnByDefault = true;

    bool On() noexcept;          // t2r-motion-cap.txt present -> capping enabled
    bool LogOn() noexcept;       // logging on unless t2r-motion-log-off.txt

    // ---- motion funnels (ext mo_write / mo_teleport / mo_rate_dc / mo_cam_*) ----
    // mo_write(entity, buf, src, a): puppet motion write. Logs source + size.
    void MoWrite(uint64_t ent, const void* buf, const char* src, int a);
    // mo_teleport(entity, pos, yaw): puppet teleport. Logs source.
    void MoTeleport(uint64_t ent, const float pos[3], float yaw);
    // mo_rate_dc(entity, rate): DC-controlled animation rate. Logs source.
    void MoRateDc(uint64_t ent, float rate);
    // mo_cam_*(dt): camera motion funnel. Logs source.
    void MoCam(float dt);

    // per-frame: flush the rate-limited per-source log
    void Tick(float dt);
    void Reset();

    // ---- native seams (engine) - conservative stubs, integration pending ----
    void EngineMoWrite(uint64_t ent, const void* buf, const char* src, int a);
    void EngineMoTeleport(uint64_t ent, const float pos[3], float yaw);
    float  EngineMoRateDc(uint64_t ent, float rate);
    void   EngineMoCam(float dt);

} // namespace gameplay::motion
