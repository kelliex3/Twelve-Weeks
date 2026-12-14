#pragma once

#include <cstdint>

// melee_pace.c: slower, weightier cadence between the local player's melee swings.
// From the START of a free swing hold engine melee off (`player-disable-melee`
// every frame, the downed lock's call) until MP_FIST_MS / MP_WPN_MS; a swing with
// no hit MP_WHIFF_CHECK_MS in (`g_melee_contact_at`) extends to MP_WHIFF_MS; a
// swing the victim DODGED extends past attacker dodge recovery + MP_DODGE_EXTRA_MS;
// the victim's hit-reaction holds next swing start (`mpace_note_victim`); the
// swing animation is never touched, only the NEXT start is deferred. Buffer: one
// press during the lock remembered (spam coalesces); when lock ends the press is
// replayed via `engine::padinject::Press("melee-attack",...)` (native pad-inject,
// replacing raw `joypad-command-active?` wrapping; a 50ms false then 100ms true).
// Never while downed/dying/paired/execution/finisher/stun/backpack, nor inside a
// paired-move combo; `mq_pace_free` (melee_qte) releases. `t2r-no-melee-pace.txt`
// off; `t2r-no-melee-pace-replay.txt` replay off; `t2r-melee-pace.txt` "<fist
// ms> <weapon ms> <whiff ms> <dodged extra ms>" (defaults 850/950/1000/300).
// `mpace` + `mp_` semantics, native `engine::padinject`. Not runtime-verified.
namespace gameplay::melee_pace {

    inline constexpr int kFistMs       = 850; // MP_FIST_MS
    inline constexpr int kWpnMs        = 950; // MP_WPN_MS
    inline constexpr int kWhiffMs      = 1000; // MP_WHIFF_MS
    inline constexpr int kDodgeExtraMs = 300; // MP_DODGE_EXTRA_MS
    inline constexpr int kWhiffCheckMs = 450; // MP_WHIFF_CHECK_MS
    inline constexpr int kMaskMs       = 50;  // MP_MASK_MS
    inline constexpr int kFireMs       = 100; // MP_FIRE_MS
    inline constexpr int kAtkRecoverMs = 900; // MD_ATK_RECOVER_MS

    struct State {
        bool off = false, replayOff = false, on = false, buf = false, hooked = false;
        int cfg[4] = { kFistMs, kWpnMs, kWhiffMs, kDodgeExtraMs };
        uint64_t start = 0, until = 0, t60_start = 0, last_move = 0, cfg_at = 0, buf_at = 0;
        uint64_t fire_at = 0, last_start = 0, vlock_until = 0;
        int swings = 0, fire_reads = 0, whiff_done = 0, path = 0, pad_reads0 = 0;
    };

    void Cfg();                                  // mpace_cfg (re-read every 2s)
    bool Off() noexcept;                         // t2r-no-melee-pace.txt
    bool ReplayOff() noexcept;                   // t2r-no-melee-pace-replay.txt

    // note a free swing start (mstagger_tick g_ms_atk + move). `weapon` true = a melee weapon.
    void NoteSwingStart(uint64_t now, bool weapon);   // sets lock
    void NoteContact(uint64_t now);                   // a hit event reached; cancels whiff extend
    void NoteDodged();                                // mdg_attacker_missed: dodged extra
    void NoteVictim(uint64_t untilAbs);               // melee_hitreact victim lock
    bool On() noexcept;                               // g_mp.on
    uint64_t SwingStart() noexcept;
    bool Locked() noexcept;                           // mpace_locked

    // a press during the lock (remembered one; spam coalesces)
    void BufferPress(uint64_t now);                   // g_mp.buf
    // called each frame. `blocked` = brief busy (stun/kick/early finisher) that PAUSES the lock;
    // `hardBlocked` = downed/dying/paired/execution/match-over that RESETS it; `qteFree` = a QTE
    // exchange owns the presses (mq_pace_free). Replays buffered press + `player-disable-melee`.
    void Tick(uint64_t now, bool blocked, bool qteFree, bool hardBlocked = false);
    bool HeldMeleeLock() noexcept;                    // `player-disable-melee` should be called this frame

    void Reset();

    // engine seams
    bool PadInjectPress(const char* command, uint64_t ms);   // engine::padinject::Press
    void PlayerDisableMelee(bool disable);                   // `player-disable-melee`

} // namespace gameplay::melee_pace
