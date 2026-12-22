#pragma once

#include <cstdint>

// Armour (helmet / vest) and its hit sync - ported from tools/ext/t2r-ext.c's
// armour section (HELMET_POINTS / VEST_POINTS / ARMOR_SHARE, armor_set,
// armor_absorb_peer, armor_hit_recv).
//
// Wire: MSG_ARMOR_HIT 0x4A = [u8 victim][u8 piece 0 helmet / 1 vest][u8 broke]
// [f32 absorbed][f32 left] - carried reliably through net::match::hitrel
// (NEVT_HIT_REL op 2) when the peer is capable, else as the plain 0x4A event.
namespace gameplay::armor {

    inline constexpr float kHelmetPoints = 100.0f;   // HELMET_POINTS
    inline constexpr float kVestPoints   = 50.0f;    // VEST_POINTS
    inline constexpr float kShare        = 1.0f;     // ARMOR_SHARE
    inline constexpr int   kMaxPeers     = 8;
    inline constexpr int   kPieceHelmet  = 0;
    inline constexpr int   kPieceVest    = 1;

    void Reset();

    // our pieces (ext armor_set / g_helm / g_vest)
    void  SetLocal(float helm, float vest);
    float LocalHelm();
    float LocalVest();

    // a peer's piece as last reported (ext g_peer_helm / g_peer_vest)
    float PeerHelm(int slot);
    float PeerVest(int slot);

    // Receive the full armour state (ext armor_send_to / MSG_ARMOR 0x42):
    // [f32 total][f32 helmet][f32 vest] from `from`.
    void ArmorRecv(uint32_t from, const uint8_t* buf, uint64_t len);

    // per frame: the armorHit icon's 500 ms window
    void Tick();

    // The armour-visual driver (ext feature_armor_visual): every 10th frame,
    // or at once when a helmet / vest mask changes, apply the look's skinned
    // parts, coat and holster parts to our body and each spawned puppet, and
    // keep the rigid attach pair as the fallback when no twin applies.
    void VisualTick();

    // The winter Seraphite hood pass (ext mpsnow MpsnowHoodTick): show the
    // hood-up part and hide hood-down on every scar- body, except the hood-up
    // part while its helmet shows. Runs every 10th frame on the winter map.
    void HoodTick();

    // The attacker side (ext armor_absorb_peer): the armour on `slot` soaks part of
    // `dmg`. Reports + sends the 11-byte MSG_ARMOR_HIT when a piece was hit. Returns
    // the damage left for the normal hit path.
    float AbsorbPeer(uint32_t slot, int head, int leg, float dmg, uint64_t weapon);

    // Receive (ext armor_hit_recv): one MSG_ARMOR_HIT body from `from`.
    void HitRecv(uint32_t from, const uint8_t* buf, uint64_t len);

    // ---- native seams (engine / widget / audio / net) ---------------------------------
    void HudHit(int piece) noexcept;                    // armor_hud_hit (the armorHit icon)
    void FxOn(int slot, int piece, bool broke) noexcept; // armor_fx_on (particles at the joint)
    void BrokeBanner() noexcept;                        // armor_broke_banner ("YOUR ARMOR BROKE")
    void Broadcast() noexcept;                         // armor_broadcast (our full state to all)

} // namespace gameplay::armor
