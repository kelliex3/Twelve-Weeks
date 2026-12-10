"""quick_release.py - ship a small change on top of the last full build, IN PLACE, without the 20-30 minute rebuild.

A full build (build_release_204b.py + build_ext.py + stamp_pack.py) stays the release reference. This updates one of its outputs:

  data   tools/quick_notes.py (patch notes), tools/quick_level.py (a stock map's level pak) and/or --put members -> tools/quickpack.py update (only the changed chunks are written,
         then FNV / sampled FNV / build id and the winmm stamps are refreshed)
  ext    the release ext (t2r-ext-abi-release.c) and the dev ext (t2r-ext-abi.c) compiled AT THE SAME TIME (build_ext.py, its content
         cache: an unchanged ext costs 0.5 s)

Targets (where the files are changed in place):
  --dist DIR   a full build's dist folder: client/t2r-maps/main/t2r-data.bin, part1/t2r-maps/part1/part1.dat, winmm-rel-<v>.dll,
               winmm-dev-<v>.dll, t2r-ext-<v>-rel.dll, t2r-ext-<v>-dev.dll
  --game DIR   a game folder (client A): t2r-maps/main/t2r-data.bin, t2r-maps/part1/part1.dat, winmm.dll (restamped), t2r-ext.dll
               (= the dev ext when --ext). Check IN-USE.txt first: this writes the client's own files.

  python release/quick_release.py --tree E:/ClaudeTLOU/wt/weaponpage --dist C:/t2r-wt/dist-204live --notes --ext
  python release/quick_release.py --tree ... --game C:/Games/T2R-A --put actor97/foo.pak=E:/x/foo.pak

Run it with the full build's environment (the export lines of the build script: C:/t2r-wt/quick-env-204live.sh), so the widget
pages and the ext see the same switches. Nothing here deletes a member: a picture removed from re/patch-notes stays in the pack
(unreferenced) until the next full build.
"""
import argparse
import concurrent.futures
import os
import shutil
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.join(os.path.dirname(HERE), "tools")
sys.path.insert(0, TOOLS)

ROWS = []


def step(name, t0):
    ROWS.append((name, time.perf_counter() - t0))
    print(f"quick: {name}: {ROWS[-1][1]:.1f} s", flush=True)


def ext_build(tree, src, out, log, mode="release"):
    """build_ext.py of the tree (its sources, generated headers and cache); returns (rc, seconds)"""
    t0 = time.perf_counter()
    with open(log, "w") as f:
        rc = subprocess.call([sys.executable, os.path.join(tree, "tools", "ext", "build_ext.py"), out, "--mode", mode, "--src", src],
                             cwd=os.path.join(tree, "tools", "ext"), stdout=f, stderr=subprocess.STDOUT)
    return rc, time.perf_counter() - t0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tree", required=True)
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--dist")
    g.add_argument("--game")
    ap.add_argument("--version", default="204")
    ap.add_argument("--notes", action="store_true", help="patch notes text + pictures (quick_notes.py)")
    ap.add_argument("--notes-rev", help="patch notes inputs from this commit (reproduction checks)")
    ap.add_argument("--pic", action="append", default=[], help="name.png=file: a replaced patch notes picture (implies --notes)")
    ap.add_argument("--notes-file", help="an edited copy of tools/features/patch_notes.py to use instead of the tree's")
    ap.add_argument("--level", action="append", default=[], help="stock map key whose level pak changed (tools/quick_level.py); key=file.pak = a private level pak")
    ap.add_argument("--put", action="append", default=[], help="psarc path=file")
    ap.add_argument("--ext", action="store_true", help="compile the release + dev ext in parallel")
    ap.add_argument("--ext-mode", default="release", choices=("release", "fast"),
                    help="fast = -O1, about 2x faster (86 s vs 175 s): A/B test builds only, NEVER a shipped ext")
    ap.add_argument("--slack", type=int, default=0, help="MiB of main payload slack to make first (once per full build)")
    a = ap.parse_args()
    wall = time.perf_counter()
    tree = os.path.abspath(a.tree)
    v = a.version
    if a.dist:
        data = os.path.join(a.dist, "client", "t2r-maps", "main", "t2r-data.bin")
        part1 = os.path.join(a.dist, "part1", "t2r-maps", "part1", "part1.dat")
        stamps = [os.path.join(a.dist, f"winmm-rel-{v}.dll"), os.path.join(a.dist, f"winmm-dev-{v}.dll")]
        ext_out = {"rel": os.path.join(a.dist, f"t2r-ext-{v}-rel.dll"), "dev": os.path.join(a.dist, f"t2r-ext-{v}-dev.dll")}
    else:
        data = os.path.join(a.game, "t2r-maps", "main", "t2r-data.bin")
        part1 = os.path.join(a.game, "t2r-maps", "part1", "part1.dat")
        stamps = [os.path.join(a.game, "winmm.dll")]
        ext_out = {"dev": os.path.join(a.game, "t2r-ext.dll")}
    if not os.path.exists(part1):
        part1 = None
    for p in [data] + stamps:
        if not os.path.exists(p):
            raise SystemExit(f"quick: {p} missing")

    # the ext compiles run beside the data work (two gcc processes; each is one big unity compile)
    pool = concurrent.futures.ThreadPoolExecutor(2)
    futs = {}
    ext_tmp = {}
    if a.ext:
        logdir = tempfile.gettempdir()
        srcs = {"rel": "t2r-ext-abi-release.c", "dev": "t2r-ext-abi.c"}
        # compiled under the full build's own file name (t2r-ext-<v>-rel.dll / -dev.dll): MinGW ld's auto image base is a hash of the
        # output name, so another name = another image base = every absolute pointer in .data / .rdata differs from the full build's DLL
        tdir = tempfile.mkdtemp(prefix="quickext_")
        for k in ext_out:
            ext_tmp[k] = os.path.join(tdir, f"t2r-ext-{v}-{k}.dll")
            futs[k] = pool.submit(ext_build, tree, srcs[k], ext_tmp[k], os.path.join(logdir, f"quick-ext-{k}.log"), a.ext_mode)

    puts = []
    tmp = tempfile.mkdtemp(prefix="quickrel_")
    try:
        if a.notes or a.pic or a.notes_file:
            t0 = time.perf_counter()
            cmd = [sys.executable, os.path.join(TOOLS, "quick_notes.py"), "--tree", tree, "--out", os.path.join(tmp, "notes"),
                   "--data", data] + (["--part1", part1] if part1 else []) + (["--rev", a.notes_rev] if a.notes_rev else []) \
                + (["--notes-file", a.notes_file] if a.notes_file else []) + [x for p in a.pic for x in ("--pic", p)]
            subprocess.run(cmd, check=True)
            for line in open(os.path.join(tmp, "notes", "put.tsv"), encoding="utf-8"):
                k, p = line.rstrip("\n").split("\t")
                puts.append((k, p))
            step("patch notes producer (widget pak + pictures)", t0)
        for lv in a.level:
            t0 = time.perf_counter()
            key, _, pak = lv.partition("=")
            od = os.path.join(tmp, "level-" + key)
            subprocess.run([sys.executable, os.path.join(TOOLS, "quick_level.py"), "--tree", tree, "--map", key, "--out", od]
                           + (["--level-pak", pak] if pak else []), check=True)
            for line in open(os.path.join(od, "put.tsv"), encoding="utf-8"):
                k, p = line.rstrip("\n").split("\t")
                puts.append((k, p))
            step(f"map {key} producer (level pak + stock edits + level props)", t0)
        for p in a.put:
            k, _, f = p.partition("=")
            puts.append((k, f))
        if puts or a.slack:
            t0 = time.perf_counter()
            import quickpack
            ch = {k: open(f, "rb").read() for k, f in puts}
            pl = quickpack.Payload(data, part1, writable=True)
            ar = quickpack.Archive(pl)
            if a.slack:
                quickpack.relayout(pl, ar, a.slack << 20)
            st = quickpack.update(pl, ar, ch) if ch else {"changed": 0}
            step(f"in-place pack ({st['changed']} members changed)", t0)
            t0 = time.perf_counter()
            if st["changed"] or a.slack:
                quickpack.finish(pl, stamps)
            pl.close()
            step("payload FNV / build id + winmm stamps", t0)
        if futs:
            t0 = time.perf_counter()
            for k, f in futs.items():
                rc, sec = f.result()
                if rc:
                    raise SystemExit(f"quick: {k} ext compile failed (rc {rc}), see {os.path.join(tempfile.gettempdir(), f'quick-ext-{k}.log')}")
                shutil.copyfile(ext_tmp[k], ext_out[k])
                os.remove(ext_tmp[k])
                ROWS.append((f"{k} ext compile (parallel)", sec))
            step("wait for the ext compiles", t0)
    finally:
        pool.shutdown()
        shutil.rmtree(tmp, ignore_errors=True)
    print("\n=== quick release profile ===")
    for n, s in ROWS:
        print(f"{n:55s} {s:7.1f}")
    print(f"{'TOTAL wall':55s} {time.perf_counter() - wall:7.1f}")


if __name__ == "__main__":
    main()
