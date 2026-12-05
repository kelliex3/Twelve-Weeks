#pragma once

#include <cstdint>

// Native owner of the BODYSHIELD skill (tools/ext/bodyshield.c).
//
// The grab is two state machines from bodyshield-core.hpp: the attacker owns the
// aim, the kill block and its damage, the victim judges its own escape QTE / mash
// and owns its death. Both screens switch the same 3-segment SP chain (enter,
// hold / hold-aim, end) from the grab's move word.
//
// This owner yields completely while t2r-ext.dll is loaded. It uses the ext's
// MSG_BS 0x5C bytes for ACC / AIM / END / KILL and sends its own kOpStart start
// wire, because the native build has no psync START message. Only the two
// participants replay the grab; the ext's third-party cosmetic replay needs the
// psync START broadcast that this checkout does not carry.
//
// `t2r-no-bodyshield.txt` next to the exe turns the grab off (read-only opt-out).

namespace gameplay::bodyshield {

    inline constexpr bool kEnabled = true;

    void Install();
    void Tick();        // input, both state machines, prompts, resends
    void PostNetTick(); // deterministic pair placement, after replication
    void OnEvent(uint8_t sender, const uint8_t* body, uint8_t size);
    void Reset();

    // A damage message landed on us (the receive path calls this before applying
    // it). While we are an aim shield our own team may hit us; the owner books it
    // so the attacker lets go / the finisher can be broken.
    void OnDamage(int senderSlot, float damage);

    // ext `bs_ff_allow`: a teammate's hit on us passes while we are a shield and
    // for the short tail after it. Exposed for the damage filter seam.
    bool FriendlyFireAllowed(int shooterSlot);

    bool Installed() noexcept;

} // namespace gameplay::bodyshield
