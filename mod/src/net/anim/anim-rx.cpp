// ============================================================================
//  anim-rx.cpp -- RX replay side: the per-author-slot AnimReplay state
//  (banks/ring-meta/playclock/snapshot stores/rx dictionaries -- see the
//  writer table in anim-internal.hpp), ingest + replay, the clear/reset tiers,
//  the rx sequence gate, and the snapshot-node service.
//
//  TWO THREADS meet here. Packet ingest, the reset tiers and the snapshot-node
//  allocator are GAME THREAD; ReplayOntoNpc and everything it calls run on the
//  async anim job. Which side owns each field is the writer table.
// ============================================================================
#include "anim.hpp"
#include "anim-internal.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/types/anim-runtime.hpp"
#include "net-debug.hpp"
#include "net/game/smooth/net-smooth.hpp"   // netsmooth anim-clock target (native seam)
#include <malloc.h>            // _aligned_malloc (pose-snapshot node buffers)

// ===========================================================================
//  THE per-slot state. One struct per ORIGINAL author's net slot
//  (0..kMaxNetPlayers-1) -- a 2v2's three remotes each animate from their own
//  replicated AnimCmdList. STATIC STORAGE: addresses are process-stable, which
//  is what keeps every anim-thread lifetime guarantee intact. The sender side
//  (anim-tx.cpp) stays single-instance -- there is only ever one local player.
//
//  Field-by-field threading/ownership lives in the writer table on the struct
//  (anim-internal.hpp). What each channel is:
//
//  - npcAC/npcObj: the puppet's AnimControl (replay match key, published on
//    the GAME thread from NetApplyRemoteAnim) and its NdGameObject, published
//    beside it (same guard, same clear paths) so the anim thread can reach the
//    object without a DcManager lookup, which it must not do. npcObj is read
//    by OpenPuppetGripGate. npcAC is the ONE match key per puppet -- both
//    hk_CreateAnimCmds and hk_PostAnim compare against it, so there is no
//    second key that can drift out of step with it.
//
//  - rxCmd/rxLenB/rxBank: received list to replay, DOUBLE-BUFFERED per slot:
//    the game thread fills the inactive bank and flips rxBank atomically, so
//    the anim thread never observes a list mid-copy.
//
//  - rxGen: SEQLOCK generation, bumped by the writer AFTER it flips the bank.
//    Two banks tolerate ONE writer lap during a read, but the receive pump can
//    drain 2+ anim packets for the same sender in a single frame (no
//    per-sender cap; the host also re-forwards every client's AnimCmd),
//    flipping 0->1->0 -- the 2nd memcpy then overwrites the very bank an
//    in-flight ReplayOntoNpc (on the async anim-job fiber) is still reading
//    => torn list => bail => a one-frame bind-pose SNAP. The reader copies the
//    latched bank into rxScratch, then re-reads the gen; if it changed, a
//    writer lapped mid-copy, so it discards the copy and holds the last good
//    list. rxScratch/rxLast are SINGLE-CONSUMER per slot (the engine's
//    AnimWorker claims each character with a CAS, so only one anim job ever
//    touches a given puppet at a time -- no lock needed). rxLast = the last
//    list that replayed cleanly, re-emitted on any transient miss so the
//    puppet NEVER shows a bind pose mid-play (ND's own underrun rule: hold the
//    last pose, never drop to a default one).
//
//  - ringMeta/ringNewest/ringCount: the receive-side time buffer that makes
//    interpolation possible. Every accepted list is stamped with the AUTHOR's
//    capture time and the replay picks the samples that bracket a playback
//    clock running slightly behind real time. METADATA ONLY -- the
//    interpolator blends the snapshot STORES, so only the newest sendMs and
//    the count are ever read.
//
//  - rxStampMs/rxReleased/rxReacquire: STALENESS -- an age on last-good, so
//    "hold" can never mean "forever". Holding the last pose is the RIGHT
//    answer for a dropped frame and the WRONG answer for a dead stream: a peer
//    alive on the wire but permanently undecodable would otherwise render as a
//    statue for the rest of the match. rxStampMs is stamped by the game thread on
//    every ACCEPTED publish and read by the anim thread against g_nowMs
//    (published once per frame -- anim-hooks.cpp -- because the anim path must
//    stay syscall-free). ND has no equivalent: their "Stopped receiving
//    snapshots" path (sub_14050F460 -> sub_141CE5B80) is a dead-ragdoll
//    physics handoff gated on IsMultiplayer, and cannot unfreeze a live
//    puppet.
// ===========================================================================
AnimReplay s_replay[kMaxNetPlayers];

// ---------------------------------------------------------------------------
//  Reset tiers. Public entry points (NetAnim*) keep their names and forward.
// ---------------------------------------------------------------------------

// Stop this puppet's replay (both banks, so no stale list can be latched
// afterwards). GAME THREAD. The anim-thread-owned fields
// (playInit/curStore/storeMs/rxReacquire/rxLastLen) are deliberately NOT
// written here: the game thread flipping those under a running ReplayOntoNpc
// races it, and a store that is conceptually invalidated can still feed
// EmitBlendTail. They are cleared via pendingClear at the anim thread's next
// entry for this slot, i.e. before any subsequent replay reads them; an anim
// job already past its entry finishes on the old values, which is one frame
// and harmless.
void AnimReplay::ClearBanks()
{
    rxLenB[0].store(0, std::memory_order_relaxed);
    rxLenB[1].store(0, std::memory_order_relaxed);
    rxStampMs.store(0, std::memory_order_relaxed);
    rxReleased.store(0, std::memory_order_relaxed);          // both-sides-interlocked flag (benign race, see writer table)
    for (int r = 0; r < kSampleRing; ++r) ringMeta[r].len.store(0, std::memory_order_relaxed);
    ringCount.store(0, std::memory_order_relaxed);
    ringNewest.store(0, std::memory_order_relaxed);
    // Anim-owned interp/hold state -- deferred to the anim thread.
    // kAnimClearLastGood drops last-good too, so a reused slot can't replay
    // the previous peer's pose.
    pendingClear.fetch_or(kAnimClearAnimOwned | kAnimClearLastGood, std::memory_order_release);
}

// Wipe this sender's learned rx dictionary. GAME THREAD (the dictionary is
// only ever touched on the game thread -- the decode path).
void AnimReplay::ClearDict()
{
    memset(rxHave, 0, sizeof(rxHave));
    rxEpochSet = false;
}

// Drop this puppet's drive pointers -- hk_CreateAnimCmds / hk_PostAnim compare
// an incoming AnimControl against npcAC, so zeroing it makes both hooks pass
// that puppet's own call straight through instead of replaying onto it. Its
// receive dictionary/banks are left intact: the same peer resumes after
// respawn and re-publishes via NetApplyRemoteAnim. NEVER touches the rx
// sequence baseline (a respawn is not a stream restart).
//
// LIFETIME CONTRACT: this zeroing is the ONE thing standing between the async
// anim job and a freed AnimControl. It MUST be a synchronous game-thread write
// that completes strictly BEFORE the puppet is killed/despawned -- every
// caller (net-replication: own-respawn NetClearRemoteAnimAll, remote respawn,
// puppet-despawn path) is ordered clear-then-kill. The invariant lives in
// those call sites; the thread assert below at least catches the "wrong
// thread" half of a violation.
void AnimReplay::Detach(bool dropLastGood)
{
#ifdef TO1_DEBUG
    if (g_gameThreadId && GetCurrentThreadId() != g_gameThreadId)
        TO1_LOG("[anim] R4 VIOLATION: Detach off the game thread (tid %lu)\n", GetCurrentThreadId());
#endif
    npcAC = 0;
    npcObj = 0;   // cleared with the AC so nothing can read a dead puppet's object
    rxSpineValid = false;
    // A slot handed to a different peer must not inherit the previous occupant's IK
    // weight; and a dead/despawning puppet should not be solving arms onto a weapon.
    wpnIkBits.store(0, std::memory_order_relaxed);

    // Last-good is the pose the puppet renders while a packet is in flight. Dropping it means
    // the bind pose until the next accepted list arrives.
    //
    // That is RIGHT when this slot is being torn down or handed to a different peer -- a reused
    // slot must never replay the previous occupant's pose. It is WRONG when we are merely
    // re-creating the puppet objects (our own respawn): the list is keyed to the SENDER's rig
    // and has nothing to do with our death, so wiping it snaps every remote to bind pose for a
    // few frames every single time the local player respawns.
    //
    // rxLastLen is anim-owned, so the drop is deferred to the anim thread's next entry for this
    // slot. With npcAC zeroed above there IS no next entry until the slot is re-published, so
    // the clear lands exactly at the first replay after re-attach -- before any list is held.
    if (dropLastGood) {
        rxStampMs.store(0, std::memory_order_relaxed);   // and forget its freshness with it
        pendingClear.fetch_or(kAnimClearLastGood, std::memory_order_release);
    }
}

// Rx anim sequence baseline reset. Tied to the PEER-DROP / full-teardown tiers
// only (NetAnimClearSlot / NetAnimDictReset) -- the next packet from this
// author re-seeds, whatever it is. Detach must NOT call this.
void AnimReplay::ResetSeq()
{
    lastAnimSeq = 0;
    haveAnimSeq = false;
}

// The anim thread consumes the deferred clears at its hook entry, BEFORE any
// read of the fields being cleared. ANIM THREAD ONLY (plain stores are the
// owner's own writes; the atomic exchange orders them against the game
// thread's fetch_or).
void AnimReplay::ConsumePendingClear()
{
    const uint32_t bits = pendingClear.exchange(0, std::memory_order_acquire);
    if (!bits) return;
    if (bits & kAnimClearAnimOwned) {
        playInit = 0;              // clock re-seeds on next sample (playClock is gated by it)
        curStore = 0;
        storeMs[0] = storeMs[1] = 0;
        rxReacquire = 0;
    }
    if (bits & kAnimClearLastGood)
        rxLastLen = 0;                // body stays; len gates every reader
    if (bits & kAnimClearFxCache) {
        fxPrevN = 0;                 // N=0 alone forces RegenEffects' set-changed resync,
        // so no stale phase-delta can ever fire (no memset needed)
    }
}

// ---------------------------------------------------------------------------
//  The rx anim sequence gate. The state lives in AnimReplay; the wire header
//  parse stays in the session layer. Returns true = fresh packet, baseline
//  advanced; false = duplicate/reorder -- the caller
//  must DROP the packet, and in particular must NOT relay it (drop-before-
//  relay: a duplicate eaten here must never fan out to the other peers).
//
//  The -1024 window mirrors NetPlayer::PushState: a small backwards step is a
//  reorder or a duplicate and is dropped; a large one means the author
//  restarted its sequence, so accept it rather than freezing that puppet for
//  the rest of the match. Baseline resets: peer drop (NetAnimClearSlot) and
//  full teardown (NetAnimDictReset). Detach never resets it.
// ---------------------------------------------------------------------------
bool NetAnimRxIngest(int authorSlot, uint32_t seq)
{
    if (authorSlot < 0 || authorSlot >= kMaxNetPlayers) return false;
    AnimReplay& r = s_replay[authorSlot];
    if (r.haveAnimSeq) {
        const int32_t d = static_cast<int32_t>(seq - r.lastAnimSeq);
        if (d <= 0 && d > -1024) return false;   // reordered/duplicate -> reject (and do not relay)
    }
    r.lastAnimSeq = seq;
    r.haveAnimSeq = true;
    return true;
}

// ===========================================================================
//  POSE SNAPSHOT NODES  (ND-style two-snapshot interpolation)
//
//  The engine can capture the result of a command list into a "snapshot node" and later
//  restore it, without re-evaluating the list:
//    {0x22 sz4, d1=SRC slot, d2:d3=sub-block}   capture  -> handler 0x14169C9C7
//    {0x21 sz4, d1=DEST slot, d2:d3=sub-block}  restore  -> handler 0x14169C97A
//  ND uses exactly this in NetAnimCmdGenerator (0x1408F7380) to blend two received
//  snapshots, so each list is executed at most ONCE and every frame in between is a cheap
//  restore+blend. That is what makes their remote animation smooth instead of stepped.
//
//  VERIFIED against the interpreter:
//   * The terminator publishes POSE SLOT 0, hardcoded inside sub_14218B310 / sub_14218A0A0.
//     There is no "result slot" operand and no result field -- every producer carries its own
//     explicit dest slot. (Mechanically it publishes through the context rather than a named
//     slot, but the slot is fixed at 0, so slot 0 IS the output.)
//   * Both handlers do `mov r9,[cmd+8]; cmp [r9+0x18],eax` with NO NULL CHECK -- a null
//     sub-block pointer is a hard fault. We therefore never let one be emitted.
//   * On id mismatch 0x21 clears the dest slot (sub_142189FC0) and 0x22 is a silent no-op,
//     so a WRONG-but-non-null node degrades safely rather than corrupting.
//   * 0x22 is a genuine deep copy into the node's own three buffers (sub_14218AF30), so a
//     node holds no pointer into the puppet, its FgAnimData, or any engine allocation.
//
//  We deliberately do NOT use the engine's node pool, its ctor, its bind (sub_141612730 --
//  it allocates on every call and never frees, so re-binding leaks), or its sub-block
//  selector. We hand-build the 72-byte object from our own heap using only the four fields
//  the interpreter actually reads. Nodes are allocated ONCE per process and never freed:
//  that is what makes them immune to the async anim-job teardown races that have already
//  produced three crashes in this project.
// ===========================================================================
void NetAnimDictReset()
{
    animcodec::TxDictReset();
    for (int s = 0; s < kMaxNetPlayers; ++s) {
        s_replay[s].ClearDict();
        s_replay[s].ClearBanks();
        s_replay[s].ResetSeq();
    }
}

// The per-session residuals that no reset tier owns. Called from session teardown
// (LeaveInternal) at the same point NetAnimDictReset runs.
//  - fxPrev/N: deferred (kAnimClearFxCache) -- consumed before the
//    next replay on each slot, so a slot handed to a new peer can never fire a
//    phase-delta from the previous occupant's clip set.
//  - g_localSkel: stale ArtItemSkeleton* window across level loads until the next
//    local capture re-publishes it. Zero is the safe direction (every reader
//    validates/bails).
void NetAnimResetSessionResiduals()
{
    for (int s = 0; s < kMaxNetPlayers; ++s)
        s_replay[s].pendingClear.fetch_or(kAnimClearFxCache, std::memory_order_release);
    g_localSkel = 0;
}

// PEER-DROP tier (sole caller: session DropPeer): clear ONE sender's replay bank +
// learned rx dictionary + rx sequence baseline (a peer that rejoins into this slot
// restarts its sequence; a wholesale reset would freeze co-present converged
// senders). Leaves every other sender untouched.
namespace {
    bool g_suspended[kMaxNetPlayers];   // ext g_ps_pup[s].on
}

void SetPuppetSuspended(int slot, bool on)
{
    if (slot >= 0 && slot < kMaxNetPlayers)
        g_suspended[slot] = on;
}
bool PuppetSuspended(int slot)
{
    return slot >= 0 && slot < kMaxNetPlayers && g_suspended[slot];
}

void NetAnimClearSlot(int slot)
{
    if (slot < 0 || slot >= kMaxNetPlayers) return;
    s_replay[slot].ClearDict();
    s_replay[slot].ClearBanks();
    s_replay[slot].ResetSeq();
}

uint32_t NetAnimRxStampMs(int slot)
{
    if (slot < 0 || slot >= kMaxNetPlayers)
        return 0;
    // Aligned 32-bit atomic read: the writer publishes with a release store, but a torn
    // stamp is harmless here (we only compare it for "changed" once per reap check).
    return static_cast<uint32_t>(s_replay[slot].rxStampMs);
}

// RECEIVER: publish a received list for the puppet replay hook to consume.
void NetSetPuppetWeaponIk(int slot, float fade)
{
    if (slot < 0 || slot >= kMaxNetPlayers) return;
    if (!(fade > 0.0f)) fade = 0.0f;                 // also normalises NaN
    if (fade > 1.0f)    fade = 1.0f;
    long bits;
    memcpy(&bits, &fade, sizeof(bits));
    s_replay[slot].wpnIkBits.store(bits, std::memory_order_relaxed);
}

void NetFreezePuppetOverlays(int slot)
{
    if (slot < 0 || slot >= kMaxNetPlayers) return;
    s_replay[slot].rxSpineValid = false;                  // hk_PostAnim's match key
    s_replay[slot].wpnIkBits.store(0, std::memory_order_relaxed);   // no arm solve on a corpse
}

void NetClearRemoteAnim(int slot, bool dropLastGood)
{
    if (slot < 0 || slot >= kMaxNetPlayers) return;
    s_replay[slot].Detach(dropLastGood);           // clear-then-kill contract documented at Detach
}

void NetClearRemoteAnimAll(bool dropLastGood)
{
    for (int s = 0; s < kMaxNetPlayers; ++s) NetClearRemoteAnim(s, dropLastGood);
}
