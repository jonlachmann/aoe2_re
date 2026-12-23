#!/usr/bin/env python3
"""Declarations that disagree with the body behind them, where 32-bit VC6 could not tell the
difference but a 64-bit build passes or returns the wrong thing.

A name's _ADDR suffix says which body it is. Reported per declaration:
  ret    the body returns void (or an int) and the declaration a value (or a pointer)
  float  one side has a float where the other has an int or a pointer (other register natively)
  count  another number of parameters
Pointer-against-int parameters are Scripts/widen.py's; virtual slots are Scripts/audit_slots.py's.
Usage: audit_views.py [ret|float|count] [FILTER]
"""
import collections, glob, re, sys

KIND = sys.argv[1] if len(sys.argv) > 1 else "all"
FILT = sys.argv[2] if len(sys.argv) > 2 else ""
TYPE = r"(?:(?:virtual|static|extern|inline|const|unsigned|signed|class|struct|enum)\s+)*[A-Za-z_]\w*(?:\s+const)?(?:\s*\*+\s*|\s+)"
DECL = re.compile(r"(?m)^[ \t]*(" + TYPE + r")(?:__stdcall\s+|__cdecl\s+|__fastcall\s+)?((?:\w+::)*)(\b\w+_([0-9A-Fa-f]{6}))\(([^;{}()]*)\)\s*(;|\{|$)")
BODY = re.compile(r"^(?:MATCH|WIP)_FUNC\(0x([0-9A-F]+)\)", re.M)

def strip(s):
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m[0]), s, flags=re.S)

def kind(t):
    t = t.strip()
    if "*" in t or "&" in t or "PTRINT" in t: return "p"
    if re.search(r"\bfloat\b", t): return "f"
    if re.search(r"\bdouble\b", t): return "d"
    return "v" if t == "void" else "i"

def pars(a):
    a = a.strip()
    return [] if a in ("", "void") else [kind(x) for x in a.split(",")]

decls, bodies = [], {}
for f in sorted(glob.glob("Source/**/*.?pp", recursive=True)):
    if "/host/" in f or "/lifted/" in f or "/platform/" in f: continue
    s = strip(open(f, encoding="latin1").read())
    marks = {m.end(): m[1] for m in BODY.finditer(s)}
    ends = sorted(marks)
    for m in DECL.finditer(s):
        if m[1].split()[0] in ("return", "else", "new", "delete", "case", "goto", "delete[]"): continue
        d = (f[7:], s.count("\n", 0, m.start(3)) + 1, kind(re.sub(r"\b(virtual|static|extern|inline)\b", "", m[1])), pars(m[5]), m[2] + m[3], m[1].strip() + " (" + re.sub(r"\s+", " ", m[5]) + ")")
        near = [e for e in ends if e <= m.start(3)]
        if m[6] != ";" and near and marks[near[-1]].upper() == m[4].upper() and not s[near[-1]:m.start()].strip().count("}"):
            bodies[m[4].upper()] = d
        else:
            decls.append((m[4].upper(), d))
n, seen = collections.Counter(), set()
for a, d in decls:
    b = bodies.get(a)
    if not b: continue
    out = []
    if (b[2] == "v" and d[2] != "v") or (b[2] == "i" and d[2] == "p") or ((b[2] in "fd") != (d[2] in "fd") and d[2] != "v"): out.append("ret")
    if len(b[3]) != len(d[3]): out.append("count")
    elif any((x in "fd") != (y in "fd") for x, y in zip(b[3], d[3])): out.append("float")
    for k in out:
        if (k, a, d[4], d[5]) in seen: continue
        seen.add((k, a, d[4], d[5]))
        n[k] += 1
        if KIND in ("all", k) and FILT in d[0] + b[0] + a:
            print(f"{k:5} {a} {d[0]}:{d[1]} {d[4]} {d[5]}\n            body {b[0]}:{b[1]} {b[4]} {b[5]}")
print(dict(n))
