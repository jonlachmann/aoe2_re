#!/usr/bin/env python3
"""Source permuter for one WIP_FUNC, scored in its real TU (decomp-permuter style).

Each variant is a full copy of the TU with only the target function's text
changed, so per-TU compiler state (earlier definitions, inlining, EH) is kept:
"the real TU is the authority". Variants are compiled in batches (one cl.exe
run per batch directory, batches in parallel) and scored like hc_order.py:
number of differing asm lines after masking relocations (0 = byte-exact).

usage:
  ./venv/bin/python Scripts/permute.py Source/sim/x.cpp 0x5D1D70 [options]

modes (default: --pragmas then --climb):
  --pragmas        one compile per per-function pragma wrapper (optimize("g",off),
                   ("a",on), ("p",on), ("y",off), ("s",on), auto_inline(off), ...)
                   around the function. Prints a table; tells you quickly whether a
                   miss is a compile-setting problem rather than source shape.
  --climb N        N rounds of random mutation + hill climbing (default 20).
                   Mutations (all textual, on the function body only):
                     swap/move adjacent simple lines (declarations and plain
                     statements at the same indent), commutative operand swap
                     (a+b, a*b, a&b, a|b, a^b, a==b, a!=b), compare flip
                     (a<b -> b>a), split `T x = e;` into `T x; x = e;`,
                     inline a cached local (`T x = a->b;` -> uses read a->b),
                     swap braced if/else arms (negating the condition).
                   (`register` was tried: VC6 /O2 ignores it.)
  --pop K          variants per round (default 120)
  --types          also allow semantics-changing mutations: local types
                   (int/unsigned/short/long/char) and `< k` <-> `<= k-1` style
                   integer-literal compares (wrong for floats): review the result!
  --seed S         RNG seed
  --keep           do not delete build/permute/<addr>/ afterwards
  --loose          let a store to a field move across a call (default: only
                   stores to declared locals may pass a call); the callee must
                   not read that field: check by hand

Output: the best score per round, then the best body as a diff against the
current source, also written to build/permute/<ADDR>/best.cpp (the whole TU).
Nothing in Source/ is modified: paste the change in by hand and confirm with
`Scripts/match.py <file>` (every MATCH_FUNC in the TU must stay OK).

Mutants that don't compile simply score 999. Semantics-preserving mutations
only (except --types), but the permuter does not know about aliasing or side
effects in operands: check that a winning operand/line swap is still
equivalent before keeping it.
"""
import argparse
import concurrent.futures
import contextlib
import difflib
import os
import random
import re
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match as M  # noqa: E402

BATCH = 40  # files per cl.exe run (long command lines silently drop objects)

PRAGMAS = [
    ("none", "", ""),
    ('optimize("g",off)', '#pragma optimize("g", off)\n', '#pragma optimize("", on)\n'),
    ('optimize("a",on)', '#pragma optimize("a", on)\n', '#pragma optimize("", on)\n'),
    ('optimize("w",on)', '#pragma optimize("w", on)\n', '#pragma optimize("", on)\n'),
    ('optimize("p",on)', '#pragma optimize("p", on)\n', '#pragma optimize("", on)\n'),
    ('optimize("y",off)', '#pragma optimize("y", off)\n', '#pragma optimize("", on)\n'),
    ('optimize("s",on)', '#pragma optimize("s", on)\n', '#pragma optimize("", on)\n'),
    ('optimize("t",off)', '#pragma optimize("t", off)\n', '#pragma optimize("", on)\n'),
    ('optimize("",off)', '#pragma optimize("", off)\n', '#pragma optimize("", on)\n'),
    ("auto_inline(off)", "#pragma auto_inline(off)\n", "#pragma auto_inline(on)\n"),
    ("inline_depth(0)", "#pragma inline_depth(0)\n", "#pragma inline_depth()\n"),
]

TYPE_WORDS = r"(?:const\s+)?(?:unsigned\s+|signed\s+)?(?:int|short|char|long|float|double|bool|BOOL|DWORD|WORD|BYTE|[A-Za-z_]\w*)(?:\s*\*+\s*|\s+)"
DECL = re.compile(r"^\s*" + TYPE_WORDS + r"\**\s*\w+(\s*\[[^\]]*\])?\s*(=[^;]*)?(,\s*\**\s*\w+\s*(=[^;]*)?)*;\s*(//.*)?$")
CTRL = re.compile(r"^\s*(return|break|continue|goto|case|default|if|else|for|while|do|switch|#|\{|\})\b|^\s*[{}#]")
OPERAND = r"[A-Za-z_]\w*(?:\([^()]*\))?(?:(?:\.|->)\w+(?:\([^()]*\))?|\[[^\[\]]*\])*|\d[\w]*"
COMM = re.compile(r"(?<![\w\]\)>.])(" + OPERAND + r")\s*(\+|\*|&|\||\^|==|!=)\s*(" + OPERAND + r")(?![\w\[(.]|->)")
CMP = re.compile(r"(?<![\w\]\)>.])(" + OPERAND + r")\s*(<=|>=|<|>)\s*(" + OPERAND + r")(?![\w\[(.]|->)")
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
TYPES = ["int", "unsigned int", "short", "unsigned short", "long", "char", "unsigned char"]


def find_function(text, addr):
    """(end of the marker line, start of the body '{', end of the body '}' + 1)."""
    m = re.search(r"\b(?:MATCH|WIP)_FUNC\(\s*0x0*%X\s*\)[^\n]*\n" % addr, text, re.I)
    if not m:
        sys.exit("no marker for 0x%X" % addr)
    i, depth, start_body = m.end(), 0, None
    n = len(text)
    while i < n:
        c = text[i]
        if text.startswith("//", i):
            i = text.index("\n", i)
            continue
        if text.startswith("/*", i):
            i = text.index("*/", i) + 2
            continue
        if c in "\"'":
            j = i + 1
            while text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            continue
        if c == "{":
            if depth == 0 and start_body is None:
                start_body = i
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0 and start_body is not None:
                return m.end(), start_body, i + 1
        i += 1
    sys.exit("unbalanced braces after marker 0x%X" % addr)


def code_part(line):
    return line.split("//", 1)[0].rstrip()


def simple(line):
    c = code_part(line)
    return bool(c.strip()) and c.endswith(";") and not CTRL.match(c) and c.count(";") == 1


def indent(line):
    return len(line) - len(line.lstrip())


def bounded(c, i, j):
    """Is c[i:j] a whole operand of a lower-precedence context? (so that
    swapping `a + b` inside `x * a + b * y` is refused)"""
    before, after = c[:i].rstrip(), c[j:].lstrip()
    ok_before = before == "" or before.endswith(("(", ",", "=", "[", "&&", "||", "?", ":", "return")) and \
        not before.endswith(("==", "!=", "<=", ">="))
    ok_after = after == "" or after.startswith((")", ",", ";", "]", "&&", "||", "?", ":"))
    return ok_before and ok_after


def lhs(line):
    m = re.match(r"^\s*(?:" + TYPE_WORDS + r")?\**\s*([\w.\->\[\]*]+?)\s*([-+*/|&^]?=)(?!=)", code_part(line))
    if m:
        return m.group(1)
    m = re.match(r"^\s*(?:\+\+|--)?\s*([\w.\->\[\]]+)\s*(?:\+\+|--)?\s*;", code_part(line))
    return m.group(1) if m else None


def independent(a, b, lines):
    """May simple lines a and b trade places? No identifier written by one may
    appear in the other, and a call may only pass a store to a declared local."""
    ta, tb = set(re.findall(r"\w+", code_part(a))), set(re.findall(r"\w+", code_part(b)))
    la, lb = lhs(a), lhs(b)
    wa = set(re.findall(r"\w+", la or "")) - set(TYPE_KW)
    wb = set(re.findall(r"\w+", lb or "")) - set(TYPE_KW)
    root = lambda l: re.findall(r"\w+", l or "")[-1:] if l and not re.search(r"->|\.|\[|\*", l) else []
    if (root(la) and root(la)[0] in tb) or (root(lb) and root(lb)[0] in ta):
        return False
    if la and lb and (wa & wb):
        return False
    if (la and re.search(r"->|\.|\[|\*", la) and wa & tb) or (lb and re.search(r"->|\.|\[|\*", lb) and wb & ta):
        return False
    ca, cb = "(" in code_part(a).split("=")[-1], "(" in code_part(b).split("=")[-1]
    if LOOSE and not (ca and cb):
        return True
    if ca and cb:
        return False
    locs = set(re.findall(r"(?m)^\s*" + TYPE_WORDS + r"\**\s*(\w+)", "\n".join(lines)))
    if ca and not (lb and lb in locs) or cb and not (la and la in locs):
        return False
    return True


LOOSE = False  # --loose: let a field store pass a call (the callee must not read it)
TYPE_KW = ["const", "unsigned", "signed", "int", "short", "char", "long", "float", "double", "bool"]


def mutate(lines, rng, types):
    lines = lines[:]
    op = rng.choice(["swap", "swap", "move", "comm", "comm", "cmp", "split", "inline", "inline", "ifswap", "ifswap"]
                    + (["type", "const"] if types else []))
    if op in ("inline", "ifswap"):
        r = (inline_local if op == "inline" else if_swap)("\n".join(lines), rng)
        return (r.split("\n") if r is not None else None), op
    idx = list(range(len(lines)))
    rng.shuffle(idx)
    if op == "const":
        for i in idx:
            c = code_part(lines[i])
            hits = list(re.finditer(r"(<=|>=|<|>)\s*(-?\d+)\b(?!\.)", c))
            if hits:
                h = rng.choice(hits)
                o, k = h.group(1), int(h.group(2))
                rep = {"<": "<= %d" % (k - 1), "<=": "< %d" % (k + 1), ">": ">= %d" % (k + 1), ">=": "> %d" % (k - 1)}[o]
                lines[i] = lines[i][:h.start()] + rep + lines[i][h.end():]
                return lines, op
        return None, op
    if op in ("swap", "move"):
        for i in idx:
            if not simple(lines[i]):
                continue
            k = 1 if op == "swap" else rng.randint(2, 5)
            j = i + rng.choice((-k, k))
            if not (0 <= j < len(lines)):
                continue
            lo, hi = min(i, j), max(i, j)
            run = lines[lo:hi + 1]
            if all(simple(x) and indent(x) == indent(lines[i]) for x in run) and \
                    all(independent(lines[i], x, lines) for x in run if x is not lines[i]):
                lines.insert(j, lines.pop(i))
                return lines, op
        return None, op
    if op in ("comm", "cmp"):
        rx = COMM if op == "comm" else CMP
        for i in idx:
            c = code_part(lines[i])
            if c.lstrip().startswith("#"):
                continue
            hits = list(rx.finditer(c))
            if not hits:
                continue
            hits = [h for h in hits if bounded(c, h.start(), h.end())]
            if not hits:
                continue
            h = rng.choice(hits)
            a, o, b = h.group(1), h.group(2), h.group(3)
            if a == b:
                continue
            rep = "%s %s %s" % (b, o if op == "comm" else FLIP[o], a)
            lines[i] = lines[i][:h.start()] + rep + lines[i][h.end():]
            return lines, op
        return None, op
    if op == "split":
        for i in idx:
            c = code_part(lines[i])
            m = re.match(r"^(\s*)(" + TYPE_WORDS + r"\**\s*)(\w+)\s*=\s*([^;,]+);$", c)
            if m and DECL.match(c):
                ind = m.group(1)
                lines[i:i + 1] = ["%s%s%s;" % (ind, m.group(2), m.group(3)), "%s%s = %s;" % (ind, m.group(3), m.group(4).strip())]
                return lines, op
        return None, op
    if op == "type":
        for i in idx:
            c = code_part(lines[i])
            if not DECL.match(c):
                continue
            for t in sorted(TYPES, key=len, reverse=True):
                m = re.match(r"^(\s*)" + t + r"(\s+\**\w)", c)
                if m:
                    nt = rng.choice([x for x in TYPES if x != t])
                    lines[i] = m.group(1) + nt + lines[i][m.end(1) + len(t):]
                    return lines, op
        return None, op
    return None, op


def match_brace(t, i):
    """index just past the brace block that opens at t[i] == '{'."""
    d = 0
    while i < len(t):
        if t[i] == "{":
            d += 1
        elif t[i] == "}":
            d -= 1
            if d == 0:
                return i + 1
        i += 1
    return None


def match_paren(t, i):
    d = 0
    while i < len(t):
        if t[i] == "(":
            d += 1
        elif t[i] == ")":
            d -= 1
            if d == 0:
                return i + 1
        i += 1
    return None


def if_swap(t, rng):
    """`if (c) {A} else {B}` -> `if (!(c)) {B} else {A}` (braced arms, not else-if)."""
    hits = [m.start() for m in re.finditer(r"\bif\s*\(", t)]
    rng.shuffle(hits)
    for h in hits:
        if re.search(r"else\s*$", t[:h]):
            continue
        p0 = t.index("(", h)
        p1 = match_paren(t, p0)
        if p1 is None:
            continue
        m = re.match(r"\s*\{", t[p1:])
        if not m:
            continue
        a0 = p1 + m.end() - 1
        a1 = match_brace(t, a0)
        if a1 is None:
            continue
        m2 = re.match(r"\s*else\s*\{", t[a1:])
        if not m2:
            continue
        b0 = a1 + m2.end() - 1
        b1 = match_brace(t, b0)
        if b1 is None:
            continue
        cond = t[p0 + 1:p1 - 1].strip()
        neg = cond[1:].strip() if re.fullmatch(r"!\s*\w+(->\w+|\.\w+)*", cond) else "!(%s)" % cond
        return t[:h] + "if (%s) %s else %s" % (neg, t[b0:b1], t[a0:a1]) + t[b1:]
    return None


def inline_local(t, rng):
    """drop `T x = <simple expr>;` and use the expression at every use of x
    (re-reading a field instead of caching it: docs/matching.md batch 12)."""
    decls = list(re.finditer(r"(?m)^[ \t]*" + TYPE_WORDS + r"\**\s*(\w+)\s*=\s*(" + OPERAND + r")\s*;[^\n]*\n", t))
    rng.shuffle(decls)
    for d in decls:
        name, expr = d.group(1), d.group(2)
        if "(" in expr:          # never duplicate a call
            continue
        rest = t[d.end():]
        if re.search(r"(?<![=!<>])\b%s\b\s*([-+*/|&^]?=(?!=)|\+\+|--)|(\+\+|--|&)\s*\b%s\b" % (name, name), rest):
            continue
        if not re.search(r"\b%s\b" % name, rest) or re.search(r"\b%s\b" % name, expr):
            continue
        # every variable the expression reads must stay unchanged after it
        if any(re.search(r"(?<![=!<>])\b%s\b\s*([-+*/|&^]?=(?!=)|\+\+|--)|(\+\+|--|&)\s*\b%s\b" % (w, w), rest)
               for w in set(re.findall(r"[A-Za-z_]\w*", expr))):
            continue
        return t[:d.start()] + re.sub(r"(?<![.>\w])%s\b" % name, expr, rest)
    return None


def asm_text(code, masked):
    """match.asm_lines, but a relocated operand reads <reloc> on both sides
    (ours holds 0 there, which match.py prints as `[0]` / `push 0`)."""
    out = []
    for ins in M.md.disasm(code, 0):
        t = ("%s %s" % (ins.mnemonic, ins.op_str)).strip()
        if any(o in masked for o in range(ins.address, ins.address + ins.size)):
            t = re.sub(r"\b(0x[0-9a-f]+|\d+)\b", "<reloc>", t)
        out.append(t)
    return out


class Scorer:
    def __init__(self, tu, addr):
        self.addr = addr
        self.text = open(tu, errors="replace").read()
        self.mstart, self.bstart, self.bend = find_function(self.text, addr)
        self.size = M.load_catalog()[addr]["size"]
        self.orig = M.original(addr, self.size)
        self.dir = os.path.join(M.ROOT, "build", "permute", "%06X" % addr)
        shutil.rmtree(self.dir, ignore_errors=True)
        os.makedirs(self.dir)
        inc = os.path.dirname(os.path.relpath(os.path.abspath(tu), M.ROOT))
        if inc not in M.CFLAGS:
            M.CFLAGS += ["/I", inc]
        self.n = 0
        self.ext = os.path.splitext(tu)[1]

    def tu_text(self, body, pre="", post=""):
        t = self.text
        marker_line = t.rfind("\n", 0, self.mstart - 1) + 1
        tail = ("\n" + post) if post else ""
        return t[:marker_line] + pre + t[marker_line:self.bstart] + body + tail + t[self.bend:]

    def body(self):
        return self.text[self.bstart:self.bend]

    def score_many(self, texts):
        files = []
        for t in texts:
            sub = os.path.join(self.dir, "b%03d" % (self.n // BATCH))
            os.makedirs(sub, exist_ok=True)
            f = os.path.join(sub, "v%05d%s" % (self.n, self.ext))
            self.n += 1
            open(f, "w").write(t)
            files.append(f)
        groups = {}
        for f in files:
            groups.setdefault(os.path.dirname(f), []).append(f)
        with open(os.devnull, "w") as null, contextlib.redirect_stdout(null):
            with concurrent.futures.ThreadPoolExecutor(4) as ex:
                list(ex.map(M.compile_tus, groups.values()))
        return [self.score_obj(f) for f in files]

    def score_obj(self, f):
        obj = os.path.join(M.OUT, os.path.splitext(os.path.relpath(f, M.ROOT))[0] + ".obj")
        if not os.path.exists(obj):
            return 999
        funcs = M.read_coff(obj)
        sym = M.find_symbol(funcs, self.addr)
        if not isinstance(sym, str):
            return 999
        ours, masked = funcs[sym]
        size, orig = self.size, M.original(self.addr, max(self.size, len(ours)))
        a, b = asm_text(orig[:size], masked), asm_text(ours, masked)
        sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
        nd = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal")
        tail_ok = all((size + i) in masked or x in (0x90, 0xCC) or orig[size + i] == x
                      for i, x in enumerate(ours[size:]))
        same = len(ours) >= size and tail_ok and all(o in masked or orig[o] == ours[o] for o in range(size))
        return 0 if same else max(nd, 1)


def minimize(S, orig, lines, score):
    """Undo every hunk (or pair of hunks: a moved line) of the winning variant
    that isn't needed for its score. A trial may only add lines the winner
    added and drop lines the winner dropped, so a half-undone move (a lost or
    duplicated statement) is never accepted."""
    from collections import Counter
    co, cb = Counter(orig), Counter(lines)
    add, rem = cb - co, co - cb
    while True:
        ops = [o for o in difflib.SequenceMatcher(a=orig, b=lines, autojunk=False).get_opcodes() if o[0] != "equal"]
        if not ops:
            return lines
        trials = []
        for sel in [[o] for o in ops] + [[o, q] for k, o in enumerate(ops) for q in ops[k + 1:]]:
            t = lines[:]
            for _, i1, i2, j1, j2 in sorted(sel, key=lambda o: -o[3]):
                t[j1:j2] = orig[i1:i2]
            ct = Counter(t)
            if not (ct - co) - add and not (co - ct) - rem:
                trials.append(t)
        if not trials:
            return lines
        sc = S.score_many([S.tu_text("{" + "\n".join(c) + "}") for c in trials])
        ok = [k for k, s in enumerate(sc) if s <= score]
        if not ok:
            return lines
        lines = trials[ok[0]]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tu")
    ap.add_argument("addr")
    ap.add_argument("--pragmas", action="store_true")
    ap.add_argument("--climb", type=int, default=None)
    ap.add_argument("--pop", type=int, default=120)
    ap.add_argument("--types", action="store_true")
    ap.add_argument("--seed", type=int, default=None)
    ap.add_argument("--keep", action="store_true")
    ap.add_argument("--loose", action="store_true")
    a = ap.parse_args()
    addr = int(a.addr, 16)
    global LOOSE
    LOOSE = a.loose
    if not a.pragmas and a.climb is None:
        a.pragmas, a.climb = True, 20
    rng = random.Random(a.seed)
    S = Scorer(a.tu, addr)
    body0 = S.body()
    if a.pragmas:
        sc = S.score_many([S.tu_text(body0, pre, post) for _, pre, post in PRAGMAS])
        print("pragma sweep (0 = byte-exact, 999 = no object):")
        for (name, _, _), s in zip(PRAGMAS, sc):
            print("  %-22s %d" % (name, s))
    best_lines, best = None, None
    if a.climb:
        cur = body0[1:-1].split("\n")
        best = S.score_many([S.tu_text(body0)])[0]
        print("start", best)
        best_lines, seen = cur, {"\n".join(cur)}
        for rnd in range(a.climb):
            cands = []
            for _ in range(a.pop * 4):
                if len(cands) >= a.pop:
                    break
                ls = best_lines
                for _ in range(rng.choice((1, 1, 2, 3))):
                    nl, _op = mutate(ls, rng, a.types)
                    if nl is not None:
                        ls = nl
                k = "\n".join(ls)
                if k not in seen:
                    seen.add(k)
                    cands.append(ls)
            if not cands:
                break
            sc = S.score_many([S.tu_text("{" + "\n".join(c) + "}") for c in cands])
            m = min(sc)
            print("round %d: best %d (current %d, %d variants)" % (rnd, m, best, len(cands)))
            if m < best or (m == best and rng.random() < 0.5):
                best_lines, best = cands[sc.index(m)], m
            if best == 0:
                break
        if best < 999:
            best_lines = minimize(S, cur, best_lines, best)
        new_body = "{" + "\n".join(best_lines) + "}"
        open(os.path.join(S.dir, "best" + S.ext), "w").write(S.tu_text(new_body))
        print("BEST %d" % best)
        sys.stdout.writelines(difflib.unified_diff(body0.splitlines(True), new_body.splitlines(True),
                                                   "current", "best"))
        print()
    if not a.keep:
        for d in os.listdir(S.dir):
            if d.startswith("b"):
                shutil.rmtree(os.path.join(S.dir, d), ignore_errors=True)


if __name__ == "__main__":
    main()
