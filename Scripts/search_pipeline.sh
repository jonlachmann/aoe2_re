#!/bin/sh
# Unattended matching round, no agents: full match -> guided search over every WIP -> apply the matches with
# the gate and commit them (drops are only listed: a drop can hide a logic change, a byte match can't) ->
# regenerate and commit the progress docs.
#
#   Scripts/search_pipeline.sh                 # defaults: --rounds 3 --pairs 8 -j 6
#   ROUNDS=4 PAIRS=10 J=8 Scripts/search_pipeline.sh
#
# Log: build/study/gsearch/pipeline_<date>.log. TUs with uncommitted changes (another agent's) are searched
# but never edited (apply_hits.py skips them). Excluded from the search: $EXCLUDE_FILES.
set -u
R=$(cd "$(dirname "$0")/.." && pwd)
cd "$R" || exit 1
PY=./venv/bin/python
LOG=build/study/gsearch/pipeline_$(date +%Y%m%d_%H%M).log
mkdir -p build/study/gsearch
EXCLUDE_FILES=${EXCLUDE_FILES:-Source/app/C_vt61CE24.cpp}
ex=""
for f in $EXCLUDE_FILES; do ex="$ex --exclude-file $f"; done

{
echo "== $(date) full match"
$PY Scripts/match.py 2>&1 | tail -1

echo "== $(date) guided search"
# shellcheck disable=SC2086
$PY Scripts/guided_search.py --all $ex --rounds "${ROUNDS:-3}" --pairs "${PAIRS:-8}" -j "${J:-6}" 2>&1 | grep -E '^\[|WIPs|->' | grep -vE ' no: '

echo "== $(date) apply hits"
$PY Scripts/apply_hits.py
echo "-- drop candidates (not applied; review, then apply_hits.py --drops <addr...>):"
$PY Scripts/apply_hits.py --drops --dry | grep 'would apply' | grep -v ' match '

echo "== $(date) docs"
N=$($PY Scripts/match.py 2>&1 | tail -1)
echo "$N"
$PY Scripts/class_map.py | tail -1
$PY Scripts/decomp_dashboard.py | tail -1
$PY Scripts/module_report.py | tail -1
$PY Scripts/phase_report.py data/call_phases.tsv | tail -1
$PY Scripts/wip_report.py > /dev/null
$PY Scripts/wip_triage.py > /dev/null
$PY Scripts/guided_search.py --md
if [ -z "$(git diff --cached --name-only)" ]; then
  git add MATCHING.md data/class_map.json data/function_map.json data/function_states.json data/skeleton \
      docs/call_phases docs/class_map.md docs/module_progress.md docs/wip_distribution.md docs/wip_triage.md \
      docs/guided_search.md
  git diff --cached --quiet || git commit -q -m "Docs: regenerate after the search pipeline run${N:+ ($N)}

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>"
  git log -1 --format='%h %s'
else
  echo "index has other staged changes; docs left uncommitted"
fi
echo "== $(date) done"
} > "$LOG" 2>&1
echo "$LOG"
