// anti-cheat.cpp - the anti-cheat module's native host side.
//
// The reference `anticheat.c` is not in the public tree, so only the host
// plumbing lives here, behind `TO1_ANTICHEAT`: a build with the real module
// linked installs it, ticks it, and routes its reports; a build without it
// compiles to nothing (the header's inline no-ops).

#include "anti-cheat.hpp"

#ifdef TO1_ANTICHEAT

#include "engine/core/config/flag.hpp"
#include "log.hpp"

namespace net::anti_cheat {

    namespace {
        bool g_installed = false;
        uint64_t g_reports = 0;
    }

    bool On() { return !engine::flag::Present("t2r-no-anticheat.txt"); }

    void Install()
    {
        if (g_installed || !On()) return;
        g_installed = true;
        TO1_LOG("anticheat: module installed");
    }

    void Tick(uint64_t nowMs)
    {
        (void)nowMs;
        if (!On()) return;
        if (!g_installed) Install();
        // the real module's per-frame work plugs in here
    }

    void Report(const char* what)
    {
        if (!what || !On()) return;
        ++g_reports;
        TO1_LOG("anticheat: report #%llu: %s", static_cast<unsigned long long>(g_reports), what);
    }

} // namespace net::anti_cheat

#endif // TO1_ANTICHEAT
