#!/usr/bin/env python3
"""Compare the argument widths of every virtual call with the native body its slot leads to.

VC6 pushes an int and a pointer alike, so a view may declare `int` where the body takes a pointer
and still match. A 64-bit build then passes half a pointer, and past the eighth register argument
(arm64 packs stack arguments by their size) every later argument is read from the wrong place.
check_args.py compares int with float; this compares 32 with 64 bits.

The bodies' signatures come from the IR of the last native build (build/matched/*.ll), the calls
from clang's AST, the slots from data/class_map.json, matched to views as check_args.py does.
Reported per call:
  stack   a parameter past the registers has another width in the body: it and all after it are wrong
  half    the body takes 64 bits, the call passes an int: the upper half is whatever was there
  cut     the call passes a real pointer, the body takes an int
Bodies that only return are left out.

  check_widths.py [FILTER]    # FILTER: a regular expression on the report lines
"""
import collections
import functools
import glob
import json
import os
import re
import struct
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_args as C
import native_bind as N
import match as M


def wide(ret, params):
    """one word per parameter: P pointer, L 64-bit integer, i, f, d or the fields of a known struct"""
    def k(t):
        t = re.sub(r"\b(class|struct|enum|union|const|volatile) ?", "", t).strip()
        if t.endswith(("*", "&")) or "(*)" in t:
            return "P"
        if re.fullmatch(r"U?PTRINT|(unsigned )?long( int)?", t):
            return "L"
        if t in C.PASSED_BY_VALUE:
            return "S"
        return "f" if t == "float" else "d" if t == "double" else "i"
    return " ".join(map(k, params))


def body_word(t):
    return "P" if t == "ptr" else "L" if t == "i64" else "f" if t == "float" else "d" if t == "double" else \
        "i" if re.fullmatch(r"i\d+", t) else "S"


def bodies():
    """address -> (demangled name, words of the parameters without `this`) of the native methods"""
    out, names = {}, {}
    for p in glob.glob(M.ROOT + "/build/matched/*.ll"):
        if os.path.basename(p).startswith(("matched_", "platform_")):
            continue
        for s, g in N.read_ll(p)[0].items():
            if g[0] and s.startswith("_Z"):
                names[s] = g
    dem = N.demangle(["_" + s for s in names])
    for s, g in names.items():
        d = dem.get("_" + s, s).partition("(")[0]
        m = re.search(r"::~?\w*_([0-9A-F]{6})$", d)
        if m:
            out[int(m[1], 16)] = (d, [body_word(t[0]) for t in g[2][1:]])
    return out


def compare(call, body):
    """the problem with this call, or None"""
    if len(call) != len(body) or "S" in call or "S" in body:
        return None
    ints = 1                                   # `this`
    for i, (c, b) in enumerate(zip(call, body)):
        if c in "fd" or b in "fd":
            continue
        ints += 1
        if (c in "PL") != (b in "PL"):
            if ints > 8:
                return "stack", i
            if b in "PL":
                return "half", i
            if c == "P":
                return "cut", i
    return None


def main():
    names = json.load(open(M.ROOT + "/data/types/class_renames.json"))
    orig, tables, funcs = C.Original(), {}, {}
    for c in json.load(open(M.ROOT + "/data/class_map.json")):
        if c["kind"] == "vtable":
            n = names.get(c["class"], c["class"])
            funcs[n] = struct.unpack("<%dI" % c["slots"], orig.read(int(c["vtable"], 16), 4 * c["slots"]))
            tables[n] = [orig.pops(f) for f in funcs[n]]
    # a body that only returns reads nothing
    native = {a: b for a, b in bodies().items() if orig.read(a, 1) not in (b"\xc3", b"\xc2")}
    if not native:
        sys.exit("no build/matched/*.ll: run Scripts/build_matched.sh first")
    views = collections.defaultdict(lambda: collections.defaultdict(set))
    with ProcessPoolExecutor() as ex:
        for calls, _ in ex.map(functools.partial(C.member_calls, kinds=wide), [os.path.relpath(c, M.ROOT) for c in M.all_marked()]):
            for cls, slot, size, kind, where in calls:
                if not C.COM.match(cls):
                    views[cls][slot, size, kind].add(where)

    def misses(table, called):
        return [c for c in called if c[0] >= len(table) or table[c[0]] and c[1] not in table[c[0]]]
    fam, _ = C.families(funcs)
    lines, unsure = [], 0
    for cls, called in sorted(views.items()):
        fams = {fam[cls]} if cls in tables else {fam[n] for n, t in tables.items() if not misses(t, called)}
        for (slot, _, kind), where in sorted(called.items()):
            per = collections.defaultdict(dict)   # family: {address: problem}
            for n, t in funcs.items():
                if fam[n] in fams and slot < len(t) and t[slot] in native:
                    per[fam[n]][t[slot]] = compare(kind.split(), native[t[slot]][1])
            if not per:
                continue
            if len(per) > 1 and any(not any(v.values()) for v in per.values()):
                unsure += any(any(v.values()) for v in per.values())
                continue                       # some class this view fits agrees
            hits = {a: p for v in per.values() for a, p in v.items() if p}
            if hits:
                a, (what, i) = sorted(hits.items(), key=lambda h: ("stack", "half", "cut").index(h[1][0]))[0]
                lines.append("%-5s %s +0x%X (%s), argument %d; %s takes (%s)  [%s]" % (
                    what, cls, 4 * slot, kind.replace(" ", ""), i + 1, native[a][0], "".join(native[a][1]), ", ".join(sorted(where)[:3])
                    + (" and %d more" % (len(where) - 3) if len(where) > 3 else "")))
    flt = re.compile(sys.argv[1]) if len(sys.argv) > 1 else None
    lines = sorted(l for l in lines if not flt or flt.search(l))
    print("\n".join(lines))
    print("%d slots with a width mismatch, %d uncertain ones left out" % (len(lines), unsure))
    sys.exit(1 if lines else 0)


if __name__ == "__main__":
    main()
