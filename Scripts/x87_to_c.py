#!/usr/bin/env python3
"""Straight-line x87 kernel -> C statements (a readable, semantically exact start).

    ./venv/bin/python Scripts/x87_to_c.py CONFIG.py

Symbolically executes one function of the original (x87 stack + a small
linear model of the integer registers) and prints one C statement per memory
store, in program order. Built for the XAudio IMDCT/DCT kernels (0x5F0E20,
0x5F16A0, 0x5F1F20; docs/matching.md "XAudio x87 kernels"), whose bodies are
long runs of float temporaries the compiler spilled to the stack.

CONFIG is a Python file defining:
    ADDR, SIZE                 the function
    ARGS = {"[esp+4]": "sym"}  argument slots at entry (esp-relative) -> symbol
    REGS = {"edx": "sym"}      optional initial register symbols
    PTRS = [("name", {"sym": 1, ...}, const, "elemtype")]
                               C pointers: an address whose linear form equals
                               this one plus a constant prints as name[k]
    SELECT = {0xADDR: ({reg: "sym" | ({sym: coef}, const)}, resume)}
                               at ADDR set registers (integer setup or a branchy
                               select, written by hand in C); the integer
                               instructions up to resume are skipped, x87 ones
                               scheduled in between still run
    INTSYM = {"[mem text]": "sym"}  integer loads that yield a pointer symbol
Stack slots (esp-relative, normalised to the entry esp) become float temps
named t<offset>_<version>; every store to a slot opens a new version, so each
temp has one definition. A pending value that still reads a memory float
another store is about to overwrite is snapshotted into o<n> first.
Floats read from absolute addresses print as literals (read from the exe).
Every C statement is checked to be fully determined; anything the model can't
follow stops the run with the offending instruction.
"""
import os
import re
import struct
import sys

import pefile
from capstone import CS_ARCH_X86, CS_MODE_32, Cs

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
cfg = {}
exec(open(sys.argv[1]).read(), cfg)
EXE = os.path.abspath(os.environ.get("AOE_BIN") or os.path.join(ROOT, "reference", "AOE2.EXE"))
pe = pefile.PE(EXE, fast_load=True)
BASE = pe.OPTIONAL_HEADER.ImageBase
image = pe.get_memory_mapped_image()
ADDR, SIZE = cfg["ADDR"], cfg["SIZE"]
code = image[ADDR - BASE:ADDR - BASE + SIZE]
md = Cs(CS_ARCH_X86, CS_MODE_32)


class Lin:
    """sum(coef*sym) + const"""
    def __init__(self, terms=None, const=0):
        self.t = {k: v for k, v in (terms or {}).items() if v}
        self.c = const

    def __add__(self, o):
        t = dict(self.t)
        for k, v in o.t.items():
            t[k] = t.get(k, 0) + v
        return Lin(t, self.c + o.c)

    def scale(self, n):
        return Lin({k: v * n for k, v in self.t.items()}, self.c * n)

    def key(self):
        return tuple(sorted(self.t.items()))


def sym(name):
    return Lin({name: 1})


def f32(va):
    return struct.unpack("<f", image[va - BASE:va - BASE + 4])[0]


def lit(v):
    s = repr(float(struct.unpack("<f", struct.pack("<f", v))[0]))
    # shortest decimal that round-trips through float32
    for p in range(6, 12):
        t = "%.*g" % (p, v)
        if struct.pack("<f", float(t)) == struct.pack("<f", v):
            s = t
            break
    if "e" not in s and "." not in s:
        s += ".0"
    return s + "f"


regs = {}
esp = Lin({"esp0": 1})
for r, s in cfg.get("REGS", {}).items():
    regs[r] = sym(s)
mem = {}          # loc -> value (Lin or float leaf tree)
ver = {}          # loc -> version counter
args = {}
for slot, s in cfg.get("ARGS", {}).items():
    off = int(re.match(r"\[esp\+(\w+)\]", slot).group(1), 0)
    args[off] = s
    mem[("stk", off)] = sym(s)
PTRS = cfg["PTRS"]
out = []
decl = []
nsnap = [0]


def addr_of(op, ins):
    m = re.match(r"(?:dword |qword )?(?:ptr )?(?:ds:)?\[(.*)\]$", op)
    if not m:
        raise SystemExit("bad mem operand %s at %x" % (op, ins.address))
    lin = Lin()
    for part in re.split(r"\s*\+\s*", m.group(1).replace(" - ", " + -")):
        part = part.strip()
        mm = re.match(r"(\w+)\*(\d+)$", part)
        if mm:
            lin = lin + regs[mm.group(1)].scale(int(mm.group(2)))
        elif re.match(r"-?(0x[0-9a-f]+|\d+)$", part):
            lin = lin + Lin({}, int(part, 0))
        elif part == "esp":
            lin = lin + esp
        else:
            if part not in regs:
                raise SystemExit("unknown register %s at %x" % (part, ins.address))
            lin = lin + regs[part]
    return lin


def loc_of(lin):
    if lin.t == {"esp0": 1}:
        return ("stk", lin.c)
    if not lin.t:
        return ("abs", lin.c)
    best = None                           # same terms; the nearest base at or below
    for name, terms, const, _ in PTRS:
        if lin.t == {k: v for k, v in terms.items() if v} and lin.c >= const:
            if best is None or const > best[1]:
                best = (name, const)
    if best:
        return ("ptr", best[0], lin.c - best[1])
    raise SystemExit("address %s matches no pointer" % lin.t)


def cname(loc):
    if loc[0] == "ptr":
        name, off = loc[1], loc[2]
        size = {p[0]: p[3] for p in PTRS}[name]
        el = 4 if size in ("float", "int") else 8
        if off % el:
            raise SystemExit("unaligned %s+%d" % (name, off))
        return "%s[%d]" % (name, off // el)
    raise SystemExit("no C name for %s" % (loc,))


def leaf(loc):
    if loc[0] == "abs":
        return ("lit", f32(loc[1]))
    if loc[0] == "stk":
        v = mem.get(loc)
        if v is None:
            raise SystemExit("read of unset stack slot %s" % (loc,))
        if isinstance(v, Lin):
            raise SystemExit("float read of integer slot %s" % (loc,))
        return v
    return ("mem", loc, ver.get(loc, 0))


named = {}        # id(tree) -> temp that holds it (the compiler kept it on the stack: fst)
keep = []


def text(e, top=False):
    if not top and id(e) in named:
        return named[id(e)]
    k = e[0]
    if k == "lit":
        return lit(e[1])
    if k == "var":
        return e[1]
    if k == "mem":
        return cname(e[1])
    if k == "neg":
        return "-" + text(e[1])
    if k == "zero":
        return "0"
    a, b = text(e[2]), text(e[3])
    return "(%s %s %s)" % (a, e[1], b)


def walk(e, f):
    if e[0] in ("bin",):
        return ("bin", e[1], walk(e[2], f), walk(e[3], f))
    if e[0] == "neg":
        return ("neg", walk(e[1], f))
    return f(e)


st = []


def walk_id(e, target, repl):
    """replace the object target (by identity) inside e"""
    if e is target:
        return repl
    if e[0] == "bin":
        a, b = walk_id(e[2], target, repl), walk_id(e[3], target, repl)
        return e if (a is e[2] and b is e[3]) else ("bin", e[1], a, b)
    if e[0] == "neg":
        a = walk_id(e[1], target, repl)
        return e if a is e[1] else ("neg", a)
    return e


def pending():
    return [("st", i) for i in range(len(st))] + [("reg", r) for r in regs if isinstance(regs[r], tuple)]


def get(p):
    return st[p[1]] if p[0] == "st" else regs[p[1]]


def put(p, v):
    if p[0] == "st":
        st[p[1]] = v
    else:
        regs[p[1]] = v


def store(loc, e):
    if loc[0] == "stk":
        ver[loc] = ver.get(loc, 0) + 1
        name = ("tm%x_%d" if loc[1] < 0 else "t%x_%d") % (abs(loc[1]), ver[loc])
        decl.append(name)
        out.append("%s = %s;" % (name, text(e, True)))
        if e[0] != "var":
            named[id(e)] = name
            keep.append(e)
        mem[loc] = ("var", name)
        return
    cur = ver.get(loc, 0)
    newleaf = ("mem", loc, cur + 1)
    # the stored value itself, wherever it still sits, now reads back from loc
    for p in pending():
        put(p, walk_id(get(p), e, newleaf))
    # anything else that still needs loc's old value: snapshot it first
    hit = []

    def chk(x):
        if x[0] == "mem" and x[1] == loc and x[2] == cur:
            hit.append(1)
        return x
    for p in pending():
        walk(get(p), chk)
    if hit:
        nsnap[0] += 1
        name = "o%d" % nsnap[0]
        decl.append(name)
        out.append("%s = %s;" % (name, cname(loc)))

        def rep(x):
            if x[0] == "mem" and x[1] == loc and x[2] == cur:
                return ("var", name)
            return x
        for p in pending():
            put(p, walk(get(p), rep))
    out.append("%s = %s;" % (cname(loc), text(e)))
    ver[loc] = cur + 1


def strip(e):
    return e


binop = {"fadd": "+", "fsub": "-", "fmul": "*", "fdiv": "/"}
SELECT = cfg.get("SELECT", {})
INTSYM = cfg.get("INTSYM", {})
skip_to = None
for ins in md.disasm(code, ADDR):
    m, o = ins.mnemonic, ins.op_str
    ops = [x.strip() for x in o.split(",")] if o else []
    if ins.address in SELECT:
        setregs, skip_to = SELECT[ins.address]
        for r, v in setregs.items():
            regs[r] = sym(v) if isinstance(v, str) else Lin(v[0], v[1])
    if skip_to is not None:
        if ins.address < skip_to:
            if not m.startswith("f"):     # integer setup / select arms: done by hand
                continue                  # (x87 ops scheduled in between still run)
        else:
            skip_to = None
    if m == "push":
        esp = esp + Lin({}, -4)
        continue
    if m == "pop":
        esp = esp + Lin({}, 4)
        continue
    if m in ("sub", "add") and ops[0] == "esp":
        n = int(ops[1], 0)
        esp = esp + Lin({}, -n if m == "sub" else n)
        continue
    if m in ("ret",):
        break
    if m in ("test", "cmp") or m.startswith("j"):
        raise SystemExit("branch/compare at %x (%s %s): add a SELECT" % (ins.address, m, o))
    if m == "lea":
        regs[ops[0]] = addr_of(ops[1], ins)
        continue
    if m == "xor" and ops[0] == ops[1]:
        regs[ops[0]] = Lin({}, 0)
        continue
    if m == "mov":
        d, s = ops
        if "[" in s:                      # load
            if s in INTSYM:
                regs[d] = sym(INTSYM[s])
                continue
            lin = addr_of(s, ins)
            loc = loc_of(lin)
            if loc[0] == "stk" and isinstance(mem.get(loc), Lin):
                regs[d] = mem[loc]
            elif loc[0] == "abs":
                raise SystemExit("integer load from absolute %x at %x: add INTSYM" % (loc[1], ins.address))
            else:
                regs[d] = leaf(loc)       # a float moved through an int register
            continue
        if "[" in d:                      # store
            lin = addr_of(d, ins)
            loc = loc_of(lin)
            v = regs[s] if s in regs else Lin({}, int(s, 0))
            if loc[0] == "stk" and isinstance(v, Lin) and v.t:
                mem[loc] = v              # pointer spill
                continue
            if isinstance(v, Lin):
                if v.t or v.c:
                    raise SystemExit("integer constant store at %x" % ins.address)
                store(loc, ("zero",))
            else:
                store(loc, v)
            continue
        regs[d] = regs[s] if s in regs else Lin({}, int(s, 0))
        continue
    if m == "shl":
        regs[ops[0]] = regs[ops[0]].scale(1 << int(ops[1], 0))
        continue
    if m in ("add", "sub") and not ops[1].startswith("["):
        v = regs[ops[1]] if ops[1] in regs else Lin({}, int(ops[1], 0))
        regs[ops[0]] = regs[ops[0]] + (v if m == "add" else v.scale(-1))
        continue
    if m == "inc":
        regs[ops[0]] = regs[ops[0]] + Lin({}, 1)
        continue
    if not m.startswith("f"):
        raise SystemExit("unhandled %s %s at %x" % (m, o, ins.address))
    # ---- x87 ----
    def stv(s):
        return int(re.match(r"st\((\d)\)", s).group(1)) if s.startswith("st(") else 0

    if m == "fld":
        if ops[0].startswith("st"):
            st.insert(0, st[stv(ops[0])])
        else:
            st.insert(0, leaf(loc_of(addr_of(ops[0], ins))))
    elif m == "fchs":
        st[0] = ("neg", st[0])
    elif m == "fxch":
        k = stv(ops[0]) if ops else 1
        st[0], st[k] = st[k], st[0]
    elif m in ("fst", "fstp"):
        if ops[0].startswith("st"):
            st[stv(ops[0])] = st[0]
        else:
            store(loc_of(addr_of(ops[0], ins)), st[0])
        if m == "fstp":
            st.pop(0)
    elif m.rstrip("p").rstrip("r") in binop or m in ("fsubr", "fdivr", "fsubrp", "fdivrp"):
        b0, b1 = ins.bytes[0], ins.bytes[1] if len(ins.bytes) > 1 else 0
        if b0 in (0xD8, 0xDC, 0xDE) and b1 >= 0xC0:
            # register forms decoded from the opcode (Intel manual meanings;
            # disassemblers disagree on the fsub/fsubr names of the DC/DE forms)
            i_ = b1 & 7
            kind = (b1 >> 3) & 7          # 0 add 1 mul 4/5 sub/subr 6/7 div/divr
            op = {0: "+", 1: "*", 4: "-", 5: "-", 6: "/", 7: "/"}[kind]
            if b0 == 0xD8:                # st0 = st0 op sti  (4: sub, 5: subr)
                d, s_, rev = 0, i_, kind in (5, 7)
            else:                         # sti = sti op st0  (DC/DE E8: sub, E0: subr)
                d, s_, rev = i_, 0, kind in (4, 6)
            a, b = st[d], st[s_]
            st[d] = ("bin", op, b, a) if rev else ("bin", op, a, b)
            if b0 == 0xDE:
                st.pop(0)
        elif len(ops) == 1 and not ops[0].startswith("st"):
            rev = m in ("fsubr", "fdivr")
            op = binop[m.rstrip("r") if rev else m]
            v = leaf(loc_of(addr_of(ops[0], ins)))
            st[0] = ("bin", op, v, st[0]) if rev else ("bin", op, st[0], v)
        else:
            raise SystemExit("unhandled x87 form %s %s at %x" % (m, o, ins.address))
    else:
        raise SystemExit("unhandled x87 %s %s at %x" % (m, o, ins.address))
    if len(st) > 8:
        raise SystemExit("x87 stack overflow at %x" % ins.address)
if st:
    raise SystemExit("x87 stack not empty at the end: %d" % len(st))
seen = []
for d in decl:
    if d not in seen:
        seen.append(d)
print("    float " + ",\n        ".join(", ".join(seen[i:i + 8]) for i in range(0, len(seen), 8)) + ";")
for l in out:
    print("    " + l)
