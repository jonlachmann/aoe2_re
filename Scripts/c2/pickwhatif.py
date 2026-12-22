#!/usr/bin/env python3
"""pickwhatif: would this function match if the rr cursor were shifted at pick N? (docs/c2_tools.md)

    ./venv/bin/python Scripts/c2/pickwhatif.py <file.cpp> 0xADDR --at N --shift K [--at N2 --shift K2 ...] [--diff]
    ./venv/bin/python Scripts/c2/pickwhatif.py <file.cpp> 0xADDR --scan [--before 12] [--after 4] [--center N]
                                               [--no-pairs] [-j 12] [--top 12]
    ./venv/bin/python Scripts/c2/pickwhatif.py --identity <file.cpp> ...     (the hook tree is a no-op without control)

The analogue of the priority what-if (whatif/raforce.py) for the round robin. The source is not touched: the
TU is compiled with build/c2/rrwhatif (Scripts/c2/rrshift.py: the ranames C2.DLL plus a hook that, controlled
by the RRSHIFT environment variable, advances the rr cursor by K at the first rr scan after N picks of the
function). N is pickdiff's pick number (the row of its table: every `@L` line, rr/pref/any). K:

  1 / insert   the original made one more rr pick before pick N (cursor one step ahead)
  2 / -1       one fewer (mod 3)
  skip         pick N took no rr step: shift 2 at the next rr pick after N

A shift lasts until a forced pick re-synchronises the phase, like a real extra/missing pick. It does not add or
remove an instruction, so a hit says "the count (or busy set) differs there", not which construct.

--scan: pickdiff (on the same tree) gives the pick table and the first phase break; then every single shift
(each rr pick x K in 1, 2) and every pair of shifts among the rr picks in the window around the break (--before
rr picks before it, --after after it; --center N: another centre, e.g. when pickdiff finds no break) is
compiled in parallel (-j workers, one scratch output dir each under build/study/pickwhatif/) and scored with
match.py's distance. Output: the baseline, every MATCH, the best singles and pairs, each with the statement its
pick belongs to (pickdiff's mapping), so a source spelling can be looked for (docs/matching.md "Round-robin
picks", the drift -> spelling table). One compile is one cl.exe run of the whole TU (about 1 s for a small TU).
"""
import argparse
import concurrent.futures as cf
import contextlib
import io
import os
import re
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
import c2         # noqa: E402
import match      # noqa: E402
import pickdiff   # noqa: E402
import rrshift    # noqa: E402

ROOT = match.ROOT
SCRATCH = os.path.join(ROOT, "build", "study", "pickwhatif")


def compile_one(tree, cpp, out, spec=None, fa=False):
    """Compile cpp with tree's cl.exe into out/ (RRSHIFT=spec if given). Returns (obj, log)."""
    os.makedirs(out, exist_ok=True)
    log, obj, asm = (os.path.join(out, "last." + e) for e in ("log", "obj", "asm"))
    for f in (obj, asm):
        if os.path.exists(f):
            os.remove(f)
    w = match.winpath
    env = dict(os.environ, WINEDEBUG="-all", INCLUDE=w(os.path.join(c2.STOCK, "VC98", "Include")),
               WINEPATH=w(os.path.join(tree, "VC98", "Bin")) + ";" + w(os.path.join(c2.STOCK, "Common", "MSDev98", "Bin")))
    env.pop("RRSHIFT", None)
    if spec:
        env["RRSHIFT"] = spec
    extra = ["/FAs", "/Fa" + w(asm)] if fa else []
    with open(log, "wb") as fh:
        subprocess.run(["wine", os.path.join(tree, "VC98", "Bin", "CL.EXE"), *match.cflags(cpp), *extra,
                        "/Fo" + w(obj), w(cpp)], cwd=ROOT, env=env, stdout=fh, stderr=subprocess.STDOUT,
                       stdin=subprocess.DEVNULL)
    return obj, log


def score(obj, va, catalog):
    """(same, distance) of va's function in obj, or (False, None)."""
    if not os.path.exists(obj):
        return False, None
    funcs = match.read_coff(obj)
    sym = match.find_symbol(funcs, va)
    if not isinstance(sym, str):
        return False, None
    same, nd, *_ = match.analyze(funcs[sym][0], funcs[sym][1], va, catalog)
    return same, nd


def ordinal(log, key):
    """The function's rr-reset ordinal F (the `@W fn=F` line after its `@F`) and its @L count after it."""
    F, n, on = None, 0, False
    for l in open(log, errors="replace"):
        if l.startswith("@F"):
            if F is not None:
                break
            on = key in l
        elif on and l.startswith("@W fn="):
            if F is not None:
                break
            F = int(l.split("=")[1])
        elif F is not None and l.startswith("@L"):
            n += 1
    return F, n


def shifts_of(log):
    return [l.strip() for l in open(log, errors="replace") if l.startswith("@W shift")]


def norm_shift(rows, n, k):
    """(pick index, K in 1/2) for a user shift: skip -> 2 at the next rr pick after n; insert -> 1; -1 -> 2."""
    if k == "skip":
        nxt = [i for i, r in enumerate(rows) if i > n and r["how"] == "rr"]
        if not nxt:
            sys.exit(f"skip at {n}: no rr pick after it")
        return nxt[0], 2
    k = {"insert": 1}.get(k, k)
    return n, int(k) % 3


def where(info, n):
    r = info["rows"][n] if 0 <= n < len(info["rows"]) else None
    if r is None:
        return f"pick {n}: -"
    src = info["src"]
    txt = src[r["line"] - 1].strip() if 0 < r["line"] <= len(src) else ""
    return f"pick {n} L{r['line']} {r['how']} {r['reg']}{'(gone)' if r['i'] is None else ''} {txt[:64]!r}"


def analyse(cpp, va, tree, verbose):
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf if not verbose else sys.stdout):
        info = pickdiff.run(cpp, va, show_all=True, tree=os.path.relpath(tree, c2.C2))
    F, nl = ordinal(info["log"], info["key"])
    if F is None:
        sys.exit(f"{info['key']}: no `@W fn=` line after its @F in {info['log']} (rrwhatif tree stale?)")
    if nl != len(info["rows"]):
        print(f"# warning: {nl} @L lines after the rr reset, pickdiff has {len(info['rows'])} rows: indices may be off")
    info["F"] = F
    return info


def run_specs(tree, cpp, va, info, specs, jobs, tag):
    """specs: list of [(n, k), ...]. Returns [(spec, same, distance, applied lines)]."""
    catalog = match.load_catalog()
    base = os.path.join(SCRATCH, os.path.splitext(os.path.basename(cpp))[0] + f".{os.getpid()}")
    free = list(range(jobs))
    import threading
    lock = threading.Lock()

    def one(spec):
        with lock:
            w = free.pop()
        try:
            env = f"{info['F']} " + " ".join(f"{n} {k}" for n, k in spec)
            obj, log = compile_one(tree, cpp, os.path.join(base, f"w{w}"), env)
            same, nd = score(obj, va, catalog)
            return spec, same, nd, shifts_of(log)
        finally:
            with lock:
                free.append(w)
    out = []
    t0 = time.time()
    with cf.ThreadPoolExecutor(jobs) as ex:
        for i, r in enumerate(ex.map(one, specs)):
            out.append(r)
            if sys.stderr.isatty() and (i % 20 == 19 or i + 1 == len(specs)):
                print(f"\r# {tag}: {i + 1}/{len(specs)} ({time.time() - t0:.0f}s)", end="", file=sys.stderr)
    if sys.stderr.isatty():
        print(file=sys.stderr)
    shutil.rmtree(base, ignore_errors=True)
    return out, time.time() - t0


def fmt_spec(spec):
    return " ".join(f"@{n}{'+1' if k == 1 else '-1'}" for n, k in spec)


def report(info, results, top, baseline, known=()):
    """known: single shifts that matched alone; pairs containing one are left out (the other shift is inert)."""
    ok = [r for r in results if r[2] is not None and not any(s in known for s in r[0])]
    if known:
        print(f"# {len(results) - len(ok)} pair(s) containing a single MATCH left out")
    hits = [r for r in ok if r[1]]
    bad = [r for r in results if r[2] is None]
    unapplied = [r for r in ok if len(r[3]) < len(r[0])]
    if bad:
        print(f"# {len(bad)} compile(s) failed or lost the symbol")
    if unapplied:
        print(f"# {len(unapplied)} spec(s) not (fully) applied (no rr scan after that pick): {fmt_spec(unapplied[0][0])} ...")
    print(f"# MATCH: {len(hits)}" + ("" if hits else " (none)"))
    for spec, same, nd, ap in hits:
        print(f"  MATCH  {fmt_spec(spec)}")
        for n, k in spec:
            print(f"         {'+1 (one pick more before it)' if k == 1 else '-1 (one pick fewer before it)'}: {where(info, n)}")
    ok.sort(key=lambda r: (r[2], len(r[0]), r[0]))
    better = [r for r in ok if r[2] < baseline]
    print(f"# {len(better)} of {len(ok)} reduce the distance (baseline {baseline}); best {top}:")
    for spec, same, nd, ap in ok[:top]:
        print(f"  {nd:5d}  {fmt_spec(spec):<16} " + " | ".join(where(info, n) for n, k in spec))


def identity(files, jobs):
    """Stock vs the rrwhatif tree with no RRSHIFT and with an RRSHIFT naming no function, and vs the ranames
    tree (rapatch.py's logging hooks alone): identical objs?"""
    tree = rrshift.make_tree()
    stock = os.path.join(c2.C2, "stock")
    nf = nt = 0
    diff = []

    def one(cpp):
        tag = os.path.splitext(os.path.basename(cpp))[0]
        d = os.path.join(SCRATCH, "identity", tag)
        a, _ = compile_one(stock, cpp, os.path.join(d, "stock"))
        b, _ = compile_one(tree, cpp, os.path.join(d, "hook"))
        c, _ = compile_one(tree, cpp, os.path.join(d, "ctl"), "99999 0 1")
        e, _ = compile_one(os.path.join(c2.C2, "ranames"), cpp, os.path.join(d, "ranames"))
        fa, fb, fc, fe = (match.read_coff(x) if os.path.exists(x) else None for x in (a, b, c, e))
        shutil.rmtree(d, ignore_errors=True)
        return cpp, fa, fb, fc, fe
    with cf.ThreadPoolExecutor(jobs) as ex:
        for cpp, fa, fb, fc, fe in ex.map(one, files):
            if fa is None:
                print(f"  {cpp}: stock compile failed, skipped")
                continue
            nt += 1
            nf += len(fa)
            for name, f in (("no RRSHIFT", fb), ("RRSHIFT=99999 0 1", fc), ("ranames", fe)):
                if f is None or set(f) != set(fa) or any(f[s][0] != fa[s][0] for s in fa):
                    bad = [s for s in fa if f is None or s not in f or f[s][0] != fa[s][0]]
                    diff.append((cpp, name, bad[:5]))
    print(f"# identity: {nf} functions in {nt} TUs: " + ("all identical (stock C2 = rrwhatif without control = ranames)"
                                                          if not diff else f"{len(diff)} DIFFER"))
    for d in diff:
        print("  DIFF", *d)
    return not diff


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cpp", nargs="?")
    ap.add_argument("addr", nargs="?")
    ap.add_argument("--at", type=int, action="append", default=[], help="pick index (pickdiff row)")
    ap.add_argument("--shift", action="append", default=[], help="1/insert, 2/-1, skip (one per --at)")
    ap.add_argument("--scan", action="store_true")
    ap.add_argument("--before", type=int, default=12, help="rr picks before the break in the pair window")
    ap.add_argument("--after", type=int, default=4, help="rr picks after the break in the pair window")
    ap.add_argument("--center", type=int, help="pair-window centre (pick index) instead of the first break")
    ap.add_argument("--no-pairs", action="store_true")
    ap.add_argument("--diff", action="store_true", help="--at mode: print match.py's diff of the shifted build")
    ap.add_argument("-j", type=int, default=12)
    ap.add_argument("--top", type=int, default=12)
    ap.add_argument("-v", action="store_true", help="also print pickdiff's table")
    ap.add_argument("--identity", nargs="+", metavar="CPP", help="no-op check on these TUs")
    a = ap.parse_args()
    if a.identity:
        files = [os.path.abspath(x) for x in a.identity] + ([os.path.abspath(a.cpp)] if a.cpp else [])
        sys.exit(0 if identity(files, a.j) else 1)
    if not a.cpp or not a.addr:
        ap.error("need <file.cpp> 0xADDR")
    cpp, va = os.path.abspath(a.cpp), int(a.addr, 16)
    tree = rrshift.make_tree()
    info = analyse(cpp, va, tree, a.v)
    rows, divs = info["rows"], info["divs"]
    rr = [i for i, r in enumerate(rows) if r["how"] == "rr"]
    print(f"# {info['sym']}  baseline distance {info['nd']}{' (MATCH)' if info['nd'] == 0 else ''};"
          f" {len(rows)} picks ({len(rr)} rr); rr reset ordinal F={info['F']}")
    if divs:
        for d in divs[:3]:
            print(f"# pickdiff phase break at {where(info, d['row'])}")
    else:
        print("# pickdiff: no rr phase break")
    if a.at:
        if len(a.shift) != len(a.at):
            ap.error("one --shift per --at")
        spec = [norm_shift(rows, n, k) for n, k in zip(a.at, a.shift)]
        res, dt = run_specs(tree, cpp, va, info, [spec], 1, "at")
        spec, same, nd, ap_ = res[0]
        print(f"# {fmt_spec(spec)}: " + ("MATCH" if same else f"distance {nd}") + f"  ({dt:.1f}s)")
        for n, k in spec:
            print(f"#   {where(info, n)}")
        for l in ap_:
            print("#   applied: " + l)
        if a.diff and not same:
            obj, _ = compile_one(tree, cpp, os.path.join(SCRATCH, "diff"), f"{info['F']} " +
                                 " ".join(f"{n} {k}" for n, k in spec))
            funcs = match.read_coff(obj)
            sym = match.find_symbol(funcs, va)
            _, _, size, _, body = match.analyze(funcs[sym][0], funcs[sym][1], va, match.load_catalog())
            match.show_diff(match.original(va, size), body, funcs[sym][1])
            shutil.rmtree(os.path.join(SCRATCH, "diff"), ignore_errors=True)
        return
    if not a.scan:
        ap.error("--at/--shift or --scan")
    singles = [[(n, k)] for n in rr for k in (1, 2)]
    res, dt = run_specs(tree, cpp, va, info, singles, a.j, "singles")
    print(f"\n## singles: {len(singles)} compiles in {dt:.0f}s")
    report(info, res, a.top, info["nd"])
    known = {r[0][0] for r in res if r[1]}
    if a.no_pairs:
        return
    c = a.center if a.center is not None else (divs[0]["row"] if divs else None)
    if c is None:
        mism = [i for i in rr if rows[i]["orig"] and rows[i]["orig"] != rows[i]["reg"]]
        c = mism[0] if mism else None
    if c is None:
        print("\n# no break and no differing pick: give --center N for pairs")
        return
    lo = [i for i in rr if i < c][-a.before:] if a.before else []
    hi = [i for i in rr if i >= c][:a.after + 1]
    win = lo + hi
    pairs = [[(n1, k1), (n2, k2)] for x, n1 in enumerate(win) for n2 in win[x + 1:] for k1 in (1, 2) for k2 in (1, 2)]
    res2, dt = run_specs(tree, cpp, va, info, pairs, a.j, "pairs")
    print(f"\n## pairs in the window {where(info, win[0]) if win else '-'} .. {where(info, win[-1]) if win else '-'}"
          f" (centre pick {c}): {len(pairs)} compiles in {dt:.0f}s")
    report(info, res2, a.top, info["nd"], known)


if __name__ == "__main__":
    main()
