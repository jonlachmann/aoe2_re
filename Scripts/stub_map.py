#!/usr/bin/env python3
"""Map every native link stub to the function that should have satisfied it.

Scripts/build_matched.sh fills each symbol no matched object defines with a stub returning 0.
Most of those functions do have a body in Source/, under another class name or signature. This
script pairs the two and ranks the classes by how many stubs each fold would clear.

Read-only for the shared tree: it writes only to build/stub_map/ (git-ignored). It never runs
build_matched.sh and never touches build/matched/, build/vc6/ or Scripts/matched_*.cpp, so it is
safe to run next to the matching agents.

  ./venv/bin/python Scripts/stub_map.py                 compile what changed, then report
  ./venv/bin/python Scripts/stub_map.py --class TPanel  every stub that belongs to one class
  ./venv/bin/python Scripts/stub_map.py --cold          rank by the stubs whose callers no matching agent is likely to edit
  ./venv/bin/python Scripts/stub_map.py --check F...    are these files safe to edit now? exit 1 if one is hot
  options: --jobs N (default 4, niced), --no-compile, --top N, --hot-hours N (default 3)

Kinds:
  view       body defined natively, under another class (or free function) name: fold the view
  signature  same qualified name, other parameters / constness: fix the declaration
  hidden     body in Source/, but no native definition (e.g. inside #ifndef MATCHED_NATIVE)
  member     no address in the name (virtual slot, ctor, dtor); same-named definition listed if any
  no_body    address in the name, but function_map.json has no file for it (mostly CRT)
  import     free symbol without an address: Win32 / COM / C runtime

"Hot" files are those a matching agent may be editing: they hold a WIP_FUNC, are dirty, or were
committed in the last --hot-hours (on this branch or main). A header is hot too when a TU with a WIP_FUNC
includes it, since a new name there can shift that WIP's codegen. A stub is cold when no file that calls it
is hot, nor the file that declares the class name it is called by.
Two warnings the counts cannot show:
  endless recursion   a definition whose every path calls itself (a forwarder pointed at its own name):
                      it satisfies the linker, so it is not a stub, but it can never return
  shared address      the original linker merged identical small functions, so one address can serve
                      unrelated classes (0x4A2060: panel name, score, volume). Do not point another class
                      at that body: natively the member offsets differ. Listed as "shared" below.
Output: build/stub_map/stubs.json (every stub) and build/stub_map/report.md.
"""
import argparse
import collections
import concurrent.futures
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "build", "stub_map")
# same flags as Scripts/build_matched.sh: inlining decides which symbols stay undefined
CFLAGS = ["-x", "c++", "-std=c++98", "-DMATCHED_NATIVE", "-fms-extensions",
          "-Wno-cast-pointer-to-smaller-type", "-fno-stack-protector",
          "-fno-strict-aliasing", "-fwrapv", "-ffp-contract=off", "-ffp-eval-method=double"]
INCLUDES = ["Source"] + ["Source/" + d for d in
                         ("lifted", "host", "ui", "game", "gfx", "sim", "app", "crt", "engine-late")]
# symbols build_matched.sh leaves to the system libraries
with open(os.path.join(ROOT, "Scripts", "host_symbols.txt")) as f:
    ALLOW = {w for line in f if not line.startswith("#") for w in line.split()}
PE_ALIASES = "Source/host/matched_pe_aliases.cpp"
NATIVE = ["Source/host/matched_crt.cpp", "Source/host/matched_files.cpp"]
KINDS = ("view", "signature", "hidden", "member", "no_body", "import")


def run(cmd):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)


def obj_path(src):
    return os.path.join(OUT, "obj", src.replace("/", "_")[:-4] + ".o")


def deps(src):
    """repo-relative files src read when it was compiled (clang -MMD list), itself included"""
    text = open(obj_path(src) + ".d").read().split(":", 1)[1]
    return {os.path.normpath(d) for d in text.replace("\\\n", " ").split()}


def stale(src, obj):
    """True unless obj is newer than src and every header it read (clang -MMD list)."""
    try:
        t = os.path.getmtime(obj)
        os.path.getmtime(obj + ".rec")
        return any(os.path.getmtime(os.path.join(ROOT, d)) > t for d in deps(src) | {src})
    except (OSError, IndexError):
        return True


def compile_one(src):
    obj = obj_path(src)
    if not stale(src, obj):
        return src, None
    head = "".join(open(os.path.join(ROOT, src), errors="replace").readlines()[:40])
    opt = "-O0" if re.search(r"^// VC6_FLAGS:.*/Od", head, re.M) else "-O2"
    # compile to a temporary name: an interrupted run must not leave a half-written object
    r = run(["nice", "-n", "15", "clang++"] + CFLAGS + ["-Wno-everything", "-Winfinite-recursion", opt, "-MMD", "-MF", obj + ".d"]
            + ["-I" + i for i in INCLUDES] + ["-c", src, "-o", obj + ".tmp"])
    if r.returncode:
        if os.path.exists(obj):
            os.remove(obj)
        return src, r.stderr.strip()[:300] or "failed"
    with open(obj + ".rec", "w") as f:
        f.writelines(line + "\n" for line in r.stderr.splitlines() if "-Winfinite-recursion" in line)
    os.replace(obj + ".tmp", obj)
    return src, None


def nm(src):
    und, dfn = set(), set()
    r = run(["nm", "-g", obj_path(src)])
    for line in r.stdout.splitlines():
        p = line.split()
        if len(p) < 2:
            continue
        (und if p[-2] == "U" else dfn).add(p[-1])
    return src, und, dfn


def demangle(syms):
    """Mach-O symbols carry one extra leading underscore; c++filt wants it gone."""
    syms = sorted(syms)
    r = subprocess.run(["c++filt", "-n"], input="\n".join(s[1:] if s.startswith("_") else s for s in syms),
                       capture_output=True, text=True, check=True)
    names = r.stdout.splitlines()
    if len(names) != len(syms):
        sys.exit("c++filt returned %d names for %d symbols" % (len(names), len(syms)))
    return dict(zip(syms, names))


def split_name(dem):
    """'A::B_4058C0(int) const' -> (class 'A', method 'B_4058C0', address or None)"""
    qual = dem.split("(", 1)[0]
    cls, _, meth = qual.rpartition("::")
    m = re.search(r"_([0-9A-Fa-f]{6})(?:_\d+)?$", meth) or re.search(r"_([0-9A-Fa-f]{6})$", cls)
    return cls, meth, int(m.group(1), 16) if m else None


def accessor(path, addr, cache={}):
    """True if the body marked with addr is one short statement: the kind the linker merges across classes"""
    if path not in cache:
        cache[path] = open(os.path.join(ROOT, path), errors="replace").read()
    m = re.search(r"_FUNC\(0x0*%X\)[^{;]*\{([^{}]*)\}" % addr, cache[path], re.I)
    return bool(m) and m.group(1).count(";") <= 1 and "(" not in re.sub(r"\(\(?\w+[ *]*\)|\(\(int\)[^()]*\)", "", m.group(1))


def git_files(*args):
    return {f for f in run(["git"] + list(args)).stdout.splitlines() if f}


def hot_files(sources, hours, includes):
    """{file: why it is hot}"""
    hot = {}
    refs = ["HEAD"] + (["main"] if run(["git", "rev-parse", "-q", "--verify", "main"]).returncode == 0 else [])
    for f in git_files("log", "--since=%d hours ago" % hours, "--name-only", "--format=", *refs):
        hot[f] = "committed in the last %d h" % hours
    # dirty in any checkout: the agents may be editing the main one while this runs in a worktree
    for line in run(["git", "worktree", "list", "--porcelain"]).stdout.splitlines():
        if line.startswith("worktree "):
            tree = line[len("worktree "):]
            if os.path.realpath(tree) != os.path.realpath(ROOT):
                for f in git_files("-C", tree, "diff", "--name-only", "HEAD"):
                    hot[f] = "uncommitted edits in " + tree
    for s in sources:
        if re.search(r"^\s*(?://\s*)?WIP_FUNC\(0x", open(os.path.join(ROOT, s), errors="replace").read(), re.M):
            hot[s] = "has a WIP_FUNC"
            for h in includes.get(s, set()) - {s}:
                hot.setdefault(h, "included by %s, which has a WIP_FUNC" % s)
    return hot


def declared_in(files):
    """{class name: files that define it}"""
    where = collections.defaultdict(set)
    for f in files:
        text = open(os.path.join(ROOT, f), errors="replace").read()
        for m in re.finditer(r"^\s*(?:class|struct)\s+(\w+)\s*(?::[^;{]*)?\{", text, re.M):
            where[m.group(1)].add(f)
    return where


def classify(sym, dem, by_addr, by_qual, body_file):
    cls, meth, addr = split_name(dem)
    e = {"symbol": sym, "name": dem, "class": cls, "address": "0x%X" % addr if addr else None,
         "body": body_file.get(addr), "defs": []}
    same = by_qual.get((cls, meth), [])
    if addr:
        # a same-named definition is the closest answer, else any definition of that address
        if same:
            e["kind"], e["defs"] = "signature", same
        elif by_addr.get(addr):
            e["kind"], e["defs"] = "view", by_addr[addr]
        else:
            e["kind"] = "hidden" if e["body"] else "no_body"
    elif cls or dem.startswith(("vtable for", "typeinfo")):
        e["kind"], e["defs"] = "member", same
    else:
        e["kind"] = "import"
    return e


def write_report(entries, groups, failed, recursive, args):
    c = collections.Counter(e["kind"] for e in entries)
    head = run(["git", "rev-parse", "--short", "HEAD"]).stdout.strip()
    lines = ["# Native link stubs", "", "Generated by Scripts/stub_map.py at %s. %d stubs." % (head, len(entries)), ""]
    cold = collections.Counter(e["kind"] for e in entries if e["cold"])
    lines += ["- %s: %d (%d cold)" % (k, c[k], cold[k]) for k in KINDS]
    if failed:
        lines += ["", "**%d TUs did not compile; the counts are incomplete:**" % len(failed)]
        lines += ["- %s" % f for f in sorted(failed)]
    shared = sorted({(e["address"], e["owner"]) for e in entries if e.get("shared")})
    lines += ["", "Shared one-line bodies among them (check the class before folding): %d addresses, %d stubs" % (
        len({a for a, _ in shared}), sum(1 for e in entries if e.get("shared")))]
    if recursive:
        lines += ["", "**Endless recursion, %d definitions:**" % len(recursive)] + ["- " + x for x in recursive]
    lines += ["", "## Classes by stubs cleared", "",
              "Owner = the class that defines the body. Views = names the callers use instead.", "",
              "| owner | stubs | cold stubs | caller files (hot) | views |", "|---|---|---|---|---|"]
    for g in groups[:args.top]:
        views = ", ".join("%s (%d)" % v for v in g["views"].most_common(4))
        if len(g["views"]) > 4:
            views += ", +%d more" % (len(g["views"]) - 4)
        lines.append("| %s | %d | %d | %d (%d) | %s |" % (
            g["owner"], g["n"], g["cold"], len(g["files"]), len(g["hot"]), views))
    text = "\n".join(lines) + "\n"
    with open(os.path.join(OUT, "report.md"), "w") as f:
        f.write(text)
    return text


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--no-compile", action="store_true")
    ap.add_argument("--top", type=int, default=30)
    ap.add_argument("--hot-hours", type=int, default=3)
    ap.add_argument("--cold", action="store_true")
    ap.add_argument("--class", dest="cls")
    ap.add_argument("--check", nargs="+", metavar="FILE")
    args = ap.parse_args()
    os.makedirs(os.path.join(OUT, "obj"), exist_ok=True)

    fmap = json.load(open(os.path.join(ROOT, "data", "function_map.json")))
    body_file = {int(r["address"], 16): r["file"] for r in fmap if r.get("file")}
    sources = sorted({r["file"] for r in fmap if r.get("state") in ("matched", "wip") and r.get("file")})
    tus = sources + [PE_ALIASES] + NATIVE

    failed = {}
    with concurrent.futures.ThreadPoolExecutor(args.jobs) as ex:
        if not args.no_compile:
            failed = {s: err for s, err in ex.map(compile_one, tus) if err}
        tables = list(ex.map(nm, [s for s in tus if os.path.exists(obj_path(s))]))
    # what the native host files import is the host's by construction, as in build_matched.sh
    ALLOW.update(s for src, und, _ in tables if src in NATIVE for s in und)
    missing = [s for s in tus if not os.path.exists(obj_path(s)) and s not in failed]
    failed.update((s, "no object") for s in missing)

    users, definers = collections.defaultdict(set), collections.defaultdict(set)
    for src, und, dfn in tables:
        for s in und:
            users[s].add(src)
        for s in dfn:
            definers[s].add(src)
    stubs = {s for s in users if s not in definers and s not in ALLOW and not s.startswith("_g_")
             and s != "_gTab_741758"}
    dem = demangle(stubs | set(definers))
    by_addr, by_qual = collections.defaultdict(list), collections.defaultdict(list)
    for s, files in definers.items():
        cls, meth, addr = split_name(dem[s])
        d = {"name": dem[s], "files": sorted(files)}
        by_qual[(cls, meth)].append(d)
        if addr:
            by_addr[addr].append(d)

    includes = {s: deps(s) for s in tus if os.path.exists(obj_path(s) + ".d")}
    hot = hot_files(sources, args.hot_hours, includes)
    if args.check:
        for f in args.check:
            f = os.path.relpath(os.path.join(ROOT, f), ROOT)
            print("%-4s %s%s" % ("HOT" if f in hot else "cold", f, "  (%s)" % hot[f] if f in hot else ""))
            failed.update({f: "hot"} if f in hot else {})
        sys.exit(1 if failed else 0)
    where = declared_in(sorted(set().union(*includes.values()) | set(sources)))
    entries, grouped = [], {}
    e_classes = collections.defaultdict(set)   # address -> every class it is called or defined under
    for s in stubs | set(definers):
        cls, _, addr = split_name(dem[s])
        if addr:
            e_classes["0x%X" % addr].add(cls)
    for s in sorted(stubs):
        e = classify(s, dem[s], by_addr, by_qual, body_file)
        e["users"] = sorted(users[s])
        seen = set().union(*(includes.get(u, set()) for u in users[s]))
        e["cold"] = not (users[s] | (where[e["class"]] & seen)) & hot.keys()
        if e["kind"] == "hidden" and e["body"] in hot:   # the fix is an edit to the body's own file
            e["cold"] = False
        entries.append(e)
        if e["kind"] not in ("view", "signature"):
            continue
        # owner: where the code really lives; prefer the definition in the mapped file
        d = next((d for d in e["defs"] if e["body"] in d["files"]), e["defs"][0])
        e["owner"] = split_name(d["name"])[0] or "(free function)"
        g = grouped.setdefault(e["owner"], {"owner": e["owner"], "n": 0, "cold": 0, "files": set(),
                                            "views": collections.Counter()})
        e["shared"] = bool(e["body"]) and len(e_classes[e["address"]]) > 2 and accessor(e["body"], int(e["address"], 16))
        g["n"] += 1
        g["cold"] += e["cold"]
        g["files"].update(e["users"])
        g["views"][e["class"] or "(free function)"] += 1
    for g in grouped.values():
        g["hot"] = g["files"] & hot.keys()
    groups = sorted(grouped.values(), key=lambda g: (-g["n"], g["owner"]))
    if args.cold:
        groups = sorted((g for g in groups if g["cold"]), key=lambda g: (-g["cold"], g["owner"]))

    with open(os.path.join(OUT, "stubs.json"), "w") as f:
        json.dump(entries, f, indent=1)
    recursive = sorted({x.split(": warning")[0] for s in tus if os.path.exists(obj_path(s) + ".rec")
                        for x in open(obj_path(s) + ".rec")})
    text = write_report(entries, groups, failed, recursive, args)
    if args.cls:
        for e in entries:
            if args.cls in (e["class"], e.get("owner")):
                print("%-9s %s%s\n    defined: %s\n    used in: %s" % (
                    e["kind"], e["name"], "   [shared]" if e.get("shared") else "", "; ".join(d["name"] for d in e["defs"]) or e["body"] or "-",
                    ", ".join(u + ("*" if u in hot else "") for u in e["users"])))
        print("(* = hot file)")
    else:
        print(text)
    if failed:
        sys.exit(1)


if __name__ == "__main__":
    main()
