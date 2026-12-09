"""Gun models a player can pick (CUSTOMIZE | WEAPONS): the paks the build ships and the actors the MP level and the menu scenes load.

The list the game code uses is tools/ext/gun_models.h (GM_GUN); tests/test_gun_models.py compares the two. A picked model is drawn by
the game itself (a weapon's spawn info has a model override, tools/ext/gun_models.c), so nothing in weapon-art.bin changes. A model must
be in the level's actor list, or the game code keeps the standard one.

Every pak costs about 3 slots of the engine's geometry table (geo_count.py). Off unless T2R_GUN_MODELS=1 (the geometry count is near
the build's limit, so a build has to choose it)."""
import os
import re
import struct
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(TOOLS, "models"))
ON = os.environ.get("T2R_GUN_MODELS", "0") == "1"
SP = "sp-common.psarc"
# rifle-base / pump rig: the models were made for NPC guns and hang some parts on other joints than the player's gun, whose animations
# move the parts. The influences move to the player gun's joints (rebind.remap_joints, as the Tactical Shotgun's TAC_RIG_REMAP).
PUMP_RIG = {5: 6, 22: 27}                           # pump -> pump_base, lever_reload_door -> shotgun_load_door
MAG_RIG = {1: 2}                                    # the M14 of the MP level has its magazine on joint 2, these on joint 1
DBL_RIG = {31: 36, 33: 37, 32: 39, 34: 40}          # = dbl_barrel.SHELL_REMAP
# actor (engine name) -> how its pak is made. pak = the game's file, archive = where it is, old = rename (same length: a copy next to the
# game's own actor), remap = joints, textures = the pak's own archive has textures MP does not mount, drop = parts removed.
# plain = the game's pak from sp-common (mounted in MP) unchanged: nothing is shipped
PAKS = {
    "t2r-wm-beretta": dict(pak="pistol-a-semi-auto", old="pistol-beretta"),                  # (the game's pak carries the Colt in the mod)
    "pistol-cz75-dina": dict(pak="pistol-c-semi-auto-dina"),                  # (shipped for its suppressor can, CANS)
    "pistol-colt-1911-silver": dict(pak="pistol-b-semi-auto-1911-silver"),
    "pistol-colt-1911-dark": dict(pak="pistol-b-semi-auto-1911-dark"),
    "pistol-revolver-scar": dict(plain=1),
    "rifle-winchester-lever": dict(pak="rifle-caravaggio-lever"),
    "rifle-remington-81": dict(pak="rifle-rembrandt-81", remap=MAG_RIG),
    "rifle-mini-14-wood": dict(pak="rifle-mini-14-wood", archive="world-patrol-departure.psarc", remap=MAG_RIG, textures=1),
    "t2r-m14-no-scope": dict(pak="rifle-m14-sniper", old="rifle-m14-sniper", remap={1: 2, 24: 23}, drop=r"scope|crosshair"),
    "t2r-shotgun-tactical-old": dict(pak="shotgun-pump-stock-black", old="shotgun-pump-stock-black", remap=PUMP_RIG),
    "shotgun-remington-pump-sawedoff": dict(pak="shotgun-rembrandt-pump-sawedoff", remap=PUMP_RIG),
    "shotgun-pump-stock": dict(pak="shotgun-pump-stock", archive="world-game-start.psarc", remap=PUMP_RIG),
    "shotgun-dbl-barrel-scar": dict(pak="shotgun-dbl-barrel-scar", remap=DBL_RIG),
    "shotgun-baserri-over-under": dict(plain=1),
    "rifle-bolt-m24": dict(pak="rifle-bolt-m24", cover=1),
    "bow-lev": dict(plain=1),
    # RSASS (QNTM's model, a support-developer exclusive): built by tools/models/qntm_rsass.py from his paks (third-party art: never
    # in a public repo), read from PREBUILT. Missing there = not shipped (the game keeps the standard model).
    "t2r-rsassv": dict(prebuilt=1),
    "t2r-rsassc": dict(prebuilt=1),
}
# The suppressor can on the models of the guns that have a suppressed copy (without it a suppressed gun showed the standard model). The same can as the guns' own (dc_data_patches CAN_GRAFTS: rifle-autorifle4's,
# CAN_SELECT) on the "silencer" joint, which the gun's default joint list hides and its suppressed copy's shows; tools/ext/gun_models.c
# puts the picked model on the suppressed copy for the models listed here (GMF_CAN). Placement measured from each model's own barrel
# (bore axis: the rings of the muzzle face; tip: its front), the fit of the base guns kept: pistols at 0.8 with the rear 4 mm behind the
# tip (the Beretta's, user-tuned, kept as it is), rifles 3 cm over the tip, lever guns 5 mm, the Mini-14 3 mm (its front sight stands at
# the muzzle). actor -> (joint, scale, translate, ref point, [(into, from) per LOD]).
CAN_FROM = [0, 1, 2, 4, 5, 7]                       # the can's submeshes: LOD 0 x3, LOD 1 x2, LOD 2
P3 = [0, 0, 0, 1, 1, 2]
CANS = {
    "t2r-wm-beretta": (59, 0.8, (0.0, 0.0102, -0.2066), (0.0047, 0.07, 0.175), [1, 1, 1, 4, 4, 7]),
    "pistol-cz75-dina": (59, 0.8, (0.0, 0.0051, -0.2341), (-0.0065, 0.0651, 0.1476), P3),
    "pistol-colt-1911-silver": (59, 0.8, (0.0, -0.0033, -0.1973), (-0.0075, 0.0567, 0.1844), P3),
    "pistol-colt-1911-dark": (59, 0.8, (0.0, -0.0031, -0.1973), (-0.0075, 0.0569, 0.1844), P3),
    "rifle-remington-81": (16, 1.0, (0.0, -0.004, 0.1691), (-0.006, 0.071, 0.6611), P3),
    "rifle-mini-14-wood": (16, 1.0, (0.0, 0.0131, 0.2235), (-0.0085, 0.0881, 0.6885), [1, 1, 1, 2, 2, 3]),
    "t2r-m14-no-scope": (16, 1.0, (0.0, -0.0077, 0.247), (-0.007, 0.0673, 0.739), [1, 1, 1, 9, 9, 16]),
    "rifle-winchester-lever": (16, 1.0, (0.0, 0.0004, 0.4328), (-0.009, 0.0754, 0.8998), [1, 1, 1, 4, 4, 7]),
}
CANS_ON = os.environ.get("T2R_GUN_CANS", "1") != "0"
MAGS = ["rifle-remington-81-mag", "rifle-mini-14-mag"]        # the magazine in the hand while reloading (plain sp-common actors)
PREBUILT_MAGS = ["t2r-rsassv-mag"]                            # ... and ours, from PREBUILT
MAGS += PREBUILT_MAGS
PREBUILT = os.environ.get("T2R_QNTM_RSASS_DIR", "")
COPIES = [a for a, s in PAKS.items() if s.get("old")]         # own actor names: actor97.txt needs them


def _have(a):
    """a prebuilt pak is loaded only when it is there to ship"""
    return not (PAKS.get(a, {}).get("prebuilt") or a in PREBUILT_MAGS) or os.path.exists(os.path.join(PREBUILT, a + ".pak"))


def level_adds():
    return ["actor " + a for a in list(PAKS) + MAGS if _have(a)] if ON else []


def bench_actors():
    return [a for a in PAKS if _have(a)] if ON else []


def _read(pak, archive):
    import dsar_list
    game = os.environ.get("T2_GAME", ".")
    d, ent, bs, bsz = dsar_list.open_files(os.path.join(game, "build", "pc", "main", archive))
    return dsar_list.extract(d, ent, bs, bsz, "actor97/" + pak + ".pak")


def _load(data):
    import ndpak
    with tempfile.NamedTemporaryFile(suffix=".pak", delete=False) as f:
        f.write(data)
    try:
        return ndpak.Pak(f.name)
    finally:
        os.unlink(f.name)


def _drop_parts(data, pat):
    """every triangle of the submeshes whose name matches -> degenerate (all LODs), same file size"""
    p, out, n = _load(data), bytearray(data), 0
    for sm in p.submeshes:
        if not re.search(pat, sm["name"].split("|")[-1].lower()):
            continue
        idx = p.indices(sm)
        for t in range(0, len(idx), 3):
            struct.pack_into("<3H", out, sm["index"] + 2 * t, idx[t], idx[t], idx[t])
            n += 1
    assert n, "no part matches %r" % pat
    return bytes(out), n


def _m24_cover(data):
    """The M24's magazine cover is painted like the stock, a pale strip across its metal floor plate that reads as a part sticking through.
    Its texture coordinates move onto the plate's own metal, in every LOD (same file size)."""
    p, out, n = _load(data), bytearray(data), 0
    for sm in p.submeshes:
        pos = p.positions(sm)
        st = [s for s in sm["streams"] if s["type"] == 65]
        if pos is None or not st:
            continue
        st, idx, par = st[0], p.indices(sm), list(range(len(pos)))

        def root(a):
            while par[a] != a:
                par[a] = par[par[a]]
                a = par[a]
            return a
        for t in range(0, len(idx), 3):
            for k in (1, 2):
                par[root(idx[t])] = root(idx[t + k])
        shells = {}
        for v in range(len(pos)):
            shells.setdefault(root(v), []).append(v)
        bits, stride = st["bits"], sum(st["bits"])
        for vs in shells.values():
            if not all(0.1035 < pos[v][2] < 0.2075 and 0.0215 < pos[v][1] < 0.0345 and abs(pos[v][0]) < 0.0185 for v in vs):
                continue
            for v in vs:
                uv = (0.7535 - (pos[v][1] - 0.022) / 0.012 * 0.006, 0.505 + (pos[v][2] - 0.105) / 0.101 * 0.2)
                bo = st["buf"] * 8 + v * stride
                for c in range(2):
                    b = bits[c]
                    raw = max(0, min((1 << b) - 1, round((uv[c] - st["off"][c]) / st["scale"][c])))
                    at, sh = bo >> 3, bo & 7
                    w = int.from_bytes(out[at:at + 8], "little")
                    out[at:at + 8] = (w & ~(((1 << b) - 1) << sh) | raw << sh).to_bytes(8, "little")
                    bo += b
                n += 1
    assert n, "no magazine cover found"
    return bytes(out), n


def build_one(actor, source=None):
    """-> (pak file name, bytes, what was done) of a shipped model; source = the game's pak when it is already read"""
    import rebind
    s = PAKS.get(actor, {"prebuilt": 1} if actor in PREBUILT_MAGS else None)
    if s.get("prebuilt"):
        f = os.path.join(PREBUILT, actor + ".pak")
        return actor, (open(f, "rb").read() if os.path.exists(f) else None), "prebuilt " + f
    arc = s.get("archive", SP)
    data = source if source is not None else _read(s["pak"], arc)
    done = []
    if s.get("textures"):
        import pak_graft
        import texfix
        rep = {}
        data = pak_graft.compact_trailer(texfix.fix(data, [arc], rep))
        assert not rep["left"], "%s: textures found nowhere: %s" % (actor, rep["left"])
        done.append("%d of %d textures put in" % (rep["injected"], rep["textures"]))
    if s.get("drop"):
        data, n = _drop_parts(data, s["drop"])
        done.append("%d triangles removed" % n)
    if s.get("cover"):
        data, n = _m24_cover(data)
        done.append("magazine cover repainted, %d vertices" % n)
    if s.get("remap"):
        buf = bytearray(data)
        moved = rebind.remap_joints(buf, _load(data), s["remap"])
        assert any(moved.values()), "%s: nothing on joints %s" % (actor, s["remap"])
        data = bytes(buf)
        done.append("joints moved %s" % {"%d>%d" % (a, s["remap"][a]): n for a, n in moved.items() if n})
    name = s["pak"]
    if s.get("old"):
        import rename_pak
        data, n = rename_pak.rename(data, s["old"], actor)
        assert n, "%s: no name to change" % actor
        name = actor
        done.append("%d names changed" % n)
    return name, data, ", ".join(done)


def add_can(actor, data):
    """the suppressor can grafted onto a model's pak (CANS) by the pak editor; -> new bytes"""
    import subprocess
    root = os.path.dirname(TOOLS)
    cli = os.path.join(root, "tlou2_pak_editor", "build", "gcc", "pak_editor_cli.exe")
    env = dict(os.environ, PATH=os.path.join(TOOLS, "win", "ext", "msys64", "ucrt64", "bin") + os.pathsep + os.environ["PATH"])
    sys.path.insert(0, HERE)
    import dc_data_patches as dp
    joint, scale, t, ref, into = CANS[actor]
    canpak = os.path.join(root, "re", "models", dp.CAN_SOURCE)
    work = tempfile.mkdtemp(prefix="gmcan-")
    cur = os.path.join(work, "src.pak")
    open(cur, "wb").write(data)
    for k, (i, f) in enumerate(zip(into, CAN_FROM)):
        out = os.path.join(work, "g%d.pak" % k)
        r = subprocess.run([cli, "graft", cur, canpak, out, "--into", str(i), "--from", str(f), *dp.CAN_SELECT,
                            "--translate", *map(str, t), "--joint", str(joint), "--ref", *map(str, ref), "--scale", str(scale)],
                           env=env, capture_output=True, text=True)
        if r.returncode:
            raise SystemExit("gun model can %s %d<-%d: %s" % (actor, i, f, r.stderr.strip()))
        os.remove(cur)
        cur = out
    data = open(cur, "rb").read()
    os.remove(cur)
    os.rmdir(work)
    return data


def stage(stage_dir, paths, order):
    """build_dll: writes the shipped model paks to the stage and lists them"""
    if not ON:
        return
    os.makedirs(os.path.join(stage_dir, "actor97"), exist_ok=True)
    for actor, s in list(PAKS.items()) + [(m, {"prebuilt": 1}) for m in PREBUILT_MAGS]:
        if s.get("plain"):
            continue
        name, data, done = build_one(actor)
        if data is None:
            print("gun model: %s NOT shipped (%s missing: run tools/models/qntm_rsass.py build)" % (actor, done))
            continue
        if CANS_ON and actor in CANS:
            data = add_can(actor, data)
            done = (done + ", " if done else "") + "suppressor can"
        p = "actor97/" + name + ".pak"
        assert p not in paths, "%s is already shipped: a second build of it would replace that one" % p
        open(os.path.join(stage_dir, p), "wb").write(data)
        for lst in (paths, order):
            lst.insert(lst.index("actor97/rifle-autorifle4.pak") + 1, p)
        print("gun model: %s (%s)" % (actor, done))


if __name__ == "__main__":          # python gun_models.py <out dir>: builds the shipped paks there (a check without a build)
    for a, s in PAKS.items():
        if not s.get("plain"):
            nm, dat, what = build_one(a)
            if dat is None:
                print("%-34s missing (%s)" % (a, what))
                continue
            open(os.path.join(sys.argv[1], nm + ".pak"), "wb").write(dat)
            print("%-34s %8d bytes  %s" % (a, len(dat), what))
