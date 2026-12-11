#pragma once

#include <cstdint>

#include "gameplay/melee/mv3/types.hpp"

// mv3_glue.c: melee v3 engine glue (spec re/melee-v3.md, contract mv3.h). Owns:
//  - the switch: t2r-melee-v3.txt = v3 on (default off);
//  - our per-frame input for the sim (engine commands only, F on the keyboard,
//    stick rotated into the body frame);
//  - bubble decisions (propose with a standing enemy within 2.5 m when either of
//    us presses melee / swings; end on downs, > 4 m for 1 s, a raised gun, match
//    over, stalls);
//  - confirmed damage: a sim hit on us goes through the real receive path once
//    its frame is confirmed (rollback can no longer take it back);
//  - presentation dispatch (mv3_anim) and the stand-down gate every older melee
//    layer asks at its entry (`Stand*`).
//
// The rollback netcore is header-only in mv3/net-core.hpp; this TU owns its
// instance and supplies the Mv3nIo callbacks. Log "mv3:". Not runtime-verified.
namespace gameplay::mv3_glue {

    inline constexpr int      kMaxPeers     = 8;
    inline constexpr float    kProposeR     = 2.5f;   // a press / swing this close starts a bubble
    inline constexpr float    kKeepR        = 4.0f;   // the bubble holds while an enemy is this close
    inline constexpr uint64_t kFarMs        = 1000;   // ... and ends after this long beyond it
    inline constexpr uint64_t kGunMs        = 500;    // a raised gun this long ends it
    inline constexpr uint64_t kSwingMs      = 450;    // a swing announce this recent = "is swinging"
    inline constexpr int      kPendN        = 24;     // predicted hits waiting for confirmation
    inline constexpr int      kDoneN        = 64;     // applied hits (rollback dedupe)

    bool On() noexcept;                              // t2r-melee-v3.txt (cached 2 s)

    // Main per-frame tick (boot): input, bubble, netcore step, confirmed hits,
    // presentation, member tracking.
    void Tick(uint64_t nowMs);
    void Reset();

    // NEVT_MV3 body from `from` (melee-bridge dispatch).
    void Recv(uint8_t from, const uint8_t* buf, uint64_t len);

    // The per-frame input the sim consumes (built once per game frame).
    void Input(::melee::mv3::Mv3In* out);

    bool BubbleActive() noexcept;
    bool Owns(uint32_t slot) noexcept;

    // Every older melee layer's entry gate: 1 = stand down (slot is a bubble member).
    bool Stand(const char* layer, uint32_t slot) noexcept;
    bool StandMe(const char* layer) noexcept;
    bool StandBlow(const char* layer, uint32_t att, uint64_t weapon) noexcept;

    // ---- netcore callbacks (Mv3nIo) ------------------------------------
    void OnEvents(const ::melee::mv3::Mv3Evbuf* ev, int resim);
    void OnRolledBack(uint32_t toFrame);
    void OnFrame(const ::melee::mv3::Mv3World* w);
    uint64_t NetSend(uint8_t dest, const uint8_t* b, int len);

    // ---- the netcore state the FX/anim layers read (mv3_fx.c's mv3_net_*) ----
    bool NetActive() noexcept;
    const ::melee::mv3::Mv3World* World() noexcept;
    int LocalIdx() noexcept;
    uint32_t Confirmed() noexcept;
    uint8_t SlotOfIdx(int idx) noexcept;
    uint32_t FrameMs(uint32_t frame) noexcept;         // a world frame on the local clock

    // ---- native seams (engine / net) -----------------------------------
    uint64_t BodyOf(uint8_t slot) noexcept;           // puppet body / SID("player")
    float    LocalHp() noexcept;
    float    PeerHp(uint8_t slot) noexcept;            // last reported hp (-1 unknown)
    int      PingMs(uint8_t slot) noexcept;
    bool     EnemyAlive(uint8_t slot) noexcept;
    bool     GunRaised() noexcept;
    void     ApplyHit(uint32_t attSlot, const uint8_t hit[0x16]) noexcept; // the real receive path
    void     SuppressEngineMelee(uint8_t slot, bool on) noexcept;

} // namespace gameplay::mv3_glue
