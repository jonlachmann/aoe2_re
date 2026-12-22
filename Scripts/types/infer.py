#!/usr/bin/env python3
"""Infer every class's layout from the original binary (AOE_BIN, ground truth).

    ./venv/bin/python Scripts/types/infer.py              # ~5 s cold (parallel decode), ~4 s warm
    ./venv/bin/python Scripts/types/infer.py --rebuild    # re-decode + re-analyse (caches build/types/infer_*.pkl)
    ./venv/bin/python Scripts/types/infer.py --class C_vt61C524 [--off 0x4C]   # print one class (local only)

Per real function of data/disasm32_catalog.json (entry_kind start): recursive-descent decode (jump tables
followed), basic blocks, then a forward must-dataflow over registers and esp-relative stack slots that tracks
symbolic values: `this`+k (ecx at entry), fields loaded from `this`, the vtable word of a loaded field,
stack addresses, immediates, stack arguments and objects fresh from operator new/malloc/calloc (with the
pushed size). Every `[this+k+disp]` operand becomes an access event with a kind (x87 float / x87 int /
movsx / movzx / lea / load / store-of-what / arith / indexed / call-through), plus call events (what ecx
holds at each call) and vtable stores.

Per class (data/class_map.json; members from its methods + extra_methods, non-virtual methods of its bases):
sizeof from allocation sites (`push N; call new; ... mov ecx,eax; call ctor`), static instances (bounded by the
next referenced global) and stack instances; bases/embedded members from ctor calls on this+k; field kind,
size, pointer targets (field loaded then used as ecx for a method of class D) and a confidence. Names come
from collect.py's merged views (data/types/layouts.json, views mapped >= 0.8).

Outputs: data/types/inferred.json (git-ignored), docs/inferred_layouts.md, docs/inferred_vs_source.md
(diff against the authoritative headers and the merged views; validation on the 2026-12-18 conflict fixes).
Docs cite addresses, offsets and mnemonics only (no listings).
"""
import argparse
import collections
import json
import os
import pickle
import re
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import classnames as CN

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXE = os.path.abspath(os.environ.get("AOE_BIN") or os.path.join(ROOT, "reference", "AOE2.EXE"))
CACHE = os.path.join(ROOT, "build", "types")
VERSION = 13          # bump when the decoder or the per-function analysis changes

ALLOC_NEW = 0x5F8F60     # ??2@YAPAXI@Z (operator new), data/crt_ident.json
ALLOC_MALLOC = 0x5F8F80  # _malloc
ALLOC_CALLOC = 0x5F8FF0  # _calloc
ALLOCS = {ALLOC_NEW, ALLOC_MALLOC, ALLOC_CALLOC}


def no_ecx_callees():
    """CRT functions with C linkage (data/crt_ident.json symbols not starting with '?'): they never take ecx,
    so a field load still sitting in ecx at the call is stale, not a `this` argument. The case that matters:
    `fld [this+k]; call __ftol` (and the __CI* / floor / ceil x87 helpers) right after an unrelated
    `mov ecx,[this+0x48]` made range_48 a pointer."""
    try:
        d = json.load(open(os.path.join(ROOT, "data", "crt_ident.json")))
    except (OSError, ValueError):
        return set()
    out = set()
    for k, v in d.items():
        s = (v or {}).get("symbol") or ""
        if s and not s.startswith("?") and v.get("status") in ("exact", "near"):
            out.add(int(k, 16))
    return out

R32 = {}
for _r in ("eax", "ebx", "ecx", "edx", "esi", "edi", "ebp", "esp"):
    R32[_r] = _r
for _a, _b in (("al", "eax"), ("ah", "eax"), ("ax", "eax"), ("bl", "ebx"), ("bh", "ebx"), ("bx", "ebx"),
               ("cl", "ecx"), ("ch", "ecx"), ("cx", "ecx"), ("dl", "edx"), ("dh", "edx"), ("dx", "edx"),
               ("si", "esi"), ("di", "edi"), ("bp", "ebp"), ("sp", "esp")):
    R32[_a] = _b

X87_FLOAT = {"fld", "fst", "fstp", "fadd", "fsub", "fsubr", "fmul", "fdiv", "fdivr", "fcom", "fcomp",
             "fucom", "fucomp"}
X87_INT = {"fild", "fist", "fistp", "fiadd", "fisub", "fisubr", "fimul", "fidiv", "fidivr", "ficom", "ficomp"}
ARITH = {"add", "sub", "adc", "sbb", "and", "or", "xor", "cmp", "test", "inc", "dec", "neg", "not", "shl",
         "shr", "sar", "sal", "rol", "ror", "rcl", "rcr", "imul", "mul", "idiv", "div", "xadd", "bt", "bts",
         "btr", "btc", "shld", "shrd"}


# ------------------------------------------------------------------ PE + decode

def pe_info():
    import pefile
    pe = pefile.PE(EXE, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    code, data = [], []
    for s in pe.sections:
        lo = base + s.VirtualAddress
        hi = lo + max(s.Misc_VirtualSize, s.SizeOfRawData)
        (code if s.Characteristics & 0x20000000 else data).append((lo, hi))
    return pe, base, code, data


def _op(ins, o):
    from capstone.x86 import X86_OP_REG, X86_OP_IMM, X86_OP_MEM
    acc = getattr(o, "access", 0)
    if o.type == X86_OP_REG:
        return ("r", ins.reg_name(o.reg), o.size, acc)
    if o.type == X86_OP_IMM:
        return ("i", o.imm & 0xFFFFFFFF, o.size, acc)
    if o.type == X86_OP_MEM:
        m = o.mem
        return ("m", o.size, ins.reg_name(m.base) if m.base else None,
                ins.reg_name(m.index) if m.index else None, m.scale, m.disp, acc,
                ins.reg_name(m.segment) if m.segment else None)
    return ("?",)


def decode_chunk(funcs):
    """funcs: [(start, size)] -> {start: [ins tuples sorted]} ; ins = (addr, size, mnem, ops, wregs)."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    pe, base, _, _ = pe_info()
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    out = {}
    for start, size in funcs:
        end = start + size
        try:
            blob = pe.get_data(start - base, size)
        except Exception:
            continue
        ins_map = {}
        work = [start]
        while work:
            a = work.pop()
            if a in ins_map or not (start <= a < end):
                continue
            for ins in md.disasm(blob[a - start:], a):
                if ins.address in ins_map:
                    break
                mn = ins.mnemonic
                ops = tuple(_op(ins, o) for o in ins.operands)
                try:
                    w = tuple(sorted({R32[ins.reg_name(r)] for r in ins.regs_access()[1]
                                      if ins.reg_name(r) in R32}))
                except Exception:
                    w = ()
                ins_map[ins.address] = (ins.address, ins.size, mn, ops, w)
                if mn.startswith("j"):
                    if ops and ops[0][0] == "i":
                        work.append(ops[0][1])
                    elif mn == "jmp" and ops and ops[0][0] == "m" and ops[0][3] and not ops[0][2]:
                        t = ops[0][5] & 0xFFFFFFFF          # jump table (often just past the catalog end)
                        try:
                            tb = pe.get_data(t - base, 4 * 512)
                        except Exception:
                            tb = b""
                        for i in range(len(tb) // 4):
                            e = int.from_bytes(tb[4 * i:4 * i + 4], "little")
                            if not (start <= e < end):
                                break
                            work.append(e)
                    if mn == "jmp":
                        break
                if mn in ("ret", "retn", "retf", "int3", "hlt", "iretd"):
                    break
        out[start] = [ins_map[k] for k in sorted(ins_map)]
    return out


def ensure_decoded(rebuild, jobs):
    path = os.path.join(CACHE, "infer_dis.pkl")
    st = os.stat(EXE)
    key = (VERSION, st.st_size, int(st.st_mtime), os.path.getmtime(os.path.join(ROOT, "data", "disasm32_catalog.json")))
    if not rebuild and os.path.exists(path):
        d = pickle.load(open(path, "rb"))
        if d.get("key") == key:
            return d["funcs"]
    cat = json.load(open(os.path.join(ROOT, "data", "disasm32_catalog.json")))["functions"]
    fl = sorted((f["address"], f["size"]) for f in cat if f["entry_kind"] == "start" and f["size"] > 0)
    chunks = [fl[i::jobs * 4] for i in range(jobs * 4)]
    funcs = {}
    with ProcessPoolExecutor(jobs) as ex:
        for r in ex.map(decode_chunk, chunks):
            funcs.update(r)
    os.makedirs(CACHE, exist_ok=True)
    pickle.dump({"key": key, "funcs": funcs}, open(path, "wb"), protocol=pickle.HIGHEST_PROTOCOL)
    return funcs


# ------------------------------------------------------------------ per-function dataflow

def looks_float(v):
    if v < 0x10000 or v in (0xFFFFFFFF,):
        return False
    e = (v >> 23) & 0xFF
    return 0x60 <= e <= 0x9F and (v & 0xFFF) == 0


class Ctx:
    def __init__(self, retn, vtables, code, data):
        self.retn = retn
        self.vtables = vtables
        self.code = code
        self.data = data
        self.saves = set()

    def in_code(self, v):
        return any(lo <= v < hi for lo, hi in self.code)

    def in_data(self, v):
        return any(lo <= v < hi for lo, hi in self.data)


def blocks_of(ins):
    """-> (blocks: [[ins..]], succ: [[block idx]])"""
    if not ins:
        return [], []
    addrs = [i[0] for i in ins]
    aset = set(addrs)
    leaders = {addrs[0]}
    for k, i in enumerate(ins):
        mn = i[2]
        if mn.startswith("j") or mn in ("ret", "retn", "int3", "hlt"):
            if k + 1 < len(ins):
                leaders.add(ins[k + 1][0])
            if mn.startswith("j") and i[3] and i[3][0][0] == "i" and i[3][0][1] in aset:
                leaders.add(i[3][0][1])
        # non-contiguous decode (gap) starts a block
        if k + 1 < len(ins) and ins[k + 1][0] != i[0] + i[1]:
            leaders.add(ins[k + 1][0])
    blocks, cur = [], []
    for i in ins:
        if i[0] in leaders and cur:
            blocks.append(cur)
            cur = []
        cur.append(i)
    if cur:
        blocks.append(cur)
    bidx = {b[0][0]: n for n, b in enumerate(blocks)}
    succ = []
    for n, b in enumerate(blocks):
        last = b[-1]
        mn = last[2]
        s = []
        if mn.startswith("j"):
            if last[3] and last[3][0][0] == "i" and last[3][0][1] in bidx:
                s.append(bidx[last[3][0][1]])
            elif mn == "jmp" and last[3] and last[3][0][0] == "m" and last[3][0][3]:
                pass                                    # jump table: handled below
            if mn != "jmp":
                nxt = last[0] + last[1]
                if nxt in bidx:
                    s.append(bidx[nxt])
        elif mn not in ("ret", "retn", "int3", "hlt"):
            nxt = last[0] + last[1]
            if nxt in bidx:
                s.append(bidx[nxt])
        succ.append(s)
    # jump tables: successors are the blocks whose address came only from the table; approximate with every
    # block that has no other predecessor and is not the entry
    haspred = {t for s in succ for t in s}
    for n, b in enumerate(blocks):
        last = b[-1]
        if last[2] == "jmp" and last[3] and last[3][0][0] == "m" and last[3][0][3]:
            succ[n] = [m for m in range(1, len(blocks)) if m not in haspred]
    return blocks, succ


def _newset(v):
    if v and v[0] == "new" and v[2] == 0:
        return frozenset([(v[1], v[3])])
    if v and v[0] == "newset":
        return v[1]
    return None


def prologue_saves(b0):
    """pushes in the entry block that save registers / reserve locals (not call arguments)."""
    saves, written, pro = set(), set(), True
    for a, size, mn, ops, wr in b0:
        if mn == "push":
            r = ops[0][1] if ops and ops[0][0] == "r" else None
            if pro or (r in ("ebx", "esi", "edi", "ebp") and r not in written):
                saves.add(a)
        elif pro and (mn == "sub" and ops[0][0] == "r" and ops[0][1] == "esp"
                      or mn == "mov" and any(o[0] == "m" and o[7] == "fs" for o in ops)
                      or mn == "mov" and ops[0][0] == "r" and ops[0][1] == "ebp"):
            pass
        else:
            pro = False
        if mn == "call":
            break
        written.update(wr)
    return saves


def merge(a, b):
    if a is None:
        return b
    regs = {}
    for k, v in a[0].items():
        w = b[0].get(k)
        if w == v:
            regs[k] = v
        else:
            x, y = _newset(v), _newset(w)
            if x and y:                         # tail-merged allocation sites: keep every size
                regs[k] = ("newset", x | y)
    slots = {k: v for k, v in a[1].items() if b[1].get(k) == v}
    sp = a[2] if a[2] == b[2] else None
    np_ = a[3] if a[3] == b[3] else None
    return (regs, slots, sp, np_)


def analyse_one(args):
    addr, ins, ctx = args
    blocks, succ = blocks_of(ins)
    if not blocks:
        return addr, None
    preds = [[] for _ in blocks]
    for n, s in enumerate(succ):
        for t in s:
            preds[t].append(n)
    ctx.saves = prologue_saves(blocks[0])
    init = ({"ecx": ("this", 0)}, {4 * i: ("arg", i) for i in range(1, 9)}, 0, 0)
    outs = [None] * len(blocks)
    ins_st = [None] * len(blocks)
    work = list(range(len(blocks)))
    inwork = set(work)
    steps = 0
    while work and steps < 40 * len(blocks) + 100:
        steps += 1
        n = work.pop(0)
        inwork.discard(n)
        st = init if n == 0 else None
        for p in preds[n]:
            if outs[p] is not None:
                st = merge(st, outs[p]) if st is not None else outs[p]
        if st is None:
            st = ({}, {}, None, None)
        ins_st[n] = st
        o = run_block(blocks[n], st, ctx, None)
        if o != outs[n]:
            outs[n] = o
            for t in succ[n]:
                if t not in inwork:
                    work.append(t)
                    inwork.add(t)
    ev = {"acc": [], "calls": [], "args": [], "pacc": [], "aacc": []}
    for n, b in enumerate(blocks):
        if ins_st[n] is not None:
            run_block(b, ins_st[n], ctx, ev)
    return addr, ev


def run_block(block, st, ctx, ev):
    regs = dict(st[0])
    slots = dict(st[1])
    sp = st[2]
    np_ = st[3]

    def rval(name):
        r = R32.get(name)
        if r is None or r != name:
            return None
        if r == "esp":
            return ("sp", sp) if sp is not None else None
        return regs.get(r)

    def mbase(o):
        """symbolic value of the memory operand's base register (None if unknown)."""
        b = o[2]
        if b is None:
            return None
        if b == "esp":
            return ("sp", sp) if sp is not None else None
        return regs.get(R32.get(b, b)) if R32.get(b) == b else None

    def mslot(o):
        bv = mbase(o)
        if bv and bv[0] == "sp" and o[3] is None:
            return bv[1] + o[5]
        return None

    def opval(o):
        if o[0] == "r":
            return rval(o[1])
        if o[0] == "i":
            return ("imm", o[1])
        if o[0] == "m":
            s = mslot(o)
            if s is not None:
                return slots.get(s) if o[1] == 4 else None
            bv = mbase(o)
            if bv is None or o[3] is not None or o[1] != 4:
                return None
            if bv[0] == "this":
                return ("fld", bv[1] + o[5])
            if bv[0] == "fld" and o[5] == 0:
                return ("vtf", bv[1])
        return None

    def setreg(r, v):
        r = R32.get(r)
        if r is None:
            return
        if r == "esp":
            return
        if v is None:
            regs.pop(r, None)
        else:
            regs[r] = v

    for k, (a, size, mn, ops, wr) in enumerate(block):
        # ---------------- events
        if ev is not None:
            for oi, o in enumerate(ops):
                if o[0] != "m" or o[7] == "fs":
                    continue
                bv = mbase(o)
                if bv is None:
                    continue
                if bv[0] == "this":
                    off = bv[1] + o[5]
                    kind = classify(mn, ops, oi, o, opval, ctx)
                    ev["acc"].append((off, o[1], kind[0], a, kind[1], 1 if o[3] else 0, o[4] if o[3] else 0))
                elif bv[0] == "fld":
                    if mn in ("call", "jmp") and oi == 0:
                        ev["acc"].append((bv[1], 4, "vcall0" if o[5] >= 0 else "ptr", a, o[5], 0, 0))
                    elif mn != "lea":
                        ev["acc"].append((bv[1], 4, "ptr", a, o[5], 0, 0))
                        kind = classify(mn, ops, oi, o, opval, ctx)
                        ev["pacc"].append((bv[1], o[5], o[1], kind[0], a, 1 if o[3] else 0))
                elif bv[0] == "arg" and mn not in ("call", "jmp", "lea"):
                    kind = classify(mn, ops, oi, o, opval, ctx)
                    ev["aacc"].append((bv[1], o[5], o[1], kind[0], a, 1 if o[3] else 0))
                elif bv[0] == "vtf" and mn in ("call", "jmp") and oi == 0:
                    ev["acc"].append((bv[1], 4, "pobj", a, o[5], 0, 0))
                elif bv[0] == "new" and o[3] is None and mn != "lea":
                    ev["args"].append(("newacc", a, bv[1], bv[2] + o[5], o[1]))
        # ---------------- transfer
        if mn == "push":
            v = opval(ops[0]) if ops else None
            if sp is not None:
                sp -= 4
                if v is None:
                    slots.pop(sp, None)
                else:
                    slots[sp] = v
            if np_ is not None:
                np_ += 4
            continue
        if mn == "pop":
            v = slots.get(sp) if sp is not None else None
            if ops and ops[0][0] == "r":
                setreg(ops[0][1], v)
            elif ops and ops[0][0] == "m":
                s = mslot(ops[0])
                if s is not None:
                    slots.pop(s, None)
            if sp is not None:
                sp += 4
            continue
        if mn == "call":
            tgt = ops[0][1] if ops and ops[0][0] == "i" else None
            ecx = regs.get("ecx")
            argv = tuple(slots.get(sp + 4 * i) if sp is not None else None for i in range(32))
            nz = max((i for i, v in enumerate(argv) if v is not None), default=-1)
            argv = argv[:max(nz + 1, 4)]
            if ev is not None:
                ev["calls"].append((a, tgt, ecx, argv))
            newv = None
            if tgt in ALLOCS and argv[0] and argv[0][0] == "imm":
                n = argv[0][1]
                if tgt == ALLOC_CALLOC:
                    n = n * argv[1][1] if argv[1] and argv[1][0] == "imm" else None
                if n:
                    newv = ("new", n, 0, a)
            for r in ("eax", "ecx", "edx"):
                regs.pop(r, None)
            if newv:
                regs["eax"] = newv
            pop = ctx.retn.get(tgt) if tgt is not None else None
            if pop is None:
                nxt = block[k + 1] if k + 1 < len(block) else None
                if nxt and nxt[2] == "add" and nxt[3][0][0] == "r" and nxt[3][0][1] == "esp":
                    pop = 0
                elif tgt in ALLOCS:
                    pop = 0
                else:
                    pop = 0                         # callee cleans: the args pushed since the last call
                    for q in range(k - 1, -1, -1):
                        pm = block[q][2]
                        if pm == "call":
                            break
                        if pm == "push" and block[q][0] not in ctx.saves:
                            pop += 4
            if sp is not None:
                sp = sp + pop if pop is not None else None
            if sp is not None:
                for s in [s for s in slots if s < sp]:
                    del slots[s]
            np_ = 0
            continue
        if mn in ("ret", "retn", "jmp"):
            if mn == "jmp" and ev is not None and ops and ops[0][0] == "i" and ops[0][1] in ctx.retn:
                ev["calls"].append((a, ops[0][1], regs.get("ecx"), ("tail",)))
            continue
        d = ops[0] if ops else None
        s2 = ops[1] if len(ops) > 1 else None
        if mn == "mov" and d and s2:
            v = opval(s2)
            if d[0] == "r":
                if R32.get(d[1]) == d[1]:
                    if d[1] == "esp":
                        sp = v[1] if v and v[0] == "sp" else None
                    else:
                        setreg(d[1], v)
                else:
                    setreg(d[1], None)
            elif d[0] == "m":
                s = mslot(d)
                if s is not None:
                    if v is None or d[1] != 4:
                        slots.pop(s, None)
                    else:
                        slots[s] = v
            continue
        if mn == "lea" and d and s2 and d[0] == "r":
            bv = mbase(s2)
            v = None
            if bv and s2[3] is None:
                if bv[0] in ("this", "sp"):
                    v = (bv[0], bv[1] + s2[5])
                elif bv[0] == "new":
                    v = ("new", bv[1], bv[2] + s2[5], bv[3])
            if d[1] == "esp":
                sp = v[1] if v and v[0] == "sp" else None
            else:
                setreg(d[1], v)
            continue
        if mn in ("xor", "sub") and d and s2 and d[0] == "r" and s2[0] == "r" and d[1] == s2[1] \
                and R32.get(d[1]) == d[1]:
            setreg(d[1], ("imm", 0))
            continue
        if mn in ("add", "sub") and d and s2 and d[0] == "r" and s2[0] == "i":
            delta = s2[1] if mn == "add" else -s2[1]
            delta = ((delta + 0x80000000) & 0xFFFFFFFF) - 0x80000000
            if d[1] == "esp":
                if sp is not None:
                    sp += delta
                    if delta > 0:
                        for s in [s for s in slots if s < sp]:
                            del slots[s]
                if np_ is not None and delta > 0:
                    np_ = max(0, np_ - delta)
                continue
            if R32.get(d[1]) == d[1]:
                v = regs.get(d[1])
                if v and v[0] in ("this", "sp"):
                    setreg(d[1], (v[0], v[1] + delta))
                elif v and v[0] == "new":
                    setreg(d[1], ("new", v[1], v[2] + delta, v[3]))
                elif v and v[0] == "imm":
                    setreg(d[1], ("imm", (v[1] + delta) & 0xFFFFFFFF))
                else:
                    setreg(d[1], None)
                continue
        if mn == "xchg" and d and s2 and d[0] == "r" and s2[0] == "r":
            v1, v2 = rval(d[1]), rval(s2[1])
            setreg(d[1], v2)
            setreg(s2[1], v1)
            continue
        # generic: kill written registers / slots
        for r in wr:
            if r == "esp":
                if mn not in ("push", "pop", "call", "ret"):
                    sp = None
            else:
                regs.pop(r, None)
        for o in ops:
            if o[0] == "m" and (o[6] & 2):
                s = mslot(o)
                if s is not None:
                    for q in range(s - 3, s + max(o[1], 1)):
                        slots.pop(q, None)
    return (regs, slots, sp, np_)


def classify(mn, ops, oi, o, opval, ctx):
    """-> (kind, aux) for a [this+off] operand."""
    if mn in X87_FLOAT:
        return ("float" if o[1] == 4 else "double" if o[1] == 8 else "ldouble", 0)
    if mn in X87_INT:
        return ("fint", 0)
    if mn.startswith("f"):
        return ("x87other", 0)
    if mn == "movsx":
        return ("sx", 0)
    if mn == "movzx":
        return ("zx", 0)
    if mn == "lea":
        return ("addr", 0)
    if mn in ("call", "jmp"):
        return ("fcall", 0)
    if mn == "push":
        return ("push", 0)
    write = bool(o[6] & 2)
    other = ops[1 - oi] if len(ops) == 2 else None
    if mn == "mov":
        if not write:
            return ("load", 0)
        v = opval(other) if other else None
        if v is None:
            return ("copy", 0)
        if v[0] == "imm":
            x = v[1]
            if x == 0:
                return ("zero", 0)
            if x in ctx.vtables:
                return ("vptr", x)
            if ctx.in_code(x):
                return ("code", x)
            if ctx.in_data(x):
                return ("gptr", x)
            if looks_float(x):
                return ("fbits", x)
            return ("const", x)
        if v[0] in ("this", "new", "sp"):
            return ("ptrstore", 0)
        if v[0] == "arg":
            return ("argstore", v[1])
        return ("copy", 0)
    if mn in ARITH:
        if mn == "and" and other and other[0] == "i" and other[1] == 0:
            return ("zero", 0)
        if mn in ("cmp", "mov", "or") and other and other[0] == "i":
            x = other[1]
            if looks_float(x):
                return ("fbits", x)
        if mn in ("cmp", "test") and other and other[0] == "i" and other[1] == 0:
            return ("test0", 0)
        if mn in ("cmp", "test") and other and other[0] == "r" and opval(other) == ("imm", 0):
            return ("test0", 0)
        return ("arith", 0)
    if mn.startswith("set"):
        return ("setcc", 0)
    if mn.startswith("cmov"):
        return ("copy", 0)
    return ("other", 0)


def ensure_analysed(funcs, ctx_parts, rebuild, jobs):
    path = os.path.join(CACHE, "infer_fn.pkl")
    st = os.stat(EXE)
    key = (VERSION, st.st_size, int(st.st_mtime), len(funcs),
           os.path.getmtime(os.path.join(ROOT, "data", "class_map.json")))
    if not rebuild and os.path.exists(path):
        d = pickle.load(open(path, "rb"))
        if d.get("key") == key:
            return d["ev"]
    items = sorted(funcs.items())
    chunks = [items[i::jobs * 4] for i in range(jobs * 4)]
    ev = {}
    with ProcessPoolExecutor(jobs) as ex:
        for r in ex.map(_an_chunk, [(c, ctx_parts) for c in chunks]):
            ev.update(r)
    pickle.dump({"key": key, "ev": ev}, open(path, "wb"), protocol=pickle.HIGHEST_PROTOCOL)
    return ev


def _an_chunk(args):
    chunk, parts = args
    ctx = Ctx(*parts)
    out = {}
    for a, ins in chunk:
        try:
            out[a] = analyse_one((a, ins, ctx))[1]
        except Exception as e:                       # keep going; report count
            out[a] = {"error": repr(e)}
    return out


# ------------------------------------------------------------------ per-class aggregation

def member_weight(f, cls):
    if f is None:
        return 0.6
    ev = f.get("class_evidence") or ""
    if f.get("class") == cls:
        if ev == "vtable slot":
            return 1.0
        if ev.startswith("this-edge component"):
            return 0.6
        return 0.9
    if cls in (f.get("slot_classes") or []):
        return 1.0
    return 0.6




def resolve(fe):
    """field evidence -> (type, kind, size, conf, typed, note)"""
    kc = {k: len(v) for k, v in fe["kinds"].items()}     # kind -> distinct instructions
    K = set(kc)
    sizes = {k: len(v) for k, v in fe["sizes"].items()}
    scal = {s: n for s, n in sizes.items() if s}
    size = max(scal) if scal else 4
    nf = len(fe["funcs"])
    w = fe["wmax"]
    ptgt = fe["ptgt"].most_common(1)[0][0] if fe["ptgt"] else None
    note = []
    floatk = K & {"float", "double", "ldouble", "fmtfloat", "fmtdouble"}
    intk = K & {"fint", "arith", "sx", "zx", "setcc", "fmtint", "fmtshort", "fmtchar"}
    ptrk = K & {"ptr", "pobj", "thisarg"}
    # strong evidence, by distinct instructions; the majority decides, a split lowers the confidence
    fsc = sum(kc.get(k, 0) for k in floatk)
    psc = sum(kc.get(k, 0) for k in ptrk)
    isc = sum(kc.get(k, 0) for k in intk if k != "setcc")
    tot = fsc + psc + isc
    top = max(fsc, psc, isc)
    split = (0.6 + 0.4 * top / tot) if tot else 1.0
    if fsc and fsc < top:
        floatk = set()
        note.append("x87 %d too" % fsc)
    if psc and psc < top:
        ptrk = set()
        note.append("deref %d too" % psc)
    if isc and isc < top:
        note.append("int-ops %d too" % isc)
    if "vptr" in K or "vcall0" in K:
        t, kind, base = "vptr", "vptr", 0.95
        size = 4
    elif floatk:
        fl = "double" if K & {"double", "fmtdouble"} else "long double" if "ldouble" in K else "float"
        t, kind, base = fl, "float", 0.95 * split
        size = {"float": 4, "double": 8, "long double": 10}[fl]
        if psc and psc == fsc:
            note.append("deref %d too" % psc)
    elif ptrk:
        t = (ptgt + "*") if ptgt else ("polymorphic*" if "pobj" in K else "void*")
        kind, base = "ptr", 0.9 * split
        size = 4
    elif "fcall" in K:
        t, kind, base, size = "fnptr", "fn", 0.85, 4
    elif intk and isc:
        kind = "int"
        if "fint" in K or K & {"fmtint", "fmtshort", "fmtchar"}:
            base = 0.85 if "fint" in K else 0.75
            t = {2: "short", 4: "int", 8: "__int64"}.get(size, "int")
        elif K & {"sx", "zx"}:
            base = 0.85
            sx, zx = "sx" in K, "zx" in K
            small = min(s for s in scal) if scal else size
            if small < 4 and size <= 2:
                t = {1: "char", 2: "short"}[size]
                if zx and not sx:
                    t = "unsigned " + t
                elif sx and not zx:
                    t = "signed char" if size == 1 else "short"
            else:
                t = {1: "char", 2: "short", 4: "int"}.get(size, "int")
        else:
            base = 0.7 if "arith" in K else 0.5
            t = {1: "char", 2: "short", 4: "int", 8: "__int64"}.get(size, "int")
        if "fbits" in K:
            note.append("float-like constants")
    elif "fbits" in K:
        t, kind, base, size = "float", "float?", 0.55, 4
    elif K & {"gptr", "ptrstore"}:
        t, kind, base, size = "void*", "ptr?", 0.55, 4
    elif "code" in K:
        t, kind, base, size = "fnptr", "fn", 0.6, 4
    elif K <= {"addr"}:
        t, kind, base = "struct/array", "addr", 0.5
        size = 0
    else:
        t = {1: "u8?", 2: "u16?", 4: "u32?", 8: "u64?"}.get(size, "?%d" % size)
        kind, base = "unk", 0.3
    if fe["indexed"]:
        note.append("indexed x%s" % ",".join(str(s) for s in sorted(fe["indexed"])))
    if "addr" in K and kind != "addr":
        note.append("address taken")
    conf = base * w * (1.0 if nf >= 2 else 0.85)
    typed = kind not in ("unk", "addr")
    return t, kind, size, round(conf, 2), typed, note


def build(funcs, ev, ctx, quiet=False):
    cm = CN.class_map(ROOT)
    fm = {int(f["address"], 16): f for f in CN.function_map(ROOT)}
    classes = {c["class"]: c for c in cm}
    vt2cls = {int(c["vtable"], 16): c["class"] for c in cm if c.get("vtable")}

    # ctors: last vtable stored at this+0
    ctor_of, emb_vt = {}, collections.defaultdict(list)
    for a, e in ev.items():
        if not e or "acc" not in e:
            continue
        st0 = sorted((x[3], x[4]) for x in e["acc"] if x[2] == "vptr" and x[0] == 0)
        if st0:
            ctor_of[a] = (vt2cls.get(st0[-1][1]), st0[-1][0])
        for x in e["acc"]:
            if x[2] == "vptr" and x[0] > 0:
                emb_vt[a].append((x[0], vt2cls.get(x[4]), x[4]))

    no_ecx = no_ecx_callees()

    def cls_of(g):
        if g in ctor_of and ctor_of[g][0]:
            return ctor_of[g][0]
        f = fm.get(g)
        return f.get("class") if f else None

    # referenced globals (static-instance bounds)
    gl = set()
    for ins in funcs.values():
        for i in ins:
            for o in i[3]:
                if o[0] == "i" and ctx.in_data(o[1]):
                    gl.add(o[1])
                elif o[0] == "m" and not o[2] and not o[3] and ctx.in_data(o[5] & 0xFFFFFFFF):
                    gl.add(o[5] & 0xFFFFFFFF)
    gl = sorted(gl)
    import bisect

    # sizes
    sizes = collections.defaultdict(list)       # cls -> [(N, site_fn, call_addr, ctor)]
    statics = collections.defaultdict(list)
    stacks = collections.defaultdict(list)
    for a, e in ev.items():
        if not e or "calls" not in e:
            continue
        for (ca, tgt, ecx, argv) in e["calls"]:
            if tgt is None or not ecx:
                continue
            if (ecx[0] == "new" and ecx[2] == 0) or ecx[0] == "newset":
                c = cls_of(tgt)
                for n in ([ecx[1]] if ecx[0] == "new" else sorted({n for n, _ in ecx[1]})):
                    if c:
                        sizes[c].append((n, a, ca, tgt, tgt in ctor_of))
            elif ecx[0] == "imm" and ctx.in_data(ecx[1]):
                c = cls_of(tgt)
                if c:
                    statics[c].append((ecx[1], None, a, tgt))
            elif ecx[0] == "sp" and tgt in ctor_of:
                c = cls_of(tgt)
                if c:
                    stacks[c].append((a, tgt, ecx[1]))

    # static instances: bound = distance to the next global that is itself used as an object (`this`)
    objg = sorted({g for v in statics.values() for (g, _, _, _) in v})
    for c, v in statics.items():
        seen, nv = set(), []
        for (g, _, a, t) in v:
            if g in seen:
                continue
            seen.add(g)
            i = bisect.bisect_right(objg, g)
            nv.append((g, objg[i] - g if i < len(objg) else None, a, t))
        statics[c] = nv

    # members
    members = collections.defaultdict(dict)
    for c in cm:
        for m in c["methods"] + c.get("extra_methods", []):
            a = int(m["address"], 16)
            members[c["class"]][a] = max(members[c["class"]].get(a, 0), member_weight(fm.get(a), c["class"]))
    for a, (c, _) in ctor_of.items():
        if c:
            members[c][a] = 1.0
    # the source's own membership claims (collect.py: methods with an address in views mapped to the class)
    src_classes = set()
    lp = os.path.join(ROOT, "data", "types", "layouts.json")
    if os.path.exists(lp):
        claims = collections.defaultdict(set)
        for X, lc in json.load(open(lp))["classes"].items():
            for m in lc.get("methods", []):
                if m.get("addr") and not m.get("static"):
                    claims[int(m["addr"], 16)].add(X)
        for a, xs in claims.items():
            # a claim by one class, or by the class the body's TU is named after (Source/<module>/<Class>.cpp);
            # never against a vtable-slot / global-object assignment in function_map
            if a not in ev:
                continue
            f = fm.get(a) or {}
            stem = os.path.splitext(os.path.basename(f.get("file") or ""))[0]
            if len(xs) == 1:
                X = next(iter(xs))
            elif stem in xs:
                X = stem
            else:
                continue
            fc = f.get("class")
            strong = (f.get("class_evidence") or "") == "vtable slot" or \
                (f.get("class_evidence") or "").startswith("every call site")
            if fc and fc != X and strong and X not in (f.get("slot_classes") or []):
                continue
            members[X].setdefault(a, 0.7)
            src_classes.add(X)

    # hierarchy from ctors
    base_votes = collections.defaultdict(collections.Counter)
    emb = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))   # cls -> off -> cls
    for a, (X, vaddr) in ctor_of.items():
        if not X or not ev.get(a) or "calls" not in ev[a]:
            continue
        for (ca, tgt, ecx, argv) in ev[a]["calls"]:
            if not ecx or ecx[0] != "this" or tgt is None:
                continue
            Y = ctor_of.get(tgt, (None,))[0]
            if ecx[1] == 0 and Y and Y != X and ca < vaddr:
                base_votes[X][Y] += 1
            elif ecx[1] > 0 and Y:
                emb[X][ecx[1]][Y] += 1
        for off, Y, v in emb_vt[a]:
            if Y:
                emb[X][off][Y + " (vptr store)"] += 1
    bases = {X: v.most_common(1)[0][0] for X, v in base_votes.items()}

    def chain(X):
        seen, out = {X}, []
        while X in bases and bases[X] not in seen:
            X = bases[X]
            seen.add(X)
            out.append(X)
        return out

    # sizeof per class
    sizeof_of = {}
    for X, szl in sizes.items():
        own = collections.Counter(n for (n, s, ca, t, isc) in szl if isc)
        anyc = collections.Counter(n for (n, s, ca, t, isc) in szl)
        if own or anyc:
            sizeof_of[X] = (own or anyc).most_common(1)[0][0]
    derived = collections.defaultdict(set)
    for X in bases:
        for B in chain(X):
            derived[B].add(X)

    # final member sets {fn: (weight, max offset)}: own + bases' (offset 0) + unassigned this+0 callees (one
    # level) + derived classes' methods for offsets below this class's sizeof (they touch inherited fields)
    allm = {}
    for X in set(members) | set(classes):
        mm = {a: (w, None) for a, w in members.get(X, {}).items()}
        for B in chain(X):
            for a, w in members.get(B, {}).items():
                mm.setdefault(a, (w * 0.9, None))
        extra = {}
        for a, (w, _) in mm.items():
            e = ev.get(a)
            if not e or "calls" not in e:
                continue
            for (ca, tgt, ecx, argv) in e["calls"]:
                if tgt and ecx == ("this", 0) and tgt not in mm and tgt in fm and not fm[tgt].get("class") \
                        and tgt not in ctor_of:
                    extra[tgt] = max(extra.get(tgt, 0), w * 0.7)
        for a, w in extra.items():
            mm.setdefault(a, (w, None))
        allm[X] = mm

    pe, base, _, _ = pe_info()
    strcache = {}

    def cstr(addr):
        if addr not in strcache:
            try:
                b = pe.get_data(addr - base, 256)
                b = b[:b.index(0)] if 0 in b else b""
                strcache[addr] = b.decode("latin-1") if b and all(32 <= c < 127 or c in (9, 10, 13) for c in b) \
                    else None
            except Exception:
                strcache[addr] = None
        return strcache[addr]

    def fmt_fields(argv):
        """printf/scanf format argument -> [(value, kind)] for the conversions that take a field."""
        for j, v in enumerate(argv):
            if v and v[0] == "imm" and ctx.in_data(v[1]):
                fs = cstr(v[1])
                if fs and "%" in fs:
                    break
        else:
            return []
        res, k = [], j + 1
        for m in re.finditer(r"%([-+ #0]*)(\*|\d+)?(?:\.(\*|\d+))?(hh|h|l|ll|L|I64)?([diouxXcsfFeEgGpn%])", fs):
            conv, mod = m.group(5), m.group(4) or ""
            if conv == "%":
                continue
            if m.group(2) == "*":
                k += 1
            if m.group(3) == "*":
                k += 1
            if k >= len(argv):
                break
            v = argv[k]
            if v and v[0] == "this":           # scanf-style: the field's address
                kind = {"f": "fmtfloat", "e": "fmtfloat", "g": "fmtfloat", "E": "fmtfloat", "G": "fmtfloat",
                        "F": "fmtfloat"}.get(conv)
                if kind and mod in ("l", "L"):
                    kind = "fmtdouble"
                if conv in "diouxX":
                    kind = "fmtshort" if mod == "h" else "fmtchar" if mod == "hh" else "fmtint"
                if conv == "c":
                    kind = "fmtchar"
                if kind:
                    res.append((v, kind))
                k += 1
            else:                                 # printf-style: the value
                if conv in "fFeEgG":
                    k += 2
                    continue
                if v and v[0] == "fld":
                    if conv in "diouxXc":
                        res.append((v, "fmtint"))
                    elif conv == "s":
                        res.append((v, "ptr"))
                k += 1
        return res

    def put(D, off, kind, sz, fn, w, ia, idx=0, scale=0, aux=None):
        fe = D.get(off)
        if fe is None:
            fe = D[off] = {"kinds": collections.defaultdict(set), "sizes": collections.defaultdict(set), "funcs": set(),
                           "wmax": 0, "indexed": set(), "ptgt": collections.Counter(), "ex": {},
                           "derefs": set(), "via": set()}
        fe["kinds"][kind].add(ia)
        fe["own"] = True
        if kind not in ("addr", "ptr", "pobj", "vcall0", "thisarg"):
            fe["sizes"][sz].add(ia)
        fe["funcs"].add(fn)
        fe["wmax"] = max(fe["wmax"], w)
        if idx:
            fe["indexed"].add(scale)
        if kind in ("ptr", "vcall0", "pobj") and aux is not None:
            fe["derefs"].add(aux)
        fe["ex"].setdefault(kind, (fn, ia))
        return fe

    universe = sorted(set(classes) | set(sizes) | src_classes)
    FF, PP = {}, {}
    for X in universe:
        mm = allm.get(X, {})
        F = FF[X] = {}
        P = PP[X] = collections.defaultdict(dict)        # field off -> pointee disp -> fe
        for a, (w, lim) in mm.items():
            e = ev.get(a)
            if not e or "acc" not in e:
                continue
            top = lim if lim is not None else 0x40001
            for (off, sz, kind, ia, aux, idx, scale) in e["acc"]:
                if 0 <= off < top and off <= 0x40000:
                    put(F, off, kind, sz, a, w, ia, idx, scale, aux)
            for (off, disp, sz, kind, ia, idx) in e.get("pacc", []):
                if 0 <= off < top and off <= 0x40000 and 0 <= disp <= 0x40000:
                    put(P[off], disp, kind, sz, a, w, ia, idx)
            for (ca, tgt, ecx, argv) in e.get("calls", []):
                if tgt is None or len(argv) < 4:
                    continue
                ge = ev.get(tgt) or {}
                if tgt in no_ecx:
                    pass                                # C-linkage CRT callee: ecx is stale
                elif ecx and ecx[0] == "fld" and 0 <= ecx[1] < top and ecx[1] <= 0x40000:
                    D = cls_of(tgt)
                    fe = put(F, ecx[1], "thisarg", 4, a, w, ca)
                    if D:
                        fe["ptgt"][D] += 1
                    for (off, sz, kind, ia, aux, idx, scale) in ge.get("acc", []):
                        if 0 <= off <= 0x40000:
                            put(P[ecx[1]], off, kind, sz, tgt, w * 0.6, ia, idx, scale)
                elif ecx and ecx[0] == "this" and ecx[1] > 0 and lim is None:
                    D = cls_of(tgt)
                    if D and D != X:
                        emb[X][ecx[1]][D + " (method on this+k)"] += 1
                for (fo, fk) in fmt_fields(argv):
                    if fo[0] == "this" and 0 <= fo[1] < top and fo[1] <= 0x40000:
                        put(F, fo[1], fk, {"fmtdouble": 8, "fmtshort": 2, "fmtchar": 1}.get(fk, 4), a, w, ca)
                    elif fo[0] == "fld" and 0 <= fo[1] < top and fo[1] <= 0x40000:
                        put(F, fo[1], fk, 4, a, w, ca)
                for j, v in enumerate(argv[:4]):
                    if not v:
                        continue
                    if v[0] == "this" and v[1] >= 0:
                        for (i, disp, sz, kind, ia, idx) in ge.get("aacc", []):
                            if i == j + 1 and 0 <= v[1] + disp < top and v[1] + disp <= 0x40000:
                                put(F, v[1] + disp, kind, sz, tgt, w * 0.6, ia, idx)
                    elif v[0] == "fld" and 0 <= v[1] < top and v[1] <= 0x40000:
                        for (i, disp, sz, kind, ia, idx) in ge.get("aacc", []):
                            if i == j + 1 and 0 <= disp <= 0x40000:
                                put(P[v[1]], disp, kind, sz, tgt, w * 0.6, ia, idx)

    def merge_fe(Dd, off, fe, factor, via):
        t = Dd.get(off)
        if t is None:
            t = Dd[off] = {"kinds": collections.defaultdict(set), "sizes": collections.defaultdict(set), "funcs": set(),
                           "wmax": 0, "indexed": set(), "ptgt": collections.Counter(), "ex": {},
                           "derefs": set(), "via": set()}
        for k, v in fe["kinds"].items():
            t["kinds"][k] |= v
        for k, v in fe["sizes"].items():
            t["sizes"][k] |= v
        t["funcs"] |= fe["funcs"]
        t["wmax"] = max(t["wmax"], fe["wmax"] * factor)
        t["indexed"] |= fe["indexed"]
        t["ptgt"].update(fe["ptgt"])
        t["derefs"] |= fe["derefs"]
        for k, v in fe["ex"].items():
            t["ex"].setdefault(k, v)
        if via:
            t["via"].add(via)
        elif fe.get("own"):
            t["own"] = True

    # inherited fields: a derived class's accesses to an offset of its base (below the base's sizeof, or an
    # offset the base's own methods touch) are evidence for the base field; then every class in the
    # hierarchy sees its bases' merged fields
    own = {X: {o: dict(fe, kinds=collections.defaultdict(set, {k: set(v) for k, v in fe["kinds"].items()}),
                       sizes=collections.defaultdict(set, {k: set(v) for k, v in fe["sizes"].items()}),
                       funcs=set(fe["funcs"]), ex=dict(fe["ex"]), ptgt=collections.Counter(fe["ptgt"]),
                       derefs=set(fe["derefs"]), indexed=set(fe["indexed"]), via=set(fe["via"]))
               for o, fe in FF[X].items()} for X in universe}
    for B in universe:
        if not derived.get(B):
            continue
        lim = sizeof_of.get(B)
        mine = set(own[B])
        for D in derived[B]:
            if D not in own:
                continue
            for off, fe in own[D].items():
                if (lim is not None and off < lim) or (lim is None and off in mine):
                    merge_fe(FF[B], off, fe, 0.8, "subclass " + D)
    for X in universe:
        for B in chain(X):
            if B not in FF:
                continue
            for off, fe in FF[B].items():
                if off not in own[X] or not (fe["funcs"] <= own[X][off]["funcs"]):
                    merge_fe(FF[X], off, fe, 1.0, None)

    # pointee evidence -> the pointer's target class (dominant `this` target of the field), below its sizeof
    for X in universe:
        for off, pd in PP[X].items():
            fe0 = FF[X].get(off)
            if not fe0 or not fe0["ptgt"]:
                continue
            D, n = fe0["ptgt"].most_common(1)[0]
            if D == X or D not in FF or n < 0.6 * sum(fe0["ptgt"].values()):
                continue
            lim = sizeof_of.get(D)
            if lim is None and derived.get(D):
                continue                                   # a base: the pointee may be a subclass
            for d, pe_ in pd.items():
                if lim is not None and d >= lim:
                    continue
                pe2 = dict(pe_, kinds={k: v for k, v in pe_["kinds"].items() if k != "thisarg"},
                           ptgt=collections.Counter())
                merge_fe(FF[D], d, pe2, 0.6, "pointer %s+0x%X" % (X, off))

    out = {}
    for X in universe:
        mm = allm.get(X, {})
        F, P = FF[X], PP[X]
        fields = []
        for off in sorted(F):
            fe = F[off]
            t, kind, size, conf, typed, note = resolve(fe)
            fields.append({"off": off, "size": size, "type": t, "kind": kind, "conf": conf, "typed": typed,
                           "evidence": {k: len(v) for k, v in fe["kinds"].items()},
                           "sizes": {str(k): len(v) for k, v in fe["sizes"].items()},
                           "nfuncs": len(fe["funcs"]), "funcs": ["0x%X" % x for x in sorted(fe["funcs"])[:6]],
                           "examples": {k: ["0x%X" % v[0], "0x%X" % v[1]] for k, v in fe["ex"].items()},
                           "ptr_targets": dict(fe["ptgt"]), "note": note + (
                               ["only via " + ", ".join(sorted(fe["via"])[:3])] if fe["via"] and not fe.get("own") else []),
                           "deref_offs": sorted(x for x in fe["derefs"] if x is not None and x >= 0)[:12]})
            if off in P and kind in ("ptr", "unk", "ptr?"):
                pl = []
                for d in sorted(P[off]):
                    pt, pk, ps, pc, ptyped, pn = resolve(P[off][d])
                    if ptyped:
                        pl.append({"off": d, "size": ps, "type": pt, "kind": pk, "conf": pc,
                                   "nfuncs": len(P[off][d]["funcs"]),
                                   "examples": {k: ["0x%X" % v[0], "0x%X" % v[1]]
                                                for k, v in list(P[off][d]["ex"].items())[:3]}})
                fields[-1]["pointee"] = pl
        szl = sizes.get(X, [])
        own = collections.Counter(n for (n, s, ca, t, isc) in szl if isc)
        anyc = collections.Counter(n for (n, s, ca, t, isc) in szl)
        sizeof = (own or anyc).most_common(1)[0][0] if (own or anyc) else None
        st = statics.get(X, [])
        bound = min((b for (_, b, _, _) in st if b), default=None)
        if sizeof is None and st and bound:
            sizeof_src = "static bound"
        else:
            sizeof_src = "new" if sizeof else None
        fend = max((f["off"] + max(f["size"], 1) for f in fields if f["kind"] != "addr"), default=0)
        cov = None
        if sizeof:
            covered = set()
            for f in fields:
                if f["kind"] == "addr":
                    continue
                for b in range(f["off"], min(f["off"] + max(f["size"], 1), sizeof)):
                    covered.add(b)
            cov = round(len(covered) / sizeof, 3)
        c0 = classes.get(X, {})
        out[X] = {
            "class": X, "kind": c0.get("kind") or "source", "vtable": c0.get("vtable"),
            "sizeof": sizeof, "sizeof_src": sizeof_src,
            "sizes_seen": {str(k): v for k, v in anyc.items()},
            "size_sites": [{"n": n, "site": "0x%X" % s, "call": "0x%X" % ca, "ctor": "0x%X" % t, "is_ctor": isc}
                           for (n, s, ca, t, isc) in szl[:12]],
            "static": [{"addr": "0x%X" % g, "bound": b, "site": "0x%X" % s, "ctor": "0x%X" % t}
                       for (g, b, s, t) in st[:8]],
            "static_bound": bound,
            "stack_instances": len(stacks.get(X, [])),
            "base": bases.get(X), "base_chain": chain(X),
            "embedded": {"0x%X" % k: dict(v) for k, v in sorted(emb.get(X, {}).items())},
            "ctors": ["0x%X" % a for a, (c, _) in sorted(ctor_of.items()) if c == X][:12],
            "members": len(mm), "fields": fields, "field_end": fend, "coverage": cov,
            "size_conflict": len(own or anyc) > 1,
            "fields_past_sizeof": bool(sizeof and fend > sizeof),
        }
    return out, fm, classes


# ------------------------------------------------------------------ names + source comparison

def _collect_mod():
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import collect
    return collect


def src_kind(ct, col):
    ct = ct.strip()
    k = col.kind_of(ct)
    if k == "arr":
        el = ct[:ct.index("[")].strip()
        return col.kind_of(el)
    return k


def arr_dims(ct):
    n = 1
    for d in re.findall(r"\[(\d+)\]", ct):
        n *= int(d)
    return n


def flatten(V, key, base_off, col, depth=0, path=""):
    """authoritative header view -> leaves [(off, size, elem_size, kind, name, ctype, pad)] incl. bases/records."""
    v = V.get(key)
    if v is None or depth > 6:
        return []
    out = []
    if v.get("polymorphic") and not v.get("bases"):
        out.append((base_off, 4, 4, "vptr", path + "<vptr>", "vptr", False))
    for b in v.get("bases", []):
        out += flatten(V, b.get("key"), base_off + (b.get("off") or 0), col, depth + 1, path)
    for f in v.get("fields", []):
        ct, off, size = f["ctype"], base_off + (f["off"] or 0), f["size"] or 0
        name = path + f["name"]
        if f.get("rec") and not f.get("ptr"):
            n = arr_dims(ct) if "[" in ct else 1
            es = size // n if n else size
            sub = []
            for i in range(min(n, 64)):
                sub += flatten(V, f["rec"], off + i * es, col, depth + 1, name + ("[%d]." % i if n > 1 else "."))
            if not sub or n > 64:
                out.append((off, size, es, "rec", name, ct, False))
            out += sub
            continue
        if "[" in ct:
            n = arr_dims(ct)
            es = size // n if n else size
            out.append((off, size, es, src_kind(ct, col), name, ct, col.is_pad(f)))
        else:
            out.append((off, size, size, src_kind(ct, col), name, ct, col.is_pad(f)))
    return out


def merged_leaves(lc, col):
    out = []
    for f in lc.get("fields", []):
        ct = f["ctype"]
        n = arr_dims(ct) if "[" in ct else 1
        sz = f["size"] or 0
        es = sz // n if n else sz
        out.append((f["off"], sz, es, src_kind(ct, col), f["name"], ct, False))
    return out


def find_leaf(leaves, off):
    best = None
    for L in leaves:
        if L[0] <= off < L[0] + max(L[1], 1):
            if best is None or L[1] < best[1] or (L[1] == best[1] and L[3] != "rec"):
                best = L
    return best


FLOAT_EV = {"float", "double", "ldouble", "fmtfloat", "fmtdouble"}
INT_EV = {"fint", "sx", "zx", "fmtint", "fmtshort", "fmtchar"}
PTR_EV = {"ptr", "pobj", "thisarg", "vcall0", "vptr"}


def compare(fields, leaves, hsize, cls, where):
    """-> list of disagreements"""
    out = []
    for f in fields:
        if f["kind"] == "addr":
            continue
        ev = f["evidence"]
        K = set(ev)
        off = f["off"]
        has_f = bool(K & FLOAT_EV)
        has_fb = "fbits" in K
        has_i = bool(K & INT_EV) or ev.get("arith", 0) > 0
        has_p = bool(K & PTR_EV)
        L = find_leaf(leaves, off)
        base = {"class": cls, "off": off, "itype": f["type"], "isize": f["size"], "conf": f["conf"],
                "evidence": ev, "example": next(iter(f["examples"].values()), None), "where": where}
        if L is None or L[6]:
            if hsize is not None and off >= hsize:
                if f["typed"]:
                    out.append(dict(base, kind="beyond-sizeof", sev="medium", hname=None, hctype=None))
            elif f["typed"]:
                out.append(dict(base, kind="in-pad" if L else "undeclared", sev="info",
                                hname=L[4] if L else None, hctype=L[5] if L else None))
            continue
        lo, lsize, es, hk, hname, hct, _ = L
        rel = (off - lo) % es if es else 0
        base.update(hname=hname, hctype=hct)
        if hk in ("rec",):
            continue
        if hk == "vptr":
            if f["kind"] == "float":
                out.append(dict(base, kind="float-vs-vptr", sev="high"))
            continue
        if f["kind"] == "vptr":
            if hk == "float":
                out.append(dict(base, kind="vptr-vs-float", sev="high"))
            elif hk == "int":
                out.append(dict(base, kind="vptr-vs-int", sev="low"))
            continue
        fk = f["kind"]
        if rel == 0:
            if fk == "float" and hk in ("int", "ptr"):
                out.append(dict(base, kind="float-vs-" + hk, sev="high"))
            elif hk in ("float", "double") and fk == "int" and not has_f and not has_fb:
                out.append(dict(base, kind="int-vs-float", sev="high"))
            elif hk in ("float", "double") and fk == "ptr" and not has_f:
                out.append(dict(base, kind="ptr-vs-float", sev="high"))
            elif hk == "int" and fk == "ptr" and es == 4:
                out.append(dict(base, kind="ptr-vs-int", sev="low"))
            elif hk == "ptr" and fk == "int" and ev.get("arith", 0) > 0 and not has_p:
                out.append(dict(base, kind="int-vs-ptr", sev="low"))
        scal = [int(x) for x in f["sizes"]]
        if scal and hk not in ("rec",):
            mx = max(scal)
            if rel + mx > es and not (hk == "int" and es == 1 and "[" in hct):
                out.append(dict(base, kind="size-wider", sev="medium" if f["typed"] and f["conf"] >= 0.5
                                else "low"))
            elif rel == 0 and mx < es and es in (2, 4) and "[" not in hct and hk == "int" and \
                    not (K & ({"ptr", "pobj", "thisarg"} | FLOAT_EV)):
                out.append(dict(base, kind="size-narrower", sev="low"))
    return out


SEV = {"high": 0, "medium": 1, "low": 2, "info": 3}

VALIDATION = [  # fields fixed by the 2026-12-18 conflict pass (git log --grep "types: C_" after 12:30)
    ("C_tpnl_obj", [0x874, 0x87C, 0x88C, 0x898, 0x89C, 0x90C, 0x910, 0x960], "float", "0e12799d"),
    ("C_vt61C524", [0x4C, 0x50], "float", "bb6a6545"),
    ("C_global_66451C", [0x10F0, 0x10F4], "float", "1a6b4816"),
    ("C_TRIBE_Screen_Options", [0x834], "byte", "7043d6ef"),
    ("C_vt61D320", [0x5C, 0x60, 0x64], "float", "aa663d2d"),
    ("C_vt628368", [0x2C], "float", "fccc2178"),
    ("C_vt629C38", [0x194, 0x198, 0x19C], "float", "4e1e5934"),
    ("C_vt62B5A0", [0x1064], "float", "104e8a0b"),
    ("C_vt629294", [0x48], "float", "cbcab4a6"),
    ("C_vt620A64", [0x360, 0x364, 0x39C], "float", "8ca166cb"),
    ("M401930", [0x134], "float", "ea6cc2be"),
    ("C_vt61DF78", [0x9CC, 0x108C], "float", "9f9e6700"),
    ("C_cluster_525610", [0x64, 0x68, 0x6C], "float", "695ffe7d"),
    ("C_vt62D238", [0x98, 0x9C], "float", "2185c76f"),
    ("C_vt627094", [0x30], "float", "8fe428ac (unit hp; C_vt627094 is the unit base)"),
    ("C_vt627094", [0x38, 0x3C, 0x40], "float", "7c55aefc (unit x/y/z)"),
    ("C_vt620A64", [0x64, 0x68, 0x6C], "float", "65195307 (Three46 vector at +0x64)"),
    ("C_vt621A28", [0xB8], "float", "a81ec911"),
]
HEADER_RIGHT = [  # judged "header already right" by the same pass: the tool must not flag them high
    ("C_vt61C800", [0x20], "float (bits compared with 0xBF800000 in 0x403A20)"),
    ("C_cluster_469570", [0x3C, 0x40], "zero stores through a shared int register"),
    ("C_vt6213C0", [0x8E98], "zero stores through a shared int register"),
    ("C_vt61DF78", [0x924], "int-param setter"),
    ("C_vt620A64", [0xB0], "int-param setter"),
    ("C_vt6288B8", [0x2C], "int zero stores"),
    ("C_vt628E24", [0x2C], "int zero stores"),
    ("C_vt61FD48", [0x89C], "byte read of an int"),
]


def ev_str(ev):
    lab = {"float": "x87", "double": "x87.d", "fint": "fild", "sx": "movsx", "zx": "movzx", "arith": "alu",
           "load": "ld", "copy": "st", "zero": "st0", "ptr": "deref", "pobj": "vcall", "vcall0": "vtcall",
           "thisarg": "ecx", "fcall": "call", "vptr": "vtbl", "addr": "lea", "argstore": "st-arg",
           "fbits": "fconst", "test0": "test0", "fmtfloat": "fmt%f", "fmtint": "fmt%d", "const": "st-imm",
           "gptr": "st-gptr", "ptrstore": "st-ptr", "push": "push", "setcc": "setcc", "code": "st-code"}
    return ", ".join("%s %d" % (lab.get(k, k), v) for k, v in sorted(ev.items(), key=lambda x: -x[1]))


def write_outputs(out, fm, classes, ev, errs, docs=True):
    col = _collect_mod()
    lp = os.path.join(ROOT, "data", "types", "layouts.json")
    L = json.load(open(lp)) if os.path.exists(lp) else {"classes": {}, "views": {}}
    LC, V = L["classes"], L["views"]
    # names
    for X, c in out.items():
        lc = LC.get(X)
        names = {}
        if lc:
            for f in lc["fields"]:
                cnt = collections.Counter()
                for cand in f.get("candidates", []):
                    if cand["name"] == "<cast>" or col.PLACEHOLDER.match(cand["name"]):
                        continue
                    if any(V.get(vk, {}).get("confidence", 0) >= 0.8 for vk in cand.get("views", [])):
                        cnt[cand["name"]] += cand.get("tus", 1)
                if cnt:
                    names[f["off"]] = cnt.most_common(1)[0][0]
        for f in c["fields"]:
            f["name"] = names.get(f["off"])
    # comparison
    dis_h, dis_m, untouched = [], [], {}
    hdr_size = {}
    for X, c in out.items():
        lc = LC.get(X)
        if not lc:
            continue
        auth = lc.get("authoritative")
        if auth and auth["key"] in V:
            leaves = flatten(V, auth["key"], 0, col)
            hs = V[auth["key"]].get("size")
            hdr_size[X] = (hs, auth["file"])
            dis_h += compare(c["fields"], leaves, hs, X, auth["file"])
            used = {f["off"] for f in c["fields"]}
            ut = [l for l in leaves if not l[6] and l[3] != "rec" and l[1] <= 16
                  and not any(l[0] <= u < l[0] + l[1] for u in used)]
            untouched[X] = (len(ut), sum(1 for l in ut if l[3] == "ptr"))
            if hs and c["sizeof"] and hs != c["sizeof"]:
                dis_h.append({"class": X, "off": None, "kind": "sizeof", "sev": "medium", "conf": 0.9,
                              "itype": "sizeof 0x%X" % c["sizeof"], "isize": c["sizeof"], "hname": None,
                              "hctype": "sizeof 0x%X" % hs, "evidence": c["sizes_seen"],
                              "example": [c["size_sites"][0]["site"], c["size_sites"][0]["call"]]
                              if c["size_sites"] else None, "where": auth["file"]})
        dis_m += compare(c["fields"], merged_leaves(lc, col), lc.get("size"), X, "merged views")
    for d in dis_h + dis_m:
        d["rank"] = (SEV[d["sev"]], -d["conf"])
    dis_h.sort(key=lambda d: (d["rank"], d["class"], d["off"] or 0))
    dis_m.sort(key=lambda d: (d["rank"], d["class"], d["off"] or 0))

    # validation
    def vcheck(X, off):
        c = out.get(X)
        f = next((f for f in c["fields"] if f["off"] == off), None) if c else None
        dh = [d for d in dis_h if d["class"] == X and d["off"] == off]
        return c, f, dh
    vrows, vok = [], 0
    for X, offs, exp, why in VALIDATION:
        X = CN.R(X)
        for off in offs:
            c, f, dh = vcheck(X, off)
            if f is None:
                res = "not inferred (no access through this)" if c else "class not inferred"
                ok = None
            else:
                good = (exp == "float" and f["kind"] in ("float", "float?")) or \
                       (exp == "byte" and f["size"] == 1)
                bad_dis = [d for d in dh if d["sev"] in ("high", "medium")]
                ok = good and not bad_dis
                res = "%s (%s)%s" % (f["type"], f["conf"], ("; flagged " + ",".join(d["kind"] for d in bad_dis))
                                     if bad_dis else "")
            vok += 1 if ok else 0
            vrows.append((X, off, exp, res, ok, why, f))
    hrrows = []
    for X, offs, why in HEADER_RIGHT:
        X = CN.R(X)
        for off in offs:
            c, f, dh = vcheck(X, off)
            hi = [d for d in dh if d["sev"] == "high"]
            hrrows.append((X, off, why, f, dh, not hi))

    db = {"generated_by": "Scripts/types/infer.py", "exe_functions": len(ev), "analysis_errors": errs,
          "classes": out,
          "disagreements_header": [{k: v for k, v in d.items() if k != "rank"} for d in dis_h],
          "disagreements_merged": [{k: v for k, v in d.items() if k != "rank"} for d in dis_m]}
    os.makedirs(os.path.join(ROOT, "data", "types"), exist_ok=True)
    json.dump(db, open(os.path.join(ROOT, "data", "types", "inferred.json"), "w"), separators=(",", ":"),
              sort_keys=True)
    st = stats(out)
    print("classes %(classes)d, with fields %(with_fields)d, sizeof known %(sized)d, fields %(fields)d "
          "(typed %(typed)d), byte coverage %(cov).1f%%; header disagreements %(nh)d, merged %(nm)d; "
          "(<= 4 KB classes %(cov_small).1f%%, median %(cov_median).0f%%); validation %(vok)d/%(vn)d" % dict(st, nh=len(dis_h), nm=len(dis_m), vok=vok, vn=len(vrows)))
    if docs:
        write_layout_doc(out, fm, st)
        write_vs_doc(out, dis_h, dis_m, vrows, vok, hrrows, untouched, hdr_size, st)


def stats(out):
    st = {"classes": len(out), "with_fields": sum(1 for c in out.values() if c["fields"]),
          "sized": sum(1 for c in out.values() if c["sizeof"]),
          "size_conflict": sum(1 for c in out.values() if c["size_conflict"]),
          "fields": sum(len(c["fields"]) for c in out.values()),
          "typed": sum(1 for c in out.values() for f in c["fields"] if f["typed"]),
          "with_base": sum(1 for c in out.values() if c["base"]),
          "past": sum(1 for c in out.values() if c["fields_past_sizeof"]),
          "static": sum(1 for c in out.values() if c["static"]),
          "stack": sum(1 for c in out.values() if c["stack_instances"])}
    tot = cov = 0
    for c in out.values():
        if c["sizeof"] and c["coverage"] is not None:
            tot += c["sizeof"]
            cov += c["coverage"] * c["sizeof"]
    st["cov"] = 100.0 * cov / tot if tot else 0
    small = [c for c in out.values() if c["sizeof"] and c["coverage"] is not None and c["sizeof"] <= 0x1000]
    st["cov_small"] = 100.0 * sum(c["coverage"] * c["sizeof"] for c in small) / max(1, sum(c["sizeof"] for c in small))
    st["n_small"] = len(small)
    covs = sorted(c["coverage"] for c in out.values() if c["sizeof"] and c["coverage"] is not None)
    st["cov_median"] = 100.0 * covs[len(covs) // 2] if covs else 0
    st["sized_bytes"] = tot
    st["kinds"] = collections.Counter(f["kind"] for c in out.values() for f in c["fields"])
    st["conf_hi"] = sum(1 for c in out.values() for f in c["fields"] if f["conf"] >= 0.8)
    return st


def write_layout_doc(out, fm, st):
    wip = collections.Counter(f["class"] for f in fm.values() if f.get("state") == "wip" and f.get("class"))
    by_wip = [X for X, n in wip.most_common() if X in out][:15]
    by_m = [X for X in sorted(out, key=lambda x: -out[x]["members"]) if X not in by_wip][:15]
    L = []
    w = L.append
    w("# Inferred class layouts (from the binary)\n")
    w("Generated by `Scripts/types/infer.py` from the original executable (AOE_BIN) and "
      "data/class_map.json / data/function_map.json; names from collect.py's views mapped >= 0.8. "
      "Machine-readable: `data/types/inferred.json` (git-ignored, rebuilt in seconds). "
      "Comparison with our headers: docs/inferred_vs_source.md. How it works: docs/type_consolidation.md.\n")
    w("## Summary\n")
    w("| | |\n|---|---|")
    w("| classes analysed (class_map + source-only classes with methods) | %d |" % st["classes"])
    w("| classes with >= 1 field access | %d |" % st["with_fields"])
    w("| sizeof known (allocation site + ctor) | %d (%d with more than one size) |" % (st["sized"], st["size_conflict"]))
    w("| classes with static instances (upper bound on sizeof) / stack instances | %d / %d |" % (
        st["static"], st["stack"]))
    w("| base class found (ctor calls a ctor on this+0 before its own vtable store) | %d |" % st["with_base"])
    w("| fields inferred / typed / confidence >= 0.8 | %d / %d / %d |" % (st["fields"], st["typed"], st["conf_hi"]))
    w("| field kinds | %s |" % ", ".join("%s %d" % kv for kv in st["kinds"].most_common()))
    w("| bytes of sized classes covered by an accessed field | %.1f%% of %d (classes <= 4 KB: %.1f%% over %d "
      "classes; median class %.0f%%; the big ones are mostly arrays/buffers) |" % (
          st["cov"], st["sized_bytes"], st["cov_small"], st["n_small"], st["cov_median"]))
    w("| classes with fields past the inferred sizeof (subclass methods mixed in) | %d |\n" % st["past"])
    w("Evidence labels: x87 = fld/fst/fadd/fcom on the field (float), fild = x87 integer op, movsx/movzx, "
      "alu = arithmetic/compare with a non-zero operand, test0 = compare with 0, ld/st = plain mov, st0 = zero "
      "store, st-imm/st-gptr/st-code/st-ptr/st-arg = store of a constant / global address / code address / "
      "this-like pointer / incoming argument, fconst = compare or store of a float bit pattern, deref = the loaded "
      "value is dereferenced (pointer), vcall = a virtual call through the pointee, vtcall = called through "
      "(vtable pointer), vtbl = vtable address stored, ecx = the loaded value is passed as `this` to a method "
      "(pointer target), lea = address taken (embedded record/array), fmt%f/fmt%d = passed to a printf/scanf "
      "format conversion. Confidence = kind strength x class-membership weight (vtable slot 1.0, source / "
      "this-edge cluster 0.6-0.7, callee one level 0.7) x 0.85 when only one function shows it.\n")
    w("## Per class\n")
    w("Top %d classes by WIP functions, then top %d by member functions. Untyped fields (only copies / zero "
      "stores) show as `u32?`; `struct/array` = only its address is taken.\n" % (len(by_wip), len(by_m)))
    for X in by_wip + by_m:
        c = out[X]
        w("### %s\n" % X)
        info = []
        info.append("WIP functions: %d; members analysed: %d" % (wip.get(X, 0), c["members"]))
        if c["vtable"]:
            info.append("vtable %s" % c["vtable"])
        info.append("sizeof %s" % ("0x%X (%s)" % (c["sizeof"], ", ".join(
            "0x%X x%d" % (int(k), v) for k, v in c["sizes_seen"].items())) if c["sizeof"] else "unknown"))
        if c["static"]:
            info.append("static instance %s (sizeof <= 0x%X: next global used as an object)" % (
                c["static"][0]["addr"], c["static_bound"]) if c["static_bound"] else
                "static instance %s" % c["static"][0]["addr"])
        if c["base_chain"]:
            info.append("bases " + " <- ".join(c["base_chain"]))
        if c["embedded"]:
            info.append("embedded/sub-objects " + "; ".join(
                "%s: %s" % (k, ", ".join(v)) for k, v in list(c["embedded"].items())[:8]))
        if c["coverage"] is not None:
            info.append("byte coverage %.0f%%" % (100 * c["coverage"]))
        if c["fields_past_sizeof"]:
            info.append("**fields past sizeof** (max field end 0x%X)" % c["field_end"])
        w("- " + "\n- ".join(info) + "\n")
        w("| off | size | type | name | conf | evidence | funcs |")
        w("|---|---|---|---|---|---|---|")
        rows = c["fields"]
        cap = 120
        for f in rows[:cap]:
            note = (" (" + "; ".join(f["note"]) + ")") if f["note"] else ""
            pt = ""
            if f.get("pointee"):
                pt = " -> {" + ", ".join("+0x%X %s" % (p["off"], p["type"]) for p in f["pointee"][:6]) + \
                     (", ..." if len(f["pointee"]) > 6 else "") + "}"
            w("| 0x%X | %d | %s%s | %s | %.2f | %s | %d: %s |" % (
                f["off"], f["size"], f["type"], note + pt, f["name"] or "", f["conf"], ev_str(f["evidence"]),
                f["nfuncs"], " ".join(f["funcs"][:3])))
        if len(rows) > cap:
            w("\n(%d more fields in data/types/inferred.json)" % (len(rows) - cap))
        w("")
    w("## Blind spots\n")
    w("- `this` only from ecx at entry (thiscall). Static helpers that take the object as a stack argument are "
      "followed one level from the class's own methods (their argument accesses are attributed); other "
      "callers are not.\n"
      "- Pointer typing is one level: a field loaded and used as `this` for a method of class D (D from "
      "function_map / the ctor's vtable). Virtual calls through a field only say \"polymorphic*\"; a pointer only "
      "passed on as an argument stays `void*`. Pointee shapes (accesses through the loaded pointer) are listed "
      "with the field.\n"
      "- Arrays: an indexed access `[this+reg*s+off]` marks off as an array start with element size s; its extent "
      "is not inferred. Loops that walk a pointer through an array lose `this` (must-dataflow), so later elements "
      "show as gaps.\n"
      "- Copies (`mov`) and zero stores do not type a field; a float field that is only copied stays `u32?`. "
      "memcpy/rep movs block copies and memset are invisible.\n"
      "- Membership is class_map's (vtable slots are solid, this-edge clusters are weak) plus the source's own "
      "method placement (weight 0.7). A wrongly placed method pulls its accesses into the wrong class; "
      "inherited slot methods contribute base fields to every derived class (by design).\n"
      "- sizeof comes only from `operator new`/`malloc`/`calloc` with a constant size that flows into a ctor "
      "(or a method) through registers/stack slots; array new, sizes computed at run time, objects built "
      "in place inside another object (embedded) and classes only ever constructed on the stack have no sizeof. "
      "Static instances give an upper bound (distance to the next referenced global).\n"
      "- Bases: only a ctor calling another class's ctor on this+0 before its own vtable store (no inlined "
      "base ctors). Abstract bases whose ctor is always inlined are missed.\n"
      "- Jump tables are followed; other computed jumps and code only reached through them are not.\n"
      "- No DAT-format names (openage/genieutils are not in refs/); engine debug strings are not mapped to "
      "fields.\n")
    open(os.path.join(ROOT, "docs", "inferred_layouts.md"), "w").write("\n".join(L) + "\n")


def write_vs_doc(out, dis_h, dis_m, vrows, vok, hrrows, untouched, hdr_size, st):
    L = []
    w = L.append
    w("# Inferred layouts vs our source\n")
    w("Generated by `Scripts/types/infer.py`: the binary-inferred layouts (docs/inferred_layouts.md) against "
      "(a) the authoritative shared header of each class (flattened: bases, embedded records, array elements) "
      "and (b) collect.py's merged views (data/types/layouts.json). Ranked by severity, then confidence.\n")
    w("Kinds: `float-vs-int`/`float-vs-ptr` = x87 float ops (or a %f conversion) on a field the header declares "
      "int/pointer; `int-vs-float` = integer-only use (alu/movsx/fild, no x87, no float-like constants) of a "
      "header float; `ptr-vs-float`; `ptr-vs-int` = dereferenced/used as `this` but declared int (low: many "
      "views use int for pointers); `int-vs-ptr` = header pointer with only integer arithmetic; `size-wider` = "
      "an access wider than the declared field/element; `size-narrower` = a declared int only ever accessed as "
      "byte/short; `beyond-sizeof` = a typed access past the header's sizeof; `undeclared`/`in-pad` = typed "
      "access where the header has no field or only padding; `sizeof` = header sizeof vs allocation size.\n")
    w("## Summary\n")
    for title, ds in (("Authoritative headers", dis_h), ("Merged views (layouts.json)", dis_m)):
        cnt = collections.Counter((d["kind"], d["sev"]) for d in ds)
        ncls = len({d["class"] for d in ds if d["sev"] in ("high", "medium")})
        w("**%s**: %d disagreements in %d classes (high/medium). By kind: %s\n" % (
            title, len(ds), ncls, ", ".join("%s (%s) %d" % (k, s, n) for (k, s), n in
                                            sorted(cnt.items(), key=lambda x: (SEV[x[0][1]], -x[1])))))
    w("Header fields the binary never touches (scalars <= 16 bytes, not pads): %d in %d headers, %d of them "
      "pointers (fine; the gate is the matcher).\n" % (
          sum(v[0] for v in untouched.values()), sum(1 for v in untouched.values() if v[0]),
          sum(v[1] for v in untouched.values())))
    w("## Validation: the 41 fields fixed by the 2026-12-18 conflict pass\n")
    w("Expected: the inference types them like the fixed source and raises no high/medium disagreement "
      "against the header now. **%d/%d agree.**\n" % (vok, len(vrows)))
    w("| class | off | expected | inferred (conf) | ok | fix |")
    w("|---|---|---|---|---|---|")
    for X, off, exp, res, ok, why, f in vrows:
        w("| %s | 0x%X | %s | %s | %s | %s |" % (X, off, exp, res, {True: "yes", False: "**no**", None: "n/a"}[ok],
                                                why))
    w("\nFields judged \"header already right\" by the same pass (must not come out high):\n")
    w("| class | off | why | inferred | flags | ok |")
    w("|---|---|---|---|---|---|")
    for X, off, why, f, dh, ok in hrrows:
        w("| %s | 0x%X | %s | %s | %s | %s |" % (X, off, why, ("%s (%s; %s)" % (f["type"], f["conf"], ev_str(
            f["evidence"]))) if f else "not inferred", ", ".join("%s/%s" % (d["kind"], d["sev"]) for d in dh) or "-",
            "yes" if ok else "**no**"))
    w("")

    def table(ds, cap, header_col=True):
        w("| sev | class | off | inferred (conf) | declared | evidence | example (fn, insn) |")
        w("|---|---|---|---|---|---|---|")
        for d in ds[:cap]:
            w("| %s | %s | %s | %s (%.2f) | %s | %s | %s |" % (
                d["sev"], d["class"], ("0x%X" % d["off"]) if d["off"] is not None else "-",
                d["itype"] + ("" if d["off"] is None else " /%d" % d["isize"]), d["conf"],
                ("%s `%s`" % (d["hname"], d["hctype"])) if d["hname"] else (d["hctype"] or "-"),
                ev_str(d["evidence"]) if isinstance(d["evidence"], dict) and d["off"] is not None else
                json.dumps(d["evidence"]),
                " ".join(d["example"]) if d["example"] else "-"))
        if len(ds) > cap:
            w("\n(%d more in data/types/inferred.json `disagreements_*`)\n" % (len(ds) - cap))
        w("")
    w("## Headers: type disagreements (high/medium)\n")
    table([d for d in dis_h if d["sev"] in ("high", "medium") and d["kind"] not in ("sizeof", "beyond-sizeof")], 150)
    w("## Headers: sizeof\n")
    table([d for d in dis_h if d["kind"] == "sizeof"], 80)
    w("## Headers: typed accesses past the header's sizeof (per class)\n")
    by = collections.Counter(d["class"] for d in dis_h if d["kind"] == "beyond-sizeof")
    w("| class | header sizeof | inferred sizeof | typed fields past it |\n|---|---|---|---|")
    for X, n in by.most_common(40):
        hs = hdr_size.get(X, (None, ""))[0]
        w("| %s | %s | %s | %d |" % (X, ("0x%X" % hs) if hs else "-",
                                     ("0x%X" % out[X]["sizeof"]) if out[X]["sizeof"] else "-", n))
    w("")
    w("## Headers: low (ptr-vs-int, int-vs-ptr, size-narrower), top 60\n")
    table([d for d in dis_h if d["sev"] == "low"], 60)
    w("## Headers: typed accesses with no declared field (top 60 by confidence)\n")
    table([d for d in dis_h if d["sev"] == "info"], 60)
    w("## Merged views: high/medium (top 120)\n")
    table([d for d in dis_m if d["sev"] in ("high", "medium") and d["kind"] != "beyond-sizeof"], 120)
    open(os.path.join(ROOT, "docs", "inferred_vs_source.md"), "w").write("\n".join(L) + "\n")


# ------------------------------------------------------------------ main

def compute(rebuild=False, jobs=None, quiet=False):
    jobs = jobs or max(2, (os.cpu_count() or 4) - 2)
    import time
    t0 = time.time()
    funcs = ensure_decoded(rebuild, jobs)
    t1 = time.time()
    retn = {}
    for a, ins in funcs.items():
        r = None
        for i in ins:
            if i[2] in ("ret", "retn"):
                n = i[3][0][1] if i[3] and i[3][0][0] == "i" else 0
                r = n if r is None else max(r, n)
        retn[a] = r
    cm = json.load(open(os.path.join(ROOT, "data", "class_map.json")))
    vts = sorted(int(c["vtable"], 16) for c in cm if c.get("vtable"))
    _, _, code, data = pe_info()
    parts = (retn, set(vts), code, data)
    ev = ensure_analysed(funcs, parts, rebuild, jobs)
    t2 = time.time()
    ctx = Ctx(*parts)
    out, fm, classes = build(funcs, ev, ctx)
    t3 = time.time()
    if not quiet:
        print(f"decode {t1 - t0:.1f}s ({len(funcs)} functions), dataflow {t2 - t1:.1f}s, classes {t3 - t2:.1f}s",
              file=sys.stderr)
    errs = sum(1 for e in ev.values() if e and "error" in e)
    return out, fm, classes, ev, errs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--rebuild", action="store_true")
    ap.add_argument("-j", type=int, default=None)
    ap.add_argument("--class", dest="cls", default=None, help="print one class's inferred layout (local only)")
    ap.add_argument("--off", default=None, help="with --class: only these offsets (comma-separated hex)")
    ap.add_argument("--no-docs", action="store_true", help="don't write the docs")
    a = ap.parse_args()
    out, fm, classes, ev, errs = compute(a.rebuild, a.j)
    if a.cls:
        c = out.get(a.cls)
        if not c:
            print("no such class", file=sys.stderr)
            return 1
        offs = {int(x, 16) for x in a.off.split(",")} if a.off else None
        hdr = {k: v for k, v in c.items() if k != "fields"}
        print(json.dumps(hdr, indent=1))
        for f in c["fields"]:
            if offs is None or f["off"] in offs:
                print("+0x%-5X %2d %-18s %-6s %.2f n=%d %s %s %s" % (
                    f["off"], f["size"], f["type"], f["kind"], f["conf"], f["nfuncs"],
                    json.dumps(f["evidence"]), ",".join(f["note"]), f["examples"]))
        return 0
    write_outputs(out, fm, classes, ev, errs, docs=not a.no_docs)
    return 0


if __name__ == "__main__":
    sys.exit(main())
