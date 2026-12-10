"""quick_notes.py - the in-game patch notes (tools/features/patch_notes.py + re/patch-notes/<VERSION>/*.png) as pack members, without
a data build. Same code paths as build_dll.py:

  actor97/gui2-widgets.pak               re/modfs copy -> supplement-tab icon swap -> widgets_patch.patch_widgets (every page, notes included)
  gtex1/streaming/t2r/pn/<VER>-<file>    the PNG -> png_pal (8-bit palette) -> png_opt (lossless recode)

Writes the files to --out and a put list for quickpack.py (`update --put-list <out>/put.tsv`). quickpack only writes members whose
bytes differ, so an unchanged widget pak costs nothing.

Language tables: notes texts that are translation keys become widget ciphers (loc_widgets.REGISTRY). The tables (text2/*.common)
are built by the data build only, so every cipher of this run must already be in the pack's text2/eng.common with the same English
text (--data); otherwise this stops ("needs a data build").

  python tools/quick_notes.py --tree E:/ClaudeTLOU/wt/weaponpage --out <dir> [--rev <git rev>] [--data t2r-data.bin --part1 part1.dat]
    --rev: take patch_notes.py and re/patch-notes/ from that commit of the tree (a reproduction check of an older build)
"""
import argparse
import importlib.util
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tree", required=True, help="the worktree whose tools/features and re/ the build uses")
    ap.add_argument("--out", required=True)
    ap.add_argument("--rev")
    ap.add_argument("--data")
    ap.add_argument("--part1")
    a = ap.parse_args()
    t0 = time.perf_counter()
    tree = os.path.abspath(a.tree)
    feat = os.path.join(tree, "tools", "features")
    sys.path.insert(0, feat)
    os.makedirs(a.out, exist_ok=True)
    tmp = tempfile.mkdtemp(prefix="qnotes_")
    try:
        if a.rev:                                    # inputs of that commit: patch_notes.py + the pictures
            src = subprocess.run(["git", "-C", tree, "show", f"{a.rev}:tools/features/patch_notes.py"], check=True, capture_output=True).stdout
            pnf = os.path.join(tmp, "patch_notes.py")
            open(pnf, "wb").write(src)
            spec = importlib.util.spec_from_file_location("patch_notes", pnf)
            pn = importlib.util.module_from_spec(spec)
            spec.loader.exec_module(pn)
            sys.modules["patch_notes"] = pn
            root = os.path.join(tmp, "root")
            pdir = os.path.join(root, "re", "patch-notes", str(pn.VERSION))
            os.makedirs(pdir)
            ls = subprocess.run(["git", "-C", tree, "ls-tree", "--name-only", f"{a.rev}:re/patch-notes/{pn.VERSION}"], check=True,
                                capture_output=True, text=True).stdout.split()
            for f in ls:
                open(os.path.join(pdir, f), "wb").write(subprocess.run(["git", "-C", tree, "show", f"{a.rev}:re/patch-notes/{pn.VERSION}/{f}"],
                                                                         check=True, capture_output=True).stdout)
        import notice_widgets2
        if a.rev:
            notice_widgets2.ROOT = root
        import widgets_patch
        import loc_widgets
        puts = []
        # 1. the widget pak (build_dll.py: wp = stage copy of re/modfs; supplement-tab swap; widgets_patch.patch_widgets)
        wp = os.path.join(a.out, "gui2-widgets.pak")
        wd = open(os.path.join(tree, "re", "modfs", "actor97", "gui2-widgets.pak"), "rb").read()
        open(wp, "wb").write(wd.replace(b"hud/player-menu/supplement-tab", b"hud/collectibles/coin-category"))
        t1 = time.perf_counter()
        widgets_patch.patch_widgets(wp)
        t2 = time.perf_counter()
        puts.append(("actor97/gui2-widgets.pak", wp))
        # 2. pictures: staged under a mini stage, then the build's own png_pal + png_opt passes over it
        stage = os.path.join(tmp, "stage")
        pics = notice_widgets2.patch_pictures()
        for s, nm in pics:
            d = os.path.join(stage, "gtex1", "streaming", "t2r", "pn", nm)
            os.makedirs(os.path.dirname(d), exist_ok=True)
            shutil.copyfile(s, d)
        if pics and os.environ.get("T2R_PNGPAL", "1") != "0":
            subprocess.run([sys.executable, os.path.join(feat, "png_pal.py"), "--stage", stage], check=True)
            import png_opt
            png_opt.optimize_stage(stage)
        for s, nm in pics:
            d = os.path.join(a.out, "pn-" + nm)
            shutil.copyfile(os.path.join(stage, "gtex1", "streaming", "t2r", "pn", nm), d)
            puts.append(("gtex1/streaming/t2r/pn/" + nm, d))
        t3 = time.perf_counter()
        # 3. language tables untouched?
        if a.data:
            sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
            import quickpack
            import loc_tables
            pl = quickpack.Payload(a.data, a.part1)
            ar = quickpack.Archive(pl)
            ef = os.path.join(tmp, "eng.common")
            open(ef, "wb").write(ar.file("text2/eng.common"))
            pl.close()
            eng = loc_tables.load(ef)
            miss = [n for n, t in loc_widgets.REGISTRY.items() if eng.get(loc_widgets.fnv64(n)) != t.encode("utf-8")]
            if miss:
                raise SystemExit(f"quick_notes: {len(miss)} widget cipher(s) not in the pack's language tables (e.g. {miss[0]} = "
                                 f"{loc_widgets.REGISTRY[miss[0]][:60]!r}): the notes text is a translation key now - needs a data build")
            print(f"quick_notes: {len(loc_widgets.REGISTRY)} widget ciphers all in text2/eng.common (language tables unchanged)")
        with open(os.path.join(a.out, "put.tsv"), "w", encoding="utf-8", newline="\n") as f:
            for k, p in puts:
                f.write(f"{k}\t{p}\n")
        json.dump({"rev": a.rev, "tree": tree, "pictures": [nm for _, nm in pics]}, open(os.path.join(a.out, "quick_notes.json"), "w"))
        print(f"quick_notes: widget pak {t2 - t1:.1f} s, {len(pics)} pictures {t3 - t2:.1f} s, total {time.perf_counter() - t0:.1f} s -> {a.out}/put.tsv")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    main()
