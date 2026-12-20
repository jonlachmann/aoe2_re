#!/usr/bin/env python3
"""Dry-run fold planner (docs/type_consolidation.md, "Cleanup batch 8" / "Cleanup batch 9").

    ./venv/bin/python Scripts/types/foldplan.py CLASS VIEW[,VIEW...] [--noop REGEX] [--down A,B] [-j 3]

For every VIEW runs `rename.py --dry fold CLASS VIEW` (in parallel) and rates the fold by its effect on the
pointer-cast count (measure.py's token scan): net = casts on added lines - casts on removed lines - added casts
to CLASS whose operand matches --noop (casts that become no-ops, e.g. 'this|panel|parent', which a later
`uncast --all` drops). Prints one line per view, best (most negative) first; REFUSED views with the reason.
Fold the views with net <= 0 (one `fold CLASS V1 V2 ...` op), then `uncast --all --remap`.
"""
import argparse
import concurrent.futures as cf
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
import measure as M  # noqa: E402


def rate(cls, view, noop, down, header=None):
    cmd = [sys.executable, os.path.join(HERE, "rename.py"), "--root", ROOT, "--dry", "fold", cls, view]
    if down:
        cmd += ["--down", down]
    if header:
        cmd += ["--header", header]
    env = dict(os.environ, TYPES_ALLOW_REPO=os.environ.get("TYPES_ALLOW_REPO", "1"))
    p = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT, env=env)
    out = p.stdout + p.stderr
    if "FAILED" in out or p.returncode:
        msg = [l for l in out.splitlines() if l.strip()][:3]
        return view, None, " | ".join(msg)[:300]
    add = rem = nop = 0
    for l in out.splitlines():
        if l.startswith("+") and not l.startswith("+++"):
            t = M.COMMENT.sub(" ", l[1:])
            add += len(M.PTR_CAST.findall(t))
            if noop:
                for m in re.finditer(r"\(\s*(?:class\s+)?" + re.escape(cls) + r"\s*\*\s*\)\s*([\w>.\-\[\]()]+)", t):
                    if noop.search(m.group(1)):
                        nop += 1
        elif l.startswith("-") and not l.startswith("---"):
            rem += len(M.PTR_CAST.findall(M.COMMENT.sub(" ", l[1:])))
    uses = re.search(r": (\d+) member uses", out)
    return view, (add - rem - nop, add, rem, nop, int(uses.group(1)) if uses else 0), ""


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cls")
    ap.add_argument("views", help="comma list (or @FILE)")
    ap.add_argument("--noop", default="", help="regex: operands whose added (CLASS*) cast is a no-op")
    ap.add_argument("--down", default=None)
    ap.add_argument("--header", default=None, help="CLASS's definition file (rename.py fold --header)")
    ap.add_argument("-j", type=int, default=3)
    a = ap.parse_args()
    views = open(a.views[1:]).read().replace("\n", ",") if a.views.startswith("@") else a.views
    views = [v.strip() for v in views.split(",") if v.strip()]
    noop = re.compile(a.noop) if a.noop else None
    with cf.ThreadPoolExecutor(a.j) as ex:
        res = list(ex.map(lambda v: rate(a.cls, v, noop, a.down, a.header), views))
    res.sort(key=lambda r: (r[1] is None, r[1][0] if r[1] else 0))
    print("view net (added, removed, no-op, member uses)")
    for v, n, why in res:
        print(v, n if n else "REFUSED", why)


if __name__ == "__main__":
    main()
