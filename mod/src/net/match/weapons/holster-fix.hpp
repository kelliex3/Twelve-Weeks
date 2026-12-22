#pragma once

// The Holster state-request gate (the core of the ext's sreq_hook /
// "holster fix"). It refuses the local item controller's animated Holster
// request while a paired half, a downed body, a duel or the TAB menu owns the
// weapon, and stamps the refusal frame the ps57 backpack recovery waits for.
namespace net::match::weapons::holster_fix {

    // Idempotent. Installs the inline hook when the pinned prologue matches.
    bool Install();

    // Per-frame: run a queued back-in-hand draw after the debt was paid.
    void Tick();

}
