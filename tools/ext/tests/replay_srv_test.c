// Offline check of replay_srv.c (admin WATCH MATCH: a match server recording in the replays folder, the launcher's watch request).
// Build: gcc -std=gnu2x -O2 -o replay_srv_test replay_srv_test.c && ./replay_srv_test [matchd-replay.exe <server recording .t2rr>]
// (exit 0 = all pass). With the two arguments it also runs the real hub's `info --json` on a real recording and compares the packets
// per slot counted here with the hub's own `info` text (the same K_UP count).
#include <windows.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#define RPL_LOCAL_IMPL
#include "../replay_local.h"
#include "../replay_srv.c"
static int fails;
#define CK(c, ...) do { if (!(c)) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); fails++; } } while (0)

static void put_rec(uint8_t *b, uint32_t *o, uint8_t kind, uint8_t slot, uint32_t t, const char *data, uint16_t len) {
    b[*o] = kind; b[*o + 1] = slot; b[*o + 2] = (uint8_t)len; b[*o + 3] = (uint8_t)(len >> 8);
    b[*o + 4] = (uint8_t)t; b[*o + 5] = (uint8_t)(t >> 8); b[*o + 6] = (uint8_t)(t >> 16); b[*o + 7] = (uint8_t)(t >> 24);
    memcpy(b + *o + 8, data, len);
    *o += 8u + len;
}

int main(int argc, char **argv) {
    // ---- the hub's info object (shape of tools/matchd-rs replay.rs info_json; names here are made up)
    const char *js = "{\"sid\": \"23e5a611\", \"gen\": \"455497fe\", \"map\": 4, \"mode\": \"supply-raid\", \"seed\": \"5951988bdd55becf\", "
        "\"dur_s\": 876.5, \"start_unix\": 1796884016, \"slots\": 8, \"ended\": \"he said \\\"roster\\\": {\", \"closed\": \"daemon\", "
        "\"roster\": {\"7\": {\"name\": \"Zed\", \"team\": 1}, \"0\": {\"name\": \"Al \\\"Q\\\" \\\\ B\", \"team\": 0}, \"1\": {\"name\": \"Caf\\u00e9\", \"team\": 1}, "
        "\"2\": {\"name\": null, \"team\": 0}, \"3\": {\"name\": \"\\ud83d\\ude00x\", \"team\": 1}, \"4\": {\"name\": \"ABCDEFGHIJKLMNOPQRSTUVWXYZ\", \"team\": 0}, "
        "\"5\": {\"team\": 1}, \"6\": {\"name\": \"\\u00e9\\u00e9\\u00e9\\u00e9\\u00e9\\u00e9\\u00e9\\u00e9\\u00e9\\u00e9\\u00e9\\u00e9\", \"team\": 0}}, "
        "\"marks\": [[1.5, 2, 0, 1], [3.0, 1, 2, 3]], \"log_lines\": 476, \"kinds\": {\"1\": [1, 398], \"2\": [182702, 44295173]}, \"marks_error\": \"x\"}";
    rpl_info_t r; int teams[RPL_MAXP]; int mi; uint32_t sid;
    CK(rs_parse_info(js, &r, teams, &mi, &sid), "parse");
    CK(r.np == 8, "8 players (%d)", r.np);
    CK(mi == 4 && sid == 0x23e5a611u && r.len_s == 876 && !strcmp(r.mode, "supply-raid"), "map %d sid %08x len %d mode %s", mi, sid, r.len_s, r.mode);
    for (int i = 0; i < r.np; i++) CK(r.p[i].slot == i && teams[i] == r.p[i].team && r.p[i].team == (i & 1) && !r.p[i].is_me, "slot order / teams at %d", i);
    CK(!strcmp(r.p[0].name, "Al \"Q\" \\ B"), "escapes: %s", r.p[0].name);
    CK(!strcmp(r.p[1].name, "Caf\xc3\xa9"), "\\u00e9: %s", r.p[1].name);
    CK(!strcmp(r.p[2].name, "PLAYER") && !strcmp(r.p[5].name, "PLAYER"), "null / missing name: PLAYER");
    CK(!strcmp(r.p[3].name, "\xf0\x9f\x98\x80x"), "surrogate pair: %s", r.p[3].name);
    CK(strlen(r.p[4].name) == 23, "long name cut to 23 (%zu)", strlen(r.p[4].name));
    CK(strlen(r.p[6].name) == 22, "a cut never splits a UTF-8 sequence (%zu)", strlen(r.p[6].name));
    CK(!strcmp(r.p[7].name, "Zed"), "slot 7: %s", r.p[7].name);
    CK(!rs_parse_info("{\"map\": 4}", &r, teams, &mi, &sid), "no players: refused");
    CK(!rs_parse_info("{\"roster\": {\"0\": {\"name\": \"a\", \"team\": 0}}}", &r, teams, &mi, &sid), "no map: refused");
    CK(!rs_parse_info("{\"map\": 4, \"roster\": {\"0\": {\"name\": \"a\"", &r, teams, &mi, &sid), "cut output: refused");
    CK(!rs_parse_info("not json", &r, teams, &mi, &sid), "garbage: refused");
    CK(rs_parse_info("{\"map\": 2, \"roster\": {\"0\": {\"name\": \"a\", \"team\": 0}, \"9\": {\"name\": \"b\", \"team\": 0}, \"x\": {}}}", &r, teams, &mi, &sid) && r.np == 1,
       "slot 9 and a bad key are skipped (%d)", r.np);

    // ---- packets per slot over the records (an in-memory server recording)
    {
        static uint8_t b[4096]; uint32_t o = 0; int pres[9] = {0}; uint32_t dur = 0;
        put_rec(b, &o, 1, 0, 0, "{\"sid\":1}", 9);
        for (int i = 0; i < 5; i++) put_rec(b, &o, RS_K_UP, 0, 100u * i, "abcd", 4);
        for (int i = 0; i < 2; i++) put_rec(b, &o, RS_K_UP, 3, 50u + i, "x", 1);
        put_rec(b, &o, 3, 3, 700, "srv", 3);                     // a server event is not the player's packet
        put_rec(b, &o, RS_K_UP, 12, 800, "bad", 3);              // slot past the table: not counted
        uint32_t used = rs_count_up(b, o, pres, &dur);
        CK(used == o && pres[0] == 5 && pres[3] == 2 && pres[1] == 0 && dur == 800, "counts %d %d, used %u/%u, dur %u", pres[0], pres[3], used, o, dur);
        memset(pres, 0, sizeof pres);
        used = rs_count_up(b, o - 3, pres, NULL);                // the last record cut by the buffer: left for the next read
        CK(used < o - 3 && pres[0] == 5 && pres[3] == 2, "a cut record waits for the next read");
        // the same as a file, read in 1 MB pieces with a record split across a piece
        char tp[MAX_PATH]; GetTempPathA(MAX_PATH, tp); strcat(tp, "replay_srv_test.t2rr");
        FILE *f = fopen(tp, "wb");
        fwrite("T2RR\x01\x00", 1, 6, f);
        static uint8_t big[(1u << 20) + 70000]; uint32_t bo = 0;
        put_rec(big, &bo, 1, 0, 0, "{}", 2);
        char pad[60000]; memset(pad, 'p', sizeof pad);
        int n_up = 0;
        while (bo < (1u << 20) + 2000) { put_rec(big, &bo, RS_K_UP, 6, 1000, pad, (uint16_t)(bo % 3 ? 60000 : 7)); n_up++; }
        fwrite(big, 1, bo, f); fclose(f);
        wchar_t wp[MAX_PATH]; MultiByteToWideChar(CP_ACP, 0, tp, -1, wp, MAX_PATH);
        int fp[9]; uint32_t fd = 0;
        CK(rs_count_file(wp, fp, &fd) && fp[6] == n_up && fd == 1000, "file: slot 6 %d of %d", fp[6], n_up);
        f = fopen(tp, "wb"); fwrite("T2RR\x02\x00\x00\x02", 1, 8, f); fclose(f);
        CK(!rs_count_file(wp, fp, &fd), "a version 2 capture (this PC's own) is not a server recording");
        DeleteFileA(tp);
        CK(!rs_count_file(L"Z:\\no\\such\\file.t2rr", fp, &fd), "missing file");
    }

    // ---- the slot the viewer takes
    {
        rpl_info_t q; memset(&q, 0, sizeof q);
        int pres[9] = {50, 40, 30, 30, 90, 90, 90, 90, 0};
        for (int i = 0; i < 8; i++) { q.p[i].slot = i; q.np++; }
        CK(rs_pick_hide(&q, pres) == 3, "fewest packets, the higher slot on a tie (%d)", rs_pick_hide(&q, pres));
        q.np = 7;                                                  // slot 7 free
        CK(rs_pick_hide(&q, pres) == -1, "a free slot: nothing hidden");
    }

    // ---- the watch request
    {
        rs_req_t q; const char *why;
        long long now = 1796900000;
        CK(rs_parse_req("v=1\r\nfile=srv-ed24b5a5.t2rr\r\nmid=ed24b5a5\r\nat=1796899990\r\n", now, &q, &why) && !strcmp(q.file, "srv-ed24b5a5.t2rr") && !strcmp(q.mid, "ed24b5a5"), "valid (CRLF): %s", why);
        CK(rs_parse_req("v=1\nfile=srv-ed24b5a5.t2rr\nmid=ed24b5a5\nat=1796899990", now, &q, &why), "valid (LF, no last newline): %s", why);
        CK(!rs_parse_req("v=1\nfile=..\\..\\x.t2rr\nmid=ed24b5a5\nat=1796899990\n", now, &q, &why), "a path: refused");
        CK(!rs_parse_req("v=1\nfile=C:/x.t2rr\nmid=ed24b5a5\nat=1796899990\n", now, &q, &why), "a drive path: refused");
        CK(!rs_parse_req("v=1\nfile=srv-ed24b5a5.exe\nmid=ed24b5a5\nat=1796899990\n", now, &q, &why), "not a .t2rr: refused");
        CK(!rs_parse_req("v=1\nfile=a.b.t2rr\nmid=ed24b5a5\nat=1796899990\n", now, &q, &why), "two dots: refused");
        CK(!rs_parse_req("v=1\nfile=srv-ed24b5a5.t2rr\nmid=ED24B5A5x\nat=1796899990\n", now, &q, &why), "bad mid: refused");
        CK(!rs_parse_req("v=1\nfile=srv-ed24b5a5.t2rr\nmid=ed24b5a5\nat=1796800000\n", now, &q, &why) && !strcmp(why, "request too old"), "old: %s", why);
        CK(!rs_parse_req("v=1\nfile=srv-ed24b5a5.t2rr\nmid=ed24b5a5\nat=1797000000\n", now, &q, &why), "from the future: refused");
        CK(!rs_parse_req("v=2\nfile=srv-ed24b5a5.t2rr\nmid=ed24b5a5\nat=1796899990\n", now, &q, &why), "unknown version: refused");
        CK(!rs_parse_req("", now, &q, &why), "empty: refused");
    }

    // ---- the real hub on a real server recording
    if (argc >= 3) {
        wchar_t hub[MAX_PATH], path[MAX_PATH];
        MultiByteToWideChar(CP_UTF8, 0, argv[1], -1, hub, MAX_PATH);
        MultiByteToWideChar(CP_UTF8, 0, argv[2], -1, path, MAX_PATH);
        DWORD code = 0; ULONGLONG t0 = GetTickCount64();
        char *out = rs_run_info(hub, path, 60000, &code);
        CK(out && code == 0, "hub ran (exit %lu)", code);
        rpl_info_t q; int tm[RPL_MAXP]; int m; uint32_t s;
        CK(out && rs_parse_info(out, &q, tm, &m, &s), "hub output parsed");
        printf("hub info: %llu ms, %d players, map %d, sid %08x, %d s, mode %s\n", (unsigned long long)(GetTickCount64() - t0), q.np, m, s, q.len_s, q.mode);
        free(out);
        int pres[9]; uint32_t dur = 0;
        t0 = GetTickCount64();
        CK(rs_count_file(path, pres, &dur), "count");
        printf("count: %llu ms, dur %u ms, per slot:", (unsigned long long)(GetTickCount64() - t0), dur);
        for (int i = 0; i < 8; i++) printf(" %d", pres[i]);
        printf("\nviewer takes slot %d\n", rs_pick_hide(&q, pres));
        // the hub's own per-slot count: `info` text "  slot N 'name': P packets, ..."
        wchar_t cmd[1024]; swprintf(cmd, 1024, L"\"%ls\" info \"%ls\"", hub, path);
        SECURITY_ATTRIBUTES sa = {sizeof sa, NULL, TRUE}; HANDLE rd, wr; CreatePipe(&rd, &wr, &sa, 1 << 20); SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
        STARTUPINFOW si = {0}; si.cb = sizeof si; si.dwFlags = STARTF_USESTDHANDLES; si.hStdOutput = wr; PROCESS_INFORMATION pi;
        if (CreateProcessW(hub, cmd, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
            CloseHandle(wr);
            static char txt[1 << 20]; DWORD n = 0, got;
            while (ReadFile(rd, txt + n, sizeof txt - 1 - n, &got, NULL) && got) n += got;
            txt[n] = 0;
            WaitForSingleObject(pi.hProcess, 10000); CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
            int seen = 0;
            for (char *l = strstr(txt, "\n  slot "); l; l = strstr(l + 1, "\n  slot ")) {
                int sl = atoi(l + 8); char *e = strstr(l, " packets,"); char *nl = strchr(l + 1, '\n');
                if (!e || (nl && e > nl)) continue;
                char *b = e; while (b > l && b[-1] >= '0' && b[-1] <= '9') b--;
                int pk = atoi(b);
                CK(sl >= 0 && sl < 8 && pres[sl] == pk, "slot %d: hub %d, here %d", sl, pk, sl >= 0 && sl < 8 ? pres[sl] : -1);
                seen++;
            }
            CK(seen == q.np, "hub listed %d slots", seen);
        }
        CloseHandle(rd);
    }
    printf(fails ? "%d FAILED\n" : "all pass\n", fails);
    return fails != 0;
}
