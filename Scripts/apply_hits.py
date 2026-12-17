#!/usr/bin/env python3
"""Apply Scripts/guided_search.py hits to Source/, run the commit gate, and commit (no agent needed).

    ./venv/bin/python Scripts/apply_hits.py --dry            # list what would be applied
    ./venv/bin/python Scripts/apply_hits.py                  # matches only
    ./venv/bin/python Scripts/apply_hits.py --drops          # also big drops (>= --min-share and >= --min-abs blk)
    ./venv/bin/python Scripts/apply_hits.py --no-commit      # apply + gate, leave the result uncommitted

Reads build/study/gsearch/results.json (guided_search VERSION >= 7: base_body / best_body). For each hit:
  - skip it when its TU has uncommitted changes (another agent's), or when the function body is no longer the
    body that was searched (stale);
  - replace the body with best_body; a match flips WIP_FUNC -> MATCH_FUNC; both get a dated comment line;
  - TU gate: match.py on the TU (no MATCH lost; the hit matches / reaches its blk), the native clang check,
    check_calls.py 0 MATCH mismatches. A TU that fails is restored and its hits are retried one at a time.
Then the full gate: match.py over everything ([N/N]) and Scripts/build_matched.sh. If it fails, every applied
TU is restored and nothing is committed. Otherwise one commit per TU, staging only that TU plus its matched
addresses' data/parked.json entries (edited on the index blob, so other agents' lines there stay unstaged).
Scripts/matched_*.cpp, which build_matched.sh regenerates, are never staged.
"""
import argparse
import collections
import datetime
import hashlib
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import permute as P      # noqa: E402

PY = os.path.join(ROOT, "venv", "bin", "python")
RESULTS = os.path.join(ROOT, "build", "study", "gsearch", "results.json")
PARKED = "data/parked.json"
TODAY = datetime.date.today().isoformat()
CLANG = ["clang++", "-x", "c++", "-std=c++98", "-w", "-O2", "-DMATCHED_NATIVE", "-fms-extensions",
         "-Wno-cast-pointer-to-smaller-type", "-fno-stack-protector"] + [
         "-ISource" + s for s in ("", "/lifted", "/host", "/ui", "/game", "/gfx", "/sim", "/app", "/crt", "/engine-late")]
TRAILER = "\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\n"


def run(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, **kw)


def git(*a, inp=None):
    r = subprocess.run(["git", *a], cwd=ROOT, capture_output=True, text=True, input=inp)
    if r.returncode:
        raise RuntimeError(f"git {' '.join(a)}: {r.stderr.strip()}")
    return r.stdout


def dirty(path):
    return bool(git("status", "--porcelain", "--", path).strip())


def sha(s):
    return hashlib.sha1(s.encode()).hexdigest()


def tu_status(cpp):
    """match.py on one TU -> (ok_count, total, {va: ('OK'|blk int)})."""
    out = run([PY, "Scripts/match.py", cpp]).stdout
    m = re.search(r"\[(\d+)/(\d+)\] MATCH_FUNCs OK", out)
    st = {}
    for l in out.splitlines():
        mm = re.match(r"MATCH_FUNC (0x[0-9A-F]+) \S+: OK", l)
        if mm:
            st[int(mm.group(1), 16)] = "OK"
        mm = re.match(r"WIP_FUNC (0x[0-9A-F]+) .*?blk (\d+)", l)
        if mm:
            st[int(mm.group(1), 16)] = int(mm.group(2))
    return (int(m.group(1)), int(m.group(2)), st) if m else (None, None, st)


def edit(text, h):
    """Apply one hit to the TU text -> new text, or raise ValueError(reason)."""
    va = int(h["addr"], 16)
    marker = re.search(r"^[^\n]*\bWIP_FUNC\(\s*0x0*%X\s*\)[^\n]*\n" % va, text, re.I | re.M)
    if not marker:
        raise ValueError("no WIP_FUNC marker")
    _, b0, b1 = P.find_function(text, va)
    if sha(text[b0:b1]) != h["base_body"]:
        raise ValueError("stale: the body changed since it was searched")
    muts = "; ".join(h.get("muts", []))[:300]
    if h["status"] == "match":
        note = f"// guided search {TODAY}: MATCH via {muts}\n"
    else:
        note = f"// guided search {TODAY}: blk {h['base_blk']} -> {h['best_blk']} via {muts}\n"
    new = text[:b0] + h["best_body"] + text[b1:]
    ms, me = marker.start(), marker.end()
    line = text[ms:me]
    if h["status"] == "match":
        line = re.sub(r"\bWIP_FUNC\(", "MATCH_FUNC(", line, count=1)
    return new[:ms] + note + line + new[me:]


def gate_tu(cpp, hits, before):
    """True when the TU passes: no MATCH lost, every hit reached, native compile, check_calls clean."""
    ok, total, st = tu_status(cpp)
    if ok is None or ok != total or total < before[1]:
        return False, f"match.py: [{ok}/{total}] (was [{before[0]}/{before[1]}])"
    for h in hits:
        va = int(h["addr"], 16)
        want = "OK" if h["status"] == "match" else h["best_blk"]
        got = st.get(va)
        if want == "OK" and got != "OK" or want != "OK" and (not isinstance(got, int) or got > want):
            return False, f"{h['addr']}: got {got}, expected {want}"
    r = run(CLANG + ["-c", cpp, "-o", "/dev/null"])
    if r.returncode:
        return False, "native clang check: " + r.stderr.strip()[-300:]
    r = run([PY, "Scripts/check_calls.py", cpp])
    if not re.search(r"\b0 MATCH mismatches", r.stdout):
        return False, "check_calls: " + r.stdout.strip()[-300:]
    return True, ""


def parked_without(text, addrs):
    """parked.json text with the given entries removed (None if the file doesn't round-trip exactly)."""
    obj = json.loads(text)
    if json.dumps(obj, indent=1) + "\n" != text:
        return None
    for a in addrs:
        obj.pop(a, None)
    return json.dumps(obj, indent=1) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("addrs", nargs="*", help="only these hits (default: all)")
    ap.add_argument("--drops", action="store_true", help="also apply big drops")
    ap.add_argument("--min-share", type=float, default=0.3, help="--drops: minimum relative blk drop")
    ap.add_argument("--min-abs", type=int, default=5, help="--drops: minimum absolute blk drop")
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--no-commit", action="store_true")
    args = ap.parse_args()

    res = json.load(open(RESULTS))
    want = {a.upper().replace("0X", "0x") for a in args.addrs}
    hits = []
    for r in res.values():
        if want and r["addr"] not in want or not r.get("best_body") or not r.get("base_body"):
            continue
        b, n = r.get("base_blk") or 0, r.get("best_blk") or 0
        if r.get("status") == "match" or args.drops and r.get("status") == "closer" and \
                b - n >= args.min_abs and b - n >= args.min_share * b and \
                (r.get("best_diff") or 0) <= (r.get("base_diff") or 0):   # the flat count must not grow
            hits.append(r)
    by_tu = collections.defaultdict(list)
    for h in hits:
        by_tu[h["file"]].append(h)
    print(f"{len(hits)} hits in {len(by_tu)} TUs")

    skipped, applied, orig = [], {}, {}
    for cpp, hs in sorted(by_tu.items()):
        if dirty(cpp):
            skipped += [(h["addr"], "TU has uncommitted changes") for h in hs]
            continue
        text = open(os.path.join(ROOT, cpp)).read()
        good = []
        for h in hs:
            try:
                edit(text, h)
                good.append(h)
            except ValueError as e:
                skipped.append((h["addr"], str(e)))
        if not good:
            continue
        if args.dry:
            for h in good:
                print(f"  would apply {h['addr']} {h['status']} {h['base_blk']} -> {h['best_blk']}  {cpp}")
            continue
        before = tu_status(cpp)
        orig[cpp] = text

        def try_set(hs2):
            t = text
            for h in sorted(hs2, key=lambda h: -P.find_function(t, int(h["addr"], 16))[1]):
                t = edit(t, h)
            open(os.path.join(ROOT, cpp), "w").write(t)
            return gate_tu(cpp, hs2, before)
        ok, why = try_set(good)
        kept = good if ok else []
        if not ok and len(good) > 1:              # retry one at a time, keep the ones that pass together
            for h in good:
                ok1, why1 = try_set(kept + [h])
                if ok1:
                    kept.append(h)
                else:
                    skipped.append((h["addr"], why1))
            if kept:
                ok, why = try_set(kept)
        elif not ok:
            skipped.append((good[0]["addr"], why))
        if kept and ok:
            applied[cpp] = kept
            print(f"  {cpp}: " + ", ".join(f"{h['addr']} {h['status']}" for h in kept))
        else:
            open(os.path.join(ROOT, cpp), "w").write(text)
            orig.pop(cpp)
    for a, why in skipped:
        print(f"  skip {a}: {why}")
    if args.dry or not applied:
        return

    def restore():
        for cpp, t in orig.items():
            open(os.path.join(ROOT, cpp), "w").write(t)
        print("full gate failed: all applied TUs restored, nothing committed")
    full = run([PY, "Scripts/match.py"]).stdout
    m = re.search(r"\[(\d+)/(\d+)\] MATCH_FUNCs OK", full)
    if not m or m.group(1) != m.group(2):
        print("full match.py:", (m.group(0) if m else full[-400:]))
        return restore()
    b = run(["sh", "Scripts/build_matched.sh"])
    if b.returncode:
        print("build_matched.sh:", b.stderr[-400:])
        return restore()
    print(f"full gate: {m.group(0)}, build_matched.sh ok")
    if args.no_commit:
        return

    if git("diff", "--cached", "--name-only").strip():
        print("the index already has staged changes (another agent's); not committing. Applied TUs left in place.")
        return
    for cpp, hs in sorted(applied.items()):
        matched = [h["addr"] for h in hs if h["status"] == "match"]
        git("add", "--", cpp)
        if matched:
            idx = git("show", ":" + PARKED)
            new_idx = parked_without(idx, matched)
            if new_idx is not None and new_idx != idx:
                blob = git("hash-object", "-w", "--stdin", inp=new_idx).strip()
                git("update-index", "--cacheinfo", f"100644,{blob},{PARKED}")
                wt = open(os.path.join(ROOT, PARKED)).read()
                new_wt = parked_without(wt, matched)
                if new_wt is not None:
                    open(os.path.join(ROOT, PARKED), "w").write(new_wt)
        staged = set(git("diff", "--cached", "--name-only").split())
        if not staged <= {cpp, PARKED}:
            print(f"unexpected staged paths {sorted(staged)}; stopping")
            return
        parts = [f"{h['addr']} -> MATCH" if h["status"] == "match" else f"{h['addr']} blk {h['base_blk']} -> {h['best_blk']}"
                 for h in hs]
        kinds = sorted({k for h in hs for k in h.get("hit_kinds", {})})
        msg = f"{', '.join(parts)} (guided search: {', '.join(kinds)})" + "\n\n" + "\n".join(
            f"{h['addr']}: " + "; ".join(h.get("muts", [])) for h in hs) + TRAILER
        git("commit", "-q", "-m", msg)
        print("  committed", git("log", "-1", "--format=%h %s").strip())


if __name__ == "__main__":
    main()
