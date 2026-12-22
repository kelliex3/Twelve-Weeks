// Standalone harness for the music cue-pool rotation (ext MusicPick):
//   g++ -std=c++20 -Wall -Wextra -Werror -pedantic -I mod/src
//       mod/tests/music_rotation_core_test.cpp -o /tmp/music_rotation_core_test
//       && /tmp/music_rotation_core_test

#include "net/audio/music/music-family-core.hpp"

#include <cstdio>

namespace {

    using namespace net::audio::music_family::core;

    int fails = 0;
    void Check(bool ok, const char* what)
    {
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
        if (!ok) ++fails;
    }

} // namespace

int main()
{
    const Cue pool[3] = {
        { 100.0f, kWlf,  20.0f, "wlf-short" },
        { 100.0f, kAny,  20.0f, "any-short" },
        { 100.0f, kSera, 20.0f, "sera-short" },
    };
    PickParams p;
    p.wantFlav = kWlf;
    p.loopBpm = 100.0f;
    p.lo = 25.0f;
    p.hi = 40.0f;

    PickState st{};
    const int first = PickCue(pool, 3, st, p, 1000, 0.0f);
    Check(first >= 0, "a cue is picked from a fitted pool");
    const int second = PickCue(pool, 3, st, p, 1000, 0.0f);
    Check(second >= 0 && second != first, "the no-repeat history skips the last pick");

    p.loopBpm = 70.0f;   // no cue fits the loop grid
    PickState st2{};
    Check(PickCue(pool, 3, st2, p, 1000, 0.0f) == -1,
          "a bpm that fits no cue leaves the pool empty");

    p.loopBpm = 0.0f;
    p.lvl = 0;
    p.lo = 10.0f;
    p.hi = 10.0f;       // every cue is "long" -> no sting at first contact
    PickState st3{};
    Check(PickCue(pool, 3, st3, p, 1000, 0.0f) == -1,
          "a long sting is refused at first contact");

    p.hi = 40.0f;
    p.cdMs = 60000;
    PickState st4{};
    const int a = PickCue(pool, 3, st4, p, 1000, 0.0f);
    const int b = PickCue(pool, 3, st4, p, 2000, 0.0f);
    Check(a >= 0 && b >= 0 && b != a, "cooldown and history still leave a cue");

    if (fails) {
        std::printf("music rotation core: %d check(s) failed\n", fails);
        return 1;
    }
    std::printf("music rotation core: all checks passed\n");
    return 0;
}
