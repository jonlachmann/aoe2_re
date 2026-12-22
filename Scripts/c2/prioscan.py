#!/usr/bin/env python3
"""prioscan: batch priority what-if over WIPs (the colour-order analogue of pickscan.py; docs/c2_tools.md).

    ./venv/bin/python Scripts/c2/prioscan.py --registers [--rest] [-w 3] [-j 4] [--timeout 2400]
    ./venv/bin/python Scripts/c2/prioscan.py 0xADDR [0xADDR ...]          (explicit WIPs)
    ./venv/bin/python Scripts/c2/prioscan.py --md                         (only rewrite docs/prio_scan.md)

--registers: every WIP whose wip_triage.py category is `registers` (--rest: then every other WIP). Excluded:
--exclude 0xADDR / --exclude-file (defaults: the local agent's Source/app/C_vt61CE24.cpp, 0x5A78A0, 0x58EA60,
0x401930) and the VC5 TUs (Source/lib/xaudio/: the hook is for VC6's C2.DLL).

Per WIP (one worker process, own process group, killed after --timeout s): the TU is copied to
build/study/prioscan/w/<ADDR>.<pid>/ (never compiled in Source/) and compiled with a raforce C2
(Scripts/c2/whatif/raforce.py: the ranames logging plus the priority override). The baseline compile (empty
override) gives the colour order of the function (ralog's rows: priority, tie, defining lines) and its distance
(match.py's blk, flat count as the tiebreak). Then:

  singles  each live range in the top -r rows (named variables by listing-name prefix, `_x$` = every web of x;
           compiler temps and constants by their live-range pointer, `@lr`) is forced to every priority level
           that puts it just above or just below another row of the function (every gap between two distinct
           priorities, a tie with the row when there is no integer between; --levels gaps each way from where
           it is, plus the very top and bottom), one compile each;
  pairs    when no single matches: the best --pair-targets ranges (by their best single, not worse than the
           baseline), each with its best two values, combined two at a time (a swap of two ranges' order).

Every forced compile's log is checked: the forced range's @R rows must show the forced priority (a pointer
spec that no longer names the same range is dropped as `unapplied`). Verdicts: match (a single or a pair gives
distance 0), closer (best blk at most 70% of the baseline), no. Each hit records the range, its defining
source line, priority before -> forced (the value nearest the old one among those giving the best distance,
and the interval of values that do) and blk/flat before -> after.

Compiles: one cl.exe per spec (the C2.DLL of a worker's tree differs only in the override table, rewritten in
place before each compile), -j per WIP, -w WIPs in parallel; each cl.exe is killed with its wine process tree
after --ctimeout s. Cache: build/study/prioscan/results.json, keyed by address + TU hash; --force rescans,
--retry rescans fail/timeout. Output: docs/prio_scan.md.
"""
import argparse
import concurrent.futures as cf
import datetime
import glob
import hashlib
import json
import os
import re
import shutil
import signal
import subprocess
import sys
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "whatif"))
import c2          # noqa: E402
import match       # noqa: E402

ROOT = match.ROOT
OUT = os.path.join(ROOT, "build", "study", "prioscan")
CACHE = os.path.join(OUT, "results.json")
DOC = os.path.join(ROOT, "docs", "prio_scan.md")
PY = os.path.join(ROOT, "venv", "bin", "python")
VERSION = 2
EXCL_FILES = ["Source/app/C_vt61CE24.cpp"]
EXCL_ADDRS = [0x5A78A0, 0x58EA60, 0x401930]
KIND = {3: "temp", 4: "local", 5: "param", 7: "global", 0xD: "const"}


def tu_hash(cpp):
    return hashlib.sha1(open(cpp, "rb").read()).hexdigest()[:12]


def find_tu(va):
    pat = re.compile(r"\b(WIP|MATCH)_FUNC\(\s*0x0*%X\s*\)" % va, re.I)
    for cpp in match.all_marked():
        m = pat.search(open(cpp, errors="replace").read())
        if m:
            return os.path.relpath(cpp, ROOT), m.group(1).upper()
    return None, None


# --- compiling ----------------------------------------------------------------------------------------------

class Trees:
    """One raforce tree per compile slot; the DLLs differ only in the override table."""

    def __init__(self, base, n):
        import raforce
        self.dirs, self.dlls = [], []
        os.makedirs(base, exist_ok=True)
        proto = os.path.join(base, "C2.proto")
        self.off = raforce.build(raforce.stock_c2(), proto)
        self.cfg = raforce.cfg_bytes
        data = open(proto, "rb").read()
        for k in range(n):
            t = os.path.join(base, f"t{k:02d}")
            dll = raforce.link_tree(t)
            open(dll, "wb").write(data)
            self.dirs.append(t)
            self.dlls.append(dll)
        self.free = list(range(n))
        self.lock = threading.Lock()

    def take(self):
        with self.lock:
            return self.free.pop()

    def give(self, k):
        with self.lock:
            self.free.append(k)

    def set(self, k, specs):
        with open(self.dlls[k], "r+b") as f:
            f.seek(self.off)
            f.write(self.cfg(specs))


def kill_named(path):
    ps = subprocess.run(["ps", "-axo", "pid=,command="], capture_output=True, text=True).stdout
    me = os.getpid()
    for line in ps.splitlines():
        pid, _, cmd = line.strip().partition(" ")
        if path in cmd and int(pid) != me:
            try:
                os.kill(int(pid), 9)
            except OSError:
                pass


def compile_tu(tree, cpp, rel, out, timeout, listing=False):
    """cl.exe of tree on cpp (a scratch copy of a TU in Source/<rel>) -> (obj, log) or (None, why)."""
    os.makedirs(out, exist_ok=True)
    log, obj, asm = (os.path.join(out, "last." + e) for e in ("log", "obj", "asm"))
    for f in (obj, asm):
        if os.path.exists(f):
            os.remove(f)
    w = match.winpath
    env = dict(os.environ, WINEDEBUG="-all", INCLUDE=w(os.path.join(c2.STOCK, "VC98", "Include")),
               WINEPATH=w(os.path.join(tree, "VC98", "Bin")) + ";" + w(os.path.join(c2.STOCK, "Common", "MSDev98", "Bin")))
    extra = ["/FAs", "/Fa" + w(asm)] if listing else []
    with open(log, "wb") as fh:
        p = subprocess.Popen(["wine", os.path.join(tree, "VC98", "Bin", "CL.EXE"), *match.cflags(cpp), "/I", rel,
                              *extra, "/Fo" + w(obj), w(cpp)], cwd=ROOT, env=env, stdout=fh,
                             stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL, start_new_session=True)
        try:
            p.wait(timeout=timeout)
        except subprocess.TimeoutExpired:
            try:
                os.killpg(p.pid, signal.SIGKILL)
            except OSError:
                pass
            kill_named(w(out))
            p.wait()
            return None, "timeout"
    if not os.path.exists(obj):
        return None, "compile failed"
    return obj, log


def score(obj, va, catalog):
    """(blk, flat) of va in obj; (0, 0) = byte match; None if missing."""
    full = match.read_coff_full(obj)
    funcs = {k: (d, m) for k, (d, m, _) in full.items()}
    sym = match.find_symbol(funcs, va)
    if not isinstance(sym, str):
        return None, None
    ours, masked, rels = full[sym]
    same, flat, size, _, _ = match.analyze(ours, masked, va, catalog)
    if same:
        return (0, 0), sym
    bk = match.blk_of(va, size, ours, masked, rels)
    return ((bk["blk"] if bk else flat), flat), sym


def fn_rows(log, key):
    """The function's colour passes from a ranames-style log: [rows], each row a ra_functions dict."""
    return [f for f in c2.ra_functions(log) if key in f["name"]]


def row_name(r):
    k = int(r["k"], 16) & 0xFF
    nm = r["name"]
    if k == 0xD:
        v = int(r.get("c", "0"), 16)
        v = v - (1 << 32) if v >= 1 << 31 else v
        return f"#{v}" if -4096 < v < 4096 else f"#{v & 0xFFFFFFFF:#x}"
    if nm == "?":
        return KIND.get(k, f"k{k:#x}")
    if nm.startswith("?"):
        return nm[1:].split("@", 1)[0]
    return re.sub(r"^_|\$\d*$", "", nm)


def spec_key(r):
    """raforce spec name for a row: a named local/param by listing-name prefix (every web), else its lr."""
    k = int(r["k"], 16) & 0xFF
    if k in (4, 5) and r["name"].startswith("_") and "$" in r["name"]:
        return (r["name"].split("$")[0] + "$")[:19]
    return "@" + r["lr"]


def applied(log, key, spec):
    """Did the forced compile give the forced range its priority? (its @R rows in the first pass)"""
    name, v = spec.rsplit("=", 1)
    fs = fn_rows(log, key)
    if not fs:
        return False
    rows = [r for r in fs[0]["rows"] if spec_key(r) == name]
    return bool(rows) and all(int(r["prio"]) == int(v) for r in rows)


# --- the worker (one WIP) -----------------------------------------------------------------------------------

def positions(levels, mine):
    """Forced values giving every distinct order of a range against the other rows' distinct priorities
    (`levels`, descending); mine = its current priority. An order is (rows above it, tied with one or not); for
    each order the value nearest to mine is taken; mine's own order is left out. Returns [(value, rank)],
    rank = 2 * rows above + (1 if tied): the distance from the current position is |rank - rank(mine)|."""
    ls = set(levels)

    def rank(v):
        return 2 * sum(1 for L in levels if L > v) + (1 if v in ls else 0)
    best = {}
    for L in levels:
        for v in (L + 1, L, L - 1):
            r = rank(v)
            if r not in best or abs(v - mine) < abs(best[r] - mine):
                best[r] = v
    best.pop(rank(mine), None)
    return sorted((v, r) for r, v in best.items())


def worker(rel, va, a):
    t0 = time.time()
    res = {"addr": f"0x{va:06X}", "file": rel, "hash": tu_hash(os.path.join(ROOT, rel)), "version": VERSION}
    wdir = os.path.join(OUT, "w", f"{va:06X}.{os.getpid()}")
    shutil.rmtree(wdir, ignore_errors=True)
    os.makedirs(wdir)
    try:
        return _worker(rel, va, a, res, wdir, t0)
    finally:
        shutil.rmtree(wdir, ignore_errors=True)


def _worker(rel, va, a, res, wdir, t0):
    cpp = os.path.join(wdir, os.path.basename(rel))
    shutil.copy(os.path.join(ROOT, rel), cpp)
    reldir = os.path.dirname(rel)
    catalog = match.load_catalog()
    trees = Trees(os.path.join(wdir, "trees"), max(2, a.j))
    # the listing compile (line mapping); the live-range pointers come from compiles with exactly the
    # arguments of the forced ones (same path lengths: C2's heap addresses depend on them), two slots apart
    k = trees.take()
    trees.set(k, [])
    obj, log = compile_tu(trees.dirs[k], cpp, reldir, os.path.join(wdir, "ob"), a.ctimeout, listing=True)
    if obj is None:
        res.update(verdict="fail", error="baseline: " + log)
        return res
    sc, sym = score(obj, va, catalog)
    if sc is None:
        res.update(verdict="fail", error="no unique symbol")
        return res
    res["base"] = list(sc)
    if sc[0] == 0:
        res.update(verdict="matched", secs=round(time.time() - t0))
        return res
    key = c2.logkey(sym)
    asm = os.path.join(wdir, "ob", "last.asm")
    base_line = c2.first_line(asm, sym, cpp)
    lrs = []
    for kk in (k, trees.take()):
        trees.set(kk, [])
        o2, log = compile_tu(trees.dirs[kk], cpp, reldir, os.path.join(wdir, f"o{kk:02d}"), a.ctimeout)
        if o2 is None:
            res.update(verdict="fail", error="baseline: " + log)
            return res
        fs = fn_rows(log, key)
        lrs.append([r["lr"] for f in fs[:1] for r in f["rows"]])
        trees.give(kk)
    stable = lrs[0] == lrs[1]
    if not stable:
        res["note"] = "live-range pointers differ between slots: temps and constants not forced"
    if not fs or not fs[0]["rows"]:
        res.update(verdict="no", secs=round(time.time() - t0), note="no colour rows (no live ranges)")
        return res
    src = open(cpp, errors="replace").read().splitlines()
    rows = fs[0]["rows"]
    res["passes"] = len(fs)
    res["nrows"] = len(rows)

    def desc(r):
        ls = sorted(set(r["lines"]))
        ln = ls[0] + base_line if ls else None
        return {"name": row_name(r), "kind": KIND.get(int(r["k"], 16) & 0xFF, "?"), "prio": int(r["prio"]),
                "tie": int(r["tie"]), "reg": c2.REG[int(r["reg"])] if 0 <= int(r["reg"]) < len(c2.REG) else r["reg"],
                "line": ln, "text": src[ln - 1].strip()[:90] if ln and 0 < ln <= len(src) else ""}
    res["rows"] = [dict(desc(r), spec=spec_key(r)) for r in rows[:max(a.r, 16)]]
    # targets: the distinct spec keys in the top R rows
    targets, seen = [], set()
    for r in rows[:a.r] + [r for r in rows[a.r:] if spec_key(r)[0] == "_"]:
        if len(targets) >= a.max_targets:
            break
        s = spec_key(r)
        if s.startswith("@") and not stable:
            continue
        if s not in seen:
            seen.add(s)
            targets.append(s)
    jobs = []
    tinfo = {}
    for s in targets:
        mine_rows = [r for r in rows if spec_key(r) == s]
        mine = max(int(r["prio"]) for r in mine_rows)
        levels = sorted({int(r["prio"]) for r in rows if spec_key(r) != s}, reverse=True)
        pos = positions(levels, mine)
        here = 2 * sum(1 for L in levels if L > mine) + (1 if mine in levels else 0)
        top = max(g for _, g in pos) if pos else 0
        pos = [(v, g) for v, g in pos if abs(g - here) <= 2 * a.levels or g in (0, top)]
        tinfo[s] = dict(desc(mine_rows[0]), spec=s, webs=len(mine_rows), levels=len(levels))
        for v, g in pos:
            jobs.append((f"{s}={v}",))
    res["targets"] = list(tinfo.values())

    def run(specs):
        k = trees.take()
        try:
            trees.set(k, list(specs))
            o, lg = compile_tu(trees.dirs[k], cpp, reldir, os.path.join(wdir, f"o{k:02d}"), a.ctimeout)
            if o is None:
                return specs, None, lg
            s2, _ = score(o, va, catalog)
            ok = all(applied(lg, key, sp) for sp in specs)
            return specs, (list(s2) if s2 else None), ("ok" if ok else "unapplied")
        finally:
            trees.give(k)

    def run_all(jobs):
        out = []
        with cf.ThreadPoolExecutor(a.j) as ex:
            for r in ex.map(run, jobs):
                out.append(r)
        return out

    singles = run_all(jobs)
    res["compiles"] = len(jobs) + 1
    res["unapplied"] = sum(1 for r in singles if r[2] == "unapplied")
    res["failed"] = sum(1 for r in singles if r[1] is None)
    good = [(sp, s2) for sp, s2, st in singles if s2 is not None and st == "ok"]

    def best_of(name):
        mine = [(s2, sp) for sp, s2 in good if sp[0].rsplit("=", 1)[0] == name]
        if not mine:
            return None
        bs = min(s2 for s2, _ in mine)
        vals = sorted(int(sp[0].rsplit("=", 1)[1]) for s2, sp in mine if s2 == bs)
        p0 = tinfo[name]["prio"]
        v = min(vals, key=lambda x: (abs(x - p0), x))
        return {"spec": name, "score": bs, "value": v, "lo": vals[0], "hi": vals[-1],
                "values": sorted({int(sp[0].rsplit("=", 1)[1]) for _, sp in mine})}
    per = [b for b in (best_of(s) for s in targets) if b]
    per.sort(key=lambda b: (b["score"], abs(b["value"] - tinfo[b["spec"]]["prio"])))
    res["singles"] = [dict(b, before=tinfo[b["spec"]]["prio"], name=tinfo[b["spec"]]["name"],
                           line=tinfo[b["spec"]]["line"], text=tinfo[b["spec"]]["text"]) for b in per]
    best = per[0] if per else None
    hit = None
    if best and best["score"][0] == 0:
        hit = {"kind": "single", "specs": [f"{best['spec']}={best['value']}"], "score": [0, 0]}
    pairs_out = []
    if hit is None and len(per) >= 2:
        cand = [b for b in per if tuple(b["score"]) <= tuple(sc)][:a.pair_targets]
        pj = []
        for i in range(len(cand)):
            for j in range(i + 1, len(cand)):
                vi = top2(good, cand[i]["spec"])
                vj = top2(good, cand[j]["spec"])
                for x in vi:
                    for y in vj:
                        pj.append((f"{cand[i]['spec']}={x}", f"{cand[j]['spec']}={y}"))
        left = a.timeout - (time.time() - t0) - 60
        per_c = (time.time() - t0) / max(1, len(jobs)) * a.j
        if pj and len(pj) * per_c / a.j > left:
            pj = pj[:max(0, int(left * a.j / max(per_c, 1)))]
            res["note"] = "pairs cut (time)"
        pairs_out = run_all(pj)
        res["compiles"] += len(pj)
        res["unapplied"] += sum(1 for r in pairs_out if r[2] == "unapplied")
        pgood = sorted([(s2, sp) for sp, s2, st in pairs_out if s2 is not None and st == "ok"])
        if pgood:
            res["best_pair"] = {"specs": list(pgood[0][1]), "score": pgood[0][0]}
            if pgood[0][0][0] == 0:
                hit = {"kind": "pair", "specs": list(pgood[0][1]), "score": [0, 0]}
                res["pair_hits"] = [list(sp) for s2, sp in pgood if s2[0] == 0][:8]
    if hit:
        res["verdict"] = "match"
        res["hit"] = hit
    else:
        bests = [b["score"] for b in per] + ([res["best_pair"]["score"]] if res.get("best_pair") else [])
        bb = min(bests) if bests else None
        res["best"] = bb
        res["verdict"] = "closer" if bb and bb[0] <= 0.7 * sc[0] else "no"
    res["secs"] = round(time.time() - t0)
    return res


def top2(good, name):
    mine = sorted((s2, int(sp[0].rsplit("=", 1)[1])) for sp, s2 in good if sp[0].rsplit("=", 1)[0] == name)
    out = []
    for _, v in mine:
        if v not in out:
            out.append(v)
        if len(out) == 2:
            break
    return out


# --- the driver ---------------------------------------------------------------------------------------------

def load_cache():
    try:
        return json.load(open(CACHE))
    except (OSError, ValueError):
        return {}


LOCK = threading.Lock()


def save_result(key, res):
    with LOCK:
        cache = load_cache()
        cache[key] = res
        os.makedirs(OUT, exist_ok=True)
        tmp = CACHE + ".tmp"
        json.dump(cache, open(tmp, "w"), indent=1, sort_keys=True)
        os.replace(tmp, CACHE)


def run_one(va, rel, a):
    js = os.path.join(OUT, "w", f"{va:06X}.json")
    os.makedirs(os.path.dirname(js), exist_ok=True)
    if os.path.exists(js):
        os.remove(js)
    cmd = [PY, os.path.abspath(__file__), "--one", f"0x{va:X}", rel, "--json", js, "-j", str(a.j), "-r", str(a.r),
           "--levels", str(a.levels), "--max-targets", str(a.max_targets), "--pair-targets", str(a.pair_targets), "--timeout", str(a.timeout),
           "--ctimeout", str(a.ctimeout)]
    t0 = time.time()
    p = subprocess.Popen(cmd, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, start_new_session=True)
    try:
        logtxt = p.communicate(timeout=a.timeout)[0].decode(errors="replace")
        res = json.load(open(js)) if os.path.exists(js) else {"verdict": "fail", "error": "worker died: " + logtxt[-400:]}
    except subprocess.TimeoutExpired:
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except OSError:
            pass
        p.wait()
        kill_named(match.winpath(os.path.join(OUT, "w", f"{va:06X}.{p.pid}")))
        res = {"verdict": "timeout", "error": f"killed after {a.timeout}s"}
        shutil.rmtree(os.path.join(OUT, "w", f"{va:06X}.{p.pid}"), ignore_errors=True)
    if os.path.exists(js):
        os.remove(js)
    res.setdefault("addr", f"0x{va:06X}")
    res.setdefault("file", rel)
    res["wall"] = round(time.time() - t0)
    return res


def triage():
    p = subprocess.run([PY, os.path.join(ROOT, "Scripts", "wip_triage.py"), "--json"], cwd=ROOT,
                       capture_output=True, text=True)
    return json.loads(p.stdout)


def targets_of(a):
    tri = {int(x["addr"], 16): x for x in triage()}
    out = []
    if a.registers:
        out += sorted((x for x in tri.values() if x["category"] == "registers"), key=lambda x: x["blk"])
        if a.rest:
            out += sorted((x for x in tri.values() if x["category"] != "registers"), key=lambda x: x["blk"])
    for s in a.addrs:
        va = int(s, 16)
        out.append(tri.get(va, {"addr": f"0x{va:X}", "category": "", "blk": None}))
    excl = set(EXCL_ADDRS) | {int(x, 16) for x in a.exclude}
    exf = set(EXCL_FILES) | set(a.exclude_file)
    res, seen = [], set()
    for x in out:
        va = int(x["addr"], 16)
        if va in seen or va in excl and not a.addrs:
            continue
        seen.add(va)
        rel, st = find_tu(va)
        if rel is None or st != "WIP":
            continue
        if rel in exf or rel.startswith("Source/lib/xaudio/"):
            continue
        res.append((va, rel, x.get("category", ""), x.get("blk")))
    return res


def scan(tg, a):
    cache = load_cache()
    todo = []
    for va, rel, cat, blk in tg:
        key = f"0x{va:06X}"
        h = tu_hash(os.path.join(ROOT, rel))
        c = cache.get(key)
        if c and c.get("hash") == h and c.get("version") == VERSION and not a.force and not (
                a.retry and c.get("verdict") in ("fail", "timeout")):
            continue
        todo.append((va, rel, cat, h))
    print(f"# {len(todo)} to scan ({len(tg) - len(todo)} cached); {a.w} workers x -j {a.j}", flush=True)
    t0 = time.time()

    def job(t):
        return t, run_one(t[0], t[1], a)
    with cf.ThreadPoolExecutor(a.w) as ex:
        for n, fu in enumerate(cf.as_completed([ex.submit(job, t) for t in todo])):
            (va, rel, cat, h), res = fu.result()
            key = f"0x{va:06X}"
            res["category"] = cat
            res["date"] = datetime.date.today().isoformat()
            if tu_hash(os.path.join(ROOT, rel)) != h:
                print(f"[{n + 1}/{len(todo)}] {key}: TU changed during the scan, not cached", flush=True)
                continue
            res["hash"], res["version"] = h, VERSION
            save_result(key, res)
            extra = ""
            if res["verdict"] == "match":
                extra = " ".join(res["hit"]["specs"])
            elif res["verdict"] in ("closer", "no") and res.get("best"):
                extra = f"best {res['best'][0]}"
            elif res["verdict"] in ("fail", "timeout"):
                extra = res.get("error", "")[:100]
            print(f"[{n + 1}/{len(todo)}] {key} {rel} base {res.get('base', ['?'])[0]}: {res['verdict']} {extra}"
                  f" ({res.get('compiles', 0)} compiles, {res['wall']}s, total {time.time() - t0:.0f}s)", flush=True)


# --- the doc ------------------------------------------------------------------------------------------------

def spec_label(r, spec):
    name, v = spec.rsplit("=", 1)
    t = next((x for x in r.get("targets", []) if x["spec"] == name), None)
    if not t:
        return spec, "", ""
    nm = t["name"] + (f"@L{t['line']}" if t["kind"] in ("temp", "const") and t.get("line") else "")
    return nm, t, v


def esc(s):
    return (s or "").replace("|", "\\|")


def write_doc():
    cache = load_cache()
    rows = list(cache.values())
    parked = match.load_parked()
    V = ["match", "closer", "no", "matched", "fail", "timeout"]
    mean = {"match": "one forced priority (or a pair) gives distance 0: a pure colour-order problem",
            "closer": "the best forced order cuts blk by 30% or more",
            "no": "no single or pair re-ordering helps much: not (only) colour order",
            "matched": "baseline already MATCH", "fail": "compile/parse failed", "timeout": "killed (time limit)"}
    secs = sum(r.get("wall", 0) for r in rows)
    out = ["# Priority what-if scan of the WIPs", "",
           "Generated by `Scripts/c2/prioscan.py` (don't edit; `--md` rewrites it from",
           "build/study/prioscan/results.json). Method: docs/c2_tools.md \"prioscan\". For each WIP, each live range in",
           "the top 12 colour rows (named variables: all their webs; temps/constants: one live range) was forced to",
           "every priority level just above/below another row of the function; pairs of the best singles when no",
           "single matched. Distances are match.py's blk (flat in parentheses) of the TU as it was when scanned.",
           "`prio a -> b` = the range's priority before -> the forced value nearest to it that gives the best",
           "distance; `[lo..hi]` = the forced values that give it. A temp is named by kind and defining line.", "",
           f"Scanned {len(rows)} WIPs ({min((r.get('date', '') for r in rows), default='')}"
           f"..{max((r.get('date', '') for r in rows), default='')}); worker time {secs / 3600:.1f} h,"
           f" {sum(r.get('compiles', 0) for r in rows)} compiles.", "",
           "| verdict | meaning | registers | other | total |", "|---|---|---:|---:|---:|"]
    for v in V:
        a = sum(1 for r in rows if r["verdict"] == v and r.get("category") == "registers")
        b = sum(1 for r in rows if r["verdict"] == v and r.get("category") != "registers")
        if a + b:
            out.append(f"| {v} | {mean[v]} | {a} | {b} | {a + b} |")

    def head(r):
        p = "P" if (r["addr"] in parked or f"0x{int(r['addr'], 16):X}" in parked) else ""
        return f"| {r['addr']} | {r['file'].replace('Source/', '')} | {p} | {r.get('category', '')} "

    def single_cells(r, b):
        nm = b["name"] + (f"@L{b['line']}" if b.get("line") else "")
        rng = f" [{b['lo']}..{b['hi']}]" if b["lo"] != b["hi"] else ""
        return (f"| {esc(nm)} | `{esc(b.get('text', ''))[:60]}` | {b['before']} -> {b['value']}{rng} ")

    m = [r for r in rows if r["verdict"] == "match"]
    if m:
        out += ["", "## match", "",
                "| WIP | TU | parked | triage | range (def line) | source | prio before -> needed | other range of a pair | blk (flat) |",
                "|---|---|---|---|---|---|---|---|---|"]
        for r in sorted(m, key=lambda r: r["base"][0]):
            hs = r["hit"]["specs"]
            b0 = next(b for b in r["singles"] if b["spec"] == hs[0].rsplit("=", 1)[0])
            b0 = dict(b0, value=int(hs[0].rsplit("=", 1)[1]))
            if r["hit"]["kind"] == "single":
                other = "-"
            else:
                nm, t, v = spec_label(r, hs[1])
                other = f"{esc(nm)} `{esc(t.get('text', '') if t else '')[:40]}` {t['prio'] if t else '?'} -> {v}"
            out.append(head(r) + single_cells(r, b0) + f"| {other} | {r['base'][0]} ({r['base'][1]}) -> 0 |")
    cl = [r for r in rows if r["verdict"] == "closer"]
    if cl:
        out += ["", "## closer", "",
                "| WIP | TU | parked | triage | best single range | source | prio before -> needed | single blk | best pair | blk before -> best (flat) |",
                "|---|---|---|---|---|---|---|---|---|---|"]
        for r in sorted(cl, key=lambda r: r["best"][0] / max(1, r["base"][0])):
            b = r["singles"][0]
            bp = r.get("best_pair")
            pp = "-"
            if bp and bp["score"] < b["score"]:
                pp = ", ".join(f"{esc(spec_label(r, s)[0])}->{s.rsplit('=', 1)[1]}" for s in bp["specs"]) + f" ({bp['score'][0]})"
            out.append(head(r) + single_cells(r, b) + f"| {b['score'][0]} | {pp} | {r['base'][0]} -> {r['best'][0]}"
                       f" ({r['base'][1]} -> {r['best'][1]}) |")
    no = [r for r in rows if r["verdict"] == "no"]
    if no:
        out += ["", "## no", "", "Best single (or pair) re-ordering, under 30% gain: these differ in more than one",
                "range's order, or not in colour order at all (slots, rr picks, layout).", "",
                "| WIP | TU | parked | triage | best range | prio before -> forced | blk before -> best | rows/passes |",
                "|---|---|---|---|---|---|---|---|"]
        for r in sorted(no, key=lambda r: (r.get("base") or [0])[0]):
            b = (r.get("singles") or [None])[0]
            if b:
                bc = f"{esc(b['name'])}{'@L%s' % b['line'] if b.get('line') else ''} | {b['before']} -> {b['value']}"
            else:
                bc = f"{esc(r.get('note', '-'))} | -"
            best = r.get("best") or (r.get("base") or ["?"])
            out.append(head(r) + f"| {bc} | {(r.get('base') or ['?'])[0]} -> {best[0]} | {r.get('nrows', '?')}/{r.get('passes', '?')} |")
    bad = [r for r in rows if r["verdict"] in ("fail", "timeout", "matched")]
    if bad:
        out += ["", "## not scanned to the end", "", "| WIP | TU | parked | triage | verdict | why |", "|---|---|---|---|---|---|"]
        for r in bad:
            out.append(head(r) + f"| {r['verdict']} | {esc(r.get('error', ''))[:140]} |")
    now = []
    for r in rows:
        rel, st = find_tu(int(r["addr"], 16))
        if st != "WIP":
            now.append(f"{r['addr']} ({st or 'marker gone'})")
        elif rel and tu_hash(os.path.join(ROOT, rel)) != r.get("hash"):
            now.append(f"{r['addr']} (TU edited)")
    if now:
        out += ["", "Since the scan: " + ", ".join(sorted(now)) + "."]
    out += ["", f"Forced compiles whose log did not show the forced priority (dropped): "
            f"{sum(r.get('unapplied', 0) for r in rows)} of {sum(r.get('compiles', 0) for r in rows)}."]
    if os.path.exists(DOC):
        old = open(DOC).read()
        i = old.find("\n## Applied")
        if i >= 0:
            out.append(old[i:].rstrip("\n"))
    open(DOC, "w").write("\n".join(out) + "\n")
    print(f"# wrote {os.path.relpath(DOC, ROOT)} ({len(rows)} WIPs)")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("addrs", nargs="*")
    ap.add_argument("--registers", action="store_true", help="every WIP triaged `registers`")
    ap.add_argument("--rest", action="store_true", help="with --registers: then every other WIP")
    ap.add_argument("--exclude", action="append", default=[], metavar="0xADDR")
    ap.add_argument("--exclude-file", action="append", default=[], metavar="Source/x.cpp")
    ap.add_argument("--limit", type=int)
    ap.add_argument("-w", type=int, default=3, help="WIPs in parallel")
    ap.add_argument("-j", type=int, default=4, help="compiles per WIP")
    ap.add_argument("-r", type=int, default=12, help="rows whose ranges are forced")
    ap.add_argument("--levels", type=int, default=8, help="rows each way from a range's own position (gaps and ties)")
    ap.add_argument("--max-targets", type=int, default=16, help="ranges forced: the top -r rows, then named ones below")
    ap.add_argument("--pair-targets", type=int, default=5)
    ap.add_argument("--timeout", type=int, default=2400, help="seconds per WIP")
    ap.add_argument("--ctimeout", type=int, default=240, help="seconds per cl.exe")
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--retry", action="store_true")
    ap.add_argument("--md", action="store_true")
    ap.add_argument("--one", help=argparse.SUPPRESS)
    ap.add_argument("--json", help=argparse.SUPPRESS)
    a = ap.parse_args()
    if a.one:
        try:
            res = worker(a.addrs[0], int(a.one, 16), a)
        except Exception:                        # noqa: BLE001
            import traceback
            res = {"verdict": "fail", "error": traceback.format_exc()[-600:]}
        json.dump(res, open(a.json, "w"), indent=1)
        return
    if not a.md:
        tg = targets_of(a)
        if a.limit:
            tg = tg[:a.limit]
        scan(tg, a)
    write_doc()


if __name__ == "__main__":
    main()
