#!/bin/sh
# Copy a local game install into the git-ignored game/ directory, so the
# repo is self-contained for running. Re-run to pick up changes.
#   Scripts/sync_game_data.sh /path/to/game-install
# Skips Wine/wrapper leftovers (DDraw wrappers, shaders, backups, installers);
# win32hle provides those APIs itself. SaveGame/ is kept in place after the
# first copy: later syncs never overwrite or delete your saves.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
SRC=${1:?usage: Scripts/sync_game_data.sh /path/to/game-install}
[ -f "$SRC/language.dll" ] && [ -d "$SRC/Data" ] || {
  echo "$SRC does not look like a game install (no language.dll / Data/)" >&2
  exit 1
}
mkdir -p "$ROOT/game"
rsync -a --delete \
  --exclude 'DDraw.dll*' --exclude 'ddraw.ini*' --exclude '_dgVoodoo_backup/' \
  --exclude 'Shaders/' --exclude '*.orig' --exclude '*.bak' \
  --exclude 'UNINSTAL.EXE' --exclude 'SETUPENU.DLL' --exclude 'DPLAY61A.EXE' \
  --exclude 'SaveGame/' --exclude 'WINDOWS/' \
  "$SRC/" "$ROOT/game/"
[ -d "$ROOT/game/SaveGame" ] || cp -R "$SRC/SaveGame" "$ROOT/game/SaveGame" 2>/dev/null || mkdir -p "$ROOT/game/SaveGame"
echo "game data in $ROOT/game ($(du -sh "$ROOT/game" | cut -f1))"
