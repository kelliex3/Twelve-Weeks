#pragma once

#include <cstdint>

// Garment part visibility for the armour rig (ext GvisDc / GvisSet), split out
// of armor-rig.cpp: it is a self-contained draw-control reader / writer.
namespace engine::armor_rig {

    // Read a garment part's visibility, log a change made by someone else, then
    // show / hide it. idx is kUs (our body) or a puppet slot.
    void GvisSet(int idx, uint64_t chr, const char* name, int vis, const char* who);

    // Forget the per-part cache (match / level reset).
    void GvisReset();

} // namespace engine::armor_rig
