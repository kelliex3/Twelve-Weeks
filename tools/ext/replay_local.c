// replay_local.c - match replays kept on the player's PC (replay_local.h is the menu's side of it: RAIDS rows, WATCH REPLAY, the replay
// loading screen). Included by t2r-ext.c right before netdiag.c, whose winmm socket wrappers feed it.
//
// RECORD: every dedicated match this client plays. The wrappers of winmm's sendto / recvfrom (netdiag.c) hand over each relay DATA datagram
// of the match server link ([02][u32 sid][src][dst][game packet]): our own packets (uplink) and the hub's (downlink), with the time. A
// dedicated link is one whose address is a match server region of the daemon's list (dedicated.c g_ded_reg); a player-hosted match is not
// recorded. The net thread only appends records to memory chunks; a writer thread puts them in a .part file next to the replays and, when
// the match is over, packs that into the capture: "T2RR" version 2 (matchd-rs cap.rs): a text head the menu reads without unpacking (match
// log id, clan day, map, mode, result, length, players) and 4 MB blocks packed with the Windows Compression API (XPRESS_HUFF, cabinet.dll).
// A match shorter than 30 s in play is not kept. The newest RPL_KEEP_N stay, plus the ones the player kept (byte 6 of the file).
// Folder: Documents\Twelve Weeks\replays. t2r-no-replays.txt next to the exe = nothing recorded.
//
// WATCH: rpl_local_watch starts matchd-replay.exe (next to the exe; tools/matchd-rs, imports the capture) on 127.0.0.1 and walks winmm
// into a match against it without the daemon: winmm's own matchmaking socket stays connected to the daemon, but while the replay runs the
// recv wrapper puts the frames a daemon would send between the daemon's own frames (0x04 match record with the hub as relay, 0x0c lobby
// steps, 0x0a start) and the send wrapper keeps winmm's queue / ready / cancel / result frames from the daemon (it never sees a match).
// dedicated.c takes the 127.0.0.1 hub as a match server for this session; the viewer (replay.c) then talks to the hub's command port.
// The match report, achievements and unlock counters are not sent for a replay (t2r-ext.c, rpl_local_session).
#define RPL_KEEP_N 20
#define RL_CHUNK (256 * 1024)
#define RL_K_END 5
#define RL_K_LOG 6
#define RL_K_DOWN 7
#define RL_K_MYUP 8
#define RL_K_EXT 9                  // [text] the ext's own match facts by time ("int <reply>": the Interrogation poll answer)
#define RL_MAX_QUEUED (96u << 20)   // memory the writer may lag behind by before the capture gives up

typedef struct rl_chunk { struct rl_chunk *next; uint32_t n; uint8_t d[RL_CHUNK]; } rl_chunk;
static CRITICAL_SECTION g_rl_cs;
static volatile LONG g_rl_cs_ok;
static struct {
    volatile LONG on;               // net thread appends
    volatile LONG stop;             // main tick: finish (1 keep, 2 drop)
    uint32_t sid;
    LARGE_INTEGER q0, qf;
    rl_chunk *head, *tail;          // waiting for the writer
    uint64_t queued, bytes;
    uint32_t downs, ups, last_ms;
    uint32_t done_sid; uint64_t done_at;   // the last finished session: not started again by its last packets
    HANDLE writer;
    // main tick snapshot for the head
    int in_match, map_idx, my_fac, my_slot, result, clan_day;
    uint64_t in_t0, in_ms, ended_seen;
    char map[32], mode[32], mode_id[24], mlid[40];
    uint64_t unix0;
} RL;
static wchar_t g_rl_dir[MAX_PATH];  // "...\Documents\Twelve Weeks\replays\"
static int g_rl_off = -1;
static uint64_t rl_utc_ms(void) {
    FILETIME ft; GetSystemTimeAsFileTime(&ft);
    uint64_t v = ((uint64_t)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
    return v > 116444736000000000ull ? (v - 116444736000000000ull) / 10000ull : 0;
}
// the match log id's UTC (t2r-ext ml_tick prints it as "match log id: utc N"): latched once per match by whoever sees the match start
// first, so the replay file and the match log carry the same number
static uint64_t g_ml_id_utc, g_ml_id_at;
static uint64_t rpl_match_utc(int fresh) {
    uint64_t now = GetTickCount64();
    if (fresh && (!g_ml_id_at || now - g_ml_id_at > 5000)) { g_ml_id_utc = rl_utc_ms(); g_ml_id_at = now; }
    return g_ml_id_utc;
}
static volatile LONG g_rl_index_dirty = 1;

static void rl_cs(void) {
    if (InterlockedCompareExchange(&g_rl_cs_ok, 1, 0) == 0) { InitializeCriticalSection(&g_rl_cs); InterlockedExchange(&g_rl_cs_ok, 2); }
    while (g_rl_cs_ok != 2) Sleep(0);
}
static int rl_dir(void) {
    if (g_rl_dir[0]) return 1;
    typedef HRESULT (WINAPI *fn_sgfp)(HWND, int, HANDLE, DWORD, LPWSTR);
    HMODULE sh = LoadLibraryA("shell32.dll");
    fn_sgfp f = sh ? (fn_sgfp)GetProcAddress(sh, "SHGetFolderPathW") : NULL;
    wchar_t docs[MAX_PATH] = L"";
    if (!f || f(NULL, 5 /* CSIDL_PERSONAL */, NULL, 0, docs) != 0 || !docs[0]) return 0;
    wchar_t p[MAX_PATH];
    swprintf(p, MAX_PATH, L"%ls\\Twelve Weeks", docs); CreateDirectoryW(p, NULL);
    swprintf(p, MAX_PATH, L"%ls\\Twelve Weeks\\replays\\", docs); CreateDirectoryW(p, NULL);
    if (GetFileAttributesW(p) == INVALID_FILE_ATTRIBUTES) return 0;
    wcscpy(g_rl_dir, p);
    return 1;
}
static int rl_off(void) {
    if (g_rl_off < 0) { FILE *f = exe_side_open("t2r-no-replays.txt", "r"); g_rl_off = f != NULL; if (f) { fclose(f); xlog("replays: off (t2r-no-replays.txt)"); } }
    return g_rl_off;
}

// ---------------------------------------------------------------- capture (net thread)
static uint32_t rl_ms(void) {
    LARGE_INTEGER q; QueryPerformanceCounter(&q);
    return (uint32_t)((q.QuadPart - RL.q0.QuadPart) * 1000 / (RL.qf.QuadPart ? RL.qf.QuadPart : 1));
}
static void rl_put(uint8_t kind, uint8_t slot, const void *d, int n) {
    if (n < 0 || n > 65535 || !RL.on) return;
    rl_cs();
    EnterCriticalSection(&g_rl_cs);
    if (RL.on && RL.queued < RL_MAX_QUEUED) {
        uint32_t t = rl_ms();
        uint8_t h[8] = {kind, slot, (uint8_t)n, (uint8_t)(n >> 8), (uint8_t)t, (uint8_t)(t >> 8), (uint8_t)(t >> 16), (uint8_t)(t >> 24)};
        uint32_t need = 8 + (uint32_t)n;
        if (!RL.tail || RL.tail->n + need > RL_CHUNK) {
            rl_chunk *c = (rl_chunk *)malloc(sizeof(rl_chunk));
            if (c) { c->next = NULL; c->n = 0; if (RL.tail) RL.tail->next = c; else RL.head = c; RL.tail = c; RL.queued += sizeof(rl_chunk); }
        }
        if (RL.tail && RL.tail->n + need <= RL_CHUNK) {
            memcpy(RL.tail->d + RL.tail->n, h, 8); memcpy(RL.tail->d + RL.tail->n + 8, d, (size_t)n);
            RL.tail->n += need; RL.bytes += need; RL.last_ms = t;
            if (kind == RL_K_DOWN) RL.downs++; else if (kind == RL_K_MYUP) RL.ups++;
        }
    }
    LeaveCriticalSection(&g_rl_cs);
}
// a datagram to / from this address: one of the match server regions (dedicated)
static int rl_region_addr(const void *sa, int len) {
    const uint8_t *a = (const uint8_t *)sa;
    if (!a || len < 8 || IsBadReadPtr(a, 8) || *(const uint16_t *)a != 2) return 0;
    uint16_t port = (uint16_t)(a[2] << 8 | a[3]);
    uint32_t ip; memcpy(&ip, a + 4, 4);
    int nr = (int)g_ded_nreg;
    for (int i = 0; i < nr && i < DED_MAX_REGIONS; i++) if (g_ded_reg[i].ip == ip && g_ded_reg[i].port == port) return 1;
    return 0;
}
static volatile LONG g_rl_watch_on;           // a local replay runs: nothing is recorded
static int rl_game_pkt(const uint8_t *b, int n) { return n >= 19 && b[0] == 0x02 && *(const uint32_t *)(b + 7) == 0x4F523254u; }
static void rpl_cap_up(const char *buf, int n, const void *to, int tl) {
    const uint8_t *b = (const uint8_t *)buf;
    if (n < 19 || IsBadReadPtr(b, 19) || !rl_game_pkt(b, n) || g_rl_watch_on || g_rl_off == 1) return;
    uint32_t sid = *(const uint32_t *)(b + 1);
    if (!RL.on) {
        if (RL.stop || RL.writer || (sid == RL.done_sid && GetTickCount64() - RL.done_at < 120000 && g_ded_sess_at <= RL.done_at) || !rl_region_addr(to, tl) || ded_is_off()) return;
        rl_cs();
        EnterCriticalSection(&g_rl_cs);
        if (!RL.on && !RL.writer) {
            QueryPerformanceFrequency(&RL.qf); QueryPerformanceCounter(&RL.q0);
            RL.sid = sid; RL.bytes = RL.queued = 0; RL.downs = RL.ups = 0; RL.last_ms = 0;
            RL.in_match = 0; RL.in_t0 = RL.in_ms = 0; RL.ended_seen = 0; RL.result = -1; RL.map[0] = RL.mode[0] = RL.mode_id[0] = RL.mlid[0] = 0;
            RL.unix0 = (uint64_t)time(NULL);
            InterlockedExchange(&RL.on, 1);
        }
        LeaveCriticalSection(&g_rl_cs);
    }
    if (sid != RL.sid) return;
    rl_put(RL_K_MYUP, 0, b + 7, n - 7);
}
static void rpl_cap_down(const char *buf, int n) {
    const uint8_t *b = (const uint8_t *)buf;
    if (!RL.on || n < 19 || !rl_game_pkt(b, n) || *(const uint32_t *)(b + 1) != RL.sid) return;
    rl_put(RL_K_DOWN, b[6], b + 7, n - 7);
}
static void rpl_cap_ext(const char *what, const char *text) {
    if (!RL.on) return;
    char b[1100];
    int n = snprintf(b, sizeof b, "%s %s", what, text);
    if (n > 0) rl_put(RL_K_EXT, 0, b, n < (int)sizeof b ? n : (int)sizeof b - 1);
}

// ---------------------------------------------------------------- pack (writer thread)
typedef struct { int seen, team, slot; char name[24]; } rl_pl_t;
typedef BOOL (WINAPI *rl_create_t)(DWORD, void *, HANDLE *);
typedef BOOL (WINAPI *rl_run_t)(HANDLE, const void *, SIZE_T, void *, SIZE_T, SIZE_T *);
typedef BOOL (WINAPI *rl_close_t)(HANDLE);
static int rl_comp(int unpack, rl_create_t *c, rl_run_t *r, rl_close_t *cl) {
    HMODULE h = LoadLibraryA("cabinet.dll");
    if (!h) return 0;
    *c = (rl_create_t)GetProcAddress(h, unpack ? "CreateDecompressor" : "CreateCompressor");
    *r = (rl_run_t)GetProcAddress(h, unpack ? "Decompress" : "Compress");
    *cl = (rl_close_t)GetProcAddress(h, unpack ? "CloseDecompressor" : "CloseCompressor");
    return *c && *r && *cl;
}
// the players: every slot a Welcome / Roster listed (the last name and team it had)
static void rl_scan_roster(const uint8_t *d, uint32_t n, rl_pl_t *pl, int *me) {
    uint32_t o = 0;
    while (o + 8 <= n) {
        uint32_t len = d[o + 2] | d[o + 3] << 8;
        if (o + 8 + len > n) break;
        const uint8_t *p = d + o + 8;
        if (d[o] == RL_K_DOWN && len >= 14 && (p[6] == 2 || p[6] == 4)) {
            const uint8_t *body = p + 12;
            uint32_t bl = len - 12;
            if (p[6] == 2 && body[0] < 9) *me = body[0];
            for (uint32_t s = 0; s < 9 && 2 + (s + 1) * 67 <= bl; s++) {
                const uint8_t *e = body + 2 + s * 67;
                if (!e[1] || e[0] >= 9) continue;
                rl_pl_t *q = &pl[e[0]];
                q->seen = 1; q->slot = e[0]; q->team = e[2];
                memcpy(q->name, e + 3, 23); q->name[23] = 0;
                for (char *c = q->name; *c; c++) if (*c == '|' || *c == '\n' || *c == '\r') *c = ' ';
            }
        }
        o += 8 + len;
    }
}
static void rl_rotate(void);
static DWORD WINAPI rl_writer(LPVOID arg) {
    (void)arg;
    wchar_t part[MAX_PATH];
    swprintf(part, MAX_PATH, L"%lscapture-%08x-%lu.part", g_rl_dir, RL.sid, GetCurrentProcessId());   // + pid - two clients on one PC in the same match (A+B) shared one name, the second got error 32 and recorded nothing
    HANDLE f = CreateFileW(part, GENERIC_WRITE | GENERIC_READ, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    rl_pl_t pl[9]; memset(pl, 0, sizeof pl);
    int me = -1, failed = f == INVALID_HANDLE_VALUE;
    if (failed) xlog("replays: cannot write %ls (error %lu) - this match is not recorded", part, GetLastError());
    for (;;) {
        int stop = (int)RL.stop;
        rl_chunk *c;
        EnterCriticalSection(&g_rl_cs);
        c = RL.head; RL.head = RL.tail = NULL; RL.queued = 0;
        if (stop) InterlockedExchange(&RL.on, 0);
        LeaveCriticalSection(&g_rl_cs);
        while (c) {
            rl_chunk *nx = c->next;
            DWORD w;
            if (!failed) { rl_scan_roster(c->d, c->n, pl, &me); if (!WriteFile(f, c->d, c->n, &w, NULL) || w != c->n) { failed = 1; xlog("replays: write failed (error %lu, disk full?) - the replay is dropped", GetLastError()); } }
            free(c);
            c = nx;
        }
        if (stop) {
            // the rest that came in while we wrote
            EnterCriticalSection(&g_rl_cs); c = RL.head; RL.head = RL.tail = NULL; RL.queued = 0; LeaveCriticalSection(&g_rl_cs);
            while (c) { rl_chunk *nx = c->next; DWORD w; if (!failed) { rl_scan_roster(c->d, c->n, pl, &me); WriteFile(f, c->d, c->n, &w, NULL); } free(c); c = nx; }
            break;
        }
        Sleep(200);
    }
    int keep = RL.stop == 1 && !failed;
    if (keep) {
        // head
        char head[2048]; int hn = 0;
        hn += snprintf(head + hn, sizeof head - hn, "v=1\nmlid=%s\nclan_day=%d\nmap=%s\nmap_idx=%d\nmode=%s\nmode_id=%s\nresult=%d\nlen_s=%d\nunix=%llu\nsid=%u\nslot=%d\nfac=%d\n",
                       RL.mlid, RL.clan_day, RL.map, RL.map_idx, RL.mode, RL.mode_id, RL.result, (int)(RL.in_ms / 1000), (unsigned long long)RL.unix0, RL.sid, me, RL.my_fac);
        int myteam = me >= 0 && me < 9 && pl[me].seen ? pl[me].team : -1;
        for (int s = 0; s < 9; s++) {
            if (!pl[s].seen) continue;
            int fac = myteam < 0 ? (pl[s].team & 1) : pl[s].team == myteam ? RL.my_fac : !RL.my_fac;
            hn += snprintf(head + hn, sizeof head - hn, "p=%d|%d|%d|%d|%s\n", s, fac, s == me, pl[s].team, pl[s].name);
            if (hn >= (int)sizeof head - 64) break;
        }
        wchar_t tmp[MAX_PATH], fin[MAX_PATH];
        swprintf(tmp, MAX_PATH, L"%ls%hs.t2rr.tmp", g_rl_dir, RL.mlid);
        swprintf(fin, MAX_PATH, L"%ls%hs.t2rr", g_rl_dir, RL.mlid);
        HANDLE o = CreateFileW(tmp, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        rl_create_t cc; rl_run_t cr; rl_close_t ccl;
        HANDLE comp = NULL;
        int algo = rl_comp(0, &cc, &cr, &ccl) && cc(4 /* XPRESS_HUFF */, NULL, &comp) ? 4 : 0;
        uint64_t raw = 0, out = 0;
        if (o != INVALID_HANDLE_VALUE) {
            uint8_t hd[12] = {'T', '2', 'R', 'R', 2, 0, 0, (uint8_t)algo, (uint8_t)hn, (uint8_t)(hn >> 8), 0, 0};
            DWORD w;
            int ok = WriteFile(o, hd, 12, &w, NULL) && WriteFile(o, head, (DWORD)hn, &w, NULL);
            out = 12 + hn;
            uint8_t *in = (uint8_t *)malloc(4u << 20), *pk = (uint8_t *)malloc((4u << 20) + (1u << 20));
            SetFilePointer(f, 0, NULL, FILE_BEGIN);
            while (ok && in && pk) {
                DWORD got = 0;
                if (!ReadFile(f, in, 4u << 20, &got, NULL) || !got) break;
                SIZE_T pn = 0;
                int packed = algo && cr(comp, in, got, pk, (4u << 20) + (1u << 20), &pn) && pn < got;
                uint32_t bh[2] = {got, packed ? (uint32_t)pn : got};
                ok = WriteFile(o, bh, 8, &w, NULL) && WriteFile(o, packed ? pk : in, bh[1], &w, NULL);
                raw += got; out += 8 + bh[1];
            }
            free(in); free(pk);
            CloseHandle(o);
            if (comp) ccl(comp);
            if (ok && MoveFileExW(tmp, fin, MOVEFILE_REPLACE_EXISTING)) {
                xlog("replays: saved %hs.t2rr - %s / %s, %d s, result %d, clan day %d, %llu KB (%llu KB raw, %u in / %u out)", RL.mlid, RL.map, RL.mode,
                     (int)(RL.in_ms / 1000), RL.result, RL.clan_day, (unsigned long long)(out >> 10), (unsigned long long)(raw >> 10), RL.downs, RL.ups);
            } else { DeleteFileW(tmp); xlog("replays: could not finish %hs.t2rr (error %lu)", RL.mlid, GetLastError()); }
        }
    }
    if (f != INVALID_HANDLE_VALUE) CloseHandle(f);
    DeleteFileW(part);
    if (keep) rl_rotate();
    InterlockedExchange(&g_rl_index_dirty, 1);
    EnterCriticalSection(&g_rl_cs);
    HANDLE me_h = RL.writer; RL.writer = NULL; InterlockedExchange(&RL.stop, 0);
    LeaveCriticalSection(&g_rl_cs);
    if (me_h) CloseHandle(me_h);
    return 0;
}

// ---------------------------------------------------------------- index (menu)
#define RL_MAXF 64
static rpl_info_t g_rl_idx[RL_MAXF];
static int g_rl_n;
static int g_rl_team[RL_MAXF][RPL_MAXP];   // hub team index per player (the 0x04 record), same order as p[]
static int g_rl_fac[RL_MAXF];
static uint64_t g_rl_scan_at;
static void rl_utf8(const wchar_t *w, char *o, int n) { if (!WideCharToMultiByte(CP_UTF8, 0, w, -1, o, n, NULL, NULL)) o[0] = 0; }
static void rl_wide(const char *u, wchar_t *o, int n) { if (!MultiByteToWideChar(CP_UTF8, 0, u, -1, o, n)) o[0] = 0; }
#include "replay_srv.c"         // a match SERVER recording (admin WATCH MATCH): the hub's roster, packets per slot, the launcher's watch request
static int rl_read_head(const wchar_t *path, rpl_info_t *r, int *teams, int *fac) {
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    char b[4096]; DWORD got = 0;
    LARGE_INTEGER sz; GetFileSizeEx(f, &sz);
    int ok = ReadFile(f, b, sizeof b - 1, &got, NULL) && got >= 12 && !memcmp(b, "T2RR", 4) && b[4] == 2 && b[5] == 0;
    CloseHandle(f);
    if (!ok) return 0;
    uint32_t hl = (uint8_t)b[8] | (uint8_t)b[9] << 8 | (uint8_t)b[10] << 16;
    if (12 + hl > got) return 0;
    memset(r, 0, sizeof *r);
    r->kept = b[6] != 0; r->bytes = sz.QuadPart; r->result = -1;
    rl_utf8(path, r->path, sizeof r->path);
    *fac = 0;
    char *h = b + 12; h[hl] = 0;
    for (char *l = strtok(h, "\n"); l; l = strtok(NULL, "\n")) {
        char *v = strchr(l, '=');
        if (!v) continue;
        *v++ = 0;
        if (!strcmp(l, "mlid")) snprintf(r->mlid, sizeof r->mlid, "%s", v);
        else if (!strcmp(l, "clan_day")) r->clan_day = atoi(v);
        else if (!strcmp(l, "map")) snprintf(r->map, sizeof r->map, "%s", v);
        else if (!strcmp(l, "mode")) snprintf(r->mode, sizeof r->mode, "%s", v);
        else if (!strcmp(l, "result")) r->result = atoi(v);
        else if (!strcmp(l, "len_s")) r->len_s = atoi(v);
        else if (!strcmp(l, "fac")) *fac = atoi(v);
        else if (!strcmp(l, "p") && r->np < RPL_MAXP) {
            int s, fc, me, tm; char nm[64] = "";
            if (sscanf(v, "%d|%d|%d|%d|%63[^\n]", &s, &fc, &me, &tm, nm) >= 4) {
                rpl_player_t *p = &r->p[r->np];
                p->slot = s; p->team = fc; p->is_me = me; snprintf(p->name, sizeof p->name, "%s", nm);
                teams[r->np] = tm;
                r->np++;
            }
        }
    }
    return r->mlid[0] != 0;
}
static void rl_scan(void) {
    uint64_t now = GetTickCount64();
    if (!g_rl_index_dirty && now - g_rl_scan_at < 10000) return;
    g_rl_scan_at = now; InterlockedExchange(&g_rl_index_dirty, 0);
    g_rl_n = 0;
    if (!rl_dir()) return;
    wchar_t pat[MAX_PATH]; swprintf(pat, MAX_PATH, L"%ls*.t2rr", g_rl_dir);
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (g_rl_n >= RL_MAXF) break;
        wchar_t p[MAX_PATH]; swprintf(p, MAX_PATH, L"%ls%ls", g_rl_dir, fd.cFileName);
        if (rl_read_head(p, &g_rl_idx[g_rl_n], g_rl_team[g_rl_n], &g_rl_fac[g_rl_n])) g_rl_n++;
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}
// newest first by the match log id (utc ms); kept ones stay; the rest past RPL_KEEP_N go
static void rl_rotate(void) {
    InterlockedExchange(&g_rl_index_dirty, 1);
    g_rl_scan_at = 0;
    rl_scan();
    int idx[RL_MAXF], n = 0;
    for (int i = 0; i < g_rl_n; i++) if (!g_rl_idx[i].kept) idx[n++] = i;
    for (int i = 1; i < n; i++) for (int j = i; j > 0 && strtoull(g_rl_idx[idx[j]].mlid, NULL, 10) > strtoull(g_rl_idx[idx[j - 1]].mlid, NULL, 10); j--) { int t = idx[j]; idx[j] = idx[j - 1]; idx[j - 1] = t; }
    for (int i = RPL_KEEP_N; i < n; i++) {
        wchar_t w[MAX_PATH]; rl_wide(g_rl_idx[idx[i]].path, w, MAX_PATH);
        if (DeleteFileW(w)) xlog("replays: %s rotated out (newest %d kept)", g_rl_idx[idx[i]].mlid, RPL_KEEP_N);
    }
    InterlockedExchange(&g_rl_index_dirty, 1);
}
static void rl_norm(const char *s, char *o, int n) {      // map names compared on letters and digits only, upper case
    int k = 0;
    for (; *s && k < n - 1; s++) { char c = *s; if (c >= 'a' && c <= 'z') c -= 32; if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) o[k++] = c; }
    o[k] = 0;
}
int rpl_local_find(int clan_day, const char *map, rpl_info_t *out) {
    rl_scan();
    char want[40]; rl_norm(map ? map : "", want, sizeof want);
    int best = -1;
    for (int i = 0; i < g_rl_n; i++) {
        if (g_rl_idx[i].clan_day != clan_day || clan_day <= 0) continue;
        char m[40]; rl_norm(g_rl_idx[i].map, m, sizeof m);
        if (want[0] && strcmp(m, want)) continue;
        if (best < 0 || strtoull(g_rl_idx[i].mlid, NULL, 10) > strtoull(g_rl_idx[best].mlid, NULL, 10)) best = i;
    }
    if (best < 0) return 0;
    if (out) *out = g_rl_idx[best];
    return 1;
}
int rpl_local_count(void) { rl_scan(); return g_rl_n; }
int rpl_local_keep(const rpl_info_t *r, int keep) {
    if (!r || !r->path[0]) return 0;
    wchar_t w[MAX_PATH]; rl_wide(r->path, w, MAX_PATH);
    HANDLE f = CreateFileW(w, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    uint8_t b = keep ? 1 : 0; DWORD w2;
    SetFilePointer(f, 6, NULL, FILE_BEGIN);
    int ok = WriteFile(f, &b, 1, &w2, NULL) && w2 == 1;
    CloseHandle(f);
    for (int i = 0; i < g_rl_n; i++) if (!strcmp(g_rl_idx[i].path, r->path)) g_rl_idx[i].kept = keep ? 1 : 0;
    xlog("replays: %s %s", r->mlid, keep ? "kept" : "no longer kept");
    return ok;
}

// ---------------------------------------------------------------- record: the match facts (main tick)
static int rpl_local_session(void);
static void rl_record_tick(void) {
    if (g_rl_off < 0 && g_frame > 300) rl_off();
    if (!RL.on || RL.stop) return;
    if (!g_rl_dir[0] && !rl_dir()) { InterlockedExchange(&RL.stop, 2); return; }
    if (!RL.writer) {
        rl_cs();
        EnterCriticalSection(&g_rl_cs);
        if (!RL.writer) RL.writer = CreateThread(NULL, 0, rl_writer, NULL, 0, NULL);
        LeaveCriticalSection(&g_rl_cs);
        if (!RL.writer) { InterlockedExchange(&RL.on, 0); return; }
        xlog("replays: recording match server session %08x", RL.sid);
    }
    uint64_t now = GetTickCount64();
    int in = match_substate() == 6;
    uint8_t *lc = lobby_obj();
    if (in) {
        if (!RL.in_match) {
            RL.in_match = 1; RL.in_t0 = now;
            RL.map_idx = ((const uint8_t *)VMA(0x180135388))[0x18];
            const char *mn = mf_map_name(RL.map_idx); int k = 0;
            for (; mn && mn[k] && k < (int)sizeof RL.map - 1; k++) RL.map[k] = (char)(mn[k] >= 'a' && mn[k] <= 'z' ? mn[k] - 32 : mn[k]);
            RL.map[k] = 0;
            RL.my_slot = (int)*(uint32_t *)VMA(0x180138090);
            RL.clan_day = g_clan.ok && g_clan.st == 1 && !g_pv_last_priv ? g_clan.day + 1 : 0;     // the day this match is booked under (cl13_post_open)
            uint64_t u = rpl_match_utc(1);
            snprintf(RL.mlid, sizeof RL.mlid, "%llu-%u", (unsigned long long)u, (unsigned)RL.my_slot);
        }
        RL.in_ms = now - RL.in_t0;
        RL.my_fac = music_faction();
        const char *ml = mf_mode_label();
        snprintf(RL.mode, sizeof RL.mode, "%s", ml && ml[0] ? ml : "SUPPLY RAID");
        snprintf(RL.mode_id, sizeof RL.mode_id, "%s", strstr(RL.mode, "INTERROG") ? "interrogation" : "supply-raid");
        if (!RL.ended_seen && lc && !IsBadReadPtr(lc + 0x2ca0, 8) && lc[0x2ca4]) {
            int win = *(int *)(lc + 0x2ca0);
            RL.ended_seen = now;
            RL.result = win == 2 || win < 0 ? -1 : win == team_of_slot((uint32_t)RL.my_slot) ? 1 : 0;
            xlog("replays: match over (winner team %d) - result %d", win, RL.result);
        }
    }
    uint32_t idle = rl_ms() - RL.last_ms;
    int gone = RL.in_match && !in;                      // left the match (to the menu / a load)
    if (gone || idle > 15000) {
        int keep = RL.in_match && RL.in_ms >= 30000;
        xlog("replays: session %08x over (%s, %.0f s in play) - %s", RL.sid, gone ? "left the match" : "link silent", RL.in_ms / 1000.0, keep ? "saving" : "too short, dropped");
        RL.done_sid = RL.sid; RL.done_at = now;
        InterlockedExchange(&RL.stop, keep ? 1 : 2);
    }
}

// ---------------------------------------------------------------- watch: the daemon side of winmm's match flow, played locally
#define RL_INJ_MAX 16
static struct {
    volatile LONG sess;             // 1 = winmm is in our local replay flow (from the page push until back on the menu)
    int phase;                      // 1 hub started, 2 page pushed, 3 matched, 4 loading, 5 live
    rpl_info_t info;
    int teams[RPL_MAXP], fac, spect, my_team;
    uint16_t udp, cmd;
    uint32_t sid;
    int map_idx;
    HANDLE proc;
    uint64_t t0, live_at, phase_at, left_at;
    volatile uintptr_t mm_sock;     // winmm's matchmaking socket (connect wrapper)
    // injected daemon frames: due time + bytes
    struct { uint64_t due; int n; uint8_t b[512]; } q[RL_INJ_MAX];
    volatile LONG qn;
    int q_off;                      // bytes of q[0] already handed to winmm
    uint32_t rx_need; int rx_hdr; uint8_t rx_h[2];   // the daemon's own stream: bytes left of its current frame / header bytes seen
    // ext facts by time (RL_K_EXT), from the capture
    uint32_t *ext_t; char **ext_s; int ext_n;
} RW;
// packets per sender in the capture (rw_load_ext), and the recorded slot the viewer takes when the recording fills every slot
// (a 4v4: winmm has 8 slots, the hub hides that player and puts us there; -1 = a free slot was left)
static int g_rw_pres[9];
static int g_rw_hide = -1;
static CRITICAL_SECTION g_rw_cs;
static int g_rw_cs_ok;

static int rpl_local_session(void) { return RW.sess != 0; }
static int rpl_local_hub_is(const char *ip, uint16_t port) { return RW.sess && RW.udp == port && !strncmp(ip, "127.0.0.1", 9); }
static void rw_queue(uint64_t due, uint8_t op, const void *body, int bl) {
    if (!g_rw_cs_ok) { InitializeCriticalSection(&g_rw_cs); g_rw_cs_ok = 1; }
    EnterCriticalSection(&g_rw_cs);
    if (RW.qn < RL_INJ_MAX && bl + 3 <= 512) {
        int i = (int)RW.qn;
        RW.q[i].due = due; RW.q[i].n = bl + 3;
        RW.q[i].b[0] = (uint8_t)(bl + 1); RW.q[i].b[1] = (uint8_t)((bl + 1) >> 8); RW.q[i].b[2] = op;
        if (bl) memcpy(RW.q[i].b + 3, body, (size_t)bl);
        InterlockedIncrement(&RW.qn);
    }
    LeaveCriticalSection(&g_rw_cs);
}
// the 0x04 match record (daemon flow.rs build_player_record): the hub as relay, the recording's players, us in the slot the recording left free
static void rw_queue_match(uint64_t due) {
    uint8_t p[0x1b + RPL_MAXP * 0x32 + 8];
    memset(p, 0, sizeof p);
    memcpy(p, "127.0.0.1", 9);
    p[0x10] = (uint8_t)RW.udp; p[0x11] = (uint8_t)(RW.udp >> 8);
    memcpy(p + 0x12, &RW.sid, 4);
    p[0x16] = (uint8_t)RW.map_idx;
    p[0x17] = (uint8_t)RW.spect;
    int n = 0;
    for (int i = 0; i < RW.info.np && n < RPL_MAXP; i++) {
        if (RW.info.p[i].slot == g_rw_hide) continue;              // the hidden player's slot is ours
        uint8_t *e = p + 0x1b + n * 0x32;
        e[0] = (uint8_t)RW.info.p[i].slot;
        memcpy(e + 1, RW.info.p[i].name, strnlen(RW.info.p[i].name, 23));
        e[0x31] = (uint8_t)RW.teams[i];
        n++;
    }
    p[0x18] = (uint8_t)(n ? n : 1);
    p[0x19] = 0;
    p[0x1a] = (uint8_t)RW.my_team;
    rw_queue(due, 0x04, p, 0x1b + (n ? n : 1) * 0x32 + 8);
}
// recv wrapper, winmm's matchmaking socket: injected bytes go out only between two of the daemon's own frames
static int rpl_mm_recv(uintptr_t s, char *b, int n, int *out) {
    if (!RW.sess || s != RW.mm_sock || RW.qn <= 0 || RW.rx_need || RW.rx_hdr || n <= 0 || !g_rw_cs_ok) return 0;
    EnterCriticalSection(&g_rw_cs);
    int r = 0;
    if (RW.qn > 0 && GetTickCount64() >= RW.q[0].due) {
        int left = RW.q[0].n - RW.q_off, k = left < n ? left : n;
        memcpy(b, RW.q[0].b + RW.q_off, (size_t)k);
        RW.q_off += k; r = k;
        if (RW.q_off >= RW.q[0].n) {
            if (RW.q[0].b[2] != 0x0c || RW.q[0].b[3] == 2) xlog("replays: watch - daemon frame 0x%02x handed to winmm", RW.q[0].b[2]);
            memmove(&RW.q[0], &RW.q[1], sizeof RW.q[0] * (RL_INJ_MAX - 1));
            RW.q_off = 0; InterlockedDecrement(&RW.qn);
        }
    }
    LeaveCriticalSection(&g_rw_cs);
    if (r) { *out = r; return 1; }
    return 0;
}
static void rpl_mm_rx(uintptr_t s, const char *b, int r) {   // the daemon's own bytes: where its frames end
    if (s != RW.mm_sock) return;
    for (int i = 0; i < r; ) {
        if (RW.rx_need) { uint32_t k = (uint32_t)(r - i) < RW.rx_need ? (uint32_t)(r - i) : RW.rx_need; RW.rx_need -= k; i += (int)k; continue; }
        RW.rx_h[RW.rx_hdr++] = (uint8_t)b[i++];
        if (RW.rx_hdr == 2) { RW.rx_need = RW.rx_h[0] | RW.rx_h[1] << 8; RW.rx_hdr = 0; }
    }
}
// send wrapper, winmm's matchmaking socket: while a replay runs, the frames that would tell the daemon about a match stay here.
// Returns 1 = handled (*out = the return value for winmm).
static int rpl_mm_send(uintptr_t s, const char *b, int n, int f, int (WINAPI *real)(uintptr_t, const char *, int, int), int *out) {
    if (!RW.sess || s != RW.mm_sock || n < 3) return 0;
    char keep[4096]; int kn = 0, drop = 0;
    for (int i = 0; i + 3 <= n; ) {
        int len = (uint8_t)b[i] | (uint8_t)b[i + 1] << 8;
        if (len < 1 || i + 2 + len > n) { if (!drop) return 0; memcpy(keep + kn, b + i, (size_t)(n - i)); kn += n - i; break; }
        uint8_t op = (uint8_t)b[i + 2];
        if (op == 1 || op == 2 || op == 9 || op == 18 || op == 24) {
            drop++;
            uint64_t now = GetTickCount64();
            if (op == 1 && RW.phase == 2) {      // the queue: matched at once, then the lobby steps (map shown, countdown, go)
                rw_queue_match(now + 150);
                uint8_t l1[2] = {1, 0}, l2[2] = {2, 1}, l3[2] = {2, 0};
                rw_queue(now + 450, 0x0c, l1, 2); rw_queue(now + 800, 0x0c, l2, 2); rw_queue(now + 1150, 0x0c, l3, 2);
                RW.phase = 3; RW.phase_at = now;
            } else if (op == 9) {                 // level loaded: start
                { static const uint8_t one = 1; rw_queue(now, 0x0a, &one, 1); }
            }
            xlog("replays: watch - winmm's frame 0x%02x kept from the daemon", op);
        } else if (kn + 2 + len <= (int)sizeof keep) { memcpy(keep + kn, b + i, (size_t)(2 + len)); kn += 2 + len; }
        i += 2 + len;
    }
    if (!drop) return 0;
    if (kn) { int r = real(s, keep, kn, f); if (r < 0) { *out = r; return 1; } }
    *out = n;
    return 1;
}
// the ext's own match facts at replay time t (seconds): the newest of kind `what` at or before t
static const char *rpl_local_ext_at(const char *what, double t) {
    if (!RW.sess || !RW.ext_n) return NULL;
    uint32_t ms = (uint32_t)(t * 1000.0); size_t wl = strlen(what);
    const char *best = NULL;
    for (int i = 0; i < RW.ext_n && RW.ext_t[i] <= ms; i++) if (!strncmp(RW.ext_s[i], what, wl) && RW.ext_s[i][wl] == ' ') best = RW.ext_s[i] + wl + 1;
    return best;
}
static void rwd_take(uint32_t ms, const uint8_t *d, uint32_t len);   // replay_world.c: one world-track record of the capture
static void rwd_free(void);
static void rwd_loaded(void);
static void rw_free_ext(void) {
    rwd_free();
    for (int i = 0; i < RW.ext_n; i++) free(RW.ext_s[i]);
    free(RW.ext_t); free(RW.ext_s); RW.ext_t = NULL; RW.ext_s = NULL; RW.ext_n = 0;
}
// the RL_K_EXT records of a capture (unpacked here: a few MB, once per watch)
static void rw_load_ext(const wchar_t *path) {
    rw_free_ext();
    memset(g_rw_pres, 0, sizeof g_rw_pres);
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    uint8_t hd[12]; DWORD got;
    if (!ReadFile(f, hd, 12, &got, NULL) || got != 12) { CloseHandle(f); return; }
    if (memcmp(hd, "T2RR", 4) || hd[4] != 2) {
        // a match server's recording (version 1, admin WATCH MATCH) has no ext facts, world track or downlink: nothing to load,
        // the hub plays it as it is. Its packets per slot come from rs_count_file (the watch request's worker).
        CloseHandle(f);
        xlog("replays: no ext facts in the capture (version %u: %s)", hd[4], hd[4] == 1 ? "a match server recording" : "not this PC's capture");
        rwd_loaded();
        return;
    }
    uint32_t hl = hd[8] | hd[9] << 8 | hd[10] << 16; int algo = hd[7];
    SetFilePointer(f, (LONG)(12 + hl), NULL, FILE_BEGIN);
    rl_create_t dc; rl_run_t dr; rl_close_t dcl; HANDLE d = NULL;
    if (algo && (!rl_comp(1, &dc, &dr, &dcl) || !dc((DWORD)algo, NULL, &d))) { CloseHandle(f); return; }
    uint8_t *in = (uint8_t *)malloc((4u << 20) + (1u << 20)), *raw = (uint8_t *)malloc((4u << 20) + 65544);
    int cap = 0; uint32_t carry = 0;
    while (in && raw) {
        uint32_t bh[2];
        if (!ReadFile(f, bh, 8, &got, NULL) || got != 8 || bh[0] > (4u << 20) || bh[1] > (4u << 20) + (1u << 20)) break;
        if (!ReadFile(f, in, bh[1], &got, NULL) || got != bh[1]) break;
        SIZE_T rn = 0;
        if (bh[1] == bh[0]) { memcpy(raw + carry, in, bh[0]); rn = bh[0]; }
        else if (!d || !dr(d, in, bh[1], raw + carry, bh[0], &rn) || rn != bh[0]) break;
        uint32_t tot = carry + (uint32_t)rn, o = 0;
        while (o + 8 <= tot) {
            uint32_t len = raw[o + 2] | raw[o + 3] << 8;
            if (o + 8 + len > tot) break;
            if (raw[o] == RL_K_DOWN && len >= 12 && !memcmp(raw + o + 8, "T2RO", 4) && raw[o + 8 + 7] < 9) g_rw_pres[raw[o + 8 + 7]]++;
            if (raw[o] == 10 /* RL_K_WORLD */) rwd_take(raw[o + 4] | raw[o + 5] << 8 | raw[o + 6] << 16 | (uint32_t)raw[o + 7] << 24, raw + o + 8, len);
            else if (raw[o] == RL_K_EXT) {
                if (RW.ext_n >= cap) { cap = cap ? cap * 2 : 256; RW.ext_t = (uint32_t *)realloc(RW.ext_t, cap * sizeof(uint32_t)); RW.ext_s = (char **)realloc(RW.ext_s, cap * sizeof(char *)); }
                char *s = (char *)malloc(len + 1);
                if (s && RW.ext_t && RW.ext_s) { memcpy(s, raw + o + 8, len); s[len] = 0; RW.ext_t[RW.ext_n] = raw[o + 4] | raw[o + 5] << 8 | raw[o + 6] << 16 | (uint32_t)raw[o + 7] << 24; RW.ext_s[RW.ext_n++] = s; }
            }
            o += 8 + len;
        }
        carry = tot - o;                                   // a record cut by the block end goes on in the next
        memmove(raw, raw + o, carry);
    }
    free(in); free(raw);
    if (d) dcl(d);
    CloseHandle(f);
    xlog("replays: %d ext facts in the capture", RW.ext_n);
    rwd_loaded();
}
// admin WATCH MATCH: a match server recording, read by the watch request's worker (rl_watch_req_tick): the hub's roster, map and
// session, packets per slot. ok is set on the main thread once the worker is done; rpl_local_watch takes it for that file's path.
static struct { int ok; rpl_info_t info; int teams[RPL_MAXP]; int map_idx; uint32_t sid; int pres[9]; } g_rw_srv;
// matchd-replay.exe: next to the game first (A/B, manual installs), then t2r-maps\replay (the launcher's client folder copy)
static int rl_hub_path(wchar_t *exe) {
    if (!GetModuleFileNameW(NULL, exe, MAX_PATH)) return 0;
    wchar_t *sl = wcsrchr(exe, L'\\'); if (!sl) return 0;
    wcscpy(sl + 1, L"matchd-replay.exe");
    if (GetFileAttributesW(exe) == INVALID_FILE_ATTRIBUTES) wcscpy(sl + 1, L"t2r-maps\\replay\\matchd-replay.exe");
    return GetFileAttributesW(exe) != INVALID_FILE_ATTRIBUTES;
}
static void rw_end(const char *why) {
    if (!RW.sess && !RW.proc) return;
    xlog("replays: watch over (%s)", why);
    if (RW.proc) { TerminateProcess(RW.proc, 0); CloseHandle(RW.proc); RW.proc = NULL; }
    InterlockedExchange(&RW.sess, 0);
    InterlockedExchange(&g_rl_watch_on, 0);
    g_rpl_local_on = 0;
    RW.phase = 0; RW.qn = 0; RW.q_off = 0; RW.rx_need = 0; RW.rx_hdr = 0;
    rw_free_ext();
}
int rpl_local_watch(const rpl_info_t *r) {
    if (!r || !r->path[0] || RW.sess) return 0;
    int st = *(volatile int *)VMA(0x180167968);
    if (st != 2 || match_substate() == 6) { xlog("replays: watch refused - not on the MP menu with the session up (state %d)", st); return 0; }
    if (!RW.mm_sock) { xlog("replays: watch refused - winmm's matchmaking socket not seen"); return 0; }
    wchar_t path[MAX_PATH], exe[MAX_PATH], cmd[1024], logp[MAX_PATH];
    rl_wide(r->path, path, MAX_PATH);
    // (live 204: WATCH REPLAY said "could not be started" for every player): the launcher keeps matchd-replay.exe in its own client
    // folder and copies only the dlls, tlou-ii-mp/ and t2r-maps/ into the game folder, so the client ships it as t2r-maps/replay/matchd-replay.exe.
    if (!rl_hub_path(exe)) { xlog("replays: watch refused - matchd-replay.exe is neither next to the game nor in t2r-maps\\replay"); return 0; }
    // the recording's own row (teams of the 0x04 record), our slot = the lowest the recording does not use
    memset(&RW.info, 0, sizeof RW.info);
    int found = 0, srv = 0;
    if (g_rw_srv.ok && !strcmp(g_rw_srv.info.path, r->path)) {        // a match server recording (admin WATCH MATCH): the hub's roster
        RW.info = g_rw_srv.info; memcpy(RW.teams, g_rw_srv.teams, sizeof RW.teams); RW.fac = 0; found = srv = 1;
    }
    if (!found) {
        rl_scan();
        for (int i = 0; i < g_rl_n; i++) if (!strcmp(g_rl_idx[i].path, r->path)) { RW.info = g_rl_idx[i]; memcpy(RW.teams, g_rl_team[i], sizeof RW.teams); RW.fac = g_rl_fac[i]; found = 1; }
    }
    if (!found && !rl_read_head(path, &RW.info, RW.teams, &RW.fac)) { xlog("replays: watch refused - %s unreadable", r->path); return 0; }
    int used = 0, me_team = 0;
    for (int i = 0; i < RW.info.np; i++) { used |= 1 << RW.info.p[i].slot; if (RW.info.p[i].is_me) me_team = RW.teams[i]; }
    RW.spect = -1; g_rw_hide = -1;
    rw_load_ext(path);                                                 // also counts each sender's packets (g_rw_pres); a server file has none
    if (srv) memcpy(g_rw_pres, g_rw_srv.pres, sizeof g_rw_pres);      // its K_UP records per slot instead (rs_count_file)
    for (int s = 0; s < 8; s++) if (!(used & (1 << s))) { RW.spect = s; break; }   // winmm has 8 slots: "slot 8 is past the 8 slots" (live 204)
    if (RW.spect < 0 && srv) {
        // a server recording has no recording player: the viewer takes the slot of the player with the fewest uplink packets and
        // sits on that player's team (the team sizes stay as they were).
        int h = rs_pick_hide(&RW.info, g_rw_pres), hi = -1;
        for (int i = 0; i < RW.info.np; i++) if (RW.info.p[i].slot == h) hi = i;
        if (h < 0 || hi < 0) { rw_free_ext(); xlog("replays: watch refused - every slot is in the server recording and none can be hidden"); return 0; }
        RW.spect = g_rw_hide = h; me_team = RW.teams[hi];
        xlog("replays: server recording, every slot is a player - %s (slot %d, %d packets) is not shown, the viewer takes that slot (team %d)", RW.info.p[hi].name, h, g_rw_pres[h], me_team);
    } else if (RW.spect < 0) {
        // (live 204: a full 4v4 never started, the hub exited at once): every slot is a recorded player, so one is hidden and the
        // viewer takes that slot. Not the recording player; the one with the fewest packets (left early / joined late), an enemy on a tie.
        int best = -1, bp = 0, bi = -1;
        for (int i = 0; i < RW.info.np; i++) {
            int s = RW.info.p[i].slot;
            if (RW.info.p[i].is_me || s < 0 || s > 7) continue;
            int pk = g_rw_pres[s], enemy = RW.teams[i] != me_team;
            if (best < 0 || pk < bp || (pk == bp && enemy && RW.teams[bi] == me_team)) { best = s; bp = pk; bi = i; }
        }
        if (best < 0) { rw_free_ext(); xlog("replays: watch refused - every slot is in the recording and none can be hidden"); return 0; }
        RW.spect = g_rw_hide = best;
        xlog("replays: every slot is in the recording - %s (slot %d, %d packets) is not shown, the viewer takes that slot", RW.info.p[bi].name, best, bp);
    }
    RW.my_team = me_team;
    char hb[4096]; int hl = 0;
    {   // map index + sid from the head
        HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
        DWORD got = 0; if (f != INVALID_HANDLE_VALUE) { ReadFile(f, hb, sizeof hb - 1, &got, NULL); CloseHandle(f); }
        hl = (int)got; hb[hl > 0 ? hl : 0] = 0;
    }
    RW.map_idx = 0; RW.sid = 0;
    for (char *p = hb + 12; p < hb + hl; p++) {
        if (!strncmp(p, "\nmap_idx=", 9)) RW.map_idx = atoi(p + 9);
        else if (!strncmp(p, "\nsid=", 5)) RW.sid = (uint32_t)strtoul(p + 5, NULL, 10);
    }
    if (srv) { RW.map_idx = g_rw_srv.map_idx; RW.sid = g_rw_srv.sid; }   // a server file has no text head: the hub's reading
    if (!RW.sid) RW.sid = (uint32_t)GetTickCount() | 1;
    RW.udp = (uint16_t)(37100 + (GetTickCount() % 400) * 2); RW.cmd = (uint16_t)(RW.udp + 1);
    rl_dir();
    swprintf(logp, MAX_PATH, L"%lsmatchd-replay.log", g_rl_dir);
    swprintf(cmd, 1024, L"\"%ls\" play \"%ls\" --bind 127.0.0.1 --udp %u --cmd %u --ctl 0 --slot %d --team %d --idle-exit 30",
             exe, path, RW.udp, RW.cmd, RW.spect, RW.my_team);
    SECURITY_ATTRIBUTES sa = {sizeof sa, NULL, TRUE};
    HANDLE lf = CreateFileW(logp, GENERIC_WRITE, FILE_SHARE_READ, &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    STARTUPINFOW si; PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof si); si.cb = sizeof si;
    if (lf != INVALID_HANDLE_VALUE) { si.dwFlags = STARTF_USESTDHANDLES; si.hStdOutput = lf; si.hStdError = lf; si.hStdInput = NULL; }
    BOOL ok = CreateProcessW(exe, cmd, NULL, NULL, lf != INVALID_HANDLE_VALUE, CREATE_NO_WINDOW | ABOVE_NORMAL_PRIORITY_CLASS, NULL, NULL, &si, &pi);     // below normal starved the hub next to the game (puppet jitter of hundreds of ms)
    if (lf != INVALID_HANDLE_VALUE) CloseHandle(lf);
    if (!ok) { xlog("replays: watch - matchd-replay.exe did not start (error %lu)", GetLastError()); rw_free_ext(); return 0; }
    CloseHandle(pi.hThread);
    RW.proc = pi.hProcess;
    if (!g_rw_cs_ok) { InitializeCriticalSection(&g_rw_cs); g_rw_cs_ok = 1; }
    RW.qn = 0; RW.q_off = 0; RW.rx_need = 0; RW.rx_hdr = 0;
    RW.t0 = RW.phase_at = GetTickCount64(); RW.live_at = 0; RW.left_at = 0;
    RW.phase = 1;
    InterlockedExchange(&g_rl_watch_on, 1);
    InterlockedExchange(&RW.sess, 1);
    snprintf(g_rpl_host, sizeof g_rpl_host, "127.0.0.1");
    g_rpl_port = RW.cmd;
    g_rpl_local_on = 1;
    xlog("replays: watch %s - %s / %s, hub 127.0.0.1:%u (commands %u), our slot %d team %d, map %d", RW.info.mlid, RW.info.map, RW.info.mode,
         RW.udp, RW.cmd, RW.spect, RW.my_team, RW.map_idx);
    return 1;
}
const rpl_info_t *rpl_local_loading(float *progress) {
    if (!RW.sess || RW.phase >= 5) return NULL;
    uint64_t el = GetTickCount64() - RW.t0;
    float p = RW.phase <= 2 ? 0.05f : RW.phase == 3 ? 0.15f : 0.25f + 0.65f * (1.0f - expf(-(float)(GetTickCount64() - RW.phase_at) / 9000.0f));
    if (progress) *progress = p > 0.97f ? 0.97f : p;
    (void)el;
    return &RW.info;
}
static void rl_watch_tick(void) {
    if (!RW.sess) return;
    uint64_t now = GetTickCount64();
    if (RW.proc && WaitForSingleObject(RW.proc, 0) == WAIT_OBJECT_0) {
        DWORD code = 0; GetExitCodeProcess(RW.proc, &code);
        CloseHandle(RW.proc); RW.proc = NULL;
        xlog("replays: matchd-replay.exe exited (code %lu)", code);
        if (RW.phase < 5) { rw_end("the replay hub stopped before the match"); return; }
    }
    int sub = match_substate();
    switch (RW.phase) {
    case 1:     // give the hub a moment, then the match page (winmm's page tick starts the queue, the send wrapper answers it)
        if (now - RW.t0 > 600) {
            ((void (*)(uint64_t, const char *))VMA(0x18000E040))(0xeb22d2a512e236b3ULL, "to1/find-match-menu");
            RW.phase = 2; RW.phase_at = now;
            xlog("replays: watch - match page pushed");
        }
        break;
    case 2:
        if (now - RW.phase_at > 8000) rw_end("winmm sent no queue");
        break;
    case 3:
        if (sub != 1 && sub != 2) { RW.phase = 4; RW.phase_at = now; }
        else if (now - RW.phase_at > 15000) rw_end("the level load did not start");
        break;
    case 4:
        if (sub == 6) { RW.phase = 5; RW.live_at = now; xlog("replays: watch - in the replay (%.1f s after WATCH)", (now - RW.t0) / 1000.0); }
        else if (now - RW.phase_at > 120000) rw_end("the level did not come up");
        break;
    default:    // 5: playing until the player leaves (back to the menu)
        if (sub != 6) { if (!RW.left_at) RW.left_at = now; else if (now - RW.left_at > 1500) rw_end("left the replay"); }
        else RW.left_at = 0;
        break;
    }
}
// ---------------------------------------------------------------- admin WATCH MATCH: the launcher's watch request
// The admin site's WATCH MATCH opens twelveweeks://watch?... in the launcher; it downloads the match server's recording into the replays
// folder (srv-<mid>.t2rr), writes t2r-watch.txt there (replay_srv.c) and starts the game, or leaves it to the running one. Here: the
// request is read once and deleted, a worker asks the hub for the roster and counts the packets per slot (off the main thread: a
// 15 min 4v4 is ~45 MB), then the replay starts like WATCH REPLAY once the MP menu has been up for a moment.
static struct {
    int st;                         // 0 polls the request file, 1 the worker reads the recording, 2 waits for the MP menu
    uint64_t next, since, menu_at;
    HANDLE th;
    volatile LONG done;             // worker: 1 a server recording, 2 this PC's own kind of capture, -1 failed (why)
    wchar_t path[MAX_PATH], hub[MAX_PATH];
    char mid[16], why[120];
} WQ;
static DWORD WINAPI rl_watch_req_worker(LPVOID arg) {
    (void)arg;
    HANDLE f = CreateFileW(WQ.path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    uint8_t hd[6] = {0}; DWORD got = 0;
    if (f != INVALID_HANDLE_VALUE) { ReadFile(f, hd, 6, &got, NULL); CloseHandle(f); }
    if (got == 6 && !memcmp(hd, "T2RR", 4) && hd[4] == 2) { InterlockedExchange(&WQ.done, 2); return 0; }   // rpl_local_watch reads its head
    if (!rs_is_srv_head(hd, (int)got)) { snprintf(WQ.why, sizeof WQ.why, "not a match recording"); InterlockedExchange(&WQ.done, -1); return 0; }
    DWORD code = 0;
    char *js = rs_run_info(WQ.hub, WQ.path, 60000, &code);
    int ok = js && rs_parse_info(js, &g_rw_srv.info, g_rw_srv.teams, &g_rw_srv.map_idx, &g_rw_srv.sid);
    free(js);
    if (!ok) { snprintf(WQ.why, sizeof WQ.why, "the replay hub could not read it (exit code %lu)", code); InterlockedExchange(&WQ.done, -1); return 0; }
    uint32_t dur = 0;
    if (!rs_count_file(WQ.path, g_rw_srv.pres, &dur)) { snprintf(WQ.why, sizeof WQ.why, "the file could not be read"); InterlockedExchange(&WQ.done, -1); return 0; }
    rl_utf8(WQ.path, g_rw_srv.info.path, sizeof g_rw_srv.info.path);
    snprintf(g_rw_srv.info.mlid, sizeof g_rw_srv.info.mlid, "srv-%s", WQ.mid);
    if (!g_rw_srv.info.len_s) g_rw_srv.info.len_s = (int)(dur / 1000);
    InterlockedExchange(&WQ.done, 1);
    return 0;
}
static void rl_watch_req_tick(void) {
    uint64_t now = GetTickCount64();
    if (WQ.st == 0) {
        if (now < WQ.next || RW.sess) return;
        WQ.next = now + 1000;
        if (!g_rl_dir[0] && !rl_dir()) { WQ.next = now + 30000; return; }
        wchar_t rq[MAX_PATH]; swprintf(rq, MAX_PATH, L"%lst2r-watch.txt", g_rl_dir);
        if (GetFileAttributesW(rq) == INVALID_FILE_ATTRIBUTES) return;
        char txt[1024] = ""; DWORD got = 0;
        HANDLE f = CreateFileW(rq, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, 0, NULL);
        if (f == INVALID_HANDLE_VALUE) return;                     // the launcher is still writing it
        ReadFile(f, txt, sizeof txt - 1, &got, NULL); CloseHandle(f);
        txt[got] = 0;
        DeleteFileW(rq);                                           // read once: a bad request is not retried every second
        rs_req_t q; const char *why = "";
        if (!rs_parse_req(txt, (long long)_time64(NULL), &q, &why)) { xlog("replays: watch request ignored - %s", why); return; }
        wchar_t wf[96]; rl_wide(q.file, wf, 96);
        swprintf(WQ.path, MAX_PATH, L"%ls%ls", g_rl_dir, wf);
        if (GetFileAttributesW(WQ.path) == INVALID_FILE_ATTRIBUTES) { xlog("replays: watch request for match %s ignored - %s is not in the replays folder", q.mid, q.file); return; }
        if (!rl_hub_path(WQ.hub)) { xlog("replays: watch request for match %s refused - matchd-replay.exe is neither next to the game nor in t2r-maps\\replay", q.mid); ui_deny("This match recording could not be started (the replay player is missing)."); return; }
        snprintf(WQ.mid, sizeof WQ.mid, "%s", q.mid);
        g_rw_srv.ok = 0; WQ.why[0] = 0;
        InterlockedExchange(&WQ.done, 0);
        WQ.th = CreateThread(NULL, 0, rl_watch_req_worker, NULL, 0, NULL);
        if (!WQ.th) { xlog("replays: watch request for match %s - no worker thread (error %lu)", q.mid, GetLastError()); return; }
        WQ.st = 1; WQ.since = now;
        xlog("replays: watch request for match %s (%s) - reading the recording", q.mid, q.file);
        return;
    }
    if (WQ.st == 1) {
        LONG d = WQ.done;
        if (!d) return;                                            // rs_run_info gives up on its own after 60 s
        CloseHandle(WQ.th); WQ.th = NULL;
        if (d < 0) { xlog("replays: watch request for match %s failed - %s", WQ.mid, WQ.why); ui_deny("This match recording could not be started."); WQ.st = 0; return; }
        if (d == 1) {
            const char *mn = g_rw_srv.map_idx >= 0 ? mf_map_name(g_rw_srv.map_idx) : NULL; int k = 0;
            for (; mn && mn[k] && k < (int)sizeof g_rw_srv.info.map - 1; k++) g_rw_srv.info.map[k] = (char)(mn[k] >= 'a' && mn[k] <= 'z' ? mn[k] - 32 : mn[k]);
            g_rw_srv.info.map[k] = 0;
            snprintf(g_rw_srv.info.mode, sizeof g_rw_srv.info.mode, "%s", strstr(g_rw_srv.info.mode, "interrog") ? "INTERROGATION" : "SUPPLY RAID");
            g_rw_srv.ok = 1;
            int mx = 0; for (int s = 0; s < 9; s++) if (g_rw_srv.pres[s] > mx) mx = g_rw_srv.pres[s];
            xlog("replays: watch request for match %s - server recording, %d players, map %d (%s), %d s, sid %08x, most packets %d", WQ.mid,
                 g_rw_srv.info.np, g_rw_srv.map_idx, g_rw_srv.info.map, g_rw_srv.info.len_s, g_rw_srv.sid, mx);
        }
        WQ.st = 2; WQ.since = now; WQ.menu_at = 0;
        return;
    }
    // 2: start once the MP menu (session up, not in a match) has been there 3 s: a freshly started game gets past its intro first
    if (RW.sess) { xlog("replays: watch request for match %s dropped - a replay is already running", WQ.mid); WQ.st = 0; return; }
    int st = *(volatile int *)VMA(0x180167968);
    if (st == 2 && match_substate() != 6 && RW.mm_sock) {
        if (!WQ.menu_at) WQ.menu_at = now;
        if (now - WQ.menu_at < 3000) return;
        rpl_info_t r;
        if (g_rw_srv.ok) r = g_rw_srv.info;
        else { memset(&r, 0, sizeof r); rl_utf8(WQ.path, r.path, sizeof r.path); }
        int ok = rpl_local_watch(&r);
        xlog("replays: watch request for match %s - %s", WQ.mid, ok ? "replay started" : "the replay could not be started");
        if (!ok) ui_deny("This match recording could not be started.");
        WQ.st = 0;
        return;
    }
    WQ.menu_at = 0;
    if (now - WQ.since > 10 * 60 * 1000) { xlog("replays: watch request for match %s dropped - the MP menu did not come up in 10 minutes", WQ.mid); WQ.st = 0; }
}
static void rpl_local_tick(void) {
    rl_record_tick();
    rl_watch_tick();
    rl_watch_req_tick();
}
