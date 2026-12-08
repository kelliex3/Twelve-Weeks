#pragma once

#include <cstdint>

// anticheat.c: the anti-cheat module. The reference implementation is not in
// the public tree (`t2r-no-anticheat.txt` = off), so this is the guarded host
// side: build with `TO1_ANTICHEAT` to link the real module in; without it every
// call below is inert and the game is unchanged.
namespace net::anti_cheat {

#ifdef TO1_ANTICHEAT
    void Install();
    void Tick(uint64_t nowMs);
    bool On();                        // t2r-no-anticheat.txt = off
    void Report(const char* what);    // a detected anomaly
#else
    inline void Install() {}
    inline void Tick(uint64_t) {}
    inline bool On() { return false; }
    inline void Report(const char*) {}
#endif

} // namespace net::anti_cheat
