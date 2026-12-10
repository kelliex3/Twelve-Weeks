#pragma once

#include "sid/sid.hpp"

#include <cstdint>

// The TAB prop per-look table and the composed-CUSTOMIZE bag registry of the
// backpack hand-off (ext BP_PROP_LOOKS / BpTables / BpLookProp / cz_bag_look_sid).
// backpack-prop.hpp includes this, so callers keep one include.
namespace engine::backpack_prop {

    inline constexpr int kComposedBodies = 16;

    // ext BP_NPROP: the look -> prop-look table.
    int         PropLookCount();
    const char* PropLookName(int i);     // ext BP_PROP_LOOKS[i][1]
    StringId64  PropArtSid(int i);       // ext g_bp_prop_sid[i]
    // ext BpLookProp: the table row serving this look (-1 none / off).
    int         LookProp(uint64_t look);

    // ext cz_bag_look_sid: a composed CUSTOMIZE bag look -> its base armour-pool look.
    // 0 = not a composed bag look. Producer seam: nothing registers by default.
    bool     SetComposedBagLook(int body, uint64_t composedLook, int bagRow);
    void     ClearComposedBagLook(int body);
    uint64_t ComposedBagLook(uint64_t look);

    // ext BpPlayerLook: the look sid of a player process (vtable slot). 0 = none.
    uint64_t PlayerLook(uint8_t* player);

    // ext g_bpPerLook (default on).
    bool     PerLook();
    void     SetPerLook(bool on);

} // namespace engine::backpack_prop
