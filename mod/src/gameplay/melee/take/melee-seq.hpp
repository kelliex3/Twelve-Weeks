#pragma once

#include <cstdint>

// Port of tools/ext/melee_seq.c (MELEE SEQUENCE) to the mod's engine seams.
// A landed blow of a melee exchange plays TLOU2's own synced-hit pair (psync,
// kind PS_CTXDOWN, CD_PAIRS kind-6 "ms-*" rows) instead of a free flinch. Both
// bodies are placed around one apReference and the pair is cut at a short
// hand-off (fists 650 ms / weapons 750 ms, t2r-mseq-tune.txt), with a 2.5 s
// anti-chain cooldown after a sequence that actually played a pair.
//
// This is the ext-shaped state machine (req/attempt/launch/finish/break/ended/
// cooling/combo_press/tick). The mod checkout has no melee_exchange owner wired
// into this module, so the entry points take explicit context instead of reading
// g_mex; callers (melee_exchange / hit path) supply the slot/blow/style/anchor.
// No fake exchange state is invented: gates use real psync/paired/downed/teammate
// /cooldown checks.
//
// Log prefix "mseq:". Opt-out: t2r-no-melee-seq.txt. Tune: t2r-mseq-tune.txt
// "<fist ms> <weapon ms>" (400..1500, default 650 / 750).
namespace gameplay::melee_seq {

    // The exchange role (ext MEX_R_*).
    enum class Role : int { kNone = 0, kAttacker = 1, kVictim = 2 };

    inline constexpr int      kAntiChainMs = 2500; // MSQ_COOL_MS
    inline constexpr int      kReqFrames   = 14;   // drop path-gate wait after this
    inline constexpr int      kBufGuardMs  = 40;
    inline constexpr int      kBufMaxMs    = 700;
    inline constexpr float    kFitMaxM     = 1.20f;
    inline constexpr uint32_t kMaxPeers    = 8;

    struct StartCtx {
        uint32_t slot = 0;      // victim peer slot
        uint16_t uid  = 0;      // exchange uid (dedupe/cooldown key; 0 = none)
        int      blow = 1;      // 1..3
        bool     finalBlow = false; // blow 3: exchange ends with the pair
        int      style = -1;    // CD row style (-1 fists, 0 1h blunt, 1 1h blade, 2 2h, 3 knife)
        float    contactDmg = 0.0f; // damage of the landed blow (downing test)
        float    targetHp   = -1.0f; // victim hp before downing (<0 = unknown)
        // apReference (pos xyz + quat xyzw) for the pair; identity means "no anchor".
        float    ap[7] = {0,0,0, 0,0,0,1};
        bool     hasAp = false;
    };

    bool On();

    // Attacker side: a landed blow of the exchange. Records a pending request and
    // launches the pair one frame later (so the hit message is on the wire first).
    // Returns true when a pair was requested (caller should keep exchange alive).
    bool TryStart(const StartCtx& ctx, uint64_t nowMs);
    // Convenience for the hit paths that know only slot + weapon: derives the CD
    // row style from the weapon and lets Attempt solve the anchor from the two
    // bodies (ext dc_anchor). Returns true if a request was queued.
    bool NoteLand(uint32_t slot, uint64_t weapon, uint64_t nowMs);

    // Per-frame: resolve a pending request (one frame later) and advance/finish the
    // active pair. Call from the owner tick (boot / exchange tick).
    void Tick(uint64_t nowMs);

    // The exchange ended / was broken. Aborts a running pair (unless a normal end
    // with <400 ms left, which is allowed to play out). `normalEnd` true = END op.
    void Break(const char* why, bool normalEnd);

    // The exchange ended: commit the anti-chain cooldown for `slot` when this
    // sequence actually played a pair for `uid`.
    void Ended(uint32_t slot, uint16_t uid, uint64_t nowMs);

    // A combo press edge. While a request/pair is active the press is buffered and
    // released after the hand-off; returns the edge the exchange should act on.
    bool ComboPress(bool pressEdge, uint64_t nowMs);

    // Victim side acceptance gate for an incoming ms-* pair (kind 6). Mirrors the
    // ext's refusal reasons (busy/down/cooling/off/not in a compatible beat). The
    // mod has no exchange state here, so `inExchangeWithAttacker`/`beatAllows`
    // must be supplied by the caller; when unknown pass false to refuse safely.
    // `skipFrames` = the receiver's start-phase advance (ext psync_skip_frames, 60 Hz).
    bool VictimBegin(uint32_t attackerSlot, float endS, int row,
                     bool inExchangeWithAttacker, bool beatAllows, uint64_t nowMs,
                     int skipFrames = 0);

    // psync ABORT of our pair. Returns true if it was ours (so caller can skip a
    // plain down-hit reaction). `refused` = victim refused (no cooldown commit).
    bool Aborted(Role role, uint32_t fromSlot, uint8_t reason, bool refused);

    // A third-party hit broke the bodies: aborts our pair (if any).
    void NoteThirdPartyHit(int slot);

    // Damage of the contact about to be judged (downing-blow test for the next TryStart).
    void NoteContact(float dmg);

    void Reset();

    bool Active() noexcept;
    bool Cooling(uint32_t slot, uint64_t nowMs) noexcept;
    bool CanSwing(uint32_t slot) noexcept;
    int  LeftMs(uint64_t nowMs) noexcept;
    int  Row() noexcept;
    uint32_t Uid() noexcept;

    // Is `move` (fnv64 of a CD_PAIRS name) a melee-sequence row (kind 6)?
    bool MoveIsSeq(uint64_t move) noexcept;
    int  RowFor(int style, int blow) noexcept;
    float EndSForRow(int row) noexcept;

} // namespace gameplay::melee_seq
