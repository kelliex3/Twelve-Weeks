"""test_quickpack.py - tools/quickpack.py on small synthetic packs: an in-place update must decode (with winmm's reader rules:
engine/archive.cpp + psarc-cipher.hpp XorRange) to exactly the files a full pack of the same content holds.

  python tools/tests/test_quickpack.py
"""
import hashlib
import os
import random
import shutil
import struct
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)
sys.path.insert(0, TOOLS)
sys.path.insert(0, os.path.join(TOOLS, "features"))
os.environ.setdefault("T2R_PACK_CACHE", "0")
import pack_file  # noqa: E402
import quickpack as qp  # noqa: E402
import t2r_pack  # noqa: E402

FAILS = []


def check(ok, what):
    print(("ok   " if ok else "FAIL ") + what)
    if not ok:
        FAILS.append(what)


def rnd(n, seed, comp=True):
    r = random.Random(seed)
    if comp:                                       # compressible: words
        words = [bytes(r.choice(b"abcdefghij") for _ in range(r.randint(2, 9))) for _ in range(64)]
        out = bytearray()
        while len(out) < n:
            out += r.choice(words) + b" "
        return bytes(out[:n])
    return r.randbytes(n)


def build(files, side, d):
    """full pack (t2r_pack.split_payload, the release path) -> (data path, part1 path)"""
    paths = sorted(files)
    meta = {"flags": 0, "paths": paths, "data_order": paths, "trail": False}
    phys, sidebytes, info = t2r_pack.split_payload(meta, dict(files), side, 0, check=None)
    bid = hashlib.sha256(phys).digest()[:16]
    data = os.path.join(d, "t2r-data.bin")
    pack_file.write_data_file(data, phys, t2r_pack.fnv_payload(phys), bid)
    p1 = os.path.join(d, "part1.dat")
    with open(p1, "wb") as f:
        f.write(sidebytes + bid)
    return data, p1


def decode(data, p1):
    """every file, read the way winmm + the engine read them (whole payload decrypted with lanes, DSAR rows, PSARC TOC)"""
    pl = qp.Payload(data, p1)
    ar = qp.Archive(pl)
    out = {p: ar.file(p) for p in ar.files}
    # header / trailer / hash consistency (what pack-file.cpp checks before mounting)
    fnv, sfnv, bid = qp.payload_hashes(pl)
    ok = fnv == pl.fnv and bid == pl.build_id and bytes(pl.pm[pl.size2:]) == bid
    # sampled fnv = pack_file.sampled_fnv over the main payload bytes
    ok = ok and sfnv == pack_file.sampled_fnv(bytes(pl.dm[pl.base1:pl.base1 + pl.size1]))
    rows = ar.rows
    span = sorted((int(r["comp"]), int(r["comp"] + r["csz"])) for r in rows)
    overlap = any(a2 < b1 for (a1, b1), (a2, b2) in zip(span, span[1:]))
    ok = ok and not overlap and span[0][0] >= qp.DSAR_HDR + qp.DSAR_ROW * len(rows)
    pl.close()
    return out, ok


def run(name, files, side, changes, slack=0, build_slack=0):
    d = tempfile.mkdtemp(prefix="qp_")
    try:
        os.environ["T2R_PACK_SLACK"] = str(build_slack)
        try:
            data, p1 = build(files, side, d)
        finally:
            os.environ.pop("T2R_PACK_SLACK")
        p1_before = open(p1, "rb").read()
        before, ok0 = decode(data, p1)
        check(before == files and ok0, f"{name}: full pack decodes")
        pl = qp.Payload(data, p1, writable=True)
        ar = qp.Archive(pl)
        if slack:
            qp.relayout(pl, ar, slack, log=lambda *_: None)
        st = qp.update(pl, ar, changes, log=lambda *_: None, side_paths=side)
        qp.finish(pl, log=lambda *_: None)
        pl.close()
        want = dict(files)
        want.update(changes)
        got, ok1 = decode(data, p1)
        check(got == want, f"{name}: in-place update decodes to the new files ({st.get('changed')} changed)")
        check(ok1, f"{name}: header / trailers / hashes / rows consistent")
        if build_slack and not any(p in side for p in changes):
            p1_after = open(p1, "rb").read()
            check(p1_after[:-16] == p1_before[:-16], f"{name}: part1.dat side bytes untouched (only the build id trailer)")
        d2 = os.path.join(d, "full")
        os.makedirs(d2)
        full, _ = decode(*build(want, side, d2))
        check(full == got, f"{name}: same members as a full pack of the new content")
        return st
    finally:
        shutil.rmtree(d, ignore_errors=True)


def main():
    files = {}
    for i in range(40):
        files[f"actor97/f{i:02d}.pak"] = rnd(random.Random(i).randint(1000, 700000), i, comp=i % 3 != 0)
    files["gtex1/streaming/t2r/pn/204-a.png"] = rnd(5000, 99)
    side = [f"pak68/p1-{i}.pak" for i in range(6)]
    for i, p in enumerate(side):
        files[p] = rnd(300000 + 7 * i, 200 + i, comp=i % 2 == 0)
    base = dict(files)

    run("same size edit", base, side, {"actor97/f05.pak": rnd(len(base["actor97/f05.pak"]), 1005)}, slack=0x10000 * 16)
    run("shrink", base, side, {"actor97/f07.pak": rnd(1234, 1007)}, slack=0x10000 * 16)
    run("grow past region", base, side, {"actor97/f01.pak": rnd(900000, 1001)}, slack=0x10000 * 32)
    run("new files", base, side, {f"gtex1/streaming/t2r/pn/204-new{i}.png": rnd(20000 + i, 3000 + i) for i in range(30)}, slack=0x10000 * 16)
    run("side file edit (part1 grows)", base, side, {side[2]: rnd(500000, 4002, comp=False)})
    run("many at once", base, side, {**{f"actor97/f{i:02d}.pak": rnd(random.Random(i).randint(1000, 900000), 5000 + i) for i in range(0, 40, 3)},
                                    side[0]: rnd(310000, 6000), "zz/new.bin": b"x" * 77}, slack=0x10000 * 64)
    run("header growth (many new files)", base, side, {f"t/{i:04d}.txt": b"%d" % i for i in range(3000)}, slack=0x10000 * 16)
    run("full build with T2R_PACK_SLACK=1: grow, no relayout", base, side, {"actor97/f01.pak": rnd(900000, 1001),
                                                                            "gtex1/streaming/t2r/pn/204-b.png": rnd(70000, 77)}, build_slack=1)
    try:
        run("no slack -> refused", base, side, {"actor97/f01.pak": rnd(900000, 1001)})
        check(False, "no slack: update should have been refused")
    except SystemExit as e:
        check("no room" in str(e), "no slack: refused with a clear message")
    print("FAILED: %d" % len(FAILS) if FAILS else "all passed")
    return 1 if FAILS else 0


if __name__ == "__main__":
    sys.exit(main())
