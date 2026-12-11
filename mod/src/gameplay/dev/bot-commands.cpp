// bot-commands.cpp: DEV test bot - the t2r-bot.txt command dispatch (one
// Step() call per program line). The command groups live beside this file:
//   bot-commands-scenario.cpp  setup (wait / god / hp / weapon / teleport) and stance / anim / menu
//   bot-commands-move.cpp      face / approach / retreat / box / towall / pullpos
//   bot-commands-combat.cpp    melee / dodge / counter / escape / qte / aimat / duel-human / pullout
//   bot-commands-dump.cpp      posedump / bpstance / cmdcount
//   bot-commands-internal.hpp  the shared per-call context and group entry points
#include "gameplay/dev/bot-internal.hpp"
#include "gameplay/dev/bot-commands-internal.hpp"

#include <cstdio>

#include "engine/script/script.hpp"
#include "sid/sid.hpp"

namespace gameplay::bot {

    namespace cmd {

        // our melee attack state (ext g_ms_atk)
        bool OurSwing()
        {
            return DC::Call<"character-in-melee-attack?">(SID("player")) != 0;
        }

    } // namespace cmd

    // ---- one command step: 0 running, 1 OK, -1 FAIL ----
    int Step(const char* cmdName, const char* args, char* why, size_t wn)
    {
        const uint64_t now = Now();
        const uint64_t el = now - g.cmdMs;
        float me[8];
        const bool haveMe = MyLoc(me);
        float o[8];

        const cmd::Ctx c{ cmdName, args, why, wn, now, el, me, haveMe, o };

        // setup commands run even outside a live match (they gate themselves)
        if (const int r = cmd::Setup(c); r != cmd::kUnhandled) return r;

        if (!BotReady()) {
            if (el > 20000) {
                std::snprintf(why, wn, "not in a live match / downed for 20 s");
                return -1;
            }
            return 0;
        }

        if (const int r = cmd::Move(c); r != cmd::kUnhandled) return r;
        if (const int r = cmd::Combat(c); r != cmd::kUnhandled) return r;
        if (const int r = cmd::Scenario(c); r != cmd::kUnhandled) return r;
        if (const int r = cmd::Dump(c); r != cmd::kUnhandled) return r;

        std::snprintf(why, wn, "unknown command");
        return -1;
    }

} // namespace gameplay::bot
