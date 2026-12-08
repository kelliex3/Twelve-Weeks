#pragma once

#include <cstdint>

// dpadlog.c: weapon cross / d-pad / hover wheel logger. Logs, on change only
// (prefix "dpad:"): the cross / wheel engine commands, the script natives that
// answer, the item in the hand, the carried inventory, and the cross widgets
// (hover / state / visibility per slot).
//
// On by default in dev builds (`t2r-no-dpad-log.txt` = off); release builds log
// only with `t2r-dpad-log.txt`.
namespace gameplay::dpadlog {

    bool On() noexcept;

    // Per frame from boot: command edges, UI-state natives, hand / carried set,
    // and the widget hover walk while the cross is shown.
    void Tick(uint64_t nowMs);
    void Reset();

    // ---- native seams --------------------------------------------------
    // inv_qty(item): how many of an item we carry (the ext's inventory query).
    uint64_t InvQty(uint64_t item) noexcept;
    // A widget's draw alpha / own alpha / hover result, by gui2 path.
    float WidgetAlpha(uint64_t path) noexcept;
    uint32_t WidgetState(uint64_t path) noexcept;
    bool  WidgetHovered(uint64_t path) noexcept;
    // The item id in the hand (get-player-weapon-id).
    uint64_t HeldItem() noexcept;
    // A script native that answers 0 by name (joypad-command-active? wrapper).
    uint64_t CommandActive(uint64_t command) noexcept;

} // namespace gameplay::dpadlog
