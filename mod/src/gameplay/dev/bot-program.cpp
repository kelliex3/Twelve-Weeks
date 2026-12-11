// bot-program.cpp: DEV test bot - t2r-bot.txt polling / parsing and the
// in-memory program buffer (including the named scenarios).
#include "gameplay/dev/bot-internal.hpp"

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <io.h>

#include "log.hpp"
#include "engine/core/config/exe_side.hpp"

namespace gameplay::bot {

    namespace {

        // ---- named scenarios ----
        void Add(const char* fmt, ...)
        {
            if (g.n >= kMaxLine) return;
            va_list ap;
            va_start(ap, fmt);
            std::vsnprintf(g.ln[g.n++].t, kMaxLine, fmt, ap);
            va_end(ap);
        }

        void Script(const char* name, const char* role, const float* tp, int hasTp)
        {
            const int att = std::strcmp(role, "defender") != 0;
            if (!att && hasTp) Add("teleport %.3f %.3f %.3f %.1f", tp[0], tp[1], tp[2], tp[3]);
            Add("god 1");
            if (std::strcmp(name, "swing_vs_idle") == 0) {
                if (att) {
                    Add("face nearest");
                    Add("approach 1.4");
                    Add("melee 2 900");
                    Add("wait 3000");
                } else {
                    Add("face nearest 1000");
                    Add("wait 7000");
                }
            } else if (std::strcmp(name, "swing_vs_dodger") == 0 || std::strcmp(name, "wall_dodge") == 0) {
                if (att) {
                    Add("face nearest");
                    Add("approach 1.4");
                    Add("wait 1000");
                    Add("melee 1");
                    Add("wait 3500");
                } else {
                    Add("face nearest");
                    Add("dodge any 150");
                    Add("wait 2500");
                }
            } else if (std::strcmp(name, "dodge_counter") == 0) {
                if (att) {
                    Add("face nearest");
                    Add("approach 1.4");
                    Add("wait 1000");
                    Add("melee 1");
                    Add("wait 6000");
                } else {
                    Add("face nearest");
                    Add("dodge any 340");
                    Add("counter");
                    Add("wait 4000");
                }
            } else if (std::strcmp(name, "counter_escape") == 0) {
                if (att) {
                    Add("face nearest");
                    Add("approach 1.4");
                    Add("wait 1000");
                    Add("melee 1");
                    Add("escape");
                    Add("wait 4000");
                } else {
                    Add("face nearest");
                    Add("dodge any 340");
                    Add("counter");
                    Add("wait 5000");
                }
            } else if (std::strcmp(name, "counter_lowhp") == 0) {
                if (att) {
                    Add("god 0");
                    Add("hp 15");
                    Add("face nearest");
                    Add("approach 1.4");
                    Add("wait 1000");
                    Add("melee 1");
                    Add("wait 6000");
                } else {
                    Add("face nearest");
                    Add("dodge any 340");
                    Add("counter");
                    Add("wait 4000");
                }
            } else if (std::strcmp(name, "trade_dodge") == 0) {
                if (att) {
                    Add("face nearest");
                    Add("approach 1.4");
                    Add("waitswing");
                    Add("wait 250");
                    Add("melee 1 50");
                    Add("wait 3500");
                } else {
                    Add("face nearest");
                    Add("wait 3000");
                    Add("melee 1 50");
                    Add("dodge any 150");
                    Add("wait 2500");
                }
            } else if (std::strcmp(name, "prone_pull") == 0) {
                if (att) {
                    for (int k = 0; k < 3; k++) {
                        Add("pullpos %s 1.0", k == 0 ? "feet" : k == 1 ? "left" : "right");
                        Add("wait 500");
                        Add("melee 1");
                        Add("wait 10000");
                    }
                } else {
                    Add("god 0");
                    Add("proneidle 40000");
                }
            } else {
                TO1_LOG("bot: script '%s' unknown (swing_vs_idle swing_vs_dodger trade_dodge dodge_counter counter_escape counter_lowhp wall_dodge prone_pull)", name);
            }
            Add("mark %s_%s", name, att ? "attacker" : "defender");
        }

    } // namespace

    // ---- program load ----
    void Load()
    {
        FILE* f = engine::exe_side::Open("t2r-bot.txt", "r");
        if (!f) {
            if (g.n || g.started) {
                TO1_LOG("bot: t2r-bot.txt gone - bot idle");
                g.n = 0;
                g.started = 0;
                g.god = 0;
                StickOff();
            }
            g.mtimeLo = g.mtimeHi = 0;
            return;
        }
        HANDLE h = (HANDLE)_get_osfhandle(_fileno(f));
        FILETIME ft = {};
        if (h != INVALID_HANDLE_VALUE) GetFileTime(h, nullptr, nullptr, &ft);
        if (ft.dwLowDateTime == g.mtimeLo && ft.dwHighDateTime == g.mtimeHi && g.started) {
            std::fclose(f);
            return;
        }
        g.mtimeLo = ft.dwLowDateTime;
        g.mtimeHi = ft.dwHighDateTime;
        g.n = 0;
        g.cur = 0;
        g.ph = 0;
        g.loopsLeft = g.loopsTotal = 0;
        g.tslot = -1;
        g.doneLogged = 0;
        g.god = 0;
        char b[kMaxLine + 8];
        while (std::fgets(b, sizeof b, f) && g.n < kMaxLine) {
            char* p = b;
            while (*p == ' ' || *p == '\t') p++;
            size_t L = std::strlen(p);
            while (L && (p[L - 1] == '\r' || p[L - 1] == '\n' || p[L - 1] == ' ' || p[L - 1] == '\t')) p[--L] = 0;
            if (!*p || *p == '#') continue;
            if (std::strncmp(p, "script ", 7) == 0) {
                char nm[40] = "", role[16] = "attacker";
                float tp[4] = {};
                const int k = std::sscanf(p + 7, "%39s %15s %f %f %f %f", nm, role, &tp[0], &tp[1], &tp[2], &tp[3]);
                if (k >= 1) Script(nm, role, tp, k >= 6);
                continue;
            }
            std::snprintf(g.ln[g.n++].t, kMaxLine, "%s", p);
        }
        std::fclose(f);
        if (g.n && std::strncmp(g.ln[g.n - 1].t, "loop ", 5) == 0) {
            g.loopsTotal = g.loopsLeft = std::atoi(g.ln[g.n - 1].t + 5);
            g.n--;
        }
        g.started = 1;
        TO1_LOG("bot: program loaded (%d lines%s, self slot %d) tms %llu", g.n,
            g.loopsTotal ? ", looped" : "", BotSelf(), static_cast<unsigned long long>(PT_MS()));
        for (int i = 0; i < g.n; i++) TO1_LOG("bot:   %02d %s", i + 1, g.ln[i].t);
    }

    void Next()
    {
        g.cur++;
        g.ph = 0;
        g.cmdMs = 0;
        StickOff();
    }

} // namespace gameplay::bot
