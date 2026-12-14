#pragma once

#include <cstdint>

// melee_hitfx.c: what a melee blow does to OUR screen and ears. BLUNT = SP
// concussion (stronger camera jolt, `*zgame-player-damage-punch*` + focus pull,
// tinnitus ring + mix duck, `*zgame-player-damage-sledge*` 2h); BLADE = slash cue
// (`blade_sfx.h` M_SLASH 2D) + slight shake + red pain overlay; FIST light
// concussion. Driven from melee_feel::mfk_victim_hit + immersion_tick.
// Weapon class `mhfx_class`. Opt-out `t2r-no-melee-hitfx.txt`, `t2r-no-fist-hitfx.txt`,
// `t2r-no-melee-hiring.txt`, `t2r-no-melee-sledge-fx.txt`, `t2r-no-blade-pcm.txt`.
// `mhfx_counter` heaviest concussion. Log "hitfx:". Native audio seams.
namespace gameplay::melee_hitfx {

    enum Class : int { kNone = 0, kBlunt = 1, kBlade = 2 };

    inline constexpr int    kHiN = static_cast<int>(2.6f * 48000);   // MHFX_HI_N
    inline constexpr int    kHiRate = 48000;
    inline constexpr float  kHiS = 2.6f;      // MHFX_HI_S
    inline constexpr uint64_t kAbbyUnarmed = 0x6ac05fba9c921900ULL; // fists

    int ClassOf(uint64_t weapon, int* twoH = nullptr, const char** name = nullptr); // mhfx_class

    // a blow hurt us + left us standing; all busy/teammate/reach filters applied.
    void Note(uint32_t slot, uint64_t weapon, float dmg);          // mhfx_note
    void Counter(uint32_t slot, uint64_t weapon);                  // mhfx_counter
    float PainLevel();                                             // mhfx_pain_level (blade overlay, 0.5s quadratic)
    void Tick(bool live, bool stunned);                            // mhfx_tick
    void Reset();

    // native audio/render seams
    int  AlsPlay(const int16_t* l, const int16_t* r, int n, int rate, float vol); // als_v2_play (hi whine buffers)
    void AlsFade(int a, int ms);                                                  // als_v2_fade
    bool AlsLive(int a);                                                          // als_v2_live
    // tinnitus ring (SP stun_ring.pcm / sfx-tinnitus tone): native layer owns the
    // wave source (game-derived, not shipped); sets a/b on success.
    bool AlsPlayTinnitus(float vol, int& a, int& b);
    bool StunTinnitusLive();                                                      // g_stt.v live (don't overlap stun ring)
    float SfxUserVolume();                                                        // sfx_user_volume()
    uint64_t ImmRsCall(uint64_t sid, int prio, float env);                        // imm_rs_call
    void GshAdd(float a, float b, float c);                                       // gsh_add
    int  BladeCuePlay(int cue, float vol, uint64_t ent, const char* tag);         // blade_cue_play
    bool BladePcmOn();                                                            // blade_pcm_on
    bool MwsNative();                                                             // g_mws_native_t60 window
    void Muffle(float msWindow);                                                  // blast-muffle window (IMM_MF_ON)

} // namespace gameplay::melee_hitfx
