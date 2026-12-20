#pragma once

#include "net/protocol/features/melee-hit-react.hpp"

#include <cstdint>

// melee_stagger.c: a melee blow that lands on a standing player INTERRUPTS him.
// On the VICTIM's screen, for MHS_FIST_MS / MHS_WPN_MS after the blow every joypad
// command except camera + move is disabled (no aim / fire / melee / reload / throw /
// sprint-jump). Blows during the stagger extend it up to MHS_MAX_MS from the first
// blow; then a MHS_IMMUNE_MS window gives no new stagger. After MHS_HARD_MS after
// each blow camera+move-only shrinks back to aim+fire (gun shake harder); melee /
// sprint / reload / throw / crafting stay locked. `t2r-no-melee-hitstun.txt` =
// off; `t2r-melee-stun-gunlock.txt` = old (no gun for whole stagger).
// Never on downed/dying/dead, stun-bomb, execution/paired/contextual-down,
// finisher guard, revive, backpack, intro, crossbow. Lethal (Melee Down) doesn't
// reach here. Opt-out. Log "meleestun:".
// Transcribed to native engine conventions; not runtime-verified.
namespace gameplay::melee_stagger {

    inline constexpr int   kFistMs   = 550;   // MHS_FIST_MS
    inline constexpr int   kWpnMs    = 700;   // MHS_WPN_MS
    inline constexpr int   kMaxMs    = 1400;  // MHS_MAX_MS
    inline constexpr int   kHardMs   = 280;   // MHS_HARD_MS
    inline constexpr int   kImmuneMs = 900;   // MHS_IMMUNE_MS
    inline constexpr float kReachM   = 4.5f;  // MHS_REACH

    inline constexpr uint64_t kExplosion  = 0xa1130a6d7634cb3aULL;
    inline constexpr uint64_t kMolotov    = 0x2a3164cb4a1c95d9ULL;
    inline constexpr uint64_t kPipeBomb   = 0xcf576d288d014eacULL;

    bool On() noexcept;          // mhs_stagger_on
    int  WeaponClass(uint64_t w); // melee_class_of -> >=0 means a melee weapon
    bool IsBlow(uint64_t w);      // mhs_is_blow

    // called from feel.c hrx_victim_hit with every hit that reached us and left us alive.
    void Note(uint32_t slot, uint64_t weapon, float dmg, float hpBefore, float hpAfter); // mhstun_note

    // every frame. `live` = in match, standing; `busy` = stunned/executed/paired; etc.
    void Tick(bool inMatch, bool downed, bool dying, float localHp,
              bool stunned, bool executed, bool pairedOwn, bool victimActive,
              bool finisherGuard); // mhstun_tick

    void Reset();

    // A landed, non-downing counter staggers its victim (ext dc_finish: DC_VIC_RECOVER_MS
    // of the command lock). Sets the stagger state directly.
    void Stagger(uint32_t slot, uint64_t ms);

    // native seams
    bool Teammate(uint32_t slot);       // is_teammate
    bool HrxBusyOwn();                  // feel.c hrx_busy_own
    bool MduPlainStr(int slot);         // melee_duel mdu_plain_str >= 0
    bool Mv2On();                        // melee_v2
    using melee_hit_react::MhrRunning;
    uint64_t BaseWeapon(uint64_t w);    // base_weapon
    bool BaseWeaponIsGun(uint64_t w);   // base_weapon_is_gun

} // namespace gameplay::melee_stagger
