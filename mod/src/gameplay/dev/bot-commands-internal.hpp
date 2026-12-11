#pragma once

#include <cstddef>
#include <cstdint>

#include "gameplay/dev/bot-internal.hpp"

// Private to the command implementation TUs: the per-call context Step builds
// once per program line, and the group entry points it dispatches to.
namespace gameplay::bot::cmd {

    // One Step() call, carrying the values Step computes once.
    struct Ctx {
        const char*  cmd;
        const char*  args;
        char*        why;
        size_t       wn;
        uint64_t     now;
        uint64_t     el;
        const float* me;     // our locator (8 floats), valid when haveMe
        bool         haveMe;
        float*       o;      // opponent locator scratch (8 floats)
    };

    // Returned by a group when the command is not one of its own.
    inline constexpr int kUnhandled = 2;

    // Shared command helpers (bot-commands.cpp).
    bool OurSwing();

    // Command groups. Setup runs before the live-match gate; the rest after it.
    int Setup(const Ctx& c);
    int Move(const Ctx& c);
    int Combat(const Ctx& c);
    int Scenario(const Ctx& c);
    int Dump(const Ctx& c);

} // namespace gameplay::bot::cmd
