#!/bin/bash
# Differential run of clan_lore:  clan_lore_compare.sh FIRST_SEED LAST_SEED DAYS [PYDIR]
# Every seed is played for both factions (W and S). needs the daemon binary (T2R_BIN, default ./t2r-daemon) and ./clan_lore_harness.py next to this script;
# PYDIR = the .py files (default ~/rsverify/daemon/py). T2R_CLAN_LORE=0 in the environment runs the same script with the lore OFF (old A-Life behaviour).
# Both sides run with the python dir as working directory and write a fresh sqlite file; the stdout of both is compared with cmp.
set -u
a=$1; b=$2; n=${3:-90}
pydir=${4:-$HOME/rsverify/daemon/py}
here=$(cd "$(dirname "$0")" && pwd)
bin=${T2R_BIN:-$here/t2r-daemon}
py=${PYTHON:-python3}
tmp=${TMPDIR:-/tmp}/lore_cmp
mkdir -p "$tmp"
bad=0
for s in $(seq "$a" "$b"); do
  for f in W S; do
    k=$s$f
    export T2R_PY_DIR=$pydir
    $py "$here/clan_lore_harness.py" gen "$s" "$n" "$f" > "$tmp/in.$k"
    (cd "$pydir" && T2R_CL_DB=$tmp/py.$k.db $py "$here/clan_lore_harness.py" run < "$tmp/in.$k" > "$tmp/py.$k" 2> "$tmp/py.err.$k")
    (cd "$pydir" && T2R_CL_DB=$tmp/rs.$k.db "$bin" selftest clan_lore < "$tmp/in.$k" > "$tmp/rs.$k" 2> "$tmp/rs.err.$k")
    if cmp -s "$tmp/py.$k" "$tmp/rs.$k"; then
      echo "seed $s $f OK $(wc -l < "$tmp/py.$k") lines, $(grep -o 'lo/' "$tmp/py.$k" | wc -l) lore ids"
      rm -f "$tmp/in.$k" "$tmp/py.$k" "$tmp/rs.$k" "$tmp/py.err.$k" "$tmp/rs.err.$k" "$tmp/py.$k.db" "$tmp/rs.$k.db"
    else
      echo "seed $s $f DIFF"
      cmp "$tmp/py.$k" "$tmp/rs.$k" | head -2
      bad=$((bad+1))
    fi
  done
done
echo "clan_lore: $bad runs differ"
[ "$bad" = 0 ]
