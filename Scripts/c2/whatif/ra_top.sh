#!/bin/bash
# ra_top.sh "copy 0xADDR" ... : top ralog rows of each function (copy = build/study/<copy>.cpp)
cd "$(dirname "$0")/../../.."
for p in "$@"; do set -- $p; echo "== $2 ($1)"
  C2_OUT=build/study/c2out/$1 Scripts/c2/ralog.sh build/study/$1.cpp $2 </dev/null 2>&1 | grep -E "^ +[0-9]+ +prio" | head -${N:-9} | cut -c1-150
done
