#!/bin/sh
# Build our ddraw.dll for the original exe with VC6: build.sh DIR, a COPY of the game folder (with empires2.exe).
# It holds Scripts/orig/ddraw.cpp and the host files world_test.cpp and bot.cpp, which call into the running exe.
set -e
R=$(cd "$(dirname "$0")/../.." && pwd); V=$R/refs/vc6sp3; OUT=$(cd "$1" && pwd)
MS=$(ls -d "$V/Common" "$(cd "$V" && pwd -P)/Common" 2>/dev/null | head -1)
export WINEDEBUG=-all WINEPATH="Z:$MS/MSDev98/Bin;Z:$V/VC98/Bin" INCLUDE="Z:$V/VC98/Include" LIB="Z:$V/VC98/Lib"
T=$(mktemp -d); cd "$T"
CL="$V/VC98/Bin/CL.EXE"; quiet() { tr -d '\r' | grep -vE 'Creating library|^[a-z_]+\.cpp$|^$' || true; }
wine "$CL" /nologo /c /O2 /MT /W1 /Foddraw.obj "Z:$R/Scripts/orig/ddraw.cpp" < /dev/null | quiet
for f in world_test bot; do
  wine "$CL" /nologo /c /O2 /GX /MT /W1 "/FIZ:$R/Scripts/orig/orig.h" "/IZ:$R/Source" /Fo$f.obj "Z:$R/Source/host/$f.cpp" < /dev/null | quiet
done
python3 "$R/Scripts/orig/absolute.py" exe.obj world_test.obj bot.obj
printf 'EXPORTS\n DirectDrawCreate\n' > ddraw.def
wine "$V/VC98/Bin/LINK.EXE" /nologo /dll /out:ddraw.dll /def:ddraw.def /base:0x20000000 ddraw.obj world_test.obj bot.obj exe.obj user32.lib gdi32.lib winmm.lib < /dev/null | quiet
[ -f ddraw.dll ] || { echo "ddraw.dll was not built"; exit 1; }
cp ddraw.dll "$OUT/"; cd /; rm -rf "$T"; echo "$OUT/ddraw.dll"
