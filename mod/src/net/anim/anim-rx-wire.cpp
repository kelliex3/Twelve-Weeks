// anim-rx-wire.cpp - the anim receiver's wire half: NetSetRemoteAnimCmds (validate
// and bank a received list) and NetApplyRemoteAnim (the spine pose write).
//
// Part of the anim-replication port (tools/ext/paired.c). Split from
// anim-rx.cpp; the shared state is in anim-internal.hpp.

#include "anim.hpp"
#include "engine/types/anim-layer.hpp"
#include "anim-internal.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/types/anim-runtime.hpp"
#include "net-debug.hpp"
#include "net/game/smooth/net-smooth.hpp"   // netsmooth anim-clock target (native seam)
#include <malloc.h>            // _aligned_malloc (pose-snapshot node buffers)

void NetSetRemoteAnimCmds(int senderSlot, const uint8_t* data, uint16_t bits, uint32_t skelId, uint8_t epoch,
    uint32_t sendMs)
{
    if (senderSlot < 0 || senderSlot >= kMaxNetPlayers) return;              // stray author slot
    AnimReplay& rep = s_replay[senderSlot];
    if (!g_animSyncEnabled) { rep.ClearBanks(); return; }                    // kill switch
    if (!data || bits == 0) return;                                          // keep last good

    // Unpack to the dword list the replay path expects. A decode failure (including a
    // dictionary index we never learned) rejects the packet, leaving the puppet on its
    // last good pose -- spatially coherent beats temporally fresh.
    static uint32_t s_decoded[kMaxAnimCmdDwords];
    const uint32_t len = NetAnimDecode(senderSlot, data, bits, epoch, s_decoded, kMaxAnimCmdDwords);
    if (len == 0) return;
    const uint32_t* cmd = s_decoded;
    if (len > (uint32_t)kMaxAnimCmdDwords) return;

    // Rig gate: clips and feather masks are both resolved against OUR local player's
    // skeleton. If the sender animated a different rig, the engine would soft-fail
    // each clip to an empty pose -- the exact input that poisons a one-sided blend.
    uintptr_t skel = (uintptr_t)g_localSkel;
    if (!San(skel) || skelId == 0 || Rd<uint32_t>(skel + 52) != skelId) return;
    if (!AnimListValid(cmd, len)) return;

    // Translate each feather blend's transmitted StringId64 into a LOCAL heap index,
    // HERE on the game thread: LoginFeatherBlend takes the table lock and allocates
    // from the FixedSizeHeap, so it must never run on the async anim job. After this
    // the anim thread only ever sees an index valid in THIS process for THIS rig.
    static uint32_t s_x[kMaxAnimCmdDwords];
    memcpy(s_x, cmd, (size_t)len * 4);
    const uintptr_t fad = (uintptr_t)g_localFgAnimData;
    uint32_t xlen = len;

    for (uint32_t i = 0; i < xlen; ) {
        uint32_t sz = CmdSize(s_x[i]);
        if (sz == 0 || i + sz > xlen) return;
        if (CmdOp(s_x[i]) == OP_FEATHER) {
            uint64_t fbSid = *reinterpret_cast<const uint64_t*>(&s_x[i + 10]);
            uint32_t idx = FeatherSidToIdx(fbSid, fad);
            // The identity check the ENGINE ITSELF never performs: it validates only
            // the heap used-bit and the skelId, so a slot can be "valid" yet hold a
            // DIFFERENT feather blend. That collision returned a perfectly-formed mask
            // over the WRONG joints -- every layer scoped to an arbitrary joint subset,
            // which is exactly "all parts of the body doing their own thing".
            if (FeatherEntryMatches(idx, fbSid, (uintptr_t)g_localSkel)) {
                s_x[i + 10] = idx;                            // local index for the anim job
                s_x[i + 11] = 0;
            }
            else {
                // Cannot name this mask locally -> downgrade IN PLACE to a plain blend
                // over the same slots/weight. Never a hole, never a guessed mask.
                // See the sender-side note: d4 must be the literal 1 for a blend, but
                // holds the feather's MODE. Set it explicitly rather than relying on
                // the 6-dword overlap, which produced a malformed blend.
                s_x[i] = MakeCmd(OP_BLEND, 6);
                s_x[i + 4] = 1u;
                memmove(&s_x[i + 6], &s_x[i + 12], (size_t)(xlen - (i + 12)) * 4);
                xlen -= 6;
                sz = 6;
            }
        }
        i += sz;
    }

    // Re-validate the FINAL form. The feather->blend rewrite above happens after the
    // first AnimListValid, and it changes an opcode and a slot field, so nothing may
    // reach the anim thread that the validator has not seen exactly as it will execute.
    if (!AnimListValid(s_x, xlen)) return;

    // Publish into the INACTIVE bank, then flip. A single shared buffer was torn: the
    // anim thread could read rxCmd part-way through this 4KB copy while the old
    // length was still published, executing a spliced list the validator never saw.
    // Only a fully-valid list replaces the current one; a rejected packet leaves the
    // previous one in place, so the puppet holds its last good pose.
    // Ring meta first: keep this sample on the author's timeline for the interpolator. Drop
    // anything not newer than what we already hold - the sequence gate (NetAnimRxIngest)
    // already rejects reorders, this is the second line of defence and also kills exact
    // duplicates.
    {
        const long newest = rep.ringNewest.load(std::memory_order_relaxed);
        const uint32_t newestMs = rep.ringMeta[newest].sendMs;
        const bool haveAny = (rep.ringCount.load(std::memory_order_relaxed) > 0);
        if (!(haveAny && (int32_t)(sendMs - newestMs) <= 0)) {
            const long slotIdx = haveAny ? ((newest + 1) % kSampleRing) : 0;
            rep.ringMeta[slotIdx].sendMs = sendMs;
            rep.ringMeta[slotIdx].len.store((long)xlen, std::memory_order_relaxed);
            rep.ringNewest.store(slotIdx, std::memory_order_relaxed);
            if (rep.ringCount.load(std::memory_order_relaxed) < kSampleRing)
                rep.ringCount.fetch_add(1, std::memory_order_relaxed);
        }
    }

    const long bank = 1 - rep.rxBank.load(std::memory_order_relaxed);
    memcpy(rep.rxCmd[bank], s_x, (size_t)xlen * 4);
    rep.rxLenB[bank].store((long)xlen, std::memory_order_relaxed);
    rep.rxBank.store(bank, std::memory_order_release);
    rep.rxGen.fetch_add(1, std::memory_order_acq_rel);     // seqlock tick: a mid-copy reader detects the lap
    // Freshness stamp for the anim thread's staleness ladder. Only an ACCEPTED list counts --
    // a rejected packet must not look like liveness, or a peer whose every packet is
    // undecodable would never trip the watchdog. That was the freeze.
    rep.rxStampMs.store(g_nowMs.load(std::memory_order_relaxed), std::memory_order_relaxed);
}

// ============================================================================
//  RECEIVER: drive each remote NPC puppet (per author slot, kMaxNetPlayers) from its replicated anim.
//  The hook replays the full inner AnimCmdList (all layers, exactly like the local
//  swap). There is NO base-clip fallback -- animate_ would start a real anim state
//  whose baked root motion drags the puppet against the replicated locator. Aim
//  (spine) is copied post-anim, exactly as it was locally.
// ============================================================================
void NetApplyRemoteAnim(int slot, uint64_t npcSid, const float* spine20)
{
    if (slot < 0 || slot >= kMaxNetPlayers) return;
    uint64_t obj = npcSid ? DcManager::LookupObject(npcSid) : 0;
    if (!obj) {
        // TRANSIENT miss, NOT a real despawn -- so tear down NOTHING and keep the last-good drive.
        // This function's only caller (ApplyRemote, net-replication.cpp) already passed the
        // AUTHORITATIVE gate ENTITY::DOES_EXIST(npcSid)==true this same frame; per the note there,
        // DOES_EXIST is the reliable existence check while DcManager::LookupObject can momentarily
        // return 0 under this puppet's per-frame registry churn (the bound-frame locator alloc,
        // SET_HEALTH, weapon/skeleton traffic). Zeroing npcAC here would make the anim
        // thread's (a1 == npcAC) test fail for exactly ONE frame -- so the puppet runs its own idle
        // anim, which is the random single-frame flash. Just skip this frame's refresh; npcAC /
        // the banks stay valid so the replay keeps running uninterrupted.
        //   A REAL despawn never reaches here: ApplyRemote's DOES_EXIST==false -> NetClearRemoteAnim
        // handles it first, and the per-peer clip dictionary is reset on lifecycle events by
        // NetAnimDictReset (driven from net-session). Nothing to reset in this transient path.
        return;
    }

    // publish the NPC's AnimControl so the hook recognises the puppet's own call.
    // (the replay list itself arrives via NetSetRemoteAnimCmds, its own packet.)
    // There is deliberately NO base-clip fallback: animate_-ing here would start a
    // real anim state whose baked root motion translates the puppet and fights the
    // replicated locator every frame. No list -> puppet simply holds its pose.
    //   THE 1-FRAME "returns to native" FLASH LIVES HERE. GO+0x1B8 is read from the SAME object during
    // the SAME per-frame registry churn that makes LookupObject return 0 above -- so it too can come
    // back 0 (the AnimControl slot is momentarily cleared during a skeleton/weapon rebind, or SafeRW
    // faults for one frame; Rd<> returns 0 on either). Storing 0 into npcAC makes the anim thread's
    // (a1 == npcAC) match miss for exactly ONE frame -> rxSlot stays -1 -> the hook runs the puppet's
    // ORIGINAL CreateAnimCmds -> its own native NPC idle, whole body, one frame. Identical to the
    // LookupObject guard above. RULE: on a bad read keep the last-good npcAC, NEVER zero the key.
    uintptr_t ac = reinterpret_cast<uintptr_t>(
        reinterpret_cast<const engine::types::ProcessAnim*>((uintptr_t)obj)->anim);
    if (!San(ac)) return;                          // transient churn read -> hold last-good AC
    AnimReplay& rep = s_replay[slot];
    // ONE match key per puppet: npcAC serves BOTH hk_CreateAnimCmds and hk_PostAnim.
    rep.npcAC = ac;
    rep.npcObj = obj;   // publish AFTER the AC guard above: the two are read as a pair

    // stash the spine pose for the post-anim hook (runs after the NPC's own eval).
    // SEQLOCK: the 80-byte spine array is written here on the game thread and read by
    // hk_PostAnim on the post-anim job, so an unguarded read hands the puppet a half-updated
    // quat set. gen is odd while the write is in flight; the reader retries/skips on a gen
    // mismatch. (fetch_add is a full barrier on x64; the data stores cannot hoist above the
    // first bump or sink below the second.)
    rep.spineGen.fetch_add(1, std::memory_order_acq_rel);       // odd: write open
    for (int i = 0; i < 20; ++i) rep.rxSpine[i] = spine20[i];
    rep.rxSpineValid = true;
    rep.spineGen.fetch_add(1, std::memory_order_release);       // even: write closed
}

// GAME THREAD. Publish one puppet's replicated weapon-IK feather fade (0..1). Plain
// interlocked store of the float's bits: the anim thread reads it with a single load
// and any value it sees is one this function actually wrote, which is all the IK
// weight needs -- a one-frame-stale fade is invisible, a torn one would not be.
