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
    ap.add_argument("--pic", action="append", default=[], help="name.png=file: use this picture instead of re/patch-notes/<VERSION>/name.png")
    ap.add_argument("--notes-file",help="use this patch_notes.py instead of the tree's (a private edit; pictures from the tree)")
    ap.add_argument("--data")
    ap.add_argument("--part1")
    a = ap.parse_args()
    t0 = time.perf_counter()
    tree = os.path.abspath(a.tree)
    feat = os.path.join(tree, "tools", "features")
    for d in ("", "features", "part1", "models", "maps", os.path.join("models", "figures")):   # build_dll.py's sys.path by the widget step
        sys.path.insert(0, os.path.join(tree, "tools", d))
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
        elif a.notes_file:                           # an edited copy of patch_notes.py (the pictures stay the tree's)
            spec = importlib.util.spec_from_file_location("patch_notes", os.path.abspath(a.notes_file))
            pn = importlib.util.module_from_spec(spec)
            spec.loader.exec_module(pn)
            sys.modules["patch_notes"] = pn
        import notice_widgets2
        if a.rev:
            notice_widgets2.ROOT = root
        if a.pic:                                    # replaced pictures: a copy of the picture folder with them swapped in
            import patch_notes
            ver = str(patch_notes.VERSION)
            d2 = os.path.join(tmp, "root2", "re", "patch-notes", ver)
            shutil.copytree(os.path.join(notice_widgets2.ROOT, "re", "patch-notes", ver), d2)
            for spec in a.pic:
                name, _, f = spec.partition("=")
                if not os.path.exists(os.path.join(d2, name)):
                    print(f"quick_notes: {name} is a NEW picture (patch_notes.py must show it with an img block)")
                shutil.copyfile(f, os.path.join(d2, name))
            notice_widgets2.ROOT = os.path.join(tmp, "root2")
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
        # 3. language tables: a notes line that is a translation key (tools/loc) is a widget cipher (loc_widgets.apply), read from
        #    text2/<lang>.common. Bring every table of the pack in step with this registry, the way loc_tables.finish_language_tables
        #    writes the ciphers: current ciphers = English text or the language's translation; ciphers of texts no page uses any more
        #    are dropped (any sid that is the cipher of a translation key but not in the registry and not in re/modfs' own eng.common).
        if a.data:
            sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
            import quickpack
            import loc_tables
            import locdata
            t4 = time.perf_counter()
            keys = set()
            for c in (locdata.codes() or ["pl"]):
                keys |= {k for _, k, v, _, _ in locdata.load(c) if "%" not in k and "{" not in k}
            universe = {loc_widgets.fnv64(loc_widgets.cipher_name(k)) for k in keys}
            base = set(loc_tables.load(os.path.join(tree, "re", "modfs", "text2", "eng.common")))
            cdir = {n: loc_widgets.fnv64(n) for n in loc_widgets.REGISTRY}
            cur = set(cdir.values())
            pl = quickpack.Payload(a.data, a.part1)
            ar = quickpack.Archive(pl)
            tabs = sorted(p for p in ar.files if p.startswith("text2/") and p.endswith(".common"))
            nchg = 0
            for rel in tabs:
                code = rel[len("text2/"):-len(".common")]
                src = os.path.join(tmp, "in-" + code + ".common")
                old = ar.file(rel)
                open(src, "wb").write(old)
                tab = loc_tables.load(src)
                drop = [s for s in tab if s in universe and s not in cur and s not in base]
                for s in drop:
                    del tab[s]
                key = loc_tables.LANGS.get(code)
                tr = loc_tables._translations(key)[0] if key else {}
                for name, text in loc_widgets.REGISTRY.items():
                    s = text.strip()
                    tab[cdir[name]] = (text.replace(s, tr[s]) if key and s in tr else text).encode("utf-8")
                dst = os.path.join(a.out, "text2-" + code + ".common")
                loc_tables.save(dst, tab)
                if open(dst, "rb").read() != old:
                    puts.append((rel, dst))
                    nchg += 1
                    print(f"quick_notes: {rel}: {len(drop)} old cipher(s) dropped, {len(cur)} current")
                else:
                    os.remove(dst)
            pl.close()
            print(f"quick_notes: language tables: {nchg} of {len(tabs)} changed ({time.perf_counter() - t4:.1f} s)")
        with open(os.path.join(a.out, "put.tsv"), "w", encoding="utf-8", newline="\n") as f:
            for k, p in puts:
                f.write(f"{k}\t{p}\n")
        json.dump({"rev": a.rev, "tree": tree, "pictures": [nm for _, nm in pics]}, open(os.path.join(a.out, "quick_notes.json"), "w"))
        print(f"quick_notes: widget pak {t2 - t1:.1f} s, {len(pics)} pictures {t3 - t2:.1f} s, total {time.perf_counter() - t0:.1f} s -> {a.out}/put.tsv")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    main()
