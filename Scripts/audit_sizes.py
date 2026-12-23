#!/usr/bin/env python3
"""Objects the native build allocates too small.

A `new View` in one file often calls a constructor whose body is written on another class (the
binder joins them by address). Both classes are 0x..-sized under VC6, but a View that pads with
fixed numbers does not grow with 64-bit pointers. This compares the size each `new` asks for
with the size of the class the constructor's body is written on, both taken from the LLVM IR a
native build leaves in build/matched (Scripts/build_matched.sh).

    ./venv/bin/python Scripts/audit_sizes.py [FILTER]
"""
import collections, glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
filt = sys.argv[1] if len(sys.argv) > 1 else ""
bind = {}      # called symbol -> bound symbol
log = os.path.join(ROOT, "build/matched/matched_bind.ll")


def split(s):
    out, depth, cur = [], 0, ""
    for c in s:
        if c in "[{<(":
            depth += 1
        elif c in "]}>)":
            depth -= 1
        if c == "," and not depth:
            out.append(cur.strip())
            cur = ""
        else:
            cur += c
    return out + [cur.strip()] if cur.strip() else out


def measure(t, types, memo):
    """(size, alignment) of an LLVM type on a 64-bit target"""
    if t in memo:
        return memo[t]
    if t == "ptr" or t == "i64" or t == "double":
        r = (8, 8)
    elif t == "float":
        r = (4, 4)
    elif re.fullmatch(r"i\d+", t):
        n = max(1, (int(t[1:]) + 7) // 8)
        r = (n, n)
    elif t.startswith("["):
        n, e = re.fullmatch(r"\[(\d+) x (.*)\]", t).groups()
        s, a = measure(e, types, memo)
        r = (int(n) * s, a)
    elif t.startswith("%"):
        r = measure(types[t], types, memo) if types.get(t, "opaque") != "opaque" else (0, 1)
    else:
        packed = t.startswith("<")
        off, al = 0, 1
        for f in split(t.strip("<>").strip()[1:-1].strip()):
            s, a = measure(f, types, memo)
            a = 1 if packed else a
            off = (off + a - 1) // a * a + s
            al = max(al, a)
        r = ((off + al - 1) // al * al, al)
    memo[t] = r
    return r


body = {}      # address -> (class, size, file)
news = []      # (size, constructor symbol, file)
for path in glob.glob(os.path.join(ROOT, "build/matched/Source_*.ll")):
    text = open(path, encoding="latin1").read()
    types = dict(re.findall(r'^(%"?(?:class|struct|union)[^ =]*) = type (.*)$', text, re.M))
    memo, src = {}, os.path.basename(path)[7:-3].replace("_", "/", 1).replace("lib/xaudio_", "lib/xaudio/")
    source = open(os.path.join(ROOT, "Source", src + ".cpp"), encoding="latin1").read()
    for addr, sig in re.findall(r"(?:MATCH|WIP)_FUNC\(0x([0-9A-F]+)\)\s*\n(?:#[^\n]*\n)*([^\n{;]*)", source):
        m = re.search(r"\b(\w+)::(\w+)\(", sig)
        if m and "%class." + m.group(1) in types:
            body[addr] = (m.group(1), measure("%class." + m.group(1), types, memo)[0], src)
    for m in re.finditer(r"(%\w+) = (?:tail )?call [^@\n]*@_Znwm\(i64 [^\d\n]*(\d+)\)(.*?)(?:invoke|call) [^@\n]*@(_ZN\w+C[12]E\w+)\(ptr [^%\n]*\1\b",
                         text, re.S):
        if m.group(3).count("\n") < 12:
            news.append((int(m.group(2)), m.group(4), src))

calls = open(os.path.join(ROOT, "data/call_targets.json")).read()
target = {k: v for k, v in re.findall(r'"(\w+::\w+)/\d+": "0x([0-9A-F]+)"', calls)}
seen = collections.OrderedDict()
unknown = 0
for size, sym, src in news:
    m = re.match(r"_ZN(\d+)", sym)
    n = int(m.group(1))
    cls = sym[m.end():m.end() + n]
    addr = target.get(cls + "::" + cls)
    a = re.search(r"_([0-9A-F]{6})$", cls)
    if not addr and a:
        addr = a.group(1)
    if not addr or addr not in body:
        unknown += 1
        continue
    if size < body[addr][1] and filt in src + cls:
        seen[(src, cls)] = (size, addr, body[addr])
for (src, cls), (size, addr, b) in sorted(seen.items()):
    print("%-34s new %-24s %6d < %6d  %s (0x%s, %s)" % (src, cls, size, b[1], b[0], addr, b[2]))
print("%d too small, %d allocations read, %d without a known constructor" % (len(seen), len(news), unknown))
