// replay_srv.c - a match SERVER recording on this PC (admin WATCH MATCH: the launcher downloads <mid>.t2rr from the admin site and leaves
// a watch request next to it). Included by replay_local.c; no globals of its own, so tests/replay_srv_test.c builds it on its own.
//
// Server recordings come from matchd (tools/matchd-rs rec.rs): "T2RR" u16 version 1, then plain records [u8 kind][u8 slot][u16 len]
// [u32 t_ms][len bytes] (META first, K_UP = 2 uplink game packets per slot). They have no text head and no ext records (RL_K_EXT /
// RL_K_DOWN / the world track are this PC's own capture kinds), and usually every slot is a player. What the viewer needs:
//   - roster (slot, name, team), map index, mode, length, session id: the replay hub's own reading, `matchd-replay info <file> --json`.
//     The hub folds the later create / roster / join control requests into META's roster (JIP, the map vote); the file's META alone is
//     the first create only, so the ext does not read it itself.
//   - packets per slot (who was in the match least, the slot the viewer takes): K_UP records counted here. `info --json` has only the
//     totals per kind; plain `info` prints the same per-slot count as text.
//
// Watch request (written by the launcher, read once and deleted): Documents\Twelve Weeks\replays\t2r-watch.txt, text lines
//   v=1
//   file=srv-<mid>.t2rr        a bare file name in the replays folder (no path), .t2rr
//   mid=<8 hex>
//   at=<unix seconds>          when the launcher wrote it; older than RS_REQ_MAX_AGE_S = ignored (a request the game never picked up)

#define RS_REQ_MAX_AGE_S (15 * 60)
#define RS_K_UP 2

typedef struct {
    char file[96];
    char mid[16];
    long long at;
} rs_req_t;

// 1 = a server recording (version 1); 0 = anything else (this PC's own captures are version 2)
static int rs_is_srv_head(const uint8_t *b, int n) {
    return n >= 6 && !memcmp(b, "T2RR", 4) && b[4] == 1 && b[5] == 0;
}

// K_UP records per slot over a run of records (bytes after the 6-byte file head). Records cut by the buffer end are left to the
// caller (returns the bytes used). dur_ms: the latest record time seen.
static uint32_t rs_count_up(const uint8_t *d, uint32_t n, int pres[9], uint32_t *dur_ms) {
    uint32_t o = 0;
    while (o + 8 <= n) {
        uint32_t len = d[o + 2] | (uint32_t)d[o + 3] << 8;
        if (o + 8 + len > n) break;
        uint32_t t = d[o + 4] | (uint32_t)d[o + 5] << 8 | (uint32_t)d[o + 6] << 16 | (uint32_t)d[o + 7] << 24;
        if (dur_ms && t > *dur_ms) *dur_ms = t;
        if (d[o] == RS_K_UP && d[o + 1] < 9) pres[d[o + 1]]++;
        o += 8 + len;
    }
    return o;
}

// the whole file: 1 = a server recording, pres[] filled
static int rs_count_file(const wchar_t *path, int pres[9], uint32_t *dur_ms) {
    memset(pres, 0, 9 * sizeof(int));
    if (dur_ms) *dur_ms = 0;
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    uint8_t hd[6]; DWORD got = 0;
    if (!ReadFile(f, hd, 6, &got, NULL) || !rs_is_srv_head(hd, (int)got)) { CloseHandle(f); return 0; }
    const uint32_t cap = 1u << 20;
    uint8_t *buf = (uint8_t *)malloc(cap + 65544);
    uint32_t carry = 0;
    while (buf) {
        if (!ReadFile(f, buf + carry, cap, &got, NULL) || !got) break;
        uint32_t tot = carry + got, used = rs_count_up(buf, tot, pres, dur_ms);
        carry = tot - used;                          // a record cut by the read goes on in the next one (len <= 65535 + 8)
        memmove(buf, buf + used, carry);
    }
    free(buf);
    CloseHandle(f);
    return 1;
}

// ---------------------------------------------------------------- a small JSON reader for the hub's info object
static const char *rs_ws(const char *p) { while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++; return p; }

// a JSON string at p (p on the opening quote) into o (UTF-8, cut to n-1 bytes); returns the byte after the closing quote, NULL if broken
static const char *rs_str(const char *p, char *o, int n) {
    if (*p != '"') return NULL;
    p++;
    int k = 0;
    while (*p && *p != '"') {
        unsigned c = (unsigned char)*p++;
        if (c == '\\') {
            char e = *p++;
            if (!e) return NULL;
            if (e == 'u') {
                unsigned u = 0;
                for (int i = 0; i < 4; i++) {
                    char h = *p++;
                    u <<= 4;
                    if (h >= '0' && h <= '9') u |= (unsigned)(h - '0');
                    else if (h >= 'a' && h <= 'f') u |= (unsigned)(h - 'a' + 10);
                    else if (h >= 'A' && h <= 'F') u |= (unsigned)(h - 'A' + 10);
                    else return NULL;
                }
                if (u >= 0xD800 && u <= 0xDBFF && p[0] == '\\' && p[1] == 'u') {    // a surrogate pair
                    unsigned lo = (unsigned)strtoul((char[5]){p[2], p[3], p[4], p[5], 0}, NULL, 16);
                    if (lo >= 0xDC00 && lo <= 0xDFFF) { u = 0x10000 + ((u - 0xD800) << 10) + (lo - 0xDC00); p += 6; }
                }
                char t[4]; int tn;
                if (u < 0x80) { t[0] = (char)u; tn = 1; }
                else if (u < 0x800) { t[0] = (char)(0xC0 | u >> 6); t[1] = (char)(0x80 | (u & 0x3F)); tn = 2; }
                else if (u < 0x10000) { t[0] = (char)(0xE0 | u >> 12); t[1] = (char)(0x80 | (u >> 6 & 0x3F)); t[2] = (char)(0x80 | (u & 0x3F)); tn = 3; }
                else { t[0] = (char)(0xF0 | u >> 18); t[1] = (char)(0x80 | (u >> 12 & 0x3F)); t[2] = (char)(0x80 | (u >> 6 & 0x3F)); t[3] = (char)(0x80 | (u & 0x3F)); tn = 4; }
                if (k + tn < n) { memcpy(o + k, t, (size_t)tn); k += tn; }
                continue;
            }
            c = e == 'n' ? '\n' : e == 't' ? '\t' : e == 'r' ? '\r' : e == 'b' ? '\b' : e == 'f' ? '\f' : (unsigned char)e;
        }
        if (k < n - 1) o[k++] = (char)c;
    }
    if (*p != '"') return NULL;
    if (n > 0) {
        // a name cut to the buffer never ends on half a UTF-8 sequence
        int s = k;
        while (s > 0 && k - s < 4 && ((unsigned char)o[s - 1] & 0xC0) == 0x80) s--;
        if (s > 0 && ((unsigned char)o[s - 1] & 0xC0) == 0xC0) {
            unsigned lead = (unsigned char)o[s - 1];
            int need = lead >= 0xF0 ? 4 : lead >= 0xE0 ? 3 : 2;
            if (k - (s - 1) < need) k = s - 1;
        }
        o[k] = 0;
    }
    return p + 1;
}

// skips any JSON value; NULL if broken
static const char *rs_skip(const char *p) {
    p = rs_ws(p);
    if (*p == '"') { char t[2]; return rs_str(p, t, 1); }
    if (*p == '{' || *p == '[') {
        char open = *p, close = open == '{' ? '}' : ']';
        p = rs_ws(p + 1);
        if (*p == close) return p + 1;
        for (;;) {
            if (open == '{') {
                char t[2];
                if (!(p = rs_str(rs_ws(p), t, 1))) return NULL;
                p = rs_ws(p);
                if (*p++ != ':') return NULL;
            }
            if (!(p = rs_skip(p))) return NULL;
            p = rs_ws(p);
            if (*p == ',') { p++; continue; }
            if (*p == close) return p + 1;
            return NULL;
        }
    }
    const char *s = p;
    while (*p && *p != ',' && *p != '}' && *p != ']' && *p != ' ' && *p != '\n' && *p != '\r' && *p != '\t') p++;
    return p > s ? p : NULL;
}

// the hub's `info --json` object into the menu's row: players (slot order), teams[] (hub team index per player, same order), map index,
// session id. 1 = read (at least one player and a map).
static int rs_parse_info(const char *js, rpl_info_t *r, int *teams, int *map_idx, uint32_t *sid) {
    memset(r, 0, sizeof *r);
    r->result = -1;
    *map_idx = -1; *sid = 0;
    const char *p = rs_ws(js);
    if (*p++ != '{') return 0;
    char key[32];
    for (;;) {
        p = rs_ws(p);
        if (*p == '}') break;
        if (!(p = rs_str(p, key, sizeof key))) return 0;
        p = rs_ws(p);
        if (*p++ != ':') return 0;
        p = rs_ws(p);
        if (!strcmp(key, "map") && (*p == '-' || (*p >= '0' && *p <= '9'))) *map_idx = atoi(p);
        else if (!strcmp(key, "sid") && *p == '"') { char h[16]; if (rs_str(p, h, sizeof h)) *sid = (uint32_t)strtoul(h, NULL, 16); }
        else if (!strcmp(key, "mode") && *p == '"') rs_str(p, r->mode, sizeof r->mode);
        else if (!strcmp(key, "dur_s") && (*p >= '0' && *p <= '9')) r->len_s = (int)atof(p);
        else if (!strcmp(key, "roster") && *p == '{') {
            const char *q = rs_ws(p + 1);
            while (*q && *q != '}') {
                char sk[8];
                if (!(q = rs_str(rs_ws(q), sk, sizeof sk))) return 0;
                q = rs_ws(q);
                if (*q++ != ':') return 0;
                q = rs_ws(q);
                if (*q != '{') { if (!(q = rs_skip(q))) return 0; }
                else {
                    char nm[sizeof r->p[0].name] = ""; int team = -1;
                    q = rs_ws(q + 1);
                    while (*q && *q != '}') {
                        char fk[16];
                        if (!(q = rs_str(rs_ws(q), fk, sizeof fk))) return 0;
                        q = rs_ws(q);
                        if (*q++ != ':') return 0;
                        q = rs_ws(q);
                        if (!strcmp(fk, "name") && *q == '"') { if (!(q = rs_str(q, nm, sizeof nm))) return 0; }
                        else if (!strcmp(fk, "team") && (*q == '-' || (*q >= '0' && *q <= '9'))) { team = atoi(q); if (!(q = rs_skip(q))) return 0; }
                        else if (!(q = rs_skip(q))) return 0;
                        q = rs_ws(q);
                        if (*q == ',') q++;
                    }
                    if (*q != '}') return 0;
                    q++;
                    int s = atoi(sk);
                    if (sk[0] >= '0' && sk[0] <= '9' && s >= 0 && s < 8 && r->np < RPL_MAXP) {
                        rpl_player_t *pl = &r->p[r->np];
                        pl->slot = s;
                        pl->team = team == 1 ? 1 : team == 0 ? 0 : (s & 1);
                        pl->is_me = 0;                           // a server recording has no recording player
                        snprintf(pl->name, sizeof pl->name, "%s", nm[0] ? nm : "PLAYER");
                        teams[r->np] = pl->team;
                        r->np++;
                    }
                }
                q = rs_ws(q);
                if (*q == ',') q++;
                q = rs_ws(q);
            }
            if (*q != '}') return 0;
            p = q + 1;
            goto next;
        }
        if (!(p = rs_skip(p))) return 0;
    next:
        p = rs_ws(p);
        if (*p == ',') { p++; continue; }
        if (*p == '}') break;
        return 0;
    }
    // slot order (the 0x04 record and the HUD's player keys follow it)
    for (int i = 1; i < r->np; i++)
        for (int j = i; j > 0 && r->p[j].slot < r->p[j - 1].slot; j--) {
            rpl_player_t t = r->p[j]; r->p[j] = r->p[j - 1]; r->p[j - 1] = t;
            int tt = teams[j]; teams[j] = teams[j - 1]; teams[j - 1] = tt;
        }
    return r->np > 0 && *map_idx >= 0;
}

// the slot the viewer takes in a full recording: the player with the fewest uplink packets (joined late / left early); on a tie the
// higher slot (the later joiner). -1 = a slot is free (nothing to hide). pres: packets per slot.
static int rs_pick_hide(const rpl_info_t *r, const int pres[9]) {
    int used = 0;
    for (int i = 0; i < r->np; i++) if (r->p[i].slot >= 0 && r->p[i].slot < 8) used |= 1 << r->p[i].slot;
    for (int s = 0; s < 8; s++) if (!(used & (1 << s))) return -1;
    int best = -1;
    for (int i = 0; i < r->np; i++) {
        int s = r->p[i].slot;
        if (s < 0 || s > 7) continue;
        if (best < 0 || pres[s] < pres[best] || (pres[s] == pres[best] && s > best)) best = s;
    }
    return best;
}

// ---------------------------------------------------------------- the watch request
static int rs_mid_ok(const char *m) {
    int n = 0;
    for (; m[n]; n++) if (!((m[n] >= '0' && m[n] <= '9') || (m[n] >= 'a' && m[n] <= 'f'))) return 0;
    return n == 8;
}
// a bare name of a .t2rr in the replays folder: letters, digits, '-', '_', one '.', no path, no "..", not reserved device names
static int rs_file_ok(const char *f) {
    size_t n = strlen(f);
    if (n < 6 || n > 80 || _stricmp(f + n - 5, ".t2rr")) return 0;
    for (size_t i = 0; i < n - 5; i++) {
        char c = f[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_')) return 0;
    }
    return 1;
}
// 1 = a valid request for now_unix (not older than RS_REQ_MAX_AGE_S, not from the future beyond clock skew)
static int rs_parse_req(const char *txt, long long now_unix, rs_req_t *q, const char **why) {
    memset(q, 0, sizeof *q);
    int v = 0;
    const char *p = txt;
    while (*p) {
        const char *e = p;
        while (*e && *e != '\n') e++;
        char ln[160]; size_t n = (size_t)(e - p);
        if (n >= sizeof ln) n = sizeof ln - 1;
        memcpy(ln, p, n); ln[n] = 0;
        while (n && (ln[n - 1] == '\r' || ln[n - 1] == ' ')) ln[--n] = 0;
        char *eq = strchr(ln, '=');
        if (eq) {
            *eq = 0;
            const char *val = eq + 1;
            if (!strcmp(ln, "v")) v = atoi(val);
            else if (!strcmp(ln, "file")) snprintf(q->file, sizeof q->file, "%s", val);
            else if (!strcmp(ln, "mid")) snprintf(q->mid, sizeof q->mid, "%s", val);
            else if (!strcmp(ln, "at")) q->at = _atoi64(val);
        }
        p = *e ? e + 1 : e;
    }
    if (v != 1) { *why = "unknown request version"; return 0; }
    if (!rs_mid_ok(q->mid)) { *why = "bad match id"; return 0; }
    if (!rs_file_ok(q->file)) { *why = "bad file name"; return 0; }
    if (q->at <= 0 || now_unix - q->at > RS_REQ_MAX_AGE_S) { *why = "request too old"; return 0; }
    if (q->at - now_unix > 300) { *why = "request from the future"; return 0; }
    *why = "";
    return 1;
}

// ---------------------------------------------------------------- the hub's reading of a recording
// runs `<hub> info "<file>" --json` (no window) and returns its stdout (malloc'd, 0-terminated; NULL on failure). Blocks up to
// timeout_ms: call it off the game's main thread.
static char *rs_run_info(const wchar_t *hub, const wchar_t *path, DWORD timeout_ms, DWORD *exit_code) {
    SECURITY_ATTRIBUTES sa = {sizeof sa, NULL, TRUE};
    HANDLE rd = NULL, wr = NULL;
    if (exit_code) *exit_code = (DWORD)-1;
    if (!CreatePipe(&rd, &wr, &sa, 1 << 16)) return NULL;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    wchar_t cmd[1024];
    swprintf(cmd, 1024, L"\"%ls\" info \"%ls\" --json", hub, path);
    STARTUPINFOW si; PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof si); si.cb = sizeof si;
    si.dwFlags = STARTF_USESTDHANDLES; si.hStdOutput = wr; si.hStdError = NULL; si.hStdInput = NULL;
    BOOL ok = CreateProcessW(hub, cmd, NULL, NULL, TRUE, CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS, NULL, NULL, &si, &pi);
    CloseHandle(wr);
    if (!ok) { CloseHandle(rd); return NULL; }
    CloseHandle(pi.hThread);
    size_t cap = 1 << 16, n = 0;
    char *out = (char *)malloc(cap + 1);
    ULONGLONG t0 = GetTickCount64();
    for (;;) {
        DWORD avail = 0, got = 0;
        if (!PeekNamedPipe(rd, NULL, 0, NULL, &avail, NULL)) break;   // the hub closed its end: done
        if (!avail) {
            if (WaitForSingleObject(pi.hProcess, 20) == WAIT_OBJECT_0 && PeekNamedPipe(rd, NULL, 0, NULL, &avail, NULL) && !avail) break;
            if (GetTickCount64() - t0 > timeout_ms) { TerminateProcess(pi.hProcess, 1); break; }
            continue;
        }
        if (out && n + avail > cap) {
            while (n + avail > cap) cap *= 2;
            if (cap > (64u << 20)) { free(out); out = NULL; TerminateProcess(pi.hProcess, 1); break; }   // marks of a long match fit in a few MB
            char *o2 = (char *)realloc(out, cap + 1);
            if (!o2) { free(out); out = NULL; TerminateProcess(pi.hProcess, 1); break; }
            out = o2;
        }
        if (!out || !ReadFile(rd, out + n, avail, &got, NULL)) break;
        n += got;
    }
    WaitForSingleObject(pi.hProcess, 2000);
    if (exit_code) GetExitCodeProcess(pi.hProcess, exit_code);
    CloseHandle(pi.hProcess);
    CloseHandle(rd);
    if (out) out[n] = 0;
    return out;
}
