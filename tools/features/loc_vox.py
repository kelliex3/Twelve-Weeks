"""Team location callouts (previews/loc-callouts-1210/DESIGN.md): the stock TLOU2 location takes as our own vox-info records,
plus the per-map location volumes, in ONE generated header for t2r-ext (tools/ext/vox_loc.h).

  python loc_vox.py gen        # data/loc_lines.json + data/loc_map_volumes.json -> data/vox_loc.json + tools/ext/vox_loc.h

Read only on the game install (speech index, subtitles, speech archives). Runs at idle priority.

Families (VXL_F_*):
  SEEN  callout-loc-<w>-pr              "By the truck!"            no pronoun: any target
  GONEF prst-trgt-mssng-<w>-pr          "She went behind the truck!"   female target
  GONEN prst-trgt-mssng-<w>-plrl-pr     "They went behind the truck!"  male target ("they" = the neutral form)
  HIM   WLF only: "There he is!" / "He's over there!" / "That's him!" / "I just saw him!" (the Jesse hunt in Houses),
        said before a SEEN line for a male target (two whole lines back to back, no cut)
Word "away" = the word-less lost-sight takes ("She went that way!" / "I saw 'em go that way!").

A word a faction has no takes for borrows another word's records (SUBST), so the ext never meets a hole it did not expect;
a family with no takes for a word (desk has no lost-sight line) has count 0 and the ext falls back to SEEN.
Records: dc_data_patches.patch_vox_loc clones one vox-info record per take (the same template as the team lines).
"""
import collections
import json
import os
import re
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
os.environ.setdefault("T2R_GAMEBIN", os.path.join(ROOT, "re", "gamebin"))
os.environ.setdefault("T2_GAME", "C:/Games/The Last of Us Part II Remastered")
import vox_lines as V  # noqa: E402
import loc_regions as LR  # noqa: E402

LINES = os.path.join(HERE, "data", "loc_lines.json")
VOLS = os.path.join(HERE, "data", "loc_map_volumes.json")
DATA = os.path.join(HERE, "data", "vox_loc.json")
HEADER = os.path.join(ROOT, "tools", "ext", "vox_loc.h")

FAMS = ["SEEN", "GONEF", "GONEN", "HIM"]
CAP = 6                                     # takes per (faction, gender, voice, family, word)
# words the ext uses without a volume (relative calls, every map): up / down there, the word-less lost-sight takes
RELATIVE = ["abv", "blw", "away", "stairs", "grass"]   # (grass: no map volume - the ext probes tall-grass collision, locvox.c lv_grass_probe)
# a word with no takes in a faction -> the words tried in its place (DESIGN.md section 1)
SUBST = {"fence": ["wall"], "van": ["truck"], "shop": ["store", "bldng"], "store": ["shop", "bldng"], "trees": ["tree"], "bushes": ["bush"],
         "in-gas-station": ["gas-station", "bldng"], "gas-station": ["bldng"], "on-boat": ["boat"],
         "in-the-building": ["bldng"], "bank": ["bldng"], "classroom": ["in"], "hallway": ["in"]}
# MP map key (loc_map_volumes.json) -> MF_MAPS index (t2r-ext.c, = tools/daemon.py MAPS + SP_MAPS)
MF_INDEX = {"forest": 0, "gas-station": 1, "school": 2, "shipyard": 3, "resort": 4, "seraphite-camp": 5, "rescue-jesse-houses": 6,
            "hospital": 7, "hospital-ellie": 7, "train-station": 12, "downtown": 13, "jackson-suburbs": 15, "outpost": 16, "p1-bookstore": 17,
            "wilds-houses": 18, "capitol-shops": 19, "into-the-city": 20, "overpass": 21, "chase": 22, "jackson-market": 23, "p1-plaza": 24}
MF_NMAPS = 25
HIM_TEXTS = {"He's over there!", "There he is!", "That's him!", "I just saw him!"}     # ("He's down there!" only fits a target below: left out)
HIM_CATS = re.compile(r"^gam-res-neighborhood-fight-houses-(gunshots-pr|spj)-\d{3}$")


def idle():
    try:
        import ctypes
        ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x40)   # IDLE_PRIORITY_CLASS
    except Exception:
        pass


def takes_of(rows, fac, fam, word):
    """{gender: [take]} of one family + word, pronoun-filtered"""
    if fam == "SEEN":
        want = [("callout-loc", word, "pr")]
        ok = {"none"}
    elif fam == "GONEF":
        want = [("prst-trgt-mssng", "pr", "")] if word == "away" else [("prst-trgt-mssng", word, "pr")]
        ok = {"she"}
    else:
        want = [("prst-trgt-mssng", "plrl", "pr")] if word == "away" else [("prst-trgt-mssng", word, "plrl-pr")]
        ok = {"they"}
    out = collections.defaultdict(list)
    for r in rows:
        if r["fac"] == fac and (r["fam"], r["word"], r["form"]) in want:
            for t in r["takes"]:
                if t["pron"] in ok:
                    out[t["g"]].append(t)
    return out


def gen(argv):
    idle()
    rows = json.load(open(LINES))
    vols = json.load(open(VOLS))
    sd = os.path.join(V.GAME, "build", "pc", "main", "speech1")
    idx = json.load(open(os.path.join(sd, "english.xvag-index.json")))
    texts = V.all_texts(idx)
    eng = V.psarc_names(os.path.join(sd, "english.psarc"))

    # the words: every volume word of the covered maps + the relative ones
    used = collections.Counter()
    for m in vols.values():
        for v in m["volumes"]:
            if v["word"] not in LR.NO_LINE:
                used[v["word"]] += 1
    words = sorted(set(used) | set(RELATIVE))
    real = {}                                       # (fac, fam, word) -> {g: takes}
    for fac in V.FACTIONS:
        for fam in ("SEEN", "GONEF", "GONEN"):
            for w in words:
                t = takes_of(rows, fac, fam, w)
                if t:
                    real[(fac, fam, w)] = t
    # alias: a word without takes in a faction -> the first SUBST word that has them (per family; SEEN decides when the word is kept)
    alias = {}
    for fac in V.FACTIONS:
        for fam in ("SEEN", "GONEF", "GONEN"):
            for w in words:
                if (fac, fam, w) in real:
                    continue
                for s in SUBST.get(w, []):
                    if (fac, fam, s) in real:
                        alias[(fac, fam, w)] = s
                        break
    keep = [w for w in words if w in RELATIVE or any((f, fam, w) in real or (f, fam, w) in alias for f in V.FACTIONS for fam in ("SEEN", "GONEF", "GONEN"))]
    dropped = sorted(set(words) - set(keep))
    words = keep
    W = {w: i for i, w in enumerate(words)}

    recs = []
    for fi, fac in enumerate(V.FACTIONS):
        for g in "mf":
            for v in V.VOICES:
                pre = "%s%s%s" % (fac, g, v)
                for fam in ("SEEN", "GONEF", "GONEN"):
                    for w in words:
                        if (fac, fam, w) not in real:
                            continue
                        ts = sorted((t for t in real[(fac, fam, w)].get(g, []) if v in t["voices"]), key=lambda t: t["n"])[:CAP]
                        for k, t in enumerate(ts):
                            sp = "%s-gen-enmy-%s-%03d" % (pre, t["cat"], t["n"])
                            if idx.get(sp, [None])[0] not in eng:
                                continue
                            recs.append({"fac": fac, "g": g, "v": v, "fam": fam, "word": w, "speech": sp, "text": texts.get(sp, t["text"]).strip(),
                                         "id": "t2r-vox-loc-%s-%d-%s-%02d" % (pre, FAMS.index(fam), w, k + 1)})
                if fac == "mlt":
                    hk = sorted(k for k in idx if k.startswith(pre + "-gam-") and HIM_CATS.match(k[len(pre) + 1:]) and texts.get(k, "").strip() in HIM_TEXTS
                                and idx[k][0] in eng)
                    for k, sp in enumerate(hk):
                        recs.append({"fac": fac, "g": g, "v": v, "fam": "HIM", "word": "away", "speech": sp, "text": texts[sp].strip(),
                                     "id": "t2r-vox-loc-%s-3-he-%02d" % (pre, k + 1)})
    # durations: the HIM lead-ins are measured (the chain starts when the lead's voice ends); the rest are estimated from the subtitle (VX_DUR rule)
    import speech_dur
    old = {r["id"]: r.get("dur") for r in json.load(open(DATA))} if os.path.exists(DATA) else {}
    arc = speech_dur.Psarc(os.path.join(sd, "english.psarc"))
    with tempfile.TemporaryDirectory() as tmp:
        for r in recs:
            if r["fam"] == "HIM":
                r["dur"] = old.get(r["id"]) or speech_dur.active_ms(arc, idx[r["speech"]][0], tmp)
            else:
                r["dur"] = 350 + 66 * len(r["text"])
    json.dump(recs, open(DATA, "w"), indent=0)

    # per voice language: 1 = the record has a stream there (a missing one would be played in English: skipped by the ext)
    langs = []
    for fn in ["english.psarc"] + [x for x in sorted(os.listdir(sd)) if x.endswith(".psarc") and x != "english.psarc"]:
        lang = os.path.splitext(fn)[0]
        have = eng if lang == "english" else V.psarc_names(os.path.join(sd, fn))
        langs.append((lang, [1 if (idx[r["speech"]][0] in have if lang == "english" else (idx[r["speech"]][0] not in eng or idx[r["speech"]][0] in have)) else 0
                             for r in recs]))

    # ranges [fac][g][v][fam][word] = {first, count}; aliases copy the range of the word they borrow
    rng = {}
    for i, r in enumerate(recs):
        key = (V.FACTIONS.index(r["fac"]), "mf".index(r["g"]), V.VOICES.index(r["v"]), FAMS.index(r["fam"]), W[r["word"]])
        f, c = rng.get(key, (i, 0))
        rng[key] = (f, c + 1)
    for (fac, fam, w), s in alias.items():
        if w not in W:
            continue
        for g in range(2):
            for v in range(4):
                src = rng.get((V.FACTIONS.index(fac), g, v, FAMS.index(fam), W[s]))
                if src:
                    rng[(V.FACTIONS.index(fac), g, v, FAMS.index(fam), W[w])] = src

    o = ["// GENERATED by tools/features/loc_vox.py gen - do not edit. Team location callouts (previews/loc-callouts-1210/DESIGN.md, t2r-ext locvox.c).",
         "// VXL_LINES[i] = fnv64 id of a vox-info record of the mod's greenlight module (dc_data_patches.patch_vox_loc), played through `say` like the team lines.",
         "// VXL_RANGE[faction 0 Seraphite / 1 WLF][gender 0 male / 1 female speaker][voice a..d][family][word] = {first, count} in VXL_LINES (a substituted word",
         "// points at the records of the word it borrows). VXL_FAM[i] / VXL_WORD[i] / VXL_K[i] = family, word, position in its range: the receiver re-picks",
         "// the same family + word + position for the faction / gender / voice it shows the speaker in.",
         "#define VXL_NFAM %d" % len(FAMS)]
    for i, f in enumerate(FAMS):
        o.append("#define VXL_F_%s %d" % (f, i))
    o.append("#define VXL_NWORD %d" % len(words))
    for w in words:
        o.append("#define VXL_W_%s %d" % (re.sub(r"[^A-Za-z0-9]", "_", w).upper(), W[w]))
    o.append("static const char *const VXL_WORDS[VXL_NWORD] = {%s};" % ", ".join('"%s"' % w for w in words))
    o.append("static const uint64_t VXL_LINES[] = {")
    for r in recs:
        o.append("    0x%016xULL,   // %s <- %s %s" % (V.fnv(r["id"]), r["id"], r["speech"], r["text"].replace("*/", "").replace("\n", " ")))
    o.append("};")
    o.append("#define VXL_N %d" % len(recs))
    o.append("static const uint8_t VXL_FAM[] = {%s};" % ",".join(str(FAMS.index(r["fam"])) for r in recs))
    o.append("static const uint8_t VXL_WORD[] = {%s};" % ",".join(str(W[r["word"]]) for r in recs))
    ks = []
    for i, r in enumerate(recs):
        f, _ = rng[(V.FACTIONS.index(r["fac"]), "mf".index(r["g"]), V.VOICES.index(r["v"]), FAMS.index(r["fam"]), W[r["word"]])]
        ks.append(i - f)
    o.append("static const uint8_t VXL_K[] = {%s};" % ",".join(str(k) for k in ks))
    o.append("static const uint8_t VXL_FGV[] = {%s};   // the record's speaker: faction * 8 + gender * 4 + voice" % ",".join(
        str(V.FACTIONS.index(r["fac"]) * 8 + "mf".index(r["g"]) * 4 + V.VOICES.index(r["v"])) for r in recs))
    o.append("static const uint16_t VXL_DUR[] = {%s};" % ",".join(str(r["dur"]) for r in recs))
    o.append("static const uint16_t VXL_RANGE[2][2][4][VXL_NFAM][VXL_NWORD][2] = {")
    for f in range(2):
        for g in range(2):
            for v in range(4):
                fams = []
                for fm in range(len(FAMS)):
                    fams.append("{%s}" % ",".join("{%d,%d}" % rng.get((f, g, v, fm, wi), (0, 0)) for wi in range(len(words))))
                o.append("  [%d][%d][%d] = {%s}," % (f, g, v, ", ".join(fams)))
    o.append("};")
    for lang, vals in langs:
        o.append("static const uint8_t VXL_AVAIL_%s[] = {%s};" % (V.cid(lang), ",".join(str(x) for x in vals)))
    o.append("static const struct { const char *name; const uint8_t *tab; } VXL_LANGS[] = {%s};" % ", ".join('{"%s", VXL_AVAIL_%s}' % (lang, V.cid(lang)) for lang, _ in langs))

    # ---- the volumes: per MF map, every region of its level family whose word is kept
    TIER = {"vox-region-specific": 0, "vox-region-general-3": 1, "vox-region-general-2": 2, "vox-region-general-1": 3, "vox-region-general": 4}
    regs, subs, faces = [], [], []
    per_map = collections.defaultdict(list)
    for key, m in vols.items():
        mi = MF_INDEX.get(key)
        if mi is None:
            continue
        for v in m["volumes"]:
            if v["word"] not in W or not v["planes"]:
                continue
            per_map[mi].append(v)
    mapr = []
    nskip = 0
    for mi in range(MF_NMAPS):
        first = len(regs)
        seen = set()
        for v in per_map.get(mi, []):
            k = (v["name"], tuple(v["lo"]), tuple(v["hi"]))
            if k in seen:                   # (hospital + hospital-ellie share their levels)
                continue
            seen.add(k)
            spec = v["kind"] == "spec"
            tier = 0 if spec else min((TIER.get(x, 4) for x in v["keys"]), default=4)
            s0 = len(subs)
            for vol in v["planes"]:
                if not vol or len(vol) > 255:
                    nskip += 1
                    continue
                subs.append((len(faces), len(vol)))
                faces += [tuple(f[:4]) for f in vol]
            if len(subs) == s0:
                continue
            size = 1.0
            for t in range(3):
                size *= max(0.1, v["hi"][t] - v["lo"][t])
            regs.append((W[v["word"]], tier, 1 if spec else 0, len(subs) - s0, s0, v["lo"], v["hi"], size, v["name"]))
        mapr.append((first, len(regs) - first))
    o.append("// ---- location volumes (loc_regions.py maps -> data/loc_map_volumes.json): a region = its convex sub-volumes; a point is in a sub-volume when")
    o.append("// n.p <= d for every face. tier 0 = specific (an object: car, counter ...), 1..4 = general-3 / -2 / -1 / general (room > building > area).")
    o.append("typedef struct { uint8_t word, tier, spec, nsub; uint16_t sub0; float lo[3], hi[3], size; } vxl_reg_t;")
    o.append("typedef struct { uint16_t face0; uint8_t nface; } vxl_sub_t;")
    o.append("static const vxl_reg_t VXL_REG[] = {")
    for r in regs:
        o.append("    {%d, %d, %d, %d, %d, {%.4ff, %.4ff, %.4ff}, {%.4ff, %.4ff, %.4ff}, %.2ff},   // %s" % (r[0], r[1], r[2], r[3], r[4], *r[5], *r[6], r[7], r[8]))
    o.append("};")
    o.append("static const vxl_sub_t VXL_SUB[] = {%s};" % ",".join("{%d,%d}" % s for s in subs))
    o.append("static const float VXL_FACE[][4] = {")
    for i in range(0, len(faces), 4):
        o.append("    " + " ".join("{%.6ff,%.6ff,%.6ff,%.4ff}," % f for f in faces[i:i + 4]))
    o.append("};")
    o.append("static const uint16_t VXL_MAP[%d][2] = {%s};   // MF_MAPS index -> {first, count} in VXL_REG" % (MF_NMAPS, ",".join("{%d,%d}" % m for m in mapr)))
    open(HEADER, "w", newline="\n").write("\n".join(o) + "\n")

    c = collections.Counter((r["fac"], r["fam"]) for r in recs)
    print("words %d (dropped, no takes in any faction: %s)" % (len(words), " ".join(dropped) or "-"))
    print("aliases:", " ".join("%s/%s:%s->%s" % (f, fm, w, s) for (f, fm, w), s in sorted(alias.items()) if w in W))
    print("records %d: %s" % (len(recs), " ".join("%s/%s:%d" % (f, fm, n) for (f, fm), n in sorted(c.items()))))
    print("regions %d, sub-volumes %d, faces %d (skipped %d empty / oversized)" % (len(regs), len(subs), len(faces), nskip))
    print("maps:", " ".join("%d:%d" % (i, n) for i, (_, n) in enumerate(mapr) if n))
    print("->", DATA, HEADER, "(%d bytes)" % os.path.getsize(HEADER))


def records():
    """[(vox-info id, speech key)] for dc_data_patches.patch_vox_loc"""
    return [(r["id"], r["speech"]) for r in json.load(open(DATA))]


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else "gen"
    {"gen": gen}[cmd](sys.argv[2:])
