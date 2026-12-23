#!/usr/bin/env python3
"""audit64.py [FILE...]: what still assumes 4-byte pointers in the native build.

1. casts between a pointer and a 32-bit integer (the value is cut), per file
2. views: classes one object is cast between, whose same-named original offsets (field_1a0 -> +0x1A0) land at
   different places in a 64-bit build
Writes build/matched/audit64.json; prints the totals and the worst entries."""
import collections, json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FLAGS = ["-x", "c++", "-std=c++98", "-DMATCHED_NATIVE", "-fms-extensions", "-fsyntax-only", "-w"] + \
        ["-I%s/Source" % R] + ["-I%s/Source/%s" % (R, d) for d in "ui game gfx sim app crt engine-late host lifted".split()]
CUT = ["-Wpointer-to-int-cast", "-Wvoid-pointer-to-int-cast", "-Wint-to-pointer-cast", "-Wint-to-void-pointer-cast"]
FIELD = re.compile(r"^\s*(\d+)(?::[\d-]+)? \|   (\S.*?) (\w+)$")
CAST = re.compile(r"(?:CStyleCast|CXXReinterpretCast)Expr .*? '(?:const )?(?:class |struct )?(\w+) \*' (?:<BitCast>|reinterpret_cast<)")
SRC = re.compile(r"'(?:const )?(?:class |struct )?(\w+) \*(?:const)?'")


def run(f):
    warn = [w for w in FLAGS if w != "-w"] + ["-Wno-everything"] + CUT + ["-ferror-limit=0", "-fno-caret-diagnostics"]
    cc = os.environ.get("CC", "clang++")
    p = subprocess.run([cc] + warn + [f], capture_output=True, text=True, errors="replace", cwd=R)
    cuts = re.findall(r"^(\S+?):(\d+):\d+: (?:warning|error): (.*?) \[-W", p.stderr, re.M)
    cuts += [(a, b, c) for a, b, c in re.findall(r"^(\S+?):(\d+):\d+: error: (cast from pointer.*)$", p.stderr, re.M)]
    p = subprocess.run([cc] + FLAGS + ["-Xclang", "-fdump-record-layouts-complete", f], capture_output=True, text=True, errors="replace", cwd=R)
    lay, cur = {}, None
    for l in p.stdout.split("\n"):
        m = re.match(r"^\s*0 \| (?:class|struct) (\w+)$", l)
        if m:
            cur = m[1]
            continue
        m = FIELD.match(l)
        if m and cur:
            k = re.search(r"_([0-9a-fA-F]{1,4})$", m[3])
            if k:
                lay.setdefault(cur, {})[int(k[1], 16)] = (int(m[1]), m[3], m[2])
    pairs, want = collections.Counter(), None
    q = subprocess.Popen([cc] + FLAGS + ["-Xclang", "-ast-dump", "-fno-color-diagnostics", f], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True, errors="replace", cwd=R)
    for l in q.stdout:
        if want:
            s = SRC.search(l)
            if s and s[1] != want and s[1] not in ("void", "char", "int", "short", "long", "float"):
                pairs[s[1], want] += 1
            if s or "void *" in l or "int" in l:
                want = None
        m = CAST.search(l)
        if m and m[1] not in ("void", "char", "int", "short", "long", "float"):
            want = m[1]
    q.wait()
    return f, sorted(set(cuts)), lay, pairs


def main():
    files = sys.argv[1:] or [l.strip() for l in open(R + "/build/matched/tus.txt") if l.strip()]
    files = [f if f.startswith("Source") else os.path.relpath(f, R) for f in files]
    with ThreadPoolExecutor(8) as ex:
        res = list(ex.map(run, files))
    cuts, lay, pairs = set(), {}, collections.Counter()
    for f, c, l, p in res:
        cuts |= {(os.path.relpath(os.path.join(R, a), R), int(b), t) for a, b, t in c}
        for k, v in l.items():
            lay.setdefault(k, {}).update(v)
        pairs += p
    clash = []
    for (a, b), n in pairs.items():
        x, y = lay.get(a, {}), lay.get(b, {})
        d = [(o, x[o][1], x[o][0], y[o][1], y[o][0]) for o in sorted(set(x) & set(y)) if x[o][0] != y[o][0] and not x[o][1].startswith("pad")]
        if d:
            clash.append({"from": a, "to": b, "casts": n, "fields": d})
    clash.sort(key=lambda c: -c["casts"])
    per = collections.Counter(c[0] for c in cuts)
    json.dump({"cuts": sorted(cuts), "clash": clash, "pairs": sorted([a, b, n] for (a, b), n in pairs.items()), "layout": {k: {hex(o): v for o, v in sorted(d.items())} for k, d in lay.items()}},
              open(R + "/build/matched/audit64.json", "w"), indent=1)
    print("pointer <-> 32-bit casts: %d in %d files" % (len(cuts), len(per)))
    print("  worst: " + ", ".join("%s %d" % (k.replace("Source/", ""), v) for k, v in per.most_common(12)))
    print("object casts between classes: %d kinds; %d kinds put a shared field in different places" % (len(pairs), len(clash)))
    deg = collections.Counter()
    for c in clash:
        deg[c["from"]] += c["casts"]
        deg[c["to"]] += c["casts"]
    print("  most involved: " + ", ".join("%s %d" % x for x in deg.most_common(20)))


if __name__ == "__main__":
    main()
