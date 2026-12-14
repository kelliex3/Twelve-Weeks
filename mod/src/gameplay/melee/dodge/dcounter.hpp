#pragma once

#include <cstdint>

// Native owner of the dodge counter (tools/ext/dcounter.c). Pure rules in
// gameplay::dcounter::core; ctxdown supplies the kind-3/4/5 "dc-*" rows, paired
// supplies the kCtxdown pair, the dodge seam (gameplay::melee_dodge) arms it,
// the hit goes through net::engine::FireAttack (one normal melee blow, a
// would-kill is the Melee Down, never a kill), and net::audio::xcam routes the
// melee camera / music seam.
//
// This owner yields completely while t2r-ext.dll is loaded.
// `t2r-no-dodge-counter.txt` next to the exe is a read-only opt-out.
//
// Psync ACK / partner refusal on the countered client and the psync path gate
// rays (pg_gate_base) are native seams not yet produced here; placement uses the
// ctxdown row's authored anchor adjusted by the capped step-in rule.
namespace gameplay::dcounter {

    void Install();
    void Tick();
    void Reset();

    // Fed by the dodge seam when a blow was really dropped (ext dc_arm).
    void Arm(int slot, uint64_t nowMs);

    // A pin-escape stamp (ext g_dc_pin_esc_ms).
    void NotePinEscape(int slot, uint64_t nowMs);

    // The counter window is open now (ext dc_armed_at).
    bool ArmedAt(uint64_t nowMs) noexcept;

    // Every damaging hit on us (ext dc_note_hit): 1 = drop it (the counter owns both bodies).
    int NoteHit(int attackerSlot, uint64_t weapon, float dmg);

    bool Installed() noexcept;

} // namespace gameplay::dcounter
