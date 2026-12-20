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
// restores the old behaviour exactly.
//
// Verdict: 0 blocked, 1 clear, 2 pending (re-ask next frame).
namespace net::anim::pairshift {

  void Install();
  void Tick(uint64_t frame);  // drain ray results / advance pending profiles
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
  // The received shift profile (ext g_pws_rx): the sender's solved keys,
  // consumed once the pair has stamped them.
  struct RxProfile {
    bool     ok = false;
    uint32_t uid = 0;
    bool     dyn = false;
    float    tend = 0.0f;
    float    S[6][2] = {};
  };
  void      NoteProfile(uint32_t uid, bool dyn, float tend, const float S[6][2]);
  RxProfile TakeProfile();
  inline constexpr int kPwsNk = 6;
  inline constexpr int kPwsTrailerLen = 6 + kPwsNk * 2 * 2;

  // The START trailer: 'W','S', dyn, key count, tend*100, then the keys in
  // millimetres (int16).
#pragma pack(push, 1)
  struct PwsTrailer {
    std::uint8_t  magic[2];
    std::uint8_t  dyn;
    std::uint8_t  nk;
    std::uint16_t tend100;
    std::int16_t  keys[kPwsNk][2];
  };
#pragma pack(pop)
  static_assert(sizeof(PwsTrailer) == kPwsTrailerLen, "pair-shift trailer");
  const RxProfile& PeekProfile();
  // Pack the stored profile as a START trailer ('W','S',dyn,6, tend*100, 6x2 int16 mm).
  // Returns its length (0 = nothing stored).
  int  PackTrailer(uint8_t* out) noexcept;
  // Read a START trailer into the store (uid keys it).
  void ReadTrailer(uint32_t uid, const uint8_t* b, uint64_t len) noexcept;

  bool PwsTake(uint32_t slot, const char* att, const char* vic, float apInOut[7],
         float S[6][2], float* tend, bool* dyn);

  bool Installed() noexcept;

} // namespace net::anim::pairshift
