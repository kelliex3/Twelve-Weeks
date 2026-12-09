#pragma once

#include <cstdint>

// lipsync.c: voice chat moves the talker's mouth.
//
// There is no talk clip in the game data. The engine's own lip sync reads the
// vox record's LIPS stream through VoxController vtable slot +0xf0, and the
// face Update starts the default talk facial anim through slot +0x140. Both
// slots of the 7 VoxController vtables are redirected: for a body that talks
// on voice chat we return our own phoneme blend (the engine's smoother does
// the rest) and answer "talking". The owner of a controller is the same
// handle/generation check voxchar uses.
//
// t2r-lip.txt: `off` = no mouth movement, `set=a,b,c...` = the phoneme set.
// t2r-lip-test.txt (dev A/B): a phoneme test that measures the jaw relative to
// the head. Log "lipsync:" / "lip test:".
namespace net::audio::lipsync {

    void Tick();      // config (3 s), vtable install, talker list, test clock
    void Reset();

} // namespace net::audio::lipsync
