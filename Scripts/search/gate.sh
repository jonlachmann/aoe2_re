#!/bin/bash
# gate.sh MIRROR FILE.cpp... : all pre-commit checks on the checkout's current state, run in a mirror (made or
# re-synced by mkmirror.sh; keep it separate from a mirror you search in). Prints GATE_OK, logs in MIRROR/build/gate/.
# Independent parts run side by side: VC6 (each FILE, full match.py, check_calls, check_args) | native clang | build_matched.
# About a minute. For structure moves use Scripts/tu_gate.sh, which also checks that no WIP got worse.
set -euo pipefail
[ $# -ge 2 ] || { echo "usage: gate.sh MIRROR Source/x.cpp..."; exit 2; }
fail() { echo "GATE FAIL: $*"; exit 1; }
"$(dirname "$0")/mkmirror.sh" "$1"; cd "$1"; shift
e=$(find Source -name '*.[ch]pp' -empty); [ -z "$e" ] || fail "empty source (someone writing it?): $e"
L=build/gate; mkdir -p $L; PY=./venv/bin/python
for f in "$@"; do [ -f "$f" ] || fail "no such file: $f"; done
count() { # the [n/N] line of a match.py log: print it, succeed only if n = N
  local l; l=$(grep -E '^\[[0-9]+/[0-9]+\]' "$1" | tail -1) || return 1
  echo "$l"; [[ $l =~ ^\[([0-9]+)/([0-9]+)\] ]] && [ "${BASH_REMATCH[1]}" = "${BASH_REMATCH[2]}" ]
}
vc6() {
  for f in "$@"; do n=$(basename "$f" .cpp)
    $PY Scripts/match.py "$f" > $L/tu_$n.log 2>&1 || fail "match.py $f: $(grep 'FAIL!' $L/tu_$n.log | head -3)"
    count $L/tu_$n.log || fail "count $f"
  done
  $PY Scripts/match.py > $L/full.log 2>&1 || fail "full match.py: $(grep 'FAIL!' $L/full.log | head -3)"
  count $L/full.log || fail "full count: $(grep 'FAIL!' $L/full.log | head -3)"
  $PY Scripts/check_calls.py > $L/cc.log 2>&1 || fail "check_calls: $(tail -2 $L/cc.log)"
  grep -q " 0 MATCH mismatches" $L/cc.log || fail "check_calls: $(tail -2 $L/cc.log)"
  tail -1 $L/cc.log
  $PY Scripts/check_args.py > $L/ca.log 2>&1 || fail "check_args: $(tail -3 $L/ca.log)"
  tail -1 $L/ca.log
}
native() {
  for f in "$@"; do
    clang++ -x c++ -std=c++98 -w -O2 -DMATCHED_NATIVE -fms-extensions -Wno-cast-pointer-to-smaller-type -Wno-address-of-temporary \
      -fno-stack-protector -ISource -ISource/lifted -ISource/host -ISource/ui -ISource/game -ISource/gfx \
      -ISource/sim -ISource/app -ISource/crt -ISource/engine-late -c "$f" -o /dev/null \
      > $L/native.log 2>&1 || fail "native $f: $(head -3 $L/native.log)"
  done
}
bm() {
  sh Scripts/build_matched.sh > $L/bm.log 2>&1 || fail "build_matched: $(tail -3 $L/bm.log)"
  grep 'matched TUs compiled: [0-9]* ok, 0 failed' $L/bm.log || fail "build_matched: $(grep -E 'FAIL|compiled' $L/bm.log | head -3)"
}
vc6 "$@" & a=$!; native "$@" & b=$!; bm & c=$!
rc=0; for p in $a $b $c; do wait $p || rc=1; done
[ $rc = 0 ] || { echo "GATE FAIL"; exit 1; }
echo GATE_OK
