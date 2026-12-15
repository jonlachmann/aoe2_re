#!/bin/bash
# whatif.sh copy 0xADDR 'NAME=PRIO' [...]: compile build/study/<copy>.cpp with a raforce tree
# (make the copy with Scripts/c2/whatif/mkcopy.py; see docs/c2_tools.md "What-if register allocator")
cd "$(dirname "$0")/../../.."
c=$1; a=$2; shift 2
tag=$(echo "$*" | tr -c 'A-Za-z0-9=' '_')
t=build/study/force/w_$tag
[ -d $t ] || ./venv/bin/python Scripts/c2/whatif/raforce.py $t "$@" >/dev/null
printf '%s [%s] ' "$a" "$*"
VC6_ROOT=$t ./venv/bin/python Scripts/match.py build/study/$c.cpp --func $a </dev/null 2>&1 \
    | grep -E "differs|: OK|FAIL" | sed -E 's/\?[^ ]*//; s/(WIP|MATCH)_FUNC //'
