// anim-rx-replay.cpp - the anim receiver's replay half: the engine primitives
// it calls (anim / feather lookups), the playback clock, the blend tail and
// ReplayOntoNpc itself (the received AnimCmdList translated onto a puppet).
//
// Part of the anim-replication port (tools/ext/paired.c). Split from
// anim-rx.cpp; the shared state is in anim-internal.hpp.

#include "anim.hpp"
#include "anim-internal.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/types/anim-runtime.hpp"
#include "net-debug.hpp"
#include "net/game/smooth/net-smooth.hpp"   // netsmooth anim-clock target (native seam)
#include <malloc.h>            // _aligned_malloc (pose-snapshot node buffers)

static constexpr uint32_t OP_SNAP_RESTORE = 0x21;
static constexpr uint32_t OP_SNAP_CAPTURE = 0x22;




// ---- engine primitives (called only in-context, always SEH-guarded) --------
//
// clip StringId64 -> local ArtItemAnim* via AnimTable::LookupAnim(tbl, out24, nameId).
// IMPORTANT: the table is SKELETON-SPECIFIC (its skelId goes into the key), so the
// sender's clips must be resolved against a table for the SENDER's skeleton -- i.e.
// the receiver's own local player, NOT the NPC puppet. The resulting pointers are
// then fed to the puppet's command list.
static uintptr_t LookupAnimPtr(uintptr_t table, uint64_t nameId) {
    if (!San(table) || !nameId) return 0;
    using Fn = uintptr_t(__fastcall*)(uintptr_t tbl, void* out24, uint64_t nameId);
    Fn fn = reinterpret_cast<Fn>(engine::exe::GameModule() + engine::addresses::kAnimLookupAnim);
    engine::types::AnimLookupBuffer out{};
    __try { fn(table, &out, nameId); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    return San(reinterpret_cast<uintptr_t>(out.artItemAnim))
        ? reinterpret_cast<uintptr_t>(out.artItemAnim) : 0;
}

// RECEIVER: portable StringId64 -> LOCAL slot index, building the entry for our rig if
// needed. Idempotent (hash lookup first). MUST run on the game thread: it takes the
// table lock and allocates from the FixedSizeHeap -- never call it from the anim job.
uint32_t FeatherSidToIdx(uint64_t sid, uintptr_t fgAnimData) {
    if (!sid || !San(fgAnimData)) return FB_INVALID;
    using Fn = uint32_t(__fastcall*)(uintptr_t tbl, uint64_t sid, uintptr_t fad);
    Fn fn = reinterpret_cast<Fn>(engine::exe::GameModule() + engine::addresses::kAnimFbLogin);
    uint32_t idx = FB_INVALID;
    __try { idx = fn(engine::exe::GameModule() + engine::addresses::kAnimFeatherTable, sid, fgAnimData); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return FB_INVALID; }
    return idx;
}

// Cheap read-only probe: does `idx` really name an entry for `sid` on `skel`'s rig?
// The engine itself only checks the used-bit and the skelId, never the identity -- so
// this is the check that stops a collision from silently masking the wrong joints.
bool FeatherEntryMatches(uint32_t idx, uint64_t sid, uintptr_t skel) {
    if (idx == FB_INVALID || !sid || !San(skel)) return false;
    using Fn = uintptr_t(__fastcall*)(uintptr_t tbl, uint32_t idx);
    Fn fn = reinterpret_cast<Fn>(engine::exe::GameModule() + engine::addresses::kAnimFbGetEntry);
    uintptr_t e = 0;
    __try { e = fn(engine::exe::GameModule() + engine::addresses::kAnimFeatherTable, idx); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
    if (!San(e)) return false;
    const auto* fe = reinterpret_cast<const engine::types::FeatherBlendEntry*>(e);
    const auto* sk = reinterpret_cast<const engine::types::Skeleton*>(skel);
    return fe->sid == sid && fe->skelId == sk->id;
}

// Exact (skelId, nameId) hash probe -- the key ResourceTable actually registers anims
// under. Using the SENDER's skelId reproduces the sender's ArtItemAnim exactly.
static uintptr_t LookupAnimExact(uint32_t skelId, uint64_t nameId) {
    if (!skelId || !nameId) return 0;
    using Fn = void* (__fastcall*)(void* out24, uint32_t skelId, uint64_t nameId);
    Fn fn = reinterpret_cast<Fn>(engine::exe::GameModule() + engine::addresses::kAnimLookupExact);
    engine::types::AnimLookupBuffer out{};
    __try { fn(&out, skelId, nameId); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
    return San(reinterpret_cast<uintptr_t>(out.artItemAnim))
        ? reinterpret_cast<uintptr_t>(out.artItemAnim) : 0;
}

// Re-derive a feather/partial-blend layer's per-channel mask locally. The mask
// pointers are per-frame single-frame-heap allocations, so they can only be made on
// this machine; the jointSetIdx travels inside the command. Runs inside
// CreateAnimCmds on the anim thread -- the same context the engine calls it in, so
// the single-frame heap + feather table are live.
//
// ABI: the real signature is
//   float FeatherBlendTable::CreateChannelFactorsForAnimCmd(
//       const ArtItemSkeleton*, int jointSetIdx, float blend,
//       const ChannelFactor* const**, const unsigned**, float featherStrength)
// The 3rd parameter is a FLOAT (xmm3 low 32 bits) and is the layer BLEND, not a
// phase. Declaring it double makes the callee read ~0.0f, which multiplies every
// channel factor to zero -> every partial layer (arms/weapon/upper body) replays
// at weight 0. Pass 1.0f, the steady-state value the engine itself uses; the
// command's own d5 already carries the sender's resolved fade weight.
// NOTE the skeleton argument: the feather table is SKELETON-KEYED exactly like the
// AnimTable -- it bails unless entry.skelId == *(u32*)(skel+52). The jointSetIdx in the
// command came from the SENDER's layers, so it must be resolved against the SENDER's
// skeleton. Passing the NPC puppet's skeleton fails 100% of the time (measured: feather
// ok=0 / fail=546 on device), which drops every partial layer and is why the arms do not
// match. We pass the local player's skeleton, which is the same rig.
static bool FeatherDerive(uintptr_t skel, int jointSetIdx,
    uint64_t* outFactors, uint64_t* outCounts) {
    *outFactors = 0; *outCounts = 0;
    if (!San(skel) || jointSetIdx < 0) return false;
    using Fn = float(__fastcall*)(uintptr_t self, uintptr_t skel, int jsi, float blend,
        uint64_t* o1, uint64_t* o2, float featherStrength);
    Fn fn = reinterpret_cast<Fn>(engine::exe::GameModule() + engine::addresses::kAnimFeather);
    uintptr_t self = engine::exe::GameModule() + engine::addresses::kAnimFeatherTable;
    __try { fn(self, skel, jointSetIdx, 1.0f, outFactors, outCounts, 1.0f); }
    __except (EXCEPTION_EXECUTE_HANDLER) { *outFactors = 0; *outCounts = 0; return false; }
    return (*outFactors != 0 && *outCounts != 0);
}

namespace animcodec {

    // ---- receiver dictionary ---------------------------------------------------
    // PER SENDER SLOT (inside AnimReplay): each sender owns an independent 10-bit
    // index space + epoch, so sender B's index N must never resolve against sender
    // A's definitions (that would decode the wrong clip or reject the whole packet
    // -> freeze). Keyed by the ORIGINAL author's net slot. Game thread only.

    void RxDictEpoch(int s, uint8_t epoch) {
        AnimReplay& r = s_replay[s];
        if (r.rxEpochSet && epoch == r.rxEpoch) return;
        r.rxEpoch = epoch; r.rxEpochSet = true;
        memset(r.rxHave, 0, sizeof(r.rxHave));
    }
    // false => the sender referenced an entry we never learned (packet must be rejected;
    // the puppet then holds its last good pose, which is far better than a wrong one).
    bool GetRef(int s, BitR& r, uint64_t& key) {
        AnimReplay& rep = s_replay[s];
        const uint32_t hasDef = (uint32_t)r.get(1);
        const uint32_t idx = (uint32_t)r.get(10);
        if (!r.ok) return false;
        if (hasDef) {
            key = r.get(64);
            if (!r.ok) return false;
            if (idx < DICT_CAP) { rep.rxKey[idx] = key; rep.rxHave[idx] = true; }
            return true;
        }
        if (idx >= DICT_CAP || !rep.rxHave[idx]) return false;
        key = rep.rxKey[idx];
        return true;
    }

} // namespace animcodec

// ---------------------------------------------------------------------------
//  PLAYBACK CLOCK + SAMPLE SELECTION
//
//  The clock runs in the AUTHOR's ms timeline and chases (newest - kInterpBufferMs), so we are
//  always rendering a moment that we already have BOTH ends of. Ported from ND's controller
//  (0x1408FAF90): catch up fast when far behind, ease when close, never run past the newest
//  sample. There is deliberately NO slow-down branch - ND has none, and inventing one makes the
//  clock oscillate.
// ---------------------------------------------------------------------------

// ND's default (qword_14409565C, a live dev slider in their build). Small enough that the added
// latency is imperceptible, large enough to cover ordinary inter-packet jitter.
static constexpr float kInterpBufferMs = 25.0f;

// Master switch. OFF: apply the newest sample directly. ON: two-snapshot pose blending --
// each distinct received pose is translated once, captured, and every frame after that we
// restore two and blend on a clock running 25 ms behind the newest. Kept as a kill switch
// because this emits engine snapshot opcodes on the anim thread. It ALSO gates snapshot
// CAPTURE, so turning it OFF stops both.
volatile long g_animInterp = 1;

static void UpdatePlayClock(int slot, float dtMs) {
    AnimReplay& rep = s_replay[slot];
    const long n = rep.ringCount.load(std::memory_order_relaxed);
    if (n <= 0) return;
    const uint32_t newestMs = rep.ringMeta[rep.ringNewest.load(std::memory_order_relaxed)].sendMs;
    // Native seam for the reference's winmm animation-clock patch: once netsmooth has a
    // primed target for this slot, use it; otherwise keep the local 25 ms interp target.
    const float    target = net::netsmooth::NsClockSrc(slot, (float)newestMs - kInterpBufferMs);

    if (!rep.playInit) { rep.playClock = target; rep.playInit = 1; return; }

    const float lag = target - rep.playClock;
    if (lag > 250.0f || lag < -250.0f) {          // hitch / stream restart -> snap, do not crawl
        rep.playClock = target;
        return;
    }
    if (dtMs > lag)            rep.playClock += lag * 0.5f;
    else if (lag > 0.25f)      rep.playClock += (lag * 0.25f > 0.15f) ? lag * 0.25f : 0.15f;
    else { rep.playClock += dtMs; if (lag > 0.0f) rep.playClock += dtMs * 0.30f; }

    // Never render ahead of the newest sample we hold.
    const float capMs = (float)newestMs;
    if (rep.playClock > capMs) rep.playClock = capMs;
}

// Worst case emitted by EmitBlendTail: restore(4) + restore(4) + blend(6).
// Every caller must have at least this much room left in its buffer.
static constexpr int kMaxBlendTailDwords = 14;

int EmitBlendTail(uint32_t* out, SnapNode& n, int slot) {
    AnimReplay& rep = s_replay[slot];
    SnapStore& cur = rep.curStore ? n.b : n.a;   // newest captured pose
    SnapStore& prev = rep.curStore ? n.a : n.b;   // the one before it

    const uint32_t tCur = rep.storeMs[rep.curStore];
    const uint32_t tPrev = rep.storeMs[rep.curStore ? 0 : 1];

    int k = 0;
    out[k] = MakeCmd(OP_SNAP_RESTORE, 4); out[k + 1] = 0;
    engine::types::CmdPut(out, k + 2, static_cast<uint64_t>((uint64_t)&cur.rst));
    k += 4;

    // Only blend when we genuinely have two DISTINCT poses to blend between. Blending a pose
    // with itself is wasted work; blending against a never-written store is a bind pose.
    if (tPrev && tCur && tPrev != tCur) {
        out[k] = MakeCmd(OP_SNAP_RESTORE, 4); out[k + 1] = 1;
        engine::types::CmdPut(out, k + 2, static_cast<uint64_t>((uint64_t)&prev.rst));
        k += 4;

        const float span = (float)(int32_t)(tCur - tPrev);
        float a = (span > 0.0f) ? ((rep.playClock - (float)tPrev) / span) : 1.0f;
        if (!(a >= 0.0f)) a = 0.0f;
        if (a > 1.0f)     a = 1.0f;

        out[k] = MakeCmd(OP_BLEND, 6);
        out[k + 1] = 0;                  // srcA = slot 0 = the newer pose
        out[k + 2] = 1;                  // srcB = slot 1 = the older pose
        out[k + 3] = 0;                  // dst selector: != srcB -> writes slot 0
        out[k + 4] = 1;                  // mode
        engine::types::CmdPut(out, k + 5, static_cast<float>(1.0f - a));
        k += 6;
    }
    return k;
}

// RECEIVER, ANIM THREAD: rebuild the remote template into the NPC's command buffer.
// Builds into a scratch buffer and only commits if the WHOLE list translates, so a3
// is never left malformed. Returns the header-slot ptr (CreateAnimCmds' contract) on
// success, or 0 to send the hook down its hold-last-good / bind-pose ladder.
uintptr_t ReplayOntoNpc(uintptr_t ac, uintptr_t ctx, uintptr_t a3,
    const uint32_t* in, int len, int rxSlot) {
    // A held puppet: bypass the replay (ext psync_pup_suspend). Returning 0
    // makes the hook fall through to the ENGINE's own CreateAnimCmds, so the
    // holder's clip wins over the streamed pose.
    if (rxSlot >= 0 && PuppetSuspended(rxSlot))
        return 0;
    auto* cld = reinterpret_cast<engine::types::AnimCmdListDesc*>(a3);
    const uintptr_t buf = reinterpret_cast<uintptr_t>(cld->commands);
    const uint32_t  cursorIn = cld->cursor;
    if (!San(buf)) return 0;
    // Feather masks must be built against the SENDER's rig, not the puppet's (the
    // feather table is skeleton-keyed) -- our own local player is that same rig.
    // Fall back to the puppet's own skeleton (*ctx) only if we haven't seen the
    // player's yet; that at worst reproduces the all-fail behaviour of the wrong rig.
    uintptr_t skel = (uintptr_t)g_localSkel;
    if (!San(skel)) skel = Rd<uintptr_t>(ctx);                 // *a2 = the PUPPET's ArtItemSkeleton*

    // +32, not +16: the terminator site appends the snapshot capture and blend tail
    // AND the synthesised 16-dword weapon-ik-feather command (see EmitWeaponIkFeather).
    static const int SCRATCH = kMaxAnimCmdDwords + 32;
    uint32_t out[kMaxAnimCmdDwords + 32];
    int oi = 0;

    AnimReplay& rep = s_replay[rxSlot >= 0 ? rxSlot : 0];      // rxSlot is >= 0 on every hook call

    // Pose-snapshot node for this puppet, or null if we must not emit 0x21/0x22 at all
    // (node not built yet, or this rig's hierarchy id doesn't match the one we allocated for).
    // Resolved ONCE here so the emit sites below cannot disagree about it.
    SnapNode* snap = (rxSlot >= 0) ? SnapNodeFor(rxSlot, Rd<uintptr_t>(ctx)) : nullptr;

    // Replicated weapon-IK fade for this puppet (0 = weapon stowed / nothing received yet).
    // Read ONCE per call so both emit sites below agree, exactly as `snap` is.
    const long  wpnBits = rep.wpnIkBits.load(std::memory_order_relaxed);
    const float wpnIk = *reinterpret_cast<const float*>(&wpnBits);

    // Clips replayed this frame, in emission order -- the input to effect regeneration below.
    TrackedAnim fx[kMaxTrackedAnims];
    int         fxN = 0;

    // ---------------------------------------------------------------------------
    //  INTERPOLATION
    //
    //  Each DISTINCT received pose is translated exactly once - clip pointers resolved, feather
    //  masks derived - and captured into one of two stores. Every frame after that we merely
    //  restore both and blend, which costs 14 dwords and no lookups at all. That is what stops
    //  puppets being a step function of packet arrival while their root is smoothly lerped.
    //
    //  Two paths below:
    //    - a NEW sample since our last capture -> fall through, translate it normally, and the
    //      capture site further down appends the capture + restores + blend.
    //    - no new sample -> emit only restores + blend here and return. This is the common case
    //      at any send rate below the frame rate, and it is where the smoothing actually happens.
    // ---------------------------------------------------------------------------
    const bool interpOn = (snap && g_animInterp && rxSlot >= 0 && rep.ringCount.load(std::memory_order_relaxed) > 0);
    uint32_t   newestMs = 0;
    if (interpOn) {
        newestMs = rep.ringMeta[rep.ringNewest.load(std::memory_order_relaxed)].sendMs;
        UpdatePlayClock(rxSlot, TIME::GET_DELTA_TIME() * 1000.0f);

        const bool haveNewSample = (rep.storeMs[rep.curStore] != newestMs);
        if (!haveNewSample && rep.storeMs[0] && rep.storeMs[1]) {
            // 2 header + EmitBlendTail's worst case + 2 terminator. Sized off the
            // constant so a longer tail cannot silently run past the end.
            uint32_t f[2 + kMaxBlendTailDwords + kWeaponIkDwords + 2];
            int k = 0;
            f[k++] = MakeCmd(OP_HEADER, 2); f[k++] = 2;
            k += EmitBlendTail(&f[k], *snap, rxSlot);
            // The blend tail leaves the finished pose in slot 0, so the arm solve goes
            // here -- after it, before the terminator publishes. This path runs on every
            // frame between packets, i.e. MOST frames: skipping it here and emitting only
            // on the slow path would toggle the IK on and off at the packet rate.
            k += EmitWeaponIkFeather(&f[k], 0, wpnIk);
            f[k++] = MakeCmd(OP_TERM, 2);   f[k++] = 0;
            if (SafeRW(buf + 4ull * cursorIn, f, (size_t)k * 4, true)) {
                cld->cursor = cursorIn + static_cast<uint32_t>(k);
                cld->headerSlot = 0;
                cld->state = 0;
                return buf + 4ull * (cursorIn + 1);
            }
        }
    }

    // Resolve clips against the LOCAL PLAYER's table, not the puppet's: the AnimTable
    // hash key includes the skeleton id, so the sender's clips only exist under the
    // sender's skeleton. Our own local player shares that skeleton; the puppet does not.
    const uintptr_t table = (uintptr_t)g_localAnimTable;

    for (int i = 0; i < len; ) {
        uint32_t sz = CmdSize(in[i]);
        uint32_t op = CmdOp(in[i]);
        if (sz == 0 || i + (int)sz > len) return 0;            // malformed template
        if (oi + (int)sz + 2 > SCRATCH)   return 0;            // over budget

        if (op == OP_CLIP) {
            uint64_t nameId = *reinterpret_cast<const uint64_t*>(&in[i + 2]);
            // Tiered resolve. Anims are registered under (nameId, skelId), so try the
            // anim's OWN skelId first (shipped in d1) -- that reproduces the sender's
            // ArtItemAnim exactly, including clips authored on a different rig than our
            // base layer, which a base-layer-table-only lookup could never find.
            uint32_t  srcSkelId = in[i + 1];
            uintptr_t p = LookupAnimExact(srcSkelId, nameId);
            if (!p) p = LookupAnimPtr(table, nameId);          // same-rig + retarget sources
            if (p) {
                for (uint32_t k = 0; k < sz; ++k) out[oi + k] = in[i + k];
                engine::types::CmdPut(out, oi + 2, static_cast<uint64_t>((uint64_t)p));
                oi += sz;
                // Record it for effect regeneration: {identity, resolved anim, phase in frames}.
                // Emission order is part of the identity test, so append in list order.
                if (fxN < kMaxTrackedAnims) {
                    fx[fxN].sid = nameId;
                    fx[fxN].anim = p;
                    fx[fxN].phase = *reinterpret_cast<const float*>(&in[i + 5]);
                    ++fxN;
                }
            }
            else {
                // Unresolvable clip -> bind pose IN PLACE, same dest slot. This is a
                // legal substitution (0x0D is a real producer with an all-ones mask,
                // always finite) and is exactly what the engine does for a missing
                // clip at 0x14166B49E. It preserves the slot graph; deleting would not.
                out[oi] = MakeCmd(OP_EMPTY, 2);
                out[oi + 1] = in[i + 4];                       // same pose slot
                oi += 2;
            }
        }
        else if (op == OP_FEATHER) {
            // d10 was already translated to a LOCAL, identity-checked index at packet
            // ingest on the game thread (NetSetRemoteAnimCmds) -- this thread must not
            // call LoginFeatherBlend. Deriving the mask itself is lock-free and legal
            // here, in the same context the engine calls it.
            int jsi = (int)in[i + 10];
            uint64_t fac = 0, cnt = 0;
            for (uint32_t k = 0; k < sz; ++k) out[oi + k] = in[i + k];
            if (FeatherDerive(skel, jsi, &fac, &cnt)) {
                engine::types::CmdPut(out, oi + 6, static_cast<uint64_t>(cnt));   // counts  d6:d7
                engine::types::CmdPut(out, oi + 8, static_cast<uint64_t>(fac));   // factors d8:d9
                oi += sz;
            }
            else {
                // Entry validated but produced no mask (engine-valid empty mask) ->
                // plain blend over the same slots/weight. First 6 dwords are identical
                // EXCEPT d4: a blend needs the literal 1 there, but the feather holds its
                // MODE. Without this the puppet gets a blend with a garbage 'one' field --
                // and this is the one downgrade site that runs AFTER the last AnimListValid,
                // so nothing downstream catches it. (Same fix as the sender-side downgrade
                // in anim-tx.cpp CaptureLocalList and the game-thread ingest downgrade in
                // NetSetRemoteAnimCmds below; this site was historically missed.)
                out[oi] = MakeCmd(OP_BLEND, 6);
                out[oi + 4] = 1u;
                oi += 6;
            }
        }
        else {
            // CAPTURE the finished pose into our snapshot node, immediately BEFORE the
            // terminator. The terminator publishes slot 0, so slot 0 is the completed pose and
            // is exactly what we want stored. This is inert by design: 0x22 only reads slot 0
            // and writes into our own buffers. Gated on g_animInterp, so interp OFF also stops
            // capture.
            // 24 covers the capture (4) + the blend tail + the terminator, with margin.
            static_assert(24 >= 4 + kMaxBlendTailDwords + 2, "OP_TERM budget too small");
            if (op == OP_TERM && snap && g_animInterp && oi + 24 <= SCRATCH) {
                // We are about to emit the terminator, so slot 0 currently holds the FULLY
                // TRANSLATED pose for the newest sample - clip pointers resolved, feather masks
                // derived. Capturing here is what lets later frames re-use it without redoing any
                // of that work, and it is the only point in the list where the pose is complete.
                SnapStore& dst = interpOn ? (rep.curStore ? snap->a : snap->b)
                    : snap->a;
                out[oi] = MakeCmd(OP_SNAP_CAPTURE, 4);
                out[oi + 1] = 0;                                   // source = the published slot
                engine::types::CmdPut(out, oi + 2, static_cast<uint64_t>((uint64_t)&dst.cap));
                oi += 4;

                if (interpOn) {
                    // Ping-pong: the store we just wrote becomes "current", the other holds the
                    // previous distinct pose. Two stores is exactly enough to bracket the clock.
                    const long newCur = rep.curStore ? 0 : 1;
                    rep.curStore = newCur;
                    rep.storeMs[newCur] = newestMs;
                    oi += EmitBlendTail(&out[oi], *snap, rxSlot);
                }
            }

            // Solve both arms onto the weapon, LAST -- after the capture and after the
            // blend tail, so it runs exactly once per frame on the pose that is about to
            // be published, with the fade received this frame.
            //   Deliberately AFTER the capture, not before it: the snapshot stores then
            // hold raw poses, and the interp fast path (which re-emits this same command
            // after its own blend) applies the solve once too. Capturing solved poses
            // instead would apply it twice on every between-packet frame and freeze the
            // weight at whatever it was when the packet landed.
            if (op == OP_TERM && oi + kWeaponIkDwords + (int)sz <= SCRATCH)
                oi += EmitWeaponIkFeather(&out[oi], 0, wpnIk);

            // Everything the sender emits is pointer-free by construction; it already
            // re-encoded or refused anything else. Carry verbatim.
            for (uint32_t k = 0; k < sz; ++k) out[oi + k] = in[i + k];

            // RAISE THE HEADER COUNT for interpolation. The blend tail restores into pose slots
            // 0 AND 1, but this header declares only as many slots as the SAMPLE used -- which can
            // be 1. Slot indices are never bounds-checked by the interpreter (0x14169B778 and the
            // 0x21 handler both index straight off [ctx+0x10]), so writing slot 1 into a 1-slot
            // allocation runs past the initialised region into uninitialised bump-allocator
            // memory. That garbage then gets blended, producing non-finite joints and a
            // non-finite world position -- which surfaces as
            //   ASSERT IsFinite(pointWs) in RayCaster::RayTest::SetSourcePosWs
            // one raycast later, nowhere near the actual cause.
            if (op == OP_HEADER && interpOn && sz >= 2 && out[oi + 1] < 2u)
                out[oi + 1] = 2u;

            oi += sz;
        }
        i += sz;
    }

    // commit scratch -> engine buffer, then replicate CreateAnimCmds' epilogue.
    if (!SafeRW(buf + 4ull * cursorIn, out, (size_t)oi * 4, true)) return 0;
    cld->cursor = cursorIn + static_cast<uint32_t>(oi);
    cld->headerSlot = 0;
    cld->state = 0;

    // Fire the effects this frame's clips crossed. AFTER the commit: a frame we end up
    // rejecting must not leave the effect cache advanced AND the audio already played.
    // Frame order is Step -> CreateAnimCmds (us) -> the drain (PostJointUpdate_Async),
    // same thread, so appends made here are consumed this frame.
    //
    // The sink is the ANIMCONTROL itself (`ac`). Verified in AnimControl::Step: each layer-type
    // case does `mov r8, rdi` (rdi = the AnimControl) and then `cmp [layer+0x3E],0 / cmovnz r8,0`
    // -- i.e. the "effect list" argument IS the AnimControl, and muting a layer works by passing
    // null instead of it. Step also zeroes a counter at AC+0x0C on entry, consistent with the
    // list living inside it.
    //
    // Do NOT pass `cld->headerSlot` here (the command-buffer descriptor's HEADER SLOT pointer): it is a
    // valid-but-wrong pointer that sails past the callee's null guard and silently fires
    // nothing, i.e. no footsteps at all with the toggle on.
    // Skipped for a released puppet: it is running its own native anims again, so its own
    // effects are correct and ours would double up.
    if (rxSlot >= 0 && g_animEffects && !rep.rxReleased)
        RegenEffects(rxSlot, fx, fxN, ac);

    return buf + 4ull * (cursorIn + 1);                         // header count slot
}

// Peer/session lifecycle changed: start a fresh dictionary on both sides. A crashed
// relay peer that re-registers into the same slot presents the same virtual address,
// so the reset must be driven from the session layer. FULL-TEARDOWN tier (sole
// caller: session LeaveInternal): TX re-define + every sender's rx dictionary +
// replay banks + the rx sequence baselines.
