#pragma once

#include <cstdint>

// edgeprobe.c: dev test log for the player's nearby climb / vault edges.
//
// Hooks the exit of NearbyEdgeMgr::GatherEdgesSphereUnsorted (the same game build
// as the ext) and reports up to once per 500 ms while `t2r-edgeprobe.txt` exists:
//   gather  n returned / set count / mask / query sphere / set bounding sphere +
//           up to 24 returned edges (raw ptr, array base, index, flags, endpoints)
//   base    once per edge array: its base and how many consecutive records carry
//           index 0,1,2.. and whether records 1188.. (our appended range) exist
//   near    every known array's records within the query sphere, how many the
//           returned list / the set hold, and the first 8 missing ones
//
// Dev only: not installed in release builds; off unless the flag file exists.
namespace engine::edge_probe {

    // One GatherEdgesSphereUnsorted call, resolved from the hook context:
    // the register arguments and the two stack arguments by name.
    struct GatherCall {
        const uint8_t* list = nullptr;    // rsi
        const uint8_t* set = nullptr;     // [rsp+0x40]
        const float*   sphere = nullptr;  // [rsp+0x30]
        uint32_t       count = 0;         // r15
        uint32_t       mask = 0;          // r13
    };

    // Installs the hook (idempotent, dev builds only).
    void Install();

    // The hook body: one gather call's data. Public for a test / a manual probe.
    void Gather(const GatherCall& call);

} // namespace engine::edge_probe
