#!/bin/sh
# Prototype matched-only build: compile the byte-verified C++ TUs with the host
# compiler into native objects under build/matched. This is deliberately separate
# from Scripts/build_boot.sh (which links lifted C + win32hle) and does not touch it.
#
# The matched bodies are written against the guest ABI as plain C++ (thiscall
# members, guest-VA fields), so a native link additionally needs (1) a guest
# memory mapping/access layer for their direct VA dereferences and (2) guest-ABI
# entry wrappers. This script only proves the compile stage.
set -e
R=$(cd "$(dirname "$0")/.." && pwd)
B=$R/build/matched
export AOE_BIN="${AOE_BIN:-$R/reference/AOE2.EXE}"
CC=${CC:-clang++}
mkdir -p "$B"

# merges have dropped this native branch before; without it Single Player asks for the disc
grep -A3 'FUNC(0x41F0C0)' "$R/Source/app/basegame.cpp" | grep -q MATCHED_NATIVE ||
  { echo "CheckCD_41F0C0 (app/basegame.cpp) lost its native branch: take main's version"; exit 1; }

# Every TU that owns at least one matched body (from data/function_map.json).
LIST=$B/tus.txt
"$R"/venv/bin/python - "$R" > "$LIST" <<'PY'
import json, sys
root = sys.argv[1]
fm = json.load(open(root + "/data/function_map.json"))
files = sorted({r["file"] for r in fm if r.get("state") in ("matched", "wip") and r.get("file")})
for f in files:
    print(f)
PY

# drop objects of TUs that moved or were deleted (later stages glob *.o)
sed 's|/|_|g;s|\.cpp$|.o|' "$LIST" > "$B/tus_obj.txt"
for o in "$B"/Source_*.o; do
  [ -e "$o" ] && ! grep -qxF "$(basename "$o")" "$B/tus_obj.txt" && rm -f "$o" "$o.d" "${o%.o}.err" "${o%.o}.ll"
done

# VC6's rules for the code it compiled: no type-based aliasing, ints wrap, no fused multiply-add
# (which would also change simulation results between CPUs), float expressions in double as the
# x87 at 53 bits did (Scripts/fp_compare.py checks that). Same in Scripts/stub_map.py.
SEM="-fno-strict-aliasing -fwrapv -ffp-contract=off -ffp-eval-method=double"
KEY="$SEM $(cat "$R/Scripts/native_varargs.pl" "$R/Scripts/native_x87.py" | cksum)"   # changed flags or fixups: compile everything
[ "$(cat "$B/flags" 2>/dev/null)" = "$KEY" ] || rm -f "$B"/Source_*.o
echo "$KEY" > "$B/flags"

# compile_one FILE: prints ok or FAIL FILE
cat > "$B/ir.sh" <<'SH'
# ir FILE OUT: the signatures of everything FILE defines and calls, for native_bind.py
ir() {
  "$CC" -x c++ -std=c++98 -w -O0 -DMATCHED_NATIVE -fms-extensions -Wno-cast-pointer-to-smaller-type -Wno-address-of-temporary \
    -I"$R/Source" -I"$R/Source/lifted" -I"$R/Source/host" \
    -I"$R/Source/ui" -I"$R/Source/game" -I"$R/Source/gfx" \
    -I"$R/Source/sim" -I"$R/Source/app" -I"$R/Source/crt" \
    -I"$R/Source/engine-late" \
    ${SDL3:+-I"$SDL3/include" -I"$SDL3/include/freetype2"} \
    -S -emit-llvm -Xclang -disable-llvm-passes "$1" -o "$2" && python3 "$R/Scripts/native_x87.py" "$2"
}
# host_obj FILE OUT.o: a host file with bodies of game functions, through the same steps as the matched ones
host_obj() {
  "$CC" -x c++ -std=c++98 -w -O2 $SEM -DMATCHED_NATIVE \
    -fms-extensions -Wno-cast-pointer-to-smaller-type -Wno-address-of-temporary -fno-stack-protector \
    -I"$R/Source" -I"$R/Source/lifted" -I"$R/Source/host" -I"$R/Source/ui" -I"$R/Source/game" -I"$R/Source/gfx" \
    -I"$R/Source/sim" -I"$R/Source/app" -I"$R/Source/crt" -I"$R/Source/engine-late" \
    -S -emit-llvm -Xclang -disable-llvm-passes "$1" -o "$2.host" &&
  python3 "$R/Scripts/native_x87.py" "$2.host" && "$CC" -w -O2 -ffp-contract=off -x ir -c "$2.host" -o "$2"
}
SH
cat > "$B/compile_one.sh" <<'SH'
. "$B/ir.sh"
f=$1
out=$B/$(echo "$f" | sed 's|/|_|g;s|\.cpp$|.o|')
# a TU the original built unoptimised says so in a `// VC6_FLAGS:` line (Scripts/match.py)
OPT=-O2
head -40 "$R/$f" | grep -q '^// VC6_FLAGS:.*/Od' && OPT=-O0
# up to date: the object is newer than the TU and every header it read (clang -MMD list)
if [ -f "$out" ] && [ -f "$out.d" ] && [ -f "${out%.o}.ll" ] && [ "$out.d" -nt "$R/$f" ] && \
   [ -z "$(sed -e 's/^[^:]*://' -e 's/\\$//' "$out.d" | tr ' ' '\n' | grep . | \
           while read -r d; do [ -e "$d" ] && [ ! "$d" -nt "$out" ] || echo x; done | head -1)" ]; then
  echo ok; exit 0
fi
# a failed compile must not leave the old object to be linked
rm -f "$out"
# through LLVM IR: the signatures for native_bind.py, and calls fixed up by native_varargs.pl
ll=${out%.o}.ll
if "$CC" -x c++ -MMD -MF "$out.d" -MT "$out" -std=c++98 -w $OPT $SEM -DMATCHED_NATIVE \
    -fms-extensions -Wno-cast-pointer-to-smaller-type -Wno-address-of-temporary -fno-stack-protector \
    -I"$R/Source" -I"$R/Source/lifted" -I"$R/Source/host" \
    -I"$R/Source/ui" -I"$R/Source/game" -I"$R/Source/gfx" \
    -I"$R/Source/sim" -I"$R/Source/app" -I"$R/Source/crt" \
    -I"$R/Source/engine-late" \
    -S -emit-llvm -Xclang -disable-llvm-passes "$R/$f" -o "$ll" 2>"${out%.o}.err" &&
   perl -pi "$R/Scripts/native_varargs.pl" "$ll" 2>>"${out%.o}.err" &&
   python3 "$R/Scripts/native_x87.py" "$ll" 2>>"${out%.o}.err" &&
   "$CC" -w $OPT -ffp-contract=off -c "$ll" -o "$out" 2>>"${out%.o}.err"; then
  echo ok
else
  echo "FAIL $f"
fi
SH
export R B CC SEM
xargs -P "${JOBS:-4}" -n 1 sh "$B/compile_one.sh" < "$LIST" > "$B/compile.txt"
grep '^FAIL' "$B/compile.txt" || true
ok=$(grep -c '^ok' "$B/compile.txt" || true); bad=$(grep -c '^FAIL' "$B/compile.txt" || true)
echo "matched TUs compiled: $ok ok, $bad failed (objects in $B)"

# PE-named forwarding aliases for matched bodies (generated TU outside the
# function-map owner list). It defines the binary's mangled class/method names
# by calling the equivalent byte-exact matched code, so callers bind to real
# code instead of host stubs.
. "$B/ir.sh"
if host_obj "$R/Source/host/matched_pe_aliases.cpp" "$B/matched_pe_aliases.o" 2>"$B/matched_pe_aliases.err"; then
  echo "PE alias TU compiled"
else
  echo "PE alias TU: FAILED (see $B/matched_pe_aliases.err)"
  head -5 "$B/matched_pe_aliases.err"
fi
# The statically linked CRT functions the game calls by address name, on the host's libc,
# and its file functions on POSIX (zlib stands in for the x86 inflater).
# matched_folded: accessors the original linker folded, one body per class.
host_obj "$R/Source/host/matched_folded.cpp" "$B/matched_folded.o" || echo "native matched_folded: FAILED"
for n in matched_crt matched_files matched_win32; do
  if "$CC" -std=c++98 -w -O2 $SEM -I"$R/Source" \
      -c "$R/Source/host/$n.cpp" -o "$B/$n.o" 2>"$B/$n.err"; then
    echo "native $n compiled"
  else
    echo "native $n: FAILED (see $B/$n.err)"
    head -5 "$B/$n.err"
  fi
done
# The platform layer on SDL3 (Source/platform/): window, input. Without SDL3 its calls stay stubs.
# SDL3=PREFIX picks an install.
PLATFORM=""; SDL_LIBS=""
rm -f "$B"/platform_*.o "$B"/platform_*.ll
for d in "${SDL3:-}" /opt/homebrew /usr/local /usr; do
  [ -n "$d" ] && [ -f "$d/include/SDL3/SDL.h" ] && { SDL3=$d; PLATFORM="window video text edit audio net"; [ "$(uname)" = Darwin ] && PLATFORM="$PLATFORM install"; break; }
done
if [ -n "$PLATFORM" ]; then
  SDL_LIBS="-L$SDL3/lib -lSDL3 -lfreetype -Wl,-rpath,$SDL3/lib"
  FT_INC="-I$SDL3/include/freetype2"
  for n in $PLATFORM; do
    if "$CC" -std=c++98 -w -O2 $SEM -I"$R/Source" -I"$SDL3/include" $FT_INC \
        -c "$R/Source/platform/$n.cpp" -o "$B/platform_$n.o" 2>"$B/platform_$n.err"; then
      echo "platform $n compiled"
    else
      echo "platform $n: FAILED (see $B/platform_$n.err)"
      head -5 "$B/platform_$n.err"
    fi
  done
else
  echo "platform: SDL3 not found, window and input stay stubs"
fi
if "$CC" -std=c++98 -w -O2 -I"$R/Source" -I"$R/Source/host" \
    -c "$R/Source/host/matched_guest_image.cpp" -o "$B/matched_guest_image.o" \
    2>"$B/matched_guest_image.err"; then
  echo "guest image TU compiled"
else
  echo "guest image TU: FAILED (see $B/matched_guest_image.err)"
  head -5 "$B/matched_guest_image.err"
fi

if [ -n "$PLATFORM" ]; then
  # shellcheck disable=SC2086
  if "$CC" -std=c++98 -w -O1 -I"$R/Source" -I"$SDL3/include" "$R/Scripts/platform_test.cpp" "$B"/platform_*.o $SDL_LIBS \
      -o "$B/platform_test" && SDL_VIDEODRIVER=dummy "$B/platform_test"; then
    echo "platform test: OK"
  else
    echo "platform test: FAILED"
  fi
fi

# the C drawing routines against the original code (needs unicorn and the executable)
if [ -f "${AOE_BIN:-$R/reference/AOE2.EXE}" ] && "$R/venv/bin/python" -c "import unicorn" 2>/dev/null; then
  if "$R/venv/bin/python" "$R/Scripts/blit_test.py" "${AOE_BIN:-$R/reference/AOE2.EXE}" 4000; then
    echo "blit test: OK"
  else
    echo "blit test: FAILED"
  fi
fi

# The world test (AOE_TEST_WORLD) uses the matched classes.
# bot.cpp plays its human player (AOE_BOT=1).
for t in world_test bot; do
  "$CC" -x c++ -std=c++98 -w -O1 -g $SEM -DMATCHED_NATIVE -fms-extensions -Wno-cast-pointer-to-smaller-type \
      -I"$R/Source" -c "$R/Source/host/$t.cpp" -o "$B/$t.o" || echo "$t: FAILED"
done

# Standard matched objects only (exclude generated glue/extra probes).
OBJ=""
for o in "$B"/*.o; do
  case "$(basename "$o")" in
    matched_globals.o|matched_stubs.o|matched_bind.o|va_*|probe_*) ;;
    *) OBJ="$OBJ $o" ;;
  esac
done

# Stage 1: objects with no undefined symbols are pure self-contained C++.
SELF=""
for o in $OBJ; do
  [ "$(nm -u "$o" 2>/dev/null | wc -l | tr -d ' ')" = 0 ] && SELF="$SELF $o"
done
echo "self-contained objects: $(echo "$SELF" | wc -w | tr -d ' ')"
# A probe whose class now sits in a TU that calls out (structure pass 3 merged it) links
# that object too, with weak stand-ins for what it needs (Scripts/matched_probe_link.py).
probe_extra() {  # probe_extra PROBE.cpp TAG [--globals] SETOBJS...: echo extra objects + stub obj
  src=$1; tag=$2; shift 2; gf=""
  [ "${1:-}" = "--globals" ] && { gf=--globals; shift; }
  "$CC" -std=c++98 -w -O2 -DMATCHED_NATIVE -I"$R/Source" -c "$src" -o "$B/probe_$tag.po"
  # shellcheck disable=SC2086
  ex=$("$R"/venv/bin/python "$R/Scripts/matched_probe_link.py" "$B/probe_$tag.po" "$B/probe_stub_$tag.cpp" $gf -- "$@" -- $OBJ)
  "$CC" -std=c++98 -w -O2 -c "$B/probe_stub_$tag.cpp" -o "$B/probe_stub_$tag.po"
  echo "$ex $B/probe_stub_$tag.po"
}
# shellcheck disable=SC2086
EXTRA1=$(probe_extra "$R/Scripts/matched_probe.cpp" self "$B/matched_guest_image.o" $SELF)
# shellcheck disable=SC2086
if "$CC" -std=c++98 -w -O2 -DMATCHED_NATIVE -Wl,-no_pie \
    -I"$R/Source" "$B/matched_guest_image.o" $SELF $EXTRA1 "$R/Scripts/matched_probe.cpp" -o "$B/probe" 2>"$B/link.err"; then
  "$B/probe"
  echo "self-contained link: OK (link.err $(wc -c < "$B/link.err" | tr -d ' ') bytes)"
else
  echo "self-contained link: FAILED (see $B/link.err)"
  head -5 "$B/link.err"
fi

# Stage 2: define every guest global (`g_*`) the objects reference as opaque
# storage, so objects whose only undefined symbols are globals can link.
"$R"/venv/bin/python - "$R" "$B" > "$B/globals.txt" <<'PY'
import subprocess, glob, sys, re, os
root, B = sys.argv[1], sys.argv[2]
names = set()
defined = set()
for o in glob.glob(B + "/*.o"):
    base = o.rsplit("/", 1)[-1]
    if base.startswith(("va_", "probe_", "matched_globals", "matched_guest", "matched_bind", "matched_pe_aliases")):
        continue
    for l in subprocess.run(["nm", "-u", o], capture_output=True, text=True).stdout.splitlines():
        s = l.strip()
        if s.startswith("_g_") and not s.startswith(("_g_matched_image", "_g_matched_base")):
            names.add(s[1:])
    # a g_* some matched TU defines itself (native counters) is not guest storage
    for l in subprocess.run(["nm", "-g", "--defined-only", o], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) >= 3 and p[2].startswith("_g_"):
            defined.add(p[2][1:])
names -= defined

pe = None
bin_path = os.environ.get("AOE_BIN")
if bin_path and os.path.exists(bin_path):
    import pefile
    pe = pefile.PE(bin_path)

lines = ["// Generated guest-global storage from the matched objects.",
         "// Initializers come from the reference binary's data image (AOE_BIN).", ""]
seeded = 0
for n in sorted(names):
    init = ""
    m = re.search(r"g_(?:\w+?_)?([0-9a-fA-F]{6,8})$", n)
    if pe and m:
        va = int(m.group(1), 16)
        if va >= 0x400000:
            try:
                d = pe.get_data(va - 0x400000, 0x40)
                init = " = {%s}" % ",".join("0x%02x" % b for b in d)
                seeded += 1
            except Exception:
                pass
    lines.append("char %s[0x1000]%s;" % (n, init))
open(root + "/Scripts/matched_globals.cpp", "w").write("\n".join(lines) + "\n")
# Generated sync from the mapped guest image: guarantees each g_* array holds
# the same bytes as the image at its guest VA.
sync = ["#include <string.h>", "", "extern \"C\" char* g_matched_image;",
        "extern \"C\" long g_matched_image_size;", ""]
for n in sorted(names):
    sync.append("extern char %s[0x1000];" % n)
sync += ["", "extern \"C\" void SyncGuestGlobals()", "{",
         "    char* im = g_matched_image;",
         "    if (im == 0) return;"]
synced = 0
for n in sorted(names):
    m = re.search(r"g_(?:\w+?_)?([0-9a-fA-F]{6,8})$", n)
    if not m: continue
    va = int(m.group(1), 16)
    off = va - 0x400000
    if 0 <= off and off + 0x1000 <= 0x400000:
        sync.append("    memcpy(%s, im + 0x%X, 0x1000);" % (n, off))
        synced += 1
sync.append("}")
open(root + "/Scripts/matched_guest_sync.cpp", "w").write("\n".join(sync) + "\n")
sys.stderr.write("seeded %d globals from %s; synced %d globals\n" % (seeded, bin_path, synced))
print(len(names))
PY
GN=$(cat "$B/globals.txt")
"$CC" -std=c++98 -w -O2 -I"$R/Source" -c "$R/Scripts/matched_globals.cpp" \
  -o "$B/matched_globals.o"
"$CC" -std=c++98 -w -O2 -I"$R/Source" -I"$R/Source/host" \
  -c "$R/Scripts/matched_guest_sync.cpp" -o "$B/matched_guest_sync.o"
# Guest-image probe: load the PE-backed image, sync globals, verify contents.
if "$CC" -std=c++98 -w -O2 -Wl,-no_pie -DMATCHED_NATIVE \
    -I"$R/Source" -I"$R/Source/host" \
    "$B/matched_guest_image.o" "$B/matched_guest_sync.o" "$B/matched_globals.o" \
    "$R/Scripts/matched_probe_image.cpp" -o "$B/probe_image" \
    2>"$B/link_image.err"; then
  AOE_BIN="${AOE_BIN:-}" "$B/probe_image"
  echo "guest image: OK"
else
  echo "guest image: FAILED (see $B/link_image.err)"
  head -6 "$B/link_image.err"
fi
GLINK=""
for o in $OBJ; do
  u="$(nm -u "$o" 2>/dev/null)"
  if [ -z "$u" ] || { [ -n "$u" ] && [ -z "$(printf '%s\n' "$u" | grep -v '^_g_')" ]; }; then
    GLINK="$GLINK $o"
  fi
done
echo "guest globals defined: $GN; globals-linkable objects: $(echo "$GLINK" | wc -w | tr -d ' ')"
# shellcheck disable=SC2086
EXTRA2=$(probe_extra "$R/Scripts/matched_probe.cpp" glob --globals $GLINK)
# shellcheck disable=SC2086
if "$CC" -std=c++98 -w -O2 -DMATCHED_NATIVE -Wl,-no_pie -I"$R/Source" \
    "$B/matched_globals.o" "$B/matched_guest_image.o" $GLINK $EXTRA2 "$R/Scripts/matched_probe.cpp" -o "$B/probe_globals" \
    2>"$B/link_globals.err"; then
  "$B/probe_globals"
  echo "globals link: OK"
else
  echo "globals link: FAILED (see $B/link_globals.err)"
  head -5 "$B/link_globals.err"
fi

# Stage 4: execute matched bodies that read PE-initialized guest globals.
GEXEC=""
for o in $OBJ; do
  u="$(nm -u "$o" 2>/dev/null)"
  if [ -n "$u" ] && [ -z "$(printf '%s\n' "$u" | grep -v '^_g_')" ]; then
    GEXEC="$GEXEC $o"
  fi
done
# shellcheck disable=SC2086
EXTRA4=$(probe_extra "$R/Scripts/matched_probe_globals.cpp" gexec --globals $GEXEC)
# shellcheck disable=SC2086
if "$CC" -std=c++98 -w -O2 -DMATCHED_NATIVE -Wl,-no_pie -I"$R/Source" \
    "$B/matched_globals.o" "$B/matched_guest_image.o" $GEXEC $EXTRA4 "$R/Scripts/matched_probe_globals.cpp" \
    -o "$B/probe_globals_exec" 2>"$B/link_globals_exec.err"; then
  "$B/probe_globals_exec"
  echo "globals exec probe: OK ($(echo "$GEXEC" | wc -w | tr -d ' ') objects)"
else
  echo "globals exec probe: FAILED"
  head -8 "$B/link_globals_exec.err"
fi

# Stage 5: link every matched object into one executable. Names no object defines are bound to
# the body at the same address, or become stubs that report themselves (native_bind.py).
. "$B/ir.sh"
for n in matched_pe_aliases matched_folded matched_crt matched_files matched_win32 world_test; do
  ir "$R/Source/host/$n.cpp" "$B/$n.ll" &
done
for n in $PLATFORM; do
  ir "$R/Source/platform/$n.cpp" "$B/platform_$n.ll" &
done
wait
rm -f "$B/matched_stubs.o"   # what native_bind.py replaced
"$R"/venv/bin/python "$R/Scripts/native_bind.py"
"$CC" -w -O1 -c "$B/matched_bind.ll" -o "$B/matched_bind.o"
ALLOBJ=$B/matched_bind.o   # with every global in host layout: the raw-byte ones are for the probes above
for o in $OBJ; do
  case "$o" in */matched_guest_sync.o) ;; *) ALLOBJ="$ALLOBJ $o" ;; esac
done
# shellcheck disable=SC2086
if "$CC" -std=c++98 -w -O2 -DMATCHED_NATIVE -Wl,-no_pie -I"$R/Source" \
    $ALLOBJ \
    "$R/Scripts/matched_probe_globals.cpp" -lz $SDL_LIBS -o "$B/probe_all" 2>"$B/link_all.err"; then
  "$B/probe_all"
  echo "all matched objects linked: $(echo "$ALLOBJ" | wc -w | tr -d ' '); probe_all: OK"
else
  echo "all matched objects link: FAILED (see $B/link_all.err)"
  head -8 "$B/link_all.err"
fi
# The file layer, archive reader and save compression, on the same full link.
# shellcheck disable=SC2086
if "$CC" -std=c++98 -w -O1 -DMATCHED_NATIVE -Wl,-no_pie -I"$R/Source" \
    $ALLOBJ \
    "$R/Scripts/matched_files_test.cpp" -lz $SDL_LIBS -o "$B/files_test" 2>"$B/link_files.err"; then
  if "$B/files_test" "$R/game" "${AOE_BIN:-$R/reference/AOE2.EXE}"; then
    echo "files test: OK"
  else
    echo "files test: FAILED"
  fi
  # sound: the driver, an effect and a stream, recorded and compared with the game's files
  # shellcheck disable=SC2086
  if [ -n "$PLATFORM" ] && "$CC" -std=c++98 -w -O1 -DMATCHED_NATIVE -fms-extensions -Wl,-no_pie -I"$R/Source" \
      $ALLOBJ "$R/Scripts/matched_sound_test.cpp" -lz $SDL_LIBS -o "$B/sound_test"; then
    if AOE_WAV="$B/sound_test.wav" "$B/sound_test" "$R/game"; then
      echo "sound test: OK"
    else
      echo "sound test: FAILED"
    fi
  fi
  # the game itself, no emulation: Scripts/run_native.sh runs it
  # shellcheck disable=SC2086
  "$CC" -std=c++98 -w -O1 -g -DMATCHED_NATIVE -Wl,-no_pie -I"$R/Source" \
    $ALLOBJ "$R/Source/host/native_main.cpp" -lz $SDL_LIBS -o "$B/aoe_native" && echo "native game linked"
else
  echo "files test link: FAILED (see $B/link_files.err)"
  head -8 "$B/link_files.err"
fi

# Stage 3: portable guest-VA access layer (ADDR) under -DMATCHED_NATIVE.
if "$CC" -std=c++98 -w -O2 -DMATCHED_NATIVE -fms-extensions -Wno-cast-pointer-to-smaller-type -Wno-address-of-temporary \
    -I"$R/Source" -c "$R/Source/ui/tribe_dialog_object_list.cpp" -o "$B/va_C_vt6234C8.o" \
    2>"$B/va_compile.err" &&
   "$CC" -std=c++98 -w -O2 -Wl,-no_pie,-dead_strip -DMATCHED_NATIVE -I"$R/Source" \
    "$B/va_C_vt6234C8.o" "$B/matched_guest_image.o" "$R/Scripts/matched_probe_va.cpp" -o "$B/probe_va" \
    2>"$B/va_link.err"; then
  "$B/probe_va"
  echo "guest-VA access layer: OK"
else
  echo "guest-VA access layer: FAILED"
  head -5 "$B/va_compile.err" "$B/va_link.err"
fi
