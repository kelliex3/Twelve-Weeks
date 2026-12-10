"""quick_level.py - one stock map's level pak (tools/features/levels/to1-pvp-<map>-ingame.pak, what the Scene Editor saves) as pack
members, without the data build. The steps build_dll.py runs on it, for this map only:

  level pak copy        tools/features/levels/<stem>.pak -> pak68/<stem>.pak
  stock_edits           actor lines for placed props / vehicle presets (pak68.txt), climb / vault records (FEATURE_DB_2 of the pak),
                        geometry / collision edits (data/<key>-geoedits.json / -colledits.json -> edited level paks, level_edit cache)
  level_props           painted grass / leaves -> actor97/t2r-lv-*.pak + spawner art + pak68.txt actor lines

on a mini stage that starts from the last full build's stage (re/modfs_feat: pak68.txt as that build wrote it). Every output file that
differs from the full build's stage file is a member to put (out/put.tsv, for quickpack.py update / quick_release.py). Run for an
unedited map, it must find no change: that is the reproduction check.

  python tools/quick_level.py --tree E:/ClaudeTLOU/wt/weaponpage --map houses --out <dir>

Only the stock maps (editor_stock.STOCK keys: forest, gas-station, school, shipyard, resort, seraphite-camp, houses). The SP-section
maps go through sp_maps_build.apply (level sets, Part I paks, collectibles): those need the data build.
Known difference to a full build: an `actor` line of a prop that was REMOVED from the map stays in pak68.txt (the full build starts from
a fresh pak68.txt). Harmless (the actor loads, nothing places it) and gone with the next full build.
"""
import argparse
import hashlib
import os
import shutil
import sys
import tempfile
import time


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tree", required=True)
    ap.add_argument("--stage", help="the last full build's stage (default <tree>/re/modfs_feat)")
    ap.add_argument("--map", required=True, help="stock map key (houses, school ...)")
    ap.add_argument("--out", required=True)
    ap.add_argument("--level-pak", help="use this level pak instead of the tree's tools/features/levels/<stem>.pak (a private edit)")
    a = ap.parse_args()
    t0 = time.perf_counter()
    tree = os.path.abspath(a.tree)
    stage = os.path.abspath(a.stage or os.path.join(tree, "re", "modfs_feat"))
    for d in ("maps", "features", ""):
        sys.path.insert(0, os.path.join(tree, "tools", d))
    import editor_stock
    if a.map not in editor_stock.STOCK:
        raise SystemExit(f"quick_level: {a.map} is not a stock map ({', '.join(editor_stock.STOCK)}); SP-section maps need the data build")
    stem = "to1-pvp-%s-ingame" % editor_stock.STOCK[a.map]["pak"]
    src = os.path.abspath(a.level_pak) if a.level_pak else os.path.join(tree, "tools", "features", "levels", stem + ".pak")
    if not os.path.exists(src):
        raise SystemExit(f"quick_level: {src} missing")
    os.makedirs(a.out, exist_ok=True)
    mini = tempfile.mkdtemp(prefix="qlevel_")
    try:
        os.makedirs(os.path.join(mini, "pak68"))
        shutil.copyfile(os.path.join(stage, "pak68.txt"), os.path.join(mini, "pak68.txt"))
        shutil.copyfile(src, os.path.join(mini, "pak68", stem + ".pak"))
        import stock_edits
        import level_props
        if os.environ.get("T2R_STOCK_EDITS", "1") != "0":
            stock_edits.stage_actors(mini, a.map)
            stock_edits.stage_features(mini, a.map)
            if stock_edits.has_edits(a.map):
                import level_edit
                ed = stock_edits.level_edits(a.map)
                if ed:
                    files = level_edit.build_edits(ed, out_dir=os.path.join(level_edit.CACHE, "out", "stock-" + a.map), key=a.map)
                    for f in files:
                        shutil.copyfile(f, os.path.join(mini, "pak68", os.path.basename(f)))
        level_props.stage(mini)
        puts, new = [], []
        for root, _, fs in os.walk(mini):
            for f in fs:
                p = os.path.join(root, f)
                rel = os.path.relpath(p, mini).replace(os.sep, "/")
                old = os.path.join(stage, rel)
                data = open(p, "rb").read()
                if os.path.exists(old) and open(old, "rb").read() == data:
                    continue
                if not os.path.exists(old):
                    new.append(rel)
                dst = os.path.join(a.out, rel.replace("/", "__"))
                shutil.copyfile(p, dst)
                puts.append((rel, dst))
                print(f"quick_level: {rel}: {'NEW' if rel in new else 'changed'} ({len(data)} bytes, blake2b {hashlib.blake2b(data, digest_size=20).hexdigest()[:12]})")
        with open(os.path.join(a.out, "put.tsv"), "w", encoding="utf-8", newline="\n") as f:
            for k, p in puts:
                f.write(f"{k}\t{p}\n")
        print(f"quick_level: {a.map}: {len(puts)} member(s) changed ({len(new)} new) in {time.perf_counter() - t0:.1f} s"
              + ("" if puts else " - same as the full build's stage"))
    finally:
        shutil.rmtree(mini, ignore_errors=True)


if __name__ == "__main__":
    main()
