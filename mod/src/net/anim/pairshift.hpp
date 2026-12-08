#pragma once

#include <cstdint>

// Native paired-move anti-wall shift (tools/ext/pairshift.c). Pure DP/path
// geometry in net::anim::pairshift::core; the async 8-ray rings use
// engine::raycast; key points come from engine::anim::PairEnd (ext
// psync_pair_end) and durations from engine::anim::Duration (ext psync_dur).
//
// pg_gate() wraps the plain pair gate: it first tries a verified shift profile
// (published for psync_start) and only then asks the underlying gate; a pair is
// refused only when no shift up to kMax clears AND the plain gate blocks; an
// unsolvable ring with a clear plain gate plays unshifted. `t2r-no-pair-shift.txt`
// restores the old behaviour exactly. Yields while t2r-ext.dll is loaded.
//
// Verdict: 0 blocked, 1 clear, 2 pending (re-ask next frame).
namespace net::anim::pairshift {

    void Install();
    void Tick(uint64_t frame);   // drain ray results / advance pending profiles
    void Reset();

    // ext pg_end_ph: the pair's end phase for the next gate (0 = the full move).
    void SetEndPh(float ph);

    // `pg_gate`: `ap` = apReference pos xyz + quat xyzw (7 floats), `pv` = victim
    // pos, `ml` = our pos, `att`/`vic` clip names, `tag` a log tag. `gun` uses the
    // gun-execution tracks. `keyx` is the caller's gate key salt.
    int PgGate(uint32_t slot, const char* att, const char* vic, const float ap[7],
               const float pv[3], const float ml[3], int gun, const char* tag,
               uint64_t keyx = 0);

    // `pws_take`: psync_start takes a verified profile for the same slot/clips,
    // ap within 0.8 m, <= 3 s old; `apInOut` is moved by S_0. `S` is filled with
    // the 6 keys; returns true when a dynamic profile was taken.
    bool PwsTake(uint32_t slot, const char* att, const char* vic, float apInOut[7],
                 float S[6][2], float* tend, bool* dyn);

    bool Installed() noexcept;

} // namespace net::anim::pairshift
