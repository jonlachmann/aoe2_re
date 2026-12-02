#!/bin/sh
# Play: run the game in the foreground until you quit it. No timeout;
# output goes to build/play.log.
#   Scripts/play_mac.sh [args to the game]
# Uses the optimized build (build/release, RELEASE=1 Scripts/build_boot.sh)
# when present, else the trace build. Game data comes from game/
# (Scripts/sync_game_data.sh), or $AOE2_GAME_DIR; AOE_BIN defaults to the
# empires2.exe inside it.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
GAME_DIR=${AOE2_GAME_DIR:-$ROOT/game}
[ -f "$GAME_DIR/language.dll" ] || {
  echo "no game data in $GAME_DIR; run Scripts/sync_game_data.sh /path/to/game-install" >&2
  exit 1
}
BIN=$ROOT/build/release/aoe_boot
[ -x "$BIN" ] || BIN=$ROOT/build/boot/aoe_boot
[ -x "$BIN" ] || { RELEASE=1 "$ROOT/Scripts/build_boot.sh"; BIN=$ROOT/build/release/aoe_boot; }
if [ -z "${AOE_BIN:-}" ]; then
  for f in empires2.exe EMPIRES2.EXE; do
    [ -f "$GAME_DIR/$f" ] && AOE_BIN="$GAME_DIR/$f" && break
  done
fi
[ -f "${AOE_BIN:-}" ] || { echo "no empires2.exe in $GAME_DIR; set AOE_BIN" >&2; exit 1; }
export AOE_BIN
cd "$GAME_DIR"  # win32hle resolves the game's DLLs against the cwd
echo "running $BIN; log: $ROOT/build/play.log"
exec "$BIN" "$@" > "$ROOT/build/play.log" 2>&1
