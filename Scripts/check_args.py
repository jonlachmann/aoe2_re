#!/usr/bin/env python3
"""Check the arguments each call declares against what the original's callee takes.

In `Outer(Inner(a, b), c)` VC6 pushes the same bytes whichever call the arguments are written
for, so a view can declare the wrong parameters and still match byte for byte; a native build
then passes them to the wrong function (0x413810, 0x485620). Two passes:

Direct calls, from the objects match.py left in build/vc6 (run it first). The callee's address is
the original's call target in a MATCH_FUNC, else the address in the symbol's name:
  __thiscall / __stdcall   declared parameter bytes == N of the callee's `ret N`
  __cdecl                  the callee ends in a plain `ret`, and all declarations of one address
                           have the same size (nothing in the callee shows it)
  __cdecl / __stdcall      the callee does not take ecx: a call that lost its `this`
  struct by value          its size follows from `ret N` and has to be the same everywhere

Virtual calls, from clang's AST and vftables (Scripts/types/clangast.py): the parameter bytes
of the slot against `ret N` of that slot in the class's own table (data/class_map.json); for a
view of an unnamed class at least one table has to fit all the slots called through it.
Then the types: VC6 pushes an int and a float alike, a native build passes them in different
registers, so all calls and marked bodies of one slot have to agree on int / float for each
parameter and the result. Tables that share functions at one slot (inheritance) form a family; a
view belongs to the family its slots fit, and one that fits several has to disagree with all of
them to be reported. The report shows `f` or `i` per stack dword.

Not seen: bodies under #ifdef MATCHED_NATIVE, function pointers in data, arguments in the wrong order, a wrong type of the
same size in a direct call (--types lists those) or between int and pointer, a slot whose only declaration is wrong, a
function folded into several slots (no types taken from it), a view whose slots fit some other class by chance.
Needs llvm-undname (brew install llvm) and clang++. About 15 seconds.

  check_args.py               # all TUs; exit 1 on an unexplained mismatch
  check_args.py file.cpp ...  # some TUs
  check_args.py --types       # also list addresses whose declarations disagree in type (informational)
"""
import argparse
import collections
import glob
import itertools
import json
import os
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor

import capstone
from capstone import x86_const as X

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "types"))
import check_calls as C
import clangast as A
import match as M

# Reviewed mismatches that are not bugs: {callee address: reason}.
KNOWN = {
    0x422980: "rge_game_world.cpp: placeholder body for the boot chain, documented there (the chat log is not built)",
    0x5532F0: "a folded `return 1`; tribe_combat_object.cpp has the native version",
    0x4378C0: "the debug log, an empty variadic function: every call shape is right",
    0x5FCE14: "sprintf", 0x5FD58E: "fprintf", 0x5FDCD4: "_open", 0x5FE1FC: "fscanf",   # variadic
}
# The same for one spelling only: {(callee address, class in the declaration): reason}.
KNOWN_VIEW = {
    (0x413810, "S418930AI"): "0x418930 keeps this spelling for VC6 only; the native body passes the options to 0x413810",
}
# Virtual calls that fit no table, reviewed: {(class, slot offset, bytes declared): reason}.
_MIXED = "a view of objects of several classes; each call takes what its own object's slot takes"
KNOWN_VCALL = {
    ("S418930Obj", 0x23C, 32): KNOWN_VIEW[0x413810, "S418930AI"],
    ("TRIBE_Panel_Button", 0xF4, 36): "0x4E2370 calls the TRIBE_Panel_Inven at +0x1070 through this class",
    ("C_vt622368_VT", 0xB8, 0): "a player view that is also cast to the selected unit, whose slot takes nothing",
    ("C_vt622368_VT", 0xBC, 0): "the same",
    ("S595FC0Unit", 0x1C, 16): _MIXED, ("TSedCtl", 0x11C, 4): _MIXED,
    ("SGPnl", 0x104, 0): _MIXED, ("SGPnl", 0xF4, 4): _MIXED,
    ("UnitAIModule", 0xE4, 4): "slot 57 exists only in the siege weapon module, the caller's own class (0x5892D0)",
}
# int / float disagreements on a slot, reviewed: {(class of the view or address of the body, slot offset): reason}.
KNOWN_KIND = {
    ("V78I534E10", 0x78): "0x534E10 passes the float damage as its dword for VC6; MATCHED_NATIVE declares it float",
    (0x579AF0, 0x40): "the tactical AI's own slot 16; 0x40C240 is another module class's",
    ("TB5View40E4", 0x40): "a view of the tactical AI, the same",
}
COM = re.compile(r"I(DP|Unk|Lobby|DirectPlay|\d+Lobby)|TDPlay\d")   # DirectPlay interfaces: tables not in the exe
PASSED_BY_VALUE = {"Vector3": 12, "Point3i": 12, "TRect": 16}
THISCALL_END = M.ASM_BANDS[1][0]                 # inflater and CRT behind it use registers their own way
SIG = re.compile(r"(__thiscall|__stdcall|__cdecl|__fastcall)\s+([^()]*?(?:operator\(\))?[^()]*)\((.*)\)\s*(?:const)?\s*$")
ECX = {X.X86_REG_ECX, X.X86_REG_CX, X.X86_REG_CL, X.X86_REG_CH}
CLEARS = {("xor", "ecx, ecx"), ("xor", "cl, cl"), ("or", "ecx, 0xffffffff")}
AGG = re.compile(r"(struct|class|union) ")


def undname(syms):
    """{symbol: declaration} from llvm-undname"""
    tool = shutil.which("llvm-undname") or next(iter(sorted(glob.glob("/opt/homebrew/opt/llvm*/bin/llvm-undname"))), None)
    if not tool:
        sys.exit("needs llvm-undname (brew install llvm)")
    syms, out = sorted(syms), {}
    for i in range(0, len(syms), 1000):
        r = subprocess.run([tool] + syms[i:i + 1000], capture_output=True, text=True).stdout
        for blk in r.split("\n\n"):
            l = blk.strip().split("\n")
            if len(l) == 2:
                out[l[0]] = l[1]
    return out


def split_params(s):
    out, depth, cur = [], 0, ""
    for c in s:
        if c == "," and not depth:
            out.append(cur.strip())
            cur = ""
            continue
        depth += (c in "(<") - (c in ")>")
        cur += c
    out.append(cur.strip())
    return [] if out in ([""], ["void"]) else out


def parse(decl):
    """(convention, name, parameter types, returns a struct by value, result type) or None"""
    m = SIG.search(decl)
    if not m:
        return None
    ret = re.sub(r"^(public|private|protected): |\b(virtual|static) ", "", decl[:m.start()]).strip()
    return m[1], m[2], split_params(m[3]), bool(AGG.match(ret)) and not ret.endswith(("*", "&")), ret


def width(p):
    """stack bytes of a parameter, None for a struct by value"""
    if "*" in p or "&" in p:
        return 4
    if AGG.match(p):
        return None
    return 8 if p in ("double", "__int64", "unsigned __int64") else 4


class Original:
    def __init__(self):
        import pefile
        pe = pefile.PE(M.EXE, fast_load=True)
        base = pe.OPTIONAL_HEADER.ImageBase
        self.read = lambda va, n: pe.get_data(va - base, n)
        self.cache = {}
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True

    def pops(self, va):
        """the set of N over the `ret N` reachable from va (jumps followed, thunks too)"""
        if va not in self.cache:
            self.cache[va] = self._pops(va)
        return self.cache[va]

    def _pops(self, va):
        out, seen, todo = set(), set(), [va]
        while todo:
            a = todo.pop()
            while a not in seen and 0x401000 <= a < 0x61D000:
                ins = next(M.md.disasm_lite(self.read(a, 16), a, 1), None)
                if not ins:
                    break
                seen.add(a)
                _, n, mn, op = ins
                if mn == "ret":
                    out.add(int(op or "0", 0))
                    break
                if mn[0] == "j":
                    if op.startswith("0x"):
                        todo.append(int(op, 16))
                    elif "*4" in op:                 # switch: the table's entries
                        t = int((re.findall(r"0x[0-9a-f]+", op) or ["0"])[-1], 16)
                        while t and va <= (x := struct.unpack("<I", self.read(t, 4))[0]) < va + 0x8000:
                            todo.append(x)
                            t += 4
                    if mn == "jmp":
                        break
                a += n
        return out


    def needs_this(self, va, depth=0):
        """is ecx an input: read before it is written, here or in the function it is passed on to?
        (`push ecx` only makes room for a local)"""
        for ins in self.md.disasm(self.read(va, 200), va):
            if ins.mnemonic in ("call", "jmp"):
                return ins.op_str.startswith("0x") and depth < 5 and self.needs_this(int(ins.op_str, 16), depth + 1)
            if ins.mnemonic == "ret" or (ins.mnemonic, ins.op_str) in CLEARS:
                return False
            read, written = map(set, ins.regs_access())
            if ins.mnemonic != "push" or ins.op_str != "ecx":
                if ECX & read:
                    return True
            if ECX & written:
                return False
        return False


def uses(cpps, orig):
    """{(callee address, symbol): {TU}} and {address: symbol} of the marked bodies"""
    out, marked = collections.defaultdict(set), {}
    for cpp in cpps:
        rel = os.path.relpath(cpp, M.ROOT)
        obj = os.path.join(M.OUT, os.path.splitext(rel)[0] + ".obj")
        if not os.path.exists(obj):
            sys.exit(f"no object for {rel}: run match.py first")
        objs = C.coff(obj)
        plain = {n: (c, set()) for n, (c, _) in objs.items()}
        matched = {}
        for kind, va in M.markers(cpp):
            s = M.find_symbol(plain, va)
            if isinstance(s, str):
                out[va, s].add(rel)
                marked[va] = s
                if kind == "MATCH":
                    matched[s] = va
        for name, (code, rels) in objs.items():
            va = matched.get(name)
            for off, rtype, tgt in rels:
                if rtype != 0x14 or tgt[:1] not in "?_":
                    continue
                if va and off + 4 <= len(code):
                    a = (va + off + 4 + struct.unpack("<i", orig.read(va + off, 4))[0]) & 0xFFFFFFFF
                    a = C.thunk_to(orig.read, a) or a
                    out[a, tgt].add(rel)
                elif not tgt.startswith("??"):
                    for a in C.name_addrs(tgt)[-1:]:
                        out[C.thunk_to(orig.read, a) or a, tgt].add(rel)
    return out, marked


def opening(proto):
    """index of the bracket that opens the parameter list at the end of a function type"""
    depth = 0
    for i in range(len(proto) - 1, -1, -1):
        depth += (proto[i] == ")") - (proto[i] == "(")
        if depth == 0:
            return i


def kinds(ret, params):
    """'f' or 'i' for the result (' ' for none or a struct without a known layout), then for each stack dword"""
    def k(t):
        t = re.sub(r"\b(class|struct|enum|union) ", "", t)
        return "i" if t.endswith(("*", "&")) else "f" if re.search(r"\bfloat\b", t) else "ff" if "double" in t else \
            "fff" if t == "Vector3" else "i" * (PASSED_BY_VALUE.get(t, 4) // 4)
    ret = re.sub(r"\b(class|struct|enum|union) ", "", ret).strip()
    known = ret in PASSED_BY_VALUE or re.search(r"[*&]$|\b(int|char|short|long|float|double|bool|U?PTRINT)$", ret)
    return (k(ret)[0] if known else " ") + "".join(map(k, params))


def disagree(a, b):
    """do two kinds() of the same size differ between int and float?"""
    return len(a) == len(b) and (a[1:] != b[1:] or {a[0], b[0]} == {"i", "f"})


def member_calls(tu, kinds=kinds):
    """[(class, slot, bytes, "file:line function")] of the virtual calls in one TU, and how many had no slot"""
    text, _, _ = A.run(M.ROOT, tu, "ast")
    root, tables = A.parse_ast(text), A.vtables(M.ROOT, tu)
    decls, out, lost = {}, [], 0
    for n in root.walk():
        if n.kind == "CXXMethodDecl" and n.addr:
            decls[n.addr] = A.meth_info(n)
    for n in root.walk():
        if n.kind != "CXXMemberCallExpr" or not n.children:
            continue
        me = n.children[0].strip(("ParenExpr",))
        m = me.kind == "MemberExpr" and re.search(r"(?:->|\.)(~?\w+) (0x[0-9a-f]+)", me.rest)
        d = m and decls.get(m[2])
        if not d or "virtual" not in d["tail"] or not me.children:
            continue
        cls = A.strip_tag((me.children[0].type()[1] or "").rstrip("* "))
        proto = re.sub(r"( const| __attribute__\(\(\w+\)\))+$", "", d["type"])
        at = opening(proto)
        ret, params = proto[:at], split_params(proto[at + 1:-1])
        slots = {e["slot"] for e in tables.get(cls, ()) if e["name"] == m[1]
                 and len(split_params(e["params"])) == len(params)}
        size = sum(PASSED_BY_VALUE.get(A.strip_tag(p), 0 if width(p) else 1000) or width(p) for p in params) \
            if "thiscall" in d["type"] else 0
        if len(slots) != 1 or size >= 1000:
            lost += 1
            continue
        if "thiscall" in d["type"] and not re.search(r"[*&]$|\b(int|char|short|long|float|double|void|bool|U?PTRINT)$", ret.strip()):
            size += 4                            # hidden pointer of a struct result
        f = n.parent
        while f is not None and f.kind not in ("CXXMethodDecl", "FunctionDecl", "CXXConstructorDecl", "CXXDestructorDecl"):
            f = f.parent
        who = f and re.search(r"(~?\w+) '", f.rest)
        out.append((cls, slots.pop(), size, kinds(ret, params), f"{A.src_file(n.b, M.ROOT)}:{n.b[1]} {who[1] if who else '?'}" if n.b else tu))
    return out, lost


def families(funcs):
    """{class: representative of its family}: tables sharing at least two functions that have one slot everywhere"""
    at, users, links = collections.defaultdict(set), collections.defaultdict(set), collections.Counter()
    for n, t in funcs.items():
        for i, f in enumerate(t):
            at[f].add(i)
            users[f].add(n)
    for f, slots in at.items():
        if len(slots) == 1 and 0x401000 <= f < THISCALL_END:
            links.update(itertools.combinations(sorted(users[f]), 2))
    up = {n: n for n in funcs}

    def find(n):
        while up[n] != n:
            n = up[n]
        return n
    for (a, b), n in links.items():
        if n >= 2:
            up[find(a)] = find(b)
    fam = {n: find(n) for n in funcs}
    single = {f for f in at if len(at[f]) == 1 and len({fam[n] for n in users[f]}) == 1}   # not a folded body
    return fam, single


def check_kinds(funcs, tables, views, bodies, misses):
    """prints the slots on which int and float disagree and returns their number"""
    fam, single = families(funcs)
    known = collections.defaultdict(lambda: collections.defaultdict(set))   # (family, slot): {kinds: {who}}
    for n, t in funcs.items():
        for i, f in enumerate(t):
            if f in bodies and f in single and (f, 4 * i) not in KNOWN_KIND:
                known[fam[n], i][bodies[f]].add(f"0x{f:X}")
    unsure, bad = [], 0
    for cls, called in sorted(views.items()):
        fams = {fam[cls]} if cls in tables else {fam[n] for n, t in tables.items() if not misses(t, called)}
        for (slot, _), per in called.items():
            for kind, where in per.items():
                if (cls, 4 * slot) in KNOWN_KIND:
                    continue
                who = {f"{cls} {w}" for w in where}
                if len(fams) == 1:
                    known[(*fams, slot)][kind] |= who
                elif fams:
                    unsure.append((cls, slot, kind, who, fams))
    show = lambda per: "; ".join(f"({k[1:]}){'' if k[0] == ' ' else ' -> ' + k[0]} {', '.join(sorted(w)[:4])}" for k, w in sorted(per.items()))
    for (f, slot), per in sorted(known.items()):
        if any(disagree(a, b) for a, b in itertools.combinations(per, 2)):
            bad += 1
            print(f"{f} family slot +0x{4 * slot:X}: int / float disagree: {show(per)}")
    for cls, slot, kind, who, fams in unsure:
        others = [[k for k in known[f, slot] if len(k) == len(kind)] for f in sorted(fams)]
        if all(ks and all(disagree(k, kind) for k in ks) for ks in others):
            bad += 1
            print(f"{cls} slot +0x{4 * slot:X}: int / float disagree: {show({kind: who})}; elsewhere {sorted({k[1:] for ks in others for k in ks})}")
    return bad


def check_virtual(cpps, orig, bodies):
    """prints the mismatches; (calls checked, calls skipped, mismatches)"""
    names = json.load(open(os.path.join(M.ROOT, "data", "types", "class_renames.json")))
    tables, funcs = {}, {}
    for c in json.load(open(os.path.join(M.ROOT, "data", "class_map.json"))):
        if c["kind"] == "vtable":
            fs = struct.unpack("<%dI" % c["slots"], orig.read(int(c["vtable"], 16), 4 * c["slots"]))
            funcs[names.get(c["class"], c["class"])] = fs
            tables[names.get(c["class"], c["class"])] = [orig.pops(f) for f in fs]
    views = collections.defaultdict(lambda: collections.defaultdict(lambda: collections.defaultdict(set)))
    checked = skipped = bad = 0
    with ProcessPoolExecutor() as ex:
        for calls, lost in ex.map(member_calls, [os.path.relpath(c, M.ROOT) for c in cpps]):
            skipped += lost
            for cls, slot, size, kind, where in calls:
                if COM.match(cls):
                    skipped += 1
                else:
                    checked += 1
                    views[cls][slot, size][kind].add(where)

    def misses(table, called):
        """a table too short for a slot misses it; pure or unreadable slots fit anything"""
        return [c for c in called if c[0] >= len(table) or table[c[0]] and c[1] not in table[c[0]]]

    for cls, called in sorted(views.items()):
        fits = [misses(tables[cls], called)] if cls in tables else [misses(t, called) for t in tables.values()]
        for slot, size in min(fits, key=len):
            if (cls, 4 * slot, size) in KNOWN_VCALL:
                continue
            bad += 1
            took = sorted({n for t in ([tables[cls]] if cls in tables else tables.values()) if slot < len(t) for n in t[slot]})
            print(f"{cls} slot +0x{4 * slot:X}: {size} bytes declared, original takes {took}  "
                  f"[{', '.join(sorted(set().union(*called[slot, size].values())))}]")
    return checked, skipped, bad + check_kinds(funcs, tables, views, bodies, misses)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*")
    ap.add_argument("--types", action="store_true", help="list declarations of one address that differ in type")
    a = ap.parse_args()
    orig = Original()
    cpps = [os.path.abspath(f) for f in a.files] or M.all_marked()
    seen, marked = uses(cpps, orig)
    decl = undname({s for _, s in seen if s.startswith("?")})
    for _, s in seen:                            # extern "C": no types, `@N` = __stdcall with N bytes
        if s.startswith("_"):
            m = re.fullmatch(r"_(\w+?)(?:@(\d+))?", s)
            n = m and m[2] and int(m[2]) // 4
            decl[s] = "void %s %s(%s)" % ("__cdecl" if n is None or not m else "__stdcall", s.lstrip("_"), ", ".join(["int"] * (n or 0)))
    bad, checked, skipped, known = [], 0, 0, 0
    cdecl, structs, types = (collections.defaultdict(lambda: collections.defaultdict(set)) for _ in range(3))
    for (va, sym), tus in sorted(seen.items()):
        p = parse(decl.get(sym, ""))
        pops = orig.pops(va)
        if not p or not pops or "..." in p[2]:
            skipped += 1
            continue
        conv, name, params, hidden, _ = p
        sizes = [width(x) for x in params]
        by_value = [x for x, n in zip(params, sizes) if n is None]
        want = sum(n or 0 for n in sizes) + (4 if hidden and conv != "__cdecl" else 0)
        if conv == "__fastcall":
            want = max(0, want - 8)
        checked += 1
        if (va, name.split("::")[0].split()[-1]) in KNOWN_VIEW:
            known += 1
            continue
        types[va][tuple(params)] |= tus
        if conv == "__cdecl":
            if not by_value and not sym.startswith("_"):
                cdecl[va][want] |= tus
            want, by_value = 0, []
        if by_value and len(pops) == 1 and len(set(by_value)) == 1:
            rest = min(pops) - want
            if rest > 0 and rest % (4 * len(by_value)) == 0:
                structs[by_value[0]][rest // len(by_value)].add((va, sym))
                continue
        if conv in ("__cdecl", "__stdcall") and va < THISCALL_END and orig.needs_this(va):
            bad.append((va, f"0x{va:X} {decl[sym]}: no `this`, the original reads ecx  [{', '.join(sorted(tus))}]"))
        if pops != {want}:
            bad.append((va, f"0x{va:X} {decl[sym]}: {want} bytes, original ret {sorted(pops)}  [{', '.join(sorted(tus))}]"))
    for va, per in cdecl.items():
        if len(per) > 1:
            bad.append((va, f"0x{va:X} cdecl declared with different sizes: " + "; ".join(
                f"{n} in {', '.join(sorted(t))}" for n, t in sorted(per.items()))))
    for s, per in structs.items():
        if len(per) > 1:
            usual = max(per, key=lambda n: len(per[n]))
            bad += [(va, f"0x{va:X} {decl[sym]}: {s} would be {n} bytes, elsewhere {usual}")
                    for n in per if n != usual for va, sym in per[n]]
    for va, line in sorted(set(bad)):
        if va in KNOWN:
            known += 1
        else:
            print(line)
    left = len({b for b in bad if b[0] not in KNOWN})
    bodies = {}
    for va, sym in marked.items():
        p = parse(decl.get(sym, ""))
        if p and p[0] == "__thiscall":
            bodies[va] = kinds(p[4], p[2])
    vchecked, vskipped, vbad = check_virtual(cpps, orig, bodies)
    print(f"{checked} declarations checked ({skipped} skipped, {known} reviewed), {vchecked} virtual calls ({vskipped} skipped), "
          f"{left + vbad} argument mismatches")
    if a.types:
        kind = lambda t: "ptr" if "*" in t or "&" in t else t.replace("unsigned ", "").replace("long", "int")
        n = 0
        for va, per in sorted(types.items()):
            ks = {tuple(map(kind, p)) for p in per}
            if len(ks) > 1:
                n += 1
                print(f"0x{va:X}: " + " | ".join("(" + ", ".join(k) + ")" for k in sorted(ks)))
        print(f"{n} addresses declared with different parameter types")
    sys.exit(1 if left + vbad else 0)


if __name__ == "__main__":
    main()
