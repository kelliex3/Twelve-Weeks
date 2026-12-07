"""Scene Editor edits of the stock Factions II maps (Forest, Gas Station, School, Shipyard, Resort, Seraphite Camp, Houses) in the map build.

The SP-section maps get their level edits from sp_maps_build.stage_edits (sp_maps.json "edits" + data/<key>-geoedits.json + -colledits.json).
The stock maps had no such step: a designer's Geometry edit / Collision edit on Houses never reached the game, and a prop or vehicle preset
placed in a stock level pak drew nothing, because no pak68.txt block loaded its actor.

stage(stage_dir, paths, order) (build_dll, after the level pak copies):
  1. level edits: for every stock map with data/<key>-geoedits.json / -colledits.json, level_edit.build_edits(geoedit.edits_for(key) + the
     visibility opening around what moved / went) -> pak68/<level>.pak and <level>-phys.pak, added to the manifest.  They keep the stock names
     and shadow the game's own copies, like the SP maps' edited levels.  The opening (level_edit.auto_vis_edits) runs on the map's geometry
     levels (the stock maps' levels are all t2r-* packages, which the SP maps' skip list leaves out).
  2. actors: every prop / vehicle preset spawner of the staged stock level pak (tools/features/levels/to1-pvp-<pak>-ingame.pak, written by
     editor_stock.apply) whose art no block of the map loads gets an `actor <art>` line in the map's own block (package to1-pvp-<pak>-ingame).
     A vehicle preset draws its actor with the actor's own collision hull; the SP maps' extra exact collision + vault / cover records
     (vehicle_presets.expand_map) are not added on stock maps.
  3. climb / vault records: data/fixes/openings-<key>.json "featuredb" (world coordinates, openings.featuredb) is appended to the FEATURE_DB_2 of
     the staged stock map pak (make_map_pak.ps1 with a featuredb-only spec: every spawner stays).  Houses: the sunk bow-house fence
     (fence_vault.py); the stock Houses pak had an empty FEATURE_DB_2.
T2R_STOCK_EDITS=0 = off (the stock levels ship as the game has them).

  python stock_edits.py show <key>               the level_edit edits and the actor lines a build would add
  python stock_edits.py stage-test <stage dir>   run stage() on a staged tree (pak68.txt + pak68/)
"""
import glob
import json
import os
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
TOOLS = os.path.dirname(HERE)
DATA = os.path.join(HERE, "data")
LEVELS = os.path.join(TOOLS, "features", "levels")

# geometry levels never opened (no drawn geometry / no VIS_INFO_1): render settings, fx, audio, sky, light probes
STOCK_VIS_SKIP = ("-const", "sky-", "audio", "-fx", "-render", "ibl", "cubemaps", "-script", "-pickups", "to1-pvp-")


def has_edits(key):
    return any(os.path.exists(os.path.join(DATA, "%s-%s.json" % (key, s))) for s in ("geoedits", "colledits"))


def map_levels(key):
    """the stock map's level packages (level-sets-test.bin set -> pak68.txt package names: to1-rescue-jesse-houses-layout-1 ->
    t2r-res-neighborhood-fight-houses-layout-1)"""
    import editor_stock
    import pool_nav
    pk = pool_nav.packages()
    return [pk.get(x, x) for x in pool_nav.levels_of(editor_stock.STOCK[key]["pool"], pool_nav.bin_levels())]


def level_edits(key, log=print):
    """-> the level_edit edits of one stock map (geometry + collision edits, then the visibility opening), [] without any"""
    import geoedit
    import level_edit
    ed = geoedit.edits_for(key)
    if not ed:
        return []
    vis = [lv for lv in map_levels(key) if not any(t in lv for t in STOCK_VIS_SKIP)]
    return ed + level_edit.auto_vis_edits(ed, vis, skip=())


def block_of(lines, package):
    """(start, end) line range of the pak68.txt block that holds `package <package>`, or None"""
    i = next((k for k, ln in enumerate(lines) if ln.strip() == "package " + package), None)
    if i is None:
        return None
    a = i
    while a > 0 and not lines[a].startswith("level-name "):
        a -= 1
    b = i + 1
    while b < len(lines) and not lines[b].startswith("level-name "):
        b += 1
    return a, b


def map_actors(lines, key):
    """actor names that the blocks of the map's levels already load"""
    import editor_stock
    out = set()
    for pkg in map_levels(key) + ["to1-pvp-%s-ingame" % editor_stock.STOCK[key]["pak"]]:
        for p in (pkg, pkg + "-ingame"):
            r = block_of(lines, p)
            if r:
                out |= {ln[6:].strip() for ln in lines[r[0]:r[1]] if ln.startswith("actor ")}
    return out


def placed_arts(pak):
    """arts of the prop / vehicle preset spawners of a level pak (editor_import.classify)"""
    import editor_import as EI
    c = EI.classify(EI.read_pak(pak))
    return sorted({s["art"] for s in c["props"] + c["cars"] if s.get("art")})


def stage_actors(stage_dir, key, log=print):
    """`actor` lines for the props / vehicle presets of the staged stock level pak; -> the names added"""
    import editor_stock
    stem = "to1-pvp-%s-ingame" % editor_stock.STOCK[key]["pak"]
    pak = os.path.join(stage_dir, "pak68", stem + ".pak")
    reg = os.path.join(stage_dir, "pak68.txt")
    if not os.path.exists(pak) or not os.path.exists(reg):
        return []
    lines = open(reg, encoding="latin1").read().split("\n")
    have = map_actors(lines, key)
    add = [a for a in placed_arts(pak) if a not in have]
    if not add:
        return []
    r = block_of(lines, stem)
    if r is None:
        raise SystemExit("stock edits: pak68.txt has no block with 'package %s'" % stem)
    a, b = r
    blk = lines[a:b]
    tail = []
    while blk and not blk[-1]:
        tail.append(blk.pop())
    lines[a:b] = blk + ["actor " + x for x in add] + tail
    open(reg, "w", encoding="latin1", newline="\n").write("\n".join(lines).rstrip("\n") + "\n")
    log("stock edits: %s: actor %s added to the %s block (props / vehicle presets placed in the level pak)" % (key, ", ".join(add), stem))
    return add


def _run_ps(args):
    import subprocess
    r = subprocess.run(["pwsh", "-NoProfile", "-File"] + args, capture_output=True, text=True)
    if r.returncode:
        raise SystemExit("stock edits: %s failed: %s" % (os.path.basename(args[0]), (r.stderr or r.stdout).strip()[-400:]))


def read_features(pak):
    """{"edges", "posts", "outlines"} of a pak's FEATURE_DB_2 (dump_featuredb.ps1)"""
    import tempfile
    fd, tmp = tempfile.mkstemp(suffix=".json")
    os.close(fd)
    try:
        _run_ps([os.path.join(HERE, "dump_featuredb.ps1"), "-Pak", os.path.abspath(pak), "-Out", tmp])
        d = json.load(open(tmp, encoding="utf-8-sig"))
    finally:
        os.remove(tmp)
    return {k: d.get(k) or [] for k in ("edges", "posts", "outlines")}


def stage_features(stage_dir, key, log=print):
    """step 3 of the module docstring; -> number of edges added"""
    import editor_stock
    import openings
    fx = openings.featuredb(key)
    if not fx or not (fx["edges"] or fx["posts"] or fx["outlines"]):
        return 0
    stem = "to1-pvp-%s-ingame" % editor_stock.STOCK[key]["pak"]
    pak = os.path.join(stage_dir, "pak68", stem + ".pak")
    if not os.path.exists(pak):
        raise SystemExit("stock edits: %s has climb / vault records (openings-%s.json) but %s is not staged" % (key, key, stem))
    cur = read_features(pak)
    # records of an earlier run of this step (a stage reused in place, or older openings-<key>.json values) lie in the same place: drop every edge /
    # post whose XZ points lie within 0.5 m of this map's records (any height) and put the current ones in, so a changed height replaces the old ones
    pts = [e[k] for e in fx["edges"] for k in ("p0", "p1")] + [q["p0"] for q in fx["posts"]] + [q["p0"] for q in fx["outlines"] if "p0" in q]
    segs = [(e["p0"], e["p1"]) for e in fx["edges"]] + [(q, q) for q in pts]

    def inside(q):
        for a, b in segs:
            ax, az, bx, bz = a[0], a[2], b[0], b[2]
            L2 = (bx - ax) ** 2 + (bz - az) ** 2
            t = 0.0 if L2 < 1e-12 else max(0.0, min(1.0, ((q[0] - ax) * (bx - ax) + (q[2] - az) * (bz - az)) / L2))
            if (q[0] - ax - t * (bx - ax)) ** 2 + (q[2] - az - t * (bz - az)) ** 2 < 0.25:
                return True
        return False
    keep = [i for i, e in enumerate(cur["edges"]) if not (inside(e["p0"]) and inside(e["p1"]))]
    remap = {i: n for n, i in enumerate(keep)}
    edges = []
    for i in keep:
        e = dict(cur["edges"][i])
        for k in ("prev", "next"):
            e[k] = remap.get(e[k], 65535) if e[k] != 65535 else 65535
        edges.append(e)
    posts = [q for q in cur["posts"] if not inside(q["p0"])]
    n0, dropped = len(edges), (len(cur["edges"]) - len(edges), len(cur["posts"]) - len(posts))
    for e in fx["edges"]:
        e = {k: v for k, v in e.items() if k != "name"}
        for k in ("prev", "next"):
            e[k] = e[k] if e[k] == 65535 else e[k] + n0
        edges.append(e)
    posts = posts + fx["posts"]

    def same(a, b):
        def flat(v):
            return [round(float(x), 3) for x in (v if isinstance(v, (list, tuple)) else [v])]
        return len(a) == len(b) and all(sorted(x) == sorted(y) and all(flat(x[k]) == flat(y[k]) for k in x if k != "name") for x, y in zip(a, b))
    if same(edges, cur["edges"]) and same(posts, cur["posts"]):
        log("stock edits: %s: climb / vault records already in %s" % (key, stem))
        return 0
    spec = {"featuredb": {"edges": edges, "posts": posts, "outlines": cur["outlines"] + fx["outlines"]}}
    js, tmp = pak + ".fdb.json", pak + ".new"
    json.dump(spec, open(js, "w", encoding="utf-8"))
    try:
        _run_ps([os.path.join(HERE, "make_map_pak.ps1"), "-Template", os.path.abspath(pak), "-Spec", os.path.abspath(js), "-Out", os.path.abspath(tmp)])
    finally:
        os.remove(js)
    got = read_features(tmp)
    if (len(got["edges"]), len(got["posts"]), len(got["outlines"])) != (len(edges), len(spec["featuredb"]["posts"]), len(spec["featuredb"]["outlines"])):
        os.remove(tmp)
        raise SystemExit("stock edits: %s: FEATURE_DB_2 of the rewritten %s has %d / %d / %d records, expected %d / %d / %d" % (
            key, stem, len(got["edges"]), len(got["posts"]), len(got["outlines"]), len(edges), len(spec["featuredb"]["posts"]), len(spec["featuredb"]["outlines"])))
    import editor_import as EI
    before, after = len(EI.read_pak(pak)), len(EI.read_pak(tmp))
    if before != after:
        os.remove(tmp)
        raise SystemExit("stock edits: %s: rewriting %s for its FEATURE_DB_2 changed the spawner count %d -> %d" % (key, stem, before, after))
    os.replace(tmp, pak)
    log("stock edits: %s: %d climb / vault edges + %d posts put in %s (%d edges / %d posts of an earlier run out; FEATURE_DB_2 %d -> %d edges)" % (
        key, len(fx["edges"]), len(fx["posts"]), stem, dropped[0], dropped[1], len(cur["edges"]), len(edges)))
    return len(fx["edges"])


def stage(stage_dir, paths=None, order=None, log=print):
    """build-time step (module docstring); -> manifest paths of the edited level paks"""
    if os.environ.get("T2R_STOCK_EDITS", "1") == "0":
        return []
    import editor_stock
    import level_edit
    written = []
    for key in editor_stock.STOCK:
        stage_actors(stage_dir, key, log)
        stage_features(stage_dir, key, log)
        if not has_edits(key):
            continue
        ed = level_edits(key, log)
        if not ed:
            continue
        files = level_edit.build_edits(ed, out_dir=os.path.join(level_edit.CACHE, "out", "stock-" + key), key=key)   # key: editor_bake finds the Bake Light of this map
        for f in files:
            p = "pak68/" + os.path.basename(f)
            shutil.copyfile(f, os.path.join(stage_dir, p))
            if p not in written:
                written.append(p)
        log("stock map %s: %d level edit(s) -> %s" % (key, len(ed), ", ".join(os.path.basename(f) for f in files)))
    for p in written:
        for lst in (paths, order):
            if lst is not None and p not in lst:
                last = max((i for i, x in enumerate(lst) if x.startswith("pak68/")), default=len(lst) - 1)
                lst.insert(last + 1, p)
    return written


def main(a):
    if len(a) == 2 and a[0] == "show":
        ed = level_edits(a[1])
        for e in ed:
            print("%-9s %-48s %s" % (e["action"], e.get("level"), e.get("name")))
        import editor_stock
        pak = editor_stock.level_pak(a[1])
        lines = open(os.path.join(os.path.dirname(TOOLS), "re", "modfs_feat", "pak68.txt"), encoding="latin1").read().split("\n") \
            if os.path.exists(os.path.join(os.path.dirname(TOOLS), "re", "modfs_feat", "pak68.txt")) else []
        have = map_actors(lines, a[1]) if lines else set()
        print("placed arts:", ", ".join("%s%s" % (x, "" if x in have else " (actor line added)") for x in placed_arts(pak)))
    elif len(a) == 2 and a[0] == "stage-test":
        print(stage(a[1]))
    else:
        print(__doc__)


if __name__ == "__main__":
    main(sys.argv[1:])
