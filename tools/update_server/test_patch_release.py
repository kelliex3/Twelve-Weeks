"""patch_release.py: patches for a release folder, the server install script and the missing-patch check."""
import contextlib
import hashlib
import io
import json
import os
import random
import tempfile
import unittest

import patch_release as pr


def sha(b):
    return hashlib.sha256(b).hexdigest()


class PatchRelease(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        rnd = random.Random(1)
        self.old = rnd.randbytes(pr.MIN_SIZE + 100_000)
        self.new = self.old[:1_000_000] + b"changed" + self.old[1_000_000:]
        self.noise = rnd.randbytes(pr.MIN_SIZE)

    def write(self, rel, data):
        p = os.path.join(self.tmp.name, rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "wb") as f:
            f.write(data)
        return p

    def manifest(self, name, data, patches=()):
        e = {"path": "t2r-ext.dll", "sha256": sha(data), "size": len(data)}
        if patches:
            e["patches"] = [{"from": p} for p in patches]
        return self.write(name, json.dumps({"files": [e]}).encode())

    def quiet(self, f, *a):
        with contextlib.redirect_stdout(io.StringIO()):
            return f(*a)

    def test_make_keeps_only_worthwhile_patches(self):
        self.write("old/t2r-ext.dll", self.old)
        self.write("new/t2r-ext.dll", self.new)
        self.write("old/other.bin", self.old)
        self.write("new/other.bin", self.noise)          # nothing in common: no patch
        out = os.path.join(self.tmp.name, "out")
        rows = self.quiet(pr.make, os.path.join(self.tmp.name, "new"), [os.path.join(self.tmp.name, "old")], out)
        self.assertEqual({r[0]: r[4] for r in rows}, {"t2r-ext.dll": True, "other.bin": False})
        with open(os.path.join(out, "install.sh")) as f:
            script = f.read()
        self.assertEqual(script.count("make_patch.py\" install"), 1)
        self.assertNotIn("--part1", script)
        self.assertTrue(os.path.isfile(os.path.join(out, "make_patch.py")))

    def test_check(self):
        old = self.manifest("old.json", self.old)
        bare = self.manifest("bare.json", self.new)
        good = self.manifest("good.json", self.new, [sha(self.old)])
        self.assertEqual(self.quiet(pr.check, bare, [old]), 1)
        self.assertEqual(self.quiet(pr.check, good, [old]), 0)
        self.assertEqual(self.quiet(pr.check, old, [old]), 0)


if __name__ == "__main__":
    unittest.main()
