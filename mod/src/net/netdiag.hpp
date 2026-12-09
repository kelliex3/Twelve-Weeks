#pragma once

#include <cstdint>

// netdiag.c: the TWELVE WEEKS connect check, logged. winmm's ws2_32 calls
// (connect / send / recv / sendto / recvfrom) are wrapped to count only, and
// "connect check:" reports what moved between the entry page going up and
// leaving: no 04 reply for the 03s sent = UDP to the server does not get
// through; no TCP bytes = the login path is down.
//
// In the unified codebase the ext's fixed winmm IAT slots become a runtime walk
// of our own module's ws2_32 imports. t2r-no-netdiag.txt = not installed.
namespace net::netdiag {

    bool On();

    // Wrap our module's ws2_32 imports (counting only; idempotent).
    void Install();

    // The entry page went up: remember the counters.
    void Mark();
    // The entry page left: the "connect check:" line. `ok` = the flow went on
    // into the menu world load.
    void Report(bool ok);

} // namespace net::netdiag
