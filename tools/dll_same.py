"""dll_same.py - are two builds of the ext the same code and data, apart from what a rebuild always changes?

MinGW ld 2.47 picks a DLL's image base from the exact -o string (C:/x/t2r-ext-204-dev.dll.tmp and x/t2r-ext-204-dev.dll.tmp give
different bases), so two compiles of the same source to different paths differ in every absolute pointer (the .reloc DIR64 sites).
Normalised here: each DIR64 site minus its own image base, the PE timestamp / checksum / image base fields, the export directory timestamp, and the
__DATE__ " " __TIME__ strings ("Dec  9 2026 08:11:20"). What differs after that is a real difference.

  python tools/dll_same.py A.dll B.dll        exit 0 = same, 1 = differ (prints where)
"""
import re
import struct
import sys

import numpy as np


def pe(d):
    o = struct.unpack_from("<I", d, 0x3C)[0]
    nsec = struct.unpack_from("<H", d, o + 6)[0]
    optsz = struct.unpack_from("<H", d, o + 20)[0]
    opt = o + 24
    base = struct.unpack_from("<Q", d, opt + 24)[0]
    reloc_rva, reloc_sz = struct.unpack_from("<II", d, opt + 112 + 5 * 8)
    secs = []
    for i in range(nsec):
        name, vs, va, rs, rp = struct.unpack_from("<8sIIII", d, opt + optsz + 40 * i)
        secs.append((name.rstrip(b"\0").decode(), va, max(vs, rs), rp, rs))
    return o, opt, base, reloc_rva, reloc_sz, secs


def rva2off(secs, rva):
    for _, va, vsz, rp, rs in secs:
        if va <= rva < va + vsz and rva - va < rs:
            return rp + rva - va
    return None


def normalise(path):
    d = bytearray(open(path, "rb").read())
    o, opt, base, rrva, rsz, secs = pe(d)
    sites = []
    p = rva2off(secs, rrva)
    end = p + rsz
    while p < end:
        page, bsz = struct.unpack_from("<II", d, p)
        if bsz < 8:
            break
        for j in range((bsz - 8) // 2):
            e = struct.unpack_from("<H", d, p + 8 + 2 * j)[0]
            if e >> 12 == 10:                                    # IMAGE_REL_BASED_DIR64
                off = rva2off(secs, page + (e & 0xFFF))
                if off is not None:
                    v = struct.unpack_from("<Q", d, off)[0]
                    struct.pack_into("<Q", d, off, (v - base) & 0xFFFFFFFFFFFFFFFF)
                    sites.append(off)
        p += bsz
    struct.pack_into("<I", d, o + 8, 0)                          # TimeDateStamp
    struct.pack_into("<Q", d, opt + 24, 0)                       # ImageBase
    struct.pack_into("<I", d, opt + 64, 0)                       # CheckSum
    n = 0
    erva = struct.unpack_from("<I", d, opt + 112)[0]               # export directory: its own TimeDateStamp
    if erva:
        struct.pack_into("<I", d, rva2off(secs, erva) + 4, 0)
    for m in re.finditer(rb"[A-Z][a-z][a-z] [ 0-9]\d \d{4} [0-9:]{8,9}", d):   # (one copy is tail-merged with another string: 09:116:17)
        d[m.start():m.end()] = b"#" * (m.end() - m.start())
        n += 1
    return bytes(d), secs, len(sites), n


def main(a, b):
    da, secs, na, ta = normalise(a)
    db, _, nb, tb = normalise(b)
    print(f"{a}: {na} pointer sites, {ta} build time strings; {b}: {nb} pointer sites, {tb} build time strings")
    if len(da) != len(db):
        print(f"DIFFER: sizes {len(da)} / {len(db)}")
        return 1
    x = np.frombuffer(da, np.uint8)
    y = np.frombuffer(db, np.uint8)
    diff = np.nonzero(x != y)[0]
    if len(diff) == 0:
        print("SAME: every byte equal after the image base / timestamp / build time normalisation")
        return 0
    print(f"DIFFER: {len(diff)} bytes")
    for name, va, vsz, rp, rs in secs:
        k = int(((diff >= rp) & (diff < rp + rs)).sum())
        if k:
            print(f"  {name}: {k} bytes, first at file offset {int(diff[(diff >= rp)][0]):#x}")
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], sys.argv[2]))
