"""Offline harness for the clan lore (tools/clan_lore.py): play whole clan runs (several in a row for one player, to measure repeats across runs) against
the real 2013 rules in a temp database, with a synthetic match per day (map, win, kills, downs), and write the readable journal plus repeat numbers.

  python tools/clan_lore_report.py sample --runs 3 --days 84 --faction W --out <file>
  python tools/clan_lore_report.py metrics --runs 6 --days 84
  python tools/clan_lore_report.py sample --runs 1 --days 14 --starve-from 8 --out <file>      (a fed week, then a short one)

Never touches a live database.
"""
import argparse
import collections
import json
import os
import random
import re
import sqlite3
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
os.environ.setdefault("T2R_CLAN_LORE", "1")
import clan                                                  # noqa: E402
import clan_story as CS                                      # noqa: E402
import clan_lore as LO                                       # noqa: E402

MAPS = ["Forest", "Gas Station", "School", "Shipyard", "Resort", "Seraphite Camp", "Houses", "Hospital", "Train Station", "Downtown",
        "Jackson Suburbs", "Suburbs", "Bookstore (Part I)", "Hillside", "Capitol Hill Shops", "Convention Center", "Overpass", "Chase", "Supermarket",
        "Plaza (Part I)"]


def play(c, tid, faction, days, seed, ratio=1.0, starve_from=0):
    clan.rng = random.Random(seed)
    clan.ensure(c)
    cl = clan.new_clan(faction)
    clan.save(c, tid, cl)
    CS.on_new_run(c, tid, faction)
    prng = random.Random(seed * 31 + 7)
    out = []
    last = c.execute("SELECT COALESCE(MAX(id),0) FROM clan_feed WHERE token_id=?", (tid,)).fetchone()[0]
    first = [dict(zip(("id", "day", "kind", "text", "lid"), x)) for x in c.execute("SELECT id,day,kind,text,lid FROM clan_feed WHERE token_id=? AND day=0 ORDER BY id", (tid,))]
    out.append({"day": 0, "rows": first, "match": None})
    for i in range(1, days + 1):
        c0 = clan.load(c, tid)
        if c0["status"] != clan.ALIVE:
            break
        need = clan.needed(c0["healthy"] + c0["hungry"] + c0["sick"])
        f = prng.uniform(0.45, 1.6)
        if starve_from:
            f = prng.uniform(0.25, 0.6) if i >= starve_from else prng.uniform(1.0, 1.5)     # full days, then short every day
        parts = int(max(0, need * ratio * f) * clan.PARTS_PER_SUPPLY)
        meta = clan.meta_of(c0)
        if not meta.get("m"):
            clan.mission_choose(c, tid, 1 + i % 5)
        mid = (clan.meta_of(clan.load(c, tid)).get("m") or {}).get("id")
        counts = {mid: prng.randint(4, 12)} if mid else {}            # mission progress, so the event tiers (and the attacks' losses) vary like real play
        new, r = clan.apply_match(c, tid, "m%d" % i, parts, counts=counts)
        if not r:
            continue
        win = prng.random() < 0.55
        r["match"] = {"map": prng.choice(MAPS), "win": win, "kills": prng.randint(3, 20) if win else prng.randint(0, 9),
                      "deaths": prng.randint(0, 6), "downs": prng.choice([0, 0, 1, 1, 2, 3, 4, 5]), "execs": prng.randint(0, 3), "revives": prng.randint(0, 3),
                      "mode": "interrogation" if prng.random() < 0.3 else "supply-raid"}
        CS.on_day(c, tid, new, r)
        rows = [dict(zip(("id", "day", "kind", "text", "lid"), x)) for x in
                c.execute("SELECT id,day,kind,text,lid FROM clan_feed WHERE token_id=? AND id>? ORDER BY id", (tid, last))]
        if rows:
            last = rows[-1]["id"]
        out.append({"day": int(new["day"]), "rows": rows, "match": r["match"], "r": {k: r.get(k) for k in ("died", "gained", "supplies", "needed")},
                    "c": {k: new[k] for k in ("healthy", "hungry", "sick")}})
        if new["status"] != clan.ALIVE:
            break
    return out


def runs(n, days, faction, seed=1, ratio=1.0, starve_from=0):
    d = tempfile.mkdtemp(prefix="t2r-tmp-lore-")
    c = sqlite3.connect(os.path.join(d, "t.db"))
    tid = "bb" * 12
    allr = []
    for k in range(n):
        allr.append(play(c, tid, faction, days, seed + k * 101, ratio, starve_from))
    return allr


def lore_ids(run):
    return [r["lid"] for day in run for r in day["rows"] if (r.get("lid") or "").startswith("lo/")]


def metrics(allr):
    seen = set()
    out = []
    for k, run in enumerate(allr):
        ids = lore_ids(run)
        within = len(ids) - len(set(ids))
        cross = sum(1 for i in ids if i in seen)
        out.append({"run": k + 1, "days": run[-1]["day"], "lore_rows": len(ids), "repeats_within": within, "seen_in_earlier_runs": cross,
                    "kinds": dict(collections.Counter(i[3:].split("~")[0].split(".")[0] for i in ids))})
        seen |= set(ids)
    return out


def write_sample(allr, path):
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        for k, run in enumerate(allr):
            f.write("\n######## RUN %d\n" % (k + 1))
            for day in run:
                m = day.get("match")
                head = "== DAY %d" % day["day"] + (" | %s %s k%d dn%d" % (m["map"], "WON" if m["win"] else "LOST", m["kills"], m["downs"]) if m else "")
                if day.get("r"):
                    r, cc = day["r"], day.get("c") or {}
                    head += " | supplies %s of %s | healthy %s hungry %s sick %s | died %s joined %s" % (
                        r["supplies"], r["needed"], cc.get("healthy"), cc.get("hungry"), cc.get("sick"), r["died"], r["gained"])
                f.write(head + "\n")
                for r in day["rows"]:
                    f.write("  [%s] %s\n" % ((r.get("lid") or r["kind"])[:28], r["text"]))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=("sample", "metrics"))
    ap.add_argument("--runs", type=int, default=2)
    ap.add_argument("--days", type=int, default=84)
    ap.add_argument("--faction", default="W")
    ap.add_argument("--ratio", type=float, default=0.95)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--starve-from", type=int, default=0, help="full supplies before this day, short every day from it")
    ap.add_argument("--out")
    a = ap.parse_args()
    fac = clan.WLF if a.faction.upper().startswith("W") else clan.SERAPHITES
    allr = runs(a.runs, a.days, fac, a.seed, a.ratio, a.starve_from)
    if a.cmd == "sample" and a.out:
        write_sample(allr, a.out)
    print(json.dumps(metrics(allr), indent=1))


if __name__ == "__main__":
    main()
