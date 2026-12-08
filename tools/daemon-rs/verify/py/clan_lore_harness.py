"""Differential test of tools/clan_lore.py (+ the lore text modules) and its wiring in clan_story.py / clan_journal.py against `t2r-daemon selftest clan_lore`.

  T2R_PY_DIR=<dir with the .py files> python3 clan_lore_harness.py gen SEED DAYS FAC > script.jsonl        (FAC = W | S)
  T2R_PY_DIR=<dir> T2R_CL_DB=<fresh sqlite file> python3 clan_lore_harness.py run < script.jsonl > out.py.jsonl      (cwd = the python dir)
  T2R_CL_DB=<other file> t2r-daemon selftest clan_lore < script.jsonl > out.rs.jsonl                                 (cwd = the python dir)

The script is a whole clan run like tools/clan_lore_report.py plays it: the real 2013 rules (clan.py choose_side / mission_choose / apply_match, with mission
counts) at generation time, a synthetic match per day (map / win / kills / downs / execs / revives) put into the day result, the clan row and the day result
as ops, then the reads: every feed row (day results carry them), the stored feed in both languages, the in-game journal entries (clan_journal.entries) and
the menu lines. Lore on unless T2R_CLAN_LORE is set (T2R_CLAN_LORE=0: the old A-Life behaviour, the same script). Time is frozen per script line ("t").
"""
import json
import os
import random
import sqlite3
import sys
import time
import types

PYDIR = os.environ.get("T2R_PY_DIR") or os.path.expanduser("~/rsverify/daemon/py")
sys.path.insert(0, PYDIR)
os.chdir(PYDIR)
os.environ.setdefault("T2R_CLAN_LORE", "1")
os.environ["T2R_CLAN_ALIFE"] = "1"
os.environ["T2R_CLAN_CHRONICLE"] = "0"

T = [1700000000.0]
MAPS = ["Forest", "Gas Station", "School", "Shipyard", "Resort", "Seraphite Camp", "Houses", "Hospital", "Train Station", "Downtown",
        "Jackson Suburbs", "Suburbs", "Bookstore (Part I)", "Hillside", "Capitol Hill Shops", "Convention Center", "Overpass", "Chase", "Supermarket",
        "Plaza (Part I)"]


def now():
    return T[0]


def script():
    for line in sys.stdin:
        line = line.strip()
        if line:
            yield json.loads(line)


def gen(seed, days, fac_s, ratio=0.95):
    import clan
    clan.rng = random.Random(seed)
    fac = clan.WLF if fac_s.upper().startswith("W") else clan.SERAPHITES
    db = sqlite3.connect(":memory:")
    tid = "bb" * 12
    out = []
    t = [1700000000.0 + seed * 1000]

    def emit(op, **kw):
        kw["op"] = op
        kw["t"] = round(t[0], 3)
        out.append(kw)

    c0, ok = clan.choose_side(db, tid, fac)
    emit("clan", tid=tid, clan=c0)
    emit("new_run", tid=tid, fac=fac)
    prng = random.Random(seed * 31 + 7)
    for i in range(1, days + 1):
        c1 = clan.load(db, tid)
        if c1["status"] != clan.ALIVE:
            break
        need = clan.needed(c1["healthy"] + c1["hungry"] + c1["sick"])
        parts = int(max(0, need * ratio * prng.uniform(0.45, 1.6)) * clan.PARTS_PER_SUPPLY)
        meta = clan.meta_of(c1)
        if not meta.get("m"):
            clan.mission_choose(db, tid, 1 + i % 5)
        mid = (clan.meta_of(clan.load(db, tid)).get("m") or {}).get("id")
        counts = {mid: prng.randint(4, 12)} if mid else {}
        new, r = clan.apply_match(db, tid, "m%d" % i, parts, counts=counts)
        if not r:
            continue
        win = prng.random() < 0.55
        r["match"] = {"map": prng.choice(MAPS), "win": win, "kills": prng.randint(3, 20) if win else prng.randint(0, 9),
                      "deaths": prng.randint(0, 6), "downs": prng.choice([0, 0, 1, 1, 2, 3, 4, 5]), "execs": prng.randint(0, 3), "revives": prng.randint(0, 3),
                      "mode": "interrogation" if prng.random() < 0.3 else "supply-raid"}
        t[0] += 86400
        emit("clan", tid=tid, clan=new)
        emit("day", tid=tid, newc=new, r=r)
        if i % 14 == 0:
            emit("menu", tid=tid, n=6, lang="en", now=round(t[0], 3), save=False)
        if new["status"] != clan.ALIVE:
            break
    emit("state", tid=tid)
    for lang in ("en", "pl"):
        emit("feed", tid=tid, limit=100, since=0, lang=lang, cb=True, who=False, fold=True)
        emit("feed", tid=tid, limit=100, since=0, lang=lang, cb=False, who=True, fold=False)
        emit("jn_entries", tid=tid, lang=lang, dd=None)
        emit("journal", tid=tid, lang=lang, max=5)
        emit("menu", tid=tid, n=6, lang=lang, now=round(t[0], 3), save=False)
    return out


def install_fake_chronicle():
    ch = types.ModuleType("clan_chronicle")
    ch.enabled = lambda: False

    def public(c, tid, lang="en", limit=40):
        maps = ["Hospital", "Motel", "Downtown", "Lakeside", "Bookstore (Part I)"]
        wins = [True, False, None]
        return {"matches": [{"d": d, "map": maps[d % 5], "win": wins[d % 3], "sup": (d * 7) % 40, "need": 20 + d % 9} for d in range(1, 30)]}
    ch.public = public
    sys.modules["clan_chronicle"] = ch


def run():
    install_fake_chronicle()
    time.time = now
    import clan
    import clan_story as CS
    import clan_journal as JN
    path = os.environ.get("T2R_CL_DB", "/tmp/clan_lore_py.db")
    try:
        os.remove(path)
    except OSError:
        pass
    c = sqlite3.connect(path)
    i = 0
    out = sys.stdout
    for op in script():
        if "t" in op:
            T[0] = op["t"]
        o = op["op"]
        tid = op.get("tid", "")
        lang = op.get("lang", "")
        nw = op.get("now")
        res = None
        try:
            if o == "clan":
                clan.save(c, tid, op["clan"])
                res = True
            elif o == "new_run":
                res = CS.on_new_run(c, tid, op["fac"])
            elif o == "day":
                res = CS.on_day(c, tid, op["newc"], op["r"])
            elif o == "menu":
                res = [list(x) for x in CS.menu_lines(c, tid, op["n"], lang, nw, op["save"])]
            elif o == "feed":
                res = CS.read_feed(c, tid, op["limit"], op["since"], lang, op["cb"], op["who"], op["fold"])
            elif o == "journal":
                rows = CS.read_feed(c, tid, 100, 0, lang, callbacks=True, fold=True)
                res = CS.journal(rows, op["max"])
            elif o == "state":
                res = CS._load(c, tid)
            elif o == "jn_entries":
                res = JN.entries(c, tid, lang, op["dd"])
        except Exception:      # noqa: BLE001
            res = "EXC"
        out.write(json.dumps({"i": i, "r": res}) + "\n")
        i += 1
    c.commit()
    for t, order in (("clans", "token_id"), ("clan_story", "token_id"), ("clan_feed", "token_id,id"), ("clan_journal", "token_id,day")):
        try:
            rows = [list(x) for x in c.execute("SELECT * FROM %s ORDER BY %s" % (t, order))]
        except sqlite3.Error:
            rows = []
        out.write(json.dumps({"table": t, "rows": rows}) + "\n")


def main():
    sys.stdout.reconfigure(newline=chr(10))          # (Windows: no CRLF in the compared output)
    if len(sys.argv) >= 2 and sys.argv[1] == "gen":
        for op in gen(int(sys.argv[2]), int(sys.argv[3]), sys.argv[4] if len(sys.argv) > 4 else "W"):
            sys.stdout.write(json.dumps(op, separators=(",", ":")) + "\n")
    else:
        run()


if __name__ == "__main__":
    main()
