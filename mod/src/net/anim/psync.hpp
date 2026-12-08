#pragma once

#include <cstddef>
#include <cstdint>

// Native port of the full psync paired-move WIRE + LIFECYCLE (tools/ext/paired.c
// `psync_wire`, `psync_start`, `psync_recv`, `psync_abort`, `psync_tick`, MSG_PSYNC
// 0x4B / NEVT_PSYNC, ops START/ABORT/END/PING/PONG/ACK, `PS_*` kinds, `PS_F_*`,
// `psync_solve_ap`, `PS_OP_END kPsEndAttOut`, third-party abort). 
//
// Per-frame PLACEMENT (psync_drive / psync_puppet gates / puppet pose suspension /
// `psync_pup_take` hand-back) is intentionally split out: this module owns the wire
// and the move lifecycle; placement is provided by the owner's native
// `net::hooks::PuppetTeleportScope` + `MEMORY::ALLOC_BOUND_FRAME` seam. The state
// it publishes (role, kind, slots, uid, clips, ap, kill/dur, start advance) is what
// placement consumes, and it is deterministic on both screens.
//
// Yields entirely while t2r-ext.dll is loaded.

namespace net::anim::psync {

    // MSG_PSYNC op. ext PS_OP_*.
    enum Op : uint8_t {
        kOpStart = 1, kOpAbort = 2, kOpEnd = 3, kOpPing = 4, kOpPong = 5, kOpAck = 6,
    };

    // ext PS_GUN_EXEC .. PS_BODYSHIELD (same values as paired::Kind).
    enum Kind : uint8_t {
        kGunExec = 1, kMeleeExec = 2, kFinisher = 3, kTackle = 4, kRevive = 5,
        kCtxdown = 6, kBodyShield = 7,
    };

    inline constexpr uint8_t kVer = 1;
    inline constexpr uint8_t kPairNone = 0xff;   // no gun pair
    inline constexpr uint8_t kPairMelee = 0xfe;  // melee pair

    inline constexpr uint32_t kFLethal    = 0x01; // PS_F_LETHAL
    inline constexpr uint32_t kFAnchorVic = 0x02; // PS_F_ANCHOR_VIC
    inline constexpr uint32_t kPsEndAttOut = 0x41; // native END-att-out (kPsEndAttOut)

    inline constexpr uint8_t kMaxSlots = 8;
    inline constexpr int     kResend = 3;        // START / END copies
    inline constexpr int     kSkipFramesMax = 240;

    // psync ABORT reasons (ext psync_ab_name / PS_AB_*).
    inline constexpr uint8_t kAbNone = 0;
    inline constexpr uint8_t kAbGone = 1;     // a body gone
    inline constexpr uint8_t kAbRefused = 2;  // victim refused
    inline constexpr uint8_t kAbDodge = 3;    // dodged / escaped
    inline constexpr uint8_t kAbDown = 4;     // downed / dead
    inline constexpr uint8_t kAbTimeout = 5;  // watchdog
    inline constexpr uint8_t kAbThirdParty = 6; // any hit from a third party
    inline constexpr uint8_t kAbReset = 7;    // match reset
    inline constexpr uint8_t kAbEscaped = 8;  // PS_AB_ESCAPED (dcounter pin escape)
    inline const char* AbortName(uint8_t reason) noexcept
    {
        static const char* const kNames[] = {
            "none", "gone", "refused", "dodge", "down", "timeout",
            "third-party", "reset", "escaped",
        };
        return reason < sizeof kNames / sizeof kNames[0] ? kNames[reason] : "?";
    }

    // ext `psync_wire`: exactly 84 bytes, packed.
#pragma pack(push, 1)
    struct Wire {
        uint8_t  op, ver, kind, flags;
        uint8_t  att, vic, pair, resend;
        uint32_t uid;
        uint64_t attClip, vicClip;   // fnv64 clip sids
        float    ap[7];              // world pos xyz + quat xyzw
        float    killS;              // < 0 none
        float    durS;               // longer half
        uint32_t sentMs;             // initiator move time at send (resends > 0)
        uint64_t weapon, move;
    };
#pragma pack(pop)
    static_assert(sizeof(Wire) == 84, "psync_wire is 84 bytes");

    // ext `psync_bf` BoundFrame 0x50.
    struct alignas(16) BoundFrame {
        uint32_t magic[2];  // 0x7fcccccc
        uint64_t binding;   // 0 = unbound world
        float    parent[8];
        float    local[8];
    };
    static_assert(sizeof(BoundFrame) == 0x50, "BoundFrame is 0x50 bytes");
    inline constexpr uint32_t kBfMagic = 0x7fccccccu;

    inline void BfMake(BoundFrame& bf, const float ap7[7]) noexcept
    {
        bf.magic[0] = bf.magic[1] = kBfMagic;
        bf.binding = 0;
        for (int i = 0; i < 8; ++i) bf.parent[i] = 0.0f;
        bf.parent[7] = 1.0f;
        bf.local[0] = ap7[0]; bf.local[1] = ap7[1]; bf.local[2] = ap7[2]; bf.local[3] = 1.0f;
        bf.local[4] = ap7[3]; bf.local[5] = ap7[4]; bf.local[6] = ap7[5]; bf.local[7] = ap7[6];
    }
    void BfFromLoc(BoundFrame& bf, const float loc8[8]) noexcept;   // psync_bf_from_loc

    // ext `psync_solve_ap`: ap so `half` `sid` starts ON `anchor` (8-float world
    // locator pos xyzw + quat xyzw); ap = anchor·inv(C), yaw only (upright); C is
    // the clip's authored `align` at phase 0 via `engine::anim::PairEnd`.
    // 0/false = no readable align/ap channel; no ap is fabricated.
    bool SolveAp(uint64_t ent, uint64_t sid, const float anchor[8], float ap7[7]) noexcept;

    // ext `psync_dur`: a clip's duration on `ent` (0 = unknown).
    float Dur(uint64_t ent, uint64_t sid) noexcept;

    // ---- lifecycle --------------------------------------------------------------------
    // `psync_start`: solve/take the ap, suspend the partner puppet, animate both
    // halves, broadcast START. Returns 1 = started + sent. `ap7` is the apReference.
    bool Start(int kind, uint32_t vicSlot, const char* attClip, const char* vicClip,
               const float ap7[7], float killS, int flags, int pair,
               uint64_t weapon, uint64_t move);

    // `psync_receive_legacy`: an old MSG_GUN_EXEC START (kind kGunExec, no ACK flow).
    bool ReceiveLegacy(uint32_t attSlot, int kind, const char* attClip, const char* vicClip,
                       const float ap7[7], float killS, int pair, uint64_t weapon, uint64_t move);

    // `psync_abort`: stop, release puppets, blend out, broadcast ABORT when `notify`.
    void Abort(const char* why, bool notify, uint8_t reason = kAbNone);

    // `psync_tick` per frame.
    void Tick();

    // `psync_recv` MSG_PSYNC from `from`. Returns 1 = handled.
    int Recv(uint32_t from, const uint8_t* buf, size_t len);

    bool Active() noexcept;
    int  Role() noexcept;                 // 0 none, 1 attacker, 2 victim (receiver)
    int  AttackedSlot() noexcept;         // `psync_attacked_slot`
    bool BusySlot(int slot) noexcept;     // `psync_busy_slot`: that slot's puppet plays a half locally
    bool VicKillPassed(int slot) noexcept;// `psync_vic_kill_passed`
    bool KeepVictim() noexcept;           // `psync_keep_victim`
    void KeepVictim(const char* why);     // `psync_keep_victim`
    int  SkipFrames() noexcept;           // `psync_skip_frames`: receiver start-phase advance, 60 Hz frames
    int  ExecHoldSlot() noexcept;         // `psync_exec_hold_slot`
    uint32_t Uid() noexcept;
    int  Kind() noexcept;
    // the pair apReference (pos xyz + quat xyzw), the placement both halves are solved around.
    const float* Ap() noexcept;

    // a third-party hit (or the world) breaks any pair at once (ext dcounter abort).
    void NoteThirdPartyHit(int slot);

    // `psync_send_att_out`: two END copies `kPsEndAttOut`.
    void SendAttOut();
    // `psync_att_out` on receive `kPsEndAttOut`.
    void OnAttOut(uint32_t uid, uint32_t from);

    // Hooks at the pair lifecycle for the melee owners (ext paired.c call sites).
    struct Callbacks {
        // psync_play, victim screen: the START of a blow took the attacker puppet (mct_note_pair).
        void (*notePair)(uint32_t attSlot) = nullptr;
        // psync_begin_remote: a pin blow START on us starts at frame 0 (mct_pin_from0).
        // Returns 1 to zero the start skip. `skipMs` is the receiver's advance.
        int  (*pinFrom0)(uint64_t move, float skipMs) = nullptr;
        // the attacker's hit-confirm wait armed (mct_hitstop_arm): `vlagMs` the victim's
        // start lag the pair will play over.
        void (*hitstopArm)(float vlagMs) = nullptr;
    };
    void SetCallbacks(const Callbacks& cb);

    void Reset();

} // namespace net::anim::psync
