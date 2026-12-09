// gcc -O1 -Wall -Wextra -o cz_new204_test tests/cz_new204_test.c && ./cz_new204_test   (from tools/ext)
// The 204 fresh start (cz_new204.h): an item new in 204 counts only n4, an older item keeps the career counters; n4 / l4 lines
// survive a save and a load; a copy's n4 numbers raise ours; a worn new item goes back to the default when its n4 is short.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../customize_items.h"
#include "../customize_core.h"
#include "../cz_restore.h"

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

// the first list row with this label: faction, sex, category, index
static const cz_item_t *find(const char *label, int *F, int *S, int *C, int *K) {
    for (int f = 0; f < CZ_NFAC; f++)
        for (int s = 0; s < CZ_NSEX; s++)
            for (int c = 0; c < CZ_NCAT; c++)
                for (int i = 0; i < cz_count(f, s, c); i++)
                    if (!strcmp(cz_item(f, s, c, i)->label, label)) { *F = f; *S = s; *C = c; *K = i; return cz_item(f, s, c, i); }
    return NULL;
}
// an older item (not in CZ_NEW204) unlocked by a CZK_COUNT challenge
static const cz_item_t *find_old_count(int *F) {
    for (int f = 0; f < CZ_NFAC; f++)
        for (int s = 0; s < CZ_NSEX; s++)
            for (int c = 0; c < CZ_NCAT; c++)
                for (int i = 0; i < cz_count(f, s, c); i++) {
                    const cz_item_t *it = cz_item(f, s, c, i);
                    if (it->uk && it->uk < CZ_NCHAL && CZ_CHAL[it->uk].kind == CZK_COUNT && !cz_new204_item(it)) { *F = f; return it; }
                }
    return NULL;
}

int main(void) {
    static cz_profile_t p, q, cp;
    static char buf[32768];
    int f, s, c, k, fo;
    const cz_item_t *nw = NULL;                 // the first new-in-204 row of a counted challenge (PADDED GLOVES in the 204 table)
    for (int i = 0; !nw && i < CZ_NNEW204; i++) {
        nw = find(CZ_NEW204[i], &f, &s, &c, &k);
        if (nw && (!nw->uk || nw->uk >= CZ_NCHAL || CZ_CHAL[nw->uk].kind != CZK_COUNT)) nw = NULL;
    }
    if (!nw) { puts("no new-in-204 row in this table - nothing to check"); puts("all ok"); return 0; }
    CHECK(cz_new204_item(nw));
    const cz_chal_t *ch = &CZ_CHAL[nw->uk];
    CHECK(ch->kind == CZK_COUNT);
    const cz_item_t *old = find_old_count(&fo);
    CHECK(old != NULL);
    if (!old) return 1;

    // a 204 profile: big career counters, no fresh start yet -> the new item is locked, the old one open
    cz_defaults(&p);
    p.fs[f].cnt[ch->arg] = 1000;
    p.fs[fo].cnt[CZ_CHAL[old->uk].arg] = 100000;
    CHECK(!cz_unlocked(&p, nw));
    CHECK(cz_progress(&p, nw) == 0);
    CHECK(cz_unlocked(&p, old));

    // the item worn in a 204 file (it showed as unlocked there): loading puts the default back
    p.it[f][s][c] = (uint8_t)k;
    int n = cz_format(&p, buf, sizeof buf);
    CHECK(n > 0);
    CHECK(cz_parse(&q, buf));
    CHECK(q.it[f][s][c] == CZ_DEFAULT[f][s][c]);
    CHECK(q.fs[f].cnt[ch->arg] == 1000);

    // fresh start set up: still locked until n4 reaches the number
    p.flags |= CZF_N4;
    CHECK(!cz_unlocked(&p, nw));
    p.n4[f].cnt[ch->arg] = nw->un - 1;
    CHECK(!cz_unlocked(&p, nw));
    CHECK(cz_progress(&p, nw) == nw->un - 1);
    p.n4[f].cnt[ch->arg] = nw->un;
    CHECK(cz_unlocked(&p, nw));
    CHECK(cz_unlocked(&p, old));

    // n4 / l4 / the flag survive a save and a load, and the worn new item stays worn
    p.l4[f][CZK_WEEKS] = 7;
    p.n4[f].st[CZK_MATCHES] = 3;
    p.it[f][s][c] = (uint8_t)k;
    n = cz_format(&p, buf, sizeof buf);
    CHECK(strstr(buf, "flag n4 1") != NULL);
    CHECK(cz_parse(&q, buf));
    CHECK(q.flags & CZF_N4);
    CHECK(q.n4[f].cnt[ch->arg] == nw->un);
    CHECK(q.n4[f].st[CZK_MATCHES] == 3);
    CHECK(q.l4[f][CZK_WEEKS] == 7);
    CHECK(q.it[f][s][c] == (uint8_t)k);
    CHECK(cz_unlocked(&q, nw));

    // a copy with the fresh start raises n4; a copy without it does not
    cz_defaults(&p);
    p.flags |= CZF_N4;
    cz_defaults(&cp);
    cp.n4[f].cnt[ch->arg] = 9;
    CHECK(cz_copy_merge(&p, &cp) == 0);
    CHECK(p.n4[f].cnt[ch->arg] == 0);
    cp.flags |= CZF_N4;
    CHECK(cz_copy_merge(&p, &cp) == 1);
    CHECK(p.n4[f].cnt[ch->arg] == 9);

    // an older build's reader ignores the new lines (the same parser without them: a file of only n4 / l4 lines = defaults)
    CHECK(cz_parse(&q, "T2RCZ1\nn4 count wlf bogus 5\nl4 scar nokey 3\nn4 junk\n"));
    CHECK(!(q.flags & CZF_N4));

    int nnew = 0;
    for (int ff = 0; ff < CZ_NFAC; ff++)
        for (int ss = 0; ss < CZ_NSEX; ss++)
            for (int cc = 0; cc < CZ_NCAT; cc++)
                for (int i = 0; i < cz_count(ff, ss, cc); i++) nnew += cz_new204_item(cz_item(ff, ss, cc, i));
    printf("new-in-204 rows: %d (labels %d)\n", nnew, CZ_NNEW204);
    CHECK(nnew > 0);
    if (!fails) printf("all ok\n");
    return fails != 0;
}
