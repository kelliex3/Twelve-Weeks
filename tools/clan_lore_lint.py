"""Lint of the clan lore text (tools/clan_lore_text_*.py, clan_lore_maps.py): placeholders, gender-safe wording, banned phrases, duplicate
sentences, lengths.  python tools/clan_lore_lint.py [--all]  (exit 1 on errors; --all also prints the warnings)."""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clan_lore as L                                        # noqa: E402

VAR = re.compile(r"\{([A-Za-z0-9_]+)\}")
PERSON = set(L.PERSON_KEYS)
SYM = set(L.SYM_KEYS)
GENDER_HEAD = re.compile(r"\b(MOTHER|FATHER|MOTHER'S|FATHER'S|SON|SON'S|DAUGHTER|DAUGHTER'S|BROTHER|BROTHER'S|SISTER|SISTER'S|WIFE|WIFE'S|HUSBAND|HUSBAND'S|"
                         r"HIS|HER|HERS|HE|SHE|HIM|HIMSELF|HERSELF|BOY|GIRL|MAN|WOMAN|MAN'S|WOMAN'S|GRANDMOTHER|GRANDFATHER|MUM|MOM|DAD|PA|MA)\b")
PRON_BODY = re.compile(r"\b(he|she|his|her|hers|him|himself|herself|He|She|His|Her)\b")
BANNED = [("somehow", "filler"), ("in this world", "cliche"), ("a reminder", "cliche"), ("—", "em dash"), ("–", "en dash"), ("’", "curly quote"),
          ("“", "curly quote"), ("”", "curly quote"), (" against {need}", "ledger"), ("{sup}", "ledger")]
ITEM_DET = re.compile(r"(\{[A-DQ]\}'s|\{[A-DQ]_his\}|[Tt]he|[Aa]n?|[Hh]is|[Hh]er|[Tt]his|[Yy]our|[Oo]ur|[Mm]y) \{[A-DQ]_item\}")
SUBJ_PRES = re.compile(r"\{([A-DQ])_[Hh]e\} (?!(?:\{[A-DQ]_(?:is|was|has|does)\}|had|could|would|will|did|might|must|should|can|may|never|always|still|just|only|said|"
                       r"\w+ed\b))([a-z]+?)(s)\b")


def check(all_warn=False):
    err, warn = [], []
    sents = collections.defaultdict(list)
    for tid, (pool, sc, req, head, body) in L.REG.items():
        where = "%s [%s]" % (pool, head[:40])
        for t in (head, body):
            for v in VAR.findall(t):
                who, _, key = v.partition("_")
                if who in "ABCDQ" and len(who) == 1:
                    if key and key not in PERSON:
                        err.append("%s: unknown person key {%s}" % (where, v))
                elif v not in SYM:
                    err.append("%s: unknown placeholder {%s}" % (where, v))
            for b, why in BANNED:
                if b in t:
                    err.append("%s: %s (%r)" % (where, why, b))
        if sc not in ("*", "W", "S"):
            err.append("%s: bad scope %r" % (where, sc))
        for tok in req:
            if not L._req_ok((tok,), tok if tok in ("sib", "par", "chi", "spo", "lov", "fri", "men") else "sib", {"r": "adult"}, {"r": "adult"}, {"r": "adult"}, {"r": "adult"}) \
                    and tok not in ("kin", "love", "win", "loss") and not (tok[0] in "ABCD" and tok[1:] in ("kid", "adult", "elder", "nokid")):
                err.append("%s: bad req token %r" % (where, tok))
        if ITEM_DET.search(body):
            err.append("%s: {X_item} already has its article ('the harmonica'): %r" % (where, ITEM_DET.search(body).group(0)))
        if pool.startswith(("gone.missing", "gone.walkout", "atk.fall", "bite.hidden", "turned.", "mercy.", "fade.", "lone.")) and "{A}" not in body:
            err.append("%s: a death / disappearance row must name {A}" % where)
        if GENDER_HEAD.search(head.replace("{", " ").replace("}", " ")):
            err.append("%s: gendered headline" % where)
        if not head.isupper() and VAR.sub("", head).upper() != VAR.sub("", head):
            warn.append("%s: headline not in capitals" % where)
        if len(body) < 140 or len(body) > 900:
            warn.append("%s: body length %d" % (where, len(body)))
        m = SUBJ_PRES.search(body)
        if m and m.group(2) not in ("wa", "ha", "i", "doe", "thu", "a", "ye"):
            warn.append("%s: present-tense verb after a pronoun without a helper: %r" % (where, m.group(0)))
        if PRON_BODY.search(body):
            warn.append("%s: literal pronoun (must not be A-D): %s" % (where, ", ".join(sorted(set(PRON_BODY.findall(body))))))
        for s in re.split(r"(?<=[.!?])\s+", body):
            k = re.sub(r"\{[^}]+\}", "X", s).strip().lower()
            if len(k) > 25:
                sents[k].append(where)
    for k, v in sents.items():
        if len(v) > 1:
            err.append("duplicate sentence in %d rows: %r (%s)" % (len(v), k[:80], "; ".join(v[:3])))
    return err, warn


def counts():
    c = collections.Counter()
    for tid, (pool, sc, req, head, body) in L.REG.items():
        c[pool] += 1
    return c


if __name__ == "__main__":
    e, w = check()
    for x in e:
        print("ERROR", x)
    if "--all" in sys.argv:
        for x in w:
            print("WARN", x)
    print("%d templates, %d errors, %d warnings" % (len(L.REG), len(e), len(w)))
    sys.exit(1 if e else 0)
