#!/bin/sh
# Run the native game (build_matched.sh links it) for at most LIMIT seconds; log on stdout.
# It runs in build/native_run, a copy of the install (a clone on APFS, so it costs no space):
# the game writes saves, logs and settings, and the install itself must not change.
set -e
R=$(cd "$(dirname "$0")/.." && pwd)
D=$R/build/native_run
GAME=$(cd "${GAME:-$R/game}" && pwd)
EXE=${AOE_BIN:-$R/reference/AOE2.EXE}
case "$EXE" in /*) ;; *) EXE=$PWD/$EXE ;; esac
if [ ! -d "$D" ]; then
  mkdir -p "$D"
  cp -Rc "$GAME/." "$D/" 2>/dev/null || cp -R "$GAME/." "$D/"
fi
cd "$D"
exec perl -e 'alarm shift; exec @ARGV' "${LIMIT:-60}" "$R/build/matched/aoe_native" "$EXE" "$@" 2>&1
