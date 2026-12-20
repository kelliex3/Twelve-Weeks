#pragma once

// Pure core of tools/ext/clan13.h and the data-side helpers of clan13.c: the
// parse of the daemon's op 0xB7 text (tools/clan_ingame.py), the journal's
// story-thread grouping, the box clippers, the tab ask order / section-5
// verification, the NEW-marker sidecar fold, awards and the 2D row windows.
// No engine / Windows calls -- mod/tests/clan_core_test.cpp builds it
// standalone. The runtime asker lives in clan-page-data.*; every NR widget
// write in clan13.c stays ext-owned (the mod has no to1/clan13 page).

#include "net/social/clan/clanend-core.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace net::clan::page {

    constexpr int C13_NP = 40;
    constexpr int C13_NJ = 24;
    constexpr int C13_NL = 72;
    constexpr int C13_NS = 5;
    constexpr int C13_NM = 8;
    constexpr int C13_NT = 32;
    constexpr int C13_NU = 4;
    constexpr int C13_NX = 12;
    constexpr int C13_ND = 86;
    constexpr int C13_NG = 48;
    constexpr int C13_NR = 7;          // section 7 = clanend's roll call (op 0xB6)

    // Layout / ask constants of clan13.c (the JT_* values are parity-checked
    // against tools/features/clan13_widgets.py by test_clan13_consts.py).
    constexpr int C13_ST = 4;          // status cards / roster grid columns
    constexpr int C13_OVST = 2;        // overview status cards (one row)
    constexpr int C13_SV_N = 20;       // survivors page size
    constexpr int C13_JD_ROWS = 7;     // journal day rows of a shown week (NJD)
    constexpr float C13_JD_Y0 = 540.0f;
    constexpr float C13_JD_DY = 176.0f;
    constexpr float C13_JD_H = 166.0f;
    constexpr int C13_JP = 5;          // journal reading-pane paragraph slots (NJP)
    constexpr float C13_JT_X = 2400.0f;
    constexpr float C13_JT_W = 1300.0f;
    constexpr float C13_JT_Y0 = 900.0f;
    constexpr float C13_JT_Y1 = 1880.0f;
    constexpr float C13_JT_PT = 33.0f;
    constexpr float C13_JT_LINE = 57.0f;
    constexpr float C13_JT_CAP_H = 44.0f;
    constexpr float C13_JT_GAP = 30.0f;
    constexpr int C13_RDS_ROWS = 4;    // raids rows
    constexpr int C13_NTAB = 5;
    constexpr int C13_GR = 14;         // rows per 2D tab grid
    constexpr int C13_MS_ROWS = 8;     // missions tab rows
    constexpr int C13_NAW = 6;         // match-stat award buckets
    constexpr std::uint64_t C13_REFRESH_MS = 30000;

    // Retry constants of cl13_net_tick. The ordinary 1..4/6 sections back off
    // 2500 ms before their first reply and 5000 ms after it; a match-stats
    // (section 5) ask waits 3000 ms, and a post-match empty reply is re-asked
    // every 2500 ms for at most 25 s / 4 asks without a reply.
    constexpr std::uint64_t kFirstAskMs = 2500;
    constexpr std::uint64_t kHaveAskMs = 5000;
    constexpr std::uint64_t kStatsWaitMs = 3000;
    constexpr std::uint64_t kStatsPostRetryMs = 2500;
    constexpr std::uint64_t kStatsPostWindowMs = 25000;
    constexpr int kStatsMaxTries = 4;
    constexpr std::uint64_t kSbWatchdogMs = 600000;   // ext g_pm.sb_at watchdog

    // ce_ui's roll-call retry: while the art has not reached 2.6 s, at most
    // four asks, 600 ms apart. The request reuses ex[6..7] (the seen day slot).
    constexpr std::uint64_t kRollCallWindowMs = 2600;
    constexpr std::uint64_t kRollCallRetryMs  = 600;
    constexpr int kRollCallMaxAsks = 4;

    enum Tab { T_OV = 0, T_SV = 1, T_RD = 2, T_JR = 3, T_MS = 4 };

    // cl13_net_tick's ORD[C13_NTAB][4]: the focused tab's sections first.
    // Section 5 is NOT here: it is asked only when the stats list is opened.
    constexpr int kAskOrder[C13_NTAB][4] = {
        {4, 3, 1, 2}, {1, 4, 3, 2}, {3, 1, 4, 2}, {6, 2, 1, 3}, {4, 1, 3, 2}
    };
    // The mod's legacy cycle when no tab has been set (all six sections).
    constexpr int kLegacyOrder[6] = { 1, 2, 3, 4, 6, 5 };
    constexpr int kViewRows[C13_NTAB] = { 1, 3, 2, 3, 8 };
    constexpr int kViewCols[C13_NTAB] = { 4, 7, 3, 7, 1 };

    struct Person {
        char name[28], role[28], st, stw[20], expr[14], pid[24], bond[28],
             bondty[20], tag[160], lately[176], icon[14];
    };
    struct Story {
        long id{};
        char cap[64], title[96], body[1720], tone[8], arc[16];
        int step{}, day{}, week{};
        char pid[24], who[28];
        int fresh{}, more{};
    };
    struct Timeline {
        long card{};
        int day{}, fresh{};
        char text[104];
    };
    struct Supply {
        char label[20];
        int stock{}, days{}, need{};
    };
    struct Raid {
        int day{};
        char map[32];
        int win{}, sup{}, need{}, fresh{};
        int got[5]{}, needc[5]{};
    };
    struct Thing {
        int day{}, fresh{};
        char qty[12], name[64], icon[20];
    };
    struct Member {
        char name[28], role[28], state[12], stw[24], pid[24], line[160];
    };
    struct DayEntry {
        int day{}, dow{}, week{};
        long id{};
        char title[80], tone[8], map[36];
        int win{}, sup{}, need{}, h{}, u{}, s{}, dn{}, fresh{};
    };
    struct Paragraph {
        int day{};
        char cap[48], text[760];
    };
    struct Player {
        char name[28];
        int team{}, me{}, kills{}, downs{}, deaths{}, revives{}, execs{},
            heads{}, parts{}, left{}, head{}, rk{}, wk{};
    };

    // The end page's section-7 reply uses the same wire grammar as clanend's
    // worker snapshot; both consumers read this one pure type.
    using RollCall = net::clan::end::core::Roll;

    struct Data {
        int have[8]{};          // sections 1..7 that arrived
        int nd{}, ng{}, jweek{}, jtop{};
        DayEntry d[C13_ND];
        Paragraph g[C13_NG];
        int xday{}, xwin{}, xn{};
        char xmap[32]{};
        Player x[C13_NX];
        RollCall roll{};        // section 7 (op 0xB6) for clanend's roll call
        int ok{}, week{}, dow{}, morale{}, alive{}, worst{}, done{}, won{},
            lost{}, maxsz{};
        char fk{}, label[28]{};
        int np{}, nj{}, nl{}, ns{}, nm{}, nt{}, nu{};
        Person p[C13_NP];
        Story j[C13_NJ];
        Timeline l[C13_NL];
        Supply s[C13_NS];
        Raid m[C13_NM];
        Thing t[C13_NT];
        Member u[C13_NU];
    };

    // cl13_seen_t: the "jid day" line of t2r-clan13-seen.txt (NEW markers).
    struct Seen {
        long jid = 0;
        int  day = 0;
    };

    // cl13_aw_t: one headline award per player in MATCH STATS.
    struct Award {
        int stat = -1;
        int lead = 0;
    };

    // c13grid_t from clan13.c: a tab's rows of item indexes into Data.
    struct Grid {
        int nrow = 0;
        int ncol[C13_GR]{};
        int item[C13_GR][C13_NP]{};
        int key[C13_GR]{};              // week of a raids / journal row
    };

    // The focus / window state of cl13_gwin (kept pure; no widget handles).
    struct GridView {
        int fr[C13_NTAB]{};
        int fc[C13_NTAB]{};
        int roff[C13_NTAB]{};
        int coff[C13_NTAB][C13_GR]{};
        int want[C13_NTAB]{};
    };

    // The section-5 request state of cl13_net_tick (xs_* in C13).
    struct StatsProgress {
        bool got = true;
        bool wait = false;
        int  tries = 0;
        std::uint64_t next = 0;
    };

    enum class StatsAction { None, Ask, GiveUp };

    inline void Cp(char* d, size_t n, const char* s)
    {
        if (!n || !s) return;
        size_t l = std::strlen(s);
        if (l >= n) l = n - 1;
        std::memcpy(d, s, l);
        d[l] = 0;
    }

    // split a line in place at TABs: f[i] = fields (empty ones included)
    inline int Fields(char* line, char** f, int max)
    {
        int n = 0;
        char* p = line;
        while (n < max) {
            f[n++] = p;
            char* t = std::strchr(p, '\t');
            if (!t) break;
            *t = 0;
            p = t + 1;
        }
        return n;
    }

    inline void Nums(const char* s, int* o, int n)
    {
        for (int i = 0; i < n; ++i) {
            char* e = nullptr;
            o[i] = static_cast<int>(std::strtol(s, &e, 10));
            s = *e ? e + 1 : e;
        }
    }

    // Parse one reply (section sec) into d; `text` is modified. -1 = invalid.
    inline int Parse(Data& d, int sec, char* text)
    {
        if (sec < 1 || sec > 6 || !text)
            return -1;
        char* f[24];
        int rows = 0;
        if (!text[0]) {
            d.have[sec] = 1;
            if (sec == 5) { d.xday = 0; d.xn = 0; }
            else if (sec == 6) { d.nd = d.ng = 0; d.jweek = d.jtop = 0; }
            else d.ok = 0;
            return 0;
        }
        if (sec == 1) d.np = 0;
        else if (sec == 2) d.nj = d.nl = 0;
        else if (sec == 4) d.nu = 0;
        else if (sec == 5) d.xn = d.xday = 0;
        else if (sec == 6) { d.nd = d.ng = 0; d.jweek = d.jtop = 0; }
        else d.ns = d.nm = d.nt = 0;

        int got_h = 0;
        for (char* ln = text; ln && *ln;) {
            char* nl = std::strchr(ln, '\n');
            if (nl) *nl = 0;
            const int nf = Fields(ln, f, 24);
            const char k = f[0][0];
            if (k == 'X' && nf >= 5 && sec == 5) {
                d.xday = std::atoi(f[1]);
                Cp(d.xmap, sizeof d.xmap, f[2]);
                d.xwin = f[3][0] == '1' ? 1 : f[3][0] == '0' ? 0 : -1;
                ++rows;
            } else if (k == 'Q' && nf >= 12 && sec == 5 && d.xn < C13_NX) {
                Player& x = d.x[d.xn++];
                x = Player{};
                Cp(x.name, sizeof x.name, f[1]);
                x.team = std::atoi(f[2]);
                x.me = std::atoi(f[3]) != 0;
                x.kills = std::atoi(f[4]);
                x.downs = std::atoi(f[5]);
                x.deaths = std::atoi(f[6]);
                x.revives = std::atoi(f[7]);
                x.execs = std::atoi(f[8]);
                x.heads = std::atoi(f[9]);
                x.parts = std::atoi(f[10]);
                x.left = std::atoi(f[11]) != 0;
                x.head = nf >= 13 ? std::atoi(f[12]) : 0;
                x.rk  = nf >= 15 ? std::atoi(f[13]) : -1;
                x.wk  = nf >= 15 ? std::atoi(f[14]) : 0;
                ++rows;
            } else if (k == 'K' && nf >= 3 && sec == 6) {
                d.jweek = std::atoi(f[1]);
                d.jtop = std::atoi(f[2]);
                ++rows;
            } else if (k == 'D' && nf >= 16 && sec == 6 && d.nd < C13_ND) {
                DayEntry& e = d.d[d.nd++];
                e = DayEntry{};
                e.day = std::atoi(f[1]);
                e.dow = std::atoi(f[2]);
                e.week = std::atoi(f[3]);
                e.id = std::atol(f[4]);
                Cp(e.title, sizeof e.title, f[5]);
                Cp(e.tone, sizeof e.tone, f[6]);
                Cp(e.map, sizeof e.map, f[7]);
                e.win = f[8][0] == '1' ? 1 : f[8][0] == '0' ? 0 : -1;
                e.sup = std::atoi(f[9]);
                e.need = std::atoi(f[10]);
                e.h = std::atoi(f[11]);
                e.u = std::atoi(f[12]);
                e.s = std::atoi(f[13]);
                e.dn = std::atoi(f[14]);
                e.fresh = std::atoi(f[15]) != 0;
                ++rows;
            } else if (k == 'G' && nf >= 4 && sec == 6 && d.ng < C13_NG) {
                Paragraph& g = d.g[d.ng++];
                g = Paragraph{};
                g.day = std::atoi(f[1]);
                Cp(g.cap, sizeof g.cap, f[2]);
                Cp(g.text, sizeof g.text, f[3]);
                ++rows;
            } else if (k == 'H' && nf >= 8) {
                d.done = nf >= 12 ? std::atoi(f[8]) : 0;
                d.won = nf >= 12 ? std::atoi(f[9]) : 0;
                d.lost = nf >= 12 ? std::atoi(f[10]) : 0;
                d.maxsz = nf >= 12 ? std::atoi(f[11]) : 0;
                d.ok = 1;
                d.week = std::atoi(f[1]);
                d.dow = std::atoi(f[2]);
                d.fk = f[3][0];
                d.morale = std::atoi(f[4]);
                Cp(d.label, sizeof d.label, f[5]);
                d.alive = std::atoi(f[6]);
                d.worst = std::atoi(f[7]);
                got_h = 1;
            } else if (k == 'P' && nf >= 12 && sec == 1 && d.np < C13_NP) {
                Person& p = d.p[d.np++];
                p = Person{};
                Cp(p.name, sizeof p.name, f[1]);
                Cp(p.role, sizeof p.role, f[2]);
                p.st = f[3][0];
                Cp(p.stw, sizeof p.stw, f[4]);
                Cp(p.expr, sizeof p.expr, f[5]);
                Cp(p.pid, sizeof p.pid, f[6]);
                Cp(p.bond, sizeof p.bond, f[7]);
                Cp(p.bondty, sizeof p.bondty, f[8]);
                Cp(p.tag, sizeof p.tag, f[9]);
                Cp(p.lately, sizeof p.lately, f[10]);
                Cp(p.icon, sizeof p.icon, f[11]);
                ++rows;
            } else if (k == 'J' && nf >= 13 && sec == 2 && d.nj < C13_NJ) {
                Story& j = d.j[d.nj++];
                j = Story{};
                j.id = std::atol(f[1]);
                Cp(j.cap, sizeof j.cap, f[2]);
                Cp(j.title, sizeof j.title, f[3]);
                Cp(j.body, sizeof j.body, f[4]);
                Cp(j.tone, sizeof j.tone, f[5]);
                Cp(j.arc, sizeof j.arc, f[6]);
                j.step = std::atoi(f[7]);
                j.day = std::atoi(f[8]);
                j.week = std::atoi(f[9]);
                Cp(j.pid, sizeof j.pid, f[10]);
                Cp(j.who, sizeof j.who, f[11]);
                j.fresh = std::atoi(f[12]) != 0;
                j.more = nf >= 14 ? std::atoi(f[13]) : 0;
                ++rows;
            } else if (k == 'L' && nf >= 5 && sec == 2 && d.nl < C13_NL) {
                Timeline& l = d.l[d.nl++];
                l = Timeline{};
                l.card = std::atol(f[1]);
                l.day = std::atoi(f[2]);
                Cp(l.text, sizeof l.text, f[3]);
                l.fresh = std::atoi(f[4]) != 0;
                ++rows;
            } else if (k == 'S' && nf >= 5 && sec == 3 && d.ns < C13_NS) {
                Supply& s = d.s[d.ns++];
                Cp(s.label, sizeof s.label, f[1]);
                s.stock = std::atoi(f[2]);
                s.days = std::atoi(f[3]);
                s.need = std::atoi(f[4]);
                ++rows;
            } else if (k == 'U' && nf >= 7 && sec == 4 && d.nu < C13_NU) {
                Member& u = d.u[d.nu++];
                u = Member{};
                Cp(u.name, sizeof u.name, f[1]);
                Cp(u.role, sizeof u.role, f[2]);
                Cp(u.state, sizeof u.state, f[3]);
                Cp(u.stw, sizeof u.stw, f[4]);
                Cp(u.pid, sizeof u.pid, f[5]);
                Cp(u.line, sizeof u.line, f[6]);
                ++rows;
            } else if (k == 'M' && nf >= 9 && sec == 3 && d.nm < C13_NM) {
                Raid& m = d.m[d.nm++];
                m = Raid{};
                m.day = std::atoi(f[1]);
                Cp(m.map, sizeof m.map, f[2]);
                m.win = f[3][0] == '1' ? 1 : f[3][0] == '0' ? 0 : -1;
                m.sup = std::atoi(f[4]);
                m.need = std::atoi(f[5]);
                m.fresh = std::atoi(f[6]) != 0;
                Nums(f[7], m.got, 5);
                Nums(f[8], m.needc, 5);
                ++rows;
            } else if (k == 'T' && nf >= 6 && sec == 3 && d.nt < C13_NT) {
                Thing& t = d.t[d.nt++];
                t = Thing{};
                t.day = std::atoi(f[1]);
                Cp(t.qty, sizeof t.qty, f[2]);
                Cp(t.name, sizeof t.name, f[3]);
                Cp(t.icon, sizeof t.icon, f[4]);
                t.fresh = std::atoi(f[5]) != 0;
                ++rows;
            }
            ln = nl ? nl + 1 : nullptr;
        }
        if (!got_h)
            return -1;
        d.have[sec] = 1;
        return rows;
    }

    // Section 7 is a roll-call snapshot, not one of the 0xB7 journal sections:
    // its "E ... / R name pid" text is parsed by the clanend core. An empty
    // reply is a valid (empty) roll, so have[7] is still set.
    inline int ParseRollCall(Data& d, char* text)
    {
        d.roll = net::clan::end::core::ParseRoll(text);
        d.have[C13_NR] = 1;
        return d.roll.count;
    }

    // A later retry after the first ask at page-open (ext ce_ui's 600 ms gate).

} // namespace net::clan::page

// the rules (split out of this header)
#include "net/social/clan/clan-page-rules.hpp"
