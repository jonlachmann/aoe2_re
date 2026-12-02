#!/usr/bin/env python3
"""Hill-climb the statement order of one function toward the original bytes.

For WIPs whose only diff is scheduling (constructors/initialisers that store
fields through `this`: VC6 reorders such stores, the source order only steers
it). Each round compiles every neighbour order as its own method in ONE VC6
run (a few seconds for hundreds of variants) and keeps the closest.

usage: AOE_BIN=... ./venv/bin/python Scripts/hc_order.py SPEC.py   [ITERS=30]

SPEC.py defines:
  ADDR          original function address
  PRELUDE_HEAD  TU text up to the class body (includes, externs, `class X {` + fields)
  DECL          member declaration, '{n}' = generated method name
  CLASS_TAIL    text closing the class ('};\\n')
  SIG           out-of-class definition head, '{n}' = method name
  WRAP          body template with '{body}' where the permuted statements go
  STMTS         list of statements to permute
  START         optional initial order (list of indices)
Example (0x5433C0, matched this way):
  ADDR = 0x5433C0
  PRELUDE_HEAD = '#include "Function.hpp"\\nextern char g_vt_6288B8f;\\n...class Sc5433C0 {\\npublic:\\n ...fields...\\n'
  DECL = 'Sc5433C0* {n}(int a1, int a2, int a3, int a4, int a5);'
  CLASS_TAIL = '};\\n'
  SIG = 'Sc5433C0* Sc5433C0::{n}(int a1, int a2, int a3, int a4, int a5)'
  WRAP = '    sub_409600(a1, 1);\\n{body}\\n    return this;'
  STMTS = ['this->field_30 = a2;', '*(void**)this = &g_vt_6288B8f;', ...]
Prints the best score (0 = byte-exact) and the order; paste it into the real TU
and confirm with match.py there (per-TU state can still differ).
"""
import difflib, importlib.util, os, random, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match as M

spec = importlib.util.spec_from_file_location("spec", sys.argv[1])
sp = importlib.util.module_from_spec(spec)
spec.loader.exec_module(sp)
size = M.load_catalog()[sp.ADDR]["size"]
orig = M.original(sp.ADDR, size)
os.makedirs(os.path.join(M.ROOT, "build", "hc"), exist_ok=True)
tu = os.path.join(M.ROOT, "build", "hc", "hc_%06X.cpp" % sp.ADDR)


def evaluate(orders):
    src = [sp.PRELUDE_HEAD] + ["    %s\n" % sp.DECL.format(n="V%d" % k) for k in range(len(orders))] + [sp.CLASS_TAIL]
    for k, o in enumerate(orders):
        body = "\n".join("    " + sp.STMTS[i] for i in o)
        src.append(sp.SIG.format(n="V%d" % k) + "\n{\n" + sp.WRAP.format(body=body) + "\n}\n")
    open(tu, "w").write("\n".join(src))
    M.compile_tus([tu])
    obj = os.path.join(M.OUT, os.path.splitext(os.path.relpath(tu, M.ROOT))[0] + ".obj")
    funcs = M.read_coff(obj)
    out = []
    for k in range(len(orders)):
        hit = [n for n in funcs if ("V%d@" % k) in n]
        if not hit:
            out.append(999)
            continue
        ours, masked = funcs[hit[0]]
        a = [t for _, t in M.asm_lines(orig, 0, masked)]
        b = [t for _, t in M.asm_lines(ours, 0, masked)]
        sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
        nd = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal")
        same = (len(ours) >= size and all(o in masked or orig[o] == ours[o] for o in range(size))
                and all(x in (0x90, 0xCC) for x in ours[size:]))
        out.append(0 if same else nd + (0 if nd else 1))
    return out


n = len(sp.STMTS)
cur = list(getattr(sp, "START", range(n)))
best = evaluate([cur])[0]
print("start", best)
seen = set()
for it in range(int(os.environ.get("ITERS", "30"))):
    neigh = []
    for i in range(n):                       # every single move
        for j in range(n):
            if i != j:
                o = cur[:]; o.insert(j, o.pop(i))
                if tuple(o) not in seen:
                    seen.add(tuple(o)); neigh.append(o)
    for _ in range(200):                     # plus random double moves
        o = cur[:]
        for _ in range(2):
            i, j = random.randrange(n), random.randrange(n); o.insert(j, o.pop(i))
        if tuple(o) not in seen:
            seen.add(tuple(o)); neigh.append(o)
    if not neigh:
        break
    sc = evaluate(neigh)
    m = min(sc)
    print("iter", it, "best", m)
    if m <= best:
        cur, best = neigh[sc.index(m)], m
    if best == 0:
        break
print("BEST", best)
print("\n".join(sp.STMTS[i] for i in cur))
