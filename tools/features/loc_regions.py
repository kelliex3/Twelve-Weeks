"""Stock TLOU2 vox location regions ("rgn-vox-loc-*") -> per-map location volume tables for the team location callouts
(previews/loc-callouts-1210/DESIGN.md).

The NPC location callouts ("She's by the truck!", "She went into the grass!") are picked by the vox dialog rules
(dc1/vox-dialog/global2.bin) from a location fact whose values are the words truck / van / car / bus / shop / roof ...
Those values come from REGION_TREE regions in the levels' -ingame paks, named

    rgn-vox-loc-spec-<area>-<tag>-<n>      a specific object or spot (car, truck, dumpster, counter, on-train ...)
    rgn-vox-loc-gen-<area>-<tag>-<n>       a general area (overall, indoor, building, shop, parking ...)

with a sid tag carrying the location word. This tool reads them READ-ONLY out of the game install (DSAR psarcs).

  python loc_regions.py scan [--game DIR]        # every pak68/*-ingame.pak with vox regions -> data/loc_regions.json
  python loc_regions.py maps                     # data/loc_regions.json + tools/maps/sp_maps.json -> data/loc_map_volumes.json
  python loc_regions.py words                    # location words in use, with counts
  python loc_regions.py lookup                   # prototype lookup: each map's layout points -> the word a callout would use
"""
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, os.path.join(ROOT, "tools", "part1"))
GAME = os.environ.get("T2_GAME", "C:/Games/The Last of Us Part II Remastered")
FILES_TSV = next(p for p in (os.environ.get("T2R_GAME_FILES"), os.path.join(ROOT, "re", "game-files.tsv")) if p and os.path.exists(p))
OUT = os.path.join(HERE, "data", "loc_regions.json")
MAPS_OUT = os.path.join(HERE, "data", "loc_map_volumes.json")
SP_MAPS = os.path.join(ROOT, "tools", "maps", "sp_maps.json")


def fnv(s):
    h = 0xCBF29CE484222325
    for c in s.encode():
        h = ((h ^ c) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


# tag keys seen on vox regions (resolved by name where known; unknown keys are kept as hex)
KEY_NAMES = ["vox-region-specific", "vox-region-general", "vox-region-general-1", "vox-region-general-2", "vox-region-general-3",
             "observed-by", "vox-location", "vox-loc", "location", "loc", "vox-location-specific", "vox-location-general", "location-specific",
             "location-general", "vox-loc-spec", "vox-loc-gen", "callout", "callout-location", "loc-spec", "loc-gen", "priority",
             "render-settings", "observed-by", "vox", "type", "name", "tag", "location-tag", "vox-tag", "specific", "general",
             "vox-location-spec", "vox-location-gen", "speech-location", "dialog-location", "audio"]
KEYS = {fnv(k): k for k in KEY_NAMES}
KEYS[0x0D53D5C8C07EEC97] = "observed-by"        # p1_rsenv.TAG_OBSERVED_BY


def ingame_paks():
    """[(archive, pak path)] of every stock *-ingame.pak"""
    out = []
    for ln in open(FILES_TSV, encoding="utf-8"):
        p = ln.rstrip("\n").split("\t")
        if len(p) >= 2 and p[1].startswith("pak68/") and p[1].endswith("-ingame.pak"):
            out.append((p[0], p[1]))
    return out


TC_INT, TC_FLOAT, TC_SID = 0x40001, 0x40004, 0x4000D


def _cstr(d, o):
    return bytes(d[o:d.index(b"\0", o)]).decode("latin1")


def regions_of(data, words):
    """every rgn-vox-* region of a TLOU2 -ingame pak's REGION_TREEs: name, tags, convex volumes (world planes n.p <= d),
    world AABB of the face quads, outline corners. Every region shape (2 box, 4, 1 volumes ...) carries the same body: a chain of
    volumes, each [next ptr, 0, u16 1 | u16 face count << 16, 0] + 112-byte faces (3x4 rotation, translation, 4 local xy corners);
    world point of a corner = R (a - tx, b - ty, -tz), outward normal = R's third column (sp_lighting.region_volumes)."""
    import t2pak
    pk = t2pak.TPak(data)
    starts, pos = [], 0
    for pg in pk.pages:
        starts.append(pos)
        pos += len(pg)
    blob = b"".join(bytes(pg) for pg in pk.pages)

    def ptr(a):
        for i, st in enumerate(starts):
            if st <= a < st + len(pk.pages[i]):
                dp = pk.fix.get((i, a - st))
                return None if dp is None else starts[dp] + pk.q(i, a - st)
        return None

    def q(a):
        return struct.unpack_from("<Q", blob, a)[0]
    out = []
    for typ, pg, off in pk.items():
        if typ != "REGION_TREE":
            continue
        base, k = starts[pg] + off, 8
        while ptr(base + k) is not None:
            R = ptr(base + k)
            k += 8
            try:
                name = _cstr(blob, ptr(R))
                if not name.startswith("rgn-vox-"):
                    continue
                shape, sflags, nc, prio = struct.unpack_from("<HHHH", blob, R + 0x68)
                tags = []
                dic = ptr(R + 0x50)
                if dic is not None:
                    ent = ptr(dic)
                    for i in range(q(dic + 8)):
                        key, box = q(ent + 16 * i), ptr(ent + 16 * i + 8)
                        tc, val = q(box), ptr(box + 8)
                        if tc == TC_SID:
                            v, kind = words.get(q(val), "%016x" % q(val)), "sid"
                        elif tc == TC_INT:
                            v, kind = struct.unpack_from("<i", blob, val)[0], "int"
                        elif tc == TC_FLOAT:
                            v, kind = round(struct.unpack_from("<f", blob, val)[0], 4), "float"
                        elif tc & 0xFFFF == 5:
                            v, kind = _cstr(blob, ptr(val)), "str"
                        else:
                            v, kind = None, "tc%x" % tc
                        if KEYS.get(key) == "observed-by":
                            continue                       # player / npc / dina / jesse ... on every region: who the region reacts to
                        tags.append([KEYS.get(key, "%016x" % key), kind, v])
                planes, pts = [], []
                c = ptr(R + 0x30)
                while c is not None:
                    hdr = q(c + 16)
                    if hdr & 0xFFFF != 1:
                        break
                    fs = []
                    for j in range((hdr >> 16) & 0xFFFF):
                        f = blob[c + 32 + 112 * j:c + 32 + 112 * (j + 1)]
                        rot = [struct.unpack_from("<f", f, 16 * a + 4 * b)[0] for a in range(3) for b in range(3)]
                        tx, ty, tz = struct.unpack_from("<3f", f, 48)
                        quad = struct.unpack_from("<8f", f, 80)
                        n = (rot[2], rot[5], rot[8])
                        ctr = [0.0, 0.0, 0.0]
                        for i in range(4):
                            a, b, cc = quad[2 * i] - tx, quad[2 * i + 1] - ty, -tz
                            w = (a * rot[0] + b * rot[1] + cc * rot[2], a * rot[3] + b * rot[4] + cc * rot[5], a * rot[6] + b * rot[7] + cc * rot[8])
                            pts.append(w)
                            ctr = [ctr[t] + w[t] / 4 for t in range(3)]
                        fs.append([round(n[0], 4), round(n[1], 4), round(n[2], 4), round(n[0] * ctr[0] + n[1] * ctr[1] + n[2] * ctr[2], 3)])
                    planes.append(fs)
                    c = ptr(c)
                lo = [round(min(p[t] for p in pts), 2) for t in range(3)] if pts else None
                hi = [round(max(p[t] for p in pts), 2) for t in range(3)] if pts else None
                cs = ptr(R + 0x58)
                corners = [[round(x, 2) for x in struct.unpack_from("<3f", blob, cs + 16 * i)] for i in range(nc)] if cs is not None else []
                out.append({"name": name, "shape": shape, "sflags": sflags, "prio": prio, "tags": tags, "lo": lo, "hi": hi,
                            "planes": planes, "corners": corners})
            except Exception as e:                  # noqa: BLE001 - one odd region does not drop the pak
                print("   region at %#x: %s" % (R, e))
    return out


def location_words():
    """sid -> word for every location value the vox dialog rules test (the speech category words + their compounds)"""
    idx = json.load(open(os.path.join(GAME, "build", "pc", "main", "speech1", "english.xvag-index.json")))
    w = set()
    for k in idx:
        m = re.match(r"^[a-z]+-gen-enmy-(?:callout-loc|srch-loc|srch-check-in-loc|patrol-loc)-(.+?)-(?:pr|sp|annnc|cmd|pair|awr|unwr|frstrtd)", k)
        if m:
            w.add(m.group(1))
    w |= {"on-train", "on-boat", "in-building", "in-the-shop", "in-garage", "inside", "outside", "indoor", "outdoor", "overall", "building",
          "shop", "parking", "stairs", "upstairs", "downstairs", "alley", "smoke", "under", "above", "below", "near", "far", "fence", "van",
          "gas-station", "garage", "house", "store", "street", "streets", "lot", "parking-lot", "room", "office", "bathroom", "kitchen",
          "hallway", "balcony", "window", "porch", "yard", "backyard", "shed", "trailer", "rubble", "ladder", "bridge", "pier", "dock",
          "tunnel", "lobby", "bank", "market", "warehouse", "container", "containers", "crates", "crate", "boxes", "stage", "tent",
          "tents", "booth", "bar", "restaurant", "cafe", "school", "gym", "classroom", "library", "church", "hospital", "pharmacy",
          "hotel", "motel", "deck", "ship", "cabin", "barn", "farm", "field", "bushes", "bush", "grass", "tree", "trees", "water",
          "rocks", "rock", "log", "logs", "hill", "ridge", "creek", "river", "beach", "dumpster", "train", "boat", "bus", "car", "cars",
          "truck", "trucks", "roof", "wall", "door", "desk", "table", "counter", "couch", "shelves", "in", "out", "abv", "blw", "bldng"}
    w |= {"in-there", "under-there", "shelf", "scaffolding", "watchtower", "behind-building", "in-the-store", "in-store", "in-shop", "in-the-shop"}
    more = set()
    for x in w:
        for p in ("", "in-", "in-the-", "on-", "on-the-", "behind-", "under-"):
            more.add(p + x)
            for n in range(1, 10):
                more.add("%s%s-%d" % (p, x, n))
    return {fnv(x): x for x in w | more}


def scan(argv):
    import dsar_list
    game = argv[argv.index("--game") + 1] if "--game" in argv else GAME
    main = os.path.join(game, "build", "pc", "main")
    words = location_words()
    by_arc = {}
    for arc, p in ingame_paks():
        by_arc.setdefault(arc, []).append(p)
    res, npak = {}, 0
    for arc, paks in sorted(by_arc.items()):
        ap = os.path.join(main, arc)
        if not os.path.exists(ap):
            print("missing archive", arc)
            continue
        d, ent, bs, bsz = dsar_list.open_files(ap)
        for p in paks:
            if p not in ent:
                continue
            data = dsar_list.extract(d, ent, bs, bsz, p)
            npak += 1
            if b"rgn-vox-" not in data:
                continue
            lv = p[len("pak68/"):-len("-ingame.pak")]
            try:
                rr = regions_of(data, words)
            except Exception as e:            # noqa: BLE001 - a pak we cannot parse is reported, not fatal
                print("  %s: %s" % (lv, e))
                continue
            if rr:
                res[lv] = {"archive": arc, "regions": rr}
                print("%-28s %-60s %4d vox regions" % (arc, lv, len(rr)))
    json.dump(res, open(OUT, "w"), indent=0)
    print("%d paks read, %d with vox regions, %d regions -> %s" % (npak, len(res), sum(len(v["regions"]) for v in res.values()), OUT))


def word_of(r):
    """the location word: the sid tag value, else the name's <tag> part"""
    for k, kind, v in r["tags"]:
        if kind == "sid" and not re.fullmatch(r"[0-9a-f]{16}", v):
            return v
    m = re.match(r"rgn-vox-loc-(?:spec|gen)-.*?-([a-z]+(?:-[a-z]+)?)-\d+$", r["name"])
    return m.group(1) if m else None


def words(argv):
    import collections
    d = json.load(open(OUT))
    c = collections.Counter()
    keys = collections.Counter()
    for lv, e in d.items():
        for r in e["regions"]:
            c[("spec" if "-spec-" in r["name"] else "gen" if "-gen-" in r["name"] else "other", word_of(r))] += 1
            for k, kind, v in r["tags"]:
                keys[(k, kind)] += 1
    for (kind, w), n in sorted(c.items(), key=lambda x: (x[0][0], -x[1])):
        print("%-5s %-16s %d" % (kind, w, n))
    print(keys.most_common())


# MP map -> the stock levels whose rgn-vox-loc regions describe its ground (same world + same coordinates; checked by the
# map's own spawn / respawn / box points: loc_regions.py maps prints the hits). Region coordinates of different SP worlds
# overlap, so a box test alone picks wrong levels: the family list is explicit.
FAMILIES = {
    "shipyard":            ["t2r-assault-shipyard-layout-1-audio", "t2r-assault-shipyard-layout-2-audio", "t2r-assault-shipyard-layout-3-audio",
                            "t2r-assault-shipyard-layout-raining-0-audio"],
    "resort":              ["t2r-assault-resort-layout-1-audio", "san-streets-pool-script"],
    "forest":              ["t2r-assault-forest-layout-0-audio", "nor-scar-burial-combat-script"],
    "gas-station":         ["t2r-assault-capitol-hill-layout-0-audio", "wat-capitol-hill-script"],
    "capitol-shops":       ["t2r-assault-capitol-hill-layout-0-audio", "wat-capitol-hill-script"],
    "hospital":            ["t2r-assault-hospital-layout-1-audio", "t2r-assault-hospital-layout-2-audio", "nor-infiltrate-hospital-script"],
    "hospital-ellie":      ["t2r-assault-hospital-layout-1-audio", "t2r-assault-hospital-layout-2-audio", "nor-infiltrate-hospital-script"],
    "seraphite-camp":      ["t2r-assault-logging-camp-layout-1-audio", "t2r-assault-logging-camp-layout-2-audio", "sle-scar-island-logging-camp-script"],
    "rescue-jesse-houses": ["t2r-assault-res-jessie-houses-layout-1-audio", "t2r-assault-res-jessie-houses-layout-2-audio",
                            "t2r-assault-res-jessie-houses-layout-3-audio", "res-neighborhood-fight-houses-script"],
    "school":              ["joe-school-fight-script", "t2r-joe-school-survival-script", "joe-school-science-dept-script"],
    "train-station":       ["san-streets-train-station", "san-streets-script", "san-streets-spikes-script", "san-streets-resort-script"],
    "overpass":            ["t2r-defense-overpass-audio", "afm-highway-script"],
    "jackson-market":      ["t2r-survival-supermarket-audio", "pat-supermarket-script", "pat-supermarket-infected-script"],
    "downtown":            ["sea-hub-explore-script", "sea-hub-courthouse-carpark", "t2r-survival-police-office-audio", "t2r-survival-police-basement-audio",
                            "t2r-assault-courthouse-carpark-boss-audio"],
    "into-the-city":       ["flo-convention-center-script", "flo-into-the-city"],
    "outpost":             ["san-outpost-script"],
    "wilds-houses":        ["san-infected-wilds-script", "san-infected-wilds-suburbs-script"],
    "jackson-suburbs":     ["pat-suburbs-script"],
    "chase":               ["sle-pier-cruise-terminal-script", "sle-pier-through-building-script"],
    "p1-bookstore":        [],                                  # Part I levels: no TLOU2 vox regions
    "p1-plaza":            [],
}
LAYOUTS = os.path.join(ROOT, "tools", "maps", "layouts")


def _layout_box(key, pad=15.0):
    p = os.path.join(LAYOUTS, key + ".json")
    if not os.path.exists(p):
        return None
    pts = []
    for v in json.load(open(p)).get("layout", {}).values():
        if isinstance(v, dict) and "pos" in v:
            pts.append(v["pos"])
        elif isinstance(v, list):
            pts += [x["pos"] for x in v if isinstance(x, dict) and "pos" in x]
    if not pts:
        return None
    return ([min(q[0] for q in pts) - pad, min(q[1] for q in pts) - pad, min(q[2] for q in pts) - pad],
            [max(q[0] for q in pts) + pad, max(q[1] for q in pts) + pad + 5, max(q[2] for q in pts) + pad])


def norm_word(w):
    """region value -> speech word: strip the instance number (in-house-2 -> in-house), map to the category words"""
    if w is None:
        return None
    w = re.sub(r"-\d+$", "", w)
    return {"in-house": "house", "in-building": "bldng", "building": "bldng", "in-garage": "garage", "in-shop": "shop", "in-the-shop": "shop",
            "in-store": "store", "in-the-store": "store", "in-there": "in", "inside": "in", "outside": "out", "under-there": "under",
            "upstairs": "abv", "downstairs": "blw", "stairs": "stairs", "shelf": "shelves", "on-train": "train", "on-boat": "boat"}.get(w, w)


def maps(argv):
    """per MP map: the loc regions of its level family whose centre lies in the map's play box (layout points + 15 m)"""
    d = json.load(open(OUT))
    out = {}
    for key, fam in FAMILIES.items():
        box = _layout_box(key)
        vols = []
        for lv in fam:
            for r in d.get(lv, {}).get("regions", []):
                if not r["name"].startswith("rgn-vox-loc") or r["lo"] is None:
                    continue
                c = [(r["lo"][t] + r["hi"][t]) / 2 for t in range(3)]
                if box and not all(box[0][t] <= c[t] <= box[1][t] for t in range(3)):
                    continue
                kind = "spec" if "-spec-" in r["name"] else "gen"
                sid = [v for k, kind_, v in r["tags"] if kind_ in ("sid", "str") and k.startswith("vox-region")]
                vols.append({"level": lv, "name": r["name"], "kind": kind, "keys": [k for k, kd, v in r["tags"] if k.startswith("vox-region")],
                             "value": sid[0] if sid else None, "word": norm_word(sid[0] if sid else None), "prio": r["prio"],
                             "lo": r["lo"], "hi": r["hi"], "planes": r["planes"]})
        # the same region in several layouts (shipyard 1/2/3): keep one per name + box
        seen, uniq = set(), []
        for v in vols:
            k = (v["name"], tuple(v["lo"]), tuple(v["hi"]))
            if k not in seen:
                seen.add(k)
                uniq.append(v)
        out[key] = {"box": box, "levels": fam, "volumes": uniq}
        import collections
        wc = collections.Counter(v["word"] or "?" for v in uniq)
        print("%-20s %4d volumes  %s" % (key, len(uniq), " ".join("%s:%d" % x for x in sorted(wc.items()))))
    json.dump(out, open(MAPS_OUT, "w"), indent=0)
    print("->", MAPS_OUT)


def inside(v, p, grow=0.0):
    """point in a region: inside any of its convex volumes (n.p <= d + grow for every face)"""
    return any(all(f[0] * p[0] + f[1] * p[1] + f[2] * p[2] <= f[3] + grow for f in vol) for vol in v["planes"])


TIER = {"vox-region-specific": 0, "vox-region-general-3": 1, "vox-region-general-2": 2, "vox-region-general-1": 3, "vox-region-general": 4}
NO_LINE = {"overall", None}


def locate(vols, p, near=1.5):
    """the location word of a point (the prototype of the ext's lookup): a specific object region holding the point (or within
    `near` m of it), smallest first; else the deepest general region (general-3 > -2 > -1 > general). 'overall' = no line."""
    best = None
    for v in vols:
        if v["word"] in NO_LINE:
            continue
        spec = v["kind"] == "spec"
        if not inside(v, p, near if spec else 0.0):
            continue
        tier = min((TIER.get(k, 4) for k in v["keys"]), default=4)
        size = 1.0
        for t in range(3):
            size *= max(0.1, v["hi"][t] - v["lo"][t])
        key = (0 if spec else 1, tier if not spec else 0, size)
        if best is None or key < best[0]:
            best = (key, v)
    return best[1] if best else None


def lookup(argv):
    """every layout point of each map (intro / respawn / box / healthkit spots) -> the word the callout would use"""
    import collections
    d = json.load(open(MAPS_OUT))
    for key, m in d.items():
        p = os.path.join(LAYOUTS, key + ".json")
        if not m["volumes"] or not os.path.exists(p):
            continue
        pts = []
        for name, v in json.load(open(p)).get("layout", {}).items():
            vs = [v] if isinstance(v, dict) else v if isinstance(v, list) else []
            pts += [(name, x["pos"]) for x in vs if isinstance(x, dict) and "pos" in x]
        c = collections.Counter()
        for name, q in pts:
            q = [q[0], q[1] + 1.0, q[2]]                     # chest height
            v = locate(m["volumes"], q)
            c[v["word"] if v else "-"] += 1
        print("%-20s %3d points: %s" % (key, len(pts), " ".join("%s:%d" % x for x in c.most_common())))


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else "scan"
    {"scan": scan, "maps": maps, "words": words, "lookup": lookup}[cmd](sys.argv[2:])
