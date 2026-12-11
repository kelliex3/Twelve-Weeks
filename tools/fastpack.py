"""fastpack.py - the T2R_PACK_FILE pack (t2r-data.bin + part1.dat) streamed to disk, reusing the previous build's compressed chunks.

The output is BYTE-IDENTICAL to t2r_pack.pack_file_bytes + pack_file.write_data_file + p1_side.write_virt_outputs (the same stage, the
same T2R_PACK_SLACK / LZ4 level gives the same files; tools/tests/test_fastpack.py and `fastpack.py compare` prove it), but nothing
stage-sized is ever held in memory and nothing is compressed twice:

  1. plan    the PSARC layout (header, TOC, block table, file offsets) and the DSAR spans follow from the file SIZES alone (the
             arithmetic of t2r_pack.psarc_write / dsar_write / split_payload); every span lies inside one file (a span starts at every
             file start), so a span is a slice of one staged file.
  2. chunks  a staged file whose size, mtime and three 4 KiB samples are what the index recorded keeps its recorded span hashes (not
             read: T2R_FASTPACK_REHASH=1 reads every file); any other file is mapped once and every span hashed (blake3, else blake2b).
             A span whose hash is in the index reuses the previous output's compressed bytes; the others are lz4 compressed on all
             cores (t2r_pack._lz4_chunk: same level, same literal-block rule, same on-disk cache) and checked by decompressing.
  3. layout  stream positions exactly as dsar_write (16-byte padding, the Part I cut on a 64 KiB boundary, T2R_PACK_SLACK).
  4. stream  ~64 MiB windows of whole chunks are filled on all cores: DSAR header, new chunks, reused chunks (their ENCRYPTED bytes in
             the previous output must hash to what the index recorded when they were written, else the pack starts over without reuse;
             T2R_FASTPACK_DEEP=1 also decompresses them). A reused chunk at its old stream position is already final and copied as is;
             everything else is XORed with the position keystream (C helper). Windows are written in order to <data>.tmp /
             <part1>.tmp while FNV-1a-64 and the two sha256s run on their own threads.
  5. index   span hash -> (stream position, compressed size, hash of the encrypted bytes) + per staged file (size, mtime, samples,
             span hashes) + the identity (size, mtime, header, build-id trailer) of both files: tools/local/build-cache/fastpack/, the
             next build's reuse source. A base whose files changed since (another build, quickpack, a copy over it) is not used;
             T2R_PACK_FULL=1 ignores it on purpose (same bytes, every chunk compressed or taken from the lz4 cache).

  python tools/fastpack.py pack --dll <base winmm> --stage <dir> --data <out t2r-data.bin> [--part1 <out part1.dat> --side-list <files.txt>]
  python tools/fastpack.py compare <a> <b>            byte compare (two t2r-data.bin, or two part1.dat)
"""
import argparse
import bisect
import concurrent.futures
import ctypes
import hashlib
import json
import mmap
import os
import struct
import subprocess
import sys
import threading
import time

import lz4
import lz4.block
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "features"))
import t2r_pack  # noqa: E402

INDEX_VERSION = 2
WINDOW = 64 << 20                        # bytes of the stream per write window (a multiple of 8 and of 64 KiB)
HDR = 0x10000                            # pack_file.HDR: payload offset in t2r-data.bin
DATA_MAGIC = 0x44523254
SAMPLE, SAMPLE_STEP = 4096, 0x4000000    # pack_file.sampled_fnv

try:
    import blake3 as _blake3

    def chash(buf):
        return _blake3.blake3(buf).digest(16)
    HASH_ALGO = "blake3-128"
except ImportError:                      # (same index format, other algorithm: an index of the other kind is not reused)
    def chash(buf):
        return hashlib.blake2b(buf, digest_size=16).digest()
    HASH_ALGO = "blake2b-128"


class ReuseError(Exception):
    """a chunk taken from the previous output does not decode to the staged bytes (the base changed under the index)"""


# ------------------------------------------------------------------ native helpers (keystream XOR, FNV), compiled once like t2r_pack's fnv
_C = r"""
#include <stdint.h>
#include <stddef.h>
#include <string.h>
static inline uint64_t ksq(uint64_t i) {
    uint64_t x = i * 0x9E3779B97F4A7C15ULL + 0xED9AE8F47523C0FBULL;
    x ^= 0xECBDD9B9C0033EFFULL;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return x ^ (x >> 31);
}
/* p[i] ^= stream byte pos + i: lane (pos + i) & 7 of keystream qword (pos + i) >> 3 (t2r_pack.keystream_xor for any start) */
void ks_xor(uint8_t *p, size_t n, uint64_t pos) {
    size_t i = 0;
    while (i < n && ((pos + i) & 7)) { p[i] ^= (uint8_t)(ksq((pos + i) >> 3) >> (8 * ((pos + i) & 7))); i++; }
    uint64_t q = (pos + i) >> 3;
    for (; i + 8 <= n; i += 8, q++) { uint64_t v; memcpy(&v, p + i, 8); v ^= ksq(q); memcpy(p + i, &v, 8); }
    for (; i < n; i++) p[i] ^= (uint8_t)(ksq((pos + i) >> 3) >> (8 * ((pos + i) & 7)));
}
/* FNV-1a-64 continued over whole qwords, then the bytes left (only the last piece of a stream may have any) */
uint64_t fnv_cont(uint64_t h, const uint8_t *p, size_t n) {
    size_t nq = n / 8, i;
    for (i = 0; i < nq; i++) { uint64_t v; memcpy(&v, p + 8 * i, 8); h = (h ^ v) * 0x100000001B3ULL; }
    for (i = nq * 8; i < n; i++) h = (h ^ p[i]) * 0x100000001B3ULL;
    return h;
}
/* ks_xor over k stream ranges [a[i], b[i]) of the buffer that holds stream bytes from w0 on */
void ks_xor_ranges(uint8_t *buf, uint64_t w0, const int64_t *a, const int64_t *b, size_t k) {
    size_t i;
    for (i = 0; i < k; i++)
        if (b[i] > a[i]) ks_xor(buf + (a[i] - (int64_t)w0), (size_t)(b[i] - a[i]), (uint64_t)a[i]);
}
"""
_lib = None


def _gcc():
    for c in (os.path.join(HERE, "win", "ext", "msys64", "ucrt64", "bin", "gcc.exe"),
              os.path.join(os.environ.get("T2R_MAIN_ROOT", ""), "tools", "win", "ext", "msys64", "ucrt64", "bin", "gcc.exe")):
        if c and os.path.exists(c):
            return c
    return "gcc"


def native():
    """the C helper (None: no compiler -> numpy fallbacks, same results, slower)"""
    global _lib
    if _lib is not None:
        return _lib or None
    _lib = False
    if os.environ.get("T2R_NO_NATIVE_FNV"):
        return None
    try:
        d = os.path.join(HERE, "local", "build-cache")
        os.makedirs(d, exist_ok=True)
        tag = hashlib.sha1(_C.encode()).hexdigest()[:10]
        dll = os.path.join(d, f"fastpack-{tag}.dll")
        if not os.path.exists(dll):
            gcc = _gcc()
            src = os.path.join(d, f"fastpack-{tag}.c")
            with open(src, "w") as f:
                f.write(_C)
            tmp = dll + f".{os.getpid()}.tmp"
            env = dict(os.environ, PATH=os.path.dirname(gcc) + os.pathsep + os.environ.get("PATH", ""))
            subprocess.run([gcc, "-O3", "-march=x86-64-v2", "-shared", "-o", tmp, src], check=True, env=env, capture_output=True)
            os.replace(tmp, dll)
        lib = ctypes.CDLL(dll)
        lib.ks_xor.restype = None
        lib.ks_xor.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_uint64]
        lib.ks_xor_ranges.restype = None
        lib.ks_xor_ranges.argtypes = [ctypes.c_void_p, ctypes.c_uint64, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t]
        lib.fnv_cont.restype = ctypes.c_uint64
        lib.fnv_cont.argtypes = [ctypes.c_uint64, ctypes.c_void_p, ctypes.c_size_t]
        # self-test against the numpy keystream and the python FNV (odd starts and lengths)
        rnd = np.frombuffer(hashlib.sha256(b"fastpack").digest() * 40, dtype=np.uint8).copy()
        for pos in (0, 3, 8, 13):
            a = rnd.copy()
            lib.ks_xor(a.ctypes.data, len(a), pos)
            if a.tobytes() != _ks_xor_np(rnd.copy(), pos).tobytes():
                return None
        t = bytes(range(256)) * 3 + b"xyz"
        if lib.fnv_cont(0xCBF29CE484222325, t, len(t)) != t2r_pack.fnv_payload_py(t):
            return None
        _lib = lib
        return lib
    except Exception:
        return None


def _ks_xor_np(a, pos):
    """numpy fallback of ks_xor on a uint8 array (in place, returned)"""
    n = len(a)
    head = min(n, (-pos) & 7)
    if head:
        ks = t2r_pack._keystream_chunk(np.zeros(1, dtype=np.uint64), pos >> 3).astype("<u8").tobytes()
        a[:head] ^= np.frombuffer(ks[pos & 7:(pos & 7) + head], dtype=np.uint8)
    nq = (n - head) // 8
    if nq:
        q = a[head:head + nq * 8].view("<u8")
        q[:] = t2r_pack._keystream_chunk(q, (pos + head) >> 3)
    rest = n - head - nq * 8
    if rest:
        p2 = pos + head + nq * 8
        ks = t2r_pack._keystream_chunk(np.zeros(1, dtype=np.uint64), p2 >> 3).astype("<u8").tobytes()
        a[n - rest:] ^= np.frombuffer(ks[:rest], dtype=np.uint8)
    return a


def ks_xor(a, pos):
    """XOR the uint8 array `a` (in place) with the keystream of stream positions [pos, pos + len(a))"""
    if not len(a):
        return a
    lib = native()
    if lib is not None:
        lib.ks_xor(a.ctypes.data, len(a), pos)
        return a
    return _ks_xor_np(a, pos)


def ks_xor_ranges(buf, w0, a, b):
    """ks_xor of the stream ranges [a[i], b[i]) inside buf (buf[0] = stream byte w0)"""
    if not a:
        return
    lib = native()
    if lib is not None:
        aa, bb = np.array(a, dtype=np.int64), np.array(b, dtype=np.int64)
        lib.ks_xor_ranges(buf.ctypes.data, w0, aa.ctypes.data, bb.ctypes.data, len(aa))
        return
    for x, y in zip(a, b):
        ks_xor(buf[x - w0:y - w0], x)


def fnv_cont(h, a):
    lib = native()
    if lib is not None:
        return lib.fnv_cont(h, a.ctypes.data, len(a))
    nq = len(a) // 8
    for v in a[:nq * 8].view("<u8").tolist():
        h = ((h ^ v) * 0x100000001B3) & t2r_pack.M64
    for b in a[nq * 8:].tolist():
        h = ((h ^ b) * 0x100000001B3) & t2r_pack.M64
    return h


def tail_xor():
    """does the pack XOR the stream's last len % 8 bytes (t2r_pack.TAIL_XOR)? Old builds left them plain."""
    return bool(getattr(t2r_pack, "TAIL_XOR", True))


# ------------------------------------------------------------------ 1. plan (sizes only)
def read_manifest(in_dir):
    lines = open(os.path.join(in_dir, "_t2r_manifest.txt")).read().split("\n")
    kv = dict(x.split("=") for x in lines[0].split())
    k = lines.index("--order--")
    return {"flags": int(kv["flags"]), "trail": bool(int(kv["trail"])), "paths": [l for l in lines[1:k] if l],
            "data_order": [l for l in lines[k + 1:] if l]}


def plan_psarc(meta, sizes, side_paths):
    """t2r_pack.split_payload(meta, files, side_paths) -> psarc_write(meta2, files), from the sizes: -> dict with the PSARC header bytes,
    the manifest bytes, pieces [(psarc offset, length, path or None = manifest)], total, cuts, first (PSARC offset of the first side file)"""
    paths = meta["paths"]
    sp = set(p for p in side_paths if p in sizes)
    order_in = [p for p in meta["data_order"] if p not in sp] + sorted(sp)
    in_order = set(order_in)
    data_order = [p for p in order_in if p in sizes] + [p for p in paths if p not in in_order]
    manifest = "\0".join(paths).encode() + (b"\0" if meta.get("trail") else b"")
    order = [None] + data_order
    bsizes, layout, bi = [], {}, 0
    for p in order:
        n = len(manifest) if p is None else sizes[p]
        nfull, rest = divmod(n, t2r_pack.PSARC_BLOCK)
        bl = [t2r_pack.PSARC_BLOCK] * nfull + ([rest] if rest or not nfull else [])
        layout[p] = (bi, n)
        bsizes.extend(0 if x == t2r_pack.PSARC_BLOCK else x for x in bl)
        bi += len(bl)
    n_ent = len(paths) + 1
    toc_len = 32 + n_ent * 30 + 2 * len(bsizes)
    off, offsets, pieces = toc_len, {}, []
    for p in order:
        offsets[p] = off
        pieces.append((off, layout[p][1], p))
        off += layout[p][1]
    md5 = {p: hashlib.md5(p.encode()).digest() for p in paths}

    def ent(m, p):
        b, n = layout[p]
        return m + b.to_bytes(4, "big") + n.to_bytes(5, "big") + offsets[p].to_bytes(5, "big")

    toc = ent(b"\0" * 16, None) + b"".join(ent(md5[p], p) for p in sorted(paths, key=lambda p: md5[p]))
    head = struct.pack(">4sHH4sIIIII", b"PSAR", 1, 4, b"zlib", toc_len, 30, n_ent, t2r_pack.PSARC_BLOCK, meta["flags"])
    hdr = head + toc + struct.pack(f">{len(bsizes)}H", *bsizes)
    assert len(hdr) == toc_len
    first = min(offsets[p] for p in sp) if sp else None
    toc_files = sorted((offsets[p], p, layout[p][1]) for p in paths)
    return {"hdr": hdr, "manifest": manifest, "pieces": pieces, "total": off, "cuts": [toc_len] + [offsets[p] for p in order],
            "first": first, "side": sp, "toc_files": toc_files}


def plan_spans(total, cuts):
    """dsar_write's spans: [(a, b)] of the PSARC image"""
    bounds = sorted(set([0] + [c for c in cuts if 0 < c < total]))
    spans = []
    for a, b in zip(bounds, bounds[1:] + [total]):
        while a < b:
            spans.append((a, min(b, a + t2r_pack.DSAR_CHUNK)))
            a = spans[-1][1]
    return spans


def plan_layout(spans, csz, first, slack):
    """dsar_write's stream positions (split_payload: align = (first, 64 KiB, 0), delta 0): -> (header bytes length, [pos], cut T, end).
    T = the stream position of the first side chunk (len of the main payload); end = the stream length."""
    n = len(spans)
    data_start = 0x28 + n * 0x20 - 8
    pos, out, t = data_start, [], None
    align = (first, 0x10000, 0) if first is not None else None
    for j, (a, b) in enumerate(spans):
        if align and a == align[0] and (slack or pos % align[1] != align[2]):
            pos += (align[2] - pos) % align[1] + slack
            slack = 0
        if align and a == align[0]:
            t = pos
        out.append(pos)
        pos += int(csz[j])
        if j != n - 1:
            pos += (-pos) & 0xF
    if slack and not align:
        pos += ((-pos) & 0xF) + slack
    return data_start, out, t, pos


def dsar_header(spans, positions, csz, total):
    head = struct.pack("<4sIIIQ", b"DSAR", 0x00010003, len(spans), 0x28 + len(spans) * 0x20 - 8, total) + b"PADDING*" + b"\0" * 8
    rows = np.zeros(len(spans), dtype=[("off", "<u8"), ("usz", "<u4"), ("csz", "<u4"), ("tag", "<u8"), ("uend", "<u8")])
    rows["off"] = positions
    rows["usz"] = [b - a for a, b in spans]
    rows["csz"] = csz
    rows["tag"] = t2r_pack.DSAR_TAG
    rows["uend"] = [b for _, b in spans]
    return head + rows.tobytes()[:-8]


# ------------------------------------------------------------------ the previous output (reuse source)
def index_path(data_out):
    d = os.environ.get("T2R_FASTPACK_INDEX") or os.path.join(HERE, "local", "build-cache", "fastpack")
    key = hashlib.sha1(os.path.normcase(os.path.realpath(data_out)).encode()).hexdigest()[:8]
    return os.path.join(d, os.path.splitext(os.path.basename(data_out))[0] + f"-{key}.json")


def _ident(p):
    st = os.stat(p)
    return {"path": os.path.abspath(p), "size": st.st_size, "mtime_ns": st.st_mtime_ns}


class Base:
    """the previous output's encrypted stream (t2r-data.bin [+ part1.dat]) and its index; read-only.
    chunks: span hash -> (stream position, compressed size, hash of the ENCRYPTED bytes there); files: path -> (size, mtime_ns, sample
    hash, [span hashes])"""

    def __init__(self, ix):
        self.ix = ix
        self.size1, self.size2 = ix["size1"], ix["size2"]
        self.total = self.size1 + self.size2
        self.tail_xor = ix["tail_xor"]
        self.plain_from = self.total if self.tail_xor else self.total - self.total % 8
        self.files_, self.maps = [], []
        for key in ("data", "part1"):
            if ix.get(key):
                f = open(ix[key]["path"], "rb")
                self.files_.append(f)
                self.maps.append(mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ))
        self.chunks = {bytes.fromhex(h): (pos, csz, bytes.fromhex(ch)) for h, (pos, csz, ch) in ix["chunks"].items()}
        self.files = ix.get("files", {})

    def view(self, pos, n):
        """the ENCRYPTED bytes at stream position [pos, pos + n): a uint8 view of the mapped file (no copy)"""
        if pos + n <= self.size1:
            return np.frombuffer(self.maps[0], dtype=np.uint8, count=n, offset=HDR + pos)
        if pos >= self.size1 and len(self.maps) > 1:
            return np.frombuffer(self.maps[1], dtype=np.uint8, count=n, offset=pos - self.size1)
        raise ReuseError("chunk across the Part I cut")

    def decrypt(self, a, pos):
        """a = encrypted bytes of stream position pos (uint8 array, in place) -> the compressed bytes"""
        ks_xor(a, pos)
        if pos + len(a) > self.plain_from:              # (old builds: the last len % 8 stream bytes are plain)
            x = max(pos, self.plain_from)
            ks_xor(a[x - pos:], x)
        return a

    def close(self):
        for m in self.maps:
            try:
                m.close()
            except BufferError:                          # (a view still referenced by a dying frame: collect, then close)
                import gc
                gc.collect()
                m.close()
        for f in self.files_:
            f.close()
        self.maps, self.files_ = [], []


def load_base(data_out, part1_out, log=print):
    """-> Base or None. Used only when the index matches this pack's settings and both files are still exactly what it describes."""
    if os.environ.get("T2R_PACK_FULL") == "1":
        log("fastpack: T2R_PACK_FULL=1 - previous output not reused")
        return None
    p = index_path(data_out)
    try:
        with open(p) as f:
            ix = json.load(f)
    except (OSError, ValueError):
        log("fastpack: no index of a previous output (%s) - every chunk compressed (or from the lz4 cache)" % p)
        return None
    why = None
    if ix.get("version") != INDEX_VERSION or ix.get("algo") != HASH_ALGO or ix.get("level") != t2r_pack.LZ4_LEVEL:
        why = "index of another format / hash / lz4 level"
    else:
        try:
            for key in ("data", "part1"):
                rec = ix.get(key)
                if rec is None:
                    continue
                cur = _ident(rec["path"])
                if (cur["size"], cur["mtime_ns"]) != (rec["size"], rec["mtime_ns"]):
                    why = f"{rec['path']} changed since (size / mtime)"
                    break
                with open(rec["path"], "rb") as f:
                    if key == "data" and struct.unpack_from("<IIQQ", f.read(0x38), 0)[:3] != (DATA_MAGIC, 1, ix["size1"]):
                        why = f"{rec['path']}: header is not the index's"
                        break
                    f.seek(-16, 2)
                    if f.read(16).hex() != ix["build_id"]:
                        why = f"{rec['path']}: build-id trailer is not the index's"
                        break
        except (OSError, struct.error) as e:
            why = f"previous output unreadable ({e})"
    if why:
        log(f"fastpack: previous output not reused: {why}")
        return None
    return Base(ix)


def save_index(data_path, part1_path, info):
    p = index_path(data_path)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    ix = {"version": INDEX_VERSION, "algo": HASH_ALGO, "level": t2r_pack.LZ4_LEVEL, "tail_xor": tail_xor(),
          "build_id": info["build_id"].hex(), "size1": info["size1"], "size2": info["size2"],
          "data": _ident(data_path), "part1": _ident(part1_path) if part1_path else None,
          "chunks": {h.hex(): [pos, csz, ch.hex()] for h, (pos, csz, ch) in info["_chunks"].items()},
          "files": info["_files"]}
    tmp = p + f".{os.getpid()}.tmp"
    with open(tmp, "w") as f:
        json.dump(ix, f, separators=(",", ":"))
    os.replace(tmp, p)


# ------------------------------------------------------------------ the stage
def stage_stats(in_dir, paths):
    """path -> (size, mtime_ns), from one directory walk (os.scandir: no open / stat call per file on Windows); a path the walk did not
    produce as written (case, separators) is stat()ed"""
    walk = {}

    def scan(d, rel):
        for e in os.scandir(d):
            if e.is_dir(follow_symlinks=False):
                scan(e.path, rel + e.name + "/")
            else:
                st = e.stat(follow_symlinks=False)
                walk[rel + e.name] = (st.st_size, st.st_mtime_ns)
    scan(in_dir, "")
    out = {}
    for p in paths:
        v = walk.get(p.lstrip("/"))
        if v is None:
            st = os.stat(os.path.join(in_dir, p.lstrip("/")))
            v = (st.st_size, st.st_mtime_ns)
        out[p] = v
    return out


def sample_hash(f, n):
    """blake3 / blake2b of the size and three 4 KiB pieces (start, middle, end) of an open file: with size + mtime, what an unchanged
    staged file must still show before its span hashes are taken from the index instead of reading it"""
    parts = [n.to_bytes(8, "little")]
    if n <= 3 * SAMPLE:
        f.seek(0)
        parts.append(f.read(n))
    else:
        for o in (0, (n // 2) & ~0xFFF, n - SAMPLE):
            f.seek(o)
            parts.append(f.read(SAMPLE))
    return chash(b"".join(parts)).hex()


# ------------------------------------------------------------------ the pack
def _workers():
    return t2r_pack._workers()


def pack_file(dll, in_dir, side_paths, data_out, part1_out=None, log=print, side_entries=None):
    """T2R_PACK_FILE pack of `in_dir` into <data_out>.tmp (+ <part1_out>.tmp when side_paths): the same bytes t2r_pack.pack_file_bytes +
    write_data_file / write_virt_outputs give. -> (stub image bytes, info); info as pack_file_bytes' plus data_tmp / part1_tmp / part1_sha256 /
    recipe (the Part I importer recipe p1_tail_inventory would read back, when side_entries [(path, size, sha256)] is given).
    commit(info) moves the files into place and records the index for the next build."""
    try:
        return _pack_file(dll, in_dir, side_paths, data_out, part1_out, log, side_entries, reuse=True)
    except ReuseError as e:
        log(f"fastpack: {e} - packing again without the previous output")
        return _pack_file(dll, in_dir, side_paths, data_out, part1_out, log, side_entries, reuse=False)


def _pack_file(dll, in_dir, side_paths, data_out, part1_out, log, side_entries, reuse):
    t0 = time.perf_counter()
    times = {}

    def lap(name):
        nonlocal t0
        t1 = time.perf_counter()
        times[name] = times.get(name, 0) + t1 - t0
        t0 = t1

    meta = read_manifest(in_dir)
    stats_ = stage_stats(in_dir, meta["paths"])
    sizes = {p: v[0] for p, v in stats_.items()}
    side_paths = list(side_paths or ())
    if side_paths:
        assert part1_out, "fastpack: side paths without a part1.dat output"
    plan = plan_psarc(meta, sizes, side_paths)
    spans = plan_spans(plan["total"], plan["cuts"])
    lap("plan")
    base = load_base(data_out, part1_out if side_paths else None, log) if reuse else None
    lap("index")
    try:
        return _pack_with(dll, in_dir, plan, spans, stats_, base, data_out, part1_out if side_paths else None, log,
                          side_entries, times, lap)
    finally:
        if base is not None:
            base.close()


def _pack_with(dll, in_dir, plan, spans, stats_, base, data_out, part1_out, log, side_entries, times, lap):
    nsp = len(spans)
    starts = [a for a, _ in spans]
    hashes = [None] * nsp
    src = [None] * nsp                     # ("old", pos, csz, cipher hash) | bytes (a new compressed block)
    W = _workers()
    cache_dir = t2r_pack._chunk_cache_dir()
    st = {"reused": 0, "trusted": 0, "read": 0}
    lock = threading.Lock()
    gate = threading.BoundedSemaphore(W * 6)            # raw spans waiting for the compressor (cold pack: bounded memory)
    cpool = concurrent.futures.ThreadPoolExecutor(max_workers=W)
    cfuts = []
    rehash = os.environ.get("T2R_FASTPACK_REHASH") == "1"
    new_files = {}

    def compress(j, raw):
        try:
            c = t2r_pack._lz4_chunk(raw, cache_dir)
            if lz4.block.decompress(c, uncompressed_size=len(raw)) != raw:
                raise SystemExit(f"fastpack: lz4 round trip failed for span {spans[j]}")
            src[j] = c
        finally:
            gate.release()

    def take(j, h, raw_of):
        hashes[j] = h
        hit = base.chunks.get(h) if base is not None else None
        if hit is not None:
            src[j] = ("old",) + hit
            with lock:
                st["reused"] += 1
        else:
            gate.acquire()
            cfuts.append(cpool.submit(compress, j, raw_of()))

    def spans_of(off, n):
        j = bisect.bisect_left(starts, off)
        assert j < nsp and starts[j] == off, ("a file does not start a span", off)
        k = j
        while k < nsp and spans[k][1] <= off + n:
            k += 1
        return j, k

    def one_piece(pc):
        off, n, p = pc
        j0, j1 = spans_of(off, n)
        if p is None:                                   # the PSARC manifest (generated bytes)
            buf = memoryview(plan["manifest"])
            for j in range(j0, j1):
                a, b = spans[j][0] - off, spans[j][1] - off
                take(j, chash(buf[a:b]), lambda a=a, b=b: bytes(buf[a:b]))
            return
        size, mtime = stats_[p]
        with open(os.path.join(in_dir, p.lstrip("/")), "rb") as f:
            smp = sample_hash(f, n)
            old = base.files.get(p) if base is not None and not rehash else None
            if old is not None and old[0] == size and old[1] == mtime and old[2] == smp and len(old[3]) == j1 - j0:
                hs = [bytes.fromhex(x) for x in old[3]]
                if all(h in base.chunks for h in hs):   # unchanged file (size, mtime, samples): its span hashes from the index
                    for j, h in zip(range(j0, j1), hs):
                        hashes[j] = h
                        src[j] = ("old",) + base.chunks[h]
                    with lock:
                        st["reused"] += j1 - j0
                        st["trusted"] += 1
                    new_files[p] = old
                    return
            mm = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
            mv = memoryview(mm)
            try:
                if len(mm) != n:
                    raise SystemExit(f"fastpack: {p} changed size while packing")
                for j in range(j0, j1):
                    a, b = spans[j][0] - off, spans[j][1] - off
                    take(j, chash(mv[a:b]), lambda a=a, b=b: bytes(mv[a:b]))      # (raw_of runs inside take)
            finally:
                mv.release()
                mm.close()
        with lock:
            st["read"] += 1
        new_files[p] = [size, mtime, smp, [hashes[j].hex() for j in range(j0, j1)]]

    def hdr_task():                                     # the PSARC header region [0, toc_len): generated bytes
        hb = memoryview(plan["hdr"])
        j0, j1 = spans_of(0, len(plan["hdr"]))
        for j in range(j0, j1):
            a, b = spans[j]
            take(j, chash(hb[a:b]), lambda a=a, b=b: bytes(hb[a:b]))

    pieces = [pc for pc in plan["pieces"] if pc[1] > 0]
    try:
        with concurrent.futures.ThreadPoolExecutor(max_workers=min(W, 12)) as ex:
            futs = [ex.submit(hdr_task)] + [ex.submit(one_piece, pc) for pc in sorted(pieces, key=lambda pc: -pc[1])]
            for fu in futs:
                fu.result()
        for fu in list(cfuts):
            fu.result()
    finally:
        cpool.shutdown()
    for _off, n, p in plan["pieces"]:
        if n == 0 and p is not None:
            new_files[p] = [0, stats_[p][1], None, []]
    if cache_dir and len(cfuts):
        t2r_pack._prune_cache(cache_dir)
    assert all(s is not None for s in src), "fastpack: span without a chunk"
    lap("chunks (hash, reuse / compress)")

    csz = np.array([s[2] if isinstance(s, tuple) else len(s) for s in src], dtype=np.int64)
    slack = int(os.environ.get("T2R_PACK_SLACK", "0") or "0") << 20
    data_start, pos, T, end = plan_layout(spans, csz, plan["first"], slack)
    head = dsar_header(spans, pos, csz, plan["total"])
    assert len(head) == data_start
    if T is None:
        T = end
    size1, size2 = T, end - T
    if part1_out:
        assert size2 and T % 0x10000 == 0, "fastpack: the Part I cut is not on a 64 KiB boundary"
    plain_from = end if tail_xor() else end - end % 8
    pos = np.array(pos, dtype=np.int64)
    jT = int(np.searchsorted(pos, T)) if T < end else nsp
    lap("layout")

    # ---- 4. stream: windows of whole chunks (each starts at a chunk start, 16-byte aligned), cut at T
    wins = []
    w0, j0 = 0, 0
    for j in range(1, nsp + 1):
        if j == nsp or j == jT or pos[j] >= w0 + WINDOW:
            w1 = end if j == nsp else (T if j == jT else int(pos[j]))
            wins.append((w0, w1, j0, j))
            w0, j0 = w1, j
    assert wins[-1][1] == end and all(a[1] == b[0] for a, b in zip(wins, wins[1:]))
    head_arr = np.frombuffer(head, dtype=np.uint8)
    deep = os.environ.get("T2R_FASTPACK_DEEP") == "1"
    cipher = [None] * nsp
    stat2 = {"fixed": 0, "moved": 0}

    def deep_check(j, plain):
        a, b = spans[j]
        try:
            d = lz4.block.decompress(plain.tobytes(), uncompressed_size=b - a)
        except lz4.block.LZ4BlockError:
            d = None
        if d is None or chash(d) != hashes[j]:
            raise ReuseError(f"reused chunk {j} (span {a}-{b}) does not decode to the staged bytes")

    def fill(w):
        w0, w1, j0, j1 = w
        buf = np.zeros(w1 - w0, dtype=np.uint8)
        if w0 < data_start:
            buf[:data_start - w0] = head_arr[w0:]
        xr_a, xr_b, cur = [], [], w0                     # stream ranges still to XOR (everything but chunks copied final)
        nfix = nmov = 0
        for j in range(j0, j1):
            p0, n, s = int(pos[j]), int(csz[j]), src[j]
            o = p0 - w0
            dst = buf[o:o + n]
            if isinstance(s, tuple):
                v = base.view(s[1], n)
                ok = chash(v) == s[3]
                if ok:
                    dst[:] = v
                del v                                    # (no view of the mapping may outlive this: Base.close)
                if not ok:
                    raise ReuseError(f"previous output changed: chunk at {s[1]} ({n} bytes) is not the bytes the index recorded")
                if s[1] == p0 and p0 + n <= plain_from and s[1] + n <= base.plain_from and not deep:
                    if p0 > cur:                         # same position: the encrypted bytes are already final
                        xr_a.append(cur)
                        xr_b.append(p0)
                    cur = p0 + n
                    cipher[j] = s[3]
                    nfix += 1
                    continue
                base.decrypt(dst, s[1])
                if deep:
                    deep_check(j, dst)
                nmov += 1
            else:
                dst[:] = np.frombuffer(s, dtype=np.uint8)
        if w1 > cur:
            xr_a.append(cur)
            xr_b.append(w1)
        ks_xor_ranges(buf, w0, xr_a, xr_b)
        if w1 > plain_from:                              # (plain tail: XOR undone)
            x = max(w0, plain_from)
            ks_xor(buf[x - w0:], x)
        for j in range(j0, j1):
            if cipher[j] is None:
                o = int(pos[j]) - w0
                cipher[j] = chash(buf[o:o + int(csz[j])])
        with lock:
            stat2["fixed"] += nfix
            stat2["moved"] += nmov
        return buf

    data_tmp = data_out + ".tmp"
    part1_tmp = part1_out + ".tmp" if part1_out else None
    for x in (data_tmp, part1_tmp):
        if x:
            os.makedirs(os.path.dirname(os.path.abspath(x)), exist_ok=True)
    state = {"fnv": 0xCBF29CE484222325}
    sha1, sha2 = hashlib.sha256(), hashlib.sha256()
    s_offs = list(range(0, size1 - SAMPLE + 1, SAMPLE_STEP)) + [size1 - SAMPLE]
    samples = {}
    prefix = bytearray()
    p_fnv = concurrent.futures.ThreadPoolExecutor(max_workers=1)      # (one thread each: in order; hashlib / ctypes drop the GIL)
    p_sha1 = concurrent.futures.ThreadPoolExecutor(max_workers=1)
    p_sha2 = concurrent.futures.ThreadPoolExecutor(max_workers=1)

    def do_fnv(a):
        state["fnv"] = fnv_cont(state["fnv"], a)

    def write_all(f, a):
        mv = memoryview(a).cast("B")
        while len(mv):
            k = f.write(mv)
            mv = mv[k:]

    prof = {"wait fill": 0.0, "write": 0.0, "wait hash": 0.0}
    fd = open(data_tmp, "wb", buffering=0)
    fp = open(part1_tmp, "wb", buffering=0) if part1_tmp else None
    try:
        write_all(fd, bytes(HDR))                         # (the header is written last: it holds the FNV and the build id)
        # two writers at once, t2r-data.bin and part1.dat (two files take ~1.4x the write rate of one here), sharing the fill pool
        with concurrent.futures.ThreadPoolExecutor(max_workers=W) as ex:
            def writer(ws, f, main):
                ahead = max(2, W // 2 + 1)
                futs = [ex.submit(fill, w) for w in ws[:ahead]]
                pend = []
                for k, (w0, w1, _j0, _j1) in enumerate(ws):
                    tw = time.perf_counter()
                    buf = futs[k].result()
                    prof["wait fill"] += time.perf_counter() - tw
                    futs[k] = None
                    if k + ahead < len(ws):
                        futs.append(ex.submit(fill, ws[k + ahead]))
                    tw = time.perf_counter()
                    write_all(f, buf)
                    prof["write"] += time.perf_counter() - tw
                    if main:
                        hf = [p_fnv.submit(do_fnv, buf), p_sha1.submit(sha1.update, buf)]
                        if len(prefix) < t2r_pack.STUB_PAYLOAD:
                            prefix.extend(buf[:t2r_pack.STUB_PAYLOAD - len(prefix)].tobytes())
                        for o in s_offs:
                            if w0 <= o and o + SAMPLE <= w1:
                                samples[o] = buf[o - w0:o - w0 + SAMPLE].tobytes()
                    else:
                        hf = [p_sha2.submit(sha2.update, buf)]
                    pend.append(hf)
                    tw = time.perf_counter()
                    while len(pend) > 4:
                        for x in pend.pop(0):
                            x.result()
                    prof["wait hash"] += time.perf_counter() - tw
                tw = time.perf_counter()
                for hf in pend:
                    for x in hf:
                        x.result()
                prof["wait hash"] += time.perf_counter() - tw

            side_w = [w for w in wins if w[0] >= T]
            side_t = None
            if side_w and os.environ.get("T2R_FASTPACK_WRITERS", "2") != "1":
                side_t = concurrent.futures.ThreadPoolExecutor(max_workers=1)
                side_f = side_t.submit(writer, side_w, fp, False)
            try:
                writer([w for w in wins if w[0] < T], fd, True)
            finally:
                if side_t is not None:
                    side_f.result()
                    side_t.shutdown()
            if side_w and side_t is None:
                writer(side_w, fp, False)
        lap("stream (fill, xor, write, fnv, sha256)")
        if os.environ.get("T2R_FASTPACK_PROFILE"):
            log("fastpack: stream writer threads: " + ", ".join(f"{k} {v:.1f} s" for k, v in prof.items()))
        bid = sha1.digest()[:16]
        fnv = state["fnv"]
        write_all(fd, bid)
        hdr = bytearray(HDR)
        struct.pack_into("<IIQQ", hdr, 0, DATA_MAGIC, 1, size1, fnv)
        hdr[0x18:0x28] = bid
        struct.pack_into("<QQ", hdr, 0x28, HDR, 0)
        note = b"Twelve Weeks mod data (encrypted archive). It belongs to the winmm.dll of the same update; the launcher installs both.\n"
        hdr[0x100:0x100 + len(note)] = note
        fd.seek(0)
        write_all(fd, bytes(hdr))
        if fp is not None:
            write_all(fp, bid)
            sha2.update(bid)
    finally:
        for x in (p_fnv, p_sha1, p_sha2):
            x.shutdown()
        fd.close()
        if fp is not None:
            fp.close()
    if any(o not in samples for o in s_offs):           # (a sample across a window boundary: read back)
        with open(data_tmp, "rb") as f:
            for o in s_offs:
                if o not in samples:
                    f.seek(HDR + o)
                    samples[o] = f.read(SAMPLE)
    h = 0xCBF29CE484222325
    for o in s_offs:
        for v in np.frombuffer(samples[o], dtype="<u8").tolist():
            h = ((h ^ v) * 0x100000001B3) & t2r_pack.M64
    sfnv = h
    out = t2r_pack.write_dll_stub(dll if isinstance(dll, (bytes, bytearray)) else open(dll, "rb").read(), bytes(prefix))
    enc, _h = t2r_pack.read_t2me(out)
    assert enc == bytes(prefix), "T2ME stub in the image differs from the one built"
    lap("finish (stub, header)")

    chunks = {}
    for j in range(nsp):
        chunks.setdefault(hashes[j], (int(pos[j]), int(csz[j]), cipher[j]))
    info = {"size1": size1, "size2": size2, "build_id": bid, "fnv": fnv, "cut": T, "delta": 0, "sfnv": sfnv,
            "data_tmp": data_tmp, "data_path": data_out, "part1_tmp": part1_tmp, "part1_path": part1_out,
            "part1_sha256": sha2.hexdigest() if part1_out else None, "files": len(plan["pieces"]) - 1,
            "reused": st["reused"], "compressed": nsp - st["reused"], "chunks": nsp, "fixed": stat2["fixed"], "moved": stat2["moved"],
            "trusted": st["trusted"], "read": st["read"], "_chunks": chunks, "_files": new_files, "times": times}
    if part1_out and side_entries is not None:
        info["recipe"] = recipe(plan, spans, pos, csz, info, side_entries)
    tot = sum(times.values())
    log(f"fastpack: {info['files']} files ({st['trusted']} unchanged by size / mtime / samples, {st['read']} read), {nsp} chunks "
        f"({info['reused']} reused from the previous output: {stat2['fixed']} in place, {stat2['moved']} moved; {info['compressed']} compressed), "
        f"data file payload {size1 / 1e6:.1f} MB" + (f" + side {size2 / 1e6:.1f} MB" if part1_out else "") + f", verified; {tot:.1f} s ("
        + ", ".join(f"{k} {v:.1f}" for k, v in times.items()) + ")")
    return out, info


def recipe(plan, spans, pos, csz, info, side_entries):
    """the dict p1_tail_inventory.inventory(relz4=0) writes for these files (before build_dll adds maps / recipe_version)"""
    T = info["cut"]
    tail = [j for j in range(len(spans)) if pos[j] >= T]
    assert tail and pos[tail[0]] == T, "no DSAR chunk starts at the cut T = size1"
    first = spans[tail[0]][0]
    sha = {p: h for p, _s, h in side_entries}
    files = []
    for off, p, n in plan["toc_files"]:
        if off < first:
            continue
        h = sha.get(p) or (hashlib.sha256(b"").hexdigest() if n == 0 else None)
        assert h is not None, f"fastpack recipe: no sha256 for {p}"
        files.append({"path": p, "offset": off, "size": n, "sha256": h})
    return {"build_id": info["build_id"].hex(), "side_trailer": info["build_id"].hex(), "size1": info["size1"], "size2": info["size2"],
            "cut": info["size1"], "first": first,
            "lz4": {"python": lz4.__version__, "library": lz4.library_version_string(), "level": t2r_pack.LZ4_LEVEL},
            "chunks": [{"i": j, "off": int(pos[j]), "usize": spans[j][1] - spans[j][0], "csize": int(csz[j])} for j in tail],
            "files": files, "relz4": {"checked": 0, "same": 0}, "sha256": info["part1_sha256"]}


def commit(info, log=print):
    """the .tmp files into place (a rename each: hard links to the old files elsewhere keep the old bytes), then the reuse index"""
    os.replace(info["data_tmp"], info["data_path"])
    if info.get("part1_tmp"):
        os.replace(info["part1_tmp"], info["part1_path"])
    try:
        save_index(info["data_path"], info.get("part1_path"), info)
    except OSError as e:
        log(f"fastpack: index not written ({e}); the next pack compresses again")


# ------------------------------------------------------------------ CLI
def _side_list(p):
    if not p:
        return [], None
    lines = [l.rstrip("\r\n") for l in open(p, encoding="utf-8")][1:]
    ents = [(x.split("\t")[0], int(x.split("\t")[1]), x.split("\t")[2]) for x in lines if x]
    return [e[0] for e in ents], ents


def cmd_pack(a):
    paths, ents = _side_list(a.side_list)
    t = time.perf_counter()
    out, info = pack_file(a.dll, a.stage, paths, a.data, a.part1 if paths else None, side_entries=ents)
    commit(info)
    if a.image:
        with open(a.image, "wb") as f:
            f.write(out)
    if a.recipe and info.get("recipe"):
        with open(a.recipe, "w", newline="\n") as f:
            json.dump(info["recipe"], f, indent=1)
    print(f"fastpack: build id {info['build_id'].hex()}, fnv {info['fnv']:016x}, sampled {info['sfnv']:016x}, "
          f"size1 {info['size1']}, size2 {info['size2']} ({time.perf_counter() - t:.1f} s)")


def cmd_compare(a):
    ha, hb = hashlib.sha256(), hashlib.sha256()
    na = nb = 0
    with open(a.a, "rb") as fa, open(a.b, "rb") as fb:
        while True:
            x, y = fa.read(1 << 24), fb.read(1 << 24)
            if not x and not y:
                break
            ha.update(x)
            hb.update(y)
            na += len(x)
            nb += len(y)
    same = ha.digest() == hb.digest() and na == nb
    print(f"{'IDENTICAL' if same else 'DIFFERENT'}: {a.a} ({na} bytes, sha256 {ha.hexdigest()[:16]}) vs {a.b} ({nb} bytes, sha256 {hb.hexdigest()[:16]})")
    return 0 if same else 1


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("pack")
    s.add_argument("--dll", required=True)
    s.add_argument("--stage", required=True)
    s.add_argument("--data", required=True)
    s.add_argument("--part1")
    s.add_argument("--side-list", help="p1side files.txt (first line a header, then path<TAB>size<TAB>sha256)")
    s.add_argument("--image", help="also write the stub image here")
    s.add_argument("--recipe", help="also write the Part I recipe (p1_tail_inventory form, without maps) here")
    s = sub.add_parser("compare")
    s.add_argument("a")
    s.add_argument("b")
    a = ap.parse_args()
    sys.exit({"pack": cmd_pack, "compare": cmd_compare}[a.cmd](a) or 0)


if __name__ == "__main__":
    main()
