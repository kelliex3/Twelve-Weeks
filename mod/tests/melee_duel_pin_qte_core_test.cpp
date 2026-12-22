// Standalone harness for the melee-duel-pin QTE prompt rules:
//   g++ -std=c++20 -Wall -Wextra -Werror -pedantic -I mod/src
//       mod/tests/melee_duel_pin_qte_core_test.cpp -o /tmp/pin_qte_test && /tmp/pin_qte_test

#include "gameplay/melee/duel/melee-duel-pin-core.hpp"

#include <cstdio>

namespace {

    using namespace gameplay::melee_duel_pin::core;

    int fails = 0;
    void Check(bool ok, const char* what)
    {
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
        if (!ok) ++fails;
    }

} // namespace

int main()
{
    // RingAt: the prompt shows ring+grace before the contact, never before open.
    Check(RingAt(1000, 2000, 200, 30) == 1770, "the ring starts ring+grace before the end");
    Check(RingAt(1800, 2000, 200, 30) == 1800, "it never shows before the QTE opened");
    Check(RingAt(0, 100, 200, 30) == 0, "a short window clamps at zero");
    Check(RingAt(1000, 2000, 200, 30, 150) == 1670,
          "Iron Grip extends the ring window by 1.5x");

    // PressValid: open .. end + grace.
    Check(!PressValid(999, 1000, 2000), "a press before the open is invalid");
    Check(PressValid(1000, 1000, 2000), "the open frame is valid");
    Check(PressValid(2000, 1000, 2000), "the contact frame is valid");
    Check(PressValid(2000 + kGraceMs, 1000, 2000), "the grace tail is valid");
    Check(!PressValid(2001 + kGraceMs, 1000, 2000), "past the grace is invalid");

    // PressBurns: a press well before the prompt burns the QTE.
    Check(PressBurns(1000, 1000 + kBurnMs + 1), "an early mash burns");
    Check(!PressBurns(1000, 1000 + kBurnMs), "at the burn margin it does not");

    // PressLockedOut: the previous press locks the next one for kLockMs.
    Check(PressLockedOut(1000 + kLockMs - 1, 1000), "a press inside the lock is dropped");
    Check(!PressLockedOut(1000 + kLockMs, 1000), "after the lock it counts");
    Check(!PressLockedOut(500, 0), "no previous press means no lock");

    if (fails) { std::printf("pin qte core: %d check(s) failed\n", fails); return 1; }
    std::printf("pin qte core: all checks passed\n");
    return 0;
}
