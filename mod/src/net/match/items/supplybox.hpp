#pragma once

#include "net/match/items/supplybox-core.hpp"
#include "net/match/flow/skills-core.hpp"

#include <cstdint>

// Native `supplybox.c`: 2013 supply box contents. `b13_*`; `g_lms_box`/`g_b13_uber`;
// Lucky Break `box_mods_t`; `t2r-box-power-ammo`, `t2r-box-melee-2013`, `t2r-box-stock`,
// `t2r-blade-common`, `t2r-no-lms`. No raw VA / `t2r_abi`.
namespace net::match::supplybox {

    // `b13_fill_begin` / `b13_after_open`. `slot`. 
    void Reset(); void Tick(); 
    void FillBegin(uint64_t box); void FillEnd(uint64_t box); void AfterOpen(uint64_t box, int wasOpen);

    // produce a 2013 plan. `fgc`, `firstLifeBox`. `kdr`. `boxMods`.
    int BuildPlan(int fgc, int firstLifeBox, float kdr, const net::match::skills::core::BoxMods& mods);
    // `b13_drop_pick`: own-kill drop. `mode`. `handWeapon`/`lastWeapon` build-202 `pref_long`.
    bool DropPick(int mode, uint64_t& item, uint64_t& count, uint64_t handWeapon=0, uint64_t lastWeapon=0);

    // `b13_take`. 
    bool Take(uint64_t& item, uint64_t& count, int& kind);

    // `b13_slot_count` **no raw patch**: native slot-count seam.
    void NoteSlotCount(uint64_t box, int& slotCount, bool stock);

    // `g_b13_uber` / `g_lms_box`.
    bool Uber(); void NoteUber(bool); 
    // `g_box_open_tid`: a player's open (native thread id, no raw).
    void NoteBoxOpenThread(uint32_t tid);

    // `b13_name`. no generated table.
    const char* Name(uint64_t item);

} // namespace net::match::supplybox
