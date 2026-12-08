"""Clan Lore (the clan journal, version 2): the camp's people are bound to each other and their story is told through those bonds.

Why: the A-Life and chronicle rows read as unconnected filler ("A thin supper: 0 against 59"), the same shapes every day, and the deaths had no weight.
Design: re/clan-lore-1208/SPEC.md (format, placeholders, canon) and POOLS.md (pools, triggers).  Text: clan_lore_text_death.py, clan_lore_text_grief.py,
clan_lore_text_life.py, clan_lore_maps.py (English only for now: a Polish reader gets the English text).

What it does each clan day (clan_story.on_day calls on_day() after the diary is written; switch T2R_CLAN_LORE, default on: when on, the A-Life and the
chronicle / saga / arc rows are not written):
  * the bonds: everybody in camp gets a persona (where they came from, the thing they always carry) and one or two bonds (family from clan_story's kin
    link, spouses, lovers, old friends, a teacher); bonds grow (lovers meet, marry);
  * every death of the day is TOLD (the diary's death row for that person is dropped): through the person bound to the dead.  A death on the road
    (cause lost / walkout) is a thread over days: missing, the search, the finding at a real spot of the map where it happened, the burial.  A bite,
    the spores, a mercy, a sickness, hunger, the attack on camp: told the same day.  Then the one left behind gets a grief thread over ~three weeks,
    and when the clan raids that map again, they go to the spot;
  * a newcomer may be looking for somebody (a seeker thread, answered on a later raid);
  * a raid row on a notable day (first time on a map, a map's own scene, many kills, many downs), a week beat on the first day of a week, the
    first page on day 0 (the camp's origin, landing on the twelve weeks).
It never changes a number or a person's state.  Deterministic: crc32 of (seed, run, day, salt); no random module (the Rust port mirrors it).

No repeats: a template is used at most once per run.  Across runs nothing is stored: the pools are sized so a second run rarely meets a line of the
first (a pool used k times a run out of N lines overlaps about k*k/N lines between two runs; pools are kept at ~10x their use).
"""
import json
import os
import re
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clan                                                  # noqa: E402
import clan_story_data as D                                  # noqa: E402
import clan_lore_text_death as TD                            # noqa: E402
import clan_lore_text_grief as TG                            # noqa: E402
import clan_lore_text_life as TL                             # noqa: E402
import clan_lore_maps as TM                                  # noqa: E402

STATE_V = 1
MAX_THREAD_ROWS = 2              # thread rows per clan day (deaths of the day are always told, beyond this cap)
LIFE_P = 55                      # % of quiet days that get a living-bond scene
RAID_P = 40                      # % of plain raid days that get a raid row (notable ones always do)
SEEK_P = 30                      # % of adult newcomers who come looking for somebody
DOOM_P = 70                      # % of days on which the lore marks a bound adult: if the clan rules kill somebody the next day (not in an attack), it is them, on the road
OWE_P = 25                       # % of raids with many downs that are told as a life owed
MAX_DEATH_ROWS = 2               # deaths told one by one in a day; more (a massacre) stay with the diary's summary line
SEEK_MAX = 6                     # seekers per run (one open at a time)
GRIEF_MAX = 3                    # grief threads open at once; a death past that is mourned in the death row only
FIRST_MAX = 5                    # "first time on this map" rows per run
GRIEF_STEPS = (("grief.numb", 2), ("grief.item", 6), ("grief.ritual", 10), ("grief.vow", 14), ("grief.end", 20))
CAUSE_FOUND = {   # cause -> [(found condition, weight)]: what the searcher finds
    "lost": [("inf", 34), ("turned", 24), ("enemy", 20), ("fall", 11), ("none", 11)],
    "walkout": [("old", 30), ("turned", 24), ("inf", 20), ("none", 15), ("fall", 11)],
    "atk": [("enemy", 45), ("inf", 25), ("turned", 20), ("none", 10)],
}
# The 2013 rules kill in batches (an attack, an outbreak), so most deaths are attack / illness ones.  Some of them are told as another story
# of the same death (never a different number): taken in the attack and found days later, walked out into the night in the fever or hunger,
# a bite hidden until the fever.  Only for a bound adult, at most one such story started a day, while fewer than STORY_GONE_MAX are open.
STORY_P = {"attack": [("atk", 30)], "illness": [("walkout", 25), ("bite", 20)], "starved": [("walkout", 35)]}
STORY_GONE_MAX = 2
BITE_COVER = ("", "fever", "flu", "infected_wound")   # named illnesses a hidden bite can pass for (dysentery, a broken leg... cannot)
SHORT_MAX = 14                   # hunger rows per run (days the clan brought home less than it needs)
SHORT_P = (100, 70, 50)          # % chance of a hunger row on the 1st short day / the 2nd-3rd in a row / the 4th and later
SHORT_KID_P = 30                 # % of hunger rows told through an adult and a child, when the camp has such a pair
WOUND_P = 50                     # % of adult sickness / hunger deaths on a day whose raid was lost and came home short that are told as a raid wound left untreated (fade.wound)
JOB_FALLBACK = {"medic": ("the medic", "the healer"), "cook": ("the cook", "the cook")}   # {medic} / {cook} when the camp has nobody in that job
REL_ORDER = ("par", "chi", "spo", "lov", "sib", "gpa", "gch", "fri", "men", "stu")


def enabled():
    v = os.environ.get("T2R_CLAN_LORE")
    if v is not None:
        return v.strip().lower() not in ("0", "off", "false", "no")
    try:
        with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "clan_lore.txt"), encoding="utf-8") as f:
            w = (f.read().split() or ["1"])[0].lower()
            return w not in ("0", "off", "false", "no")
    except OSError:
        return True


def _h(*parts):
    return zlib.crc32("|".join(str(x) for x in parts).encode("utf-8")) & 0xFFFFFFFF


def _pct(*parts):
    return _h(*parts) % 100


def _wpick(weights, *parts):
    tot = sum(w for _, w in weights)
    x = _h(*parts) % tot
    for k, w in weights:
        if x < w:
            return k
        x -= w
    return weights[-1][0]


# ------------------------------------------------------------------ the template registry
def _tid(pool, body):
    return "%s~%08x" % (pool, zlib.crc32(body.encode("utf-8")) & 0xFFFFFFFF)


REG = {}          # template id -> (pool, scope, req tokens, headline, body)
POOLS = {}        # pool -> [template ids]


def _add(pool, rows):
    for row in rows:
        sc, req, head, body = row
        i = _tid(pool, body)
        if i in REG:
            continue                                        # (an exact duplicate row is kept once)
        REG[i] = (pool, sc, tuple(req.split()), head, body)
        POOLS.setdefault(pool, []).append(i)


# Wave-2 text: more rows for the pools a full run spends most (POOLS like the others; MAPRAID {map name: [raid rows]}, PAST {origin id: [rows]})
W2 = ("clan_lore_text_w2atk", "clan_lore_text_w2raid", "clan_lore_text_w2owe", "clan_lore_text_w2maps", "clan_lore_text_w2life",
      "clan_lore_text_w2past", "clan_lore_text_w2grief", "clan_lore_text_w2seek",
      "clan_lore_text_w3atk", "clan_lore_text_w3raid", "clan_lore_text_w3grief", "clan_lore_text_w3seek",
      "clan_lore_text_w3gone", "clan_lore_text_w4short", "clan_lore_text_w4hunger", "clan_lore_text_w4starve",
      "clan_lore_text_w4kid", "clan_lore_text_w5new")
_W2M = []
for _n in W2:
    try:
        _W2M.append(__import__(_n))
    except ModuleNotFoundError as _e:                       # (a wave-2 file not written yet; any other error in one is a real error)
        if _e.name != _n:
            raise
for _m in (TD, TG, TL, TM) + tuple(_W2M):
    for _p, _rows in getattr(_m, "POOLS", {}).items():
        _add(_p, _rows)
    for _o, _rows in getattr(_m, "PAST", {}).items():
        _add("past." + _o, _rows)
MAPS = {}
for _name, _md in TM.MAPS.items():
    MAPS[_name] = _md
    _add("map.%s.raid" % _name, _md.get("raid", []))
    for _m in _W2M:
        _add("map.%s.raid" % _name, getattr(_m, "MAPRAID", {}).get(_name, []))
    for _cond, _rows in (_md.get("found") or {}).items():
        _add("map.%s.found.%s" % (_name, _cond), _rows)
ORIGINS = list(TL.ORIGINS)
ITEMS = list(TL.ITEMS)


# ------------------------------------------------------------------ people
def stage(p):
    r = p.get("r")
    return "kid" if r == "kid" else "elder" if r == "elder" else "adult"


def _by_id(st, i):
    for p in st["people"]:
        if p["i"] == i:
            return p
    return None


def _dead_by_id(st, i):
    for d in st["dead"]:
        if d.get("i") == i:
            return d
    return None


def fk(st):
    return "S" if st["fac"] == clan.SERAPHITES else "W"


# bonds: lo["b"] = {"<lo>-<hi>": [type, a, b]}; for "par" / "gpa" / "men" a is the elder side (parent, grandparent, teacher)
def _bkey(a, b):
    return "%d-%d" % (min(a, b), max(a, b))


def bond(lo, a, b):
    """(rel of a to b, rel of b to a) as req tokens, or None."""
    x = lo["b"].get(_bkey(a, b))
    if not x:
        return None
    t, hi = x[0], x[1]
    if t in ("par", "gpa", "men"):
        rev = {"par": "chi", "gpa": "gch", "men": "stu"}[t]
        return (t, rev) if a == hi else (rev, t)
    return t, t


def bonds_of(lo, i):
    out = []
    for k, x in lo["b"].items():
        a, b = (int(v) for v in k.split("-"))
        if i in (a, b):
            out.append(b if a == i else a)
    return out


REL_WORD = {   # rel -> (male, female, neutral)
    "par": ("father", "mother", "parent"), "chi": ("son", "daughter", "child"), "sib": ("brother", "sister", "sibling"),
    "spo": ("husband", "wife", "spouse"), "lov": ("partner", "partner", "partner"), "fri": ("oldest friend", "oldest friend", "oldest friend"),
    "gpa": ("grandfather", "grandmother", "grandparent"), "gch": ("grandson", "granddaughter", "grandchild"),
    "men": ("teacher", "teacher", "teacher"), "stu": ("student", "student", "student"),
}


def rel_word(rel, g):
    w = REL_WORD.get(rel, ("friend", "friend", "friend"))
    return w[0] if g == "m" else w[1] if g == "f" else w[2]


def _req_ok(req, ra, A, B, C, D_):
    """req tokens of a template vs the relation ra (A to B) and the people."""
    for t in req:
        if t in ("sib", "par", "chi", "spo", "lov", "fri", "men"):
            if ra != t:
                return False
        elif t == "kin":
            if ra not in ("sib", "par", "chi", "gpa", "gch"):
                return False
        elif t == "love":
            if ra not in ("spo", "lov"):
                return False
        elif t in ("C", "D"):
            if (C if t == "C" else D_) is None:
                return False
        elif t[0] in "ABCD" and len(t) > 1:
            who = {"A": A, "B": B, "C": C, "D": D_}[t[0]]
            if who is None:
                return False
            s = t[1:]
            if s == "nokid":
                if stage(who) == "kid":
                    return False
            elif s in ("kid", "adult", "elder"):
                if stage(who) != s:
                    return False
            else:
                return False
        elif t in ("win", "loss", "W", "S"):
            continue                                        # (checked by the caller)
        else:
            return False
    return True


# ------------------------------------------------------------------ state
def lo_state(st):
    lo = st.get("lo")
    if not isinstance(lo, dict) or lo.get("v") != STATE_V:
        lo = {"v": STATE_V, "c": {}, "b": {}, "t": [], "u": [], "tn": 0, "ns": 0, "mlog": [], "dm": {}, "q": {}, "mem": []}
        st["lo"] = lo
    return lo


def _seed(st):
    return "%s:%s" % (st.get("seed", ""), st.get("run", 1))


def _persona(st, lo, p):
    c = lo["c"].get(str(p["i"]))
    if c is not None:
        return c
    f = fk(st)
    taken_o = {v["o"] for v in lo["c"].values()}
    oi = [i for i, o in enumerate(ORIGINS) if o[1] in ("*", f) and i not in taken_o] or [i for i, o in enumerate(ORIGINS) if o[1] in ("*", f)]
    taken = {v["it"] for v in lo["c"].values()}
    ii = [i for i, it in enumerate(ITEMS) if it[0] in ("*", f) and i not in taken] or [i for i, it in enumerate(ITEMS) if it[0] in ("*", f)]
    c = {"o": oi[_h(_seed(st), "origin", p["i"], p["n"]) % len(oi)], "it": ii[_h(_seed(st), "item", p["i"], p["n"]) % len(ii)]}
    lo["c"][str(p["i"])] = c
    return c


def _ensure_bonds(st, lo, day):
    """Every living person gets a persona and, when possible, a bond.  Kin comes from clan_story's link (k); adults pair as spouses / lovers / old
    friends; a kid with no family gets a teacher."""
    for p in st["people"]:
        _persona(st, lo, p)
    for p in st["people"]:                                  # clan_story's kin link
        q = _by_id(st, p.get("k") or 0)
        if q is None or _bkey(p["i"], q["i"]) in lo["b"]:
            continue
        sp, sq = stage(p), stage(q)
        rank = {"kid": 0, "adult": 1, "elder": 2}
        if sp == sq:
            lo["b"][_bkey(p["i"], q["i"])] = ["sib", 0]
        elif abs(rank[sp] - rank[sq]) == 2:
            lo["b"][_bkey(p["i"], q["i"])] = ["gpa", p["i"] if rank[sp] > rank[sq] else q["i"]]
        else:
            lo["b"][_bkey(p["i"], q["i"])] = ["par", p["i"] if rank[sp] > rank[sq] else q["i"]]
        if sp != "kid" or sq != "kid":
            q["l"] = p.get("l", q.get("l"))
    free = [p for p in st["people"] if not bonds_of(lo, p["i"])]
    free.sort(key=lambda p: _h(_seed(st), "free", day, p["i"]))
    used = set()
    for p in free:
        if p["i"] in used:
            continue
        if stage(p) == "kid":
            tutors = sorted([q for q in st["people"] if stage(q) != "kid" and q["i"] != p["i"] and len(bonds_of(lo, q["i"])) < 2],
                            key=lambda q: _h(_seed(st), "tutor", p["i"], q["i"]))
            if tutors:
                lo["b"][_bkey(p["i"], tutors[0]["i"])] = ["men", tutors[0]["i"]]
                used.add(p["i"])
            continue
        mates = [q for q in free if q["i"] != p["i"] and q["i"] not in used and stage(q) != "kid"]
        if not mates:                                       # nobody free: an old friend among those with room for one more bond
            room = sorted([q for q in st["people"] if q["i"] != p["i"] and stage(q) != "kid" and len(bonds_of(lo, q["i"])) < 2],
                          key=lambda q: _h(_seed(st), "fr", p["i"], q["i"]))
            if room:
                lo["b"][_bkey(p["i"], room[0]["i"])] = ["fri", 0]
                used.add(p["i"])
            continue
        q = mates[0]
        x = _pct(_seed(st), "bt", p["i"], q["i"])
        t = "spo" if x < 30 else "lov" if x < 45 else "fri"
        lo["b"][_bkey(p["i"], q["i"])] = [t, 0]
        if t == "spo":
            q["l"] = p.get("l", q.get("l"))
        used.update((p["i"], q["i"]))


# ------------------------------------------------------------------ template choice (once per run)
class _Day:
    def __init__(self, c, tid, st, newc, r):
        self.c, self.tid, self.st, self.newc, self.r = c, tid, st, newc, r or {}
        self.lo = lo_state(st)
        self.day = int(newc.get("day", st.get("day", 0)) if newc else st.get("day", 0))
        self.f = fk(st)
        self.used = set(self.lo["u"])
        m = self.r.get("match") if isinstance(self.r, dict) else None
        self.match = m if isinstance(m, dict) and m.get("map") else None
        self.map = map_key(self.match["map"]) if self.match else None
        self.rows = []
        self.today = []

    # -- pick a template of a pool for these people; None = the pool is spent for them
    def pick(self, pool, A=None, B=None, C=None, D_=None, ra=None, extra=(), salt=""):
        ids = POOLS.get(pool) or []
        cand = []
        for i in ids:
            _p, sc, req, _hd, body = REG[i]
            if i in self.used or sc not in ("*", self.f):
                continue
            if any(t in ("win", "loss") for t in req):
                win = bool((self.match or {}).get("win"))
                if ("win" in req and not win) or ("loss" in req and win):
                    continue
            if not _req_ok(req, ra, A, B, C, D_):
                continue
            if not _fits(body, A, B, C, D_, extra):
                continue
            cand.append(i)
        if not cand:
            return None
        i = cand[_h(_seed(self.st), "pick", pool, self.day, salt, len(self.rows)) % len(cand)]
        self.used.add(i)
        self.lo["u"].append(i)
        return i

    def job(self, role, ppl):
        """The name of a living adult with this job who is not one of the row's people; the fallback words when the camp has none."""
        names = {v.get("n") for v in ppl.values() if v}
        for p in sorted(self.st["people"], key=lambda q: str(q.get("i"))):
            if p.get("r") == role and stage(p) != "kid" and p.get("n") not in names:
                return p["n"]
        return JOB_FALLBACK[role][1 if self.f == "S" else 0]

    def emit(self, i, ppl, sym, kind="lore", mood="calm", thread=None, step=None, rel=None):
        _p, _sc, _req, head, body = REG[i]
        for role in ("medic", "cook"):
            if "{%s}" % role in head + body or "{%s}" % role.capitalize() in head + body:
                w = self.job(role, ppl)
                sym = dict(sym)
                sym[role], sym[role.capitalize()] = w, w[:1].upper() + w[1:]
        hd, bd = render(head, ppl, sym, rel).upper(), render(body, ppl, sym, rel)     # (a headline may use placeholders: "{B_rel}" -> "SISTER")
        text = "DAY %d: %s. %s" % (self.day, hd, bd)
        self.today.append({"lid": "lo/" + i, "head": hd, "body": bd, "pool": REG[i][0]})
        params = {"p": {k: [v["n"], v.get("g", "n"), v.get("r", "")] for k, v in ppl.items() if v}, "s": sym}
        if rel:
            params["rel"] = list(rel)
        if thread:
            params["a"], params["n"] = thread, step
        names = [ppl[k]["n"] for k in "ABCD" if ppl.get(k) and not ppl[k].get("_dead")]
        self.rows.append({"kind": "lore", "mood": mood, "text": text, "names": names, "lid": "lo/" + i, "params": params,
                          "style": "lore_" + REG[i][0].split(".")[0]})
        return True


_VAR = re.compile(r"\{([A-Za-z0-9_]+)\}")
PRON = {"m": {"he": "he", "him": "him", "his": "his", "hers": "his", "himself": "himself", "is": "is", "was": "was", "has": "has", "does": "does", "s": "s", "es": "es"},
        "f": {"he": "she", "him": "her", "his": "her", "hers": "hers", "himself": "herself", "is": "is", "was": "was", "has": "has", "does": "does", "s": "s", "es": "es"},
        "n": {"he": "they", "him": "them", "his": "their", "hers": "theirs", "himself": "themself", "is": "are", "was": "were", "has": "have", "does": "do", "s": "", "es": ""}}
PERSON_KEYS = ("he", "him", "his", "hers", "himself", "is", "was", "has", "does", "s", "es", "He", "His", "Him", "rel", "item", "itema", "from", "role")
SYM_KEYS = ("map", "Map", "site", "site2", "map0", "Map0", "site0", "enemy", "enemy1", "camp", "leader", "trucks", "truck", "Trucks", "Truck", "k", "dn", "n", "day", "week", "nd",
            "medic", "Medic", "cook", "Cook")


def _fits(body, A, B, C, D_, extra):
    """The template only uses people the caller has (A..D, Q) and symbols the caller can fill."""
    have = {"A": A, "B": B, "C": C, "D": D_}
    for v in _VAR.findall(body):
        who = v.split("_")[0]
        if who in have:
            if have[who] is None:
                return False
            continue
        if who == "Q":
            if "Q" not in extra:
                return False
            continue
        if v in ("map", "Map", "site", "site2") and "map" not in extra:
            return False
        if v in ("map0", "Map0", "site0") and "map0" not in extra:
            return False
        if v in ("k", "dn") and v not in extra:
            return False
        if v == "nd" and "nd" not in extra:
            return False
    return True


def render(t, ppl, sym, rel=None):
    def one(m):
        v = m.group(1)
        if v in sym:
            return str(sym[v])
        who, _, key = v.partition("_")
        p = ppl.get(who)
        if p is None:
            return m.group(0)
        if not key:
            return p["n"]
        g = p.get("g") if p.get("g") in PRON else "n"
        if key in PRON[g]:
            return PRON[g][key]
        if key in ("He", "His", "Him"):
            w = PRON[g][key.lower()]
            return w[:1].upper() + w[1:]
        if key == "rel":
            r = (rel or {}).get(who)
            return rel_word(r, g) if r else "friend"
        if key in ("item", "itema", "from", "role"):
            return str(p.get(key, ""))
        return m.group(0)
    out = _VAR.sub(one, t)
    return out[:1].upper() + out[1:] if out else out


def map_key(name):
    n = re.sub(r"\s*\(Part I\)\s*$", "", str(name or "")).strip()
    return {"Plaza": "Financial Plaza"}.get(n, n)


def map_text(name):
    md = MAPS.get(name) or {}
    art = md.get("art", "the" if name not in ("Hillside", "Downtown", "Houses", "Suburbs", "Jackson Suburbs", "Capitol Hill Shops", "Financial Plaza") else "")
    return ("%s %s" % (art, name)).strip()


def map_sites(name):
    md = MAPS.get(name) or {}
    return list(md.get("sites") or ["the main hall", "the back stairs", "the loading door", "the roof", "the yard", "the cellar"])


# ------------------------------------------------------------------ people dicts for rendering
def _pp(d, st, lo, p, dead=False):
    """A render dict of a living person p (or a dead record)."""
    if p is None:
        return None
    c = lo["c"].get(str(p.get("i")))
    if c is None and not dead:
        c = _persona(st, lo, p)
    out = {"n": p["n"], "g": p.get("g") if p.get("g") in PRON else "n", "r": p.get("r", ""), "i": p.get("i")}
    if c:
        o = ORIGINS[c["o"] % len(ORIGINS)]
        it = ITEMS[c["it"] % len(ITEMS)]
        out.update({"from": o[2], "item": it[2], "itema": it[1], "o": o[0]})
    else:
        out.update({"from": "somewhere down the coast", "item": "the knife", "itema": "a folding knife", "o": ""})
    role = D.ROLES.get(p.get("r"), (p.get("r", "scavenger"),) * 2)[1 if fk(st) == "S" else 0]
    out["role"] = ("a " if role[:1] not in "aeiou" else "an ") + role if p.get("r") not in ("medic", "cook") else "the " + role
    if dead:
        out["_dead"] = True
    return out


def _sym_base(d):
    f = d.f
    s = {"enemy": "Scars" if f == "W" else "Wolves", "enemy1": "a Scar" if f == "W" else "a Wolf", "camp": "the FOB" if f == "W" else "the village",
         "leader": "Isaac" if f == "W" else "the Elders", "n": len(d.st["people"]) + 1, "day": d.day, "week": clan.week_day(d.day)[0],
         "trucks": "trucks" if f == "W" else "boats", "truck": "truck" if f == "W" else "boat",       # the crew's own transport (Seraphites never use trucks)
         "Trucks": "Trucks" if f == "W" else "Boats", "Truck": "Truck" if f == "W" else "Boat"}
    return s


def _sym_map(d, s, name, key="", salt=""):
    sites = map_sites(name)
    a = _h(_seed(d.st), "site", name, d.day, salt) % len(sites)
    b = (a + 1 + _h(_seed(d.st), "site2", name, d.day, salt) % max(1, len(sites) - 1)) % len(sites)
    mt = map_text(name)
    if key == "0":
        s.update({"map0": mt, "Map0": mt[:1].upper() + mt[1:], "site0": sites[a]})
    else:
        s.update({"map": mt, "Map": mt[:1].upper() + mt[1:], "site": sites[a], "site2": sites[b]})
    return s


NUMW = ["no", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine", "ten", "eleven", "twelve"]


def _nd(n):
    n = max(1, int(n))
    return ("%s days" % NUMW[n]) if 1 < n < len(NUMW) else "a day" if n == 1 else "%d days" % n


# ------------------------------------------------------------------ the day
def on_new_run(c, tid, st):
    """Day 0: personas, bonds and the first page.  Returns the feed rows (they replace clan_story's founding row)."""
    d = _Day(c, tid, st, {"day": 0}, {})
    _ensure_bonds(st, d.lo, 0)
    ppl = st["people"]
    pair = None
    for p in ppl:
        for q in bonds_of(d.lo, p["i"]):
            Q = _by_id(st, q)
            if Q is not None and stage(p) != "kid":
                pair = (p, Q)
                break
        if pair:
            break
    A, B = pair if pair else (ppl[0], ppl[1] if len(ppl) > 1 else None)
    C = next((p for p in ppl if p not in (A, B)), None)
    ra = (bond(d.lo, A["i"], B["i"]) or (None, None))[0] if B else None
    i = d.pick("pro.open", A, B, C, ra=ra)
    if i:
        rel = {"A": ra, "B": (bond(d.lo, A["i"], B["i"]) or (None, None))[1]} if B else None
        d.emit(i, {"A": _pp(d, st, d.lo, A), "B": _pp(d, st, d.lo, B), "C": _pp(d, st, d.lo, C)}, _sym_base(d), mood="hopeful", rel=rel)
    d.lo["today"] = {"d": 0, "told": [], "rows": d.today}
    return d.rows


def on_day(c, tid, st, newc, r, msgs):
    """The lore rows of the clan day, and the diary rows they replace.  Returns (kept diary rows, lore rows)."""
    d = _Day(c, tid, st, newc, r)
    lo = d.lo
    _ensure_bonds(st, lo, d.day)
    if d.match:
        lo["mlog"] = (lo["mlog"] + [[d.day, d.map]])[-12:]
    d.hs_prev = int(lo.get("hs", 0))
    sup, need = d.r.get("supplies"), d.r.get("needed")
    lo["hs"] = d.hs_prev + 1 if isinstance(sup, int) and isinstance(need, int) and sup < need else 0
    told = set()
    died = [x for x in st["dead"] if x.get("d") == d.day]
    died.sort(key=lambda x: (0 if _bound(d, x.get("i"))[0] is not None else 1, _h(_seed(st), "dorder", x["n"])))
    for x in died[:MAX_DEATH_ROWS]:
        if _tell_death(d, x):
            told.add(x["n"])
    nth = _advance_threads(d)
    _week_beat(d)
    _short_row(d)
    _joins(d, msgs)
    _raid_row(d)
    if nth < MAX_THREAD_ROWS and not told:
        _life_row(d)
    _mark_doom(d)
    lo["today"] = {"d": d.day, "told": sorted(told), "rows": d.today}
    keep = []
    untold = {x["n"] for x in died} - told
    for m in msgs:
        k = str(m.get("kind") or "")
        if k == "death_attack_many" and untold:
            keep.append(m)                                  # a massacre: the diary's count of the dead stays, the lore told the first of them
            continue
        if k.startswith("death_") and set(m.get("names") or []) & told:
            continue                                        # the lore tells this death
        if k in ("grief", "grief_mercy", "guilt", "hope_after"):
            continue                                        # the lore's grief threads replace the generic mourning lines
        if k == "founding":
            continue
        keep.append(m)
    return keep, d.rows


# ---- deaths
def _mark_doom(d):
    """The road takes people: on some days the lore marks one bound, healthy adult (clan_story._kill_pick takes a marked person first when the clan rules
    kill somebody the next day outside an attack, and the death's cause becomes "lost" or "walkout").  The mark lasts one day.  Never changes a number."""
    ch = d.st.setdefault("ch", {})
    doom = ch.setdefault("doom", {})
    for k in [k for k, v in doom.items() if v in ("lost", "walkout")]:
        doom.pop(k, None)
    if _pct(_seed(d.st), "doom", d.day) >= DOOM_P:
        return
    cand = [p for p in d.st["people"] if stage(p) == "adult" and p.get("s") == "h" and bonds_of(d.lo, p["i"])]
    if not cand:
        return
    p = sorted(cand, key=lambda q: _h(_seed(d.st), "doomp", d.day, q["i"]))[0]
    doom[str(p["i"])] = "walkout" if d.st.get("morale", 50) <= 30 and _pct(_seed(d.st), "walk", d.day) < 40 else "lost"


def _bound(d, i):
    """The living person most bound to id i, and (rel of i to them, rel of them to i)."""
    best = None
    for q in bonds_of(d.lo, i):
        p = _by_id(d.st, q)
        if p is None:
            continue
        rel = bond(d.lo, i, q)
        rank = REL_ORDER.index(rel[0]) if rel[0] in REL_ORDER else 99
        if best is None or rank < best[0]:
            best = (rank, p, rel)
    return (best[1], best[2]) if best else (None, None)


def _witness(d, exclude=()):
    ppl = [p for p in d.st["people"] if p["i"] not in exclude and stage(p) != "kid"]
    if not ppl:
        return None
    return sorted(ppl, key=lambda p: _h(_seed(d.st), "wit", d.day, p["i"]))[0]


def _new_thread(d, kind, A, B, rel, v=None):
    d.lo["tn"] += 1
    t = {"id": "L%d" % d.lo["tn"], "k": kind, "s": 0, "due": d.day, "A": A["i"], "An": A["n"], "Ag": A.get("g", "n"), "Ar": A.get("r", ""),
         "B": B["i"] if B else 0, "rel": list(rel) if rel else None, "v": v or {}, "d0": d.day}
    d.lo["t"].append(t)
    return t


def _dead_pp(d, x):
    p = {"i": x.get("i"), "n": x["n"], "g": x.get("g", "n"), "r": x.get("r", "")}
    return _pp(d, d.st, d.lo, p, dead=True)


def _story_cause(d, x, B):
    """The story this death is told as (see STORY_P); the death's own cause when none."""
    cause = x.get("c")
    if B is None or stage(B) == "kid" or stage(x) != "adult" or d.lo.get("sd") == d.day:
        return cause
    if sum(1 for t in d.lo["t"] if t["k"] == "gone" and not t.get("done")) >= STORY_GONE_MAX:
        return cause
    roll, acc = _pct(_seed(d.st), "story", x["n"], d.day), 0
    for sc, p in STORY_P.get(cause, ()):
        acc += p
        if roll < acc:
            if sc == "bite" and (d.lo.get("hs", 0) >= 2 or (x.get("il") or "") not in BITE_COVER):
                return cause                                # (starving camp, or the diary named a sickness a bite cannot pass for)
            d.lo["sd"] = d.day
            return sc
    return cause


def _tell_death(d, x):
    cause = x.get("c")
    if cause in ("suicide",):
        return False                                        # left to the diary's own restrained lines
    A = _dead_pp(d, x)
    B, rel = _bound(d, x.get("i"))
    cause = _story_cause(d, x, B)
    if (cause == x.get("c") and cause in ("illness", "starved") and d.match and not d.match.get("win") and int(d.lo.get("hs", 0)) >= 1 and stage(x) == "adult"
            and _pct(_seed(d.st), "wound", x["n"], d.day) < WOUND_P):
        cause = "wound"                                     # today's raid came home short: hurt out there, and nothing here to treat it
    s = _sym_base(d)
    lone_pool = {"lost": "lone.lost", "walkout": "lone.walkout", "attack": "lone.attack", "bite": "lone.bite", "bite_kin": "lone.bite",
                 "turned": "lone.bite", "mercy": "lone.ill", "illness": "lone.ill", "starved": "lone.starve", "wound": "lone.wound"}.get(cause)
    kid = stage(A) == "kid"
    if kid and cause in ("illness", "starved", "mercy"):
        lone_pool = "lone.kid"                              # an orphan: the camp tells it
    if B is not None and cause in ("bite", "bite_kin", "turned", "mercy", "lost", "walkout") and stage(B) == "kid":     # (a child never ends a life nor searches the roads)
        alt = [q for q in (_by_id(d.st, j) for j in bonds_of(d.lo, x.get("i"))) if q is not None and stage(q) != "kid"]
        B, rel = (alt[0], bond(d.lo, x.get("i"), alt[0]["i"])) if alt else (None, None)
    if d.match:
        _sym_map(d, s, d.map)
    if B is None:
        C = _witness(d)
        if not lone_pool or C is None:
            return False
        extra = ("map",) if d.match else ()
        i = d.pick(lone_pool, A, None, _pp(d, d.st, d.lo, C), extra=extra, salt=x["n"])
        if not i and cause == "wound":                      # (no wound row left: told as the sickness / hunger it was)
            cause = x.get("c")
            i = d.pick("lone.ill" if cause == "illness" else "lone.starve", A, None, _pp(d, d.st, d.lo, C), extra=extra, salt=x["n"])
        if not i:
            return False
        _remember(d, x, cause, d.map if cause == "wound" else None)
        return d.emit(i, {"A": A, "C": _pp(d, d.st, d.lo, C)}, s, mood="grieving")
    Bp = _pp(d, d.st, d.lo, B)
    relmap = {"A": rel[0], "B": rel[1]}
    ppl = {"A": A, "B": Bp}
    if cause in ("lost", "walkout", "atk") and not kid:
        if not d.match and d.lo["mlog"]:
            _sym_map(d, s, d.lo["mlog"][-1][1])
        mname = d.map or (d.lo["mlog"][-1][1] if d.lo["mlog"] else "Hillside")
        pool = {"walkout": "gone.walkout", "atk": "gone.missing.atk"}.get(cause, "gone.missing")
        i = d.pick(pool, A, Bp, ra=rel[0], extra=("map",), salt=x["n"])
        if not i and cause == "atk":                        # (no row left for this pair: told as a death at the wall)
            return _tell_plain(d, x, A, B, Bp, rel, relmap, ppl, s, "attack", kid)
        if not i:
            return False
        th = _new_thread(d, "gone", {"i": x.get("i"), "n": x["n"], "g": x.get("g", "n"), "r": x.get("r", "")}, B, rel,
                         {"map0": mname, "cause": cause, "cond": _wpick(CAUSE_FOUND[cause], _seed(d.st), "cond", x["n"], d.day)})
        th["s"], th["due"] = 1, d.day + 1 + _h(_seed(d.st), "srch", x["n"]) % 2
        _remember(d, x, cause, mname)
        return d.emit(i, ppl, s, mood="afraid", thread=th["id"], step=0, rel=relmap)
    if cause in ("bite", "bite_kin"):
        prev = [m for m in d.lo["mlog"] if m[0] < d.day][-3:] or d.lo["mlog"][-1:]
        if prev:
            pm = prev[_h(_seed(d.st), "bitemap", x["n"]) % len(prev)]
            _sym_map(d, s, pm[1], key="0")
            s["nd"] = _nd(d.day - pm[0])
        th = _new_thread(d, "bite", {"i": x.get("i"), "n": x["n"], "g": x.get("g", "n"), "r": x.get("r", "")}, B, rel, {"map0": (prev and pm[1]) or ""})
        ex = ("map0", "nd") if prev else ()
        i1 = d.pick("bite.hidden", A, Bp, ra=rel[0], extra=ex, salt=x["n"])
        i2 = d.pick("bite.end", A, Bp, ra=rel[0], extra=ex, salt=x["n"])
        if not (i1 or i2):
            return False
        if i1:
            d.emit(i1, ppl, s, mood="afraid", thread=th["id"], step=0, rel=relmap)
        if i2:
            d.emit(i2, ppl, s, mood="grieving", thread=th["id"], step=1, rel=relmap)
        _remember(d, x, cause, (prev and pm[1]) or None)
        _start_grief(d, x, B, rel, (prev and pm[1]) or None)
        return True
    return _tell_plain(d, x, A, B, Bp, rel, relmap, ppl, s, cause, kid)


def _tell_plain(d, x, A, B, Bp, rel, relmap, ppl, s, cause, kid):
    pool = {"turned": "turned.end", "mercy": "mercy.end", "attack": "atk.fall", "wound": "fade.wound",
            "illness": "fade.ill.kid" if kid else "fade.elder" if stage(A) == "elder" else "fade.hungry" if d.lo.get("hs", 0) >= 2 else "fade.ill",
            "starved": "fade.starve.kid" if kid else "fade.elder" if stage(A) == "elder" else "fade.starve"}.get(cause)
    if not pool:
        return False
    i = d.pick(pool, A, Bp, ra=rel[0], extra=(("map",) if d.match else ()), salt=x["n"])
    if not i and kid:                                       # (bound to the child but not kin: told from the camp's side)
        i = d.pick("lone.kid", A, None, Bp, salt=x["n"])
        ppl, relmap = {"A": A, "C": Bp}, None
    elif not i and pool in ("fade.ill.kid", "fade.starve.kid", "fade.elder", "fade.hungry", "fade.wound"):
        i = d.pick("fade.ill" if x.get("c") == "illness" else "fade.starve", A, Bp, ra=rel[0], salt=x["n"])
    if not i:
        return False
    th = _new_thread(d, cause, {"i": x.get("i"), "n": x["n"], "g": x.get("g", "n"), "r": x.get("r", "")}, B, rel)
    d.emit(i, ppl, s, mood="grieving", thread=th["id"], step=0, rel=relmap)
    mname = d.map if cause == "wound" else None
    _remember(d, x, cause, mname)
    _start_grief(d, x, B, rel, mname)
    return True


def _remember(d, x, cause, mname=None):
    d.lo["dm"][str(x.get("i"))] = {"i": x.get("i"), "n": x["n"], "g": x.get("g", "n"), "r": x.get("r", ""), "c": cause, "d": d.day, "m": mname}


def _start_grief(d, x, B, rel, mname):
    if B is None:
        return
    if sum(1 for t in d.lo["t"] if t["k"] == "grief" and not t.get("done")) >= GRIEF_MAX:
        return
    th = _new_thread(d, "grief", {"i": x.get("i"), "n": x["n"], "g": x.get("g", "n"), "r": x.get("r", "")}, B, rel, {"map0": mname, "mapdone": 0})
    th["due"] = d.day + GRIEF_STEPS[0][1]


# ---- running threads
def _advance_threads(d):
    lo = d.lo
    n = 0
    for th in list(lo["t"]):
        if th.get("done"):
            continue
        B = _by_id(d.st, th["B"]) if th["B"] else None
        A = {"i": th["A"], "n": th["An"], "g": th["Ag"], "r": th["Ar"]}
        k = th["k"]
        if k in ("seek",):
            if _seek_step(d, th):
                n += 1
            continue
        if k == "love":
            if _love_step(d, th):
                n += 1
            continue
        if B is None:
            th["done"] = 1                                  # the one carrying the thread is gone
            continue
        if k == "gone" and th["due"] <= d.day and n < MAX_THREAD_ROWS:
            if _gone_step(d, th, A, B):
                n += 1
        elif k == "grief":
            if _grief_step(d, th, A, B, n):
                n += 1
        elif k in ("bite", "turned", "mercy", "attack", "illness", "starved", "wound"):
            th["done"] = 1
    lo["t"] = [t for t in lo["t"] if not t.get("done")][-24:]
    return n


def _gone_step(d, th, A0, B):
    s = _sym_base(d)
    m0 = th["v"].get("map0") or "Hillside"
    _sym_map(d, s, m0, key="0", salt=th["id"])
    A = _pp(d, d.st, d.lo, A0, dead=True)
    Bp = _pp(d, d.st, d.lo, B)
    rel = th["rel"] or [None, None]
    relmap = {"A": rel[0], "B": rel[1]}
    ppl = {"A": A, "B": Bp}
    st = th["s"]
    if st == 1:                                             # the search (skipped on some threads: they find them first try)
        th["s"] = 2
        if _pct(_seed(d.st), "skip", th["id"]) < 45:
            i = d.pick("gone.search", A, Bp, ra=rel[0], extra=("map0",), salt=th["id"])
            if i:
                th["due"] = d.day + 1
                return d.emit(i, ppl, s, mood="afraid", thread=th["id"], step=1, rel=relmap)
        st = 2
    if st == 2:
        cond = th["v"].get("cond", "inf")
        mp = "map.%s.found.%s" % (m0, cond)
        i = None
        if _pct(_seed(d.st), "mapfound", th["id"]) < 70:
            i = d.pick(mp, A, Bp, ra=rel[0], extra=("map0", "map"), salt=th["id"]) if POOLS.get(mp) else None
            if i:
                _sym_map(d, s, m0, salt=th["id"])
        i = i or d.pick("gone.found." + cond, A, Bp, ra=rel[0], extra=("map0",), salt=th["id"])
        if not i and cond != "inf":
            i = d.pick("gone.found.inf", A, Bp, ra=rel[0], extra=("map0",), salt=th["id"])
        th["s"], th["due"] = 3, d.day + 1
        if i:
            d.emit(i, ppl, s, mood="grieving", thread=th["id"], step=2, rel=relmap)
            if cond != "none":
                th["v"]["site0"] = s.get("site0")
            return True
        return False
    if st == 3:
        th["done"] = 1
        i = d.pick("gone.home", A, Bp, ra=rel[0], extra=("map0",), salt=th["id"]) if th["v"].get("cond") != "none" else None
        x = {"i": A0["i"], "n": A0["n"], "g": A0["g"], "r": A0["r"]}
        _start_grief(d, x, B, rel, m0)
        if i:
            return d.emit(i, ppl, s, mood="grieving", thread=th["id"], step=3, rel=relmap)
    return False


def _grief_step(d, th, A0, B, n):
    s = _sym_base(d)
    A = _pp(d, d.st, d.lo, A0, dead=True)
    Bp = _pp(d, d.st, d.lo, B)
    rel = th["rel"] or [None, None]
    relmap = {"A": rel[0], "B": rel[1]}
    ppl = {"A": A, "B": Bp}
    m0 = th["v"].get("map0")
    if m0 and d.match and d.map == m0 and not th["v"].get("mapdone"):   # back on the map where A died: always told
        _sym_map(d, s, m0, key="0", salt=th["id"])
        if th["v"].get("site0"):
            s["site0"] = th["v"]["site0"]
        _sym_map(d, s, m0, salt=th["id"])
        i = d.pick("grief.map", A, Bp, ra=rel[0], extra=("map0", "map"), salt=th["id"])
        th["v"]["mapdone"] = 1
        if i:
            return d.emit(i, ppl, s, mood="grieving", thread=th["id"], step=10, rel=relmap)
    if n >= MAX_THREAD_ROWS or th["due"] > d.day:
        return False
    step = th["s"]
    if step >= len(GRIEF_STEPS):
        th["done"] = 1
        return False
    pool = GRIEF_STEPS[step][0]
    if pool == "grief.numb" and stage(B) == "kid":
        pool = "grief.kid"
    if pool == "grief.end":
        pool = "grief.end.bad" if _pct(_seed(d.st), "gend", th["id"]) < 22 else "grief.end.ok"
    th["s"] += 1
    if th["s"] < len(GRIEF_STEPS):
        th["due"] = th["d0"] + GRIEF_STEPS[th["s"]][1] + _h(_seed(d.st), "gdue", th["id"], th["s"]) % 3
    else:
        th["done"] = 1
    i = d.pick(pool, A, Bp, ra=rel[0], salt=th["id"])
    if not i and pool == "grief.kid":
        i = d.pick("grief.numb", A, Bp, ra=rel[0], salt=th["id"])
    if i:
        return d.emit(i, ppl, s, mood="grieving", thread=th["id"], step=th["s"], rel=relmap)
    return False


# ---- seekers
def _joins(d, msgs):
    joined = [p for p in d.st["people"] if p.get("jd") == d.day and d.day > 0]
    for p in joined:
        if stage(p) != "adult" or _pct(_seed(d.st), "seek", p["i"]) >= SEEK_P:
            continue
        if d.lo.get("ns", 0) >= SEEK_MAX or any(t["k"] == "seek" and not t.get("done") for t in d.lo["t"]):
            continue
        d.lo["ns"] = d.lo.get("ns", 0) + 1
        rels = ["sib", "chi", "spo", "par", "lov"]
        rel = rels[_h(_seed(d.st), "qrel", p["i"]) % len(rels)]
        import clan_story as CS
        f = d.f
        pool = CS._POOLS.get(f) or CS._POOLS.setdefault(f, CS._name_pool(f))
        taken = {q["n"] for q in d.st["people"]} | {x["n"] for x in d.st["dead"]}
        names = [x for x in pool if x[0] not in taken]
        if not names:
            continue
        qn, qg, _w = names[_h(_seed(d.st), "qname", p["i"]) % len(names)]
        th = _new_thread(d, "seek", p, None, None, {"qn": qn, "qg": qg, "qrel": rel, "out": _wpick([("dead", 40), ("turned", 30), ("enemy", 15), ("none", 15)],
                                                                                                     _seed(d.st), "qout", p["i"])})
        th["B"] = 0
        th["due"] = d.day
        if _seek_step(d, th):
            pass


def _seek_pp(th, p, d):
    A = _pp(d, d.st, d.lo, p)
    Q = {"n": th["v"]["qn"], "g": th["v"]["qg"] if th["v"]["qg"] in PRON else "n"}
    return A, Q


def _seek_step(d, th):
    p = _by_id(d.st, th["A"])
    if p is None:
        th["done"] = 1
        return False
    if th["due"] > d.day:
        return False
    A, Q = _seek_pp(th, p, d)
    s = _sym_base(d)
    relmap = {"Q": th["v"]["qrel"]}
    ppl = {"A": A, "Q": Q}
    st = th["s"]
    if st == 0:
        th["s"], th["due"] = 1, d.day + 3 + _h(_seed(d.st), "sk1", th["id"]) % 3
        i = d.pick("seek.arrive", A, extra=("Q",), salt=th["id"])
        return bool(i) and d.emit(i, ppl, s, mood="hopeful", thread=th["id"], step=0, rel=relmap)
    if st == 1:
        th["s"], th["due"] = 2, d.day + 3 + _h(_seed(d.st), "sk2", th["id"]) % 6
        i = d.pick("seek.ask", A, extra=("Q",), salt=th["id"])
        return bool(i) and d.emit(i, ppl, s, mood="hopeful", thread=th["id"], step=1, rel=relmap)
    out = th["v"]["out"]
    if out == "none":
        if d.day - th["d0"] < 18:
            return False
        th["done"] = 1
        i = d.pick("seek.find.none", A, extra=("Q",), salt=th["id"])
        return bool(i) and d.emit(i, ppl, s, mood="grieving", thread=th["id"], step=2, rel=relmap)
    if not d.match:
        return False
    th["done"] = 1
    _sym_map(d, s, d.map, salt=th["id"])
    i = d.pick("seek.find." + out, A, extra=("Q", "map"), salt=th["id"])
    return bool(i) and d.emit(i, ppl, s, mood="grieving" if out != "enemy" else "afraid", thread=th["id"], step=2, rel=relmap)


# ---- love
def _love_step(d, th):
    A = _by_id(d.st, th["A"])
    B = _by_id(d.st, th["B"])
    if A is None or B is None:
        th["done"] = 1
        return False
    if th["due"] > d.day:
        return False
    s = _sym_base(d)
    ppl = {"A": _pp(d, d.st, d.lo, A), "B": _pp(d, d.st, d.lo, B)}
    step = th["s"]
    pool = ("love.spark", "love.grow", "love.end")[min(step, 2)]
    if pool == "love.end":
        pool = "love.rift" if _pct(_seed(d.st), "rift", th["id"]) < 25 else "love.wed"
        th["done"] = 1
        if pool == "love.wed":
            d.lo["b"][_bkey(A["i"], B["i"])] = ["spo", 0]
    else:
        if step == 1:
            d.lo["b"][_bkey(A["i"], B["i"])] = ["lov", 0]
        th["s"] += 1
        th["due"] = d.day + 5 + _h(_seed(d.st), "lv", th["id"], step) % 5
    rel = bond(d.lo, A["i"], B["i"]) or ("lov", "lov")
    i = d.pick(pool, ppl["A"], ppl["B"], ra=rel[0] if pool != "love.spark" else None, salt=th["id"])
    return bool(i) and d.emit(i, ppl, s, mood="hopeful", thread=th["id"], step=step, rel={"A": rel[0], "B": rel[1]})


# ---- week beats, raid rows, living scenes
def _week_beat(d):
    w, dw = clan.week_day(d.day)
    if dw != 1 or w < 2:
        return
    i = d.pick("week.%d" % w, salt="wk")
    if i:
        d.emit(i, {}, _sym_base(d), mood="calm")


def _short_row(d):
    """Days the clan brought home less than it needs: rationing (1st day), cuts (2nd-3rd), real hunger (4th+), an adult going without for a child,
    and the first full meal after two or more short days."""
    lo = d.lo
    hs, prev = lo.get("hs", 0), d.hs_prev
    if hs == 0:
        if prev < 2:
            return False
        pool = "short.end"
    else:
        if lo.get("nh", 0) >= SHORT_MAX:
            return False
        if _pct(_seed(d.st), "short", d.day) >= SHORT_P[0 if hs == 1 else 1 if hs <= 3 else 2]:
            return False
        pool = "short.first" if hs == 1 else "short.mid" if hs <= 3 else "short.long"
    pairs = []
    for k in lo["b"]:
        a, b = (int(v) for v in k.split("-"))
        A, B = _by_id(d.st, a), _by_id(d.st, b)
        if A is None or B is None or (stage(A) == "kid" and stage(B) == "kid"):
            continue
        if stage(A) == "kid":
            A, B = B, A
        pairs.append((A, B))
    pairs.sort(key=lambda z: _h(_seed(d.st), "shpair", d.day, z[0]["i"], z[1]["i"]))
    kids = [z for z in pairs if stage(z[1]) == "kid"]
    adults = [z for z in pairs if stage(z[1]) != "kid"]
    if hs > 0 and kids and _pct(_seed(d.st), "shkid", d.day) < SHORT_KID_P:
        tries = [(z, "short.kid") for z in kids[:2]] + [(z, pool) for z in adults[:2]]
    else:
        tries = [(z, pool) for z in adults[:4]]
    if not tries:
        grown = sorted([p for p in d.st["people"] if stage(p) != "kid"], key=lambda p: _h(_seed(d.st), "shlone", d.day, p["i"]))
        if len(grown) >= 2:
            tries = [((grown[0], grown[1]), pool)]
    s = _sym_base(d)
    if d.match:
        _sym_map(d, s, d.map)
    ex = ("map",) if d.match else ()
    for (A, B), pl in tries:
        rel = bond(lo, A["i"], B["i"])
        ppl = {"A": _pp(d, d.st, lo, A), "B": _pp(d, d.st, lo, B)}
        i = d.pick(pl, ppl["A"], ppl["B"], ra=rel[0] if rel else None, extra=ex, salt="short")
        if i:
            if hs > 0:
                lo["nh"] = lo.get("nh", 0) + 1
            return d.emit(i, ppl, s, mood="cheerful" if hs == 0 else "worried", rel={"A": rel[0], "B": rel[1]} if rel else None)
    return False


def _raid_party(d, salt):
    ppl = sorted([p for p in d.st["people"] if stage(p) != "kid"], key=lambda p: _h(_seed(d.st), "party", d.day, salt, p["i"]))
    return ppl[:3]


def _raid_row(d):
    if not d.match:
        return
    m = d.match
    party = _raid_party(d, "raid")
    if len(party) < 2:
        return
    A, B = party[0], party[1]
    C = party[2] if len(party) > 2 else None
    s = _sym_map(d, _sym_base(d), d.map)
    k, dn = int(m.get("kills") or 0), int(m.get("downs") or 0)
    s["k"], s["dn"] = k, dn
    seen_maps = [x[1] for x in d.lo["mlog"][:-1]]
    ppl = {"A": _pp(d, d.st, d.lo, A), "B": _pp(d, d.st, d.lo, B), "C": _pp(d, d.st, d.lo, C)}
    rel = bond(d.lo, A["i"], B["i"])
    relmap = {"A": rel[0], "B": rel[1]} if rel else None
    order = []
    nfirst = sum(1 for i in d.lo["u"] if REG.get(i, ("",))[0] == "raid.first")
    if d.map not in seen_maps and nfirst < FIRST_MAX and (len(set(seen_maps)) < 3 or _pct(_seed(d.st), "first", d.day) < 15):
        order.append("raid.first")
    for x in d.lo["dm"].values():                           # back where somebody died, and nobody bound to them is left to carry it
        if x.get("m") == d.map and not x.get("mm") and x.get("d") != d.day and                 not any(t["k"] in ("grief", "gone") and t["An"] == x["n"] for t in d.lo["t"]):
            x["mm"] = 1
            D_ = _pp(d, d.st, d.lo, {"i": x.get("i"), "n": x["n"], "g": x.get("g", "n"), "r": x.get("r", "")}, dead=True)
            s0 = dict(s)
            _sym_map(d, s0, d.map, key="0")
            i = d.pick("mem.map", D_, None, ppl["C"] or ppl["B"], extra=("map0", "map"), salt=x["n"])
            if i:
                d.emit(i, {"A": D_, "C": ppl["C"] or ppl["B"]}, s0, mood="grieving")
                return
    if dn >= 3:
        if _pct(_seed(d.st), "owe", d.day) < OWE_P:
            order.append("owe")
        if _pct(_seed(d.st), "downs", d.day) < 50:
            order.append("raid.downs")
    if k >= 14 and _pct(_seed(d.st), "big", d.day) < 50:
        order.append("raid.big")
    wl = "win" if m.get("win") else "loss"
    if str(m.get("mode") or "") == "interrogation":       # an Interrogation raid is always told: the first one explains the safes, later ones do not
        order = ([] if d.lo.get("int1") else ["raid.int.first." + wl]) + ["raid.int." + wl] + [p for p in order if p != "raid.first"]
    else:
        if not order and _pct(_seed(d.st), "raidp", d.day) >= RAID_P:
            return
        order += ["map.%s.raid" % d.map, "raid." + wl]
    for pool in order:
        ex = ("map",) + (("k",) if k >= 3 else ()) + (("dn",) if dn >= 2 else ())
        i = d.pick(pool, ppl["A"], ppl["B"], ppl["C"], ra=rel[0] if rel else None, extra=ex, salt="raid")
        if i:
            if pool == "owe" and not rel:
                d.lo["b"][_bkey(A["i"], B["i"])] = ["fri", 0]
            if pool.startswith("raid.int."):
                d.lo["int1"] = 1
            d.emit(i, ppl, s, mood="cheerful" if m.get("win") else "worried", rel=relmap)
            return


def _life_row(d):
    if _pct(_seed(d.st), "life", d.day) >= LIFE_P:
        return
    lo = d.lo
    alive = d.st["people"]
    if len(alive) < 2:
        return
    # a love story starts now and then between two adults with no partner
    if not any(t["k"] == "love" for t in lo["t"]) and _pct(_seed(d.st), "lovestart", d.day) < 30:
        single = [p for p in alive if stage(p) == "adult" and not any(bond(lo, p["i"], q) and bond(lo, p["i"], q)[0] in ("spo", "lov") for q in bonds_of(lo, p["i"]))]
        single.sort(key=lambda p: _h(_seed(d.st), "single", d.day, p["i"]))
        for a in single:
            for b in single:
                if b["i"] != a["i"] and not bond(lo, a["i"], b["i"]):
                    th = _new_thread(d, "love", a, b, None)
                    if _love_step(d, th):
                        return
                    break
            break
    pairs = []
    for k, x in lo["b"].items():
        a, b = (int(v) for v in k.split("-"))
        A, B = _by_id(d.st, a), _by_id(d.st, b)
        if A is None or B is None:
            continue
        t = x[0]
        if t in ("par", "gpa", "men") and x[1] != a:
            A, B = B, A
        pairs.append((A, B, t))
    pairs.sort(key=lambda z: _h(_seed(d.st), "lifepair", d.day, z[0]["i"], z[1]["i"]))
    for A, B, t in pairs[:4]:
        pools = {"par": ["kin.par"], "gpa": ["kin.elder"], "sib": ["kin.sib"], "fri": ["fri.old"], "men": ["kin.elder", "fri.old"],
                 "spo": ["love.grow"], "lov": ["love.grow"]}.get(t, [])
        po = _persona(d.st, lo, A)
        oid = ORIGINS[po["o"] % len(ORIGINS)][0]
        pools = pools + ["past." + oid]
        if _pct(_seed(d.st), "rival", d.day) < 15:
            pools = ["rival"] + pools
        rel = bond(lo, A["i"], B["i"])
        ppl = {"A": _pp(d, d.st, lo, A), "B": _pp(d, d.st, lo, B)}
        for pool in sorted(pools, key=lambda p: _h(_seed(d.st), "lp", d.day, p)):
            ra = rel[0] if rel else None
            if pool == "rival":
                ra = None
            i = d.pick(pool, ppl["A"], ppl["B"], ra=ra, salt=pool)
            if i:
                d.emit(i, ppl, _sym_base(d), mood="calm", rel={"A": rel[0], "B": rel[1]} if rel else None)
                return


# ------------------------------------------------------------------ reading
def render_msg(lid, params, lang="en"):
    """English only for now: the stored text is the English render; None = keep it."""
    return None


def reset(c, tid):
    """Nothing to reset: the lore state lives in the run's story state."""
    return None
