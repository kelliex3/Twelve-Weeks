// throwtest-file.cpp - the t2r-throwtest.txt job-file parser (port of the
// Load() half of tools/ext/throwtest.c).
//
// One line per job: <nail|molotov|stun|smoke|placed> <dist> [open|cover|any]
// [downed] [from=m] [wait=s] [to=slot]; "slot N" sets the default target.

#include "throwtest-internal.hpp"

#include "log.hpp"
#include "engine/core/config/exe_side.hpp"

#include <windows.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace gameplay::throwtest {

    int Load()
    {
        FILE* f = engine::exe_side::Open("t2r-throwtest.txt", "r");
        if (!f)
            return g.n;
        char buf[4096];
        const size_t r = std::fread(buf, 1, sizeof buf - 1, f);
        buf[r] = 0;
        std::fclose(f);
        char path[MAX_PATH];
        if (engine::exe_side::FullPath("t2r-throwtest.txt", path, MAX_PATH))
            std::remove(path);
        engine::exe_side::Forget("t2r-throwtest.txt");
        std::memset(g.job, 0, sizeof g.job);
        g.n = g.cur = g.st = 0;
        g.nextMs = 0;
        g.slotDefault = -1;
        for (char* ln = std::strtok(buf, "\r\n"); ln && g.n < kMaxJob; ln = std::strtok(nullptr, "\r\n")) {
            while (*ln == ' ' || *ln == '\t') ++ln;
            if (!*ln || *ln == '#') continue;
            char tk[8][24] = {};
            const int nt = std::sscanf(ln, "%23s %23s %23s %23s %23s %23s %23s %23s",
                tk[0], tk[1], tk[2], tk[3], tk[4], tk[5], tk[6], tk[7]);
            if (nt >= 2 && !std::strcmp(tk[0], "slot")) { g.slotDefault = std::atoi(tk[1]); continue; }
            Job j;
            j.kind = !std::strcmp(tk[0], "nail") || !std::strcmp(tk[0], "pipe") ? kNail
                   : !std::strcmp(tk[0], "molotov") ? kMolo
                   : !std::strcmp(tk[0], "stun") ? kStun
                   : !std::strcmp(tk[0], "smoke") ? kSmoke
                   : !std::strcmp(tk[0], "placed") ? kPlaced : 0;
            j.dist = nt >= 2 ? static_cast<float>(std::atof(tk[1])) : 0.0f;
            if (!j.kind || !(j.dist >= 0.5f && j.dist <= 40.0f)) {
                TO1_LOG("throwtest: line \"%s\" ignored (<nail|molotov|stun|smoke|placed> <dist 0.5-40> [open|cover|any] ...)", ln);
                continue;
            }
            j.mode = 0;
            j.slot = -1;
            j.from = 6.0f;
            j.waitS = j.kind == kMolo ? 14 : j.kind == kPlaced ? 8 : 9;
            for (int i = 2; i < nt; ++i) {
                if (!std::strcmp(tk[i], "open")) j.mode = 0;
                else if (!std::strcmp(tk[i], "cover") || !std::strcmp(tk[i], "behind-cover")) j.mode = 1;
                else if (!std::strcmp(tk[i], "any")) j.mode = 2;
                else if (!std::strcmp(tk[i], "downed")) j.downedOk = 1;
                else if (!std::strncmp(tk[i], "from=", 5)) j.from = static_cast<float>(std::atof(tk[i] + 5));
                else if (!std::strncmp(tk[i], "wait=", 5)) j.waitS = std::atoi(tk[i] + 5);
                else if (!std::strncmp(tk[i], "to=", 3)) j.slot = std::atoi(tk[i] + 3);
            }
            if (!(j.from >= 1.0f && j.from <= 30.0f)) j.from = 6.0f;
            if (j.waitS < 2 || j.waitS > 120) j.waitS = 9;
            std::snprintf(j.text, sizeof j.text, "%s", ln);
            g.job[g.n++] = j;
        }
        TO1_LOG("throwtest: loaded %d job(s) from t2r-throwtest.txt (we never move a player; waits for a live, still target)", g.n);
        return g.n;
    }

} // namespace gameplay::throwtest
