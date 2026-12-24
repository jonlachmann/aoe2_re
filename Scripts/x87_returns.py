#!/usr/bin/env python3
"""x87_returns.py: which functions declared float return an unrounded st(0) in the original (UNROUNDED in native_x87.py).

Follows the x87 stack along every path of each function. An entry is R (loaded from a float, or a constant) or U (computed)."""
import re, subprocess, sys
import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

img = pefile.PE("reference/AOE2.EXE", fast_load=True).get_memory_mapped_image()
md = Cs(CS_ARCH_X86, CS_MODE_32)
where, sig = {}, {}
out = subprocess.run(["grep", "-rnE", "-A1", r"^(MATCH|WIP)_FUNC\(0x", "Source", "--include=*.cpp"], capture_output=True, text=True, errors="replace").stdout
last = None
for l in out.splitlines():
    m = re.match(r"(.*?):\d+:\w+_FUNC\(0x(\w+)\)", l)
    if m:
        last = int(m[2], 16); where[last] = m[1]
    elif last:
        sig[last] = re.sub(r"^.*?-\d+-", "", l); last = None
floats = {a for a, s in sig.items() if re.match(r"\s*(static |virtual |inline )*(float|double)\b[^*(]* [\w:~]+\(", s)}
TWO = ("faddp", "fmulp", "fsubp", "fsubrp", "fdivp", "fdivrp")


def step(i, st):
    m, o = i.mnemonic, i.op_str
    k = int(re.search(r"st\((\d)\)", o)[1]) if "st(" in o else 0
    st = list(st)
    while len(st) <= k:
        st.insert(0, "?")
    if m == "fld":
        st.append(st[-1 - k] if "st(" in o else "U" if "qword" in o or "xword" in o else "R")
    elif m == "fild":
        st.append("U" if "word ptr" in o and "dword" not in o and "qword" not in o and False else "U")
    elif m in ("fldz", "fld1", "fldpi"):
        st.append("R" if m != "fldpi" else "U")
    elif m in TWO:
        st[-1 - (k or 1)] = "U"; st.pop()
    elif m in ("fadd", "fsub", "fsubr", "fmul", "fdiv", "fdivr", "fiadd", "fisub", "fisubr", "fimul", "fidiv", "fidivr"):
        st[-1 - k if o.startswith("st(") and "," in o else -1] = "U"
    elif m in ("fsqrt", "fsin", "fcos", "fpatan", "fprem", "frndint", "fscale", "f2xm1", "fyl2x"):
        if m in ("fpatan", "fyl2x"): st.pop()
        (st or st.append("U")); st[-1] = "U"
    elif m == "fst" and "st(" in o:
        st[-1 - k] = st[-1]
    elif m == "fstp":
        if "st(" in o: st[-1 - k] = st[-1]
        st and st.pop()
    elif m in ("fcomp", "fistp", "fucomp", "ficomp"):
        st and st.pop()
    elif m in ("fcompp", "fucompp"):
        del st[-2:]
    elif m == "fxch":
        st[-1], st[-1 - (k or 1)] = st[-1 - (k or 1)], st[-1]
    return tuple(st)


def returns(a, end):
    todo, seen, got = [(a, ())], set(), set()
    while todo and len(seen) < 60000:
        p, st = todo.pop()
        while (p, st) not in seen and a <= p < end:
            seen.add((p, st))
            i = next(md.disasm(bytes(img[p - 0x400000:p - 0x400000 + 16]), p), None)
            if i is None: break
            m, o = i.mnemonic, i.op_str
            if m == "ret":
                got.add(st[-1] if st else "?"); break
            if m == "call":
                t = int(o, 16) if o.startswith("0x") else 0
                if t == 0x5FCA14: st = st[:-1]                       # _ftol
                elif t in floats: st += ("c%06X" % t,)
                elif t == 0:                                         # indirect: a result only shows by its use
                    j = next(md.disasm(bytes(img[i.address + i.size - 0x400000:i.address + i.size - 0x400000 + 16]), i.address + i.size))
                    n = 0
                    while j.mnemonic in ("mov", "add", "pop", "lea", "xor", "push") and n < 6:
                        q = j.address + j.size; j = next(md.disasm(bytes(img[q - 0x400000:q - 0x400000 + 16]), q)); n += 1
                    if j.mnemonic[0] == "f" and j.mnemonic not in ("fld", "fild") or j.mnemonic == "ret": st += ("i",)
                elif t > 0x5F8000: st = st[:-1] + ("U",) if st else st     # acos and the like
            elif m == "jmp":
                if not o.startswith("0x"): break
                t = int(o, 16)
                if not a <= t < end:
                    got.add("c%06X" % t); break
                p = t; continue
            elif m[0] == "j":
                todo.append((int(o, 16), st))
            elif m[0] == "f":
                st = step(i, st)
            p = i.address + i.size
    return got


order = sorted(where)
kinds = {a: returns(a, next((b for b in order if b > a), a + 0x4000)) for a in sorted(floats)}
un = {a for a, k in kinds.items() if k & {"U"}}
while True:
    more = {a for a, k in kinds.items() if a not in un and any(x[0] == "c" and int(x[1:], 16) in un for x in k)}
    if not more: break
    un |= more
src = open("Scripts/native_x87.py").read()
listed = {int(x, 16) for x in re.search(r'UNROUNDED = """(.*?)"""', src, re.S)[1].split()}
real = {a for a in un if re.match(r"\s*(static |virtual |inline )*float", sig[a])}
for a in sorted(real - listed): print("add    %06X %-40s %s %s" % (a, where[a][7:], sorted(kinds[a]), sig[a][:80]))
for a in sorted(listed - real): print("remove %06X %-40s %s %s" % (a, where.get(a, "")[7:], sorted(kinds.get(a, [])), sig.get(a, "")[:80]))
for a in sorted(kinds):
    if a not in un and kinds[a] & {"?", "i"}: print("look   %06X %-40s %s %s" % (a, where[a][7:], sorted(kinds[a]), sig[a][:80]))
print("%d functions return float, %d unrounded" % (len(floats), len(real)))
if "--write" in sys.argv:
    w = ["%06X" % a for a in sorted(real | {a for a in listed if kinds.get(a, set()) & {"i", "?"}})]
    open("Scripts/native_x87.py", "w").write(re.sub(r'UNROUNDED = """.*?"""', 'UNROUNDED = """' + "\n".join(" ".join(w[i:i + 16]) for i in range(0, len(w), 16)) + '"""', src, flags=re.S))
