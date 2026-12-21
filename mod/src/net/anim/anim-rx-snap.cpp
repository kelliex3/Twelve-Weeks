// anim-rx-snap.cpp - the pose-snapshot node service of the anim receiver: the
// game thread allocates a node per puppet skeleton, the anim job only asks for
// it and captures into it.
//
// Part of the anim-replication port (tools/ext/paired.c / anim-rx). Split from
// anim-rx.cpp; the shared state is in anim-internal.hpp.

#include "anim.hpp"
#include "anim-internal.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/types/anim-runtime.hpp"
#include "net-debug.hpp"
#include "net/game/smooth/net-smooth.hpp"   // netsmooth anim-clock target (native seam)
#include <malloc.h>            // _aligned_malloc (pose-snapshot node buffers)

// The id the interpreter itself compares: hierarchy = *(u64*)(skel+0x50), id = *(u32*)(hier+4).
// NOT skel+0x38 (ND's cached copy).
static inline uint32_t SnapHierId(uintptr_t skel) {
    if (!San(skel)) return 0;
    const uintptr_t hier = reinterpret_cast<const engine::types::Skeleton*>(skel)->hierarchy;
    return San(hier) ? reinterpret_cast<const engine::types::AnimHierarchy*>(hier)->id : 0;
}

// Returns the node to use for this skeleton, or null if we must not emit anything.
// (snapNode is written by the game thread -- NetSnapNodeService does the allocation, the
// anim job never allocates; snapWantSkel is the anim thread's allocation request.)
static SnapNode* SnapNodeFor(int slot, uintptr_t skel) {
    if (slot < 0 || slot >= kMaxNetPlayers) return nullptr;
    AnimReplay& r = s_replay[slot];
    SnapNode* n = static_cast<SnapNode*>(r.snapNode.load(std::memory_order_acquire));
    if (!n) { r.snapWantSkel = skel; return nullptr; }   // ask the game thread to build it
    const uint32_t id = SnapHierId(skel);
    if (!id || id != n->a.cap.id) return nullptr;        // wrong rig for the allocated node
    return n;
}


// GAME THREAD ONLY. Allocates the pose-snapshot node the anim thread asked for. Runs once
// per slot for the life of the process -- nodes are never freed and never re-bound, so no
// anim job can ever be looking at one that is being torn down.
//
// Buffer sizes come from the SAME AnimHierarchy whose id we stamp into the node, so the
// interpreter's indexing (joints 48*n, floats 4*n, masks 16*n) is self-consistent with the
// allocation by construction: if the id matches at execute time, the buffers are the right
// size for the rig being captured.
void NetSnapNodeService() {
    for (int s = 0; s < kMaxNetPlayers; ++s) {
        AnimReplay& rep = s_replay[s];
        if (rep.snapNode) continue;
        const uintptr_t skel = rep.snapWantSkel;
        if (!San(skel)) continue;

        const uintptr_t hier = reinterpret_cast<const engine::types::Skeleton*>(skel)->hierarchy;
        if (!San(hier)) continue;
        const auto* hrv = reinterpret_cast<const engine::types::AnimHierarchy*>(hier);
        const uint32_t id = hrv->id;
        const uint16_t nJ = hrv->jointCount;
        const uint16_t nF = hrv->floatCount;
        const uint16_t nV = hrv->vecCount;
        // Refuse anything that doesn't look like a character rig rather than trusting a
        // possibly-misread header and allocating something absurd.
        if (!id || !nJ || nJ > 1024 || nV > 1024 || nF > 4096) continue;

        // Sizes carry deliberate SLACK. 0x22's float copy (0x14218B138) moves whole 16-byte
        // chunks and can write up to 12 bytes past 4*nF; the joint copy and the mask pair at the
        // top group need one element of headroom each. Without the padding this is a heap
        // overrun, not a fidelity issue.
        const size_t cbJ = sizeof(engine::types::LocalPoseEntry) * (size_t)nJ
            + sizeof(engine::types::LocalPoseEntry);
        const size_t cbF = nF ? (sizeof(float) * (size_t)nF + sizeof(engine::types::PoseVecMask)) : 0u;
        const size_t cbM = sizeof(engine::types::PoseVecMask) * ((size_t)(nV ? nV : 1u) + 2u);

        SnapNode* n = (SnapNode*)_aligned_malloc(sizeof(SnapNode), 16);
        if (!n) continue;
        memset(n, 0, sizeof(*n));
        void* pJ = _aligned_malloc(cbJ, 16);
        void* pF = cbF ? _aligned_malloc(cbF, 16) : nullptr;
        void* pMc = _aligned_malloc(cbM, 16);      // capture masks
        if (!pJ || !pMc || (cbF && !pF)) {
            // Leak the partial node rather than free it: an anim job could already have
            // read the pointer we are about to publish. We simply never publish it.
            continue;
        }

        // Seed the joint/float buffers from the BIND POSE, not zeroes. A zeroed joint buffer is
        // all-zero quaternions, which is non-finite once normalised - and this project already
        // has an IsFinite assert crash on record. Bind pose renders cleanly if a capture is ever
        // partial or missing.
        const uint32_t bindOff = hrv->bindPoseOff;
        const uint32_t floatOff = hrv->floatOff;
        if (!bindOff) continue;                                     // no bind pose -> refuse
        memcpy(pJ, (const void*)(hier + bindOff), sizeof(engine::types::LocalPoseEntry) * (size_t)nJ);
        memset((uint8_t*)pJ + sizeof(engine::types::LocalPoseEntry) * (size_t)nJ, 0,
            sizeof(engine::types::LocalPoseEntry));            // the slack
        if (cbF) {
            if (floatOff) memcpy(pF, (const void*)(hier + floatOff), sizeof(float) * (size_t)nF);
            else          memset(pF, 0, sizeof(float) * (size_t)nF);
            memset((uint8_t*)pF + sizeof(float) * (size_t)nF, 0, sizeof(engine::types::PoseVecMask));
        }
        memset(pMc, 0x00, cbM);      // capture: 0x22 writes what it actually validated

        // rst uses the CAPTURE's OWN mask, not an all-ones one.
        //
        // A separate memset-0xFF mask would make a restore work even if the capture's exported
        // mask came back zero. That is defensible for a single restore - unwritten channels come
        // back as the seeded bind pose - but it is WRONG for a blend: it
        // asserts that channels holding seed data are real animation, so the blender interpolates
        // genuine poses against bind-pose joints at a continuously moving weight, which makes the
        // puppet meshes explode.
        n->a.cap.pJoints = pJ; n->a.cap.pFloats = pF; n->a.cap.pMasks = pMc; n->a.cap.id = id;
        n->a.rst.pJoints = pJ; n->a.rst.pFloats = pF; n->a.rst.pMasks = pMc; n->a.rst.id = id;

        // Store B: its OWN joint/float/mask buffers. The two stores must be independent or the
        // blend would be reading one pose twice.
        void* pJ2 = _aligned_malloc(cbJ, 16);
        void* pF2 = cbF ? _aligned_malloc(cbF, 16) : nullptr;
        void* pMc2 = _aligned_malloc(cbM, 16);
        if (!pJ2 || !pMc2 || (cbF && !pF2)) continue;   // leak, never publish
        memcpy(pJ2, (const void*)(hier + bindOff), sizeof(engine::types::LocalPoseEntry) * (size_t)nJ);
        memset((uint8_t*)pJ2 + sizeof(engine::types::LocalPoseEntry) * (size_t)nJ, 0,
            sizeof(engine::types::LocalPoseEntry));
        if (cbF) {
            if (floatOff) memcpy(pF2, (const void*)(hier + floatOff), 4u * (size_t)nF);
            else          memset(pF2, 0, 4u * (size_t)nF);
            memset((uint8_t*)pF2 + 4u * (size_t)nF, 0, 16u);
        }
        memset(pMc2, 0x00, cbM);
        n->b.cap.pJoints = pJ2; n->b.cap.pFloats = pF2; n->b.cap.pMasks = pMc2; n->b.cap.id = id;
        n->b.rst.pJoints = pJ2; n->b.rst.pFloats = pF2; n->b.rst.pMasks = pMc2; n->b.rst.id = id;

        rep.snapNode.store(n, std::memory_order_release);
        TO1_LOG("[snap] slot%d node built: hierId=%08X joints=%u float=%u vec=%u (skel+0x38 cache=%08X)\n",
            s, id, nJ, nF, nV, reinterpret_cast<const engine::types::Skeleton*>(skel)->cachedHierId);
    }
}
