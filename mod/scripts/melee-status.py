#!/usr/bin/env python3
"""Melee port status: a measured table instead of trusting FEATURES.

For every gameplay/melee/**/*.cpp it reports
  - the owner file and its size,
  - whether it compiles (opt-in --compile: a cross compile per TU),
  - how many documented gates ("not ported", "gated", "blocked", "stub", ...) it carries,
and next to it the ext reference module (tools/ext/melee_<name>.c) and its size,
plus the FEATURES status of the matching row when one exists.

Usage:
  python3 mod/scripts/melee-status.py                 # inventory only (fast)
  python3 mod/scripts/melee-status.py --compile       # + one syntax-only compile per TU
  python3 mod/scripts/melee-status.py --compile --only dodge,hit-react,exchange

Environment (for --compile):
  MELEE_CXX     the compiler (default x86_64-w64-mingw32-g++)
  MELEE_INC     -I entries, space separated (default: the directories this
                tree's headers live in below mod/src). Third-party headers
                (safetyhook, ...) must be on it too - the fetched deps dir or a
                stub dir - or every TU reports one missing include.
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
MOD = os.path.dirname(HERE)
SRC = os.path.join(MOD, 'src')
MELEE = os.path.join(SRC, 'gameplay', 'melee')
FEATURES = os.path.join(MOD, 'FEATURES.md')
EXT = os.path.join(os.path.dirname(MOD), 'tools', 'ext')

DEFAULT_INC = ['', 'loader', 'net', 'net/base', 'net/protocol', 'net/online', 'net/match',
               'net/anim', 'net/game', 'net/ui', 'net/audio', 'net/social']

# A documented gate is a COMMENT saying so; ordinary code ("pending = 1", a
# "gated" input flag) is not a gate.
GATES = re.compile(r'not ported|unported|blocked on|still gated|\bstub\b|no owner|'
                   r'not exposed|not in this checkout', re.I)


NEGATED = re.compile(r'\b(no|not|nothing|never|without)\b[\w\s-]{0,24}$', re.I)


def gate_lines(path):
    out = []
    for line in open(path, encoding='utf-8', errors='replace'):
        s = line.strip()
        if not (s.startswith('//') or s.startswith('*') or s.startswith('/*')):
            continue
        m = GATES.search(s)
        if not m:
            continue
        # "nothing is a void stub" / "no silent void-stub" are not gates
        if NEGATED.search(s[:m.start()]):
            continue
        out.append(s)
    return out


def features_status():
    """module name -> status cell of the FEATURES feature table."""
    out = {}
    if not os.path.exists(FEATURES):
        return out
    for line in open(FEATURES, encoding='utf-8'):
        m = re.match(r'^\| `([^`]+)` \|', line)
        if not m:
            continue
        cells = line.rstrip('\n').rsplit('|', 2)
        if len(cells) >= 3:
            out[m.group(1)] = cells[1].strip()
    return out


def ext_module(owner):
    """mod owner file -> the ext module it ports (best effort)."""
    base = os.path.basename(owner)[:-4]          # melee-duel-parry-press -> melee-duel-parry
    base = re.sub(r'-(press|rows|seams|hooks|internal|pair|body|smooth|clg|cam2|src|inventory|widget|natives|sites|torso|visor|dump|target|throw|file)$', '', base)
    cand = base.replace('-', '_') + '.c'
    return cand


def compile_one(path, cxx, incs):
    cmd = [cxx, '-std=c++23', '-fsyntax-only'] + ['-I' + i for i in incs] + [path]
    r = subprocess.run(cmd, capture_output=True, text=True)
    return r.stderr.count('error:')


def main():
    do_compile = '--compile' in sys.argv
    only = None
    if '--only' in sys.argv:
        only = sys.argv[sys.argv.index('--only') + 1].split(',')
    cxx = os.environ.get('MELEE_CXX', 'x86_64-w64-mingw32-g++')
    incs = [os.path.join(SRC, d) if d else SRC
            for d in os.environ.get('MELEE_INC', ' '.join(DEFAULT_INC)).split()]
    feats = features_status()

    owners = []
    for root, _dirs, files in os.walk(MELEE):
        for f in sorted(files):
            if f.endswith('.cpp'):
                owners.append(os.path.join(root, f))
    owners.sort()

    print('%-44s %6s %5s %5s  %-28s %6s  %s'
          % ('owner', 'lines', 'errs', 'gates', 'ext module', 'lines', 'FEATURES status'))
    for p in owners:
        rel = os.path.relpath(p, SRC)
        if only and not any(o in rel for o in only):
            continue
        n = sum(1 for _ in open(p, encoding='utf-8', errors='replace'))
        gates = len(gate_lines(p))
        em = ext_module(rel)
        ep = os.path.join(EXT, em)
        el = sum(1 for _ in open(ep, encoding='utf-8', errors='replace')) if os.path.exists(ep) else 0
        errs = str(compile_one(p, cxx, incs)) if do_compile else '-'
        st = feats.get(em, '-')
        st = st[:60]
        print('%-44s %6d %5s %5d  %-28s %6d  %s' % (rel, n, errs, gates, em if el else '-', el, st))


if __name__ == '__main__':
    main()
