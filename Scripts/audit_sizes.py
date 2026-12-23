#!/usr/bin/env python3
"""Objects the native build allocates too small.

A `new View` in one file often calls a constructor whose body is written on another class (the
binder joins them by address). Both classes are 0x..-sized under VC6, but a View that pads with
fixed numbers does not grow with 64-bit pointers. This compares the size each `new` asks for
with the size of the class the constructor's body is written on, both taken from the LLVM IR a
native build leaves in build/matched (Scripts/build_matched.sh).

    ./venv/bin/python Scripts/audit_sizes.py [--fix] [FILTER]
"""
import collections, glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
filt = next((a for a in sys.argv[1:] if a[0] != "-"), "")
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
    for m in re.finditer(r"(%\w+) = (?:tail call|call|invoke) [^@\n]*@_Znwm\(i64 [^\d\n]*(\d+)\)(.*?)(?:invoke|call) [^@\n]*@(_ZN\w+C[12]E\w+)\(ptr [^%\n]*\1\b",
                         text, re.S):
        if m.group(3).count("\n") < 12:
            news.append((int(m.group(2)), m.group(4), src))

calls = open(os.path.join(ROOT, "data/call_targets.json")).read()
target = {k: v for k, v in re.findall(r'"(\w+::\w+)/\d+": "0x([0-9A-F]+)"', calls)}
seen = collections.OrderedDict()
unknown = 0
unk = []
# the address in the name is that of a caller, or the constructor's body is on a wrong class (an object list, 0x59BB70)
OTHER = ("T59DB40List", "T59C600List", "Trk_55B520", "T8eec_47FE40")
for size, sym, src in news:
    m = re.match(r"_ZN(\d+)", sym)
    n = int(m.group(1))
    cls = sym[m.end():m.end() + n]
    if cls in OTHER:
        continue
    addr = target.get(cls + "::" + cls)
    a = re.search(r"_([0-9A-F]{6})$", cls)
    if not addr and a:
        addr = a.group(1)
    if not addr or addr not in body:
        unknown += 1
        unk.append((size, addr, cls, src))
        continue
    if size < body[addr][1] and filt in src + cls:
        seen[(src, cls)] = (size, addr, body[addr])
for (src, cls), (size, addr, b) in sorted(seen.items()):
    print("%-34s new %-24s %6d < %6d  %s (0x%s, %s)" % (src, cls, size, b[1], b[0], addr, b[2]))
# a constructor whose class is not seen: the class the constructor's file is named after
where = {}
for path in glob.glob(os.path.join(ROOT, "Source/**/*.cpp"), recursive=True):
    for a in re.findall(r"(?:MATCH|WIP)_FUNC\(0x([0-9A-F]+)\)", open(path, encoding="latin1").read()):
        where[a] = os.path.basename(path)[:-4].split("_5")[0].lower()
known = {b[0].lower(): b for b in sorted(body.values(), key=lambda b: b[1])}
# classes without data of their own have no body to measure: their base's size
SAME = {"rge_action_bird": "RGE_Action", "rge_action_explore": "RGE_Action", "rge_action_guard": "RGE_Action",
        "rge_action_transport": "RGE_Action", "rge_rmm_standard_module": "RGE_RMM_Database_Module",
        "rge_master_doppelganger_object": "RGE_Master_Animated_Object"}
SAME.update((a, "RGE_Action") for a in ("tribe_action_auto_convert", "tribe_action_kidnap", "tribe_action_heal", "tribe_action_deposit",
                                        "tribe_action_deselect_when_tasked", "tribe_action_pickup", "tribe_action_shear"))
for size, addr, cls, src in unk:
    f = where.get(addr) or ""
    f = SAME.get(f, "UnitAIModule" if re.search("unitaimodule|c_vt629ef4", f) and f not in known else f).lower()
    b = known.get(f)
    if b and size < b[1] and filt in src + cls:
        seen[(src, cls)] = (size, addr, b)
        print("%-34s new %-24s %6d < %6d  %s (0x%s, by file name)" % (src, cls, size, b[1], b[0], addr))
    elif "-u" in sys.argv:
        print("?", src, cls, size, addr, where.get(addr))
print("%d too small, %d allocations read, %d without a known constructor" % (len(seen), len(news), unknown))

# --fix: the view's largest pad gets the missing bytes. The size wanted is that of the real class behind the
# constructor's class (data/types/layouts.json), or the constructor's own class if none is known.
if "--fix" in sys.argv:
    import json
    db = json.load(open(ROOT + "/data/types/layouts.json"))
    over = json.load(open(ROOT + "/data/types/view_classes.json"))
    sizes = collections.defaultdict(int)
    for c, x in db["classes"].items():
        k = (x.get("authoritative") or {}).get("key")
        for a, n, src in body.values():
            if k and a == c:
                sizes[c] = max(sizes[c], n)
    by = {v["name"]: over.get(v["name"]) or v.get("class") for v in db["views"].values()}
    bysize = collections.defaultdict(list)
    for (src, cls), (size, addr, b) in sorted(seen.items()):
        want = max(b[1], sizes.get(by.get(b[0]), 0))
        for ext in (".cpp", ".hpp"):
            hits = [p for p in ([os.path.join(ROOT, "Source", src + ".cpp")] if ext == ".cpp" else glob.glob(ROOT + "/Source/**/*.hpp", recursive=True))
                    if re.search(r"(?:class|struct)\s+%s\b[^;{]*\{" % cls, open(p, encoding="latin1", newline="").read())]
            if hits:
                break
        for p in hits:
            s = open(p, encoding="latin1", newline="").read()
            m = re.search(r"(?:class|struct)\s+%s\b[^;{]*\{" % cls, s)
            e = s.find("};", m.end())
            pads = []
            for q in re.finditer(r"char (\w+)\[([^\]]+)\]", s[m.end():e]):
                x = re.fullmatch(r"PAD\((.*), (\d+)\)", q[2])
                if re.fullmatch(r"[\s0-9a-fA-Fx+*-]+", x[1] if x else q[2]):
                    pads.append((int(x[2]) if x else eval(q[2]), x[1] if x else q[2], q))
            if not pads:
                print("no pad in", cls, p[len(ROOT) + 1:])
                continue
            n, vc6, q = max(pads, key=lambda t: t[0])
            s = s[:m.end() + q.start(2)] + "PAD(%s, %d)" % (vc6.strip(), n + want - size) + s[m.end() + q.end(2):]
            open(p, "w", encoding="latin1", newline="").write(s)
