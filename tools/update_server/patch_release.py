"""Patch downloads for a whole release in one command, so the patch step cannot be left out.

  python patch_release.py make --new CLIENT_DIR --old CLIENT_DIR [--old CLIENT_DIR2 ...] --out DIR
                               [--new-part1 part1.dat --old-part1 OLD_DATA OLD_PART1]
      makes a T2PT patch (make_patch.py) for every big file of the new client that differs from an old client, keeps the
      ones that are worth it, and writes DIR/install.sh for the update server
  python patch_release.py check --manifest NEW.json --old-manifest OLD.json [--old-manifest OLD2.json]
      exit 1 when a big file changed and the new manifest has no patch from the old copy

CLIENT_DIR = the folder that was published (t2r-ext.dll, t2r-maps/main/t2r-data.bin, ...).
After publish.py on the server: copy DIR there and run  bash install.sh <update-data> <manifest json> [<part1 manifest>]
"""
import argparse
import json
import os
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import make_patch as mp

MIN_SIZE = 3_000_000          # smaller files are cheaper to fetch whole than to track
MAX_RATIO = 0.8               # a patch bigger than this part of the file is not worth the apply time
DATA = "t2r-maps/main/t2r-data.bin"


def big_files(root):
    out = {}
    for d, _dirs, names in os.walk(root):
        for n in names:
            p = os.path.join(d, n)
            if os.path.getsize(p) >= MIN_SIZE:
                out[os.path.relpath(p, root).replace("\\", "/")] = p
    return out


def make(new_dir, old_dirs, out, new_part1=None, old_part1=()):
    os.makedirs(out, exist_ok=True)
    rows, made, seen = [], [], set()

    def one(kind, label, args, new_path, old_sha, part1=False):
        key = (label, old_sha)
        if key in seen:
            return
        seen.add(key)
        name = "%s-%s.t2pt" % (label.replace("/", "_"), old_sha[:8])
        path = os.path.join(out, name)
        info = mp.make(kind, args, path)
        full = os.path.getsize(new_path)
        keep = info["size"] <= full * MAX_RATIO
        rows.append((label, old_sha[:8], full, info["size"], keep))
        if keep:
            made.append((name, part1))
        else:
            os.remove(path)

    for rel, new_path in sorted(big_files(new_dir).items()):
        new_sha = mp.sha256_file(new_path).hex()
        for old_dir in old_dirs:
            old_path = os.path.join(old_dir, rel)
            if not os.path.isfile(old_path):
                continue
            old_sha = mp.sha256_file(old_path).hex()
            if old_sha != new_sha:
                kind = "data" if rel == DATA else "file"
                one(kind, rel, [old_path, new_path], new_path, old_sha)

    if new_part1:
        new_data = os.path.join(new_dir, DATA)
        for old_data, old_side in old_part1:
            old_sha = mp.sha256_file(old_side).hex()
            if old_sha != mp.sha256_file(new_part1).hex():
                one("part1", "part1.dat", [old_data, old_side, new_data, new_part1], new_part1, old_sha, part1=True)

    shutil.copyfile(os.path.join(HERE, "make_patch.py"), os.path.join(out, "make_patch.py"))
    lines = ["#!/bin/sh", "# bash install.sh <update-data> <manifest json> [<part1 manifest json>]", "set -e",
             'D="$(cd "$(dirname "$0")" && pwd)"', 'cp "$2" "$2.bak-patch"']
    if any(p for _n, p in made):
        lines.append('cp "$3" "$3.bak-patch"')
    for name, part1 in made:
        lines.append('python3 "$D/make_patch.py" install --data "$1" --manifest "%s" "$D/%s"%s'
                     % ("$3" if part1 else "$2", name, " --part1" if part1 else ""))
    with open(os.path.join(out, "install.sh"), "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")

    print("\nfile, from, full MB, patch MB")
    for label, frm, full, size, keep in rows:
        print("  %-36s %s %9.1f %9.1f%s" % (label, frm, full / 1e6, size / 1e6, "" if keep else "   not kept: full download"))
    print("%d patch(es) in %s" % (len(made), out))
    return rows


def check(manifest, old_manifests):
    def load(p):
        with open(p, encoding="utf-8") as f:
            return {e["path"]: e for e in json.load(f)["files"]}

    new, missing = load(manifest), []
    for om in old_manifests:
        for path, old in load(om).items():
            e = new.get(path)
            if not e or e["size"] < MIN_SIZE or e["sha256"] == old["sha256"]:
                continue
            if not any(p.get("from") == old["sha256"] for p in e.get("patches", [])):
                missing.append((path, old["sha256"][:8], e["size"]))
    for path, frm, size in sorted(set(missing)):
        print("NO PATCH  %s from %s: players download %.1f MB" % (path, frm, size / 1e6))
    if not missing:
        print("every changed big file has a patch")
    return 1 if missing else 0


def main(argv=None):
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    m = sub.add_parser("make")
    m.add_argument("--new", required=True)
    m.add_argument("--old", action="append", required=True)
    m.add_argument("--out", required=True)
    m.add_argument("--new-part1")
    m.add_argument("--old-part1", nargs=2, action="append", default=[], metavar=("OLD_DATA", "OLD_PART1"))
    c = sub.add_parser("check")
    c.add_argument("--manifest", required=True)
    c.add_argument("--old-manifest", action="append", required=True)
    a = ap.parse_args(argv)
    if a.cmd == "check":
        return check(a.manifest, a.old_manifest)
    make(a.new, a.old, a.out, a.new_part1, a.old_part1)
    return 0


if __name__ == "__main__":
    sys.exit(main())
