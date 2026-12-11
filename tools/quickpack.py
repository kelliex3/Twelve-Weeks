"""quickpack.py - read and update t2r-data.bin + part1.dat IN PLACE (no full repack).

The pack (tools/t2r_pack.py) is three layers: PSARC (files stored raw, TOC sorted by md5(path)) inside DSAR (one lz4 block per
<= 256 KiB chunk, cut at every file start) inside the T2ME keystream (XOR, keyed by the absolute payload position). The payload is
t2r-data.bin [0x10000, 0x10000 + size1) followed by part1.dat [0, size2) (pack_file.py: view1 + view2, one address space).

The source winmm (engine/archive.cpp BuildBiasedDsarIndex, FillChunk) reads chunks through the DSAR table only: every chunk carries its
own compressed offset, so a chunk may sit anywhere in the payload. That is what makes an in-place update possible:
  * a changed file's chunks are recompressed; each goes back into its old slot when it fits, else into free space (slack);
  * a file that grows past its old PSARC region gets a new region at the end of the decompressed space (new DSAR rows);
  * the PSARC header (TOC + block sizes) and the DSAR table are rewritten in place;
  * then the payload FNV, the sampled FNV and the build id are recomputed, the header and both trailers rewritten,
    and the winmm DLLs re-stamped (tools/winmm_abi/stamp_pack.py, same values the full build stamps).

  python tools/quickpack.py members <t2r-data.bin> [--part1 part1.dat] [--out members.json]
"""
import argparse
import concurrent.futures
import hashlib
import json
import mmap
import os
import struct
import sys
import time

import lz4.block
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import t2r_pack  # noqa: E402

HDR = 0x10000
DATA_MAGIC = 0x44523254
DSAR_HDR = 0x20                     # magic, version, chunk count, index size, decompressed size, 'PADDING*'
DSAR_ROW = 0x20                     # decOfs, compOfs, sizeDec, sizeCom, tag (compType 3 + 0x55 pad)
PSARC_BLOCK = 0x10000


def keystream_bytes(pos, n):
    """the T2ME keystream for payload bytes [pos, pos + n) (winmm psarc-cipher.hpp XorRange: lane i of qword pos >> 3)"""
    q0, q1 = pos >> 3, (pos + n + 7) >> 3
    ks = t2r_pack._keystream_chunk(np.zeros(q1 - q0, dtype=np.uint64), q0).astype("<u8").tobytes()
    a = pos - (q0 << 3)
    return ks[a:a + n]


def xor_bytes(buf, pos):
    k = np.frombuffer(keystream_bytes(pos, len(buf)), dtype=np.uint8)
    return (np.frombuffer(bytes(buf), dtype=np.uint8) ^ k).tobytes()


class Payload:
    """t2r-data.bin (+ part1.dat) as one encrypted address space; read-only unless writable=True"""

    def __init__(self, data, part1=None, writable=False):
        self.data_path, self.part1_path = data, part1
        mode = "r+b" if writable else "rb"
        self.fd = open(data, mode)
        self.dm = mmap.mmap(self.fd.fileno(), 0, access=mmap.ACCESS_WRITE if writable else mmap.ACCESS_READ)
        magic, ver, self.size1, self.fnv = struct.unpack_from("<IIQQ", self.dm, 0)
        assert (magic, ver) == (DATA_MAGIC, 1), (hex(magic), ver)
        self.build_id = bytes(self.dm[0x18:0x28])
        hdr, self.delta = struct.unpack_from("<QQ", self.dm, 0x28)
        assert hdr == HDR and len(self.dm) == HDR + self.delta + self.size1 + 16, "t2r-data.bin layout"
        self.base1 = HDR + self.delta
        self.pf = self.pm = None
        self.size2 = 0
        if part1:
            self.pf = open(part1, mode)
            self.pm = mmap.mmap(self.pf.fileno(), 0, access=mmap.ACCESS_WRITE if writable else mmap.ACCESS_READ)
            self.size2 = len(self.pm) - 16
            if bytes(self.pm[self.size2:]) != self.build_id:
                raise SystemExit(f"{part1}: build-id trailer differs from {data}")

    def raw(self, pos, n):
        """encrypted bytes [pos, pos + n) of the payload"""
        out = []
        if pos < self.size1:
            m = min(n, self.size1 - pos)
            out.append(self.dm[self.base1 + pos:self.base1 + pos + m])
            pos, n = pos + m, n - m
        if n:
            assert self.pm is not None and pos - self.size1 + n <= self.size2, "read past the payload (no part1.dat?)"
            out.append(self.pm[pos - self.size1:pos - self.size1 + n])
        return b"".join(out)

    def plain_from(self):
        """stream bytes from here on are not XORed (t2r_pack.TAIL_XOR off: the last len % 8 bytes, as every shipped build so far)"""
        total = self.size1 + self.size2
        return total if t2r_pack.TAIL_XOR else total - total % 8

    def _xor(self, buf, pos):
        out = xor_bytes(buf, pos)
        pf = self.plain_from()
        if pos + len(buf) > pf:                      # (undo the XOR on the plain tail)
            k = max(pos, pf) - pos
            out = out[:k] + bytes(buf[k:])
        return out

    def dec(self, pos, n):
        return self._xor(self.raw(pos, n), pos)

    def _tail(self):
        """(position, plain bytes) of the plain tail: they get the keystream once a size change moves them off the end"""
        pf = self.plain_from()
        total = self.size1 + self.size2
        return pf, (self.dec(pf, total - pf) if total > pf else b"")

    def write(self, pos, plain):
        """encrypt `plain` for payload position pos and write it (main and / or side file)"""
        enc = self._xor(plain, pos)
        n = len(enc)
        if pos < self.size1:
            m = min(n, self.size1 - pos)
            self.dm[self.base1 + pos:self.base1 + pos + m] = enc[:m]
            enc, pos, n = enc[m:], pos + m, n - m
        if n:
            assert pos - self.size1 + n <= self.size2, "write past the payload"
            self.pm[pos - self.size1:pos - self.size1 + n] = enc

    def flush(self):
        self.dm.flush()
        if self.pm is not None:
            self.pm.flush()

    def _remap(self, which, new_len):
        f = self.fd if which == "d" else self.pf
        m = self.dm if which == "d" else self.pm
        m.flush()
        m.close()
        f.truncate(new_len)
        m = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_WRITE)
        if which == "d":
            self.dm = m
        else:
            self.pm = m

    def grow_side(self, n):
        """part1.dat grows by n bytes (zeros) before its build-id trailer"""
        tp, tail = self._tail()
        bid = bytes(self.pm[self.size2:self.size2 + 16])
        self._remap("p", self.size2 + n + 16)
        self.pm[self.size2:self.size2 + 16] = bytes(16)
        self.size2 += n
        self.pm[self.size2:self.size2 + 16] = bid
        if tail:
            self.write(tp, tail)

    def grow_main(self, n):
        """the main payload grows by n bytes (raw zeros, never read) at its end; the caller moves the side region (relayout)"""
        if not self.size2:
            tp, tail = self._tail()
        bid = bytes(self.dm[len(self.dm) - 16:])
        self._remap("d", len(self.dm) + n)
        self.dm[self.base1 + self.size1:self.base1 + self.size1 + 16] = bytes(16)
        self.size1 += n
        struct.pack_into("<Q", self.dm, 8, self.size1)
        self.dm[len(self.dm) - 16:] = bid
        if not self.size2 and tail:
            self.write(tp, tail)

    def close(self):
        for m in (self.dm, self.pm):
            if m is not None:
                m.close()
        for f in (self.fd, self.pf):
            if f is not None:
                f.close()


class Archive:
    """the DSAR table and the PSARC TOC of a payload"""

    def __init__(self, pl):
        self.pl = pl
        magic, ver, n, isz, total = struct.unpack_from("<4sIIIQ", pl.dec(0, DSAR_HDR), 0)
        assert magic == b"DSAR" and isz == DSAR_HDR + DSAR_ROW * n, (magic, n, isz)
        self.total = total
        rows = np.frombuffer(pl.dec(DSAR_HDR, DSAR_ROW * n), dtype=[("dec", "<u8"), ("comp", "<u8"), ("usz", "<u4"), ("csz", "<u4"), ("tag", "<u8")])
        self.rows = rows.copy()
        assert int(self.rows["dec"][0]) == 0 and int(self.rows["dec"][-1]) + int(self.rows["usz"][-1]) == total, "DSAR rows do not cover the space"
        self._parse_psarc()

    def chunk(self, i):
        r = self.rows[i]
        raw = self.pl.dec(int(r["comp"]), int(r["csz"]))
        return lz4.block.decompress(raw, uncompressed_size=int(r["usz"]))

    def read(self, off, n):
        """decompressed bytes [off, off + n) of the PSARC image"""
        if n == 0:
            return b""
        dec = self.rows["dec"]
        i = int(np.searchsorted(dec, off, side="right")) - 1
        out = []
        end = off + n
        while off < end:
            c = self.chunk(i)
            a = off - int(dec[i])
            b = min(len(c), end - int(dec[i]))
            out.append(c[a:b])
            off += b - a
            i += 1
        return b"".join(out)

    def _parse_psarc(self):
        head = self.read(0, 32)
        magic, vmaj, vmin, comp, toc_len, esz, n, bsize, flags = struct.unpack_from(">4sHH4sIIIII", head, 0)
        assert magic == b"PSAR" and esz == 30 and bsize == PSARC_BLOCK, (magic, esz, bsize)
        self.flags, self.toc_len = flags, toc_len
        hb = self.read(0, toc_len)
        self.toc = []
        for i in range(n):
            e = hb[32 + i * 30:32 + (i + 1) * 30]
            self.toc.append((bytes(e[:16]), int.from_bytes(e[16:20], "big"), int.from_bytes(e[20:25], "big"), int.from_bytes(e[25:30], "big")))
        bt = 32 + n * 30
        self.bsizes = list(struct.unpack_from(">%dH" % ((toc_len - bt) // 2), hb, bt))
        _, bi, usz, off = self.toc[0]
        man = self.read(off, usz).decode()
        paths = man.split("\0")
        self.trail = paths[-1] == ""
        if self.trail:
            paths = paths[:-1]
        self.paths = paths
        by_md5 = {hashlib.md5(p.encode()).digest(): p for p in paths}
        self.files = {}                      # path -> (block index, size, offset)
        for md5, bi, usz, off in self.toc[1:]:
            self.files[by_md5[md5]] = (bi, usz, off)

    def file(self, path):
        bi, usz, off = self.files[path]
        return self.read(off, usz)

    def members(self, workers=8):
        """path -> [size, blake2b-160 hex] of every file (chunks decoded on `workers` threads)"""
        def one(p):
            d = self.file(p)
            return p, [len(d), hashlib.blake2b(d, digest_size=20).hexdigest()]
        with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as ex:
            return dict(ex.map(one, sorted(self.files)))


# ------------------------------------------------------------------ hashes over the mapped payload (no full copy in memory)
_FNV2_C = r"""
#include <stdint.h>
#include <stddef.h>
/* FNV-1a-64 qword-wise over two buffers played back to back (t2r_pack.fnv_payload over a + b; only a may end mid-qword) */
uint64_t fnv_two(const uint8_t *a, size_t na, const uint8_t *b, size_t nb) {
    uint64_t h = 0xCBF29CE484222325ULL;
    size_t i, nq = na / 8;
    for (i = 0; i < nq; i++) { uint64_t v; __builtin_memcpy(&v, a + 8 * i, 8); h = (h ^ v) * 0x100000001B3ULL; }
    if (na % 8 == 0) {
        nq = nb / 8;
        for (i = 0; i < nq; i++) { uint64_t v; __builtin_memcpy(&v, b + 8 * i, 8); h = (h ^ v) * 0x100000001B3ULL; }
        for (i = nq * 8; i < nb; i++) h = (h ^ b[i]) * 0x100000001B3ULL;
    } else {
        for (i = nq * 8; i < na; i++) h = (h ^ a[i]) * 0x100000001B3ULL;
    }
    return h;
}
"""
_fnv2 = None


def _fnv_lib():
    global _fnv2
    if _fnv2 is None:
        import ctypes
        import subprocess
        d = os.environ.get("T2R_QUICK_CACHE") or os.path.join(os.environ.get("TEMP", HERE), "t2r-quickpack")
        os.makedirs(d, exist_ok=True)
        tag = hashlib.sha1(_FNV2_C.encode()).hexdigest()[:10]
        dll = os.path.join(d, f"fnv2-{tag}.dll")
        if not os.path.exists(dll):
            gcc = None
            for c in (os.path.join(HERE, "win", "ext", "msys64", "ucrt64", "bin", "gcc.exe"),
                      "E:/ClaudeTLOU/TLOU2MP Revival/tools/win/ext/msys64/ucrt64/bin/gcc.exe"):
                if os.path.exists(c):
                    gcc = c
                    break
            src = os.path.join(d, f"fnv2-{tag}.c")
            open(src, "w").write(_FNV2_C)
            env = dict(os.environ, PATH=os.path.dirname(gcc) + os.pathsep + os.environ.get("PATH", ""))
            subprocess.run([gcc, "-O2", "-shared", "-o", dll + ".tmp", src], check=True, env=env, capture_output=True)
            os.replace(dll + ".tmp", dll)
        lib = ctypes.CDLL(dll)
        lib.fnv_two.restype = ctypes.c_uint64
        lib.fnv_two.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_void_p, ctypes.c_size_t]
        t = bytes(range(256)) * 3 + b"xyz"
        assert lib.fnv_two(t, len(t), b"", 0) == t2r_pack.fnv_payload_py(t), "fnv2 self-test"
        _fnv2 = lib
    return _fnv2


def _addr(mm, off, n):
    a = np.frombuffer(mm, dtype=np.uint8, count=n, offset=off)
    return a.ctypes.data, a


def payload_hashes(pl):
    """-> (fnv, sampled fnv, build id) of the main payload [0, size1) exactly as t2r_pack.pack_file_bytes computes them"""
    lib = _fnv_lib()
    p, keep = _addr(pl.dm, pl.base1, pl.size1)
    fnv = lib.fnv_two(p, pl.size1, None, 0)
    del keep
    h = 0xCBF29CE484222325
    for o in list(range(0, pl.size1 - 4096 + 1, 0x4000000)) + [pl.size1 - 4096]:
        for (v,) in struct.iter_unpack("<Q", pl.dm[pl.base1 + o:pl.base1 + o + 4096]):
            h = ((h ^ v) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    sha = hashlib.sha256()
    for o in range(0, pl.size1, 1 << 26):
        sha.update(pl.dm[pl.base1 + o:pl.base1 + min(pl.size1, o + (1 << 26))])
    return fnv, h, sha.digest()[:16]


# ------------------------------------------------------------------ stamping (= tools/winmm_abi/stamp_pack.py, same offsets)
def stamp_winmm(path, cfg, out=None):
    d = bytearray(open(path, "rb").read())
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    nsec = struct.unpack_from("<H", d, pe + 6)[0]
    tab = pe + 24 + struct.unpack_from("<H", d, pe + 20)[0]
    for i in range(nsec):
        b = tab + 40 * i
        if bytes(d[b:b + 8]).rstrip(b"\0") == b".t2rps":
            vs, va, rs, off = struct.unpack_from("<IIII", d, b + 8)
            break
    else:
        raise SystemExit(f"{path}: no .t2rps section")
    assert struct.unpack_from("<II", d, off) == (0x44533150, 2) and rs >= 0xC8, f"{path}: not a source winmm descriptor"
    struct.pack_into("<Q", d, off + 0x60, cfg["size2"])
    d[off + 0x68:off + 0x78] = cfg["build_id"]
    struct.pack_into("<QQQQ", d, off + 0xA0, cfg["size1"], cfg["fnv"], cfg["delta"], cfg["sfnv"])
    struct.pack_into("<II", d, off + 0xC0, 0x53503254, 1)
    dst = out or path
    with open(dst + ".tmp", "wb") as f:
        f.write(d)
    os.replace(dst + ".tmp", dst)
    return dst


# ------------------------------------------------------------------ the in-place update
class Space:
    """free compressed space of one region [lo, hi) of the payload, 16-byte granular, first fit"""

    def __init__(self, lo, hi, used):
        self.lo, self.hi = lo, hi
        self.free = []                               # sorted [a, b)
        pos = lo
        for a, b in sorted(used):
            if b <= lo or a >= hi:
                continue
            if a > pos:
                self.free.append([pos, a])
            pos = max(pos, b)
        if pos < hi:
            self.free.append([pos, hi])

    def total(self):
        return sum(b - a for a, b in self.free)

    def release(self, a, b):
        a, b = max(a, self.lo), min(b, self.hi)
        if a >= b:
            return
        self.free.append([a, b])
        self.free.sort()
        m = []
        for x in self.free:
            if m and x[0] <= m[-1][1]:
                m[-1][1] = max(m[-1][1], x[1])
            else:
                m.append(x)
        self.free = m

    def take_at(self, a, n):
        for i, (x, y) in enumerate(self.free):
            if x <= a and a + n <= y:
                parts = [[x, a]] if a > x else []
                if a + n < y:
                    parts.append([a + n, y])
                self.free[i:i + 1] = parts
                return True
        return False

    def take(self, n):
        for i, (x, y) in enumerate(self.free):
            a = (x + 15) & ~15
            if a + n <= y:
                self.take_at(a, n)
                return a
        return None

    def reserve(self, a, b):
        """make [a, b) unavailable (the DSAR index grows into it)"""
        out = []
        for x, y in self.free:
            if y <= a or x >= b:
                out.append([x, y])
            else:
                if x < a:
                    out.append([x, a])
                if y > b:
                    out.append([b, y])
        self.free = out


def update(pl, ar, changes, log=print, side_paths=()):
    """changes: {psarc path: new bytes}. Rewrites what changed IN PLACE in pl (opened writable). -> stats dict.
    Raises SystemExit when the main payload has no room left (full build needed, or `relayout --slack`)."""
    t0 = time.perf_counter()
    rows = ar.rows
    n_old = len(rows)
    dec = rows["dec"].astype(np.int64)
    usz = rows["usz"].astype(np.int64)
    comp = rows["comp"].astype(np.int64)
    csz = rows["csz"].astype(np.int64)
    side_set = set(side_paths)

    files = dict(ar.files)
    files[None] = (ar.toc[0][1], ar.toc[0][2], ar.toc[0][3])          # the manifest
    paths = list(ar.paths)
    bsizes = list(ar.bsizes)
    total = ar.total

    def regions():
        starts = sorted(set(v[2] for v in files.values()) | {total, end})
        reg = {}
        for k, (bi, n, off) in files.items():
            if n == 0:
                reg[k] = (off, off)
            else:
                j = starts.index(off)
                reg[k] = (off, starts[j + 1])
        return reg

    def chunk_of(off):
        return int(np.searchsorted(dec, off, side="right")) - 1

    def is_side_file(k):
        if k in side_set:
            return True
        if k is None or k not in ar.files or ar.files[k][1] == 0:
            return False
        return int(comp[chunk_of(ar.files[k][2])]) >= pl.size1

    over = {}                                        # key -> (dec offset, bytes): the new content of each placed file
    zeros = []                                       # (a, b) dead decompressed ranges (zero filled)
    appended = []                                    # (key, offset, size) new regions at the end
    end = total
    changed = []

    def nblocks(n):
        return max(1, -(-n // PSARC_BLOCK))

    def set_blocks(bi, n):
        sizes = [PSARC_BLOCK] * (n // PSARC_BLOCK) + ([n % PSARC_BLOCK] if n % PSARC_BLOCK or n == 0 else [])
        for i, x in enumerate(sizes):
            bsizes[bi + i] = 0 if x == PSARC_BLOCK else x

    def append(k, data):
        nonlocal end
        off = (end + 15) & ~15
        if off > end:
            zeros.append((end, off))
        end = off + len(data)
        appended.append((k, off, len(data)))
        return off

    def place(k, data, force_move=False):
        reg = regions()
        old = files.get(k)
        if old is not None and not force_move and 0 < len(data) <= reg[k][1] - reg[k][0]:
            off = old[2]
            if off + len(data) < reg[k][1]:
                zeros.append((off + len(data), reg[k][1]))
        else:
            if old is not None and reg[k][1] > reg[k][0]:
                zeros.append(reg[k])
            off = append(k, data)
        nb = nblocks(len(data))
        if old is not None and nb <= nblocks(old[1]):
            bi = old[0]
        else:
            bi = len(bsizes)
            bsizes.extend([0] * nb)
        set_blocks(bi, len(data))
        files[k] = (bi, len(data), off)
        over[k] = (off, data)
        if k not in changed:
            changed.append(k)

    for k, data in changes.items():
        if k in ar.files and ar.file(k) == data:
            continue
        if k not in files:
            paths.append(k)
        place(k, bytes(data))
    if not changed:
        log("quickpack: nothing changed")
        return {"changed": 0}

    manifest = ("\0".join(paths) + ("\0" if ar.trail else "")).encode()
    if manifest != ar.read(files[None][2], files[None][1]):
        place(None, manifest)

    # the PSARC header (TOC + block sizes) must end before the first file's data: files in the way move to the end
    vmaj, vmin = struct.unpack_from(">HH", ar.read(0, 8), 4)
    while True:
        n = len(paths) + 1
        toc_len = 32 + n * 30 + 2 * len(bsizes)
        live = [kk for kk, v in files.items() if v[1] > 0]
        first = min((files[kk][2] for kk in live), default=end)
        if toc_len <= first:
            break
        k = min(live, key=lambda kk: files[kk][2])
        log(f"quickpack: PSARC header grows to {toc_len} bytes: {k or 'manifest'} moves to the end")
        data = over[k][1] if k in over else (manifest if k is None else ar.file(k))
        place(k, data, force_move=True)

    def ent(md5, k):
        bi, nn, off = files[k]
        return md5 + bi.to_bytes(4, "big") + nn.to_bytes(5, "big") + off.to_bytes(5, "big")

    ents = sorted(paths, key=lambda p: hashlib.md5(p.encode()).digest())
    toc = ent(b"\0" * 16, None) + b"".join(ent(hashlib.md5(p.encode()).digest(), p) for p in ents)
    head = struct.pack(">4sHH4sIIIII", b"PSAR", vmaj, vmin, b"zlib", toc_len, 30, n, PSARC_BLOCK, ar.flags)
    hdr = head + toc + struct.pack(f">{len(bsizes)}H", *bsizes)
    assert len(hdr) == toc_len

    # ---- chunks: existing rows touched by an overlay / zero range, and new rows for the appended space
    touched = set()

    def touch(a, b):
        if a >= min(b, total):
            return
        i = chunk_of(a)
        while i < n_old and dec[i] < min(b, total):
            touched.add(i)
            i += 1

    overlays = [(0, hdr)] + list(over.values())
    for off, data in overlays:
        touch(off, off + len(data))
    for a, b in zeros:
        touch(a, b)
    new_rows = []                                    # (dec, usz)
    if end > total:
        cuts = sorted(set([total] + [off for _, off, _ in appended if off >= total] + [end]))
        for a, b in zip(cuts, cuts[1:]):
            while a < b:
                new_rows.append((a, min(b, a + 0x40000)))
                a = new_rows[-1][1]

    def compose(a, b, base):
        buf = bytearray(base) if base is not None else bytearray(b - a)
        for za, zb in zeros:
            x, y = max(a, za), min(b, zb)
            if x < y:
                buf[x - a:y - a] = bytes(y - x)
        for off, data in overlays:
            x, y = max(a, off), min(b, off + len(data))
            if x < y:
                buf[x - a:y - a] = data[x - off:y - off]
        return bytes(buf)

    cache = t2r_pack._chunk_cache_dir() if os.environ.get("T2R_PACK_CACHE") else None

    def work_old(i):
        a, b = int(dec[i]), int(dec[i] + usz[i])
        old = ar.chunk(i)
        new = compose(a, b, old)
        if new == old:
            return i, None
        return i, t2r_pack._lz4_chunk(new, cache)

    def work_new(ab):
        return t2r_pack._lz4_chunk(compose(ab[0], ab[1], None), cache)

    with concurrent.futures.ThreadPoolExecutor(max_workers=t2r_pack._workers()) as ex:
        dirty = [(i, c) for i, c in ex.map(work_old, sorted(touched)) if c is not None]
        new_comp = list(ex.map(work_new, new_rows))
    t1 = time.perf_counter()

    # ---- compressed space: free gaps of the main and the side region, minus the (grown) DSAR index
    n_new = n_old + len(new_rows)
    index_end = DSAR_HDR + DSAR_ROW * n_new
    dirty_i = set(i for i, _ in dirty)
    used = [(int(comp[i]), int(comp[i] + csz[i])) for i in range(n_old) if i not in dirty_i]
    main = Space(0, pl.size1, used + [(0, index_end)])
    side = Space(pl.size1, pl.size1 + pl.size2, used) if pl.size2 else None
    moved = [i for i in range(n_old) if i not in dirty_i and comp[i] < index_end]          # rows the index grows over
    for i in moved:
        main.release(int(comp[i]), int(comp[i] + csz[i]))
    main.reserve(0, index_end)
    log(f"quickpack: {len(dirty)} chunks rewritten, {len(new_rows)} new, {len(moved)} moved for the index; "
        f"free main {main.total() / 1e6:.2f} MB" + (f", side {side.total() / 1e6:.2f} MB" if side else ""))

    jobs = []                                         # (row, compressed bytes, prefer side, old comp, old csz)
    for i, c in dirty:
        jobs.append((i, c, side is not None and comp[i] >= pl.size1, int(comp[i]), int(csz[i])))
    for i in moved:
        jobs.append((i, pl.dec(int(comp[i]), int(csz[i])), False, -1, 0))
    row_key = {}
    for k, off, nn in appended:
        row_key[off] = k
    cur = None
    for j, (a, b) in enumerate(new_rows):
        cur = row_key.get(a, cur)
        jobs.append((n_old + j, new_comp[j], side is not None and cur is not None and is_side_file(cur), -1, 0))

    writes = []                                       # (payload pos, plaintext bytes)
    new_at = {}
    grow2 = 0
    for i, c, want_side, oc, ol in jobs:
        sp = side if want_side else main
        pos = None
        if oc >= 0 and sp.take_at(oc, len(c)):
            pos = oc
        if pos is None:
            pos = sp.take(len(c))
        if pos is None and want_side:
            pos = pl.size1 + pl.size2 + grow2
            grow2 += (len(c) + 15) & ~15
        if pos is None:
            raise SystemExit(f"quickpack: no room in the main payload for a {len(c)} byte chunk "
                             f"(free {main.total()} bytes): run `quickpack.py relayout --slack 64` or a full build")
        writes.append((pos, c))
        if i < n_old:
            comp[i], csz[i] = pos, len(c)
        else:
            new_at[i - n_old] = (pos, len(c))
    if grow2:
        log(f"quickpack: part1.dat grows by {grow2} bytes")
        pl.grow_side(grow2)

    out_rows = np.zeros(n_new, dtype=rows.dtype)
    out_rows["dec"][:n_old], out_rows["usz"][:n_old] = dec, usz
    out_rows["comp"][:n_old], out_rows["csz"][:n_old] = comp, csz
    out_rows["tag"][:] = 0x5555555555555503
    for j, (a, b) in enumerate(new_rows):
        p, c = new_at[j]
        out_rows[n_old + j] = (a, p, b - a, c, 0x5555555555555503)
    index = struct.pack("<4sIIIQ", b"DSAR", 0x00010003, n_new, index_end, end) + b"PADDING*" + out_rows.tobytes()
    writes.append((0, index))
    for pos, data in writes:
        pl.write(pos, data)
    t2 = time.perf_counter()
    log(f"quickpack: {len(changed)} files ({', '.join(str(k or 'manifest') for k in changed[:6])}{' ...' if len(changed) > 6 else ''}), "
        f"{sum(len(c) for _, c in writes) / 1e6:.2f} MB written; compress {t1 - t0:.1f} s, write {t2 - t1:.1f} s")
    return {"changed": len(changed), "files": changed, "rows": n_new, "written": sum(len(c) for _, c in writes)}


def finish(pl, stamps=(), keep_id=False, log=print):
    """new FNV / sampled FNV / build id into the header + trailers; restamp the winmm DLLs; t2r-data.ok removed (the game rechecks once)"""
    t0 = time.perf_counter()
    pl.flush()
    fnv, sfnv, bid = payload_hashes(pl)
    if keep_id:
        bid = pl.build_id
    struct.pack_into("<Q", pl.dm, 0x10, fnv)
    pl.dm[0x18:0x28] = bid
    pl.dm[len(pl.dm) - 16:] = bid
    if pl.pm is not None:
        pl.pm[pl.size2:pl.size2 + 16] = bid
    pl.fnv, pl.build_id = fnv, bid
    pl.flush()
    ok = os.path.join(os.path.dirname(pl.data_path), "t2r-data.ok")
    if os.path.exists(ok):
        os.remove(ok)
    cfg = {"size1": pl.size1, "fnv": fnv, "delta": pl.delta, "sfnv": sfnv, "size2": pl.size2, "build_id": bid}
    for s in stamps:
        src, _, dst = s.partition("=")
        stamp_winmm(src, cfg, dst or None)
        log(f"quickpack: stamped {dst or src}")
    log(f"quickpack: payload fnv {fnv:#018x}, sampled {sfnv:#018x}, build id {bid.hex()}, Part I {pl.size2} ({time.perf_counter() - t0:.1f} s)")
    return cfg


def relayout(pl, ar, slack, log=print):
    """make `slack` bytes (64 KiB multiple) of free room at the end of the main payload: the side region moves up, part1.dat is
    re-encrypted for its new position (same size), the side rows of the DSAR table move with it"""
    assert slack % 0x10000 == 0 and slack > 0
    t0 = time.perf_counter()
    old1 = pl.size1
    rows = ar.rows.copy()
    side = rows["comp"] >= old1
    tp, tail = pl._tail() if pl.size2 else (0, b"")
    pl.grow_main(slack)
    if pl.size2:
        step = 1 << 26
        for o in range(0, pl.size2, step):
            nb = min(step, pl.size2 - o)
            raw = np.frombuffer(pl.pm[o:o + nb], dtype=np.uint8)
            k = np.frombuffer(keystream_bytes(old1 + o, nb), dtype=np.uint8) ^ np.frombuffer(keystream_bytes(pl.size1 + o, nb), dtype=np.uint8)
            pl.pm[o:o + nb] = (raw ^ k).tobytes()
        rows["comp"][side] += slack
        if tail:                                     # (the re-key above scrambled the plain tail: plain again, at its new position)
            pl.write(tp + slack, tail)
    n = len(rows)
    pl.write(DSAR_HDR, rows.tobytes())
    ar.rows = rows
    log(f"quickpack: relayout +{slack >> 20} MiB main slack, {int(side.sum())} side rows moved, part1.dat re-encrypted ({time.perf_counter() - t0:.1f} s)")


def load_puts(a):
    ch = {}
    for p in a.put or []:
        k, _, src = p.partition("=")
        ch[k] = open(src, "rb").read()
    if a.put_list:
        for line in open(a.put_list, encoding="utf-8"):
            line = line.rstrip("\r\n")
            if line:
                k, src = line.split("\t")
                ch[k] = open(src, "rb").read()
    return ch


def cmd_update(a):
    t0 = time.perf_counter()
    ch = load_puts(a)
    pl = Payload(a.data, a.part1, writable=True)
    ar = Archive(pl)
    t1 = time.perf_counter()
    if a.slack:
        relayout(pl, ar, a.slack << 20)
    st = update(pl, ar, ch) if ch else {"changed": 0}
    if st["changed"] or a.slack or a.restamp:
        finish(pl, a.stamp or (), keep_id=a.keep_id)
    pl.close()
    print(f"quickpack: done in {time.perf_counter() - t0:.1f} s (index read {t1 - t0:.1f} s)")


def cmd_compare(a):
    x, y = json.load(open(a.a))["members"], json.load(open(a.b))["members"]
    only_a = sorted(set(x) - set(y))
    only_b = sorted(set(y) - set(x))
    diff = sorted(p for p in set(x) & set(y) if x[p] != y[p])
    same = len(set(x) & set(y)) - len(diff)
    print(f"{same} members equal, {len(diff)} differ, {len(only_a)} only in A, {len(only_b)} only in B")
    for p in diff:
        print("  differ :", p, x[p][0], "->", y[p][0])
    for p in only_a:
        print("  only A :", p)
    for p in only_b:
        print("  only B :", p)
    return 1 if (diff or only_a or only_b) and a.strict else 0


def cmd_members(a):
    t0 = time.perf_counter()
    pl = Payload(a.data, a.part1)
    ar = Archive(pl)
    m = ar.members(a.workers)
    info = {"data": a.data, "part1": a.part1, "size1": pl.size1, "size2": pl.size2, "fnv": "%016x" % pl.fnv, "build_id": pl.build_id.hex(),
            "chunks": len(ar.rows), "files": len(m), "members": m}
    pl.close()
    out = a.out or (a.data + ".members.json")
    with open(out, "w") as f:
        json.dump(info, f, indent=0, sort_keys=True)
    print(f"{len(m)} members, {len(ar.rows)} chunks -> {out} ({time.perf_counter() - t0:.1f} s)")


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("members")
    s.add_argument("data")
    s.add_argument("--part1")
    s.add_argument("--out")
    s.add_argument("--workers", type=int, default=8)
    s = sub.add_parser("update")
    s.add_argument("data")
    s.add_argument("--part1")
    s.add_argument("--put", action="append", help="psarc path=source file")
    s.add_argument("--put-list", help="file of 'psarc path<TAB>source file' lines")
    s.add_argument("--stamp", action="append", help="winmm.dll to re-stamp (in place), or src=out")
    s.add_argument("--slack", type=int, default=0, help="first make this many MiB of main slack (relayout)")
    s.add_argument("--keep-id", action="store_true", help="keep the build id (part1.dat trailer untouched)")
    s.add_argument("--restamp", action="store_true")
    s = sub.add_parser("compare")
    s.add_argument("a")
    s.add_argument("b")
    s.add_argument("--strict", action="store_true")
    a = ap.parse_args()
    sys.exit({"members": cmd_members, "update": cmd_update, "compare": cmd_compare}[a.cmd](a) or 0)


if __name__ == "__main__":
    main()
