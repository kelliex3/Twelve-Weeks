"""What is inside a t2r-data.bin, and what an update adds to it.

  python data_report.py NEW_DATA [OLD_DATA] [--top N] [--json OUT]

Reads the pack chunk by chunk (small memory). Per file: bytes it takes in the data file, bytes that are not in OLD_DATA
(= what make_patch.py has to send), and files that are stored twice with the same contents. Needs numpy and lz4.
"""
import argparse
import bisect
import collections
import hashlib
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)

import lz4.block
import numpy as np

import make_patch as mp
import t2r_pack as tp


class Pack:
    def __init__(self, path):
        self.off, self.n, self.pos = mp.data_view(path)
        self.f = open(path, "rb")
        head = self.read(0, 0x28)
        magic, _ver, cnt, _start, self.total = struct.unpack_from("<4sIIIQ", head, 0)
        assert magic == b"DSAR", magic
        d = self.read(0, 0x28 + cnt * 0x20 - 8)
        self.ents = [struct.unpack_from("<QII", d, 0x28 + i * 0x20) for i in range(cnt)]
        self.starts, p = [], 0
        for _o, usz, _c in self.ents:
            self.starts.append(p)
            p += usz

    def read(self, rel, n):
        """n decrypted bytes at stream offset rel (data file part only)"""
        lo, hi = rel // 8 * 8, min((rel + n + 7) // 8 * 8, self.n)
        self.f.seek(self.off + lo)
        buf = bytearray(self.f.read(hi - lo))
        q = np.frombuffer(buf, dtype="<u8", count=len(buf) // 8)
        q[:] = tp._keystream_chunk(q, lo // 8)
        return buf[rel - lo:rel - lo + n]

    def unpacked(self, a, n):
        """n bytes of the decompressed PSARC image from offset a"""
        if not n:                      # an empty file's offset can point into a side file
            return b""
        out = bytearray()
        i = bisect.bisect_right(self.starts, a) - 1
        skip = a - self.starts[i]
        while len(out) < skip + n:
            o, usz, csz = self.ents[i]
            c = self.read(o, csz)
            out += c if csz == usz else lz4.block.decompress(bytes(c), uncompressed_size=usz)
            i += 1
        return bytes(out[skip:skip + n])

    def files(self):
        """[(path, offset, size)] of the PSARC, by offset"""
        h = self.unpacked(0, 32)
        toc_len, esz, n = struct.unpack_from(">III", h, 12)
        toc = self.unpacked(0, toc_len)
        ents = []
        for i in range(n):
            e = toc[32 + i * esz:32 + (i + 1) * esz]
            ents.append((e[:16], int.from_bytes(e[20:25], "big"), int.from_bytes(e[25:30], "big")))
        names = self.unpacked(ents[0][2], ents[0][1]).decode().split("\0")
        by_md5 = {hashlib.md5(p.encode()).digest(): p for p in names if p}
        return sorted(((by_md5[m], off, usz) for m, usz, off in ents[1:]), key=lambda x: x[1])

    def scan(self):
        """{path: {"usz", "disk", "keys"}} for the files stored in the data file (not in a Part I side file)"""
        out = {}
        for path, off, usz in self.files():
            i = bisect.bisect_left(self.starts, off)
            keys, disk, side = [], 0, False
            while i < len(self.ents) and self.starts[i] < off + usz:
                o, _u, csz = self.ents[i]
                if o + csz > self.n:
                    side = True
                    break
                keys.append((csz, hashlib.blake2b(self.read(o, csz), digest_size=16).digest()))
                disk += csz
                i += 1
            if not side:
                out[path] = {"usz": usz, "disk": disk, "keys": keys}
        return out


def pieces(data):
    """content-defined pieces of an unpacked file: cut at 16-byte positions picked by their own bytes (about 16 KiB apart),
    so the same texture or mesh block is found again at another place in another file"""
    q = np.frombuffer(data, dtype="<u8", count=len(data) // 16 * 2)
    h = (q[0::2] * np.uint64(0x9E3779B97F4A7C15)) ^ (q[1::2] * np.uint64(0xC2B2AE3D27D4EB4F))
    start = 0
    for c in (np.nonzero(h >> np.uint64(54) == 0)[0] * 16).tolist():
        while c - start > 0x40000:
            yield start, 0x40000
            start += 0x40000
        if c - start >= 4096:
            yield start, c - start
            start = c
    while start < len(data):
        n = min(0x40000, len(data) - start)
        yield start, n
        start += n


def content(pack, files, seen, own):
    """per file: (bytes (unpacked) in no piece of `seen`, bytes that are not zero runs). All-zero pieces cost next to nothing
    packed, so they are left out of both. own=True: the file's pieces count as seen for the files after it"""
    out = {}
    spans = {p: (off, usz) for p, off, usz in pack.files()}
    for path in sorted(files):
        off, usz = spans[path]
        data = pack.unpacked(off, usz)
        mv = memoryview(data)
        fresh = full = 0
        for a, n in pieces(data):
            if data.count(0, a, a + n) == n:
                continue
            full += n
            k = hashlib.blake2b(mv[a:a + n], digest_size=12).digest()
            if k not in seen:
                fresh += n
                if own:
                    seen.add(k)
        out[path] = (fresh, full)
    return out


def group(path):
    p = path.lstrip("/")
    parts = p.split("/")
    return "/".join(parts[:-1][:3]) or "(root)"


def mb(n):
    return "%8.1f" % (n / 1e6)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("new")
    ap.add_argument("old", nargs="?")
    ap.add_argument("--top", type=int, default=30)
    ap.add_argument("--json")
    ap.add_argument("--content", action="store_true", help="also compare unpacked contents (slower)")
    a = ap.parse_args()
    newpack, oldpack = Pack(a.new), Pack(a.old) if a.old else None
    new = newpack.scan()
    old = oldpack.scan() if a.old else {}
    have = {k for f in old.values() for k in f["keys"]}
    for f in new.values():
        f["send"] = sum(k[0] for k in f["keys"] if k not in have) if old else 0

    total = sum(f["disk"] for f in new.values())
    print("files %d, packed %s MB, unpacked %s MB" % (len(new), mb(total), mb(sum(f["usz"] for f in new.values()))))
    if old:
        added = [p for p in new if p not in old]
        changed = [p for p in new if p in old and new[p]["keys"] != old[p]["keys"]]
        gone = [p for p in old if p not in new]
        print("old files %d, packed %s MB" % (len(old), mb(sum(f["disk"] for f in old.values()))))
        print("added   %4d files, %s MB packed, %s MB to send" % (len(added), mb(sum(new[p]["disk"] for p in added)), mb(sum(new[p]["send"] for p in added))))
        print("changed %4d files, %s MB packed, %s MB to send" % (len(changed), mb(sum(new[p]["disk"] for p in changed)), mb(sum(new[p]["send"] for p in changed))))
        print("removed %4d files, %s MB" % (len(gone), mb(sum(old[p]["disk"] for p in gone))))

    for title, keyf in (("folder", group), ("extension", lambda p: os.path.splitext(p)[1] or "(none)")):
        g = collections.defaultdict(lambda: [0, 0, 0])
        for p, f in new.items():
            e = g[keyf(p)]
            e[0] += 1
            e[1] += f["disk"]
            e[2] += f["send"]
        print("\nby %s:  files, packed MB, MB to send" % title)
        for k, (c, d, s) in sorted(g.items(), key=lambda kv: -kv[1][1])[:a.top]:
            print("  %5d %s %s  %s" % (c, mb(d), mb(s), k))

    print("\nbiggest files:  packed MB, MB to send")
    for p, f in sorted(new.items(), key=lambda kv: -kv[1]["disk"])[:a.top]:
        print("  %s %s  %s" % (mb(f["disk"]), mb(f["send"]), p))

    dup = collections.defaultdict(list)
    for p, f in new.items():
        if f["disk"]:
            dup[tuple(f["keys"])].append(p)
    dups = sorted((v for v in dup.values() if len(v) > 1), key=lambda v: -new[v[0]]["disk"] * (len(v) - 1))
    print("\nsame contents stored more than once: %d sets, %s MB extra" % (len(dups), mb(sum(new[v[0]]["disk"] * (len(v) - 1) for v in dups))))
    for v in dups[:a.top]:
        print("  %s x%d  %s" % (mb(new[v[0]]["disk"]), len(v), ", ".join(v[:3])))

    if a.content:
        fresh = content(newpack, new, set(), True)
        scaled = lambda p, n, full: new[p]["disk"] * n / full if full else 0
        print("\ncontent repeated inside the new pack: about %s packed MB" % mb(sum(scaled(p, full - n, full) for p, (n, full) in fresh.items())))
        g = collections.defaultdict(float)
        for p, (n, full) in fresh.items():
            g[group(p)] += scaled(p, full - n, full)
        for k, v in sorted(g.items(), key=lambda kv: -kv[1])[:3]:
            print("  %s  %s" % (mb(v), k))
        if old:
            seen = set()
            content(oldpack, old, seen, True)
            nov = content(newpack, [p for p in new if new[p]["send"]], seen, False)
            g = collections.defaultdict(lambda: [0, 0])
            for p, (n, full) in nov.items():
                e = g[group(p)]
                e[0] += new[p]["send"]
                e[1] += min(new[p]["send"], scaled(p, n, full))
            print("to send now / of that really not in the old pack (packed MB):")
            for k, (s_, t) in sorted(g.items(), key=lambda kv: -kv[1][0])[:6]:
                print("  %s %s  %s" % (mb(s_), mb(t), k))
            print("  %s %s  all" % (mb(sum(v[0] for v in g.values())), mb(sum(v[1] for v in g.values()))))

    if a.json:
        with open(a.json, "w", encoding="utf-8") as f:
            json.dump({p: {"usz": f_["usz"], "disk": f_["disk"], "send": f_["send"]} for p, f_ in new.items()}, f)


if __name__ == "__main__":
    main()
