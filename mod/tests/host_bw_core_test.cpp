// Standalone harness for the host upload budget (ext hostbw.h):
//   g++ -std=c++20 -Wall -Wextra -Werror -pedantic -I mod/src
//       mod/tests/host_bw_core_test.cpp -o /tmp/host_bw_core_test && /tmp/host_bw_core_test

#include "net/game/smooth/host-bw-core.hpp"

#include <cstdio>

namespace {

    using namespace net::netsmooth::hostbw;

    int fails = 0;
    void Check(bool ok, const char* what)
    {
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
        if (!ok) ++fails;
    }

} // namespace

int main()
{
    State h;
    Init(h, false, 600.0);
    Check(Msg7(h, 1000.0, 0, 1, 30.0f, 600, 1000), "off passes everything");

    Init(h, true, 1.0);   // 1 KB/s budget
    Tick(h, 1.0, 0);
    Tick(h, 601.0, 102400);   // ~170 KB/s demand over the window
    Check(h.level >= 2, "demand over budget raises the level");

    const bool far1 = Msg7(h, 1200.0, 0, 1, 30.0f, 600, 102400);
    const bool far2 = Msg7(h, 1200.0, 0, 1, 30.0f, 600, 102400);
    Check(far1 && !far2, "a far relayed pair is paced to its interval");
    Check(Msg7(h, 1200.0, 0, 1, 5.0f, 600, 102400), "a near pair is never touched");
    Check(h.nDropped == 1 && h.bDropped == 600, "the drop is counted with its bytes");

    Check(LevelFor(0, 0.5) == 0 && LevelFor(0, 1.1) == 1
          && LevelFor(1, 1.1) == 1, "level rises at the thresholds");
    Check(LevelFor(2, 1.2) == 2 && LevelFor(2, 0.5) == 0,
          "down needs headroom under the hysteresis");

    if (fails) { std::printf("host bw core: %d check(s) failed\n", fails); return 1; }
    std::printf("host bw core: all checks passed\n");
    return 0;
}
