#pragma once

#include "net/protocol/net-protocol.hpp"
#include <cstdint>

// pairtest.c: automated paired-move test harness (dev only). A (attacker) reads
// t2r-pairtest.txt and drives real executions / shivs / takedowns / revives /
// dodges against B; B obeys A's dev-only messages (type 0x92) only while
// t2r-pairtest-target.txt exists next to the exe.
//
// This module is the wire protocol + the TARGET side (B). The attacker's job
// engine (job parsing, placement, the per-move state machine) is a later pass.
namespace gameplay::pairtest {

    inline constexpr uint8_t kMsgPairtest = NEVT_PAIRTEST;
    inline constexpr int kMaxJob = 64;

    enum JobKind : int { kExec = 1, kShiv, kTakedown, kRevive, kDodge };
    // target ops (ext PT_*)
    enum TargetOp : int {
        kHeal = 1, kTp, kStun, kDownSelf, kUp, kHp, kStatusReq, kStatus, kDodgeArm
    };

    // One parsed job of the attacker's command file (ext pt_job).
    struct Job {
        int kind = 0, sub = 0, slot = -1, side = -1, female = 0, waitS = 7;
        int hasSpot = 0, hasFace = 0, down = 0, late = 0, none = 0, oneshot = 0, extkey = 0;
        float dist = 0.0f, hp = 12.0f, face = 0.0f, spot[3] = {};
        char weapon[48] = {};
        char text[110] = {};
    };

    // The target file is present (this instance obeys A's messages).
    bool TargetMode() noexcept;

    // The attacker's side: read t2r-pairtest.txt once (then delete it) and parse
    // its jobs. Returns the job count (0 = no file / nothing valid).
    int Load();
    int JobCount() noexcept;
    const Job* JobAt(int i) noexcept;
    int SlotDefault() noexcept;

    // The job's target slot (explicit, the file's default, or the first other
    // live player) and the weapon it gives / draws first (0 = none).
    int PickSlot(const Job* j) noexcept;
    uint64_t WeaponSid(const Job* j) noexcept;

    // The ps watch (both instances): every paired move we play a half of - its
    // START / END / KILLPT / VICDEAD / DIED / CAMERA lines and a SUMMARY.
    void WatchTick(uint64_t nowMs);

    // The hand holds what the job wants (or empty hands for an unarmed job).
    bool HandOk(const Job* j) noexcept;
    // Put A at `side` (0 front, 1 behind, 2 left, 3 right of the target's
    // facing) `dist` m away, facing it. 1 = moved.
    int PlaceSide(uint32_t slot, int side, float dist) noexcept;

    // The attacker's per-job state machine (ext PST_*): pick the target,
    // prepare it, place ourselves, trigger the move through the game's own
    // press path, wait for the pair, then the job's tail. Returns 1 when the
    // whole list is done.
    int RunAttacker(uint64_t nowMs);

    // Poll the side files (2 s) - both sides.
    void Poll(uint64_t nowMs);
    // Per frame: the target side's status and stance upkeep.
    void Tick(uint64_t nowMs);
    // Wire receive (MSG_PAIRTEST 0x92).
    void Recv(uint8_t from, const uint8_t* buf, uint64_t len);
    void Reset();

    // ---- native seams -----------------------------------------------------
    // Send one dev message to every peer (the ext's g_send_tramp).
    void SendMsg(uint8_t op, uint8_t k, uint8_t target, uint8_t flags, const float f[4]) noexcept;
    // Our current stance flags (ext pt_flags_now).
    int  FlagsNow() noexcept;
    // Teleport our body (ext pt_tp: teleport_player_to).
    void TeleportPlayer(const float pos[3], float yawRad) noexcept;

} // namespace gameplay::pairtest
