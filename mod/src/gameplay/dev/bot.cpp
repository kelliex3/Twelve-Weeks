// bot.cpp: DEV test bot - public API (On / Active / Cursor / Tick / Reset).
//
// The implementation is split by responsibility:
//   bot-program.cpp   t2r-bot.txt polling / parsing and the program buffer
//   bot-input.cpp     locator / opponent / pad steering helpers, native seams
//   bot-commands.cpp  the command implementations (Step)
//   bot-internal.hpp  the shared internal state and declarations
#include "gameplay/dev/bot-internal.hpp"

#include <cstdio>
#include <cstring>

#include "log.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "net/anim/paired.hpp"

namespace gameplay::bot {

    bool On() noexcept { return engine::flag::Present("t2r-bot.txt"); }

    bool Active() noexcept { return g.started != 0; }
    int Cursor() noexcept { return g.started ? g.cur : -1; }

    void Tick(uint64_t nowMs)
    {
        const uint64_t now = nowMs ? nowMs : Now();
        if (now - g.pollMs >= kPollMs) { g.pollMs = now; Load(); }
        if (!g.started) return;

        if (g.god && BotReady()) {
            float hp = engine::local_player::Health();
            if (hp > g.maxhp) g.maxhp = hp;
            const int maxHp = PLAYER::GET_MAX_HEALTH();
            if (static_cast<float>(maxHp) > g.maxhp) g.maxhp = static_cast<float>(maxHp);
            if (hp > 0.0f && hp < g.maxhp - 0.5f && g.maxhp > 1.0f && !net::anim::paired::Active())
                PLAYER::SET_HEALTH(static_cast<int>(g.maxhp));
        }

        if (g.cur >= g.n) {
            if (g.loopsLeft > 0) {
                g.loopsLeft--;
                g.cur = 0; g.ph = 0; g.cmdMs = 0;
                TO1_LOG("bot: LOOP %d/%d tms %llu", g.loopsTotal - g.loopsLeft + 1, g.loopsTotal + 1, static_cast<unsigned long long>(PT_MS()));
            } else if (!g.doneLogged) {
                g.doneLogged = 1;
                TO1_LOG("bot: DONE tms %llu", static_cast<unsigned long long>(PT_MS()));
            }
            return;
        }
        if (!g.cmdMs) {
            g.cmdMs = now ? now : 1;
            g.ph = 0;
            TO1_LOG("bot: #%d %s BEGIN tms %llu", g.cur + 1, g.ln[g.cur].t, static_cast<unsigned long long>(PT_MS()));
        }
        char line[kMaxLine], cmd[24] = "", why[240] = "";
        std::snprintf(line, sizeof line, "%s", g.ln[g.cur].t);
        char* sp = std::strchr(line, ' ');
        if (sp) { *sp = 0; sp++; } else sp = line + std::strlen(line);
        std::snprintf(cmd, sizeof cmd, "%s", line);
        const int r = Step(cmd, sp, why, sizeof why);
        if (r == 0) return;
        TO1_LOG("bot: #%d %s %s%s%s tms %llu", g.cur + 1, g.ln[g.cur].t, r > 0 ? "OK" : "FAIL", why[0] ? " " : "", why, static_cast<unsigned long long>(PT_MS()));
        Next();
    }

    void Reset()
    {
        StickOff();
        g = detail::State{};
    }

} // namespace gameplay::bot
