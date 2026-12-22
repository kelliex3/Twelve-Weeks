#pragma once

#include "net/protocol/features/melee-hit-react.hpp"

#include <cstddef>
#include <cstdint>

// Ported from tools/ext/melee_dodge.c's TIMING / STATE core: the dodge window (MD_WIN_MS,
// the 480 -> 260 -> 180 -> 130 ms streak, MD_REACT_MS, MD_WIN_HARD_MS), i-frames (260 ms),
// the two dodge charges and their cooldown, and the three peer messages (0x97 swing, 0x98
// result, 0x99 press). The numbers are the ext's [TUNING ps*] constants.
//
// This is the pure core only. Everything that needs the game -- the virtual pad, contact
// hooks, contextual dodge clips / root motion, the animation state machine, the HUD bar and
// the camera -- stays gated; the caller (a future dodge port or the ext bridge) feeds the
// observable events in and receives wire sends through DodgeSink. With no sink installed the
// module only tracks state.
//
// The window now also applies the ported melee_tell shortening (MtellWinMs / MtellReactMs),
// the melee_exchange / melee_duel window overrides, and the MdgGeomOk geometry test. Those
// producers are injected through WindowOverrides; with no overrides installed Window() keeps
// the base ext rule. The late-press hold (g_mdh) is the pure grace / replay state; the engine's
// busy / match-state gates are supplied by the caller. Wire opcodes live in net-protocol.hpp.

namespace gameplay::melee_dodge {

    inline constexpr uint16_t kWindowMs      = 480;   // ext MD_WIN_MS
    inline constexpr uint16_t kWindow2Ms     = 260;   // ext MD_WIN2_MS
    inline constexpr uint16_t kReactMs       = 380;   // ext MD_REACT_MS
    inline constexpr uint16_t kWindowHardMs  = 1000;  // ext MD_WIN_HARD_MS
    inline constexpr uint16_t kStreakMs      = 6000;  // ext MD_STREAK_MS
    inline constexpr uint16_t kIframeMs      = 260;   // ext MD_IFRAME_MS
    inline constexpr uint16_t kChainMs       = 380;   // ext MD_DODGE_CHAIN_MS
    inline constexpr uint16_t kCoverMs       = 60;    // ext MDG49_COVER_MS (i-frames past contact)
    inline constexpr uint16_t kBufferMs      = 250;   // ext MDG49_BUF_MS (early heavy press)
    inline constexpr uint16_t kClipMaxMs     = 680;   // ext MD_CLIP_MAX_MS
    inline constexpr float    kClipFrac      = 0.85f; // ext MD_CLIP_FRAC
    inline constexpr float    kHeavyRate     = 0.8f;  // ext MDG_HEAVY_RATE
    inline constexpr float    kHeavyRampS    = 0.15f; // ext MDG_HEAVY_RAMP_S
    inline constexpr int      kCharges       = 2;     // ext MDG_CHARGES
    inline constexpr int      kMaxPeers      = 8;

    // ext MD_REACH / MD_COS / MD_TURN_MS and MdgGeomOk's loose-mode tolerances.
    inline constexpr float    kReachM        = 3.6f;
    inline constexpr float    kLooseReachM   = 4.4f;  // MD_REACH + 0.8
    inline constexpr float    kHeightTolM    = 1.3f;
    inline constexpr float    kConeCos       = 0.766f; // ~40 deg
    inline constexpr float    kLooseConeCos  = 0.5f;
    inline constexpr uint64_t kTurnMs        = 450;   // a young swing only needs the front half
    inline constexpr float    kNearDistM     = 0.05f;

    // ext g_mdh: a blow waiting for a late dodge press. The caller owns the engine objects
    // (me / attacker / weapon / ammo) and receives the blow back through Sink::ReplayBlow.
    struct HeldBlow {
        uint64_t me = 0;
        uint64_t attacker = 0;
        uint64_t weapon = 0;
        uint64_t ammo = 0;
        float    damage = 0.0f;
        uint8_t  flag = 0;
        int      slot = -1;
        int      graceMs = 0;
        uint64_t t0 = 0;
        uint64_t until = 0;
    };

    // MdgGeomOk's pure geometry: positions in metres, quaternion in x,y,z,w order. The ext
    // used the engine's puppet locator and the local player's locator; the host supplies both.
    struct Pose {
        float pos[3] = { 0.0f, 0.0f, 0.0f };
        float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    };
    bool GeometryOk(const Pose& self, const Pose& peer, uint64_t swingMs, uint64_t nowMs,
                    bool loose, float* dist = nullptr);

    // Movement directions (body frame): 0 front, 1 left, 2 right, 3 back.
    enum Direction : uint8_t { kFront = 0, kLeft = 1, kRight = 2, kBack = 3 };

    struct Sink {
        virtual ~Sink() = default;
        virtual void SendSwing(uint8_t dest) = 0;    // MSG_DODGE_SWING 0x97, [u8 1] armed
        virtual void SendPress(uint8_t dest, uint8_t immune, uint8_t dir, uint64_t clipSid) = 0;
        virtual void SendResult(uint8_t dest) = 0;   // MSG_DODGE_RES 0x98, empty
        virtual void Log(const char* text) = 0;
        // A held late-press blow is replayed here once its grace ends (or a press covers it).
        // No-op by default so existing inert sinks stay valid.
        virtual void ReplayBlow(const HeldBlow& blow) { (void)blow; }
        // The victim told us our swing was dodged (the miss plays): the dodge
        // tail may take over the swing clip. No-op by default.
        virtual void SwingDodged(int slot) { (void)slot; }
    };

    void SetSink(Sink* sink);

    // Producers that narrow a peer's window (ext MdgWindow). A callback returning 0 means "not
    // ours", 1 means "*end is the window end", 2 means "closed" (drop this swing). The geometry
    // callback should call GeometryOk with the peer's current net pose.
    struct WindowOverrides {
        int  (*exchange)(int slot, uint64_t* end) = nullptr; // ext MexWindowEnd
        int  (*duel)(int slot, uint64_t nowMs, uint64_t swingMs, uint64_t* end) = nullptr; // MduWindowEnd
        bool (*geometry)(int slot, uint64_t nowMs, bool loose, float* dist) = nullptr;
    };
    void SetWindowOverrides(const WindowOverrides& overrides);

    // ---- swing tracking (the attacker's side feeds these) -------------------------------
    // A remote swing began at `nowMs` with its sequence number (ext g_mdg.sw[s]).
    void NoteSwing(int slot, uint64_t nowMs, uint16_t seq);
    // The announce time of that slot's swing (0 = none) - the geometry's young-swing rule.
    uint64_t SwingMs(int slot) noexcept;
    // The most recent announced swing's class (0 horizontal / 1 downward /
    // 2 upward) and hand (0 left / 1 right, -1 unknown), for the reaction pool.
    int LastSwingClass() noexcept;
    int LastSwingHand() noexcept;
    // The blow of that swing landed / was dodged (ext landed_ms): nothing left to react to.
    void NoteSwingLanded(int slot, uint64_t nowMs);
    // A late blow is held for the grace window (ext g_mdh): keeps the window open.
    void HoldSwing(int slot, uint64_t untilMs);


    // ---- raw->native seams (tools/ext/melee_dodge.c; no raw VA, no fabricated bytes) ----
    inline constexpr int kPsAbDodged = 3;   // psync PS_AB_DODGED (ABORT reason a dodged pair uses)
    // `g_mdg` cadence / ext / slow / lock fields (native state).
    // ext MD_MASH_MS: an early press (no window open) streaks; 2+ in a row
    // lock the dodge for this long. A press in the lock is ignored.
    inline constexpr uint64_t kMashMs = 350;

    // The lock test: 2+ early presses in a row, still inside the lock window.
    inline bool MashLockedAt(uint64_t nowMs, uint64_t mashUntil, int mashN, bool mashOk) noexcept
    {
        return !mashOk && nowMs < mashUntil && mashN >= 2;
    }

    struct Cadence {
        uint64_t mySwingMs = 0, missUntil = 0, atkLockUntil = 0, extUntil = 0;
        uint64_t mashUntil = 0;     // g_mdg_mash_until
        int      mashN = 0;         // g_mdg_mash_n: early presses in a row
        uint64_t barT0 = 0;          // g_mdg.bar_t0: the cooldown bar's start (0 = hidden)
        uint64_t lateRelMs = 0;     // g_mdg_late_rel_ms: a TOO LATE ruling released our clip
        uint64_t extClip = 0, extMove = 0, slowClip = 0, slowUntil = 0, winMs = 0;
        bool cmbOn = false;          // g_mdg.cmb_on (combo own clip)
        int  lastDir = 3;            // g_mdg.combat_dir (the last dodge's direction)
    };
    Cadence& CadenceState() noexcept;
    bool MdgOwnClipOn() noexcept;            // mdg_own_clip_on: cmb_on || md_fb.on
    void SetMdgOwnClip(bool on) noexcept;
    uint64_t AtkLockUntil() noexcept; void SetAtkLockUntil(uint64_t) noexcept;
    // ext anti-mash: t2r-dodge-mash-ok.txt = no lock; locked = the press is
    // ignored (and the prompt withheld).
    bool MashOk() noexcept;
    bool MashLocked(uint64_t nowMs) noexcept;
    void NoteEarlyPress(uint64_t nowMs) noexcept;   // a press with no window open
    // The attacker ruled our dodge press TOO LATE: the clip is released and the
    // blow lands (ext g_mdg_late_rel_ms; read by the SP timeline).
    void NoteLateRelease(uint64_t nowMs) noexcept;
    uint64_t LateReleaseMs() noexcept;
    // ext g_mdg_pup_anim_ms[slot]: when a puppet's dodge clip started here
    // (0 = none). The timeline's dodger-cap and the prediction read it.
    uint64_t PupAnimMs(int slot) noexcept;
    void SetPupAnimMs(int slot, uint64_t ms) noexcept;
    // ext mdg_dodge_say_at: schedule the dodge grunt `delayMs` from now
    // (0 / gated: at once). `who` = slot, kMaxPeers = us. Fired by Tick().
    void DodgeSayAt(uint32_t who, uint64_t ent, int delayMs) noexcept;

    // ---- SP dodge hold (ext mdg_sp_hold_ms) ----------------------------------------------
    // The flat part (s) of a dodge clip's authored root motion (ext mdg_sp_flat_s
    // over MdgRm). Read from the private generated table when it is on the
    // include path (melee_dodge_rm.h, __has_include-gated); 0 otherwise, and
    // SpHoldMs then follows the ext's rm == NULL path.
    float DodgeFlatS(uint64_t sid) noexcept;
    // ext g_mdg_rx_heavy: this slot's own received heavy dodge of `sid` within 2.5 s.
    bool RxHeavy(int slot, uint64_t sid) noexcept;
    void NoteRxHeavy(int slot, uint64_t sid, uint64_t nowMs) noexcept;
    // ext mdg_sp_hold_ms: how long a dodge clip is held (ms). SP mode holds to the
    // clip's flat part (scaled up for a heavy dodge); v4 is the fallback.
    uint64_t SpHoldMs(int slot, uint64_t sid, uint64_t v4) noexcept;

    // ---- per-slot puppet dodge record (ext g_mdg_pp / g_mhr.pd) --------------------------
    // The puppet's predicted dodge: `on` while it plays, the clip it plays and the
    // time it is released. The root-motion fields are filled by the arm once the
    // MdgRm table is available.
    struct PuppetDodge {
        bool     on = false;
        bool     heavy = false;
        int      dir = 0;
        uint64_t ent = 0, sid = 0, t0 = 0, holdMs = 0, endMs = 0;
        float    th = 0.0f;   // the clip's flat part (s), 0 while the root-motion table is absent
    };
    PuppetDodge PuppetDodgeAt(int slot) noexcept;     // a copy
    void SetPuppetDodgeOn(int slot, bool on) noexcept;    // ext mdg_pd / pp on
    void SetPuppetDodgeEnd(int slot, uint64_t endMs) noexcept;
    void ResetPuppetDodges() noexcept;
    uint64_t PressMs() noexcept;              // g_mdg.press_ms (the last dodge press)
    uint64_t CooldownUntil() noexcept;        // the dodge cooldown's end (ext g_mdg.cooldown_until)
    uint64_t CooldownMs() noexcept;           // its length (2.5 / 1.5 s x Footwork)
    // ---- the cooldown bar (ext mdg_bar_state) -----------------------------------------
    inline constexpr uint64_t kBarFadeMs = 180;   // MDG_BAR_FADE_MS
    inline constexpr uint64_t kBarInMs   = 60;    // MDG_BAR_IN_MS
    // 0..1 how visible the bar is at `nowMs` for a bar started at `t0Ms`
    // (0 = not drawn); *frac = the remaining fraction of `cooldownMs`. The
    // widget / text draw is the HUD owner's (external HUD data).
    inline float BarState(uint64_t nowMs, uint64_t t0Ms, uint64_t cooldownMs, float* frac) noexcept
    {
        if (frac) *frac = 0.0f;
        if (!t0Ms || nowMs < t0Ms || nowMs >= t0Ms + cooldownMs) return 0.0f;
        const uint64_t left = t0Ms + cooldownMs - nowMs;
        if (frac) *frac = static_cast<float>(left) / static_cast<float>(cooldownMs);
        float a = 1.0f;
        if (left < kBarFadeMs) a = static_cast<float>(left) / static_cast<float>(kBarFadeMs);
        if (nowMs - t0Ms < kBarInMs) {
            const float i = static_cast<float>(nowMs - t0Ms) / static_cast<float>(kBarInMs);
            if (i < a) a = i;
        }
        return a;
    }
    void SetExt(uint64_t until, uint64_t clip, uint64_t move) noexcept; // ext_*
    void SetSlow(uint64_t clip, uint64_t until) noexcept;              // slow_*
    void SetMissUntil(uint64_t) noexcept; void SetMySwingMs(uint64_t) noexcept;

    // `mstag_speed(clip, speed)`: set-animation-speed on the player's layers.
    void MstagSpeed(uint64_t clip, float speed) noexcept;
    // `mhr_stop(ent, sid, blend)`: stop-animating.
    using melee_hit_react::MhrStop;
    // `mdg_whiff_whoosh(ent, w, slot)`: a dodged swing plays the swung weapon's
    // SP swing whoosh on the swinger + dodger. 400ms limiter. `t2r-no-whiff-whoosh.txt`.
    void MdgWhiffWhoosh(uint64_t ent, uint64_t weapon, int slot);
    // `joypad-disable-commands` / `player-disable-melee` / `padinj_block`.
    void JoypadDisable(uint64_t command, bool disable) noexcept;     // joypad-disable-commands
    void PlayerDisableMelee(bool disable) noexcept;                  // player-disable-melee
    void PadInjBlock(const char* command, uint64_t ms) noexcept;     // padinject::PressHeld

    // `mdg_pair_dodged`: a paired one-shot / contextual-down START inside i-frames
    // is refused with psync ABORT kPsAbDodged.
    void PairDodgedAbort();   // psync::Abort(..., kAbDodged)
    // ---- late-press hold (ext MdgHitHold / MdgHeldTick) -------------------------------------
    // onewayMs is the ext PsyncOneway(as); playoutMs is the receive buffer's current delay
    // (ext g_ns[as].dcur). The grace is round(oneway + playout), clamped to 40..90 ms -- the
    // ext's current tuning (its older comment still says 60..180). Returns false when this
    // blow must take the normal hit path.
    bool HoldBlow(const HeldBlow& blow, uint64_t nowMs, float onewayMs, float playoutMs);
    void HeldTick(uint64_t nowMs, bool matchLive, bool busy = false);
    bool HeldActive() noexcept;

    // ext MdgWindow: the best open window (slot, or -1); *winMs gets the current window length.
    int  Window(uint64_t nowMs, uint16_t* winMs);
    uint64_t WindowEnd();

    // ---- our own press (the defender's side) --------------------------------------------
    // ext MdgtPressNow / mdg_start: consumes a charge, starts the streak and the i-frames and
    // sends MSG_DODGE_PRESS. Returns false when no charge is left or a press is too recent.
    // SCOPE-OUT (private table): `clipSid` is the contextual dodge clip from the
    // generated melee_dodge_rm.h (tools/ext/GENERATED.md), which is not in this
    // tree. Callers pass 0 and the engine's own dodge clip plays; with the header
    // the chosen clip sid would ride the 0x99 press.
    bool Press(uint64_t nowMs, Direction dir, uint64_t clipSid);
    bool Iframes(uint64_t nowMs);           // ext MdgIframes
    int  Charges() noexcept;                // ext g_mdgCh
    void NoteHit(uint64_t nowMs, float hp); // ext MdgHitWatch (a drop cuts the charges to one)
    void SetStrictCooldown(bool strict);    // ext MwStrict(): 2500 ms vs 1500 ms

    // A blow we dodged (ext MdgSendRes): sends MSG_DODGE_RES to the attacker.
    void NoteDodged(uint64_t nowMs, int attackerSlot);

    // ---- receive side (the pure decode; the animation half is gated) --------------------
    bool RecvSwing(int slot, uint64_t nowMs, const uint8_t* buf, size_t len);  // ext MdgRecvSwing
    bool RecvPress(int slot, uint64_t nowMs, const uint8_t* buf, size_t len);  // ext MdgRecvPress
    bool RecvResult(int slot, uint64_t nowMs, const uint8_t* buf, size_t len); // ext MdgRecvRes

    // A remote dodge's immune bit, for contact suppression (ext MdgSlotImmune). `now` is the
    // receiver's clock; the press is phase-advanced by the one-way latency by the caller.
    bool SlotImmune(int slot, uint64_t nowMs);

    // ---- ps56: a dodge counter cannot be dodged ------------------------------------------
    inline constexpr uint64_t kMd56CtrMs     = 1800;  // MD56_CTR_MS
    inline constexpr uint64_t kMd56DodgedMs  = 1600;  // MD56_DODGED_MS
    inline constexpr uint64_t kMd56CtrSwMs   = 1200;  // MD56_CTRSW_MS
    bool Md56CtrName(const char* move) noexcept;       // dc- / pe- / dodge-...attack
    void NoteMd56Dodged(int slot, uint64_t nowMs);     // g_md56_dodged_ms (a blow of ours was dodged)
    void NoteMd56Swing(int slot, const char* move, uint64_t nowMs); // g_md56_ctrsw_ms (its duel SWING)
    void NoteMd56Counter(int slot, uint64_t nowMs);    // g_md56_ctr_ms (our counter press)
    bool Md56WindowFrom(int slot, uint64_t nowMs) noexcept;
    bool Md56CounterFrom(int slot, uint64_t nowMs) noexcept;
    uint64_t Md56DodgedMs(int slot) noexcept;

    void Tick(uint64_t nowMs);
    void Reset();

} // namespace gameplay::melee_dodge
