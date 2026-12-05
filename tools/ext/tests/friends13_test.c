// friends13_test.c - the pure core of the in-game FRIENDS panel (tools/ext/friends13.h) against the daemon's real op 0xD9 JSON
// (tools/tests/social_ingame_test.py writes the files and runs this).
//   gcc -std=gnu2x -O2 -o friends13_test friends13_test.c && friends13_test <state-A.json> <state-B-party.json> <refused.json>
#include "../friends13.h"
static int fails;
#define CHECK(c, ...) do { int ok_ = !!(c); printf("%s ", ok_ ? "ok  " : "FAIL"); printf(__VA_ARGS__); printf("\n"); if (!ok_) fails++; } while (0)
static char *slurp(const char *path, size_t *n) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    static char buf[4][65536];
    static int k;
    char *b = buf[k++ & 3];
    *n = fread(b, 1, 65535, f);
    b[*n] = 0; fclose(f);
    return b;
}
int main(int argc, char **argv) {
    static fr13_t d;
    size_t n;
    if (argc < 4) { puts("usage: friends13_test a.json b.json refused.json"); return 2; }
    char *ta = slurp(argv[1], &n); size_t na = n;
    CHECK(ta && fr13_parse(&d, ta, na), "state A parses");
    CHECK(d.ok == 1 && d.me_name[0] && !strncmp(d.me_id, "s:", 2) + !strncmp(d.me_id, "t:", 2) == 1, "me: %s (%s)", d.me_name, d.me_id);
    CHECK(d.nf >= 1 && d.f[0].name[0] && d.f[0].id[0] && d.f[0].status[0], "friend 0: %s / %s / %s", d.f[0].name, d.f[0].id, d.f[0].status);
    CHECK(d.ni >= 1 && d.in[0].name[0], "incoming request: %s", d.in[0].name);
    CHECK(d.no >= 1 && d.out[0].name[0], "request sent: %s", d.out[0].name);
    CHECK(d.npi >= 1 && d.pinv[0].name[0], "party invite from %s", d.pinv[0].name);
    CHECK(fr13_badge(&d) == d.ni + d.npi && fr13_badge(&d) >= 2, "badge %d", fr13_badge(&d));
    fr_row_t rows[300];
    int nr = fr13_rows(&d, rows, 300);
    CHECK(nr == 1 + d.npi + d.ni + d.nf + d.no && rows[0].kind == FR_K_ADD && rows[1].kind == FR_K_PINV, "right list: %d rows, ADD first then the invites", nr);
    CHECK(!d.has_party, "no party in state A");
    char *tb = slurp(argv[2], &n); size_t nb = n;
    CHECK(tb && fr13_parse(&d, tb, nb), "state B (party) parses");
    CHECK(d.has_party && d.nm == 2 && d.pmax >= 2, "party of %d / %d", d.nm, d.pmax);
    int lead = -1, me = -1;
    for (int i = 0; i < d.nm; i++) { if (d.m[i].leader) lead = i; if (d.m[i].me) me = i; }
    CHECK(lead >= 0 && me >= 0 && lead != me ? !d.me_leader : d.me_leader, "leader %d, me %d, meLeader %d", lead, me, d.me_leader);
    CHECK(d.m[me].ready == 1, "my ready flag came through");
    char *tc = slurp(argv[3], &n); size_t nc = n;
    CHECK(tc && fr13_parse(&d, tc, nc) && d.ok == 0 && d.err[0], "a refused write still carries the state: err '%s'", d.err);
    // escapes, a long name cut on a character boundary, unknown keys skipped, a null party
    const char *j = "{\"ok\":1,\"err\":\"\",\"v\":1,\"x\":{\"a\":[1,2,{\"b\":null}],\"c\":\"q\\\"\"},\"me\":{\"id\":\"s:1\",\"name\":\"Zażółć \u0105\u00f3 \\\"q\\\"\"},\"friends\":[{\"id\":\"s:2\",\"name\":\"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAĄĄĄĄ\",\"status\":\"menu\",\"seen\":null,\"party\":false,\"since\":12}],\"in\":[],\"out\":[],\"party\":null,\"pinv\":[],\"max\":4}";
    CHECK(fr13_parse(&d, j, strlen(j)), "hand-made reply parses");
    CHECK(!strcmp(d.me_name, "Zażółć ąó \"q\""), "escapes decoded: %s", d.me_name);
    int len = (int)strlen(d.f[0].name), okutf = 1;
    for (int i = 0; i < len; i++) if (((unsigned char)d.f[0].name[i] & 0xC0) == 0x80 && (i == 0 || (unsigned char)d.f[0].name[i - 1] < 0x80)) okutf = 0;
    CHECK(len > 0 && len < 36 && okutf && ((unsigned char)d.f[0].name[len - 1] < 0x80 || ((unsigned char)d.f[0].name[len - 1] & 0xC0) == 0x80), "a long name is cut on a character boundary (%d bytes)", len);
    CHECK(fr13_presence("search") == 3 && fr13_presence("off") == 0 && fr13_can_invite(&d, &d.f[0]) == 1, "presence / can-invite");
    // members can invite (daemon S_POPEN): a member invites only when the party says "open":true; an older daemon (no key) = leader only
    const char *pm = "{\"ok\":1,\"me\":{\"id\":\"s:1\",\"name\":\"M\"},\"friends\":[{\"id\":\"s:9\",\"name\":\"F\",\"status\":\"menu\",\"party\":false}],\"party\":{\"id\":\"p1\",\"leader\":\"s:2\",\"meLeader\":false,\"max\":4,\"open\":true,\"members\":[{\"id\":\"s:2\",\"name\":\"L\",\"status\":\"menu\",\"leader\":true,\"ready\":true,\"me\":false},{\"id\":\"s:1\",\"name\":\"M\",\"status\":\"menu\",\"leader\":false,\"ready\":true,\"me\":true}]},\"pinv\":[]}";
    CHECK(fr13_parse(&d, pm, strlen(pm)) && d.has_popen && d.popen && !d.me_leader && fr13_can_invite(&d, &d.f[0]) && fr13_open_row(&d), "a member of an open party can invite a friend (row shown)");
    static char pc[1024]; snprintf(pc, sizeof pc, "%s", pm); char *o = strstr(pc, "\"open\":true"); memcpy(o, "\"open\":0   ", 11);
    CHECK(fr13_parse(&d, pc, strlen(pc)) && d.has_popen && !d.popen && !fr13_can_invite(&d, &d.f[0]), "a closed party: the member cannot invite");
    memcpy(o, "\"xxxx\":0   ", 11);
    CHECK(fr13_parse(&d, pc, strlen(pc)) && !d.has_popen && !fr13_can_invite(&d, &d.f[0]) && !fr13_open_row(&d), "an older daemon (no open key): leader only, no row");
    CHECK(fr13_parse(&d, pm, strlen(pm)) && fr13_party_rows(&d) == 4, "a member's PARTY section: 2 members + READY UP + LEAVE");
    { static char pl[1024]; snprintf(pl, sizeof pl, "%s", pm); char *q = strstr(pl, "\"meLeader\":false"); memcpy(q, "\"meLeader\":true ", 16);
      CHECK(fr13_parse(&d, pl, strlen(pl)) && d.me_leader && fr13_party_rows(&d) == 3 && fr13_open_row(&d), "the leader's PARTY section: 2 members + DISBAND (no search row), settings shown"); }
    { static char pf[1024]; snprintf(pf, sizeof pf, "%s", pm); char *q = strstr(pf, "\"max\":4"); memcpy(q, "\"max\":2", 7);
      CHECK(fr13_parse(&d, pf, strlen(pf)) && fr13_open_row(&d), "a full party still shows its PARTY SETTINGS row"); }
    // PARTY SETTINGS (daemon S_PSET / S_PASK / S_PANS): join mode, region, auto-ready, join requests, a friend's party we can join or ask to join
    { const char *ps = "{\"ok\":1,\"me\":{\"id\":\"s:1\",\"name\":\"L\"},\"friends\":[{\"id\":\"s:7\",\"name\":\"A\",\"status\":\"menu\",\"party\":false,\"pj\":2,\"pasked\":false},"
                         "{\"id\":\"s:8\",\"name\":\"B\",\"status\":\"menu\",\"party\":false,\"pj\":1,\"pasked\":true},{\"id\":\"s:6\",\"name\":\"C\",\"status\":\"off\",\"party\":false,\"pj\":1}],"
                         "\"party\":{\"id\":\"p1\",\"leader\":\"s:1\",\"meLeader\":true,\"max\":4,\"open\":true,\"join\":0,\"region\":\"EU\",\"lregion\":\"NA\",\"auto\":true,"
                         "\"asks\":[{\"id\":\"s:9\",\"name\":\"Q\",\"age\":3}],\"members\":[{\"id\":\"s:1\",\"name\":\"L\",\"status\":\"menu\",\"leader\":true,\"ready\":true,\"me\":true},"
                         "{\"id\":\"s:2\",\"name\":\"M\",\"status\":\"menu\",\"leader\":false,\"ready\":false,\"me\":false}]},\"pinv\":[]}";
      CHECK(fr13_parse(&d, ps, strlen(ps)) && d.has_pset && d.pjoin == 0 && d.pauto && !strcmp(d.pregion, "EU") && !strcmp(d.lregion, "NA"), "party settings parse");
      CHECK(d.npa == 1 && !strcmp(d.pask[0].name, "Q") && fr13_badge(&d) == 1, "a join request is listed and counts on the badge");
      fr_row_t rr[40]; int n = fr13_rows(&d, rr, 40);
      CHECK(n == 1 + 1 + 3 && rr[1].kind == FR_K_PASK, "the request row comes right after ADD FRIEND / the invites");
      CHECK(fr13_set_n(&d) == FR_NS && fr13_region_idx(d.pregion) == 3 && !strcmp(FR13_REGIONS[(3 + 1) % 5], "APAC"), "four settings rows, region steps EU -> APAC");
      CHECK(fr13_friend_join(&d.f[0]) == 2 && fr13_friend_join(&d.f[1]) == 0 && fr13_friend_join(&d.f[2]) == 0, "ask to join a friend's party; not after asking, not offline");
      CHECK(fr13_parse(&d, pm, strlen(pm)) && fr13_set_n(&d) == 1 && !d.has_pset, "a daemon without party settings: only MEMBERS CAN INVITE"); }
    CHECK(!fr13_parse(&d, "{\"ok\":1,\"me\":{\"id\":\"s:1\"", 24), "a truncated reply is refused");
    CHECK(!fr13_parse(&d, "garbage", 7), "garbage is refused");
    printf("%s\n", fails ? "FAILED" : "all ok");
    return fails != 0;
}
