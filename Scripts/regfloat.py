#!/usr/bin/env python3
"""regfloat.py [--apply] [FILE...]: float locals and casts that the original never rounded.

VC6 keeps float locals in x87 registers with a double's 53 bits and rounds only when it stores them. For every MATCH_FUNC the
original's code tells: no `fstp dword [stack]` means no local was ever rounded. In those functions `float x` and `(float)` become
REGFLOAT (ptrint.h: float for VC6, double natively). Functions that do store to the stack are listed for a look by hand:
an argument or a struct member is rounded natively too, a spilled local must stay float."""
import os, re, subprocess, sys
import pefile
from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86 import X86_OP_MEM

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(R)
ARITH = {"fmul", "fdiv", "fadd", "fsub", "fsubr", "fdivr", "fmulp", "faddp", "fsubp", "fdivp", "fsubrp", "fdivrp", "fsqrt",
         "fimul", "fidiv", "fiadd", "fisub", "fisubr", "fidivr", "fsin", "fcos", "fptan", "fpatan"}


def scan():
    img = pefile.PE(os.environ.get("AOE_BIN", "reference/AOE2.EXE"), fast_load=True).get_memory_mapped_image()
    out = subprocess.run(["grep", "-rHoE", r"(MATCH|WIP)_FUNC\(0x[0-9A-Fa-f]+\)", "Source", "--include=*.cpp"], capture_output=True, text=True).stdout
    where = {int(m.group(2), 16): m.group(1) for m in re.finditer(r"^(.*?):\w+_FUNC\(0x([0-9A-Fa-f]+)\)", out, re.M)}
    order = sorted(a for a in where if a < 0x5F8000)
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    res = {}
    for a, b in zip(order, order[1:] + [0x5F8000]):
        arith, stores = 0, []
        for i in md.disasm(bytes(img[a - 0x400000:min(b, a + 0x8000) - 0x400000]), a):
            arith += i.mnemonic in ARITH
            if i.mnemonic in ("fstp", "fst") and i.operands[0].type == X86_OP_MEM and i.operands[0].size == 4 and \
                    i.reg_name(i.operands[0].mem.base) in ("esp", "ebp"):
                stores.append(i.address)
        if arith:
            res[a] = (where[a], stores)
    return res


def body(s, a):
    m = re.search(r"^(MATCH|WIP)_FUNC\(0x0*%X\)" % a, s, re.M | re.I)
    i = s.index("{", m.end())
    j = re.compile(r"^\}", re.M).search(s, i).end()
    return i, j


def convert(t):
    decl = re.compile(r"(?m)(^[ \t]*|[;{(]\s*|\bfor \()float(\s+)(?=[A-Za-z_]\w*\s*(=|,|;))(?![^;]*\[)")
    names = []
    for m in decl.finditer(t):
        names += re.findall(r"(?:^|,)\s*([A-Za-z_]\w*)\s*(?==|,|$)", re.sub(r"\([^()]*\)", "", t[m.end():t.index(";", m.end())]))
    if any(re.search(r"(?<!&)&\s*%s\b" % n, t) for n in names):   # its address is taken: a memory variable
        return None
    t = decl.sub(lambda m: m.group(1) + "REGFLOAT" + m.group(2), t)
    return re.sub(r"\(float\)", "(REGFLOAT)", t)


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if a != "--apply"]
    res = scan()
    changed = skipped = 0
    for f in sorted({v[0] for v in res.values()}):
        if args and f not in args or f.startswith("Source/lib/"):
            continue
        s = old = open(f, encoding="latin1", newline="").read()
        for a in sorted(res):
            if res[a][0] != f:
                continue
            i, j = body(s, a)
            new = convert(s[i:j]) if not res[a][1] else s[i:j]
            if new is None or (res[a][1] and convert(s[i:j]) not in (None, s[i:j])):
                skipped += 1
                if args:
                    print("by hand 0x%06X %s stores %s" % (a, f, " ".join("%X" % x for x in res[a][1])))
                continue
            if new != s[i:j]:
                changed += 1
                s = s[:i] + new + s[j:]
        if s != old and "--apply" in sys.argv:
            if '"ptrint.h"' not in s and "ptrint.h" not in s:
                k = s.index("#include")
                s = s[:k] + '#include "ptrint.h"\n' + s[k:]
            open(f, "w", encoding="latin1", newline="").write(s)
    print("%d functions %s, %d more need a look" % (changed, "changed" if "--apply" in sys.argv else "to change", skipped))
