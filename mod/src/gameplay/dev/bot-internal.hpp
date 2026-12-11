#pragma once

#include <cstddef>
#include <cstdint>

#include "gameplay/dev/bot.hpp"

// Shared internals of the DEV test bot. The public surface lives in bot.hpp;
// everything here is private to the bot's translation units.
namespace gameplay::bot {

    namespace detail {

        struct Line { char t[kMaxLine]; };

        struct State {
            Line     ln[kMaxLine];
            int      n = 0, cur = 0, started = 0, loopsLeft = 0, loopsTotal = 0, tslot = -1;
            int      god = 0, ph = 0, doneLogged = 0;
            uint64_t t0 = 0, cmdMs = 0, pollMs = 0, a0 = 0, a1 = 0;
            int      i0 = 0, i1 = 0;
            float    f0 = 0.0f, f1 = 0.0f;
            uint64_t mtimeLo = 0;
            unsigned mtimeHi = 0;
            float    maxhp = 0.0f;
            // pad steering
            float    pv[2] = {};
            uint64_t pvT = 0, walkT0 = 0, walkCk = 0;
            float    walkD0 = 0.0f;
        };
        inline State g;

    } // namespace detail

    using detail::g;

    inline constexpr uint64_t kTimeoutWalk = 14000;
    inline constexpr uint64_t kTimeoutDefault = 10000;

    // ---- shared helpers (bot-input.cpp) ----
    uint64_t Now();
    uint64_t PT_MS();
    bool BotReady();
    int BotSelf();
    bool MyLoc(float o8[8]);
    int Opp(float loc8[8]);
    void SetPose(const float l[8], float x, float z, float yaw);
    void Teleport(const float t[4]);
    int PadWalk(const float l[8], float hd, float mag);

    // ---- program (bot-program.cpp) ----
    void Load();
    void Next();

    // ---- command step (bot-commands.cpp) ----
    int Step(const char* cmd, const char* args, char* why, size_t wn);

} // namespace gameplay::bot
