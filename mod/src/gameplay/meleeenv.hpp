#pragma once

#include <cstdint>

// meleeenv.c: melee next to a car - the engine's move search (FindMeleeMove)
// sometimes picks a glass-break swing over the plain swing at the enemy standing
// right there. While the search runs, the per-candidate check answers "no" for a
// glass-break candidate when a live enemy puppet is within 2.5 m, +-70 deg of our
// facing (the search then takes its next candidate by its own rules).
//
// The ext also vetoes engine-picked player DISARM moves (they duplicated the
// weapon one-sided), engine fist stun -hit moves, refused duel rows (ps41b turn
// lock) and SP's opener rule. This mod has the turn-lock owner
// (melee_duel_parry::TlVeto); the other owners are not present, so their
// predicates are exposed as seams that resolve to "not a candidate of that kind".
//
// Opt-outs (re-read every 2 s): `t2r-melee-env-ok.txt` (glass veto off),
// `t2r-engine-disarm-ok.txt` (stock disarm allowed), `t2r-duel-opener-ps30.txt`
// (opener rule off). Log "melee env:". Native seams; not runtime-verified.
namespace gameplay::meleeenv {

    inline constexpr float kReachM     = 2.5f;   // me_enemy_ahead radius
    inline constexpr float kConeCos    = 0.342f; // cos 70 deg
    inline constexpr float kHeightM    = 1.5f;   // +- height window
    inline constexpr int   kMaxPeers   = 8;

    bool On() noexcept;   // glass veto on (!t2r-melee-env-ok.txt)

    // The per-candidate answer while FindMeleeMove runs (me_cand_hook): true =
    // refuse this candidate. `moveName` = the move's name sid (atk+0).
    //
    // Ordering matters (me_cand_hook): VetoBefore runs INSTEAD of the engine check
    // (disarm / stun -hit are refused whatever the engine says); VetoAfter runs only
    // after the engine's own check passed (turn lock / opener / glass).
    bool VetoBefore(uint64_t moveName) noexcept;
    bool VetoAfter(uint64_t moveName) noexcept;
    bool VetoCandidate(uint64_t moveName) noexcept;   // VetoBefore || VetoAfter (legacy entry)

    // ---- ps31 / ps32 / ps33 ender memory -------------------------------------
    // The duel contact feeds a landed 4th-hit ender: kind 1 = 4-punch, 2 = 4-kick
    // (the next press inside kEnderMs on the same partner starts SP's stun combo).
    void NoteEnder(int kind, uint64_t nowMs) noexcept;
    // A duel blow landed: `row` is the MDU_MOVES row of its pair. Ports
    // mdu_p31_ender - arms the ps31 ender memory and the ps32/ps33 chains.
    void NoteLandedRow(int row, uint64_t nowMs) noexcept;
    // The wanted opener row's intro is being forced until `untilMs` (ext
    // g_p31.force_intro_until): the opener rule stays out of the search meanwhile.
    void ForceOpenerIntro(uint64_t untilMs) noexcept;
    // The row the opener rule wanted when it vetoed the engine's opener (0 = none);
    // the duel starts it through start-melee-action if nothing started.
    uint64_t OpenerWant() noexcept;
    const char* OpenerWhy() noexcept;
    void ClearOpenerWant() noexcept;

    // Nearest live enemy puppet in front of us (2.5 m, +-70 deg, +-1.5 m height);
    // returns its slot or -1 and writes the horizontal distance. One scan per frame.
    int EnemyAhead(float* dist) noexcept;

    // Called by the engine hook around the search (me_find_hook): the vetoes that
    // only apply inside it. The hook registration itself is
    // `InstallFindHook`, a seam the engine layer provides.
    void SetInMoveSearch(bool in) noexcept;
    bool InMoveSearch() noexcept;

    void Tick();    // invalidate the per-frame enemy scan
    void Reset();

    // ---- native seams (engine / other owners) --------------------------
    bool GlassMove(uint64_t moveName) noexcept;      // the 18 glass-break move names
    bool DisarmMove(uint64_t moveName) noexcept;     // mdis_veto.h table
    bool EngineStunHit(uint64_t moveName) noexcept;  // ps32 fist stun -hit rows
    bool OpenerCand(uint64_t moveName) noexcept;     // ps31 opener rows
    bool OpenerVeto(uint64_t moveName) noexcept;     // ps31 SP opener rule wants another row
    bool GlassOk() noexcept;                        // t2r-melee-env-ok.txt
    bool DisarmOk() noexcept;                       // t2r-engine-disarm-ok.txt
    bool OpenerOk() noexcept;                       // t2r-duel-opener-ps30.txt

} // namespace gameplay::meleeenv
