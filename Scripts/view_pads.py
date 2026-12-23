#!/usr/bin/env python3
"""view_pads.py [-w] [-v] [FILTER]: put the fields of partial class views where the real class has them natively.

A view declares some fields of a class and fills the rest with `char pad_18[0x8c - 0x18];`. In a 64-bit
build the hidden fields are longer, so such a pad needs a native size: `char pad_18[PAD(0x8c - 0x18, 152)];`
(PAD in Source/ptrint.h; VC6 sees the first number). The native size is computed here from the layout of the
real class, which Scripts/types/collect.py finds for each view (run it first), and OVER below.
-w writes the pads (-c REGEX: only for views of these classes) and widens int fields that are pointers in the real class; without it only the differences
are listed. Run it again after a class changed; no output means that every mapped view agrees.
Reported and not fixed: a pointer in the view that the real class has as an int or not at all, and fields
that no pad can move. -r lists the views without a class with the place that points to them.
"""
import collections, json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INC = ["-I%s/Source" % R] + ["-I%s/Source/%s" % (R, d) for d in "ui game gfx sim app crt engine-late host".split()]
BASE = ["clang++", "-x", "c++", "-std=c++98", "-w", "-fms-extensions", "-fsyntax-only", "-ferror-limit=0",
        "-Xclang", "-fdump-record-layouts-complete"] + INC
G32 = ["-target", "i386-pc-windows-msvc", "-fno-builtin"]
G64 = ["-DMATCHED_NATIVE"]
# a derived class holds the fields past the end of its base
DOWN = {
    "RGE_Static_Object": ["RGE_Animated_Object", "RGE_Moving_Object", "RGE_Action_Object", "RGE_Combat_Object", "TRIBE_Combat_Object", "TRIBE_Building_Object"],
    "RGE_Master_Static_Object": ["RGE_Master_Animated_Object", "RGE_Master_Moving_Object", "RGE_Master_Action_Object", "RGE_Master_Combat_Object", "TRIBE_Master_Combat_Object", "TRIBE_Master_Building_Object"],
    "RGE_Player": ["TRIBE_Player"], "RGE_Game_World": ["TRIBE_World"], "RGE_Map": ["TRIBE_Map"],
    "RGE_Base_Game": ["TRIBE_Game"], "RGE_Scenario": ["TRIBE_Scenario"], "RGE_View": ["TRIBE_Main_View"],
}
for k in ("RGE_Static_Object", "RGE_Master_Static_Object"):
    for i, x in enumerate(DOWN[k][:-1]):
        DOWN[x] = DOWN[k][i + 1:]
# views whose class collect.py cannot tell, or tells wrong ("-": leave it alone)
OVER = json.load(open(R + "/data/types/view_classes.json")) if os.path.exists(R + "/data/types/view_classes.json") else {}
PADN = re.compile(r"^_*(?:n?pad|gap|unk|unused|reserved|filler|skip|spare|rsv|_)(?:_|\d|[A-Z]|$)", re.I)
LINE = re.compile(r"^\s*(\d+)(?::[\d-]+)? \|( +)(.*)$")


def parse(out):
    """{record: ([(off, depth, type, name)], size)}; bases are flattened, vptr is a pointer field"""
    recs, cur, body = {}, None, []
    for l in out.split("\n"):
        if l.startswith("*** Dumping"):
            cur, body = None, []
            continue
        m = LINE.match(l)
        if m:
            off, dep, txt = int(m[1]), (len(m[2]) - 1) // 2, m[3]
            if cur is None:
                cur = re.sub(r"^(class|struct|union) ", "", txt)
                continue
            body.append((off, dep, txt, ":" in l[:l.index("|")]))
            continue
        m = re.search(r"\[sizeof=(\d+)", l)
        if m and cur:
            leaf = []
            for i, (off, dep, txt, bits) in enumerate(body):
                if re.search(r"(vftable|vtable) pointer\)$", txt):
                    leaf.append((off, "void *", "(vptr)"))
                elif re.search(r"\((primary )?base\)", txt):
                    continue
                elif txt.endswith(" (empty)"):     # an object whose view declares only methods
                    t, _, n = txt[:-8].rpartition(" ")
                    leaf.append((off, t, n))
                elif i + 1 < len(body) and body[i + 1][1] > dep:
                    continue                       # a struct: its fields follow
                else:
                    t, _, n = txt.rpartition(" ")
                    leaf.append((off, t, n))
            recs[cur] = (leaf, int(m[1]))
            cur = None
    return recs


def tu(f):
    r = []
    for fl in (G32, G64):
        p = subprocess.run(BASE + fl + [f], capture_output=True, text=True, errors="replace", cwd=R)
        r.append(parse(p.stdout))
    both = {}
    for n in r[0].keys() & r[1].keys():
        a, b = r[0][n], r[1][n]
        if [x[2] for x in a[0]] == [x[2] for x in b[0] if not x[2].startswith("npad_")]:
            it, both[n] = iter(a[0] + [(a[1], "", "")]), ([], a[1], b[1])
            x = next(it)
            for y in b[0]:
                if y[2].startswith("npad_"):
                    both[n][0].append((x[0], y[0], y[1], y[2], "char[0]"))
                else:
                    both[n][0].append((x[0], y[0], y[1], x[2], x[1]))
                    x = next(it)
    return f, both


SZ32 = {"char": 1, "short": 2, "int": 4, "float": 4, "double": 8, "bool": 1, "long": 4}
SZ64 = dict(SZ32, long=8)


def size(t, native):
    """(element size, count) of a leaf type; None if unknown"""
    m = re.match(r"^(.*?)\s*((?:\[\d+\])*)$", t)
    b, n = m[1].strip(), 1
    for d in re.findall(r"\d+", m[2]):
        n *= int(d)
    if b.endswith("*") or b.endswith("&") or "(*)" in b or "(" in b:
        return (8 if native else 4), n
    if b in ("PTRINT", "UPTRINT"):
        return (8 if native else 4), n
    k = b.replace("unsigned ", "").replace("signed ", "").replace("const ", "").replace("volatile ", "").split("::")[-1]
    if k == "unsigned":
        k = "int"
    s = (SZ64 if native else SZ32).get(k)
    return (s, n) if s else None


def isptr(t):
    return "*" in t or "PTRINT" in t


def place(c, o):
    """where the 4-byte-pointer offset o of class layout c is natively: (off64, type, name) or None"""
    prev = None
    for o32, o64, t, n, t32 in c[0]:
        if o32 == o and not PADN.match(n):
            return o64, t, n
        if o32 > o:
            break
        prev = (o32, o64, t, n, t32)
    if prev is None:
        return None
    o32, o64, t, n, t32 = prev
    a, b = size(t32, 0), size(t, 1)
    if not a or not b or o >= o32 + a[0] * a[1]:
        return None
    if a[0] == b[0]:
        return o64 + o - o32, t, n
    if (o - o32) % a[0] == 0:
        return o64 + (o - o32) // a[0] * b[0], t, n
    return None


def linear(c, o):
    """is offset o of class layout c inside a pad with the same size in both builds (nothing in it grows)?"""
    q = [f for f in c[0] if f[0] <= o]
    if not q or not PADN.match(q[-1][3]) or q[-1][3].startswith("npad_"):
        return False
    a, b = size(q[-1][4], 0), size(q[-1][2], 1)
    return bool(a and b and a == b and o < q[-1][0] + a[0] * a[1])


def base_pad(db, key, name, val, more):
    """note pad NAME of a base class of view KEY for later; False if no base has it"""
    v = db["views"].get(key)
    for b in (v or {}).get("bases", []):
        for k, w in db["views"].items():
            if w["name"] == b["type"] and w["name"] not in db["classes"] and set(w["tus"]) & set(v["tus"]):
                if any(f["name"] == name for f in w["fields"]):
                    more[w["file"], w["name"]] = (name, val)
                    return True
                if base_pad(db, k, name, val, more):
                    return True
    return False


def change(body, kind, name, val):
    """the field list BODY with one field moved, padded or widened; None if it does not have that field"""
    if kind == "npad":
        if re.search(r"NPAD\(%x, " % val[1], body):
            return None
        for g in re.finditer(r"(?m)^([ \t]*)([\w ]+?\**)([ \t]+)(\w+(?:,\s*\w+)+);", body):
            w = re.split(r",\s*", g[4])
            if name in w and not g[2].endswith("*"):
                body = body[:g.start()] + "\n".join(g[1] + g[2] + g[3] + x + ";" for x in w) + body[g.end():]
                break
        q = re.search(r"(?m)^[^\n;(]*[ *]%s\b[^\n(]*;" % re.escape(name), body)
        return body[:q.start()] + "    NPAD(%x, %d)\n" % (val[1], val[0]) + body[q.start():] if q else None
    if kind == "pad" and name.startswith("npad_"):
        q = re.search(r"[ \t]*NPAD\(%s, \d+\)\n" % name[5:], body)
        if not q or val < 0:
            return None
        return body[:q.start()] + ("    NPAD(%s, %d)\n" % (name[5:], val) if val else "") + body[q.end():]
    if kind == "pad":
        q = re.search(r"\b%s\[((?:[^\[\]])*)\]" % re.escape(name), body)
        if not q or val < 0:
            return None
        e = re.match(r"^PAD\((.*), \d+\)$", q[1])
        return body[:q.start(1)] + "PAD(%s, %d)" % (e[1] if e else q[1], val) + body[q.end(1):]
    # `int a, b, c;`: one declaration each, so that only this field gets wider
    for g in re.finditer(r"(?m)^([ \t]*)(unsigned int|int)([ \t]+)(\w+(?:,\s*\w+)+);", body):
        w = re.split(r",\s*", g[4])
        if name in w:
            body = body[:g.start()] + "\n".join(g[1] + g[2] + g[3] + x + ";" for x in w) + body[g.end():]
            break
    q = re.search(r"\b(unsigned int|int|unsigned|long)(\s+)%s\b(?!\s*\[)" % re.escape(name), body)
    return body[:q.start(1)] + ("UPTRINT" if "unsigned" in q[1] else "PTRINT") + body[q.end(1):] if q else None


EMBED = {"TribeMainDecisionAIModule": {
    0x104: "TribeBuildAIModule", 0x1030: "TribeConstructionAIModule", 0x1348: "DiplomacyAIModule",
    0x1498: "EmotionalAIModule", 0x1658: "C_cluster_55FA40", 0x3720: "TribeResourceAIModule",
    0x3818: "TribeStrategyAIModule", 0x40e4: "TribeTacticalAIModule", 0x5184: "TradeAIModule"}}


def native(real, find, c, o):
    """the native offset of o in class c, or None"""
    if c in real:
        for o32, o64, t, n, t32 in real[c][1][0]:
            if o32 == o and not n.startswith("npad_"):
                return o64                          # also the start of an embedded object or a pad
    x, p = find(c, o)
    if p and not PADN.match(p[2]):
        return p[0]
    lo = hi = None                                  # between two places that moved by the same amount
    for x in [c] + DOWN.get(c, []):
        for o32, o64, t, n, t32 in (real[x][1][0] if x in real else []):
            if o32 <= o and (lo is None or o32 >= lo[0]):
                lo = o32, o64
            if o32 > o and (hi is None or o32 < hi[0]):
                hi = o32, o64
    if lo and hi and lo[1] - lo[0] == hi[1] - hi[0]:
        return o + lo[1] - lo[0]
    return None


def offsets(real, find, write, args):
    """the numbers of OFF(class, 0x.., n)"""
    for d, _, fs in os.walk(R + "/Source"):
        for f in fs:
            p = os.path.join(d, f)
            if not f.endswith((".cpp", ".hpp")) or "lifted" in p:
                continue
            s = open(p, encoding="latin1", newline="").read()

            def sub(m):
                n = native(real, find, m[1], int(m[2], 0))
                if n is None:
                    print("  %s: %s has no known place" % (p[len(R) + 1:], m[0]))
                    return m[0]
                return "OFF(%s, %s, %d)" % (m[1], m[2], n)
            t = re.sub(r"\bOFF\((\w+), (\w+), \d+\)", sub, s)
            if t != s:
                print("%s: offsets changed" % p[len(R) + 1:])
                if write:
                    open(p, "w", encoding="latin1", newline="").write(t)


def main():
    av = sys.argv[1:]
    only = av.pop(av.index("-c") + 1) if "-c" in av else ""
    args = [a for a in av if not a.startswith("-")]
    write, verb = "-w" in sys.argv, "-v" in sys.argv
    db = json.load(open(R + "/data/types/layouts.json"))
    tus = sorted({t for v in db["views"].values() for t in v["tus"]})
    with ThreadPoolExecutor(8) as ex:
        lay = dict(ex.map(tu, tus))

    def layout(key):
        v = db["views"].get(key)
        for t in (v or {}).get("tus", []):
            if v["name"] in lay[t]:
                return lay[t][v["name"]]

    real = {}
    for c, x in db["classes"].items():
        k = (x.get("authoritative") or {}).get("key")
        if k and layout(k):
            real[c] = (k, layout(k))
    # a plain struct that OVER names is the real type of the views mapped to it
    for c in set(OVER.values()) - set(real) - {"-"}:
        k = [k for k, v in db["views"].items() if v["name"] == c and v["scope"] == "top" and layout(k)]
        if len(k) == 1:
            real[c] = (k[0], layout(k[0]))

    # objects embedded as bytes: their fields count as fields of the class around them
    for c, subs in EMBED.items():
        (fs, z32, z64), have = real[c][1], {f[0] for f in real[c][1][0]}
        fs = list(fs)
        for o32, sub in subs.items():
            o64 = next(f[1] for f in fs if f[0] == o32 and not f[3].startswith("npad_"))
            if sub in real:
                fs += [(o32 + a, o64 + b, *r) for a, b, *r in real[sub][1][0] if o32 + a not in have]
            else:
                print("no class", sub)
        real[c] = (real[c][0], (sorted(fs, key=lambda f: (f[0], f[1])), z32, z64))

    def find(c, o, down=True):
        """(class, place) for offset o of c or of the class below it that has it"""
        # a real class follows the classes above it, the topmost first
        chain = [c] + DOWN.get(c, []) if down else [x for x in DOWN if c in DOWN[x]] + [c]
        for x in chain:
            if x in real and o < real[x][1][1]:
                p = place(real[x][1], o)
                if p and not PADN.match(p[2]):
                    return x, p
        for x in chain:
            if x in real and o < real[x][1][1]:
                return x, place(real[x][1], o)
        return None, None

    # a view's class: collect.py's, else what the real class has where the view stands (a field of a mapped
    # view that points to it), else what objects of that type are cast from and to
    root = {x: c for c in ("RGE_Static_Object", "RGE_Master_Static_Object", "RGE_Player", "RGE_Game_World", "RGE_Map", "RGE_Base_Game", "RGE_Scenario") for x in DOWN[c]}
    cls_of = {}
    votes = collections.defaultdict(collections.Counter)
    names = collections.defaultdict(list)
    for key, v in db["views"].items():
        if v["scope"] == "top":
            names[v["name"]].append(key)
    ap = R + "/build/matched/audit64.json"
    for a, b, n in (json.load(open(ap)).get("pairs", []) if os.path.exists(ap) else []):
        for x, y in ((a, b), (b, a)):
            if y in real and x not in real:
                votes[x][root.get(y, y)] += min(n, 3)
    for key, v in db["views"].items():
        c = OVER.get(v["name"]) or v.get("class")
        if c in real and (v["name"] in OVER or v.get("confidence", 1) >= 0.5):
            cls_of[key] = c
    for _ in range(4):
        fv = collections.defaultdict(collections.Counter)
        for key, c in list(cls_of.items()):
            L = layout(key)
            for o32, o64, t, n, t32 in (L[0] if L else []):
                m = re.match(r"^(?:class |struct )?(\w+) \*+$", t)
                if not m or m[1] in real or m[1] not in names:
                    continue
                x, p = find(c, o32)
                q = p and re.match(r"^(?:class |struct )?(\w+) \*+$", p[1])
                if q and q[1] in real:
                    fv[m[1]][root.get(q[1], q[1])] += 3
        n0 = len(cls_of)
        for nm, ks in names.items():
            if nm in real or nm in OVER:
                continue
            w = fv[nm] + votes[nm]
            for k in ks:
                if k not in cls_of and w:
                    cls_of[k] = w.most_common(1)[0][0]
        if len(cls_of) == n0:
            break
    for key, v in db["views"].items():
        if key not in cls_of and v.get("class") in real:
            cls_of[key] = v["class"]

    edits, todo, nomap = collections.defaultdict(dict), [], []
    seen = set()
    for key, v in sorted(db["views"].items()):
        nm = v["name"]
        if v["scope"] != "top" or (args and not any(a in key for a in args)):
            continue
        L = layout(key)
        if not L or not L[0]:
            continue
        cs = OVER.get(nm)
        if cs == "-":
            continue
        c = cls_of.get(key)
        if c and only and not re.match(only + "$", c):
            continue
        if c not in real or (real[c][0] == key and nm not in OVER):
            if c not in real and (len(L[0]) > 7 or any(PADN.match(f[3]) for f in L[0])) and any(not PADN.match(f[3]) and f[3] != "(vptr)" for f in L[0]):
                nomap.append(key)
            continue
        prev_pad = None
        shift = 0                                   # what the pads changed so far move the later fields
        for i, (o32, o64, t, n, t32) in enumerate(L[0]):
            if PADN.match(n):
                prev_pad = (n, o32, o64, t)
                continue
            if n == "(vptr)":
                continue
            own = real.get(nm, [0])[0] == key
            x, p = find(c, o32, not own)
            if own and p and PADN.match(p[2]):
                prev_pad = None
                continue
            if p is None or PADN.match(p[2]):
                if isptr(t) or x is None:
                    todo.append((key, c, "+0x%X %s %s: %s" % (o32, t, n, "past the class" if x is None else "%s has %s there" % (x, p[2] if p else "no field"))))
                if p is None:
                    last = ([c] + (DOWN.get(c, []) if real.get(nm, [0])[0] != key else []))[-1] if x is None else x
                    end = real[last][1] if last in real else real[c][1]
                    if x is None and prev_pad and prev_pad[1] < end[1] and prev_pad[2] + shift <= end[2]:
                        pn, po, po64, pt = prev_pad    # the pad stands for the rest of the base class
                        want = end[2] + o32 - end[1]
                        if want != o64 + shift:
                            edits[v["file"]].setdefault((nm, v["line"]), []).append(("pad", pn, want - (po64 + shift)))
                            shift = want - o64
                    prev_pad = None
                    continue
            if PADN.match(p[2]) and (own or isptr(t) or not linear(real[x][1], o32)):
                prev_pad = None                     # inside a pad that hides pointers: nothing to compare
                continue
            want = p[0]
            if not PADN.match(p[2]):
                a, b = size(t, 1), size(p[1], 1)
                a32 = size(t32, 0)
                if isptr(p[1]) and not isptr(t) and t.replace("unsigned ", "") in ("int", "long"):
                    edits[v["file"]].setdefault((nm, v["line"]), []).append(("wide", n, t))
                    todo.append((key, c, "+0x%X %s %s: %s %s in %s (widened)" % (o32, t, n, p[1], p[2], x)))
                    here = 8
                    # later offsets grow by the widening; the next -w run settles them
                elif isptr(t) and not isptr(p[1]) and a32 and size(p[1], 0) and a32[0] == size(p[1], 0)[0]:
                    todo.append((key, c, "+0x%X %s %s: %s has %s %s" % (o32, t, n, x, p[1], p[2])))
            if want != o64 + shift:
                if prev_pad:
                    pn, po, po64, pt = prev_pad
                    new = want - (po64 + shift)
                    # the alignment gap before the field belongs to the pad
                    edits[v["file"]].setdefault((nm, v["line"]), []).append(("pad", pn, new))
                    shift = want - o64
                elif want > o64 + shift and re.match(r"\w+$", n):
                    edits[v["file"]].setdefault((nm, v["line"]), []).append(("npad", n, (want - (o64 + shift), o32)))
                    shift = want - o64
                else:
                    todo.append((key, c, "+0x%X %s %s is at %d, %s has it at %d; no pad before it" % (o32, t, n, o64 + shift, x, want)))
                    shift = want - o64
            prev_pad = None
    n, more = 0, {}
    for f, by in sorted(edits.items()):
        p = os.path.join(R, f)
        s = open(p, encoding="latin1", newline="").read()
        for (nm, line), es in sorted(by.items(), key=lambda x: -x[0][1]):
            pos = 0
            for _ in range(line - 1):
                pos = s.index("\n", pos) + 1
            m = re.compile(r"(?:class|struct)\s+%s\b[^;{]*\{" % re.escape(nm)).search(s, max(0, pos - 5))
            if not m:
                todo.append((f + ":" + nm, "", "definition not found"))
                continue
            d, j = 0, m.end() - 1
            while True:
                d += {"{": 1, "}": -1}.get(s[j], 0)
                if not d:
                    break
                j += 1
            body = s[m.end():j]
            macros = {}                             # field lists the class takes from a macro of the file
            for w in re.findall(r"(?m)^\s*([A-Z]\w+)\s*$", body):
                g = re.search(r"(?m)^#define %s[ \t]*\\\n((?:.*\\\n)*.*\n)" % w, s)
                if g:
                    macros[w] = [g[1], re.sub(r"[ \t]*\\\n", "\n", g[1])]
            for kind, name, val in es:
                got = change(body, kind, name, val)
                if got is not None:
                    body = got
                else:
                    for w, x in macros.items():
                        got = change(x[1], kind, name, val)
                        if got is not None:
                            x[1] = got
                            break
                if got is None and kind == "pad" and val >= 0 and base_pad(db, "%s:%d:%s" % (f, line, nm), name, val, more):
                    n += 1
                    continue
                if got is None:
                    todo.append((f + ":" + nm, "", "%s %s: cannot become %s" % (kind, name, val)))
                    continue
                n += 1
                if verb or not write:
                    print("%s %s [%s]: %s %s" % (f, nm, cls_of.get("%s:%d:%s" % (f, line, nm)), name, val))
            s = s[:m.end()] + body + s[j:]
            for w, (old, x) in macros.items():
                s = s.replace(old, x[:-1].replace("\n", " \\\n") + "\n", 1)
        if write:
            open(p, "w", encoding="latin1", newline="").write(s)
    for (f, nm), (name, val) in more.items():
        p = os.path.join(R, f)
        s = open(p, encoding="latin1", newline="").read()
        m = re.search(r"((?:class|struct)\s+%s\b[^;{]*\{[^}]*?\b%s\[)([^\[\]]*)\]" % (re.escape(nm), re.escape(name)), s)
        if m:
            e = re.match(r"^PAD\((.*), \d+\)$", m[2])
            print("%s %s (base): %s %d" % (f, nm, name, val))
            s = s[:m.start(2)] + "PAD(%s, %d)" % (e[1] if e else m[2], val) + s[m.end(2):]
            if write:
                open(p, "w", encoding="latin1", newline="").write(s)
    print("%d edits in %d files; %d left:" % (n, len(edits), len([t for t in todo if "(widened)" not in t[2]])))
    for k, c, t in todo:
        if "(widened)" not in t:
            print("  %s [%s] %s" % (k.replace("Source/", ""), c, t))
    offsets(real, find, write, args)
    if "-r" in sys.argv:                            # where the views without a class are pointed to from
        for key, c in sorted(cls_of.items()):
            for o32, o64, t, n, t32 in (layout(key) or [[]])[0]:
                m = re.match(r"^(?:class |struct )?(\w+) \*+$", t)
                k = m and [k for k in names.get(m[1], []) if k in nomap]
                x, p = find(c, o32) if k else (None, None)
                if k:
                    print("  %s: %s +0x%X is %s" % (k[0].replace("Source/", ""), x or c, o32, p and p[1:]))
    json.dump(nomap, open(R + "/build/matched/view_nomap.json", "w"), indent=1)
    print("%d views with fields and pads have no class (build/matched/view_nomap.json)" % len(nomap))


if __name__ == "__main__":
    main()
