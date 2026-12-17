#!/usr/bin/env python3
"""pickscan: pickwhatif --scan over a list of WIPs, cached, summarised in docs/pick_scan.md (docs/c2_tools.md).

    ./venv/bin/python Scripts/c2/pickscan.py --list LIST [--limit N] [-w 2] [-j 6] [--timeout 1500]
    ./venv/bin/python Scripts/c2/pickscan.py 0xADDR [0xADDR ...]          (same, explicit addresses)
    ./venv/bin/python Scripts/c2/pickscan.py --md [--list LIST]           (only rewrite docs/pick_scan.md)

LIST: one WIP per line, `0xADDR ...` (other columns are optional: `file dist N category PARKED|open`, the
category is copied into the doc). The TU is found by the WIP_FUNC(0xADDR) marker in Source/. Each WIP runs
in its own worker process (`--one`, killed after --timeout seconds) that does what `pickwhatif.py --scan`
does, with one change: the pair scan (pairs of shifts in the window round pickdiff's first break) runs only
when no single shift matches. Pairs are cut to fit the time left when the TU compiles slowly.

Verdicts: single (a single cursor shift matches: every matching (pick, K) with its statement), pair (only a
pair matches), closer (nothing matches, the best shift reduces the distance), no (no shift helps: not an rr
pick-count problem; pickdiff's own reading is recorded: colour/busy/split), matched (baseline 0), fail
(pickdiff or the compile failed), timeout. Results are cached in build/study/pickscan/results.json keyed by
address + a hash of the TU source: a WIP whose TU changed is scanned again (a TU edited during its scan is
not cached). --force rescans; --retry rescans fail/timeout entries. -w workers x -j compiles each: keep the
product a few below the core count (other agents compile on the same machine).
"""
import argparse
import concurrent.futures as cf
import contextlib
import datetime
import glob
import hashlib
import io
import json
import os
import re
import shutil
import signal
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
import c2          # noqa: E402
import match       # noqa: E402
import pickdiff    # noqa: E402
import pickwhatif  # noqa: E402
import rrshift     # noqa: E402

ROOT = match.ROOT
OUT = os.path.join(ROOT, "build", "study", "pickscan")
CACHE = os.path.join(OUT, "results.json")
DOC = os.path.join(ROOT, "docs", "pick_scan.md")
PY = os.path.join(ROOT, "venv", "bin", "python")


def tu_hash(cpp):
    return hashlib.sha1(open(cpp, "rb").read()).hexdigest()[:12]


def find_tu(va):
    """(relative path, 'WIP'|'MATCH') of the TU holding va's marker, or (None, None)."""
    pat = re.compile(r"\b(WIP|MATCH)_FUNC\(0x0*%X\)" % va, re.I)
    for cpp in sorted(glob.glob(os.path.join(ROOT, "Source", "**", "*.cpp"), recursive=True)):
        if "/lifted/" in cpp:
            continue
        m = pat.search(open(cpp, errors="replace").read())
        if m:
            return os.path.relpath(cpp, ROOT), m.group(1).upper()
    return None, None


# --- the worker (one WIP) -----------------------------------------------------------------------------------

def kind_of(ours, i):
    """The kind of the instruction an rr pick writes (ours, by index)."""
    if i is None:
        return "gone (merged away)"
    t = ours[i][1]
    mn, _, ops = t.partition(" ")
    if mn.startswith("set"):
        return "setcc"
    if mn in ("movsx", "movzx"):
        return "byte/short extension"
    if mn == "lea":
        return "lea &local/buffer" if re.search(r"\[(esp|ebp)", ops) else "lea address"
    if mn == "mov":
        dst, _, src = (p.strip() for p in ops.partition(","))
        if "[" not in src:
            return "register copy" if src in pickdiff.FAM else "immediate"
        for j in range(i + 1, min(i + 14, len(ours))):
            u = ours[j][1]
            if u.startswith("call") and ("[" + dst) in u:
                return "vptr load (vcall)"
            if pickdiff.dest_of(u)[0] == pickdiff.FAM.get(dst):
                break
        if "byte ptr" in src or "word ptr" in src:
            return "byte/short load"
        if re.search(r"\[(<reloc>|0x[0-9a-f]+)\]", src):
            return "global load"
        if re.search(r"\[esp", src):
            return "stack load (param/local)"
        return "field load"
    return mn


def window_ctx(ours, i0, i1):
    """Features of our code between two instruction indices: a loop back-edge, calls, setcc."""
    if i0 is None or i1 is None or i1 <= i0:
        return []
    f = set()
    lo, hi = ours[i0][0], ours[i1][0]
    for off, t in ours[i0:i1]:
        mn, _, ops = t.partition(" ")
        if mn.startswith("j") and re.fullmatch(r"0x[0-9a-f]+", ops.strip()):
            tgt = int(ops, 16)
            if tgt <= off:
                f.add("loop back-edge")
            elif tgt > hi:
                f.add("branch out")
        elif mn == "call":
            f.add("call")
        elif mn.startswith("set"):
            f.add("setcc")
    return sorted(f)


def pick_row(info, ours, n):
    r = info["rows"][n]
    src = info["src"]
    return {"pick": n, "line": r["line"], "how": r["how"], "reg": r["reg"], "orig": r["orig"],
            "gone": r["i"] is None, "kind": kind_of(ours, r["i"]),
            "text": src[r["line"] - 1].strip()[:100] if 0 < r["line"] <= len(src) else ""}


def notes_of(pdtxt):
    """pickdiff's own reading (its stdout) in short form."""
    n = []
    m = re.search(r"# no rr phase break(?: \((\d+) pick\(s\) differ)?", pdtxt)
    if m:
        n.append("no rr phase break" + (f", {m.group(1)} pick(s) differ in register (copy hint/busy/colour)"
                                        if m.group(1) else ""))
    m = re.search(r"# phase break at pick (\d+) \(L(\d+)[^)]*\): drift (\S+) -> (\S+)", pdtxt)
    if m:
        n.append(f"phase break at pick {m.group(1)} (L{m.group(2)}), drift {m.group(3)} -> {m.group(4)}")
    if "caution: non-pick registers differ" in pdtxt:
        n.append("non-pick registers differ in the window (colour/busy)")
    if "breaks back" in pdtxt:
        n.append("next pick breaks back (kind, not count)")
    m = re.search(r"# (\d+) split load\(s\) differ", pdtxt)
    if m:
        n.append(f"{m.group(1)} split load(s) differ (per-block rule)")
    m = re.search(r"# (\d+) later phase break", pdtxt)
    if m:
        n.append(f"{m.group(1)} later break(s)")
    return n


def worker(cpp, va, jobs, before, after, budget):
    """The scan of one WIP -> result dict (no cache, no doc)."""
    t0 = time.time()
    res = {"addr": f"0x{va:06X}", "file": os.path.relpath(cpp, ROOT), "hash": tu_hash(cpp)}
    tree = rrshift.make_tree()
    buf = io.StringIO()
    try:
        with contextlib.redirect_stdout(buf):
            info = pickdiff.run(cpp, va, show_all=True, tree=os.path.relpath(tree, c2.C2))
    except SystemExit as e:
        res.update(verdict="fail", error=("pickdiff: " + str(e.code or "") + " " + buf.getvalue()[-300:]).strip())
        return res
    pdtxt = buf.getvalue()
    res["notes"] = notes_of(pdtxt)
    res["nd"] = info["nd"]
    res["sym"] = info["sym"]
    if info["nd"] == 0:
        res.update(verdict="matched", secs=round(time.time() - t0))
        return res
    F, nl = pickwhatif.ordinal(info["log"], info["key"])
    if F is None:
        res.update(verdict="fail", error="no `@W fn=` line after the function's @F (rrwhatif tree stale?)")
        return res
    if nl != len(info["rows"]):
        res["notes"].append(f"warning: {nl} @L lines after the rr reset, pickdiff has {len(info['rows'])} rows")
    info["F"] = F
    obj = os.path.join(os.path.dirname(info["log"]), "last.obj")
    funcs = match.read_coff(obj)
    _, _, _, _, body = match.analyze(funcs[info["sym"]][0], funcs[info["sym"]][1], va, match.load_catalog())
    ours = match.asm_lines(body, 0, funcs[info["sym"]][1])
    rows, divs = info["rows"], info["divs"]
    rr = [i for i, r in enumerate(rows) if r["how"] == "rr"]
    res["picks"], res["rr"] = len(rows), len(rr)
    res["break"] = pick_row(info, ours, divs[0]["row"]) if divs else None
    if not rr:
        res.update(verdict="no", secs=round(time.time() - t0), compiles=0)
        res["notes"].append("no rr picks")
        return res
    quiet = io.StringIO()
    singles = [[(n, k)] for n in rr for k in (1, 2)]
    with contextlib.redirect_stderr(quiet):
        out, dt = pickwhatif.run_specs(tree, cpp, va, info, singles, jobs, "singles")
    per = dt / max(1, len(singles))          # wall seconds per compile at this -j
    ncomp = len(singles)
    failed = sum(1 for r in out if r[2] is None)
    hits = [r for r in out if r[1]]

    def ctx_for(n):
        """The window of a hit at pick n: from the previous rr pick (the last that does not match) to n."""
        prev = [i for i in rr if i < n]
        p = prev[-1] if prev else None
        i0 = 0
        for q in range(p if p is not None else -1, -1, -1):     # a gone pick: the nearest one still in our code
            if rows[q]["i"] is not None:
                i0 = rows[q]["i"]
                break
        return {"from": pick_row(info, ours, p) if p is not None else None,
                "ctx": window_ctx(ours, i0, rows[n]["i"])}

    if hits:
        hs = sorted({(r[0][0][0], r[0][0][1]) for r in hits})
        res["hits"] = [dict(pick_row(info, ours, n), k="+1" if k == 1 else "-1") for n, k in hs]
        first = min(n for n, _ in hs)
        res["window"] = ctx_for(first)
        res["verdict"] = "single"
    else:
        c = divs[0]["row"] if divs else None
        if c is None:
            mism = [i for i in rr if rows[i]["orig"] and rows[i]["orig"] != rows[i]["reg"]]
            c = mism[0] if mism else None
        pairs_out = []
        if c is not None:
            b = before
            while True:
                lo = [i for i in rr if i < c][-b:] if b else []
                hi = [i for i in rr if i >= c][:after + 1]
                win = lo + hi
                pairs = [[(n1, k1), (n2, k2)] for x, n1 in enumerate(win) for n2 in win[x + 1:]
                         for k1 in (1, 2) for k2 in (1, 2)]
                left = budget - (time.time() - t0) - 30
                if len(pairs) * per <= left or b == 0:
                    break
                b -= 1
            if b < before:
                res["notes"].append(f"pair window cut to {b} rr picks before the break (time)")
            if len(pairs) * per > budget - (time.time() - t0) - 30:
                pairs = []
                res["notes"].append("pairs skipped (time)")
            if pairs:
                with contextlib.redirect_stderr(quiet):
                    pairs_out, _ = pickwhatif.run_specs(tree, cpp, va, info, pairs, jobs, "pairs")
                ncomp += len(pairs)
                failed += sum(1 for r in pairs_out if r[2] is None)
            res["pair_centre"] = c
        else:
            res["notes"].append("no pair window")
        phits = [r for r in pairs_out if r[1]]
        if phits:
            res["verdict"] = "pair"
            res["hits"] = [[dict(pick_row(info, ours, n), k="+1" if k == 1 else "-1") for n, k in r[0]]
                           for r in sorted(phits, key=lambda r: r[0])]
        else:
            ok = [r for r in out + pairs_out if r[2] is not None]
            ok.sort(key=lambda r: (r[2], len(r[0]), r[0]))
            if ok and ok[0][2] < info["nd"]:
                res["verdict"] = "closer"
                res["best"] = {"dist": ok[0][2], "spec": pickwhatif.fmt_spec(ok[0][0]),
                               "picks": [dict(pick_row(info, ours, n), k="+1" if k == 1 else "-1")
                                         for n, k in ok[0][0]]}
            else:
                res["verdict"] = "no"
                res["best_dist"] = ok[0][2] if ok else None
    res["compiles"], res["failed"] = ncomp, failed
    res["secs"] = round(time.time() - t0)
    return res


# --- the driver ---------------------------------------------------------------------------------------------

def load_cache():
    try:
        return json.load(open(CACHE))
    except (OSError, ValueError):
        return {}


def save_cache(cache):
    os.makedirs(OUT, exist_ok=True)
    tmp = CACHE + ".tmp"
    json.dump(cache, open(tmp, "w"), indent=1, sort_keys=True)
    os.replace(tmp, CACHE)


def read_list(path):
    out = []
    for l in open(path):
        p = l.split()
        if not p or not p[0].lower().startswith("0x"):
            continue
        cat = p[4] if len(p) > 4 and p[2] == "dist" else ""
        out.append((int(p[0], 16), cat))
    return out


def run_one(va, cpp, a):
    """One worker subprocess (own process group, killed on timeout) -> result dict."""
    wdir = os.path.join(OUT, "w", f"{va:06X}")
    os.makedirs(wdir, exist_ok=True)
    js = os.path.join(wdir, "result.json")
    env = dict(os.environ, C2_OUT=os.path.join(wdir, "pickdiff"))
    cmd = [PY, os.path.abspath(__file__), "--one", f"0x{va:X}", cpp, "-j", str(a.j), "--json", js,
           "--timeout", str(a.timeout), "--before", str(a.before), "--after", str(a.after)]
    t0 = time.time()
    p = subprocess.Popen(cmd, cwd=ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         start_new_session=True)
    try:
        log = p.communicate(timeout=a.timeout)[0].decode(errors="replace")
        res = json.load(open(js)) if os.path.exists(js) else {
            "verdict": "fail", "error": "worker died: " + log[-400:].strip()}
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        p.wait()
        res = {"verdict": "timeout", "error": f"killed after {a.timeout}s"}
        for d in glob.glob(os.path.join(pickwhatif.SCRATCH, f"*.{p.pid}")):
            shutil.rmtree(d, ignore_errors=True)
    shutil.rmtree(wdir, ignore_errors=True)
    res.setdefault("addr", f"0x{va:06X}")
    res.setdefault("file", os.path.relpath(cpp, ROOT))
    res["wall"] = round(time.time() - t0)
    return res


def scan(targets, a):
    cache = load_cache()
    rrshift.make_tree()           # build the hook tree once, before the workers race for it
    todo = []
    for va, cat in targets:
        key = f"0x{va:06X}"
        rel, st = find_tu(va)
        if rel is None:
            print(f"{key}: no WIP_FUNC/MATCH_FUNC marker in Source/, skipped")
            continue
        if st == "MATCH":
            print(f"{key}: now MATCH_FUNC in {rel}, skipped")
            continue
        h = tu_hash(os.path.join(ROOT, rel))
        c = cache.get(key)
        if c and c.get("hash") == h and not a.force and not (a.retry and c["verdict"] in ("fail", "timeout")):
            continue
        todo.append((va, cat, rel, h))
    print(f"# {len(todo)} to scan ({len(targets) - len(todo)} cached/skipped); {a.w} workers x -j {a.j}")
    t0 = time.time()

    def job(t):
        va, cat, rel, h = t
        return t, run_one(va, os.path.join(ROOT, rel), a)
    with cf.ThreadPoolExecutor(a.w) as ex:
        for n, ((va, cat, rel, h), res) in enumerate(ex.map(job, todo)):
            key = f"0x{va:06X}"
            now = tu_hash(os.path.join(ROOT, rel)) if os.path.exists(os.path.join(ROOT, rel)) else None
            res["category"] = cat
            res["date"] = datetime.date.today().isoformat()
            if now != h or res.get("hash", h) != h:
                print(f"[{n + 1}/{len(todo)}] {key}: TU changed during the scan, not cached")
                continue
            res["hash"] = h
            cache = load_cache()
            cache[key] = res
            save_cache(cache)
            extra = ""
            if res["verdict"] == "single":
                extra = " ".join(f"@{x['pick']}{x['k']}" for x in res["hits"]) + f"  L{res['hits'][-1]['line']}"
            elif res["verdict"] == "closer":
                extra = f"{res['best']['spec']} -> {res['best']['dist']}"
            elif res["verdict"] in ("fail", "timeout"):
                extra = res.get("error", "")[:120]
            print(f"[{n + 1}/{len(todo)}] {key} {rel} dist {res.get('nd', '?')}: {res['verdict']} {extra}"
                  f"  ({res['wall']}s, total {time.time() - t0:.0f}s)", flush=True)


# --- the doc ------------------------------------------------------------------------------------------------

def spec_txt(h):
    return f"@{h['pick']}{h['k']}"


def stmt(h):
    t = h["text"].replace("|", "\\|")
    return f"L{h['line']} `{t[:70]}`" if t else f"L{h['line']}"


def shape(r):
    """The statement shape of a single hit: the kind of the first matching pick + its window context."""
    h = min(r["hits"], key=lambda x: x["pick"])
    k = h["kind"]
    ctx = r.get("window", {}).get("ctx", [])
    if "loop back-edge" in ctx:
        k += ", after a loop"
    elif "setcc" in ctx:
        k += ", after a setcc"
    elif "call" in ctx:
        k += ", after a call"
    return k


def write_doc(order, cats):
    cache = load_cache()
    parked = match.load_parked()
    rows = []
    for va in order:
        key = f"0x{va:06X}"
        r = cache.get(key)
        if not r:
            continue
        rel, st = find_tu(va)
        r = dict(r, parked=key in parked or f"0x{va:X}" in parked, now=st, cat=r.get("category") or cats.get(va, ""))
        rows.append(r)
    V = ["single", "pair", "closer", "no", "matched", "fail", "timeout"]
    out = ["# Round-robin pick scan of the close WIPs", "",
           "Generated by `Scripts/c2/pickscan.py`: don't edit. Regenerate with",
           "`./venv/bin/python Scripts/c2/pickscan.py --list <list>` (scans what is not cached for the current TU",
           "source, then rewrites this file; `--md` only rewrites it). Cache: build/study/pickscan/results.json.",
           "Method: `pickwhatif.py --scan` per WIP (docs/c2_tools.md \"pickwhatif\"; pairs only when no single matches),",
           "reading: docs/matching.md \"Round-robin picks\". `@N-1` = the original made one rr pick fewer (or two",
           "more) before pick N, `@N+1` one more; N is pickdiff's pick row. A single hit names the window: the",
           "statement of pick N and the previous rr pick (the last one whose shift does not match).", "",
           f"Scanned: {len(rows)} WIPs, {min((r.get('date', '') for r in rows), default='')} .. "
           f"{max((r.get('date', '') for r in rows), default='')}; scan time {sum(r.get('wall', 0) for r in rows) / 60:.0f} min"
           " (worker wall time, summed).", "",
           "| verdict | meaning | open | parked | total |", "|---|---|---|---|---|"]
    mean = {"single": "one cursor shift matches: the rr pick count differs in one window",
            "pair": "only two shifts together match (one pick differs in kind, or two windows)",
            "closer": "no match; the best shift lowers the distance (an rr miss plus something else)",
            "no": "no shift helps: not an rr pick-count problem", "matched": "baseline already MATCH",
            "fail": "pickdiff/compile failed", "timeout": "scan killed (time limit)"}
    for v in V:
        o = sum(1 for r in rows if r["verdict"] == v and not r["parked"])
        p = sum(1 for r in rows if r["verdict"] == v and r["parked"])
        if o + p:
            out.append(f"| {v} | {mean[v]} | {o} | {p} | {o + p} |")
    out.append(f"| all | | {sum(1 for r in rows if not r['parked'])} | {sum(1 for r in rows if r['parked'])} | {len(rows)} |")

    def head(r):
        f = r["file"].replace("Source/", "")
        return f"| {r['addr']} | {f} | {r.get('nd', '?')} | {'P' if r['parked'] else ''} | {r['cat']} "

    sing = [r for r in rows if r["verdict"] == "single"]
    if sing:
        out += ["", "## single", "",
                "Grouped by the shape of the first matching pick (the kind of instruction it writes in our code)",
                "and what lies between it and the previous rr pick (loop back-edge, setcc, call). Common shapes",
                "point to a common missing (or extra) construct.", ""]
        groups = {}
        for r in sing:
            groups.setdefault(shape(r), []).append(r)
        out += ["| shape | WIPs |", "|---|---|"]
        for g, rs in sorted(groups.items(), key=lambda x: (-len(x[1]), x[0])):
            out.append(f"| {g} | {len(rs)} |")
        for g, rs in sorted(groups.items(), key=lambda x: (-len(x[1]), x[0])):
            out += ["", f"### {g} ({len(rs)})", "",
                    "| WIP | file | dist | parked | triage | matching shifts | statement (first hit) | previous rr pick |",
                    "|---|---|---|---|---|---|---|---|"]
            for r in rs:
                h = min(r["hits"], key=lambda x: x["pick"])
                w = r.get("window", {}).get("from")
                warn = " (hook and pickdiff count the picks differently: N may be off by one)" \
                    if any(x.startswith("warning:") for x in r.get("notes", [])) else ""
                out.append(head(r) + f"| {' '.join(spec_txt(x) for x in r['hits'])}{warn} | {stmt(h)} | "
                           + (stmt(w) + (" (merged away)" if w["gone"] else "") if w else "(function start)") + " |")
    pr = [r for r in rows if r["verdict"] == "pair"]
    if pr:
        out += ["", "## pair", "", "| WIP | file | dist | parked | triage | matching pairs | statements |",
                "|---|---|---|---|---|---|---|"]
        for r in pr:
            ps = r["hits"]
            out.append(head(r) + f"| {'; '.join(' '.join(spec_txt(x) for x in p) for p in ps[:4])}"
                       + (f" (+{len(ps) - 4})" if len(ps) > 4 else "")
                       + f" | {' / '.join(stmt(x) for x in ps[0])} |")
    cl = [r for r in rows if r["verdict"] == "closer"]
    if cl:
        out += ["", "## closer", "", "| WIP | file | dist | parked | triage | best shift -> dist | statement | pickdiff |",
                "|---|---|---|---|---|---|---|---|"]
        for r in sorted(cl, key=lambda r: r["best"]["dist"]):
            b = r["best"]
            out.append(head(r) + f"| {b['spec']} -> {b['dist']} | {' / '.join(stmt(x) for x in b['picks'])} | "
                       f"{'; '.join(r.get('notes', [])).replace('no break and no differing rr pick: no pair window', 'no pair window')} |")
    no = [r for r in rows if r["verdict"] == "no"]
    if no:
        out += ["", "## no", "", "No cursor shift lowers the distance: colour order (raforce), busy set / split loads",
                "(`pickdiff -s`) or block order (jumps/blocks), not the rr count.", "",
                "| WIP | file | dist | parked | triage | rr picks | pickdiff |", "|---|---|---|---|---|---|---|"]
        for r in no:
            nt = [x.replace("no break and no differing rr pick: no pair window", "no pair window") for x in r.get("notes", [])]
            out.append(head(r) + f"| {r.get('rr', '?')} | {'; '.join(nt) or '-'} |")
    bad = [r for r in rows if r["verdict"] in ("fail", "timeout", "matched")]
    if bad:
        out += ["", "## not scanned to the end", "", "| WIP | file | dist | parked | triage | verdict | why |",
                "|---|---|---|---|---|---|---|"]
        for r in bad:
            e = (r.get("error") or "").replace("|", "\\|").replace("\n", " ")[:160]
            out.append(head(r) + f"| {r['verdict']} | {e} |")
    gone = [r for r in rows if r["now"] != "WIP"]
    if gone:
        out += ["", "Since the scan: " + ", ".join(f"{r['addr']} ({r['now'] or 'marker gone'})" for r in gone)]
    open(DOC, "w").write("\n".join(out) + "\n")
    print(f"# wrote {os.path.relpath(DOC, ROOT)} ({len(rows)} WIPs)")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("addrs", nargs="*")
    ap.add_argument("--list")
    ap.add_argument("--limit", type=int, help="only the first N of the list")
    ap.add_argument("-w", type=int, default=2, help="WIPs in parallel")
    ap.add_argument("-j", type=int, default=6, help="compiles per WIP")
    ap.add_argument("--timeout", type=int, default=1500, help="seconds per WIP")
    ap.add_argument("--before", type=int, default=12)
    ap.add_argument("--after", type=int, default=4)
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--retry", action="store_true", help="rescan fail/timeout entries")
    ap.add_argument("--md", action="store_true", help="only rewrite docs/pick_scan.md")
    ap.add_argument("--one", help=argparse.SUPPRESS)
    ap.add_argument("--json", help=argparse.SUPPRESS)
    a = ap.parse_args()
    if a.one:
        res = worker(os.path.abspath(a.addrs[0]), int(a.one, 16), a.j, a.before, a.after, a.timeout)
        json.dump(res, open(a.json, "w"), indent=1)
        return
    targets = read_list(a.list) if a.list else []
    targets += [(int(x, 16), "") for x in a.addrs]
    if a.limit:
        targets = targets[:a.limit]
    if not a.md:
        scan(targets, a)
    order = [va for va, _ in targets] if targets else sorted(int(k, 16) for k in load_cache())
    write_doc(order, dict(targets))


if __name__ == "__main__":
    main()
