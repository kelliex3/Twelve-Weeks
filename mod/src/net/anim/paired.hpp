#pragma once

#include "sid/sid.hpp"
#include "engine/types/bound-frame.hpp"

#include <cstdint>

// Ported from tools/ext/paired.c's `g_ps` psync paired-move surface. Which paired
// move (if any) is playing here, on which two bodies, how lethal it is and when
// it kills. The full psync WIRE + LIFECYCLE lives in `net::anim::psync`
// (MSG_PSYNC 0x4B START/ACK/ABORT/END/PING/PONG, resends, receiver phase
// advance, third-party abort, `psync_solve_ap`/`psync_pair_end`/`psync_dur`);
// per-frame `psync_drive` PLACEMENT + puppet pose suspension is provided through
// `net::hooks::PuppetTeleportScope` + `MEMORY::ALLOC_BOUND_FRAME`. The mod runs
// its own execution system (gameplay::melee); producers write the State here, and
// `psync` mirrors a received START into it.
//
// Paired moves are executions / finishers / tackles / revives / contextual downs: a move both
// clients play at once. Because every client runs the same move, a feature that reacts to it
// needs no network message of its own -- it reads the same state on every screen.

namespace net::anim::paired {

    // ext PS_GUN_EXEC .. PS_CTXDOWN.
    enum Kind {
        kGunExec   = 1,
        kMeleeExec = 2,
        kFinisher  = 3,
        kTackle    = 4,
        kRevive    = 5,
        kCtxdown   = 6,
        kBodyShield = 7,   // ext PS_BODYSHIELD: a grabbed player held as a shield
    };

    // ext PS_F_* bits carried by State::flags (and the psync wire's flags byte).
    inline constexpr uint32_t kFLethal = 0x01;     // the victim's client kills at killS
    inline constexpr uint32_t kFAnchorVic = 0x02;  // anchor the victim

    union StateFlags {
        uint32_t raw;
        struct Bits {
            uint32_t lethal    : 1;   // PS_F_LETHAL
            uint32_t anchorVic : 1;   // PS_F_ANCHOR_VIC
            uint32_t rest      : 30;
        } bits;
    };
    static_assert(sizeof(StateFlags) == 4);

    // Uid seed for the native psync wire (ext g_psCounter shared).
    uint32_t NextUidSeed() noexcept;

    // psync mirrors its received START into this State.
    void SetKind(int kind) noexcept;
    // ext g_ps.nseg: stamped by the gameplay start that knows the row.
    void SetSegments(int nseg) noexcept;
    // ext g_ps.vhold_seg.
    void SetVholdSeg(bool on) noexcept;
    // ext g_ps.vlag.
    void SetVlag(float s) noexcept;
    // Re-derive vdefer / vlag_hold from the start facts (after the setters).
    void ComputeVictimHold() noexcept;
    // ext g_ps.att_sid / vic_sid: the halves' clips of the running segment.
    void SetHalfSids(uint64_t attSid, uint64_t vicSid) noexcept;
    // ext g_ps.hs_rate: the hit-confirm wait's rate (fed by the contact owner).
    void SetHsRate(float rate) noexcept;
    void SetSentMs(uint32_t ms) noexcept;
    void SetCurSeg(int seg) noexcept;
    // ext psync_seg_next: the segment ended - advance the chain.
    void SegNext() noexcept;
    void SetSegLen(int seg, float seconds) noexcept;
    // the per-frame chain check: a segment that ran its length advances.
    void TickSegment() noexcept;
    // the per-frame hold loop: hit-stop, held victim half, re-pins.
    void TickHold() noexcept;
    void SetDrive(float blendS, bool easeOut) noexcept;
    void SetAhold(float sec) noexcept;
    void SetAttLast(const float loc8[8]) noexcept;
    void SetVRate(float rate) noexcept;   // the victim half's rate (0 = the clip's own)
    void SetPlace(int half, const float loc8[8]) noexcept;
    // The start yaw audit of one half (deg).
    void NoteStartAudit(int half, float yawDeg) noexcept;
    void SetSegSpd(int seg, float spd) noexcept;
    void SetSegCut(int seg, float seconds) noexcept;
    // A locator write for a pair body: the put counters and the puppet's jumps.
    void NotePut(bool ok, uint64_t nowMs, uint32_t nJumps, int half) noexcept;
    // ext: the running segment's speed, applied to both half durations.
    void ApplySegSpeed() noexcept;
    void SetPull(float seconds) noexcept;
    // Arm the start glide on the pair's own drive (pullS over place[0]).
    void ArmStartDrive() noexcept;
    void SetShiftProfile(bool dyn, float tend, const float S[6][2]) noexcept;
    void SetDurS(float seconds) noexcept;
    void SetPairId(uint8_t id) noexcept;
    void SetAcked() noexcept;   // the START was accepted
    void SetChar(int half, uintptr_t proc) noexcept;
    // Collect one half's placement error (m) at pair time t (ms).
    void NoteErr(int half, float err, double tMs, bool dead) noexcept;
    void SetVicThroat(bool on) noexcept;
    void NoteAholdArmed() noexcept;   // the start armed it
    void SetSegClip(int seg, uint64_t attSid, uint64_t vicSid) noexcept;
    void SetIRate(float r) noexcept;
    void SetILate(float ms) noexcept;
    // ext psync_play's half start: animate both halves at their start phase,
    // store the answers and apply the victim holds.
    void StartHalves() noexcept;

    // ext `g_ps` -- the fields bloodbuild (and the like) read. The ext's role 3 (third party)
    // is never produced here: the mod tracks only our own two roles.
    struct State {
        int      role = 0;      // 0 idle, 1 attacker (we started it), 2 victim (we are being executed)
        int      kind = 0;      // Kind
        uint32_t uid  = 0;      // changes once per move (dedupe key; ext: initiator slot << 24 | counter)
        int      att = -1;      // attacker slot (-1 none)
        int      vic = -1;      // victim slot (-1 none)
        uint64_t entAtt = 0;    // SID("player") or a puppet handle playing the attacker half here
        uint64_t entVic = 0;    // SID("player") or a puppet handle playing the victim half here
        StateFlags flags{};     // PS_F_* bits
        uint64_t weapon = 0;    // the attacker's held weapon
        uint64_t move = 0;      // the melee move id (a t1mx-* 2013 id, or the mod's action sid)
        float    killS = 0.0f;  // move time of the kill / effect (s); <= 0 = none known here
        // ext g_ps.t0 / att_dur / vic_dur: the bridge stamps the start on the same
        // clock as Ms(); durations are filled when the clip lengths are known
        // (0 = unknown, the hold core falls back to killS + the victim tail).
        double   t0Ms = 0.0;
        double   playMs = 0.0;   // ext g_ps.play_ms: when this half started playing
        // The start interior (ext g_ps): the receiver's advance, the halves'
        // rates and the animate_ answers.
        int      skipMs = 0;     // skip_ms: how far into the clip we start
        float    irate = 1.0f;    // the attacker half's rate
        uint32_t sentMs = 0;     // the START wire's send time
        // ext g_ps.cur_seg / seg_att / seg_vic: the chain segment playing and
        // its clips (kChainMax = ctxdown's kMaxSeg).
        int      curSeg = 0;
        uint64_t segAtt[8] = {}, segVic[8] = {};
        // ext g_ps.drive_bl / drive_easeout / ahold: the start glide's blend
        // (the ease curve it uses) and the attacker's hit-stop.
        float    driveBl = 0.0f;
        bool     driveEaseout = false;
        float    ahold = 0.0f;
        bool     aholdOn = false;   // the hit-stop is running
        int      vlagPins = 0;      // frames the victim half was re-pinned
        // ext g_ps.rv_fin: the chain reached the -sync pair (the finisher hand-off).
        bool     rvFin = false;
        double   rvFinMs = 0.0;   // when it reached the -sync pair
        // ext g_ps.rv_loops: the chain's segment switches so far.
        int      rvLoops = 0;
        // ext pr_on / pr_tried / pr_n: the victim's power ragdoll.
        uint8_t  prOn = 0, prTried = 0;
        int      prN = 0;
        // ext root_bucket: the 250 ms throttle of the victim-root log.
        int      rootBucket = -1;
        // ext g_ps.clk_shift: the one-way the pair clock was shifted by.
        float    clkShift = 0.0f;
        // the per-frame rate re-application (ext psync_tick)
        float    tickDt = 0.0f;   // this tick's delta (ms, capped)
        uint64_t prevTick = 0;
        int      irateN = 0, vrateN = 0;
        float    vrate = 0.0f;    // the victim half's rate (0 = the clip's own)
        // ext out_done[2]: the half's blend-out started (attacker / victim).
        bool     outDone[2] = {};
        // ext g_ps.place / place_ok: each half's spot at the start.
        float    place[2][8] = {};
        bool     placeOk[2] = {};
        // ext g_ps.seg_spd / speed: the row's per-segment speed and the
        // running one (it shortens the halves' durations).
        float    segSpd[8] = {};
        float    speed = 1.0f;
        // ext seg_cut: clip seconds played before the switch (0 = the shorter end).
        float    segCut[8] = {};
        // ext g_ps pull: the start glide's blend (s), grown by the offsets.
        float    pullS = 0.0f;
        // ext g_ps.wsh_*: the pair shift profile of the START.
        bool     wshOk = false;
        uint8_t  wshDyn = 0;
        float    wtend = 0.0f;
        float    wS[6][2] = {};
        // ext vic_keep / dur_s: the victim body is kept, and the pair duration.
        bool     vicKeep = false;
        float    durS = 0.0f;
        // ext pair / c_att / c_vic: the wire's pair id and the halves' character
        // processes (bf_att / bf_vic wait on the apReference, not modelled).
        uint8_t  pair = 0;
        uintptr_t cAtt = 0, cVic = 0;
        bool     cAttOk = false, cVicOk = false;
        // ext n_err / sum_err / max_err / max_err_bl / max_err_dead [2]: the
        // placement error per half, after / during the blend-in and after death.
        int      nErr[2] = {};
        float    sumErr[2] = {}, maxErr[2] = {}, maxErrBl[2] = {}, maxErrDead[2] = {};
        // ext vic_own_lethal: our own body plays the victim half of a lethal
        // execution (its death-anim side is withheld); vic_throat: an SP
        // throat-cut death clip owns the body, so the half is not re-applied.
        bool     vicOwnLethal = false;
        bool     vicThroat = false;
        // ext vic_early / vic_early_t: the deferred victim half has started, and
        // the segment-0 move time it really started at (its own clock's zero).
        bool     vicEarly = false;
        double   vicEarlyT = 0.0;
        // ext mt / lost / lost_n / keep_last: each half's phase by the shared
        // move time, whether its layer is gone, and the last re-apply time.
        float    mt[2] = {};
        int      lost[2] = {};
        uint32_t lostN[2] = {};
        // ext acked / keep_n: the START was acked, and how often the victim was kept.
        bool     acked = false;
        uint32_t keepN = 0;
        bool     ended = false;   // the pair is over (until the next start)
        // ext catch_ms / catch_n: lateness the halves absorb at a raised rate
        // instead of a phase jump (smooth:noskip).
        float    catchMs = 0.0f;
        int      catchN = 0;
        uint64_t keepLast = 0;
        float    wD[2] = {};   // D(t) = S(t) - S0, sampled each frame
        uint64_t attDriveUntil = 0;   // ext g_ps.att_drive_until (ms)
        uint64_t driveT0 = 0;         // when that drive (and its blend) started
        // ext drv_raw / drv_ok / own_drv: the drive's raw distance, whether it
        // moved the body, and that it was ours this frame.
        float    drvRaw[2][8] = {};
        bool     drvOk[2] = {};
        bool     ownDrv = false;
        uint32_t ownDrvN = 0;
        // ext rate / rate_n: the playback rate set on each half.
        float    rate[2] = { 1.0f, 1.0f };
        uint32_t rateN[2] = {};
        // ext gr_*: the slope-grounding rays of each half (kicked, read next frame).
        uint64_t grJob[2][3] = {};
        float    grA[2][3] = {};
        float    grDy[2] = {};
        bool     grOk[2] = {};
        int      grN = 0, grRej = 0;
        // ext wall_*: the drive's wall probe.
        struct WallProbe {
            uint64_t job = 0;
            float    pos[3] = {};
            int      hits = 0;
            bool     hold = false;
        } wall;
        // ext bookkeeping counters.
        uint32_t put = 0, putOk = 0, logN = 0;
        uint32_t jumps[2] = {};
        // ext off_p / off_q: the absorbed placement discontinuity, decaying to
        // 0 / identity.
        float    offP[2][3] = {};
        float    offQ[2][4] = { { 0, 0, 0, 1 }, { 0, 0, 0, 1 } };
        // ext start_ms / chain_shift / half_yaw(+ok): the pair's raw start time,
        // the sum of the segment boundaries crossed, and the start yaw audit.
        uint64_t startMs = 0;
        double   chainShift = 0.0;
        float    halfYaw[2] = {};
        bool     halfYawOk[2] = {};
        // ext bf_att / bf_vic: the apReference frames the halves were started on.
        ::engine::types::BoundFrame bfAtt{}, bfVic{};
        bool     bfAttOk = false, bfVicOk = false;
        uint64_t lastPutMs = 0;
        bool     lastPutOk = false;
        float    ap[7] = {};          // the pair apReference (for the ground probe)
        bool     apOk = false;
        // the live grounded spot of each half (the ground probe's output)
        float    livePos[2][8] = {};
        bool     liveOk[2] = {};
        // the last locator placed for our attacker body (ext att_last).
        float    attLast[8] = {};
        bool     attLastOk = false;
        // each segment's length (s), from the row.
        float    segLen[8] = {};
        float    ilate = 0.0f;    // how late it started
        uint64_t attSid = 0, vicSid = 0;   // the halves' clips
        uint64_t rAtt = 0, rVic = 0;       // animate_'s answers (~0 = refused)
        uint64_t startFrame = 0;
        float    attDur = 0.0f;
        float    vicDur = 0.0f;
        // The gun-exec shot schedule (ext g_gx.shot / GUNEXEC_AIM). Published by
        // a gun-exec producer; empty (nshot == 0) for the mod's melee pairs.
        uint16_t shots[6] = {}; // ms into the move; bit 0x8000 = an arrow (ext GXS_ARROW)
        uint8_t  aim[6] = {};   // ext GXA_* mapped by the hold/gore cores
        int      nshot = 0;
        // ext g_ps.nseg: the move's chain segments (0 = unknown).
        int      nseg = 0;
        // ext g_ps.vhold_seg: the victim half is held on its first frame through segment 1.
        bool     vholdSeg = false;
        // ext g_ps.vlag: the victim half's start delay (s).
        float    vlag = 0.0f;
        // ext g_ps.vdefer / vlag_hold: the victim half is deferred to the chain
        // switch (or held) instead of starting now.
        bool     vdefer = false;
        bool     vlagHold = false;
        // ext g_ps.hs_rate: the hit-confirm wait's rate (0 = frozen).
        float    hsRate = 0.0f;
        int      shotI = 0;
        // ext g_ps_end40_*: when the last pair ended and on which victim body,
        // for the next pair's "was on it until this frame" blend check.
        double   lastEndMs = 0.0;
        uint64_t lastEndVicEnt = 0;
        // ext g_ps.start_*: where each body stood before the half started (the
        // puppet drive blends from it), captured at the pair start.
        float    startLoc[2][8] = {};
        bool     startOk[2] = {};
    };

    // The current paired move (ext g_ps). role == 0 when none.
    const State& Get();

    // ext PsyncMs: a monotonic QPC millisecond clock, the same one ::engine::frame::Ms returns.
    double Ms();

    // A paired move is playing on us (either half).
    bool Active();

    // ---- the bridge (gameplay::melee) ---------------------------------------------------
    // The mod's execution system calls these at the move's start / end. They only fill the
    // State above; they do not drive any animation.

    // We are the attacker: our body plays the attacker half, `vicSid` is the victim puppet.
    // `attSlot` is our own slot (the ext tracks it in g_ps.att; -1 when unknown).
    void BeginAttacker(int attSlot, int vicSlot, uint64_t vicSid, uint64_t weapon,
                       uint64_t move, float killS);

    // `revive2013` `PS_REVIVE` pair (kRevive, no lethal flag).
    void BeginRevive(int attSlot, int vicSlot, uint64_t vicSid, uint64_t move, float killS);

    // We are the victim: `attSid` is the attacker puppet, our body plays the victim half.
    // `vicSlot` is our own slot (the ext tracks it in g_ps.vic; -1 when unknown).
    void BeginVictim(int attSlot, int vicSlot, uint64_t attSid, uint64_t move, float killS);

    // The pull-out bridge publishes its contextual-down pair the same way,
    // with no lethal flag: `move` is SID(pu-drag-|pu-ok-|pu-fail-*).
    void BeginPulloutAttacker(int attSlot, int vicSlot, uint64_t vicSid,
                              uint64_t uid, uint64_t move);
    void BeginPulloutVictim(int attSlot, int vicSlot, uint64_t attSid,
                            uint64_t uid, uint64_t move);

    // ext PS_CTXDOWN: the contextual-down / dodge-counter pair (kind kCtxdown).
    void BeginCtxdown(int attSlot, int vicSlot, uint64_t vicSid, uint64_t move, float killS);

    // The bodyshield owner publishes its grab the same way (kind kBodyShield).
    // `uid` is the grab's wire uid, so both screens agree on the same move.
    void BeginBodyShieldAttacker(int attSlot, int vicSlot, uint64_t vicSid,
                                 uint32_t uid, uint64_t move);
    void BeginBodyShieldVictim(int attSlot, int vicSlot, uint64_t attSid,
                               uint32_t uid, uint64_t move);

    // The gun-execution feed the absent gunexec_aim.h producer would call. It is the
    // same State as BeginAttacker with kind kGunExec plus the filtered (non-arrow)
    // shot schedule: `shots[i]` is ms into the move and `aim[i]` is the port's
    // GoreAim encoding (0 head, 1 torso, 2 knee). `nshot` is capped at 6.
    // No native producer exists yet, so a gun exec is inert until one stamps it.
    void BeginGunExec(int attSlot, int vicSlot, uint64_t vicSid, uint64_t weapon,
                      uint64_t move, float killS,
                      const uint16_t* shots, const uint8_t* aim, int nshot);

    // Victim-side counterpart: our body plays the victim half of a gun exec.
    void BeginGunExecVictim(int attSlot, int vicSlot, uint64_t attSid, uint64_t move,
                            float killS,
                            const uint16_t* shots, const uint8_t* aim, int nshot);

    // Clip lengths are filled when the producer knows them; 0 means unknown and the
    // paired hold core falls back to killS + the ext's victim tail.
    void SetDurations(float attDur, float vicDur) noexcept;

    // Copy a shot schedule into the live state (the BeginGunExec* helpers call it).
    void SetShotSchedule(const uint16_t* shots, const uint8_t* aim, int nshot);

    // build-202 `PS_END_ATT_OUT` = 0x41 (finrel-1123).
    inline constexpr uint32_t kPsEndAttOut = 0x41;
    bool HandoffYawOld();                       // `t2r-handoff-yaw-old.txt`
    // keep shown facing on `att_end_handoff`: copy `l0` quaternion into `tgt+4`.
    void KeepShownFacing(const float l0[8], float tgt[8]);
    // `g_ps_pup_take_ms[s]`: stamp on `psync_pup_take`.
    void NotePupTake(int slot);
    uint64_t PupTakeMs(int slot);
    // `psync_send_att_out`: two END copies `kPsEndAttOut`; `PsyncAttOut`.
    void AttOut();                              // ext psync_att_out: role==1; two END copies
    void OnAttOut(uint32_t uid, uint32_t from); // `psync_att_out` on receive `kPsEndAttOut`
    void AttOut(double t);                      // `psync_att_out` fade seam

    // Next non-arrow shot index for the exec-gore owner, advancing shotI. -1 when
    // the schedule is exhausted (arrow rows are skipped, as in ext exec_gore).
    int NextShot();

    // The move is over here (either role). `aborted` is true when it ended before its kill
    // frame (a dodge / a gone puppet / a timeout), so a consumer can cancel what it queued
    // for the move -- the ext's paired.c calls the abort handler (psync_abort) in that case.
    void End(bool aborted = false);

    // A consumer (bloodbuild) registers a callback for an aborted pair; it is called with the
    // two body slots just before the State is cleared. The ext hard-wires BbCancelPair here;
    // the mod keeps gameplay/melee decoupled from the feature by using this hook.
    using AbortFn = void (*)(int att, int vic);
    void SetAbortHandler(AbortFn fn);

    // Clear the whole state (match reset / disconnect).
    void Reset();

}
