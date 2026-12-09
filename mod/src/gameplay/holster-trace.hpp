#pragma once

#include <cstdint>

// holster_trace.c - HOLSTER TRACER (every put-away / holster / draw on any body,
// with a symbolized caller stack, dumped around paired-move starts).
//
// This module is the gated data half: the private holster_sids.h name table is
// included when present (`__has_include`) and the ring / record / symbol dump is
// native. The engine-site stubs and native wrappers of the ext install through
// the engine hook layer and report here with `Note`.
//
// On: dev builds (`t2r-no-trace-holster.txt` = off); release builds only with
// `t2r-trace-holster.txt`. Log "htr:".
namespace gameplay::holster_trace {

    inline constexpr int kRing = 8192;   // HTR_N
    inline constexpr int kPre  = 90;     // frames before a move start in the dump
    inline constexpr int kPost = 90;     // frames after

    bool On() noexcept;

    // Is this a put-away / holster / draw anim name? (holster_sids.h; without
    // the private table only 0 answers, so nothing is guessed.)
    bool IsHolsterAnim(uint64_t sid) noexcept;

    // One traced engine entry (the ext's htr_rec): kind HK_*, body -1 own /
    // 0..7 puppet, the four args and the return address.
    void Note(int kind, int body, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3,
              uint64_t ra) noexcept;

    // Per frame: print the new records rate-limited, and dump the ring window
    // around every paired-move start.
    void Tick(uint64_t nowMs);
    void Reset();

    const char* KindName(int kind) noexcept;   // HK_NAME
    // Wrap the traced DC natives' handlers (retried each frame until all are found).
    void WrapNatives();
    // Install the trace-only mid hooks on the engine entries (prologue-validated,
    // dev only). The engine function runs unchanged; its args are recorded.
    void InstallSites();
    // Register this module's own functions for the symbol dump (ext htr_ext_sym).
    void RegisterSymbol(void* fn, const char* name) noexcept;

} // namespace gameplay::holster_trace
