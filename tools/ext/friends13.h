// friends13.h - the pure core of the in-game FRIENDS / PARTY panel (friends13.c): a small JSON reader for the daemon's op 0xD9 reply (tools/social.py _state) and the
// list the panel shows. No engine calls: tests/friends13_test.c compiles it alone against the daemon's real output.
#ifndef FRIENDS13_H
#define FRIENDS13_H
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

#define FR_NF 100
#define FR_NR 30
#define FR_NPI 8
#define FR_NM 8
// a match a friend plays right now (daemon match_info): map index, Interrogation or not, seconds left (-1 = no clock), lives per team (-1 = none), Interrogation stage /
// progress per team and the progress a stage needs, the friend's team (0 / 1), players in it and the seats
typedef struct { int has, map, isint, left, lv[2], st[2], pr[2], need, team, n, max; } fr_mi_t;
typedef struct { char id[40], name[36], status[12]; int party, pj, pasked, seen, fac; fr_mi_t mi; } fr_f_t;      // pj: the friend's party takes us (1 open = JOIN PARTY, 2 = ASK TO JOIN), pasked: our request waits there; seen: seconds since online (-1 = unknown); fac: clan side 1 WLF / 2 Seraphites / 0 none
typedef struct { char id[40], name[36]; } fr_r_t;
typedef struct { char id[40], name[36], status[12]; int leader, ready, me; } fr_m_t;
// private messages (social.py "recent" + "chat", chat): the newest conversations and the open one
#define FR_NRC 10
#define FR_NTH 12
typedef struct { char id[40], name[36], t[132]; int me, age, unread; } fr_rc_t;
typedef struct { char t[420]; int me, age; } fr_th_t;
// players we muted or blocked (daemon "pm", S_PMUTE 27): voice muted, chat muted, blocked
#define FR_NPMU 64
typedef struct { char id[40], name[36]; int v, c, k; } fr_pm_t;
// LAST PLAYERS (daemon S_RECENT 28): the newest matches and who played in them; rel = "friend" / "in" / "out" / ""
#define FR_NLP 5
#define FR_NLPP 8
typedef struct { char id[40], name[36], rel[8]; int team, fac; } fr_lpp_t;
typedef struct { char mid[40]; int map, isint, age, team, np; fr_lpp_t p[FR_NLPP]; } fr_lp_t;
// one player's card (daemon S_PINFO 29)
typedef struct { int has; char id[40], name[36], rel[8], status[12]; int since, v, c, k, fac, day, surv, cst, has_st, st[4], tog; fr_mi_t mi; } fr_pi_t;
typedef struct {
    int ok; char err[16];
    char me_id[40], me_name[36];
    int nf, ni, no, npi, nm, has_party, me_leader, pmax, searching, lsearch;
    int has_ljoin, ljoin;                                     // the leader is in a match (has_ljoin) and a seat is free (ljoin); older daemons send nothing
    int has_popen, popen;                                     // the server says whether members may invite their friends ("open", daemon S_POPEN 23); absent = an older daemon: leader only
    int has_pset, pjoin, pauto;                               // PARTY SETTINGS (daemon S_PSET 24): join 0 open / 1 ask to join / 2 invite only, auto-ready; absent = an older daemon
    char pregion[8], lregion[8];                              // the party REGION ("" = the leader's own pick) and that pick ("ANY" / "NA" / "EU" / "APAC")
    int npa;                                                  // join requests this player may answer (daemon S_PANS 26)
    fr_f_t f[FR_NF];
    fr_r_t in[FR_NR], out[FR_NR], pinv[FR_NPI], pask[FR_NPI];
    fr_m_t m[FR_NM];
    int nrc, unread_total, has_chat, nth;
    fr_rc_t rc[FR_NRC];
    char chat_with[40];
    fr_th_t th[FR_NTH];                                       // the newest FR_NTH lines of the open conversation, oldest first
    int has_pm, npm;                                          // "pm" (absent = an older daemon: no BLOCK / MUTE rows)
    fr_pm_t pm[FR_NPMU];
    int has_lp, nlp;                                          // "lp": only in the reply to S_RECENT (friends13.c keeps the last one)
    fr_lp_t lp[FR_NLP];
    fr_pi_t pi;                                               // "pinfo": only in the reply to S_PINFO (pi.has)
} fr13_t;

typedef struct { const char *p, *e; int bad; } fj_t;
static void fj_ws(fj_t *j) { while (j->p < j->e && (*j->p == ' ' || *j->p == '\n' || *j->p == '\t' || *j->p == '\r')) j->p++; }
static int fj_eat(fj_t *j, char c) { fj_ws(j); if (j->p < j->e && *j->p == c) { j->p++; return 1; } return 0; }
static void fj_put8(char *o, size_t n, size_t *k, unsigned cp) {
    char b[4]; int l;
    if (cp < 0x80) { b[0] = (char)cp; l = 1; }
    else if (cp < 0x800) { b[0] = (char)(0xC0 | cp >> 6); b[1] = (char)(0x80 | (cp & 63)); l = 2; }
    else { b[0] = (char)(0xE0 | cp >> 12); b[1] = (char)(0x80 | (cp >> 6 & 63)); b[2] = (char)(0x80 | (cp & 63)); l = 3; }
    if (*k + l < n) { memcpy(o + *k, b, l); *k += l; }
}
// a string value into out (cut at a character boundary when too long); 0 when the value is no string
static int fj_str(fj_t *j, char *out, size_t n) {
    size_t k = 0;
    if (out && n) out[0] = 0;
    fj_ws(j);
    if (j->p >= j->e || *j->p != '"') { j->bad = 1; return 0; }
    j->p++;
    while (j->p < j->e && *j->p != '"') {
        unsigned cp = (unsigned char)*j->p++;
        if (cp == '\\' && j->p < j->e) {
            char c = *j->p++;
            if (c == 'n') cp = '\n'; else if (c == 't') cp = '\t';
            else if (c == 'u' && j->e - j->p >= 4) { char h[5] = {j->p[0], j->p[1], j->p[2], j->p[3], 0}; cp = (unsigned)strtoul(h, NULL, 16); j->p += 4; if (cp >= 0xD800 && cp < 0xE000) cp = '?'; }
            else cp = (unsigned char)c;
            if (out) fj_put8(out, n, &k, cp);
            continue;
        }
        if (out && k + 1 < n) out[k++] = (char)cp;
    }
    if (j->p < j->e) j->p++; else j->bad = 1;
    if (out && n) {
        out[k] = 0;
        size_t q = k;                                         // never half a UTF-8 sequence at the cut
        while (q > 0 && ((unsigned char)out[q - 1] & 0xC0) == 0x80) q--;
        if (q > 0) { unsigned char lead = (unsigned char)out[q - 1]; size_t need = lead >= 0xF0 ? 4 : lead >= 0xE0 ? 3 : lead >= 0xC0 ? 2 : 1; if (k - (q - 1) < need) out[q - 1] = 0; }
    }
    return 1;
}
static int fj_int(fj_t *j) {                                  // number / true / false / null as an int
    fj_ws(j);
    if (j->p >= j->e) { j->bad = 1; return 0; }
    if (!strncmp(j->p, "true", 4 > j->e - j->p ? (size_t)(j->e - j->p) : 4)) { j->p += 4; return 1; }
    if (!strncmp(j->p, "false", 5 > j->e - j->p ? (size_t)(j->e - j->p) : 5)) { j->p += 5; return 0; }
    if (!strncmp(j->p, "null", 4 > j->e - j->p ? (size_t)(j->e - j->p) : 4)) { j->p += 4; return 0; }
    char *q; long v = strtol(j->p, &q, 10);
    if (q == j->p) { j->bad = 1; return 0; }
    j->p = q;
    if (j->p < j->e && (*j->p == '.' || *j->p == 'e' || *j->p == 'E')) while (j->p < j->e && strchr("0123456789.eE+-", *j->p)) j->p++;
    return (int)v;
}
static void fj_skip(fj_t *j) {
    fj_ws(j);
    if (j->p >= j->e) { j->bad = 1; return; }
    if (*j->p == '"') { fj_str(j, NULL, 0); return; }
    if (*j->p == '{' || *j->p == '[') {
        char open = *j->p, close = open == '{' ? '}' : ']';
        j->p++;
        for (;;) {
            fj_ws(j);
            if (j->p >= j->e) { j->bad = 1; return; }
            if (*j->p == close) { j->p++; return; }
            if (*j->p == ',') { j->p++; continue; }
            if (open == '{') { fj_str(j, NULL, 0); if (!fj_eat(j, ':')) { j->bad = 1; return; } }
            fj_skip(j);
            if (j->bad) return;
        }
    }
    fj_int(j);
}
// next key of an object (the '{' already eaten): 1 = key read and the ':' eaten, 0 = '}' (eaten) or an error
static int fj_key(fj_t *j, char *key, size_t n) {
    fj_ws(j);
    if (j->p < j->e && *j->p == ',') { j->p++; fj_ws(j); }
    if (j->p >= j->e) { j->bad = 1; return 0; }
    if (*j->p == '}') { j->p++; return 0; }
    if (!fj_str(j, key, n) || !fj_eat(j, ':')) { j->bad = 1; return 0; }
    return 1;
}
static int fj_more(fj_t *j) {                                // next element of an array (the '[' eaten): 1 = one follows, 0 = ']' (eaten) or an error
    fj_ws(j);
    if (j->p < j->e && *j->p == ',') { j->p++; fj_ws(j); }
    if (j->p >= j->e) { j->bad = 1; return 0; }
    if (*j->p == ']') { j->p++; return 0; }
    return 1;
}
static void fr_rd_r(fj_t *j, fr_r_t *r) {                    // {"id":..,"name":..,..}
    char k[16];
    memset(r, 0, sizeof *r);
    if (!fj_eat(j, '{')) { j->bad = 1; return; }
    while (fj_key(j, k, sizeof k)) {
        if (!strcmp(k, "id")) fj_str(j, r->id, sizeof r->id);
        else if (!strcmp(k, "name")) fj_str(j, r->name, sizeof r->name);
        else fj_skip(j);
    }
}
static void fj_ints(fj_t *j, int *o, int n) {                // [a, b, ..] into o[0..n) (more are skipped, fewer leave the rest)
    if (!fj_eat(j, '[')) { j->bad = 1; return; }
    for (int i = 0; fj_more(j); i++) { int v = fj_int(j); if (i < n) o[i] = v; if (j->bad) return; }
}
static int fj_null(fj_t *j) { fj_ws(j); if (j->p < j->e && *j->p == 'n') { fj_skip(j); return 1; } return 0; }
static void fr_rd_mi(fj_t *j, fr_mi_t *m) {                  // {"map","int","left","lives":[a,b],"st":[a,b],"pr":[a,b],"need","team","n","max"} or null
    char k[16];
    memset(m, 0, sizeof *m);
    m->map = -1; m->left = -1; m->lv[0] = m->lv[1] = -1;
    if (fj_null(j)) return;
    if (!fj_eat(j, '{')) { j->bad = 1; return; }
    m->has = 1;
    while (fj_key(j, k, sizeof k)) {
        if (!strcmp(k, "map")) m->map = fj_int(j);
        else if (!strcmp(k, "int")) m->isint = fj_int(j);
        else if (!strcmp(k, "left")) m->left = fj_int(j);
        else if (!strcmp(k, "lives")) fj_ints(j, m->lv, 2);
        else if (!strcmp(k, "st")) fj_ints(j, m->st, 2);
        else if (!strcmp(k, "pr")) fj_ints(j, m->pr, 2);
        else if (!strcmp(k, "need")) m->need = fj_int(j);
        else if (!strcmp(k, "team")) m->team = fj_int(j);
        else if (!strcmp(k, "n")) m->n = fj_int(j);
        else if (!strcmp(k, "max")) m->max = fj_int(j);
        else fj_skip(j);
        if (j->bad) return;
    }
}
static void fr_rd_f(fj_t *j, fr_f_t *f) {
    char k[16];
    memset(f, 0, sizeof *f);
    f->seen = -1; f->mi.map = -1;
    if (!fj_eat(j, '{')) { j->bad = 1; return; }
    while (fj_key(j, k, sizeof k)) {
        if (!strcmp(k, "id")) fj_str(j, f->id, sizeof f->id);
        else if (!strcmp(k, "name")) fj_str(j, f->name, sizeof f->name);
        else if (!strcmp(k, "status")) fj_str(j, f->status, sizeof f->status);
        else if (!strcmp(k, "party")) f->party = fj_int(j);
        else if (!strcmp(k, "pj")) f->pj = fj_int(j);
        else if (!strcmp(k, "pasked")) f->pasked = fj_int(j);
        else if (!strcmp(k, "seen")) { if (!fj_null(j)) f->seen = fj_int(j); }
        else if (!strcmp(k, "fac")) f->fac = fj_int(j);
        else if (!strcmp(k, "mi")) fr_rd_mi(j, &f->mi);
        else fj_skip(j);
        if (j->bad) return;
    }
}
static void fr_rd_pm(fj_t *j, fr_pm_t *p) {
    char k[16];
    memset(p, 0, sizeof *p);
    if (!fj_eat(j, '{')) { j->bad = 1; return; }
    while (fj_key(j, k, sizeof k)) {
        if (!strcmp(k, "id")) fj_str(j, p->id, sizeof p->id);
        else if (!strcmp(k, "name")) fj_str(j, p->name, sizeof p->name);
        else if (!strcmp(k, "v")) p->v = fj_int(j);
        else if (!strcmp(k, "c")) p->c = fj_int(j);
        else if (!strcmp(k, "k")) p->k = fj_int(j);
        else fj_skip(j);
        if (j->bad) return;
    }
}
static void fr_rd_lp(fj_t *j, fr_lp_t *m) {                  // {"mid","map","int","age","team","pl":[{"id","name","team","fac","rel"}]}
    char k[16];
    memset(m, 0, sizeof *m);
    if (!fj_eat(j, '{')) { j->bad = 1; return; }
    while (fj_key(j, k, sizeof k)) {
        if (!strcmp(k, "mid")) fj_str(j, m->mid, sizeof m->mid);
        else if (!strcmp(k, "map")) m->map = fj_int(j);
        else if (!strcmp(k, "int")) m->isint = fj_int(j);
        else if (!strcmp(k, "age")) m->age = fj_int(j);
        else if (!strcmp(k, "team")) m->team = fj_int(j);
        else if (!strcmp(k, "pl")) {
            if (!fj_eat(j, '[')) { j->bad = 1; return; }
            while (fj_more(j)) {
                fr_lpp_t p; char k2[16];
                memset(&p, 0, sizeof p);
                if (!fj_eat(j, '{')) { j->bad = 1; return; }
                while (fj_key(j, k2, sizeof k2)) {
                    if (!strcmp(k2, "id")) fj_str(j, p.id, sizeof p.id);
                    else if (!strcmp(k2, "name")) fj_str(j, p.name, sizeof p.name);
                    else if (!strcmp(k2, "rel")) fj_str(j, p.rel, sizeof p.rel);
                    else if (!strcmp(k2, "team")) p.team = fj_int(j);
                    else if (!strcmp(k2, "fac")) p.fac = fj_int(j);
                    else fj_skip(j);
                    if (j->bad) return;
                }
                if (m->np < FR_NLPP && p.id[0]) m->p[m->np++] = p;
            }
        } else fj_skip(j);
        if (j->bad) return;
    }
}
static void fr_rd_pi(fj_t *j, fr_pi_t *p) {
    char k[16];
    memset(p, 0, sizeof *p);
    p->mi.map = -1;
    if (!fj_eat(j, '{')) { j->bad = 1; return; }
    p->has = 1;
    while (fj_key(j, k, sizeof k)) {
        if (!strcmp(k, "id")) fj_str(j, p->id, sizeof p->id);
        else if (!strcmp(k, "name")) fj_str(j, p->name, sizeof p->name);
        else if (!strcmp(k, "rel")) fj_str(j, p->rel, sizeof p->rel);
        else if (!strcmp(k, "status")) fj_str(j, p->status, sizeof p->status);
        else if (!strcmp(k, "since")) p->since = fj_int(j);
        else if (!strcmp(k, "v")) p->v = fj_int(j);
        else if (!strcmp(k, "c")) p->c = fj_int(j);
        else if (!strcmp(k, "k")) p->k = fj_int(j);
        else if (!strcmp(k, "fac")) p->fac = fj_int(j);
        else if (!strcmp(k, "day")) p->day = fj_int(j);
        else if (!strcmp(k, "surv")) p->surv = fj_int(j);
        else if (!strcmp(k, "cst")) p->cst = fj_int(j);
        else if (!strcmp(k, "st")) { p->has_st = 1; fj_ints(j, p->st, 4); }
        else if (!strcmp(k, "tog")) p->tog = fj_int(j);
        else if (!strcmp(k, "mi")) fr_rd_mi(j, &p->mi);
        else fj_skip(j);
        if (j->bad) return;
    }
}
static void fr_rd_m(fj_t *j, fr_m_t *m) {
    char k[16];
    memset(m, 0, sizeof *m);
    if (!fj_eat(j, '{')) { j->bad = 1; return; }
    while (fj_key(j, k, sizeof k)) {
        if (!strcmp(k, "id")) fj_str(j, m->id, sizeof m->id);
        else if (!strcmp(k, "name")) fj_str(j, m->name, sizeof m->name);
        else if (!strcmp(k, "status")) fj_str(j, m->status, sizeof m->status);
        else if (!strcmp(k, "leader")) m->leader = fj_int(j);
        else if (!strcmp(k, "ready")) m->ready = fj_int(j);
        else if (!strcmp(k, "me")) m->me = fj_int(j);
        else fj_skip(j);
    }
}
static void fr_rd_rc(fj_t *j, fr_rc_t *r) {
    char k[16];
    memset(r, 0, sizeof *r);
    if (!fj_eat(j, '{')) { j->bad = 1; return; }
    while (fj_key(j, k, sizeof k)) {
        if (!strcmp(k, "id")) fj_str(j, r->id, sizeof r->id);
        else if (!strcmp(k, "name")) fj_str(j, r->name, sizeof r->name);
        else if (!strcmp(k, "t")) fj_str(j, r->t, sizeof r->t);
        else if (!strcmp(k, "me")) r->me = fj_int(j);
        else if (!strcmp(k, "age")) r->age = fj_int(j);
        else if (!strcmp(k, "unread")) r->unread = fj_int(j);
        else fj_skip(j);
        if (j->bad) return;
    }
}
static void fr_rd_chat(fj_t *j, fr13_t *d) {                 // {"with":..,"msgs":[{"id","me","t","age"}..]} - oldest first; the newest FR_NTH are kept
    char k[16];
    if (!fj_eat(j, '{')) { j->bad = 1; return; }
    d->has_chat = 1;
    while (fj_key(j, k, sizeof k)) {
        if (!strcmp(k, "with")) fj_str(j, d->chat_with, sizeof d->chat_with);
        else if (!strcmp(k, "msgs")) {
            if (!fj_eat(j, '[')) { j->bad = 1; return; }
            while (fj_more(j)) {
                fr_th_t t; char k2[16];
                memset(&t, 0, sizeof t);
                if (!fj_eat(j, '{')) { j->bad = 1; return; }
                while (fj_key(j, k2, sizeof k2)) {
                    if (!strcmp(k2, "t")) fj_str(j, t.t, sizeof t.t);
                    else if (!strcmp(k2, "me")) t.me = fj_int(j);
                    else if (!strcmp(k2, "age")) t.age = fj_int(j);
                    else fj_skip(j);
                    if (j->bad) return;
                }
                if (d->nth == FR_NTH) { memmove(&d->th[0], &d->th[1], sizeof d->th[0] * (FR_NTH - 1)); d->nth--; }
                d->th[d->nth++] = t;
            }
        } else fj_skip(j);
        if (j->bad) return;
    }
}
// the whole reply (text of len bytes, not necessarily NUL ended) -> d; returns 1 on success. d->ok = the reply's "ok" (a refused write still carries the fresh state)
static int fr13_parse(fr13_t *d, const char *text, size_t len) {
    fj_t j = {text, text + len, 0};
    char k[16];
    memset(d, 0, sizeof *d);
    if (!fj_eat(&j, '{')) return 0;
    while (fj_key(&j, k, sizeof k)) {
        if (!strcmp(k, "ok")) d->ok = fj_int(&j);
        else if (!strcmp(k, "err")) fj_str(&j, d->err, sizeof d->err);
        else if (!strcmp(k, "max")) d->pmax = fj_int(&j);
        else if (!strcmp(k, "me")) {
            char k2[16];
            if (!fj_eat(&j, '{')) { j.bad = 1; break; }
            while (fj_key(&j, k2, sizeof k2)) {
                if (!strcmp(k2, "id")) fj_str(&j, d->me_id, sizeof d->me_id);
                else if (!strcmp(k2, "name")) fj_str(&j, d->me_name, sizeof d->me_name);
                else fj_skip(&j);
            }
        } else if (!strcmp(k, "friends") || !strcmp(k, "in") || !strcmp(k, "out") || !strcmp(k, "pinv")) {
            int which = k[0] == 'f' ? 0 : k[0] == 'i' ? 1 : k[0] == 'o' ? 2 : 3;
            if (!fj_eat(&j, '[')) { j.bad = 1; break; }
            while (fj_more(&j)) {
                if (which == 0) { fr_f_t t; fr_rd_f(&j, &t); if (d->nf < FR_NF) d->f[d->nf++] = t; }
                else { fr_r_t t; fr_rd_r(&j, &t); if (which == 1 && d->ni < FR_NR) d->in[d->ni++] = t; else if (which == 2 && d->no < FR_NR) d->out[d->no++] = t; else if (which == 3 && d->npi < FR_NPI) d->pinv[d->npi++] = t; }
                if (j.bad) break;
            }
        } else if (!strcmp(k, "party")) {
            fj_ws(&j);
            if (j.p < j.e && *j.p == 'n') { fj_skip(&j); continue; }                  // null: no party
            char k2[16];
            if (!fj_eat(&j, '{')) { j.bad = 1; break; }
            d->has_party = 1;
            while (fj_key(&j, k2, sizeof k2)) {
                if (!strcmp(k2, "meLeader")) d->me_leader = fj_int(&j);
                else if (!strcmp(k2, "searching")) d->searching = fj_int(&j);
                else if (!strcmp(k2, "lsearch")) d->lsearch = fj_int(&j);      // the party LEADER is searching (members' clients follow, friends13.c fr_party_tick)
                else if (!strcmp(k2, "ljoin")) { fj_ws(&j); if (j.p < j.e && *j.p == 'n') fj_skip(&j); else { d->has_ljoin = 1; d->ljoin = fj_int(&j); } }
                else if (!strcmp(k2, "max")) d->pmax = fj_int(&j);
                else if (!strcmp(k2, "open")) { d->has_popen = 1; d->popen = fj_int(&j); }
                else if (!strcmp(k2, "join")) { d->has_pset = 1; d->pjoin = fj_int(&j); }
                else if (!strcmp(k2, "auto")) d->pauto = fj_int(&j);
                else if (!strcmp(k2, "region")) fj_str(&j, d->pregion, sizeof d->pregion);
                else if (!strcmp(k2, "lregion")) fj_str(&j, d->lregion, sizeof d->lregion);
                else if (!strcmp(k2, "asks")) {
                    if (!fj_eat(&j, '[')) { j.bad = 1; break; }
                    while (fj_more(&j)) { fr_r_t t; fr_rd_r(&j, &t); if (d->npa < FR_NPI) d->pask[d->npa++] = t; if (j.bad) break; }
                }
                else if (!strcmp(k2, "members")) {
                    if (!fj_eat(&j, '[')) { j.bad = 1; break; }
                    while (fj_more(&j)) { fr_m_t t; fr_rd_m(&j, &t); if (d->nm < FR_NM) d->m[d->nm++] = t; if (j.bad) break; }
                } else fj_skip(&j);
                if (j.bad) break;
            }
            if (d->nm == 0) d->has_party = 0;
        } else if (!strcmp(k, "recent")) {
            if (!fj_eat(&j, '[')) { j.bad = 1; break; }
            while (fj_more(&j)) { fr_rc_t t; fr_rd_rc(&j, &t); if (d->nrc < FR_NRC && t.id[0]) d->rc[d->nrc++] = t; if (j.bad) break; }
        } else if (!strcmp(k, "unread")) {                    // {"<account>": n, ...}
            char k2[48];
            if (!fj_eat(&j, '{')) { j.bad = 1; break; }
            while (fj_key(&j, k2, sizeof k2)) { int n = fj_int(&j); if (n > 0) d->unread_total += n; if (j.bad) break; }
        } else if (!strcmp(k, "chat")) fr_rd_chat(&j, d);
        else if (!strcmp(k, "pm")) {
            if (!fj_eat(&j, '[')) { j.bad = 1; break; }
            d->has_pm = 1;
            while (fj_more(&j)) { fr_pm_t t; fr_rd_pm(&j, &t); if (d->npm < FR_NPMU && t.id[0]) d->pm[d->npm++] = t; if (j.bad) break; }
        } else if (!strcmp(k, "lp")) {
            if (!fj_eat(&j, '[')) { j.bad = 1; break; }
            d->has_lp = 1;
            while (fj_more(&j)) { static fr_lp_t t; fr_rd_lp(&j, &t); if (d->nlp < FR_NLP && t.np) d->lp[d->nlp++] = t; if (j.bad) break; }
        } else if (!strcmp(k, "pinfo")) fr_rd_pi(&j, &d->pi);
        else fj_skip(&j);
        if (j.bad) return 0;
    }
    return !j.bad && d->me_id[0] != 0;
}

// ---- the right-hand list: ADD FRIEND, party invites, friend requests, friends (the daemon already sorts them online first), requests you sent
enum { FR_K_ADD, FR_K_PINV, FR_K_REQ, FR_K_FRIEND, FR_K_OUT, FR_K_PASK };       // FR_K_PASK: a friend of the party asks to join (listed right after the invites)
typedef struct { int kind, idx; } fr_row_t;
static int fr13_rows(const fr13_t *d, fr_row_t *out, int cap) {
    int n = 0;
    if (n < cap) { out[n].kind = FR_K_ADD; out[n].idx = 0; n++; }
    for (int i = 0; i < d->npi && n < cap; i++) { out[n].kind = FR_K_PINV; out[n].idx = i; n++; }
    for (int i = 0; i < d->npa && n < cap; i++) { out[n].kind = FR_K_PASK; out[n].idx = i; n++; }
    for (int i = 0; i < d->ni && n < cap; i++) { out[n].kind = FR_K_REQ; out[n].idx = i; n++; }
    for (int i = 0; i < d->nf && n < cap; i++) { out[n].kind = FR_K_FRIEND; out[n].idx = i; n++; }
    for (int i = 0; i < d->no && n < cap; i++) { out[n].kind = FR_K_OUT; out[n].idx = i; n++; }
    return n;
}
// the red badge on the button: friend requests + party invites waiting for the player
static int fr13_badge(const fr13_t *d) { return d->ni + d->npi + d->npa + d->unread_total; }      // requests + party invites + unread messages (chat)
// the presence of a friend as the panel words it: 0 offline, 1 launcher, 2 menu, 3 searching, 4 in a match
static int fr13_presence(const char *st) { return !strcmp(st, "match") ? 4 : !strcmp(st, "search") ? 3 : !strcmp(st, "menu") ? 2 : !strcmp(st, "launcher") ? 1 : 0; }
// a friend can be invited when it is online (any presence but offline), is not in my party already, and I am the leader, have no party, or the leader lets members invite
static int fr13_can_invite(const fr13_t *d, const fr_f_t *f) { return fr13_presence(f->status) > 0 && !f->party && (!d->has_party || d->me_leader || d->popen) && (d->nm < (d->pmax ? d->pmax : 4)); }
// the PARTY SETTINGS section (its own section under the PARTY rows) shows the MEMBERS CAN INVITE row while the daemon knows the switch, full party or not
static int fr13_open_row(const fr13_t *d) { return d->has_party && (d->has_popen || d->has_pset); }
// PARTY SETTINGS rows: MEMBERS CAN INVITE, JOIN, REGION, AUTO-READY (an older daemon without "join": only MEMBERS CAN INVITE)
enum { FR_S_INVITE, FR_S_JOIN, FR_S_REGION, FR_S_AUTO, FR_NS };
static int fr13_set_n(const fr13_t *d) { return !fr13_open_row(d) ? 0 : d->has_pset ? FR_NS : 1; }
// the REGION values in the order the leader steps through them ("" = the leader's own pick)
static const char *const FR13_REGIONS[5] = {"", "ANY", "NA", "EU", "APAC"};
static int fr13_region_idx(const char *r) { for (int i = 0; i < 5; i++) if (!strcmp(r, FR13_REGIONS[i])) return i; return 0; }
// a friend's party we can join or ask to join: 1 = JOIN PARTY (open), 2 = ASK TO JOIN, 0 = none (offline, no party, ours, full, invite only, already asked)
static int fr13_friend_join(const fr_f_t *f) { return fr13_presence(f->status) > 0 && !f->party && !f->pasked && (f->pj == 1 || f->pj == 2) ? f->pj : 0; }
// rows in the PARTY section: the members, READY UP (members only: the leader starts the search from FIND MATCH), LEAVE / DISBAND
static int fr13_party_rows(const fr13_t *d) { return d->has_party ? d->nm + (d->me_leader ? 0 : 1) + 1 : 0; }
#endif
