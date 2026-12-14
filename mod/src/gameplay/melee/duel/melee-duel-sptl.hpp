#pragma once

#include <cstdint>

// melee_duel_sptl.c: melee DUEL SP TIMELINE - every half of an exchange at SP's
// time on both screens (one -hit from frame 0, full weight on the switch, impact
// cues on the visible impact, swing cues on the replica clock, finisher main clip
// cut in) + one "sptl:" line per exchange vs SP (t2r-duel-no-sptl.txt). Hook.
// Log "sptl:". Transcribed to native engine conventions; not runtime-verified.
namespace gameplay::melee_duel_sptl {

    inline constexpr int   kMaxPeers = 8;

    bool On() noexcept;        // off under t2r-duel-no-sptl.txt

    // Mark the start of an exchange half on `slot` at SP time.
    void NoteExchangeHalf(uint32_t slot, uint64_t nowMs, bool attacker);

    // Impact cue on the visible impact / swing cue on the replica clock.
    void NoteImpact(uint32_t slot, uint64_t nowMs);
    void NoteSwing(uint32_t slot, uint64_t nowMs);

    // ---- the exchange measurement (ext sptl_note_*) -----------------------------------
    void NoteSwingStart(int row, float speed);              // our swing started
    void NoteRemoteSwing(uint32_t slot, int row, int tce); // the partner's SWING arrival
    void NotePairStart();                                  // a duel pair just started here
    void Emit(const char* why);                            // one "sptl:" line vs SP
    float CueScale(int tc, int tce);                        // sptl_cue_k
    // sptl_cue_shift: the victim cue shift after a hit-confirm wait (0 = none).
    int CueShift() noexcept;
    // ps_take_other40: why the other half's puppet may not take our clip blend
    // (nullptr = no reason). Only the conditions whose owners are ported are
    // judged; the rest read paired / duel state this checkout does not expose.
    const char* PsTakeOther(int k, int own) noexcept;
    // dtail_miss: our swing was ruled DODGED with the engine -hit move running
    // (1 = the tail took the swing clip over).
    int DtailMiss(const char* why) noexcept;

    void Tick(uint64_t nowMs);
    void Reset();

    bool Active(uint32_t slot) noexcept;

    // ---- native seams (engine / psync / log) ---------------------------
    void LogSptl(uint32_t slot, const char* text) noexcept;   // "sptl:" line
    bool PsyncActive(uint32_t slot) noexcept;

} // namespace gameplay::melee_duel_sptl
