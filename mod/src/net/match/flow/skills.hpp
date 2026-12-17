#pragma once

#include "net/match/flow/skills-core.hpp"

#include <cstdint>

// Native `skills.c` survival-skill owner on top of `net::match::skill_sync`.
// `SK[]` pure table is `skill_sync::core::kSkills`; `SK_TAG`/`SK_V`; 4th skill;
// `skills_tick`/`on_spawn`/hooks; `sk_box_mods`; `sk_scav_pay`; **build-202 Collector**.
namespace net::match::skills {

    void Reset(); void Tick(); void OnSpawn();
    void OnHit(int victimSlot, uint64_t weaponSid, bool headshot, bool lethal);
    void OnDeath(int killerSlot, uint64_t weaponSid, bool headshot);
    void OnRecv(uint8_t slot, uint8_t type, const uint8_t* data, uint8_t size);

    int Skl(int id);                              // `skl`: effective level (Jack/LoneWolf)
    int Peer(int slot, int id);                   // `sk_peer`

    // ext `sk_iron_free`: Iron Grip II breaks the first pin / pull-out / body
    // shield grab on us for free, once per life. `what` only feeds the log.
    // The owner of a grab asks at the moment its escape window opens.
    bool IronFree(const char* what);
    void ResetIronFree();                         // life start / spawn

    // **build-202 `sk_parts_hook`**: Collector +10%/+20% match parts rounded up
    // to 5, ALSO counted toward the day's supplies (`g_clan_parts`), `pm_tally`
    // "Collector", `popup_push`, `net::clan::NoteAward`. Returns bonus.
    int PartsHook(int amount, int slot, bool own);

    // `sk_box_mods`: fill supplybox modifiers (Lucky Break etc.).
    void BoxMods(core::BoxMods& out);
    // `sk_scav_pay`: Scavenger own-kill drop. `spawnNothing`.
    bool ScavPay(uint64_t item, uint64_t& count);

    // Sharp Ears / Reviver / Awareness / molotov.
    float ListenDepleteMul(); float ListenRechargeMul(); float ReviveTimeMul(); float MolotovMul();
    uint64_t AwareUntil(); float TagRange();

    // ext sk_footwork_mul: the dodge cooldown x0.90 / 0.85 / 0.80 (1 = no skill).
    float FootworkMul() noexcept;

} // namespace net::match::skills
