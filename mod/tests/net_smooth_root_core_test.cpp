// Standalone harness for the root-vec4 interpolation and relay dedup rules:
//   g++ -std=c++20 -Wall -Wextra -Werror -pedantic -I mod/src
//       mod/tests/net_smooth_root_core_test.cpp -o /tmp/net_smooth_root_core_test
//       && /tmp/net_smooth_root_core_test

#include "net/game/smooth/net-smooth-core.hpp"

#include <cmath>
#include <cstdio>
#include <limits>

namespace {

    using namespace net::netsmooth::core;

    int fails = 0;
    void Check(bool ok, const char* what)
    {
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
        if (!ok) ++fails;
    }
    bool Near(float a, float b) { return std::fabs(a - b) < 1e-4f; }

} // namespace

int main()
{
    float o[4];
    const float id[4] = { 0, 0, 0, 1 };
    Check(InterpRootVec4(id, id, 0.5f, o) && Near(o[3], 1.0f),
          "identity stays identity");

    const float neg[4] = { 0, 0, 0, -1 };
    Check(InterpRootVec4(id, neg, 0.25f, o) && Near(o[3], 1.0f),
          "the opposite hemisphere blends the short way, nearer sign kept");
    Check(InterpRootVec4(id, neg, 0.75f, o) && Near(o[3], -1.0f),
          "past the midpoint the sign follows the other sample");

    const float qa[4] = { 1, 0, 0, 0 }, qb[4] = { 0, 1, 0, 0 };
    Check(InterpRootVec4(qa, qb, 0.5f, o)
          && Near(o[0], 0.7071067f) && Near(o[1], 0.7071067f),
          "unit quaternions are renormalised");

    const float na[4] = { 2, 0, 0, 0 }, nb[4] = { 0, 2, 0, 0 };
    Check(InterpRootVec4(na, nb, 0.5f, o) && Near(o[0], 1.0f) && Near(o[1], 1.0f),
          "non-unit vectors interpolate linearly without renormalising");

    float bad[4] = { std::numeric_limits<float>::quiet_NaN(), 0, 0, 1 };
    Check(!InterpRootVec4(id, bad, 0.25f, o) && Near(o[3], 1.0f),
          "a non-finite pair falls back to the nearer sample");
    Check(!InterpRootVec4(id, bad, 0.75f, o) && std::isnan(o[0]),
          "the fallback follows f");

    Check(InterpRootVec4(id, qb, -1.0f, o) && Near(o[3], 1.0f),
          "f clamps at 0");
    Check(InterpRootVec4(id, qb, 9.0f, o) && Near(o[1], 1.0f),
          "f clamps at 1");

    RelayDedup d;
    Check(d.Allow(1, 2, 10, 1000), "the first relayed state passes");
    Check(!d.Allow(1, 2, 10, 1100), "a repeat inside 250 ms is dropped");
    Check(d.drops == 1, "the drop is counted");
    Check(d.Allow(1, 2, 10, 1260), "the keepalive passes after the window");
    Check(d.Allow(1, 2, 11, 1270), "a new sequence passes at once");
    Check(d.Allow(2, 2, 11, 1270), "another destination is independent");
    Check(d.Allow(1, 2, 11, 1280, true), "off passes everything");
    d.Reset();
    Check(d.Allow(1, 2, 11, 1280), "reset forgets the window");

    if (fails) { std::printf("net smooth root core: %d check(s) failed\n", fails); return 1; }
    std::printf("net smooth root core: all checks passed\n");
    return 0;
}
