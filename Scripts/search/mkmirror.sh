#!/bin/bash
# mkmirror.sh DIR : make or re-sync a private copy of the repo to search or gate in (own build/, big dirs symlinked).
# Use build/mirror/<name>: git-ignored. Uncommitted edits of the checkout are copied too.
# Remove with: find DIR -type l -delete && rm -rf DIR   (symlinks first!)
set -euo pipefail
[ $# = 1 ] || { echo "usage: mkmirror.sh DIR"; exit 2; }
R=$(cd "$(dirname "$0")/../.." && pwd -P); mkdir -p "$1"; W=$(cd "$1" && pwd -P)
[ "$W" != "$R" ] || { echo "DIR is the checkout itself"; exit 2; }
mkdir -p "$W"/{build,reference,Source,Scripts,docs,data}
cp "$R/CLAUDE.md" "$R/reccmp-project.yml" "$W/"
for d in game refs venv Source/lifted reference/AOE2.EXE build/c2; do
  [ -e "$W/$d" ] || [ ! -e "$R/$d" ] || ln -s "$R/$d" "$W/$d"
done
rsync -a --delete --exclude /lifted "$R/Source/" "$W/Source/"
rsync -a --delete --exclude __pycache__ "$R/Scripts/" "$W/Scripts/"
rsync -a "$R/docs/" "$W/docs/"; rsync -a "$R/data/" "$W/data/"
