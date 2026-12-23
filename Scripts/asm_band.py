#!/usr/bin/env python3
"""Generate naked __asm functions for the hand-written asm bands (match.py ASM_BANDS).

    ./venv/bin/python Scripts/asm_band.py > Source/engine-late/inflate_asm.cpp
    ./venv/bin/python Scripts/asm_band.py --this-cod > Source/crt/this_cod_asm.cpp

The bands are not VC6 C output (register-argument Inflate32 coroutine + the
copy-tail jump-table targets), so there is nothing to decompile: each catalog
start becomes `__declspec(naked)` with its instructions transcribed. VC6's
inline assembler encodes them as the original MASM did; match.py checks it.
Branches inside a function become labels; calls/jumps to another band start
use its function name (relocated, masked like any call). The TU is empty under
MATCHED_NATIVE: Inflate32 is HLE'd with miniz natively (docs/cross_references.md).
"""
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match  # noqa: E402

cat = match.load_catalog()
real = match.real_starts()
# --this-cod: the unmarked hand-written MASM helpers in the THIS_COD section
# (0x610000-0x61C000; frame-pointer register shuffles around the 0x774000 globals)
THIS_COD = "--this-cod" in sys.argv
OUTFILE = "this_cod_asm.cpp" if THIS_COD else "inflate_asm.cpp"
in_band = (lambda va: 0x610000 <= va < 0x61C000) if THIS_COD else match.in_asm_band
marked = {va for c in match.all_marked() for _, va in match.markers(c)
          if not c.endswith(OUTFILE)}
starts = sorted(va for va in cat if va in real and in_band(va) and va not in marked)
# catalog "starts" that are data (a jump table of in-band code addresses): all bytes raw
DATA_STARTS = {0x617461}
# alignment-padding encodings (8b c0 vs 89 c0 `mov eax,eax`) and short/near branch choices
# the inline assembler makes differently: these functions are emitted as raw bytes, one
# instruction per line with its disassembly as a comment
RAW_FUNCS = {0x619BC0, 0x619DE0, 0x61AB40, 0x61B100, 0x61B1E0, 0x61B3E0, 0x61B740}
# mnemonics VC6's inline assembler won't spell the same way: emit their bytes raw
RAW_MNEMONICS = ("popal", "pushal", "ljmp", "lcall", "insb", "insd", "insw", "outsb", "outsd",
                 "outsw", "cmpsd", "cmpsb", "cmpsw", "in", "out", "arpl", "bound", "into", "iretd",
                 "lahf", "sahf", "salc", "aam", "aad", "daa", "das", "aaa", "aas", "les", "lds")
name = lambda va: f"Asm_{va:X}"

out = []
problems = []
for va in starts:
    size = cat[va]["size"]
    code = match.original(va, size)
    ins = list(match.md.disasm(code, va))
    if sum(i.size for i in ins) != size:
        problems.append(f"0x{va:X}: disasm covers {sum(i.size for i in ins)} of {size} bytes")
    inside = {i.address for i in ins}
    targets = set()
    for i in ins:
        if (i.mnemonic.startswith(("j", "loop")) or i.mnemonic == "call") and i.op_str.startswith("0x"):
            t = int(i.op_str, 16)
            if t in inside and i.mnemonic != "call":
                targets.add(t)
    body = []
    if va in DATA_STARTS:
        out.append((va, [f"_emit 0x{b:02X}" for b in code]))
        continue
    if va in RAW_FUNCS:
        raw = []
        for i in ins:
            em = [f"_emit 0x{b:02X}" for b in i.bytes]
            em[0] += f"  // {i.address:X}: {i.mnemonic} {i.op_str}".rstrip()
            raw += em
        out.append((va, raw))
        continue
    for i in ins:
        if i.address in targets:
            body.append(f"L{i.address:X}:")
        text = f"{i.mnemonic} {i.op_str}".strip()
        if (i.mnemonic.startswith(("j", "loop")) or i.mnemonic == "call") and i.op_str.startswith("0x"):
            t = int(i.op_str, 16)
            if t in targets:
                text = f"{i.mnemonic} L{t:X}"
            elif t in starts:
                text = f"{i.mnemonic} {name(t)}"
            else:                                 # outside the band: emit the bytes verbatim
                problems.append(f"0x{i.address:X}: {text} leaves the band; emitted raw")
                text = None
        # absolute memory operands: the ds: spelling VC6 needs adds a 3E prefix, so
        # emit those verbatim (same bytes; the address is the original's)
        if text is None or i.mnemonic in RAW_MNEMONICS or re.search(r"\b(fs|gs):", i.op_str) or re.search(r"\[0x[0-9a-f]+\]", i.op_str):
            body += [f"_emit 0x{b:02X}" for b in i.bytes]
            continue
        # capstone -> MASM spelling: string ops lose their implicit operands,
        # absolute memory needs a ds: override, and [] drop their spaces
        if re.match(r"(rep\w* )?(movs|stos|lods|scas|cmps)[bwd]\b", text):
            text = text.split(" byte")[0].split(" word")[0].split(" dword")[0]
        if text == "int3":                       # MASM spelling
            text = "int 3"
        # reg,reg xchg: the inline assembler encodes the operands the other way round
        m = re.fullmatch(r"xchg (\w+), (\w+)", text)
        if m:
            text = f"xchg {m.group(2)}, {m.group(1)}"
        # (spaces inside brackets)
        text = re.sub(r"\[([^\]]*)\]", lambda m: "[" + m.group(1).replace(" ", "") + "]", text)
        body.append(text)
    out.append((va, body))

if THIS_COD:
    print("// this_cod_asm — the unmarked hand-written MASM helpers of the THIS_COD section")
    print("// (0x610000-0x61C000), transcribed as naked __asm by Scripts/asm_band.py --this-cod.")
    print("// Not decompiled (not compiler output). Regenerate, don't edit.")
else:
    print("// inflate_asm — the hand-written asm bands (Scripts/match.py ASM_BANDS),")
    print("// transcribed as naked __asm by Scripts/asm_band.py. Not decompiled: the")
    print("// originals are MASM (register arguments, no frames). Regenerate, don't edit.")
print('#include "Function.hpp"')
print("#ifndef MATCHED_NATIVE")
print('extern "C" {')
for va, _ in out:
    print(f"void {name(va)}();")
for va, body in out:
    print()
    print(f"MATCH_FUNC(0x{va:X})")
    print(f"__declspec(naked) void {name(va)}()")
    print("{")
    print("    __asm {")
    for l in body:
        print(("    " if l.endswith(":") else "        ") + l)
    print("    }")
    print("}")
print("}")
if THIS_COD:                                     # the C bodies the native build uses instead
    print("#else")
    print('#include "crt/this_cod_native.hpp"')
print("#endif")
for p in problems:
    print(p, file=sys.stderr)
