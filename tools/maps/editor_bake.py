"""Level editor Bake Light -> the map build (a fence removed in the editor left its baked shadow in the game; the editor's Bake Light
rebakes it, but only its Game view showed the result).

The editor's bake (TLOUSceneEditor Bake Light, sdk/lightbake lb_bake.py / lb_prefab.py) writes per map, in gvcache/<map>/bake/:
  job.json        the job it baked: add (placed prefabs), hide (draws removed), move, edit_file, sig (the editor's LevelEditSig) and, from editor
                  builds that stamp it, "geoedits" = geoedits_digest() of tools/maps/data/<key>-geoedits*.json when the bake started
  host/<hash>.bin the changed lightmap atlases, full res: 16-byte head (format, mips, w, h) + BC6H / BC7 mips (lb_bc.py layout: rows padded to
                  256 bytes, mips at 512).  <hash> = the ND texture hash the level's materials use (g_tLmLightColor / LightDir / BaseColor / BentNormal)
  host.npz        idx_<LightColor hash>: the (x, y) texels the bake changed in that atlas (all four layers of a material share them)
  host/vtx.bin    per-vertex light of pieces lit per corner: records (draw u32, n u32, n x 4 float32 = Basis3Luminance x, y, z, 0)
Draw numbers index gvcache/<map>/map/draws.bin; place.bin (level index, placement record offset, sub-instance) + levels.txt + names.json
(prototype, submesh name tail, level, material, mode) say where a draw lives in the level paks.

Build step (level_edit.build_edits, right after lightmap_fix.apply; off unless T2R_EDITOR_BAKE is set):
  1. the bake is taken only when it is complete (job.json written after every host file) and was made for the geoedits being built:
     job["geoedits"] == geoedits_digest(key) (T2R_EDITOR_BAKE=1), or the job's own sig is named (T2R_EDITOR_BAKE=<job sig>, for bakes of older
     editor builds that do not stamp the digest, and for tests).
  2. atlases: every written render pak whose lightmap layer has hash h (stock 64x64 preview: inject() bumps it to h + 1 like lightmap_fix) or
     h + 1 (lightmap_fix injected its repair: our atlas replaces that payload, the hash stays).  The pak gets the editor's atlas: blocks the editor
     changed (its host file differs from its own copy of ND's atlas, gvcache/wb/tex/<h>.bin) come from the editor, every other block from what the
     pak shows now (lightmap_fix's repair or ND's atlas).  A block both changed takes the editor's texels where the editor baked (host.npz) and
     lightmap_fix's elsewhere, re-encoded.  With no lightmap_fix repair in that atlas the injected bytes ARE the editor's mip 0.
     A level of the map that owns a changed atlas but was not rebuilt (no edit of its own) is copied from the stock pak into the out dir and
     shipped with the atlas.
  3. vertex light: each vtx.bin draw is found in its level pak (record, sub-instance, submesh name, Basis3Luminance stream whose current values
     are the editor's own copy of them); vertices whose quantised value changes are rewritten in place (same bit layout).
  4. undo: <pak>.edbake.json next to each pak (sha1 before / after, sig, trailer, descriptor bytes, vertex bytes) and <pak>.edbake.bin
     (lightmap_fix's payloads the editor atlas was written over: in place, never appended, so the VRAM trailer gets no dead bytes that crash the
     texture streamer at tlou-ii.exe+12e7ee5; apply() refuses a pak that would get any).  unapply() (called before
     lightmap_fix.apply) gives lightmap_fix its own output back, so its "up to date" check and undo keep working; apply() then injects again.
CLI:  python editor_bake.py status <key>                    which bake there is and whether it would be taken
      python editor_bake.py check <key> <level pak dir> [--work D]   offline proof on copies of the level paks (bytes == the editor's, undo, overlap)
      python editor_bake.py apply <key> <pak>... [--work D]  run the step on copies of level paks (in place), print what it did
      python editor_bake.py undo <pak>...                    put the paks back from their records
Env:  T2R_EDITOR_BAKE=1 | <job sig>   on;  T2R_GVCACHE = the editor's gvcache folder (default <main checkout>/tools/local/SceneEditor/gvcache)"""
import hashlib
import json
import os
import struct
import subprocess
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "..", "models"))
import ndpak  # noqa: E402

VERSION = 1
ENV = "T2R_EDITOR_BAKE"
LAYERS = ("LightDir", "LightColor", "BaseColor", "BentNormal")
GEO_SUFFIXES = ("-geoedits.json", "-geoedits-auto.json", "-geoedits-restore.json")
REC = ".edbake.json"
SIDE = ".edbake.bin"                # lightmap_fix's atlas payloads apply() wrote over (for undo)
VTX_TYPE = 25            # Basis3Luminance (light block stream type & 63; the editor's draw slot 19)


# ------------------------------------------------------------------------------------------------ where things are
def gvcache():
    e = os.environ.get("T2R_GVCACHE")
    if e:
        return e
    cands = [os.path.join(os.path.dirname(os.path.dirname(HERE)), "tools", "local", "SceneEditor", "gvcache")]
    try:                                                        # a worktree: the editor's cache lives in the main checkout
        common = subprocess.run(["git", "-C", HERE, "rev-parse", "--path-format=absolute", "--git-common-dir"], capture_output=True, text=True, timeout=20).stdout.strip()
        if common:
            cands.append(os.path.join(os.path.dirname(common), "tools", "local", "SceneEditor", "gvcache"))
    except (OSError, subprocess.SubprocessError):
        pass
    return next((c for c in cands if os.path.isdir(c)), cands[-1])


def geoedits_digest(key, data_dir=None):
    """sha1 of the geometry edit files of a map as they are on disk (the editor stamps the same digest into its bake job):
    for each of <key>-geoedits.json, -geoedits-auto.json, -geoedits-restore.json that exists: name, NUL, bytes, NUL.  No file at all -> "" """
    data_dir = data_dir or os.path.join(HERE, "data")
    h = hashlib.sha1()
    any_ = False
    for s in GEO_SUFFIXES:
        f = os.path.join(data_dir, key + s)
        if os.path.exists(f):
            any_ = True
            h.update((key + s).encode() + b"\0" + open(f, "rb").read() + b"\0")
    return h.hexdigest() if any_ else ""


def _sha_bytes(b):
    return hashlib.sha1(b).hexdigest()


def _sha(f):
    h = hashlib.sha1()
    with open(f, "rb") as fh:
        for chunk in iter(lambda: fh.read(1 << 24), b""):
            h.update(chunk)
    return h.hexdigest()


# ------------------------------------------------------------------------------------------------ the editor's bake
class Bake:
    """one finished editor bake of a map"""

    def __init__(self, key, root=None):
        self.key = key
        self.root = os.path.join(root or gvcache(), key)
        self.dir = os.path.join(self.root, "bake")
        self.map = os.path.join(self.root, "map")
        self.job = None
        self.atlases = {}           # hash int -> host file
        self.vtx = None
        self.problem = None
        self.forced = False
        self.loose = False          # taken although the edit files differ from the bake's stamp: apply() then wants every edit the bake lacks far away
        jf = os.path.join(self.dir, "job.json")
        if not os.path.exists(jf):
            self.problem = "no finished bake (%s)" % jf
            return
        self.job = json.load(open(jf))
        hd = os.path.join(self.dir, "host")
        files = sorted(os.listdir(hd)) if os.path.isdir(hd) else []
        tj = os.path.getmtime(jf)
        late = [f for f in files if os.path.getmtime(os.path.join(hd, f)) > tj + 1]
        npz = os.path.join(self.dir, "host.npz")
        if os.path.exists(npz) and os.path.getmtime(npz) > tj + 1:
            late.append("host.npz")
        if late:                                                # a bake started after this job and did not finish: host/ is not what job.json baked
            self.problem = "host files newer than job.json (a bake was started and not finished): %s" % ", ".join(late[:4])
            return
        for f in files:
            if f == "vtx.bin":
                self.vtx = os.path.join(hd, f)
            elif f.endswith(".bin") and len(f) == 20:
                self.atlases[int(f[:16], 16)] = os.path.join(hd, f)
        self.npz = npz if os.path.exists(npz) else None
        if not self.atlases and not (self.vtx and os.path.getsize(self.vtx)):
            self.problem = "the bake changed no light of the map"

    def digest(self):
        """sha1 of the job and every host file: what the injection is made from"""
        h = hashlib.sha1(open(os.path.join(self.dir, "job.json"), "rb").read())
        for f in sorted(self.atlases.values()) + ([self.vtx] if self.vtx else []) + ([self.npz] if self.npz else []):
            h.update(os.path.basename(f).encode() + b"\0" + open(f, "rb").read())
        return h.hexdigest()[:16]

    def gate(self, log=print):
        """True when the step is on and this bake was made for the geoedits being built"""
        env = os.environ.get(ENV, "")
        if env in ("", "0"):
            return False
        if self.problem:
            log("editor bake %s: not used, %s" % (self.key, self.problem))
            return False
        sig = self.job.get("sig", "")
        self.forced = bool(sig) and env == sig
        if self.forced:
            log("editor bake %s: taken (%s=%s names this bake)" % (self.key, ENV, sig))
            return True
        want = geoedits_digest(self.key)
        if not want and (self.job.get("hide") or self.job.get("move") or self.job.get("edit_file")):
            log("editor bake %s: not used, the bake removed / moved level pieces but the build has no geometry edits of the map" % self.key)
            return False
        have = self.job.get("geoedits")
        if have != want and (self.job.get("add") or not (self.job.get("hide") or self.job.get("move"))):
            log("editor bake %s: not used, made for other geometry edits (bake %s, build %s) and it places prefab copies or changes no level piece the build can check: bake light again in the editor"
                % (self.key, (have or "none")[:12], want[:12]))
            return False
        if have != want:
            # the files differ (line ends, edits added by a script, edits far from anything the bake changed): the bake is still right when every
            # piece it removed / moved is a removal / move being built and every edit it does not know is out of its reach (apply() checks both)
            self.loose = True
            log("editor bake %s: edit files differ from the bake's (bake %s, build %s): taken only if its changes are being built and the rest is out of its reach"
                % (self.key, (have or "none")[:12], want[:12]))
            return True
        log("editor bake %s: taken (made for these geometry edits, %s)" % (self.key, want[:12]))
        return True


def tight_blocks(f):
    """top picture of an editor texture file (lb_bc.blocks) -> (fmt, w, h, tight block bytes)"""
    b = open(f, "rb").read()
    fmt, _n, w, h = struct.unpack_from("<4I", b)
    rb = (w + 3) // 4 * 16
    p = (rb + 255) & ~255
    k = (h + 3) // 4
    return fmt, w, h, b"".join(b[16 + p * y:16 + p * y + rb] for y in range(k))


def _is_bc6(fmt):
    return fmt in (94, 95, 96)


def layer_texels(bake):
    """{layer hash: (x, y) arrays} of the texels the bake changed: host.npz keys them by LightColor hash, the map's material files name the
    other three layers of the same atlas"""
    if not bake.npz:
        return {}
    z = np.load(bake.npz)
    idx = {int(k[4:], 16): z[k] for k in z.files if k.startswith("idx_")}
    out = {}
    for f in os.listdir(bake.map):
        if not f.endswith(".txt") or not f[:-4].isdigit():
            continue
        lm = {}
        for line in open(os.path.join(bake.map, f), encoding="latin1"):
            t = line.split()
            if len(t) > 3 and t[0] == "X" and t[3].startswith("g_tLm"):
                lm[t[3][5:]] = int(t[2], 16)
        c = lm.get("LightColor")
        if c in idx:
            for k in LAYERS:
                if k in lm:
                    out[lm[k]] = idx[c]
    return out


# ------------------------------------------------------------------------------------------------ ND's own atlas
def dict_atlas(h, work, log=print):
    """(fmt, w, h, mip0 bytes) of ND's full-res atlas of hash h: lightmap_fix's cache, else the texture dicts (mounted, then every world archive)"""
    import glob
    cd = os.path.join(work, "lightmap-fix", "tex")
    f = os.path.join(cd, "%016x.bin" % h)
    if os.path.exists(f) and os.path.exists(f + ".json"):
        hdr = json.load(open(f + ".json"))
        return hdr["fmt"], hdr["w"], hdr["h"], open(f, "rb").read()
    import texdict
    got = texdict.find([h])
    if h not in got:
        saved = texdict.ARCHIVES
        texdict.ARCHIVES = tuple(sorted(os.path.basename(x) for x in glob.glob(os.path.join(texdict.GAME, "build", "pc", "main", "world-*.psarc"))))
        try:
            got.update(texdict.find([h]))
        finally:
            texdict.ARCHIVES = saved
    if h not in got:
        return None
    fmt, w, hh, data = got[h]
    data = bytes(data[:(w // 4) * (hh // 4) * 16])
    os.makedirs(cd, exist_ok=True)
    open(f, "wb").write(data)
    json.dump({"fmt": fmt, "w": w, "h": hh}, open(f + ".json", "w"))
    return fmt, w, hh, data


def _blocks(data):
    return np.frombuffer(data, np.uint8).reshape(-1, 16)


def merge_atlas(h, host_file, base_file, cur, nd, texels, log=print):
    """the payload a pak gets for atlas h.  host_file / base_file: the editor's baked atlas and its copy of ND's; cur: (fmt, w, h, bytes) the
    pak shows now (lightmap_fix's repair, or nd); nd: ND's atlas.  -> (fmt, w, h, bytes, stats) or None (the editor baked on another atlas)"""
    import lightmap_fix as lf
    fe, we, he, E = tight_blocks(host_file)
    f0, w0, h0, E0 = tight_blocks(base_file) if base_file and os.path.exists(base_file) else (None, 0, 0, b"")
    fn, wn, hn, D = nd
    fc, wc, hc, C = cur
    if (we, he) != (wn, hn) or (wc, hc) != (wn, hn) or _is_bc6(fe) != _is_bc6(fn) or len(E) != len(D) or len(C) != len(D):
        log("    %016x: the editor's atlas is %dx%d fmt %d, the level's %dx%d fmt %d: skipped" % (h, we, he, fe, wn, hn, fn))
        return None
    bE, bD, bC = _blocks(E), _blocks(D), _blocks(C)
    if E0 and E0 != D:
        n = int((_blocks(E0) != bD).any(1).sum())
        log("    %016x: the editor's copy of ND's atlas differs from the game's in %d blocks: skipped (re-open the map in the editor)" % (h, n))
        return None
    ch_e = (bE != bD).any(1)
    ch_c = (bC != bD).any(1)
    out = bC.copy()
    only = ch_e & ~ch_c
    out[only] = bE[only]
    both = np.nonzero(ch_e & ch_c)[0]
    if len(both):
        nbx = wn // 4
        bx, by = both % nbx, both // nbx
        if texels is None:                                      # no texel list for this layer: the editor's whole block
            out[both] = bE[both]
        else:
            ie = lf.decode_tex(fe, we, he, E)
            ic = lf.decode_tex(fc, wc, hc, C)
            m = np.zeros((hn, wn), bool)
            x, y = texels[:, 0], texels[:, 1]
            ok = (x >= 0) & (x < wn) & (y >= 0) & (y < hn)
            m[y[ok], x[ok]] = True
            img = np.where(m[:, :, None], ie, ic)
            enc = lf.encode_blocks(fn, wn, hn, out.tobytes(), img, bx, by)
            out = _blocks(enc).copy()
    st = {"editor": int(ch_e.sum()), "lmfix": int(ch_c.sum()), "both": int(len(both))}
    return fn, wn, hn, out.tobytes(), st


# ------------------------------------------------------------------------------------------------ pak writes
def _raw_end(b):
    n, pt = struct.unpack_from("<II", b, 16)
    return max(sum(struct.unpack_from("<II", b, pt + 12 * i)) for i in range(n))


def overwrite(buf, off, payload):
    """lightmap_fix already injected this layer (hash + 1, full size): our merged atlas has the same size, so it is written over lightmap_fix's
    payload where it lies (descriptor, hash and trailer unchanged).  Appending it instead left lightmap_fix's 4 x 8 MB as dead trailer bytes no
    VRAM_DESC owns: TextureMgrPub::ConsumeData asserts at tlou-ii.exe+12e7ee5 when a streamed chunk starts there (build 204u: Houses load crash)."""
    b = bytearray(buf)
    b[off:off + len(payload)] = payload
    return bytes(b)


def dead_bytes(buf):
    """bytes of the VRAM trailer no VRAM_DESC owns (alignment padding below pak_graft.TRAILER_ALIGN not counted), as pak_graft.trailer_gaps sees them"""
    import pak_graft
    t = pak_graft.snow_clone.Pak(buf)
    rng = sorted({(t.q(pg, off + 8), t.u32(pg, off + 0x10)) for pg, off in pak_graft._vram_descs(t)})
    dead, pos = 0, 0
    for a, z in rng:
        if a > pos and not (a % pak_graft.TRAILER_ALIGN == 0 and a - pos < pak_graft.TRAILER_ALIGN):
            dead += a - pos
        pos = max(pos, a + z)
    if len(t.trailer) - pos >= pak_graft.TRAILER_ALIGN:
        dead += len(t.trailer) - pos
    return dead


def restore(buf, undo, side=b""):
    """undo apply(): cut our payloads, descriptor fields back, hashes we bumped back, vertex bytes back, lightmap_fix's payloads we wrote over
    back (side = the <pak>.edbake.bin file they were kept in)"""
    b = bytearray(buf)
    raw = _raw_end(b)
    del b[raw + undo["trailer"]:]
    struct.pack_into("<I", b, 32, undo["trailer"])
    for o, n, so in undo.get("inplace", []):
        if len(side) < so + n:
            raise SystemExit("editor bake: undo needs lightmap_fix's payload from the .edbake.bin file, which is missing or short")
        b[o:o + n] = side[so:so + n]
    for o, old in undo.get("vtx", []):
        ob = bytes.fromhex(old)
        b[o:o + len(ob)] = ob
    for d, hx, h in undo["descs"]:
        b[d + 40:d + 92] = bytes.fromhex(hx)
        if h is None:
            continue
        ob, nb = struct.pack("<Q", (h + 1) & (2 ** 64 - 1)), struct.pack("<Q", h)
        head = bytes(b[:raw])
        i = 0
        while True:
            i = head.find(ob, i)
            if i < 0:
                break
            b[i:i + 8] = nb
            i += 8
    return bytes(b)


def _injected(p, t):
    """the layer of descriptor t carries a full-size payload (lightmap_fix's or ours), not the stock in-pak preview"""
    return max(t["w"], t["h"]) >= 1024 and t["size"] >= (t["w"] // 4) * (t["h"] // 4) * 16


def _rec_path(f):
    return os.path.abspath(f) + REC


def _save_rec(f, rec):
    p = _rec_path(f)
    with open(p + ".tmp", "w") as fh:
        json.dump(rec, fh, indent=1)
    os.replace(p + ".tmp", p)


def _side_path(f):
    return os.path.abspath(f) + SIDE


def _drop_rec(f):
    for p in (_rec_path(f), _side_path(f)):
        try:
            os.remove(p)
        except OSError:
            pass


def _last_path(f):
    return os.path.abspath(f) + ".edbake-last"


def _keep_last(f, rec):
    """unapply: the injected pak is moved (not copied) to <pak>.edbake-last with its record (+ the in-place side bytes), before the
    stage output is written back under the pak's name"""
    last = _last_path(f)
    for q in (last, last + ".json", last + ".side"):
        try:
            os.remove(q)
        except OSError:
            pass
    os.replace(f, last)
    if os.path.exists(_side_path(f)):
        os.replace(_side_path(f), last + ".side")
    with open(last + ".json.tmp", "w") as fh:
        json.dump(rec, fh)                  # (its "code" = the code sig apply() wrote it with)
    os.replace(last + ".json.tmp", last + ".json")


def _code_sig():
    """the code that decides the injected bytes (this module + lightmap_fix's inject / encoders): a change re-injects for real"""
    import codesig
    return codesig.code_sig(os.path.abspath(__file__).replace(".pyc", ".py"), 40) + codesig.code_sig(os.path.join(HERE, "lightmap_fix.py"), 40)


def _reuse_last(f, buf, before, sig, bake_sig, log):
    """apply: the injection of the last build (kept by unapply) when the pak under it is the same (sha1 before), the bake job + VERSION
    the same (sig) and the code the same: those bytes back instead of the merge / vertex patches again (10-13 s a build on Houses,
    the same bytes every time). -> True when it was put back"""
    last = _last_path(f)
    if os.environ.get("T2R_NO_BUILD_CACHE") or not (os.path.exists(last) and os.path.exists(last + ".json")):
        return False
    try:
        rec = json.load(open(last + ".json"))
    except (OSError, ValueError):
        return False
    if rec.get("before") != before or rec.get("sig") != sig or rec.get("bake") != bake_sig or rec.get("code") != _code_sig():
        return False
    data = open(last, "rb").read()
    if _sha_bytes(data) != rec.get("after"):
        return False
    side = open(last + ".side", "rb").read() if os.path.exists(last + ".side") else None
    if rec["undo"].get("inplace") and side is None:
        return False
    if _sha_bytes(restore(data, rec["undo"], side or b"")) != before:      # (its undo still gives this very pak back)
        return False
    _drop_rec(f)
    if side is not None:
        with open(_side_path(f) + ".tmp", "wb") as fh:
            fh.write(side)
        os.replace(_side_path(f) + ".tmp", _side_path(f))
    with open(f + ".tmp", "wb") as fh:
        fh.write(data)
    os.replace(f + ".tmp", f)
    _save_rec(f, rec)
    log("editor bake %s: the last build's injection put back (same pak, bake and code; +%.1f MB)" % (_level(f), (len(data) - len(buf)) / 1048576))
    return True


def unapply(written, log=print):
    """before lightmap_fix.apply: every written pak that carries our injection gets its bytes from before it (lightmap_fix's output)"""
    for f in written:
        r = _rec_path(f)
        if not f.endswith(".pak") or not os.path.exists(r) or not os.path.exists(f):
            continue
        try:
            rec = json.load(open(r))
        except ValueError:
            _drop_rec(f)
            continue
        if _sha(f) != rec.get("after"):                        # the pak was written again since (stage output): the record is stale
            _drop_rec(f)
            continue
        side = open(_side_path(f), "rb").read() if rec["undo"].get("inplace") and os.path.exists(_side_path(f)) else b""
        buf = restore(open(f, "rb").read(), rec["undo"], side)
        if _sha_bytes(buf) != rec["before"]:
            raise SystemExit("editor bake: undo of %s did not give its bytes from before the injection back" % f)
        _keep_last(f, rec)
        _drop_rec(f)
        with open(f + ".tmp", "wb") as fh:
            fh.write(buf)
        os.replace(f + ".tmp", f)
        log("editor bake: %s: injection undone" % os.path.basename(f)[:-4])


def verify(buf, layers, vtx):
    """re-read the pak: each layer's descriptor has hash + 1, the full size and our bytes; every vertex patch is in place"""
    import tempfile
    with tempfile.NamedTemporaryFile(delete=False, suffix=".pak") as fh:
        fh.write(buf)
        tmp = fh.name
    try:
        p = ndpak.Pak(tmp)
        by = {t["desc"]: t for t in ndpak.textures(p)}
        for desc, h, w, hh, data in layers:
            t = by[desc]
            assert t["hash"] == (h + 1) & (2 ** 64 - 1) and t["w"] == w and t["h"] == hh and t["size"] == len(data), (hex(h), t)
            assert p.d[t["data"]:t["data"] + t["size"]] == data, hex(h)
        for o, new, _old in vtx:
            assert p.d[o:o + len(new) // 2] == bytes.fromhex(new), hex(o)
    finally:
        os.remove(tmp)


# ------------------------------------------------------------------------------------------------ per-vertex light
class EditorMap:
    """the editor's export of the map (gvcache/<map>/map): where each draw lives, and its own copy of the light streams"""

    def __init__(self, d):
        self.d = d
        self.levels = open(os.path.join(d, "levels.txt")).read().split()
        self.place = np.fromfile(os.path.join(d, "place.bin"), "<u4").reshape(-1, 3)
        self.names = json.load(open(os.path.join(d, "names.json")))
        self.draws = open(os.path.join(d, "draws.bin"), "rb").read()
        self._geo = None

    def geo(self):
        if self._geo is None:
            b = np.fromfile(os.path.join(self.d, "geo.bin"), np.uint8)
            b = b[:len(b) & ~15]
            self._geo = b.view("<u4")
        return self._geo

    def count(self, i, sl):
        """vertex count of draw i's stream in editor slot sl (0 = positions)"""
        return struct.unpack_from("<I", self.draws, 8 + 1164 * i + 12 + 48 * sl + 12)[0] & 0x7fffff

    def slot(self, i, sl):
        """decoded stream of draw i, editor slot sl (lb_scene.Geo.stream; bit-packed or float4) -> (n, 3) float64 or None"""
        o = 8 + 1164 * i + 12 + 48 * sl
        q = self.draws[o:o + 48]
        w0, w1, w2, w3 = struct.unpack_from("<4I", q)
        sc = np.frombuffer(q, "<f4", 4, 16)
        of = np.frombuffer(q, "<f4", 4, 32)
        n = w3 & 0x7fffff
        if not n:
            return None
        W = self.geo()
        if not w3 >> 31:
            return W[w0 * 4:w0 * 4 + 4 * n].view("<f4").reshape(n, 4)[:, :3].astype(np.float64)
        st = w1 >> 24
        bits = [(w2 >> (8 * k)) & 255 for k in range(4)]
        bp = (np.uint64(w0) << np.uint64(5)) + np.uint64((w3 >> 23) & 31) + np.arange(n, dtype=np.uint64) * np.uint64(st)
        out = []
        for k in range(3):
            if not bits[k]:
                out.append(np.full(n, of[k], np.float64))
                continue
            dw = (bp >> np.uint64(5)).astype(np.int64)
            v = W[dw].astype(np.uint64) | (W[dw + 1].astype(np.uint64) << np.uint64(32))
            v = (v >> (bp & np.uint64(31))) & np.uint64((1 << bits[k]) - 1)
            out.append(v.astype(np.float64) * sc[k] + of[k])
            bp = bp + np.uint64(bits[k])
        return np.stack(out, 1)


def read_vtx(f):
    """vtx.bin -> [(draw, (n, 4) float32)]"""
    b = open(f, "rb").read()
    out, p = [], 0
    while p + 8 <= len(b):
        i, n = struct.unpack_from("<2I", b, p)
        p += 8
        if p + 16 * n > len(b):
            break
        out.append((int(i), np.frombuffer(b, "<f4", 4 * n, p).reshape(n, 4).copy()))
        p += 16 * n
    return out


def _light_entries(p, e):
    """the light block streams of a draw item (the editor reads up to 4 of the 64-byte entries at +0x50, count +0x58)"""
    lb = p.ptr(e + 0x50) if (e + 0x50) in p.fix else 0
    out = []
    for j in range(min(p.u32(e + 0x58), 4) if lb else 0):
        b = lb + 64 * j
        buf = p.ptr(b) if b in p.fix else 0
        out.append({"at": b, "buf": buf, "vcount": p.u32(b + 8), "size": p.u32(b + 16), "type": p.d[b + 20], "bits": list(p.d[b + 24:b + 28]),
                    "scale": struct.unpack_from("<4f", p.d, b + 32), "off": struct.unpack_from("<4f", p.d, b + 48)})
    return out


def _put_rows(b, rows, bits, raw):
    """write raw ints into bytearray b (the stream's bytes), only the components with bits, rows as given"""
    stride = sum(bits)
    for r, vals in zip(rows, raw):
        bo = int(r) * stride
        for c, bw in enumerate(bits):
            if bw and c < len(vals) and vals[c] >= 0:
                v = int(vals[c])
                for k in range(bw):
                    q = bo + k
                    if (v >> k) & 1:
                        b[q >> 3] |= 1 << (q & 7)
                    else:
                        b[q >> 3] &= ~(1 << (q & 7)) & 0xFF
            bo += bw


def before_lmfix(f, buf):
    """the pak's bytes with lightmap_fix's per-vertex light repair taken back (its <pak>.lmfix.json undo record), or None when lightmap_fix
    did not write this pak.  lightmap_fix rewrites vertex light near gone geometry (Houses: the laid-flat fence, draws 0 and 30), so those
    streams no longer equal the editor's copy of ND's values: they are found on the bytes from before that repair."""
    r = os.path.abspath(f) + ".lmfix.json"
    if not os.path.exists(r):
        return None
    try:
        rec = json.load(open(r))
    except ValueError:
        return None
    if rec.get("after") != _sha_bytes(buf) or not rec.get("undo", {}).get("vtx"):
        return None
    b = bytearray(buf)
    for o, old in rec["undo"]["vtx"]:
        ob = bytes.fromhex(old)
        b[o:o + len(ob)] = ob
    return bytes(b)


def vertex_patches(p, lv, em, recs, log=print, found=None, ref=None):
    """[(buf offset, new hex, old hex)] of one level pak from the editor's per-vertex light records [(draw, values)].
    ref: the pak's bytes before lightmap_fix's vertex repair (before_lmfix): a stream is found when its values there OR now are the editor's
    copy; only the vertices the editor's bake changed are written, the rest keep what the pak has now (lightmap_fix's repair where it made one)"""
    import level_edit as le
    import bakedao_scan as bs
    insts = {it.pak_off: it for it in le.find_instances(p, variant=True)}
    streams = {}                                            # buf -> {"st": entry, "rows": [stream rows], "vals": [the editor's values]}
    done = skipped = clipped = clipped_v = 0
    for i, v in recs:
        li, off, ii = (int(x) for x in em.place[i])
        tail = em.names[i][1]
        a = em.slot(i, 19)                                  # the editor's copy: the whole light stream from this sub-instance's first vertex on
        n = len(v)
        it = insts.get(off)
        a = a[:n] if a is not None and len(a) >= n else None
        if it is None or a is None:
            log("    vertex light: draw %d (%s): %s" % (i, tail, "no placement record 0x%x in %s" % (off, lv) if it is None else "the editor has no light stream"))
            skipped += 1
            continue
        cands = []
        arr, cnt = (p.ptr(off + 0x98) if (off + 0x98) in p.fix else 0), p.u32(off + 0xD4)
        for k in range(cnt if arr and cnt <= 4096 else 0):
            e = arr + 0x70 * k
            si = p.u32(e + 0x48)
            if si >= len(p.submeshes) or not p.submeshes[si]["name"].endswith(tail):
                continue
            for st in _light_entries(p, e):
                if st["type"] & 63 != VTX_TYPE or not (st["type"] & 64) or not st["buf"] or not sum(st["bits"][:3]) or st["vcount"] < n * (ii + 1):
                    continue
                bits = st["bits"]
                sc, of = np.array(st["scale"][:3]), np.array(st["off"][:3])
                use = np.array(bits[:3]) > 0
                tol = np.where(use, 0.51 * np.abs(sc), 1e-4)
                same = 0.0
                for src in (p.d,) if ref is None else (p.d, ref):
                    raw = bs.unpack_bits(src, st["buf"], st["vcount"], bits)[ii * n:ii * n + n].astype(np.int64)
                    same = max(same, (np.abs(raw[:, :3] * sc + of - a) <= tol + 1e-6).all(1).mean())
                cands.append((same, e, st))
        cands.sort(key=lambda c: -c[0])
        if not cands or cands[0][0] < 0.9 or (len(cands) > 1 and cands[1][0] >= 0.9 and cands[1][2]["buf"] != cands[0][2]["buf"]):
            log("    vertex light: draw %d (%s) in %s: %s" % (i, tail, lv, "no Basis3Luminance stream matches the editor's copy" if not cands or cands[0][0] < 0.9 else "two streams match, left alone"))
            skipped += 1
            continue
        _s, e, st = cands[0]
        if found is not None:
            found[i] = (st, ii)
        bits, sc, of = st["bits"], np.array(st["scale"][:3]), np.array(st["off"][:3])
        mx = np.array([(1 << b) - 1 for b in bits[:3]])
        use = np.array(bits[:3]) > 0
        q = lambda x: np.clip(np.rint((x - of) / np.where(use, sc, 1)), 0, mx).astype(np.int64)
        qv = np.maximum(np.rint((v[:, :3].astype(np.float64) - of) / np.where(use, sc, 1)), 0)   # (not clamped at the top: ND's value may sit there)
        rows = np.nonzero((qv != q(a))[:, use].any(1))[0]  # the vertices the editor's bake changed
        if not len(rows):
            continue
        sd = streams.setdefault(st["buf"], {"st": st, "rows": [], "vals": []})
        sd["rows"].append(ii * n + rows)
        sd["vals"].append(v[rows, :3].astype(np.float64))
        done += 1
    out = []
    users = None
    for buf, sd in sorted(streams.items()):
        st = sd["st"]
        bits, vc = st["bits"], st["vcount"]
        sc, of = np.array(st["scale"][:3]), np.array(st["off"][:3])
        mx = np.array([(1 << b) - 1 for b in bits[:3]])
        use = np.array(bits[:3]) > 0
        rows, vals = np.concatenate(sd["rows"]), np.concatenate(sd["vals"])
        nb = (vc * sum(bits) + 7) // 8
        orig = bytes(p.d[buf:buf + nb])
        b = bytearray(orig)
        # the editor's light brighter than the stream's range (a fence laid flat in the sun): the stream's scale grows to hold it and every
        # vertex of the stream is quantised again to the new step (same bits, same bytes); the scale of every entry using the stream follows
        top = np.where(use, (vals - of).max(0), 0)
        grow = use & (top > (mx + 0.5) * sc)
        nsc = np.where(grow, top / np.maximum(mx, 1) * (1 + 1e-6), sc)
        if grow.any():
            clipped += 1
            clipped_v += int(((vals - of) > (mx + 0.5) * sc)[:, grow].any(1).sum())
            if users is None:
                users = {}
                for o in insts:
                    arr, cnt = (p.ptr(o + 0x98) if (o + 0x98) in p.fix else 0), p.u32(o + 0xD4)
                    for k in range(cnt if arr and cnt <= 4096 else 0):
                        for x in _light_entries(p, arr + 0x70 * k):
                            users.setdefault(x["buf"], set()).add(x["at"])
            for at in sorted(users.get(buf, {st["at"]})):
                o4 = bytes(p.d[at + 32:at + 48])
                s4 = list(struct.unpack("<4f", o4))
                if [round(x, 9) for x in s4[:3]] != [round(float(x), 9) for x in sc] or bytes(p.d[at + 24:at + 28]) != bytes(bits):
                    raise SystemExit("editor bake: vertex-light stream 0x%x is shared by entries with other scales or bits" % buf)
                s4[:3] = [float(x) for x in nsc]
                out.append((at + 32, struct.pack("<4f", *s4).hex(), o4.hex()))
            allr = bs.unpack_bits(p.d, buf, vc, bits)[:, :3].astype(np.float64)
            rq = np.clip(np.rint(allr * sc / np.where(grow, nsc, 1)), 0, mx).astype(np.int64)
            _put_rows(b, np.arange(vc), bits, np.c_[np.where(grow, rq, -1), np.full(vc, -1)])
        w = np.clip(np.rint((vals - of) / np.where(use, nsc, 1)), 0, mx).astype(np.int64)
        _put_rows(b, rows, bits, np.c_[np.where(use, w, -1), np.full(len(rows), -1)])
        if bytes(b) != orig:
            out.append((int(buf), bytes(b).hex(), orig.hex()))
    out.sort()
    if recs:
        log("    vertex light %s: %d draws rewritten, %d left alone, %d streams%s" % (lv, done, skipped, len(out),
            "; %d streams widened for %d vertices brighter than their range" % (clipped, clipped_v) if clipped else ""))
    return out


# ------------------------------------------------------------------------------------------------ the step
def _level(f):
    return os.path.basename(f)[:-4]


def _sub_records(p, off):
    """placement record offset -> [record of each sub-instance] (the editor's MapItem.RecordOffset = geoedits "record": ia + 128 * ii, or the
    placement itself when it has no instance array)"""
    h_ = off + 0x80
    ni = p.u32(h_ + 0x48)
    ia = p.ptr(h_ + 0x10) if (h_ + 0x10) in p.fix else 0
    if not ia or ni > 4096:
        return [off]
    return [ia + 128 * ii for ii in range(ni)]


REACH = 30.0     # metres: lb_prefab bakes texels up to 16 m around a change and corner-lit pieces up to 25 m


def _corners(b):
    return np.array([[b[i], b[j], b[k]] for i in (0, 3) for j in (1, 4) for k in (2, 5)], float)


def _entry_boxes(g):
    """world boxes an edit touches: its box, and for a move also where the box goes (matrix: 16 numbers, row vectors, translation last row)"""
    b = g.get("box") or []
    if len(b) < 6:
        return None
    out = [np.array(b[:6], float)]
    m = g.get("matrix")
    t = (g.get("transform") or {}).get("translation")
    c = _corners(b)
    if m and len(m) >= 16:
        M = np.array(m[:16], float).reshape(4, 4)
        c = c @ M[:3, :3] + M[3, :3]
    elif t:
        c = c + np.array(t[:3], float)
    else:
        return out
    if np.abs(c - _corners(b)).max() > 0.01:
        out.append(np.r_[c.min(0), c.max(0)])
    return out


def _box_gap(a, b):
    return float(np.linalg.norm(np.maximum(np.maximum(a[:3] - b[3:], b[:3] - a[3:]), 0)))


def out_of_reach(key, covered, log=print, adds=()):
    """every active geometry edit the bake did not make (covered: (level, record) of the pieces it removed / moved) is farther than REACH
    from every edit it did make, or changes nothing (a move back to where it was): the light the bake changed does not depend on it"""
    import geoedit
    act = [g for g in geoedit.load(key) if g.get("active", True)]
    mine, other, bad = [], [], []
    for a in adds:                                      # placed prefab copies: 3x4 rows, translation in the last column; a house is ~ 10 m
        m = a.get("m") or []
        if len(m) >= 12:
            p = np.array([m[3], m[7], m[11]], float)
            mine.append(np.r_[p - 10, p + 10])
    for g in act:
        bx = _entry_boxes(g)
        rec = (g.get("level"), int(g["record"], 16)) if g.get("record") else None
        if rec in covered and g.get("kind") in ("instance", "transform"):
            mine.extend(bx or [])
        elif bx is None:
            bad.append("%s %s (no box)" % (g.get("kind"), g.get("name") or g.get("record")))
        elif g.get("kind") == "transform" and len(bx) == 1:
            continue                                    # moved back where it was
        else:
            other.append((g, bx))
    for g, bx in other:
        d = min((_box_gap(a, b) for a in bx for b in mine), default=1e9)
        if d < REACH:
            bad.append("%s %s %.0f m from the bake's changes" % (g.get("kind"), g.get("name") or g.get("record"), d))
    if bad:
        log("editor bake %s: not used, edits the bake was not made for lie in its reach: %s%s: bake light again in the editor"
            % (key, "; ".join(bad[:3]), " ..." if len(bad) > 3 else ""))
    else:
        log("editor bake %s: %d edit(s) the bake was not made for, all over %.0f m from its changes" % (key, len(other), REACH))
    return not bad


def records_agree(bake, em, key, pak_of, log=print, covered=None):
    """every level piece the bake removed (hide) is an active "instance" removal and every piece it moved an active "transform" of the geometry
    edits being built (same level, same record).  pak_of(level) -> a pak path of that level.  -> True when they agree"""
    import geoedit
    act = [g for g in geoedit.load(key) if g.get("active", True)]
    rem = {(g["level"], int(g["record"], 16)) for g in act if g.get("kind") == "instance" and g.get("record")}
    mov = {(g["level"], int(g["record"], 16)) for g in act if g.get("kind") == "transform" and g.get("record")}
    paks = {}
    bad = []
    for kind, draws, want in (("removed", [int(i) for i in bake.job.get("hide", [])], rem), ("moved", [int(e["draw"]) for e in bake.job.get("move", [])], mov)):
        for i in draws:
            li, off, ii = (int(x) for x in em.place[i])
            lv = em.levels[li]
            if lv not in paks:
                f = pak_of(lv)
                paks[lv] = ndpak.Pak(f) if f else None
            if paks[lv] is None:
                bad.append("%s draw %d: no pak of %s" % (kind, i, lv))
                continue
            subs = _sub_records(paks[lv], off)
            rec = subs[ii] if ii < len(subs) else -1
            if (lv, rec) not in want:
                bad.append("%s draw %d (%s 0x%x)" % (kind, i, lv, rec))
            elif covered is not None:
                covered.add((lv, rec))
    if bad:
        log("editor bake %s: not used, the bake's changes are not in the geometry edits being built: %s%s" % (key, "; ".join(bad[:4]), " ..." if len(bad) > 4 else ""))
    return not bad


def apply(written, key, work_dir=None, game=None, out_dir=None, log=print):
    """build step: inject the editor's Bake Light result into the map's level paks (in place).  -> written (plus copied stock levels that own a
    changed atlas).  Off unless T2R_EDITOR_BAKE is set; nothing happens unless the bake was made for these geometry edits."""
    written = list(written)
    if os.environ.get(ENV, "") in ("", "0"):
        return written
    bake = Bake(key)
    if not bake.gate(log):
        return written
    import level_edit as le
    import lightmap_atlas as la
    import lightmap_fix as lf
    work = work_dir or le.CACHE
    em = EditorMap(bake.map)
    texels = layer_texels(bake)
    vrecs = read_vtx(bake.vtx) if bake.vtx else []
    paks = [f for f in written if f.endswith(".pak") and not f.endswith("-phys.pak")]
    unapply(paks, log)                                      # never on top of our own injection (a second run without the build's unapply)
    by_lv = {_level(f): f for f in paks}
    # owners: level -> [(kind, desc dict, editor hash)]
    owners = {}
    vneed = {}
    for i, v in vrecs:
        vneed.setdefault(em.levels[int(em.place[i][0])], []).append((i, v))
    def scan(lv, src):
        for k, t in la.lightmap_textures(ndpak.Pak(src)).items():
            for h in bake.atlases:
                if t["hash"] in (h, (h + 1) & (2 ** 64 - 1)):
                    owners.setdefault(lv, []).append((k, t, h))
    for lv in sorted(by_lv):                                # the rebuilt levels first
        scan(lv, by_lv[lv])
    for lv in sorted(set(em.levels) - set(by_lv)):         # then the map's other levels, only while something is left to place
        left = set(bake.atlases) - {h for v in owners.values() for _k, _t, h in v}
        if not left and lv not in vneed:
            continue
        try:
            scan(lv, le.fetch(lv, os.path.join(work, "src"), game, ("",))[""])
        except (SystemExit, Exception) as ex:              # a level the game does not ship as a pak of its own
            log("editor bake: %s: no stock pak (%s)" % (lv, ex))
    for lv in vneed:
        owners.setdefault(lv, [])

    def pak_of(lv):
        if lv in by_lv:
            return by_lv[lv]
        try:
            return le.fetch(lv, os.path.join(work, "src"), game, ("",))[""]
        except (SystemExit, Exception):
            return None
    covered = set()
    if not bake.forced and not records_agree(bake, em, key, pak_of, log, covered):
        return written
    if bake.loose and not out_of_reach(key, covered, log, bake.job.get("add") or ()):
        return written
    missing = sorted(set(bake.atlases) - {h for v in owners.values() for _k, _t, h in v})
    if missing:
        log("editor bake %s: %d changed atlases are in no level of this map: %s" % (key, len(missing), ", ".join("%016x" % h for h in missing)))
    sig = hashlib.sha1(json.dumps([VERSION, bake.digest()]).encode()).hexdigest()[:16]
    base_dir = os.path.join(bake.root, "..", "wb", "tex")
    for lv in sorted(owners):
        f = by_lv.get(lv)
        if f is None:                                       # not rebuilt by the edits: ship a copy of the stock level with the atlas
            if not out_dir:
                log("editor bake: %s owns a changed atlas but was not rebuilt and there is no out dir: skipped" % lv)
                continue
            src = le.fetch(lv, os.path.join(work, "src"), game, ("",))[""]
            f = os.path.join(out_dir, lv + ".pak")
            rec = json.load(open(_rec_path(f))) if os.path.exists(_rec_path(f)) else {}
            if os.path.exists(f) and rec.get("sig") == sig and rec.get("before") == _sha(src) and rec.get("after") == _sha(f):
                written.append(f)
                log("editor bake: %s (stock copy) up to date" % lv)
                continue
            _drop_rec(f)
            import shutil
            shutil.copyfile(src, f + ".tmp")
            os.replace(f + ".tmp", f)
            written.append(f)
            log("editor bake: %s copied from the stock pak (it owns a changed atlas)" % lv)
        buf = open(f, "rb").read()
        n0 = len(buf)
        before = _sha_bytes(buf)
        if _reuse_last(f, buf, before, sig, bake.job.get("sig", ""), log):
            continue
        p = ndpak.Pak(f)
        layers, vtx = [], []
        undo = {"trailer": struct.unpack_from("<I", buf, 32)[0], "descs": [], "vtx": []}
        jobs = []
        for k, t, h in owners[lv]:
            nd = dict_atlas(h, work, log)
            if nd is None:
                log("    %s %s: %016x not in any texture dict: skipped" % (lv, k, h))
                continue
            inj = t["hash"] == (h + 1) & (2 ** 64 - 1)
            if inj and not _injected(p, t):
                log("    %s %s: hash %016x + 1 with a preview payload (not lightmap_fix's): skipped" % (lv, k, h))
                continue
            cur = (nd[0], t["w"], t["h"], bytes(p.d[t["data"]:t["data"] + t["size"]])) if inj else nd
            m = merge_atlas(h, bake.atlases[h], os.path.join(base_dir, "%016x.bin" % h), cur, nd, texels.get(h), log)
            if m is None:
                continue
            fmt, w, hh, data, st = m
            if inj and len(data) != t["size"]:
                log("    %s %s %016x: merged atlas is %d bytes, lightmap_fix's payload %d: skipped" % (lv, k, h, len(data), t["size"]))
                continue
            jobs.append((t["desc"], h, inj, t["data"], t["size"], w, hh, data))
            log("    %s %s %016x: %d blocks from the editor, %d of lightmap_fix's, %d merged%s" % (lv, k, h, st["editor"], st["lmfix"], st["both"],
                                                                                            " (replaces lightmap_fix's payload)" if inj else ""))
        if lv in vneed:
            vtx = vertex_patches(p, lv, em, vneed[lv], log, ref=before_lmfix(f, buf))
        if not jobs and not vtx:
            continue
        undo["descs"] = [[int(d), buf[d + 40:d + 92].hex(), int(h)] for d, h, inj, *_r in jobs if not inj]          # (in place: descriptor unchanged)
        undo["vtx"] = [[o, old] for o, _new, old in vtx]
        undo["inplace"] = []
        side = bytearray()
        dead0 = dead_bytes(buf)
        allowed = 0                                         # dead bytes lightmap_fix's own inject leaves too: the stock in-pak previews it replaces
        buf = lf.patch_vertex(buf, vtx)
        for d, h, inj, off, n, w, hh, data in jobs:
            if inj:
                undo["inplace"].append([off, n, len(side)])
                side += buf[off:off + n]
                buf = overwrite(buf, off, data)
            else:
                allowed += n
                buf, _cnt = lf.inject(buf, d, h, p.u32(d + 72), w, hh, 1, data, log)
            layers.append((d, h, w, hh, data))
        verify(buf, layers, vtx)
        dead1 = dead_bytes(buf)
        if dead1 > dead0 + allowed:
            log("editor bake %s: NOT TAKEN, the injection would leave %d dead texture bytes in the trailer (%d before, %d allowed for replaced "
                "previews): the texture streamer asserts at tlou-ii.exe+12e7ee5 on them" % (lv, dead1, dead0, allowed))
            continue
        rec = {"before": before, "after": _sha_bytes(buf), "sig": sig, "bake": bake.job.get("sig", ""), "undo": undo, "code": _code_sig()}
        _drop_rec(f)
        if side:
            with open(_side_path(f) + ".tmp", "wb") as fh:
                fh.write(side)
            os.replace(_side_path(f) + ".tmp", _side_path(f))
        with open(f + ".tmp", "wb") as fh:
            fh.write(buf)
        os.replace(f + ".tmp", f)
        _save_rec(f, rec)
        log("editor bake %s: %d atlas layers, %d vertex-light streams (+%.1f MB)" % (lv, len(layers), len(vtx), (len(buf) - n0) / 1048576))
    return written


# ------------------------------------------------------------------------------------------------ offline check
def check(key, src_dir, work, log=print):
    """offline proof on copies of a map's level paks (src_dir/*.pak, e.g. maps-edit/<key>/geometry): the step injects the editor's bake
    (atlas bytes == the editor's mip 0, vertex light == the editor's values), a second run gives the same bytes, undo gives the input back, and
    over a lightmap_fix-style injection the editor's blocks replace / merge with it and undo gives that back.  -> True when everything holds"""
    import shutil
    import glob
    import level_edit as le
    import lightmap_fix as lf
    import bakedao_scan as bs
    bake = Bake(key)
    if bake.problem:
        log("check: %s" % bake.problem)
        return False
    os.environ[ENV] = "1"
    tmp = os.path.join(work, "edbake-check")
    shutil.rmtree(tmp, ignore_errors=True)
    os.makedirs(tmp)
    paks = []
    for f in sorted(glob.glob(os.path.join(src_dir, "*.pak"))):
        if not f.endswith("-phys.pak"):
            paks.append(os.path.join(tmp, os.path.basename(f)))
            shutil.copyfile(f, paks[-1])
    orig = {f: _sha(f) for f in paks}
    ok = True

    def expect(c, what):
        nonlocal ok
        log("  %s %s" % ("PASS" if c else "FAIL", what))
        ok &= bool(c)

    log("check 1: plain level paks (no lightmap_fix injection)")
    apply(paks, key, work, None, tmp, log)
    em = EditorMap(bake.map)
    recs = {f: json.load(open(_rec_path(f))) for f in paks if os.path.exists(_rec_path(f))}
    expect(recs, "%d level paks carry the bake" % len(recs))
    seen = set()
    for f, rec in recs.items():
        p = ndpak.Pak(f)
        by = {t["desc"]: t for t in ndpak.textures(p)}
        for d, _hx, h in rec["undo"]["descs"]:
            t = by[d]
            hh = (t["hash"] - 1) & (2 ** 64 - 1)
            seen.add(hh)
            got = bytes(p.d[t["data"]:t["data"] + t["size"]])
            want = tight_blocks(bake.atlases[hh])[3]
            nd = (np.frombuffer(got, np.uint8).reshape(-1, 16) != np.frombuffer(want, np.uint8).reshape(-1, 16)).any(1).sum() if len(got) == len(want) else -1
            expect(got == want, "%s %016x: injected atlas == editor's host/%016x.bin mip 0 (%d bytes, %d blocks differ)" % (_level(f), hh, hh, len(got), nd))
        vt = [(i, v) for i, v in (read_vtx(bake.vtx) if bake.vtx else []) if em.levels[int(em.place[i][0])] == _level(f)]
        if vt:
            again = vertex_patches(p, _level(f), em, vt, lambda m: None)
            expect(rec["undo"]["vtx"] and not again, "%s: %d vertex-light streams written, a second pass finds nothing left to change" % (_level(f), len(rec["undo"]["vtx"])))
            found = {}
            vertex_patches(ndpak.Pak(os.path.join(src_dir, os.path.basename(f))), _level(f), em, vt, lambda m: None, found)   # found in the input pak (same offsets)
            worst = 0.0
            for i, v in vt:
                if i not in found:
                    continue
                st, ii = found[i]
                n = len(v)
                raw = bs.unpack_bits(p.d, st["buf"], st["vcount"], st["bits"])[ii * n:(ii + 1) * n].astype(np.float64)
                sc0, of = np.array(st["scale"][:3]), np.array(st["off"][:3])
                sc = np.array(struct.unpack_from("<3f", p.d, st["at"] + 32))           # the output pak's scale (grown where the editor is brighter)
                use = np.array(st["bits"][:3]) > 0
                got = raw[:, :3] * sc + of
                tol = np.where(use, 0.5 * sc + 0.51 * sc0 * (sc != sc0), 1)            # half a step; + the old step where the stream was re-quantised
                worst = max(worst, float((np.abs(got - v[:, :3]) / tol)[:, use].max()))
            expect(len(found) == len(vt), "%s: all %d vertex-light draws found in the pak" % (_level(f), len(vt)))
            expect(worst <= 1 + 1e-6, "%s: vertex light in the pak == the editor's values within half a quantisation step (worst %.2f of the allowed)" % (_level(f), worst))
    left = set(bake.atlases) - seen
    expect(not left, "every changed atlas of the bake was injected (%d of %d)" % (len(seen), len(bake.atlases)))
    once = {f: _sha(f) for f in recs}
    apply(paks, key, work, None, tmp, lambda m: None)
    expect(all(_sha(f) == s for f, s in once.items()), "a second run gives the same bytes")
    unapply(paks, log)
    expect(all(_sha(f) == orig[f] for f in paks), "undo gives every input pak back byte for byte")
    # 2: a lightmap_fix-style injection in the biggest changed BC6H layer: some blocks the editor changed, some it did not
    log("check 2: over a lightmap_fix injection")
    texels = layer_texels(bake)
    best = None
    for f in paks:
        p = ndpak.Pak(f)
        import lightmap_atlas as la
        for k, t in la.lightmap_textures(p).items():
            h = t["hash"]
            if h in bake.atlases and _is_bc6(t["fmt"]) and h in texels and (best is None or len(texels[h]) > best[3]):
                best = (f, k, t, len(texels[h]))
    if best is None:
        expect(False, "a BC6H layer with changed texels to test on")
        return ok
    f, k, t, _n = best
    h = t["hash"]
    fmt, w, hh, D = dict_atlas(h, work, log)
    E = tight_blocks(bake.atlases[h])[3]
    bD, bE = _blocks(D), _blocks(E)
    che = np.nonzero((bE != bD).any(1))[0]
    nbx = w // 4
    rng = np.random.default_rng(7)
    lm_both = rng.choice(che, max(1, len(che) // 4), replace=False)
    far = np.setdiff1d(np.arange(len(bD)), che)
    lm_only = rng.choice(far, 200, replace=False)
    img = lf.decode_tex(fmt, w, hh, D)
    sel = np.r_[lm_both, lm_only]
    for b_ in sel:
        y0, x0 = (b_ // nbx) * 4, (b_ % nbx) * 4
        img[y0:y0 + 4, x0:x0 + 4, :3] *= 1.7                  # 'lightmap_fix brightened these'
    L = lf.encode_blocks(fmt, w, hh, D, img, sel % nbx, sel // nbx)
    buf, _c = lf.inject(open(f, "rb").read(), t["desc"], h, fmt, w, hh, 1, L)
    open(f, "wb").write(buf)
    lm_sha = _sha(f)
    lm_buf = open(f, "rb").read()
    p0 = ndpak.Pak(f)
    lm_at = next(x for x in ndpak.textures(p0) if x["desc"] == t["desc"])["data"]
    previews = sum(x["size"] for x in ndpak.textures(p0) if x["hash"] in bake.atlases)     # the other layers: stock previews, injected as usual
    apply(paks, key, work, None, tmp, log)
    now = open(f, "rb").read()
    at = next(x for x in ndpak.textures(ndpak.Pak(f)) if x["desc"] == t["desc"])["data"]
    d0, d1 = dead_bytes(lm_buf), dead_bytes(now)
    expect(at == lm_at and d1 - d0 <= previews,
           "%s: the atlas over lightmap_fix's is written in place (payload at 0x%x, was 0x%x); new dead trailer bytes %d, at most the %d of the "
           "stock previews the other layers replace (as lightmap_fix's own inject)" % (_level(f), at, lm_at, d1 - d0, previews))
    p = ndpak.Pak(f)
    t2 = next(x for x in ndpak.textures(p) if x["desc"] == t["desc"])
    R = _blocks(bytes(p.d[t2["data"]:t2["data"] + t2["size"]]))
    bL = _blocks(L)
    only_e = np.setdiff1d(che, lm_both)
    expect(t2["hash"] == h + 1, "%s %s: hash stays %016x + 1 (lightmap_fix's), payload replaced" % (_level(f), k, h))
    expect((R[only_e] == bE[only_e]).all(), "%d blocks only the editor changed: the editor's bytes" % len(only_e))
    expect((R[lm_only] == bL[lm_only]).all(), "%d blocks only lightmap_fix changed: lightmap_fix's bytes" % len(lm_only))
    rest = np.setdiff1d(np.arange(len(bD)), np.r_[che, lm_only])
    expect((R[rest] == bD[rest]).all(), "%d untouched blocks: ND's bytes" % len(rest))
    ie, il, ir = (lf.decode_tex(fmt, w, hh, x.tobytes()) for x in (bE, bL, R))
    m = np.zeros((hh, w), bool)
    m[texels[h][:, 1], texels[h][:, 0]] = True
    bm = np.zeros((hh, w), bool)
    for b_ in lm_both:
        y0, x0 = (b_ // nbx) * 4, (b_ % nbx) * 4
        bm[y0:y0 + 4, x0:x0 + 4] = True
    rel = lambda a, b: float(np.median(np.abs(a - b).sum(-1) / np.maximum(np.abs(b).sum(-1), 1e-4)))
    expect(rel(ir[bm & m], ie[bm & m]) < 0.1 and rel(ir[bm & ~m], il[bm & ~m]) < 0.1 if (bm & ~m).any() else rel(ir[bm & m], ie[bm & m]) < 0.1,
           "%d blocks both changed: the editor's texels where it baked (median diff %.3f), lightmap_fix's elsewhere (%.3f)"
           % (len(lm_both), rel(ir[bm & m], ie[bm & m]), rel(ir[bm & ~m], il[bm & ~m]) if (bm & ~m).any() else 0))
    unapply(paks, log)
    expect(_sha(f) == lm_sha, "undo gives the lightmap_fix-injected pak back byte for byte")
    log("check %s: %s" % (key, "PASS" if ok else "FAIL"))
    return ok


# ------------------------------------------------------------------------------------------------ CLI
def main(argv):
    if len(argv) >= 3 and argv[0] == "check":
        opt = lambda k, d=None: argv[argv.index(k) + 1] if k in argv else d
        import level_edit as le
        return 0 if check(argv[1], argv[2], opt("--work", le.CACHE)) else 1
    if len(argv) >= 2 and argv[0] == "status":
        b = Bake(argv[1])
        print("bake folder:", b.dir)
        if b.job is not None:
            print("job sig %s, geoedits stamp %s, build digest %s" % (b.job.get("sig"), b.job.get("geoedits"), geoedits_digest(argv[1]) or "(no geoedits files)"))
            print("%d atlases, vertex light %s" % (len(b.atlases), "%d records" % len(read_vtx(b.vtx)) if b.vtx else "none"))
        print("problem:", b.problem or "none")
        os.environ.setdefault(ENV, "1")
        print("taken:", b.gate())
        return 0
    if len(argv) >= 3 and argv[0] == "apply":
        opt = lambda k, d=None: argv[argv.index(k) + 1] if k in argv else d
        work = opt("--work")
        paks = [a for a in argv[2:] if a.endswith(".pak")]
        w = apply(paks, argv[1], work, None, opt("--out"), print)
        print("written:", *w, sep="\n  ")
        return 0
    if len(argv) >= 2 and argv[0] == "undo":
        unapply(argv[1:], print)
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
