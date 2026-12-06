"""Level meshes painted with the Level Editor's grass painter -> actor props in the map build.

The grass painter (SceneEditor MainWindow.GrassPaint.cs, Core/LevelMeshArt.cs) places SimpleObject spawners whose art group is
`t2r-lv-<asset>`: <asset> = a mesh of the open map's own levels (grass, leaves, reeds, bushes), lower case, every character other than
a-z 0-9 - _ written as '-'.  The game has no actor of that name, and copying level placement records crashed clients
(re/maps/level-edit.md), so every painted kind becomes an actor pak of its own here:

  donor     actor97/res-downhill-grass_big-bluestem-1m-a (static grass, 3 LODs, one physical-blend material, no ragdoll bodies)
  geometry  the level prototype's LOD0 / LOD1 / LOD2 submeshes that share LOD0's material (a LOD drawn with another material, the
            camera-facing cards of grass-field-b-lod, would show the wrong texture: the last LOD with LOD0's material is repeated),
            merged per LOD, in the prototype's own space (level submeshes are local, the placement matrix takes them to the world),
            through tools/models/mesh_replace.py into the donor's three submeshes
  wind      the donor's stream 70 (blade root pivot x / y / z per vertex) gets the level mesh's float stream 6 (the same pivots);
            other donor streams copy the record of donor vertex 0; every vertex is skinned 100 % to joint 0 (no bending bones)
  textures  the donor material's BaseColor01 / Normal01 / Transparency01 slots take the level material's textures of the same slot
            when format and stub size agree: the VRAM hash (every copy of it in the pak) and the embedded 64x64 stub.  The full
            resolution copy streams from the game's texture dictionaries by hash, as it does for the level itself; Generic01 is
            swapped only when both name the same map kind (bluestem's is a height map)
  scale     the game ignores a spawner's Scale (tools/maps/scaled_props.py), so each 0.1 step of a painted scale is a copy of its own
            (positions and pivots x scale, boxes follow)
  collision none: the donor's collision item is renamed (`xollision.<donor>`), so the actor's `collision.<name>` lookup finds nothing,
            like the stock leaf props that have no collision item at all
  names     `t2r-lv-<asset>-sNN` (NN = scale x 10) when it fits the donor's 36 characters (rename_pak writes names in place),
            else `t2r-lv-<10 hex of sha1(art)>-sNN`

Map build (tools/features/build_dll.py, after the level pak copies and the sp maps registry): stage() looks at every staged
pak68/*-ingame.pak; for the painted spawners it builds the actor paks (cache: re/maps/level-props-cache), writes actor97/<name>.pak,
rewrites the spawners' art to the built names (tools/maps/editor_edit.ps1 set_art; kinds whose mesh is not found in the map's levels
are removed and reported), lists `actor <name>` in the pak68.txt block that loads the pak (stock maps: to1-pvp-<map>; sp maps: their own
block, whose `actor t2r-lv-<asset>` lines from sp_maps props are replaced) and adds the paks to the manifest.  T2R_LEVEL_PROPS=0 = off.

  python level_props.py show <map key>                   painted kinds of the map's level pak, their source meshes and actor names
  python level_props.py build <map key> <asset> [scale] [--out DIR]      one actor pak by hand (+ a read-back report)
  python level_props.py stage-test <stage dir>           stage() on a folder with pak68.txt + pak68/*-ingame.pak (offline check)
"""
import glob
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)
for _p in (HERE, os.path.join(TOOLS, "models"), os.path.join(TOOLS, "features")):
    if _p not in sys.path:
        sys.path.insert(0, _p)

PREFIX = "t2r-lv-"
DONOR = "res-downhill-grass_big-bluestem-1m-a"
SWAP_SLOTS = ("g_tNdFetchBaseColor01Map", "g_tNdFetchNormal01Map", "g_tNdFetchTransparency01Map")
GENERIC = "g_tNdFetchGeneric01Map"
MAP_KINDS = ("height", "ao", "mask", "rough", "spec", "gloss")
PIVOT_STREAM, LEVEL_PIVOT_STREAM = 70, 6
LOD_RX = re.compile(r"\|(?:[A-Za-z]+_)?LOD_?(\d)\|", re.I)
EDIT_PS1 = os.path.join(HERE, "editor_edit.ps1")
DUMP_PS1 = os.path.join(HERE, "editor_dump.ps1")


def art_of(asset):
    """the editor's LevelMeshArt.ArtOf"""
    return PREFIX + "".join(c if (c.isascii() and c.isalnum()) or c in "-_" else "-" for c in asset.lower())


def scale_step(scale):
    """painted scale (number or [x, y, z]) -> 1..99 (x 0.1)"""
    if isinstance(scale, (list, tuple)):
        scale = float(np.mean([abs(float(v)) for v in scale]))
    return int(min(99, max(1, round(float(scale) * 10))))


def final_name(art, scale):
    st = scale_step(scale)
    name = "%s-s%02d" % (art, st)
    if len(name) > len(DONOR):
        name = "%s%s-s%02d" % (PREFIX, hashlib.sha1(art.encode()).hexdigest()[:10], st)
    return name


def fnv(s):
    h = 0xCBF29CE484222325
    for c in s.encode():
        h = ((h ^ c) * 0x100000001B3) & (2 ** 64 - 1)
    return h


# ---------------------------------------------------------------- paths / caches

def _main_root():
    try:
        import level_edit as le
        return le.MAIN
    except Exception:
        return os.path.dirname(TOOLS)


def cache_dir():
    d = os.environ.get("T2R_LEVEL_PROPS_CACHE") or os.path.join(_main_root(), "re", "maps", "level-props-cache")
    os.makedirs(d, exist_ok=True)
    return d


_DONOR = {}


def donor_pak():
    if "d" not in _DONOR:
        f = os.path.join(cache_dir(), "_donor", DONOR + ".pak")
        if not os.path.exists(f):
            import prop_lod
            os.makedirs(os.path.dirname(f), exist_ok=True)
            open(f, "wb").write(prop_lod.stock_pak(DONOR))
        _DONOR["d"] = open(f, "rb").read()
    return _DONOR["d"]


def level_pak_path(level):
    """the level's pak (copied out of the game archives once)"""
    d = os.path.join(cache_dir(), "_levels")
    f = os.path.join(d, level + ".pak")
    if not os.path.exists(f):
        import level_edit as le
        got = le.fetch(level, d, suffixes=("",))
        f = got.get("", f)
    return f


def map_levels(key):
    """geometry levels of a stock map (editor_geometry) or an sp map (sp_maps.json)"""
    import editor_geometry
    return editor_geometry.levels(key)


def key_of_pak(stem):
    """'to1-pvp-resort-ingame' -> map key (stock maps by editor_stock.STOCK, sp maps by sp_maps_build specs); None = unknown"""
    import editor_stock
    for k, v in editor_stock.STOCK.items():
        if "to1-pvp-%s-ingame" % v["pak"] == stem:
            return k
    try:
        import sp_maps_build
        for m in sp_maps_build.specs():
            if m["pak"] + "-ingame" == stem:
                return m["key"]
    except Exception:
        pass
    return None


# ---------------------------------------------------------------- level side

_PAKS = {}


def _load(path_or_bytes):
    import ndpak
    if isinstance(path_or_bytes, (bytes, bytearray)):
        import armour_paks
        return armour_paks._load(bytes(path_or_bytes))
    k = (os.path.abspath(path_or_bytes), os.path.getmtime(path_or_bytes))
    if k not in _PAKS:                                  # one level pak serves every kind painted from it
        if len(_PAKS) > 3:
            _PAKS.clear()
        _PAKS[k] = ndpak.Pak(path_or_bytes)
    return _PAKS[k]


def _ma(name):
    m = re.search(r"/([^/|]+)\.ma\|", name)
    return m.group(1) if m else None


def level_index(path):
    """{art: [submesh index]} of a level pak (cached next to it by size + mtime)"""
    st = os.stat(path)
    idx = path + ".lvprops.json"
    sig = "%d-%d" % (st.st_size, int(st.st_mtime))
    if os.path.exists(idx):
        j = json.load(open(idx))
        if j.get("sig") == sig:
            return j["arts"]
    p = _load(path)
    arts = {}
    for i, sm in enumerate(p.submeshes):
        ma = _ma(sm["name"])
        if not ma or "shadowproxy" in sm["name"].lower():
            continue
        for a in {art_of(ma), art_of(re.sub(r"-\d+$", "", ma))}:
            arts.setdefault(a, []).append(i)
    json.dump({"sig": sig, "arts": arts}, open(idx, "w"))
    return arts


def find_source(art, levels):
    """(level, pak path, [submesh indices]) of the first level that has the asset, else None"""
    for lv in levels:
        try:
            f = level_pak_path(lv)
        except BaseException as ex:          # SystemExit from fetch: the level is not in the archives
            if isinstance(ex, KeyboardInterrupt):
                raise
            continue
        subs = level_index(f).get(art)
        if subs:
            return lv, f, subs
    return None


def _stream(sm, t):
    return next((s for s in sm["streams"] if s["type"] == t), None)


def _floats(p, st, n, k):
    return np.frombuffer(bytes(p.d[st["buf"]:st["buf"] + 4 * k * n]), "<f4").reshape(n, k).astype(float)


def decode_level_mesh(p, smi):
    """P, N, T, UV, pivots (or None) of a level submesh"""
    import mesh_replace as mr
    sm = p.submeshes[smi]
    n = sm["vcount"]
    P = p.positions(sm)
    uv = _stream(sm, 65)
    if uv is not None:
        UV = np.array(p.decode_quantized(uv, n, 2), float)
    else:
        uv = _stream(sm, 1)
        if uv is not None and list(uv["bits"][:2]) == [16, 16]:          # half floats (olives-a-bush-a LOD2)
            UV = np.frombuffer(bytes(p.d[uv["buf"]:uv["buf"] + 4 * n]), "<f2").reshape(n, 2).astype(float)
        elif uv is None or sum(uv["bits"]) != 64:
            raise ValueError("submesh %d: no texture coordinates (stream 65 / float stream 1)" % smi)
        else:
            UV = _floats(p, uv, n, 2)
    fr = _stream(sm, mr.FRAME)
    if fr is None:
        raise ValueError("submesh %d: no tangent frames" % smi)
    recs = np.frombuffer(bytes(p.d[fr["buf"]:fr["buf"] + 4 * n]), "<u4")
    T = np.zeros((n, 3))
    N = np.zeros((n, 3))
    for v, rec in enumerate(recs):
        T[v], N[v] = mr._frame_decode(int(rec))
    pv = _stream(sm, LEVEL_PIVOT_STREAM)
    piv = _floats(p, pv, n, 3) if pv is not None and sum(pv["bits"]) == 96 else None
    return {"P": P, "N": N, "T": T, "UV": UV, "piv": piv, "I": np.array(p.indices(sm), np.int64).reshape(-1, 3)}


def _merge(meshes):
    out = {k: [] for k in ("P", "N", "T", "UV", "piv", "I")}
    base = 0
    for m in meshes:
        for k in ("P", "N", "T", "UV"):
            out[k].append(m[k])
        out["piv"].append(m["piv"] if m["piv"] is not None else np.column_stack([m["P"][:, 0], np.zeros(len(m["P"])), m["P"][:, 2]]))
        out["I"].append(m["I"] + base)
        base += len(m["P"])
    return {k: np.concatenate(v) for k, v in out.items()}


def source_lods(p, subs):
    """-> ([mesh for LOD 0, 1, 2], material offset, notes); the LODs share LOD0's dominant material"""
    by_lod = {}
    for i in subs:
        sm = p.submeshes[i]
        m = LOD_RX.search(sm["name"])
        by_lod.setdefault(int(m.group(1)) if m else 0, []).append(i)
    lods = sorted(by_lod)
    tri = {}
    for i in by_lod[lods[0]]:
        mat = p.submeshes[i]["material"]
        tri[mat] = tri.get(mat, 0) + p.submeshes[i]["icount"]
    mat = max(tri, key=tri.get)
    notes = []
    if len(tri) > 1:
        notes.append("LOD%d has %d materials: only the largest is kept" % (lods[0], len(tri)))
    out = []
    for lv in lods:
        same = [i for i in by_lod[lv] if p.submeshes[i]["material"] == mat]
        if same and len(out) < 3:
            m = _merge([decode_level_mesh(p, i) for i in same])
            if len(m["P"]) > 65535:
                notes.append("LOD%d: %d vertices (u16 indices): skipped" % (lv, len(m["P"])))
                continue
            out.append(m)
        elif not same:
            notes.append("LOD%d drawn with another material: not used" % lv)
    if not out:
        raise ValueError("no LOD with its first material")
    while len(out) < 3:
        out.append(out[-1])
    return out, mat, notes


def material_textures(p, off):
    """[(parameter, hash)] of a material (pak_editor pak.cpp parse_material)"""
    tl, tc = p.ptr(off + 32), p.u32(off + 276)
    out = []
    for i in range(tc if tl and tc < 256 else 0):
        e = tl + 48 * i
        par = p.cstr(p.ptr(e)) if p.ptr(e) else ""
        d = p.ptr(e + 24)
        out.append((par, p.q(d + 8) if d else 0))
    return out


# ---------------------------------------------------------------- actor pak

def _quantize_into(d, st, vals):
    """write new scale / offset of a donor stream for vals (raw values returned for mesh_replace's raw)"""
    import mesh_replace as mr
    raw, sc, of = mr._quantize(vals, st["bits"], st["scale"], st["off"])
    struct.pack_into("<4f", d, st["offset"] + 32, *sc)
    struct.pack_into("<4f", d, st["offset"] + 48, *of)
    return raw


def _swap_textures(out, lp, lmat, notes):
    """donor material slots <- level material textures (hash everywhere + embedded stub)"""
    import ndpak
    dp = _load(out)
    dmat = dp.submeshes[0]["material"]
    dtex = {t["hash"]: t for t in ndpak.textures(dp)}
    ltex = {t["hash"]: t for t in ndpak.textures(lp)}
    lslots = dict(material_textures(lp, lmat))
    layers = sorted({int(m.group(1)) for m in (re.match(r"g_tNdFetchBaseColor(\d\d)Map$", k) for k in lslots) if m})
    if layers and 1 not in layers:
        # a layered material (dead leaf piles: layer 02 only; ivy: 02 / 03 / 05 blended by vertex colour): the lowest layer's colour /
        # normal / cut-out maps stand in for the donor's layer 01 (one layer of a blend is an approximation)
        ly = layers[0]
        if any(re.match(r"g_tNdFetchTransparency\d\dMap$", k) for k in lslots) and "g_tNdFetchTransparency%02dMap" % ly not in lslots:
            raise ValueError("layered material whose cut-out map is not on its first layer (%02d)" % ly)
        for role in ("BaseColor", "Normal", "Transparency"):
            k = "g_tNdFetch%s%02dMap" % (role, ly)
            if k in lslots:
                lslots["g_tNdFetch%s01Map" % role] = lslots[k]
        notes.append("layered material: layer %02d of %s" % (ly, ["%02d" % x for x in layers]))
    lpath = {h: t["path"] for h, t in ltex.items()}
    out = bytearray(out)
    swapped = []
    for par, h in material_textures(dp, dmat):
        nh = lslots.get(par)
        if not nh or nh == h:
            continue
        if par == GENERIC:
            kd = next((k for k in MAP_KINDS if k in dtex.get(h, {}).get("path", "")), None)
            if not kd or kd not in lpath.get(nh, ""):
                continue
        elif par not in SWAP_SLOTS:
            continue
        a, b = dtex.get(h), ltex.get(nh)
        if not a or not b or (a["w"], a["h"], a["mips"]) != (b["w"], b["h"], b["mips"]) or b["size"] > a["size"]:
            notes.append("%s: level texture %016X not swapped (stub size differs)" % (par, nh))
            continue
        # the stub takes the level's format too (bluestem's opacity is an R8 distance field, grass-field-b's a BC4 map): format, byte size and
        # flags of the descriptor follow (desc +72 / +48 / +96; the rest of a 64x64 7-mip descriptor is the same), the stub bytes go
        # where the donor's were (a smaller stub leaves the donor's tail unused)
        struct.pack_into("<I", out, a["desc"] + 72, b["fmt"])
        struct.pack_into("<I", out, a["desc"] + 48, b["size"])
        struct.pack_into("<I", out, a["desc"] + 96, lp.u32(b["desc"] + 96))
        out[a["data"]:a["data"] + b["size"]] = lp.d[b["data"]:b["data"] + b["size"]]
        old, new = struct.pack("<Q", h), struct.pack("<Q", nh)
        i = out.find(old)
        while i >= 0:
            out[i:i + 8] = new
            i = out.find(old, i + 8)
        swapped.append("%s <- %s" % (par.replace("g_tNdFetch", ""), b["path"].split("/")[-2] if "/" in b["path"] else "%016X" % nh))
    done = {s.split(" ")[0] for s in swapped}
    if "BaseColor01Map" not in done:
        raise ValueError("the level material has no usable BaseColor01 texture (%s)" % sorted(lslots))
    if "Transparency01Map" not in done and any(re.match(r"g_tNdFetchTransparency\d\dMap$", k) for k in lslots):
        raise ValueError("the cut-out map is not on the layer whose colour is used (olives-a-bush-a: bark on 01, leaves on 02), or its stub does not fit")
    if "Transparency01Map" not in done:
        # an opaque level mesh (dead leaves): the donor's cut-out map would punch bluestem blades into it.  The stub becomes all 0xFF (opaque
        # in its R8 distance-field format) under a hash no texture dictionary has, so the game keeps the embedded stub
        h = next((h for par, h in material_textures(dp, dmat) if par == "g_tNdFetchTransparency01Map"), None)
        if h is not None and h in dtex:
            a = dtex[h]
            out[a["data"]:a["data"] + a["size"]] = b"\xff" * a["size"]
            old, new = struct.pack("<Q", h), struct.pack("<Q", fnv("t2r-lv-opaque-transparency"))
            i = out.find(old)
            while i >= 0:
                out[i:i + 8] = new
                i = out.find(old, i + 8)
            swapped.append("Transparency01Map <- opaque")
    return bytes(out), swapped


def _boxes(out, lo, hi):
    p = _load(out)
    out = bytearray(out)
    for name, typ, _, o in p.items:
        if typ == "LEVEL_BOUNDING_BOX_DATA":
            struct.pack_into("<3f", out, o + 64, *lo)
            struct.pack_into("<3f", out, o + 80, *hi)
    return bytes(out)


def _no_collision(out):
    """rename the collision item so `collision.<actor>` resolves to nothing (same length, hash follows)"""
    old, new = ("collision." + DONOR).encode(), ("xollision." + DONOR).encode()
    out = bytearray(out)
    n = 0
    i = out.find(old + b"\0")
    while i >= 0:
        if i == 0 or not (0x21 <= out[i - 1] <= 0x7E):
            out[i:i + len(old)] = new
            n += 1
        i = out.find(old + b"\0", i + 1)
    ho, hn = struct.pack("<Q", fnv(old.decode())), struct.pack("<Q", fnv(new.decode()))
    i = out.find(ho)
    while i >= 0:
        out[i:i + 8] = hn
        i = out.find(ho, i + 8)
    return bytes(out), n


def rename_shorter(d, old, new):
    """rename_pak.rename for a name no longer than the old one: the rest of each string becomes NUL (cstr ends there), sids follow"""
    assert len(new) <= len(old)
    d = bytearray(d)
    pre = rb"pmCollection0\.|geo\.|collision\.|skel\.|cloth\.|skel\.[\x21-\x7e]*/"
    pat = re.compile(rb"(?<![\x21-\x7e])((?:" + pre + rb")?)" + re.escape(old.encode()) + rb"((?:\.lod\d)?)(?=\x00)")
    n = 0
    for m in list(pat.finditer(bytes(d))):
        o_s = m.group().decode()
        n_s = m.group(1).decode() + new + m.group(2).decode()
        d[m.start():m.end()] = n_s.encode() + bytes(len(o_s) - len(n_s))
        h_old, h_new = struct.pack("<Q", fnv(o_s)), struct.pack("<Q", fnv(n_s))
        i = d.find(h_old)
        while i >= 0:
            d[i:i + 8] = h_new
            i = d.find(h_old, i + 8)
        n += 1
    return bytes(d), n


def build(level_path, subs, scale, name, log=None):
    """-> (actor pak bytes, report dict)"""
    import mesh_replace as mr
    lp = _load(level_path)
    lods, lmat, notes = source_lods(lp, subs)
    s = scale_step(scale) / 10.0
    donor = donor_pak()
    dp = _load(donor)
    assert len(dp.submeshes) == 3, "donor %s: %d submeshes" % (DONOR, len(dp.submeshes))
    d = bytearray(donor)
    jobs = []
    for k, (sm, m) in enumerate(zip(dp.submeshes, lods)):
        job = {"P": m["P"] * s, "N": m["N"], "T": m["T"], "UV": [m["UV"]], "J": np.zeros(len(m["P"]), np.int64), "I": m["I"]}
        pst = _stream(sm, PIVOT_STREAM)
        if pst is not None:
            job["raw"] = {PIVOT_STREAM: _quantize_into(d, pst, m["piv"] * s)}
        jobs.append((k, job))
    out = mr.replace(bytes(d), jobs)
    out, swapped = _swap_textures(out, lp, lmat, notes)
    lo = np.min([m["P"].min(0) for m in lods], 0) * s
    hi = np.max([m["P"].max(0) for m in lods], 0) * s
    out = _boxes(out, lo, hi)
    out, nc = _no_collision(out)
    if not nc:
        notes.append("donor collision item not found (left as it is)")
    out, nr = rename_shorter(out, DONOR, name)
    assert nr >= 4, "rename %s -> %s: %d names" % (DONOR, name, nr)
    rep = {"name": name, "scale": s, "lods": [int(len(m["P"])) for m in lods], "tris": [int(len(m["I"])) for m in lods],
           "box": [lo.round(3).tolist(), hi.round(3).tolist()], "textures": swapped, "notes": notes, "bytes": len(out)}
    return out, rep


def verify(data, name):
    """read-back: the pak parses, its names carry `name`, LOD0 has vertices inside its box"""
    p = _load(data)
    names = [n for n, t, _, _ in p.items if n]
    assert any(n == "geo." + name for n in names), "geo.%s missing: %s" % (name, names[:8])
    assert not any(DONOR in n for n in names if not n.startswith("xollision.")), "donor name left: %s" % [n for n in names if DONOR in n]
    P = p.positions(p.submeshes[0])
    assert P is not None and len(P) > 0 and np.isfinite(P).all()
    return {"items": len(p.items), "lod0": len(P), "box": [P.min(0).round(3).tolist(), P.max(0).round(3).tolist()]}


def built(level_path, subs, scale, name, log=print):
    """cached build() (key = level pak sig, submeshes, scale, donor, this file)"""
    st = os.stat(level_path)
    me = hashlib.sha1(open(os.path.abspath(__file__), "rb").read()).hexdigest()[:12]
    key = hashlib.sha1(json.dumps([os.path.basename(level_path), st.st_size, int(st.st_mtime), subs, scale_step(scale), DONOR, name, me]).encode()).hexdigest()[:16]
    f = os.path.join(cache_dir(), name + "-" + key + ".pak")
    if os.path.exists(f):
        return open(f, "rb").read(), json.load(open(f + ".json"))
    data, rep = build(level_path, subs, scale, name)
    verify(data, name)
    for old in glob.glob(os.path.join(cache_dir(), name + "-*.pak")):
        for x in (old, old + ".json"):
            if os.path.exists(x):
                os.remove(x)
    open(f, "wb").write(data)
    json.dump(rep, open(f + ".json", "w"), indent=1)
    return data, rep


# ---------------------------------------------------------------- spawner paks / build staging

def dump_spawners(pak):
    with tempfile.TemporaryDirectory() as td:
        o = os.path.join(td, "sp.json")
        subprocess.run(["pwsh", "-NoProfile", "-File", DUMP_PS1, "-Pak", os.path.abspath(pak), "-Out", o], check=True, stdout=subprocess.DEVNULL)
        j = json.load(open(o, encoding="utf-8-sig"))
    return j if isinstance(j, list) else [j]


def edit_spawners(pak, ops):
    with tempfile.TemporaryDirectory() as td:
        o = os.path.join(td, "ops.json")
        json.dump(ops, open(o, "w"))
        tmp = os.path.join(td, "out.pak")
        subprocess.run(["pwsh", "-NoProfile", "-File", EDIT_PS1, "-In", os.path.abspath(pak), "-Out", tmp, "-Ops", o], check=True, stdout=subprocess.DEVNULL)
        shutil.copyfile(tmp, pak)


def plan_pak(pak, levels=None, log=print):
    """-> {"set_art": [...], "remove": [...], "actors": {name: (level pak, subs, scale)}, "kinds": {art: source level or None}}"""
    stem = os.path.basename(pak)[:-4]
    sp = [s for s in dump_spawners(pak) if (s.get("art") or "").startswith(PREFIX)]
    plan = {"set_art": [], "remove": [], "actors": {}, "kinds": {}, "spawners": len(sp)}
    if not sp:
        return plan
    if levels is None:
        key = key_of_pak(stem)
        if key is None:
            log("  level props: %s: map not known (stock / sp maps): %d painted spawners removed" % (stem, len(sp)))
            plan["remove"] = [s["name"] for s in sp]
            return plan
        levels = map_levels(key)
    for s in sp:
        art = s["art"]
        if art not in plan["kinds"]:
            src = find_source(art, levels)
            plan["kinds"][art] = src
            if src is None:
                log("  level props: %s: %s is in none of the map's levels: its spawners are removed" % (stem, art))
        src = plan["kinds"][art]
        if src is None:
            plan["remove"].append(s["name"])
            continue
        nm = final_name(art, s.get("scale") or 1.0)
        plan["actors"].setdefault(nm, (src[1], src[2], s.get("scale") or 1.0))
        plan["set_art"].append({"name": s["name"], "art": nm, "scale": [1.0, 1.0, 1.0]})     # the scale is in the actor now
    return plan


def patch_registry(reg, stem, names):
    """the block that loads `package <stem>`: our `actor` lines replace any `actor t2r-lv-...` line"""
    lines = open(reg, encoding="latin1").read().split("\n")
    i = next((k for k, ln in enumerate(lines) if ln.strip() == "package " + stem), None)
    if i is None:
        raise SystemExit("level props: pak68.txt has no block with 'package %s'" % stem)
    a = i
    while a > 0 and not lines[a].startswith("level-name "):
        a -= 1
    b = i + 1
    while b < len(lines) and not lines[b].startswith("level-name "):
        b += 1
    blk = [ln for ln in lines[a:b] if not ln.startswith("actor " + PREFIX)]
    while blk and not blk[-1]:
        blk.pop()
    blk += ["actor " + n for n in sorted(names)]
    lines[a:b] = blk
    open(reg, "w", encoding="latin1", newline="\n").write("\n".join(lines).rstrip("\n") + "\n")
    return lines[a].split(" ", 1)[1]


def stage(stage_dir, paths=None, order=None, log=print, levels_of=None):
    """build-time step (module docstring); -> manifest paths of the actor paks written"""
    if os.environ.get("T2R_LEVEL_PROPS", "1") == "0":
        return []
    reg = os.path.join(stage_dir, "pak68.txt")
    written = []
    for pak in sorted(glob.glob(os.path.join(stage_dir, "pak68", "*-ingame.pak"))):
        if PREFIX.encode() not in open(pak, "rb").read():
            continue
        stem = os.path.basename(pak)[:-4]
        plan = plan_pak(pak, levels_of(stem) if levels_of else None, log)
        if not plan["spawners"]:
            continue
        os.makedirs(os.path.join(stage_dir, "actor97"), exist_ok=True)
        ok = {}
        for nm, (lpath, subs, sc) in sorted(plan["actors"].items()):
            try:
                data, rep = built(lpath, subs, sc, nm, log)
            except Exception as ex:                       # never fail a map build over painted grass: its clumps go
                log("  level props WARNING: %s not built (%s: %s): its clumps are removed" % (nm, type(ex).__name__, ex))
                continue
            open(os.path.join(stage_dir, "actor97", nm + ".pak"), "wb").write(data)
            ok[nm] = rep
            written.append("actor97/%s.pak" % nm)
            log("  level prop %s: LODs %s vertices, textures %s%s" % (nm, rep["lods"], rep["textures"] or "donor's",
                                                                       ("; " + "; ".join(rep["notes"])) if rep["notes"] else ""))
        ops = {"set_art": [x for x in plan["set_art"] if x["art"] in ok],
               "remove": plan["remove"] + [x["name"] for x in plan["set_art"] if x["art"] not in ok]}
        edit_spawners(pak, ops)
        level = patch_registry(reg, stem, ok)
        log("level props: %s: %d painted clumps, %d actors (%s block), %d removed" % (stem, len(ops["set_art"]), len(ok), level, len(ops["remove"])))
    for p in written:
        for lst in (paths, order):
            if lst is not None and p not in lst:
                last = max((i for i, x in enumerate(lst) if x.startswith("actor97/")), default=len(lst) - 1)
                lst.insert(last + 1, p)
    return written


# ---------------------------------------------------------------- command line

def main(argv):
    if len(argv) >= 2 and argv[0] == "show":
        import editor_stock
        key = argv[1]
        pak = editor_stock.level_pak(key) if key in editor_stock.STOCK else os.path.join(TOOLS, "features", "levels", "to1-pvp-%s-ingame.pak" % key)
        plan = plan_pak(pak)
        for art, src in plan["kinds"].items():
            print(art, "->", "%s (%d submeshes)" % (src[0], len(src[2])) if src else "NOT FOUND")
        for nm in sorted(plan["actors"]):
            print("  actor", nm)
        print("%d painted spawners, %d removed" % (plan["spawners"], len(plan["remove"])))
    elif len(argv) >= 3 and argv[0] == "build":
        key, asset = argv[1], argv[2]
        scale = float(argv[3]) if len(argv) > 3 and not argv[3].startswith("--") else 1.0
        out = argv[argv.index("--out") + 1] if "--out" in argv else cache_dir()
        art = asset if asset.startswith(PREFIX) else art_of(asset)
        src = find_source(art, map_levels(key))
        if not src:
            raise SystemExit("%s: not in the levels of %s" % (art, key))
        nm = final_name(art, scale)
        data, rep = build(src[1], src[2], scale, nm)
        rep["verify"] = verify(data, nm)
        os.makedirs(out, exist_ok=True)
        open(os.path.join(out, nm + ".pak"), "wb").write(data)
        print(json.dumps(rep, indent=1))
    elif len(argv) >= 2 and argv[0] == "stage-test":
        print(stage(argv[1]))
    else:
        print(__doc__)


if __name__ == "__main__":
    main(sys.argv[1:])
