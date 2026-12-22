#!/bin/bash
# Gate for a structure move (structure pass 3, docs/source_layout.md "Migration plan").
# Fail-stop: every step must pass, else exit 1 with the reason.
#   Scripts/tu_gate.sh BASE_DIR [file.cpp ...]
# BASE_DIR holds the reference state: n_match (the expected MATCH count) and wip.json (the
# WIP distances, build/vc6/wip_status.json of the last good state). On success wip.json is
# refreshed (a WIP that improved becomes the new bar). The files given are compiled natively
# on their own as well (new and shrunk TUs); build_matched.sh compiles every owner TU.
set -euo pipefail
R=$(cd "$(dirname "$0")/.." && pwd)
B=$1; shift
PY=$R/venv/bin/python
cd "$R"
fail() { echo "GATE FAIL: $*"; exit 1; }

# 1. generated maps follow the markers (function_map.json drives build_matched.sh)
$PY Scripts/class_map.py > "$B/gate_classmap.log" 2>&1 || fail "class_map.py"
$PY Scripts/tu_paths.py > "$B/gate_paths.log" 2>&1 || fail "tu_paths.py"

# 2. match.py, all TUs: [N/N] with N unchanged
set +e
$PY Scripts/match.py > "$B/gate_match.log" 2>&1
set -e
line=$(grep -E '^\[[0-9]+/[0-9]+\] MATCH_FUNCs OK' "$B/gate_match.log" | tail -1 || true)
[ -n "$line" ] || fail "match.py printed no summary (compile error?): $(grep -iE 'error' "$B/gate_match.log" | head -3)"
ok=$(echo "$line" | sed -E 's/^\[([0-9]+)\/([0-9]+)\].*/\1/')
tot=$(echo "$line" | sed -E 's/^\[([0-9]+)\/([0-9]+)\].*/\2/')
want=$(cat "$B/n_match")
[ "$ok" = "$tot" ] || fail "match.py $line; broken: $(grep -E 'MATCH_FUNC .*(FAIL!|no symbol|ambiguous)' "$B/gate_match.log" | head -5)"
[ "$tot" = "$want" ] || fail "match.py MATCH count $tot != expected $want"
grep -iE '\berror C[0-9]+' "$B/gate_match.log" && fail "VC6 compile errors"

# 3. no WIP worse
$PY - "$B/wip.json" build/vc6/wip_status.json <<'PY' || fail "a WIP got worse"
import json, sys
old = json.load(open(sys.argv[1])); new = json.load(open(sys.argv[2]))
bad = []
for a, o in old.items():
    n = new.get(a)
    if n is None:
        bad.append("%s missing" % a); continue
    for k in ("blk", "diff"):
        if k in o and n.get(k, 10**9) > o[k]:
            bad.append("%s %s %s -> %s" % (a, k, o[k], n.get(k)))
for b in bad: print("  WIP", b)
sys.exit(1 if bad else 0)
PY

# 4. check_calls: 0 MATCH mismatches
$PY Scripts/check_calls.py > "$B/gate_cc.log" 2>&1 || fail "check_calls: $(tail -3 "$B/gate_cc.log")"
grep -q ' 0 MATCH mismatches' "$B/gate_cc.log" || fail "check_calls: $(tail -1 "$B/gate_cc.log")"
ncc=$(tail -1 "$B/gate_cc.log" | awk '{print $1}')
[ ! -f "$B/n_cc" ] || [ "$ncc" -ge "$(cat "$B/n_cc")" ] || fail "check_calls checked $ncc functions, fewer than $(cat "$B/n_cc")"

# 5. native compile of the given files
for f in "$@"; do
  [ -f "$f" ] || continue
  clang++ -x c++ -std=c++98 -w -O2 -DMATCHED_NATIVE -fms-extensions -Wno-cast-pointer-to-smaller-type \
    -fno-stack-protector -ISource -ISource/lifted -ISource/host -ISource/ui -ISource/game -ISource/gfx \
    -ISource/sim -ISource/app -ISource/crt -ISource/engine-late -c "$f" -o /dev/null \
    > "$B/gate_clang.log" 2>&1 || fail "native compile $f: $(head -3 "$B/gate_clang.log")"
done

# 6. build_matched.sh: every owner TU compiles, the probes link and run
sh Scripts/build_matched.sh > "$B/gate_bm.log" 2>&1 || fail "build_matched.sh exit: $(tail -3 "$B/gate_bm.log")"
grep -q 'matched TUs compiled: [0-9]* ok, 0 failed' "$B/gate_bm.log" || fail "build_matched: $(grep -E 'FAIL|compiled' "$B/gate_bm.log" | head -5)"
for p in 'self-contained link: OK' 'guest image: OK' 'globals link: OK' 'globals exec probe: OK' \
         'probe_all: OK' 'guest-VA access layer: OK' 'PE alias TU compiled'; do
  grep -q "$p" "$B/gate_bm.log" || fail "build_matched: no '$p': $(grep -iE 'FAIL' "$B/gate_bm.log" | head -3)"
done
grep -q 'probe: [1-9]' "$B/gate_bm.log" && fail "build_matched: a probe failed"

# 7. structure report
$PY Scripts/structure_report.py > "$B/gate_sr.log" 2>&1 || fail "structure_report.py"

cp build/vc6/wip_status.json "$B/wip.json"
echo "$ncc" > "$B/n_cc"
echo "GATE OK: $line; $(tail -1 "$B/gate_cc.log"); $(grep 'matched TUs compiled' "$B/gate_bm.log"); $(grep 'function stubs' "$B/gate_bm.log")"
