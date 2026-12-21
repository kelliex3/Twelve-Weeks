#include "rpcstate.hpp"
#include "net/online/daemon/requeue.hpp"

#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/ui/widget.hpp"
#include "net/match/modes/interrogation/interrogation.hpp"
#include "net/match/flow/match.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/daemon/clan-state.hpp"
#include "net/online/session/net-session.hpp"
#include "net/ui/modepick/modepick.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>
#include <ctime>

namespace net::rpcstate {

    namespace {

        constexpr const char* kFile = "t2r-rpc-state.txt";
        constexpr uint64_t kHeartbeatMs = 10000;
        constexpr size_t kCap = 640;

        struct State {
            bool init = false, off = false, dirty = false;

            char buf[kCap]{}, last[kCap]{}, stPrev[8]{};
            char lastMap[40]{}, lastMapn[64]{}, lastMode[8]{};

            int lastWin = -1, lastDn = 0, lastX = 0;
            int64_t t0 = 0;
            uint64_t wroteAt = 0, next = 0;
        };

        State g;

        // ---- key=value (empty values skipped, no line breaks, clipped) ------

        void Kv(char* b, size_t cap, const char* k, const char* v)
        {
            if (!v || !v[0]) return;
            size_t n = std::strlen(b), kl = std::strlen(k);
            if (n + kl + 3 >= cap) return;
            std::memcpy(b + n, k, kl);
            n += kl;
            b[n++] = '=';
            for (int i = 0; v[i] && i < 60 && n + 2 < cap; ++i)
                b[n++] = (v[i] == '\r' || v[i] == '\n') ? ' ' : v[i];
            b[n++] = '\n';
            b[n] = 0;
        }

        void Ki(char* b, size_t cap, const char* k, int v)
        {
            char t[16];
            std::snprintf(t, sizeof t, "%d", v);
            Kv(b, cap, k, t);
        }

        const char* PageName() { return ""; }   // native `page_name` seam

        // ---- compose one `st=...` state ------------------------------------

        void Compose()
        {
            char b[kCap];
            b[0] = 0;

            const auto& mt = net::match::Get();
            const bool inMatch = mt.InLiveMatch();
            const bool rec = inMatch || mt.lobbyPhase >= 0;            // match record valid
            const int ss = inMatch ? 6 : 0;                            // ext substate 6 = live
            const char* pg = PageName();
            const int flow = 0;                                       // `g_mf_*` native seam

            const char* st;
            if (inMatch)                   st = mt.MatchExpired() ? "post" : mt.local.elimSpec ? "spec" : "match";
            else if (mt.lobbyPhase >= 0 && mt.lobbyPhase < 2) st = "load";
            else if (flow == 1)             st = "vote";
            else if (flow == 2)             st = "gearup";
            else if (flow == 3)             st = "load";
            else if (pg && !std::strcmp(pg, "clan-postmatch") && g.lastMapn[0]) st = "post";
            else if (rec && mt.lobbyPhase == 2) st = "lobby";
            else if (net::requeue::TicketHeld() || (pg && !std::strcmp(pg, "matchmaking-menu"))) st = "search";
            else                            st = "menu";

            // match start / end edges; stable elapsed timer
            if (inMatch) {
                const int64_t now = (int64_t)std::time(nullptr);
                const NetTimerSync clk = mt.MatchSnapshot();
                const float dur = clk.duration;
                const float rem = clk.remaining;
                int64_t el = -1;
                if (clk.running && dur > 0 && dur < 36000 && rem >= 0 && rem <= dur + 1) el = (int64_t)(dur - rem);
                const int64_t t0 = el >= 0 ? now - el : (g.t0 ? g.t0 : now);
                if (!g.t0 || std::llabs(t0 - g.t0) > 5) g.t0 = t0;
            } else if (std::strcmp(st, "post")) {
                g.t0 = 0;
            }

            Kv(b, sizeof b, "v", "1");
            Kv(b, sizeof b, "st", st);

            // map / mapn
            if (inMatch || !std::strcmp(st, "lobby") || !std::strcmp(st, "gearup") || !std::strcmp(st, "load")) {
                int mi = -1;
                if (rec) mi = mt.MapIndex();                               // `mf_map_name`/`mf_map_img` seam; no generated table
                (void)mi;
            } else if (!std::strcmp(st, "post")) {
                Kv(b, sizeof b, "map", g.lastMap);
                Kv(b, sizeof b, "mapn", g.lastMapn);
            }

            // mode / lives / interrogation
            if (inMatch) {
                const char* mode = net::interrogation::Active() ? "int" : "sr";
                Kv(b, sizeof b, "mode", mode);
                Kv(b, sizeof b, "moden", !std::strcmp(mode, "int") ? "Interrogation" : "Supply Raid");
                std::snprintf(g.lastMode, sizeof g.lastMode, "%s", mode);

                if (!std::strcmp(mode, "sr")) {
                    const int a = net::match::Get().BlueLives();
                    const int e = net::match::Get().RedLives();
                    if (a >= 0 && a < 1000 && e >= 0 && e < 1000) { Ki(b, sizeof b, "lv", a); Ki(b, sizeof b, "elv", e); }
                } else {
                    net::interrogation::Snapshot sn;
                    if (net::interrogation::ReadSnapshot(sn) && sn.ok) {
                        const int t = sn.team & 1;
                        const int need = sn.need > 0 ? sn.need : 5;
                        Ki(b, sizeof b, "in", sn.p[t]);
                        Ki(b, sizeof b, "ein", sn.p[t ^ 1]);
                        Ki(b, sizeof b, "inn", need);
                        if (!sn.ended && sn.p[t] >= need) Kv(b, sizeof b, "box", "1");
                        else if (!sn.ended && sn.p[t ^ 1] >= need) Kv(b, sizeof b, "ebox", "1");
                    }
                }

                // `SB_STATS`/`g_sb_exec` native scoreboard seam; dn/x defaults.
                const int me = net::session::MySlot();
                if (me >= 0 && me < kMaxNetPlayers) { Ki(b, sizeof b, "dn", 0); Ki(b, sizeof b, "x", 0); }
                if (g.t0) { char t[24]; std::snprintf(t, sizeof t, "%lld", (long long)g.t0); Kv(b, sizeof b, "t0", t); }
            } else if (!std::strcmp(st, "post")) {
                if (g.lastMode[0]) {
                    Kv(b, sizeof b, "mode", g.lastMode);
                    Kv(b, sizeof b, "moden", !std::strcmp(g.lastMode, "int") ? "Interrogation" : "Supply Raid");
                }
                Ki(b, sizeof b, "dn", g.lastDn);
                Ki(b, sizeof b, "x", g.lastX);
            }

            if (!std::strcmp(st, "post") && g.lastWin >= 0) Ki(b, sizeof b, "win", g.lastWin);

            // players (roster / party) `np`/`npmax`; native `fr_in_party` seam.
            // clan faction / week / day / survivors
            if (net::clan::HaveState()) {
                const net::clan::State& c = net::clan::Get();
                if (c.ok && (c.fac == 1 || c.fac == 2)) {
                    Kv(b, sizeof b, "clan", c.fac == 1 ? "WLF" : "Seraphites");
                    if (c.st == 1) {
                        const int d = c.day < 84 ? (c.day < 0 ? 0 : c.day) : 83;
                        Ki(b, sizeof b, "wk", d / 7 + 1);
                        Ki(b, sizeof b, "day", d % 7 + 1);
                        const int sv = c.h + c.hu + c.s;
                        if (sv > 0 && sv < 10000) Ki(b, sizeof b, "sv", sv);
                    }
                }
            }

            if (std::strcmp(b, g.buf)) { std::snprintf(g.buf, sizeof g.buf, "%s", b); g.dirty = true; }
            std::snprintf(g.stPrev, sizeof g.stPrev, "%s", st);
        }

        // ---- atomic temp + rename, dirty / heartbeat -----------------------

        void WriteIfDue(uint64_t now, bool force)
        {
            if (!g.buf[0]) return;
            if (!force && !g.dirty && !std::strcmp(g.buf, g.last) && now - g.wroteAt < kHeartbeatMs) return;

            char tmp[260], path[260];
            std::snprintf(tmp, sizeof tmp, "%s.tmp", kFile);
            std::snprintf(path, sizeof path, "%s", kFile);

            FILE* f = engine::exe_side::Open(tmp, "wb");   // exe-side file next to exe
            if (!f) return;
            const size_t n = std::strlen(g.buf);
            bool ok = std::fwrite(g.buf, 1, n, f) == n;
            ok = !std::fclose(f) && ok;
            if (!ok) return;
            if (!::MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING)) return;

            std::snprintf(g.last, sizeof g.last, "%s", g.buf);
            g.wroteAt = now;
            g.dirty = false;
        }

    } // namespace

    bool Off() { return engine::flag::Present("t2r-no-rpc.txt"); }

    void Reset() { g = State{}; }

    void Tick(uint64_t now)
    {
        if (Off()) { if (!g.off) { g.off = true; ::DeleteFileA(kFile); } return; }
        g.off = false;
        if (!g.init) { g.init = true; g.lastWin = -1; }
        if (now < g.next) return;
        g.next = now + 1000;          // compose once a second
        Compose();
        WriteIfDue(now, true);
    }

} // namespace net::rpcstate
