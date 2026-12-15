#pragma once

#include <cstdint>

#include "gameplay/melee/mv3/types.hpp"
#include "net/audio/vox/vox-effort-core.hpp"

// mv3_fx.c: melee v3 presentation - every sim event becomes SP-faithful sound /
// voice / camera feel at its frame, rollback-safe. Every screen runs the same sim,
// so every screen fires the same cues: no message, no confirmation round trip.
//
// Records are keyed (frame, type, a, b, move) with a +-6 frame fuzz; a rollback
// marks later records tentative, a re-emitted record is confirmed (deduped), one
// the resim no longer emits is CANCELLED at the next tick (pending cues dropped,
// played ones counted "left"). A cue of a still-predicted event waits `grace` ms
// (default 16) so a rollback can cancel it; late-found cues past their stale
// window are dropped. Opt-out t2r-no-mv3-fx.txt, t2r-mv3-fx-grace.txt "<ms>"
// (0..150). Log "mv3fx:". Native cue owners; not runtime-verified.
namespace gameplay::mv3_fx {

    inline constexpr int kRec        = 96;    // event records (~1.6 s of a busy bubble)
    inline constexpr int kCues       = 4;
    inline constexpr int kFuzz       = 6;     // frames
    inline constexpr int kGrace      = 16;    // ms
    inline constexpr int kStale      = 250;   // ms

    void Events(const ::melee::mv3::Mv3Evbuf* ev, int resim);   // mv3_fx_events
    void RolledBack(uint32_t toFrame);                        // mv3_fx_rolled_back
    void Tick(uint64_t nowMs);                                // mv3_fx_tick
    void Reset();

    // 1 = a HIT on this body (`who`: slot, 255 = us) played in the last `ms` -
    // the old hit-path fx must stand down for it or the blow is felt twice.
    bool HitRecent(uint32_t who, uint32_t ms) noexcept;

    // ---- native cue seams (engine / melee owners) -----------------------
    uint64_t BodyOf(int idx, uint32_t* who) noexcept;
    uint8_t  WsetOf(int idx, int move) noexcept;
    uint64_t WeaponOf(int idx, uint8_t wset) noexcept;
    void     WhiffWhoosh(uint64_t ent, uint64_t weapon, int slot) noexcept;
    void     Say(uint64_t ent, const char* vox, net::audio::effort::core::Kind vxe) noexcept;
    uint64_t PunchAt(uint64_t ent, int strength, const char* who) noexcept;
    void     CameraKick(float amp, float roll, float pitch, float yaw) noexcept;
    void     VictimJolt(uint32_t slot, uint64_t weapon, float dmg, float hpBefore, float hpAfter) noexcept;
    void     CounterConcussion(uint32_t slot, uint64_t weapon) noexcept;
    void     WhiffFollow();
    void     FramingEvent() noexcept;

} // namespace gameplay::mv3_fx
