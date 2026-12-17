#!/usr/bin/env python3
"""Guided batch search over WIP bodies: semantics-preserving source mutations near the first divergence.

    ./venv/bin/python Scripts/guided_search.py 0xADDR [0xADDR ...] [-j 6] [--force]
    ./venv/bin/python Scripts/guided_search.py --all [--exclude-file Source/app/x.cpp] [--exclude 0xADDR ...]
    ./venv/bin/python Scripts/guided_search.py --md            (only rewrite docs/guided_search.md)
    ./venv/bin/python Scripts/guided_search.py 0xADDR --show   (print the cached best edit as a diff)

For each WIP: compile its TU (a scratch copy under build/study/gsearch/<ADDR>/, never Source/) with a
/FAsc listing, find the first divergence with match.py's block distance (the first differing
instruction of the first differing aligned block, mapped to a source line through the listing), and
apply single mutations to the statements within --window statements of that line. Every single is
compiled in the real TU copy and scored by (blk, flat diff); then the best --pairs singles are combined
pairwise; with --rounds > 1 the best candidate becomes the new base and the window re-centres on its
first divergence (greedy).

Mutations (each keeps the logic; docs/matching.md "Guided search"):
  goto_join     copy the statement(s) after an if/else chain into the end of one fall-through arm plus
                `goto L;`, `L:` after the surviving copy (0x5866B0); 1 or 2 statements
  ret_goto      an early `return X;` -> `goto L;` to a later identical `return X;` (labelled), and back
                (`goto L;` whose label is followed by `return X;` -> `return X;`)
  ptr_local     `E->f = v;` / `E->m(..);` through a compound E -> `{ T* p = E; p->f = v; }`; a run of
                statements through the same E shares one local (0x4F4920, 0x4D70C0, 0x44F1D0). T comes
                from a VC6 type probe (`{ GsProbe q = (E); }` -> error C2440 names E's type)
  copy_add      `x = a + b;` -> `x = a; x += b;` (also -), when x is not read in b (0x44F1D0)
  tern_split    a ternary argument/right-hand side -> if/else with two whole statements (0x58C420)
  tern_join     the reverse: if/else whose arms are one statement differing in one operand -> ternary
  full_arms     `if (c) {A} B;` -> `if (c) {A; B;} else {B;}`; sink an identical last statement of both
                arms after the if; hoist an identical first statement above it (only when it writes
                nothing the condition reads and makes no call) (0x5A2800, 0x543ED0)
  narrow        move a function-scope `T x;` (no or constant initialiser) into the smallest non-loop
                block holding all its uses, or one level in (0x5C56B0)
  drop_temp     `T t = e;` read once in the next statement -> e inlined; only when the probe says e has
                type T, e makes no call and has no side effect, and t's address is not taken
  assign_cond   `x = e; if (x ...)` <-> `if ((x = e) ...)`
  swap          adjacent independent simple statements (permute.py's rule)
  comm          commutative operand swap (permute.py's COMM)

Logic guard: a candidate whose code has another call multiset (relocation targets / vtable slots and
counts) or another set of struct displacements / immediates than the base (wip_triage.facts) is
rejected, unless it matches the original byte for byte.

Hangs: every cl.exe batch has a timeout (--timeout 120 s for one file, +10 s per extra file). On expiry the
wine process group and any process whose command line names this WIP's scratch directory are killed, the
batch is retried one file at a time, and a variant that hangs again counts as failed (VC5 loops forever on
some XAudio mutants, 0x5F1F20).

  switch_ret    in a switch followed by `return X;`: a case's `return X;` <-> `break;` (0x5DFF50)
  switch_join   a case's `break;` -> copies of the 1-2 statements after the switch + `goto L;` (goto_join)
  select_arms, both_arms, name_arg (see --prio; name_arg only on statements with exactly two calls)

Braceless guard: no mutation may add, drop or split statements right after a braceless if/else/for/while
header (it would change what the header controls); a one-line-for-one-line replacement is allowed.

--prio (docs/c2_tools.md "prioscan"): directed by Scripts/c2/prioscan.py's results (the WIPs with a match/closer
verdict, --all = all of them): the centres are the statements that touch the named live ranges, every candidate
is compiled with a logging C2 (raforce, no override) and the ranges' priorities are read from its log; among
equal distances the candidate that flips the colour order of a target against its competitors (the rows its forced
value crosses in the base log: order_progress) wins, then the one that moves the priority toward the forced value;
such a step is kept as the next base even when the code does not change yet. Extra mutations: select_arms, inline_one, name_arg (their
docstrings). Cache build/study/gsearch/results_prio.json, doc: the "Applied" section of docs/prio_scan.md.

Output: build/study/gsearch/results.json (cache: address + TU hash + script version; --force redoes)
and docs/guided_search.md. Nothing in Source/ is modified; Scripts/apply_hits.py applies the hits (best_body)
and runs the gate. comm / split_decl / cmp mutations are capped per window (they rarely hit).
"""
import argparse
import collections
import concurrent.futures as cf
import datetime
import difflib
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import time
import traceback

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import match as M        # noqa: E402
import permute as P      # noqa: E402
import wip_triage as T   # noqa: E402

ROOT = M.ROOT
OUT = os.path.join(ROOT, "build", "study", "gsearch")
CACHE = os.path.join(OUT, "results.json")
DOC = os.path.join(ROOT, "docs", "guided_search.md")
VERSION = 8
BATCH = 24
COMPILE_TIMEOUT = 120         # seconds for one file (+10 s per extra file in a batch); --timeout
LOCK = threading.Lock()


# ---------------------------------------------------------------- compile + score

PRIO_TREE = None             # --prio: a raforce tree (logging C2, no override); set by prio_tree()


def prio_tree():
    """build/study/gsearch/_prio_tree: Scripts/c2/whatif/raforce.py's C2 with an empty override table, i.e.
    the stock code generator plus the ranames log (each candidate's colour rows come with its compile)."""
    sys.path.insert(0, os.path.join(HERE, "c2", "whatif"))
    sys.path.insert(0, os.path.join(HERE, "c2"))
    import raforce
    t = os.path.join(OUT, "_prio_tree")
    dll = raforce.link_tree(t)
    srcs = [raforce.__file__, os.path.join(HERE, "c2", "rapatch.py")]
    if not os.path.exists(dll) or os.path.getmtime(dll) < max(os.path.getmtime(x) for x in srcs):
        raforce.build(raforce.stock_c2(), dll + ".new")
        os.replace(dll + ".new", dll)
    return t


def compile_batch(files, tu_rel_dir, listing=False):
    """Compile scratch copies of one TU (same Source dir) into their own directory; returns cl output."""
    cl, path, inc = M.toolchain(tu_rel_dir)
    if PRIO_TREE and cl.startswith(M.VC6):
        cl = os.path.join(PRIO_TREE, "VC98", "Bin", "CL.EXE")
        path = [os.path.join(M.VC6, "Common", "MSDev98", "Bin"), os.path.join(PRIO_TREE, "VC98", "Bin")]
    env = dict(os.environ, WINEDEBUG="-all", WINEPATH=";".join(M.winpath(p) for p in path),
               INCLUDE=M.winpath(inc))
    od = os.path.dirname(files[0])
    for f in files:
        o = os.path.splitext(f)[0] + ".obj"
        if os.path.exists(o):
            os.remove(o)
    flags = [x for x in M.CFLAGS] + ["/I", tu_rel_dir]
    extra = ["/FAsc", "/Fa" + M.winpath(od) + "\\"] if listing else []
    with tempfile.TemporaryFile() as out:
        pr = subprocess.Popen(["wine", cl, *flags, *extra, "/Fo" + M.winpath(od) + "\\", *[M.winpath(f) for f in files]],
                              cwd=ROOT, env=env, stdin=subprocess.DEVNULL, stdout=out, stderr=subprocess.STDOUT,
                              start_new_session=True)
        try:
            pr.wait(timeout=COMPILE_TIMEOUT + 10 * (len(files) - 1))
        except subprocess.TimeoutExpired:
            # VC5/VC6 can loop forever on a mutated body (0x5F1F20, XAudio): kill the whole wine
            # tree (cl.exe, c1/c2 children) and every process whose command line names this
            # WIP's own scratch directory (Z:\\...\\build\\study\\gsearch\\<ADDR>, nothing else);
            # the batch's variants count as failed (no obj)
            try:
                os.killpg(pr.pid, 9)
            except OSError:
                pass
            kill_named(M.winpath(od))
            pr.wait()
            for f in files:
                o = os.path.splitext(f)[0] + ".obj"
                if os.path.exists(o):
                    os.remove(o)
            return "timeout"
        out.seek(0)
        return out.read().decode("latin-1", "replace")


def kill_named(path):
    """SIGKILL the processes whose command line contains path (exact substring)."""
    ps = subprocess.run(["ps", "-axo", "pid=,command="], capture_output=True, text=True).stdout
    me = os.getpid()
    for line in ps.splitlines():
        pid, _, cmd = line.strip().partition(" ")
        if path in cmd and int(pid) != me:
            try:
                os.kill(int(pid), 9)
            except OSError:
                pass


def split_log(out, files):
    """--prio: keep one cl run's output (the C2 colour log of all its files: cl runs the front end on every
    file, then C2 on each, last file first) and note for each file its position in the run."""
    log = os.path.splitext(files[0])[0] + ".run.log"
    open(log, "w").write(out.replace("\r", ""))
    for f in files:
        open(os.path.splitext(f)[0] + ".log", "w").write("\n".join([log, f] + files) + "\n")


def competitors(rows, trow, needed):
    """--prio: the colour rows the target crosses when its priority is forced from its own to `needed` (the
    order key is (prio, tie): a forced value equal to a row's priority keeps the target's own tie). These are
    the ranges whose order against the target must flip; the absolute forced value is only one way to get it."""
    k0 = (int(trow["prio"]), int(trow["tie"]))
    k1 = (needed, int(trow["tie"]))
    lo, hi = min(k0, k1), max(k0, k1)
    out = []
    for r in rows:
        if r is trow:
            continue
        if lo < (int(r["prio"]), int(r["tie"])) < hi:
            out.append(dict(name=r["name"], k=int(r["k"], 16) & 0xFF, lines=list(r["lines"]),
                            prio=int(r["prio"]), tie=int(r["tie"])))
    return out


def find_comp(rows, c):
    """The row of competitor c in another candidate's colour log: a named range by its listing name (one web:
    the one sharing a defining line), a temp/constant by its kind and a defining line."""
    if c["name"] != "?":
        cand = [r for r in rows if r["name"] == c["name"]]
        if len(cand) > 1:
            cand = [r for r in cand if set(r["lines"]) & set(c["lines"])] or cand
    else:
        cand = [r for r in rows if (int(r["k"], 16) & 0xFF) == c["k"] and set(r["lines"]) & set(c["lines"])]
    return cand[0] if cand else None


def order_progress(prio, targets):
    """--prio score of one candidate: per target, per competitor, 1000 if the colour order of the pair is the
    forced one, else minus the priority gap still to close (ties count by the tie key). Higher is better."""
    p = 0
    for t in targets:
        tk = prio.get("~" + t["spec"])
        if tk is None:
            continue
        up = t["needed"] > t["before"]
        for k, _ in enumerate(t.get("comp", [])):
            ck = prio.get(f"~{t['spec']}~{k}")
            if ck is None:
                continue
            flipped = tk > ck if up else tk < ck
            p += 1000 if flipped else -abs(tk[0] - ck[0]) - 1
    return p


def prio_match(row, t):
    """Is ra_functions row `row` the --prio target t? Named: listing-name prefix; a temp/constant: its kind
    and defining line (pointers change between candidates)."""
    if t["spec"].startswith("_"):
        return row["name"].startswith(t["spec"])
    k = int(row["k"], 16) & 0xFF
    return t.get("rel") is not None and k == t["k"] and t["rel"] in row["lines"]


class Fn:
    """One compiled function: scores, guard fingerprint, first divergence."""

    def __init__(self, obj, va, catalog):
        self.ok = False
        self.prio = {}
        if not os.path.exists(obj):
            return
        full = M.read_coff_full(obj)
        funcs = {k: (d, m) for k, (d, m, _) in full.items()}
        sym = M.find_symbol(funcs, va)
        if not isinstance(sym, str):
            return
        ours, masked, rels = full[sym]
        self.same, self.diff, size, _, body = M.analyze(ours, masked, va, catalog)
        self.bk = None if self.same else M.blk_of(va, size, ours, masked, rels)
        self.blk = 0 if self.same else (self.bk["blk"] if self.bk else self.diff)
        self.score = (self.blk, self.diff)
        names = {}
        import check_calls
        for o, _, n in check_calls.coff(obj)[sym][1]:
            for k in range(4):
                names[o + k] = n
        calls = collections.Counter()
        texts = []
        for ins in M.md.disasm(body, 0):
            t = f"{ins.mnemonic} {ins.op_str}".strip()
            if any(o in masked for o in range(ins.address, ins.address + ins.size)):
                t = M.RELOC_NUM.sub("<reloc>", t)
            texts.append(M._distance_text(t))
            if ins.mnemonic == "call":
                n = next((names[o] for o in range(ins.address, ins.address + ins.size) if o in names), None)
                if n is None:
                    m = re.search(r"([+-] 0x[0-9a-f]+)\]$", ins.op_str)
                    n = "v" + (m.group(1).replace(" ", "") if m else "?")
                calls[n] += 1
        f, i, _ = T.facts(texts)
        self.calls, self.fields, self.imms = calls, f, i
        self.first = None                      # our offset of the first difference (original's order)
        if self.bk and self.bk.get("sites"):
            self.first = self.bk["sites"][0][1]
        self.ok = True

    def guard(self, base):
        """None if the logic fingerprint equals base's, else a reason."""
        if self.same:
            return None
        if self.calls != base.calls:
            return "calls"
        if self.fields != base.fields or self.imms != base.imms:
            return "facts"
        return None


# ---------------------------------------------------------------- body text helpers

def code(l):
    return P.code_part(l).strip()


def is_simple(l):
    c = code(l)
    return P.simple(l) and not re.match(r"^\w+\s*:", c) and "goto" not in c


def is_decl(l):
    return bool(P.DECL.match(P.code_part(l))) and not re.match(r"^\s*(return|delete|goto)\b", l)


def brace_end(lines, i):
    """Index of the line holding the `}` matching the last `{` on line i."""
    depth = 0
    for k in range(i, len(lines)):
        c = P.code_part(lines[k])
        c = re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'', '""', c)
        for ch in c:
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
                if depth == 0:
                    return k
    return None


def ind(l):
    return l[:len(l) - len(l.lstrip())]


def jumps_out(l):
    return bool(re.match(r"^(return|break|continue|goto)\b", code(l)))


def top_split(s, chars):
    """Positions of chars at paren/bracket depth 0 in s."""
    out, d = [], 0
    i = 0
    while i < len(s):
        ch = s[i]
        if ch in "([":
            d += 1
        elif ch in ")]":
            d -= 1
        elif ch == '"':
            j = i + 1
            while j < len(s) and s[j] != '"':
                j += 2 if s[j] == "\\" else 1
            i = j
        elif d == 0 and ch in chars:
            out.append(i)
        i += 1
    return out


def if_chain(lines, h):
    """For a line h `if (...) {` (or `} else if`...), the arms [(open line, close line)] and the end line."""
    c = code(lines[h])
    if not (re.match(r"^(\}\s*else\s+)?if\s*\(", c) and c.endswith("{")):
        return None
    arms = []
    k = h
    while True:
        e = brace_end(lines, k) if k == h else brace_end_from_open(lines, k)
        if e is None:
            return None
        arms.append((k, e))
        ce = code(lines[e])
        if re.match(r"^\}\s*else\b.*\{$", ce):        # `} else {` / `} else if (..) {` on the close line
            k = e
            continue
        if ce == "}" and e + 1 < len(lines) and re.match(r"^else\b.*\{$", code(lines[e + 1])):
            k = e + 1
            continue
        return arms, e


def brace_end_from_open(lines, k):
    """Like brace_end, but line k may start with `}` closing the previous arm (`} else {`)."""
    c = P.code_part(lines[k])
    depth = 0
    started = False
    for kk in range(k, len(lines)):
        cc = P.code_part(lines[kk])
        cc = re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'', '""', cc)
        for idx, ch in enumerate(cc):
            if kk == k and not started and ch == "}":
                continue                               # the previous arm's close
            if ch == "{":
                depth += 1
                started = True
            elif ch == "}":
                depth -= 1
                if depth == 0 and started:
                    return kk
    return None


def last_code(lines, lo, hi):
    """Index of the last code line in lines[lo:hi], or None."""
    for k in range(hi - 1, lo - 1, -1):
        if code(lines[k]):
            return k
    return None


def next_code(lines, k):
    for j in range(k + 1, len(lines)):
        if code(lines[j]):
            return j
    return None


def prev_code(lines, k):
    for j in range(k - 1, -1, -1):
        if code(lines[j]):
            return j
    return None


CTRL_HEAD = re.compile(r"^(\}\s*)?((else\s+)?if|for|while)\s*\(.*\)$|^(\}\s*)?else$|^do$")


def braceless_head(l):
    """A control-statement header whose body is the next statement (no `{`)."""
    c = code(l)
    return bool(c) and not c.endswith((";", "{", "}")) and bool(CTRL_HEAD.match(c))


def breaks_braceless(lines, r):
    """True when the edit lines -> r inserts, deletes or splits statements right after a braceless header
    (`if (c) a = x; if (a) ...` -> `if (c) if ((a = x)) ...` changes what the header controls; 0x4AFAC0).
    A one-line-for-one-line replacement keeps the single body statement and is allowed."""
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, lines, r, autojunk=False).get_opcodes():
        if op == "equal" or op == "replace" and i2 - i1 == 1 and j2 - j1 == 1:
            continue
        p = prev_code(lines, i1)
        if p is not None and braceless_head(lines[p]):
            return True
        q = last_code(lines, i1, i2)
        if q is not None and braceless_head(lines[q]):
            return True
    return False


class Mut:
    __slots__ = ("kind", "desc", "edits", "probe")

    def __init__(self, kind, desc, edits, probe=None):
        self.kind, self.desc, self.edits, self.probe = kind, desc, edits, probe


def apply(lines, muts):
    """Apply muts' edits ([(lo, hi, new lines)], disjoint) to lines; None if they overlap."""
    eds = sorted((e for m in muts for e in m.edits), key=lambda e: (e[0], e[1]))
    for a, b in zip(eds, eds[1:]):
        if a[1] > b[0] or (a[0] == a[1] == b[0] == b[1]):
            return None
    out = lines[:]
    for lo, hi, new in reversed(eds):
        out[lo:hi] = new
    return out


# ---------------------------------------------------------------- mutations

LBL = [0]


def label():
    LBL[0] += 1
    return f"gs_j{LBL[0]}"


def m_goto_join(lines, win):
    out = []
    for h in range(len(lines)):
        r = if_chain(lines, h)
        if not r:
            continue
        arms, end = r
        s = next_code(lines, end)
        if s is None:
            continue
        if not (any(lo - 6 <= x <= hi + 6 for x in (h, end, s) for lo, hi in [win])):
            continue
        for nstat in (1, 2):
            stmts = []
            k = s
            while k is not None and len(stmts) < nstat and is_simple(lines[k]) and not is_decl(lines[k]):
                stmts.append(k)
                k = next_code(lines, k)
            if len(stmts) < nstat:
                break
            for ai, (o, c) in enumerate(arms):
                lc = last_code(lines, o + 1, c)
                if lc is None or jumps_out(lines[lc]):
                    continue
                L = label()
                ii = ind(lines[lc])
                copy = [ii + code(lines[x]) for x in stmts] + [ii + f"goto {L};"]
                after = stmts[-1] + 1
                out.append(Mut("goto_join", f"arm {ai + 1} of the if at L{h + 1}: copy {nstat} tail stmt(s) "
                               f"(L{stmts[0] + 1}) + goto", [(c, c, copy), (after, after, [ind(lines[stmts[-1]]) + f"{L}: ;"])]))
    return out


def m_ret_goto(lines, win):
    out = []
    lo, hi = win
    rets = [k for k in range(len(lines)) if re.match(r"^return\b[^;]*;$", code(lines[k]))]
    for k in rets:
        if not lo <= k <= hi:
            continue
        later = [j for j in rets if j > k and code(lines[j]) == code(lines[k])]
        for j in sorted(set(later[-1:] + later[:1])):
            pj = prev_code(lines, j)
            if pj is not None and re.match(r"^\w+\s*:", code(lines[pj])):
                continue
            L = label()
            out.append(Mut("ret_goto", f"L{k + 1} `{code(lines[k])}` -> goto the one at L{j + 1}",
                           [(k, k + 1, [ind(lines[k]) + f"goto {L};"]), (j, j, [ind(lines[j]) + f"{L}:"])]))
    for k in range(lo, min(hi + 1, len(lines))):
        m = re.match(r"^goto (\w+);$", code(lines[k]))
        if not m:
            continue
        tgt = next((j for j in range(len(lines)) if re.match(r"^%s\s*:" % m.group(1), code(lines[j]))), None)
        if tgt is None:
            continue
        rest = code(lines[tgt]).split(":", 1)[1].strip()
        nxt = tgt if rest.startswith("return") else next_code(lines, tgt)
        if nxt is not None and re.match(r"^return\b[^;]*;$", code(lines[nxt]) if nxt != tgt else rest):
            r = code(lines[nxt]) if nxt != tgt else rest
            out.append(Mut("ret_goto", f"L{k + 1} goto {m.group(1)} -> `{r}`", [(k, k + 1, [ind(lines[k]) + r])]))
    return out


ARROW = re.compile(r"->")


def deref_prefix(c):
    """For `E->rest` statements with a compound E: (E, rest) split at the last top-level `->` of the
    callee / left-hand side."""
    # the lhs (before a top-level =) or the whole call
    eq = [i for i in top_split(c, "=") if (i + 1 >= len(c) or c[i + 1] != "=") and (i == 0 or c[i - 1] not in "=!<>")]
    head = c[:eq[0]] if eq else c
    # find the callee part: up to the first top-level `(`
    d = 0
    stop = len(head)
    for i, ch in enumerate(head):
        if ch == "(" and d == 0 and i > 0 and (head[i - 1].isalnum() or head[i - 1] == "_"):
            stop = i
            break
        if ch in "([":
            d += 1
        elif ch in ")]":
            d -= 1
    callee = head[:stop]
    pos, d = [], 0
    for i in range(len(callee) - 1):
        ch = callee[i]
        if ch in "([":
            d += 1
        elif ch in ")]":
            d -= 1
        elif d == 0 and callee[i:i + 2] == "->":
            pos.append(i)
    if not pos:
        return None
    e = callee[:pos[-1]].strip()
    if re.fullmatch(r"\w+", e) or not e:
        return None
    if not re.search(r"\[|->|\(\s*\*|^\*", e):
        return None
    if "++" in e or "--" in e or re.search(r"\w\s*\(", e):
        return None
    return e, c[pos[-1] + 2:]


def m_ptr_local(lines, win, types):
    out = []
    lo, hi = win
    k = max(lo, 0)
    while k <= min(hi, len(lines) - 1):
        c = code(lines[k])
        if not is_simple(lines[k]) or is_decl(lines[k]):
            k += 1
            continue
        r = deref_prefix(c)
        if not r:
            k += 1
            continue
        e, _ = r
        ty = types.get(e)
        run = [k]
        j = next_code(lines, k)
        while j is not None and is_simple(lines[j]) and not is_decl(lines[j]):
            r2 = deref_prefix(code(lines[j]))
            if not r2 or r2[0] != e:
                break
            run.append(j)
            j = next_code(lines, j)
        # the local is declared only if E's operands are not written by the run
        roots = set(re.findall(r"\w+", e))
        for n in (1, len(run)) if len(run) > 1 else (1,):
            seg = run[:n]
            if any(P.lhs(lines[x]) and set(re.findall(r"\w+", P.lhs(lines[x]) or "")) & roots and
                   not P.lhs(lines[x]).startswith(e + "->") for x in seg):
                continue
            if ty is None:
                continue
            body = [code(lines[x]) for x in seg]
            new = [deref_prefix(b) for b in body]
            ii = ind(lines[seg[0]])
            txt = " ".join(f"gp->{rest}" for _, rest in new)
            edits = [(seg[0], seg[-1] + 1, [ii + "{ " + f"{ty} gp = {e}; " + txt + " }"])]
            out.append(Mut("ptr_local", f"L{seg[0] + 1}{'-%d' % (seg[-1] + 1) if n > 1 else ''}: "
                           f"`{e}` through a block-scoped {ty}", edits, probe=e))
        k = run[-1] + 1
    return out


def ptr_probes(lines, win):
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        if is_simple(lines[k]) and not is_decl(lines[k]):
            r = deref_prefix(code(lines[k]))
            if r:
                out.append((k, r[0]))
    return out


def binary_ops(s):
    """Top-level binary + / - positions in s (not unary, not ++/--, not ->)."""
    out = []
    for i in top_split(s, "+-"):
        if s[i:i + 2] in ("++", "--", "->") or (i > 0 and s[i - 1] in "+-"):
            continue
        j = i - 1
        while j >= 0 and s[j] == " ":
            j -= 1
        if j < 0 or not (s[j].isalnum() or s[j] in "_)]."):
            continue
        out.append(i)
    return out


def m_copy_add(lines, win):
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        c = code(lines[k])
        m = re.match(r"^((?:[\w:]+\s*\**\s+)?)([\w.\->\[\]*()]+?)\s*=\s*(.+);$", c)
        if not m or not is_simple(lines[k]) or "?" in c:
            continue
        decl, x, rhs = m.group(1), m.group(2), m.group(3)
        if re.search(r"[=!<>]$", x) or "(" in x and not decl == "":
            pass
        ops = binary_ops(rhs)
        if not ops:
            continue
        i = ops[-1]
        a, op, b = rhs[:i].strip(), rhs[i], rhs[i + 1:].strip()
        if re.search(r"\b%s\b" % re.escape(re.findall(r"\w+", x)[-1]), b) or re.search(r"\w\s*\(", b):
            continue
        if top_split(a, "?<>&|=") or top_split(b, "?<>&|="):
            continue
        ii = ind(lines[k])
        out.append(Mut("copy_add", f"L{k + 1}: `{x} = {a}; {x} {op}= {b};`",
                       [(k, k + 1, [ii + f"{decl}{x} = {a}; {x} {op}= {b};"])]))
    return out


def ternary_in(s):
    """(start, qpos, cpos, end) of the first top-level-in-its-argument ternary, or None."""
    for q in [i for i, ch in enumerate(s) if ch == "?"]:
        # walk left to the argument start
        d, i = 0, q - 1
        while i >= 0:
            ch = s[i]
            if ch in ")]":
                d += 1
            elif ch in "([":
                if d == 0:
                    break
                d -= 1
            elif ch == "," and d == 0:
                break
            elif ch == "=" and d == 0 and (i == 0 or s[i - 1] not in "=!<>") and s[i + 1] != "=":
                break
            i -= 1
        start = i + 1
        d, j, colon, nest = 0, q + 1, None, 0
        while j < len(s):
            ch = s[j]
            if ch in "([":
                d += 1
            elif ch in ")]":
                if d == 0:
                    break
                d -= 1
            elif ch == "?" and d == 0:
                nest += 1
            elif ch == ":" and d == 0:
                if nest == 0 and colon is None:
                    colon = j
                else:
                    nest -= 1
            elif ch == "," and d == 0:
                break
            elif ch == ";" and d == 0:
                break
            j += 1
        if colon is None:
            continue
        return start, q, colon, j
    return None


def m_tern_split(lines, win):
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        c = code(lines[k])
        if "?" not in c or not is_simple(lines[k]) or is_decl(lines[k]) or c.startswith("return"):
            continue
        t = ternary_in(c)
        if not t:
            continue
        s, q, co, e = t
        cond, x, y = c[s:q].strip(), c[q + 1:co].strip(), c[co + 1:e].strip()
        pre, post = c[:s], c[e:]
        sp = lambda v: (" " if pre.endswith(("=", ",")) else "")
        ii = ind(lines[k])
        a = pre + sp(x) + x + post
        b = pre + sp(y) + y + post
        out.append(Mut("tern_split", f"L{k + 1}: ternary `{cond} ? {x} : {y}` -> if/else of two statements",
                       [(k, k + 1, [ii + f"if ({cond})", ii + "    " + a, ii + "else", ii + "    " + b])]))
    return out


def single_arm(lines, o):
    """For an arm starting at line o (`if (c)` alone, or `if (c) {`), (cond, stmt line, last line)."""
    c = code(lines[o])
    m = re.match(r"^if\s*\((.*)\)\s*(\{?)$", c)
    if not m:
        return None
    cond = m.group(1)
    if top_split(cond, ")") or cond.count("(") != cond.count(")"):
        return None
    if m.group(2):
        e = brace_end(lines, o)
        if e is None:
            return None
        body = [x for x in range(o + 1, e) if code(lines[x])]
        if len(body) != 1 or not is_simple(lines[body[0]]):
            return None
        return cond, body[0], e
    s = next_code(lines, o)
    if s is None or not is_simple(lines[s]):
        return None
    return cond, s, s


def m_tern_join(lines, win):
    out = []
    lo, hi = win
    for k in range(max(lo - 3, 0), min(hi, len(lines) - 1) + 1):
        a = single_arm(lines, k)
        if not a:
            continue
        cond, s1, end1 = a
        el = next_code(lines, end1)
        if el is None:
            continue
        ce = code(lines[el])
        if ce == "else":
            s2 = next_code(lines, el)
            if s2 is None or not is_simple(lines[s2]):
                continue
            end2 = s2
        elif ce == "else {" or (ce == "} else {" and el == end1):
            e2 = brace_end_from_open(lines, el)
            body = [x for x in range(el + 1, e2) if code(lines[x])] if e2 else []
            if len(body) != 1 or not is_simple(lines[body[0]]):
                continue
            s2, end2 = body[0], e2
        else:
            continue
        x1, x2 = code(lines[s1]), code(lines[s2])
        if is_decl(lines[s1]) or x1.startswith("return") != x2.startswith("return"):
            continue
        tok = lambda s: re.findall(r"\w+|->|[^\s\w]", s)
        t1, t2 = tok(x1), tok(x2)
        p = 0
        while p < min(len(t1), len(t2)) and t1[p] == t2[p]:
            p += 1
        q = 0
        while q < min(len(t1), len(t2)) - p and t1[-1 - q] == t2[-1 - q]:
            q += 1
        m1, m2 = t1[p:len(t1) - q], t2[p:len(t2) - q]
        if not m1 or not m2:
            continue
        j1, j2 = " ".join(m1), " ".join(m2)
        if top_split(j1, ",;=") or top_split(j2, ",;=") or j1.count("(") != j1.count(")") or j2.count("(") != j2.count(")"):
            continue
        # rebuild with the original spelling around the differing middle
        pre_t = t1[:p]
        # locate the prefix end in x1 by consuming tokens
        def cut(s, n):
            i, cnt = 0, 0
            for m in re.finditer(r"\w+|->|[^\s\w]", s):
                if cnt == n:
                    return m.start()
                cnt += 1
            return len(s)
        a1, b1 = cut(x1, p), cut(x1, len(t1) - q)
        a2, b2 = cut(x2, p), cut(x2, len(t2) - q)
        mid1, mid2 = x1[a1:b1].strip(), x2[a2:b2].strip()
        new = x1[:a1] + f"{cond} ? {mid1} : {mid2}" + x1[b1:]
        if pre_t and pre_t[-1] not in ("(", ",", "=", "return"):
            continue
        out.append(Mut("tern_join", f"L{k + 1}: if/else of two statements -> ternary `{cond} ? {mid1} : {mid2}`",
                       [(k, end2 + 1, [ind(lines[k]) + new])]))
    return out


def writes(l):
    x = P.lhs(l)
    return set(re.findall(r"\w+", x or ""))


def m_full_arms(lines, win):
    out = []
    lo, hi = win
    for h in range(len(lines)):
        r = if_chain(lines, h)
        if not r:
            continue
        arms, end = r
        if not (lo - 6 <= h <= hi + 6 or lo - 6 <= end <= hi + 6):
            continue
        cond_line = code(lines[h])
        cond = re.sub(r"^(\}\s*else\s+)?if\s*", "", cond_line)
        s = next_code(lines, end)
        fallth = all(not jumps_out(lines[last_code(lines, o + 1, c)]) for o, c in arms
                     if last_code(lines, o + 1, c) is not None)
        has_else = re.match(r"^(\}\s*)?else\s*\{$", code(lines[arms[-1][0]])) is not None and len(arms) > 1
        # if (c) {A} B;  ->  if (c) {A; B;} else {B;}   (and: B into every arm of an if/else chain)
        if s is not None and is_simple(lines[s]) and not is_decl(lines[s]) and fallth:
            ii = ind(lines[s])
            edits = []
            for o, c in arms:
                edits.append((c, c, [ind(lines[last_code(lines, o + 1, c) or o]) + code(lines[s])]))
            if not has_else:
                edits.append((end + 1, end + 1, [ind(lines[h]) + "else {", ii + "    " + code(lines[s]), ind(lines[h]) + "}"]))
                # the chain's close line `}` stays; else block appended after it
            edits.append((s, s + 1, []))
            if not has_else and code(lines[end]) != "}":
                continue
            out.append(Mut("full_arms", f"if at L{h + 1}: the next statement (L{s + 1}) into every arm"
                           + ("" if has_else else " + an else"), edits))
        if len(arms) >= 2 and has_else:
            lasts = [last_code(lines, o + 1, c) for o, c in arms]
            if all(x is not None for x in lasts) and len({code(lines[x]) for x in lasts}) == 1 \
                    and is_simple(lines[lasts[0]]) and not is_decl(lines[lasts[0]]):
                edits = [(x, x + 1, []) for x in lasts] + [(end + 1, end + 1, [ind(lines[h]) + code(lines[lasts[0]])])]
                out.append(Mut("full_arms", f"if at L{h + 1}: sink the identical last statement of every arm", edits))
            firsts = [next_code(lines, o) for o, c in arms]
            if all(x is not None and x < c for x, (o, c) in zip(firsts, arms)) \
                    and len({code(lines[x]) for x in firsts}) == 1 and is_simple(lines[firsts[0]]) \
                    and not is_decl(lines[firsts[0]]) and not re.search(r"\w\s*\(", code(lines[firsts[0]])) \
                    and not (writes(lines[firsts[0]]) & set(re.findall(r"\w+", cond))) \
                    and not re.match(r"^\}\s*else\s+if", " ".join(code(lines[o]) for o, _ in arms[1:])) \
                    and not code(lines[h]).startswith("}"):
                edits = [(x, x + 1, []) for x in firsts] + [(h, h, [ind(lines[h]) + code(lines[firsts[0]])])]
                out.append(Mut("full_arms", f"if at L{h + 1}: hoist the identical first statement of every arm", edits))
    return out


LOOP = re.compile(r"^(\}\s*)?(for|while|do)\b")


def m_narrow(lines, win):
    out = []
    lo, hi = win
    depth_at = []
    d = 0
    for l in lines:
        depth_at.append(d)
        c = re.sub(r'"(\\.|[^"\\])*"', '""', P.code_part(l))
        d += c.count("{") - c.count("}")
    for k, l in enumerate(lines):
        c = code(l)
        m = re.match(r"^((?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:\s*\*+\s*|\s+)\**)\s*(\w+)\s*(=\s*(-?\d+|0x[0-9a-fA-F]+|0|NULL)\s*)?;$", c)
        if not m or depth_at[k] != 1 or m.group(1).strip() in ("return", "goto", "delete"):
            continue
        name = m.group(2)
        uses = [j for j in range(len(lines)) if j != k and re.search(r"\b%s\b" % re.escape(name), P.code_part(lines[j]))]
        if not uses or min(uses) < k:
            continue
        # blocks (open line, close line) containing all uses, innermost last
        cands = []
        for o in range(k + 1, min(uses) + 1):
            co = code(lines[o])
            if not co.endswith("{"):
                continue
            e = brace_end_from_open(lines, o) if co.startswith("}") else brace_end(lines, o)
            if e is None or e < max(uses) or o >= min(uses):
                continue
            if LOOP.match(co) or (co == "{" and o > 0 and LOOP.match(code(lines[prev_code(lines, o) or 0]))):
                continue
            # a do-while / for header elsewhere: skip blocks whose enclosing header is a loop
            cands.append((o, e))
        if not cands:
            continue
        cands.sort(key=lambda x: x[0])
        for o, e in [cands[-1]] + ([cands[0]] if len(cands) > 1 else []):
            if not (lo - 8 <= o <= hi + 8 or any(lo <= u <= hi for u in uses)):
                continue
            # a loop between the declaration's block and the target that holds the uses: fine (target inside)
            if any(LOOP.match(code(lines[x])) for x in range(k + 1, o) if depth_at[x] < depth_at[o] and
                   brace_end(lines, x) is not None and (brace_end(lines, x) or 0) >= o):
                continue
            out.append(Mut("narrow", f"`{name}` (L{k + 1}) declared at the top of the block at L{o + 1}",
                           [(k, k + 1, []), (o + 1, o + 1, [ind(lines[o + 1] if o + 1 < len(lines) else lines[o]) + c])]))
    return out


def m_drop_temp(lines, win, types):
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        c = code(lines[k])
        m = re.match(r"^((?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:\s*\*+\s*|\s+)\**)\s*(\w+)\s*=\s*(.+);$", c)
        if not m or m.group(1).strip() in ("return", "goto", "delete") or not is_decl(lines[k]):
            continue
        ty, name, e = m.group(1).strip(), m.group(2), m.group(3)
        if re.search(r"\w\s*\(", e) or re.search(r"\+\+|--|(?<![=!<>])=(?!=)", e):
            continue
        uses = [j for j in range(len(lines)) if j != k and re.search(r"\b%s\b" % re.escape(name), P.code_part(lines[j]))]
        n = next_code(lines, k)
        if len(uses) != 1 or uses[0] != n:
            continue
        uc = P.code_part(lines[n])
        if len(re.findall(r"\b%s\b" % re.escape(name), uc)) != 1 or re.search(r"&\s*%s\b" % re.escape(name), uc):
            continue
        pt = types.get(e)
        if pt is None or norm_type(pt) != norm_type(ty):
            continue
        new = re.sub(r"\b%s\b" % re.escape(name), lambda _: f"({e})" if re.search(r"[^\w.\->\[\]]", e) else e, lines[n], count=1)
        out.append(Mut("drop_temp", f"L{k + 1}: drop `{name}`, inline `{e}` into L{n + 1}",
                       [(k, k + 1, []), (n, n + 1, [new])], probe=e))
    return out


def temp_probes(lines, win):
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        c = code(lines[k])
        m = re.match(r"^((?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:\s*\*+\s*|\s+)\**)\s*(\w+)\s*=\s*(.+);$", c)
        if m and is_decl(lines[k]) and not re.search(r"\w\s*\(", m.group(3)):
            out.append((k + 1, m.group(3)))     # probe after the declaration (operands in scope)
    return out


def norm_type(t):
    t = re.sub(r"\b(class|struct|union|enum)\s+", "", t)
    t = re.sub(r"\s+", "", t)
    t = t.replace("signedint", "int").replace("long", "int") if t in ("long", "signedint") else t
    return t


def m_assign_cond(lines, win):
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        c = code(lines[k])
        m = re.match(r"^(\w+)\s*=\s*([^=].*);$", c)
        n = next_code(lines, k)
        if m and is_simple(lines[k]) and n is not None:
            x, e = m.group(1), m.group(2)
            cn = code(lines[n])
            mm = re.match(r"^if\s*\(\s*(!?)\s*%s\b(.*)$" % re.escape(x), cn)
            if mm and not top_split(e, ","):
                rest = mm.group(2)
                new = ind(lines[n]) + f"if ({mm.group(1)}({x} = {e}){rest}"
                out.append(Mut("assign_cond", f"L{k + 1}: `{x} = ...` into the condition of L{n + 1}",
                               [(k, k + 1, []), (n, n + 1, [new + P.code_part(lines[n])[len(P.code_part(lines[n]).rstrip()):]])]))
        m = re.match(r"^if\s*\(\s*(!?)\(\s*(\w+)\s*=\s*([^=].*?)\)(.*)$", c)
        if m and not c.startswith("else"):
            neg, x, e, rest = m.groups()
            if e.count("(") != e.count(")"):
                continue
            ii = ind(lines[k])
            out.append(Mut("assign_cond", f"L{k + 1}: `({x} = ...)` out of the condition",
                           [(k, k + 1, [ii + f"{x} = {e};", ii + f"if ({neg}{x}{rest}"])]))
    return out


def m_swap(lines, win):
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        n = next_code(lines, k)
        if n is None or n != k + 1:
            continue
        a, b = lines[k], lines[n]
        if not (P.simple(a) and P.simple(b)) or P.indent(a) != P.indent(b):
            continue
        if re.search(r"\w+\s*:", code(a) + code(b)) or "goto" in code(a) + code(b):
            continue
        if not P.independent(a, b, lines):
            continue
        out.append(Mut("swap", f"L{k + 1}/L{n + 1}: swap", [(k, n + 1, [b, a])]))
    return out


def m_comm(lines, win):
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        c = P.code_part(lines[k])
        for m in P.COMM.finditer(c):
            if not P.bounded(c, m.start(), m.end()):
                continue
            a, op, b = m.group(1), m.group(2), m.group(3)
            if op in ("+", "*") and (re.search(r"\w\s*\(", a) and re.search(r"\w\s*\(", b)):
                continue
            new = c[:m.start()] + f"{b} {op} {a}" + c[m.end():]
            out.append(Mut("comm", f"L{k + 1}: `{a} {op} {b}` -> `{b} {op} {a}`",
                           [(k, k + 1, [new + lines[k][len(c):]])]))
    return out


def m_cmp(lines, win):
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        c = P.code_part(lines[k])
        for m in P.CMP.finditer(c):
            if not P.bounded(c, m.start(), m.end()) or m.group(1) == m.group(3):
                continue
            a, op, b = m.group(1), m.group(2), m.group(3)
            if op in ("<", ">") and "<" in c[m.start():m.end()] and re.search(r"\w\s*<\s*\w+\s*>", c):
                continue                         # a template argument, not a compare
            new = c[:m.start()] + f"{b} {P.FLIP[op]} {a}" + c[m.end():]
            out.append(Mut("cmp", f"L{k + 1}: `{a} {op} {b}` -> `{b} {P.FLIP[op]} {a}`",
                           [(k, k + 1, [new + lines[k][len(c):]])]))
    return out


def m_split_decl(lines, win):
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        c = P.code_part(lines[k])
        m = re.match(r"^(\s*)(" + P.TYPE_WORDS + r"\**\s*)(\w+)\s*=\s*([^;,]+);$", c)
        if m and P.DECL.match(c) and m.group(2).strip() not in ("return", "delete", "goto"):
            ii = m.group(1)
            out.append(Mut("split_decl", f"L{k + 1}: `{m.group(3)}` declared, then assigned",
                           [(k, k + 1, [f"{ii}{m.group(2)}{m.group(3)};", f"{ii}{m.group(3)} = {m.group(4).strip()};"])]))
    return out


def m_inline_local(lines, win):
    """permute.py's inline_local, for each candidate declaration in the window: `T x = <operand>;`
    dropped and the operand re-read at every use (x and the operand's variables never written after)."""
    out = []
    lo, hi = win
    WR = r"(?<![=!<>])\b%s\b\s*([-+*/|&^]?=(?!=)|\+\+|--)|(\+\+|--|&)\s*\b%s\b"
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        c = P.code_part(lines[k])
        m = re.match(r"^[ \t]*" + P.TYPE_WORDS + r"\**\s*(\w+)\s*=\s*(" + P.OPERAND + r")\s*;$", c)
        if not m or not P.DECL.match(c):
            continue
        name, expr = m.group(1), m.group(2)
        if "(" in expr or re.search(r"\b%s\b" % name, expr):
            continue
        rest = "\n".join(lines[k + 1:])
        if re.search(WR % (name, name), rest) or not re.search(r"\b%s\b" % name, rest):
            continue
        if any(re.search(WR % (w, w), rest) for w in set(re.findall(r"[A-Za-z_]\w*", expr))):
            continue
        new = re.sub(r"(?<![.>\w])%s\b" % name, expr, rest).split("\n")
        out.append(Mut("inline_local", f"L{k + 1}: drop `{name}`, re-read `{expr}` at its uses",
                       [(k, len(lines), new)]))
    return out


def m_select_arms(lines, win):
    """`x = E; if (x OP F) x = G;` -> `if (E OP F) x = G; else x = E;` (E and F without calls or side
    effects, x in neither): x is no longer read back after its first definition (0x440A20, prio 31 -> 23)."""
    out = []
    lo, hi = win
    SIDE = r"\w\s*\(|\+\+|--|(?<![=!<>])=(?!=)"
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        m = re.match(r"^(\w+)\s*=\s*([^=].*);$", code(lines[k]))
        n = next_code(lines, k)
        if not m or not is_simple(lines[k]) or n is None:
            continue
        x, e = m.group(1), m.group(2).strip()
        if re.search(SIDE, e) or re.search(r"\b%s\b" % x, e):
            continue
        mm = re.match(r"^if\s*\(\s*%s\s*(<=|>=|<|>|==|!=)\s*(.+)\)\s*(\{?)$" % re.escape(x), code(lines[n]))
        if not mm or re.search(SIDE, mm.group(2)) or re.search(r"\b%s\b" % x, mm.group(2)):
            continue
        g = next_code(lines, n)
        end = g
        if mm.group(3):
            end = next_code(lines, g) if g is not None else None
            if end is None or code(lines[end]) != "}":
                continue
        if g is None:
            continue
        mg = re.match(r"^%s\s*=\s*([^=].*);$" % re.escape(x), code(lines[g]))
        if not mg or not is_simple(lines[g]):
            continue
        after = next_code(lines, end)
        if after is not None and re.match(r"^(\}\s*)?else\b", code(lines[after])):
            continue
        ii = ind(lines[n])
        body = ind(lines[g])
        new = [ii + f"if ({e} {mm.group(1)} {mm.group(2).strip()})", body + code(lines[g]),
               ii + "else", body + f"{x} = {e};"]
        out.append(Mut("select_arms", f"L{k + 1}: `{x} = {e[:30]}; if ({x} {mm.group(1)} ..)` -> both arms assign",
                       [(k, end + 1, new)]))
    return out


CALLARG = re.compile(r"[A-Za-z_][\w.\->]*\(")


def call_args(c):
    """(start, end) of every argument of c that is itself a call `f(..)` / `p->f(..)`, where the enclosing
    call's other arguments make no call (moving it into a statement before keeps the evaluation order)."""
    out = []
    for m in CALLARG.finditer(c):
        o = m.end() - 1
        e = P.match_paren(c, o) if hasattr(P, "match_paren") else None
        if e is None:
            continue
        inner = c[o + 1:e - 1]
        parts, d, st = [], 0, 0
        for i, ch in enumerate(inner):
            if ch in "([":
                d += 1
            elif ch in ")]":
                d -= 1
            elif ch == "," and d == 0:
                parts.append((st, i))
                st = i + 1
        parts.append((st, len(inner)))
        calls = [(a, b) for a, b in parts if CALLARG.match(inner[a:b].strip())]
        if len(calls) != 1:
            continue
        a, b = calls[0]
        arg = inner[a:b]
        lead = len(arg) - len(arg.lstrip())
        sa, sb = o + 1 + a + lead, o + 1 + a + len(arg.rstrip())
        ex = c[sa:sb]
        if P.match_paren(ex, ex.index("(")) != len(ex):
            continue                                 # `f(x) + 1`: not a plain call
        out.append((sa, sb))
    return out


def arg_probes(lines, win):
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        if not is_simple(lines[k]) or re.match(r"^(return|if|for|while|switch|else)\b", code(lines[k])):
            continue
        c = P.code_part(lines[k])
        for a, b in call_args(c):
            out.append((k, c[a:b]))
    return out


def enclosing_switch(lines, k):
    """(open line, close line) of the switch whose body directly holds line k, or None when a loop (or
    nothing) encloses k first: `break` there would leave the loop, not the switch."""
    depth = 0
    for j in range(k - 1, -1, -1):
        c = re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'', '""', P.code_part(lines[j]))
        for ch in reversed(c):
            if ch == "}":
                depth += 1
            elif ch == "{":
                if depth:
                    depth -= 1
                    continue
                head = code(lines[j])
                if head == "{":
                    p = prev_code(lines, j)
                    head = code(lines[p]) if p is not None else ""
                if re.match(r"^switch\s*\(", head):
                    e = brace_end(lines, j)
                    return (j, e) if e is not None else None
                if re.match(r"^(\}\s*)?(for|while|do)\b", head) or re.match(r"^do\s*\{?$", head):
                    return None
    return None


def m_switch_ret(lines, win):
    """Inside a switch whose next statement is `return X;`: a case's `return X;` -> `break;` and back
    (0x5DFF50: `return 1` -> `break` to the shared final return, blk 8 -> 2); and switch_join: a case's
    `break;` -> copies of the 1-2 simple statements after the switch + `goto L;`, `L:` after them (the
    goto_join of a switch case)."""
    out = []
    lo, hi = win
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        c = code(lines[k])
        if not (c == "break;" or re.match(r"^return\b[^;]*;$", c)):
            continue
        sw = enclosing_switch(lines, k)
        if not sw:
            continue
        s = next_code(lines, sw[1])
        if s is None:
            continue
        cs = code(lines[s])
        if c != "break;" and cs == c:
            out.append(Mut("switch_ret", f"L{k + 1} `{c}` -> break (the switch is followed by it)",
                           [(k, k + 1, [ind(lines[k]) + "break;"])]))
        if c == "break;" and re.match(r"^return\b[^;]*;$", cs):
            out.append(Mut("switch_ret", f"L{k + 1} break -> `{cs}` (the statement after the switch)",
                           [(k, k + 1, [ind(lines[k]) + cs])]))
        if c == "break;":
            for nstat in (1, 2):
                stmts, j = [], s
                while j is not None and len(stmts) < nstat and is_simple(lines[j]) and not is_decl(lines[j]):
                    stmts.append(j)
                    j = next_code(lines, j)
                if len(stmts) < nstat:
                    break
                L = label()
                ii = ind(lines[k])
                out.append(Mut("switch_join", f"L{k + 1} break -> copy {nstat} stmt(s) after the switch "
                               f"(L{stmts[0] + 1}) + goto",
                               [(k, k + 1, [ii + code(lines[x]) for x in stmts] + [ii + f"goto {L};"]),
                                (stmts[-1] + 1, stmts[-1] + 1, [ind(lines[stmts[-1]]) + f"{L}: ;"])]))
    return out


def m_name_arg(lines, win, types):
    """`f(g(x));` -> `T a = g(x); f(a);` for a call argument that is a call (T from the type probe): the
    argument gets its own named value (a pick or a live range: 0x43C410's `Unit(u)` +4 on u)."""
    out = []
    for k, e in arg_probes(lines, win):
        t = types.get(e)
        if not t or "(" in t or t in ("void",):
            continue
        c = P.code_part(lines[k])
        i = c.find(e)
        name = "gs_a%d" % k
        new = lines[k][:i] + name + lines[k][i + len(e):]
        out.append(Mut("name_arg", f"L{k + 1}: `{e[:40]}` named ({t})",
                       [(k, k + 1, [ind(lines[k]) + f"{t} {name} = {e};", new])], probe=e))
    return out


def m_both_arms(lines, win):
    """`x = E; if (C) {.. x = F; ..}` -> `if (C) {.. x = F; ..} else x = E;` (also `T x = E;` -> `T x;`, and
    into an existing else as its first statement): x keeps one definition per path instead of a default plus an
    override (0x4B5320: s 59 -> 49, its source src 56 -> 41). E and C make no call and have no side effect;
    x is not read in C and only assigned (once, at the arm's top level) in the if arm; the else arm does not
    mention x."""
    out = []
    lo, hi = win
    SIDE = r"\w\s*\(|\+\+|--|(?<![=!<>])=(?!=)"
    for k in range(max(lo, 0), min(hi, len(lines) - 1) + 1):
        c = code(lines[k])
        m = re.match(r"^((?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:\s*\*+\s*|\s+)\**)?\s*(\w+)\s*=\s*([^=].*);$", c)
        if not m or not is_simple(lines[k]) or (m.group(1) or "").strip() in ("return", "delete", "goto"):
            continue
        ty, x, e = (m.group(1) or "").strip(), m.group(2), m.group(3).strip()
        if re.search(SIDE, e) or re.search(r"\b%s\b" % x, e):
            continue
        h, skip = next_code(lines, k), 0          # up to 3 simple statements between (not touching x or E)
        evars = set(re.findall(r"[A-Za-z_]\w*", e))
        while h is not None and skip < 3 and not code(lines[h]).startswith("if") and is_simple(lines[h]):
            ch = P.code_part(lines[h])
            if re.search(r"\b%s\b" % x, ch) or re.search(SIDE, re.sub(r"^[^=]*=", "", ch, 1)) or \
                    any(re.search(r"(?<![=!<>])\b%s\b\s*([-+*/|&^]?=(?!=)|\+\+|--)" % v, ch) for v in evars):
                h = None
                break
            h, skip = next_code(lines, h), skip + 1
        if h is None:
            continue
        mh = re.match(r"^if\s*\((.*)\)\s*(\{?)$", code(lines[h]))
        if not mh or re.search(SIDE, mh.group(1)) or re.search(r"\b%s\b" % x, mh.group(1)):
            continue
        o1 = h if mh.group(2) else next_code(lines, h)
        if o1 is None or (o1 != h and code(lines[o1]) != "{"):
            continue
        c1 = brace_end(lines, o1)
        if c1 is None:
            continue
        o2 = None
        cc = code(lines[c1])
        if re.match(r"^\}\s*else\s*\{$", cc):
            o2 = c1
        elif cc == "}":
            nx = next_code(lines, c1)
            cn = code(lines[nx]) if nx is not None else ""
            if cn.startswith("else"):
                if re.match(r"^else\s*\{$", cn):
                    o2 = nx
                elif cn == "else" and next_code(lines, nx) is not None and code(lines[next_code(lines, nx)]) == "{":
                    o2 = next_code(lines, nx)
                else:
                    continue
        else:
            continue
        uses = [j for j in range(o1 + 1, c1) if re.search(r"\b%s\b" % x, P.code_part(lines[j]))]
        if len(uses) != 1 or not re.match(r"^%s\s*=[^=]" % re.escape(x), code(lines[uses[0]])):
            continue
        ii = ind(lines[k])
        decl = [ii + f"{ty} {x};"] if ty else []
        jj = ind(lines[h])
        if o2 is not None:
            c2 = brace_end_from_open(lines, o2) if o2 == c1 else brace_end(lines, o2)
            if c2 is None or any(re.search(r"\b%s\b" % x, P.code_part(lines[j])) for j in range(o2 + 1, c2)):
                continue
            edits = [(k, k + 1, decl), (o2 + 1, o2 + 1, [jj + "    " + f"{x} = {e};"])]
        elif mh.group(2):
            edits = [(k, k + 1, decl), (c1, c1 + 1, [jj + "} else {", jj + "    " + f"{x} = {e};", jj + "}"])]
        else:
            edits = [(k, k + 1, decl), (c1 + 1, c1 + 1, [jj + "else", jj + "    " + f"{x} = {e};"])]
        out.append(Mut("both_arms", f"L{k + 1}: `{x} = {e[:30]}` default -> the else arm of L{h + 1}", edits))
    return out


def m_inline_one(lines, win):
    """inline_local at ONE use: `T x = <operand>;` kept, one statement re-reads the operand instead of x
    (one use fewer for x: its priority falls by 2*N of that block)."""
    out = []
    lo, hi = win
    WR = r"(?<![=!<>])\b%s\b\s*([-+*/|&^]?=(?!=)|\+\+|--)|(\+\+|--|&)\s*\b%s\b"
    for k in range(len(lines)):
        c = P.code_part(lines[k])
        m = re.match(r"^[ \t]*" + P.TYPE_WORDS + r"\**\s*(\w+)\s*=\s*(" + P.OPERAND + r")\s*;$", c)
        if not m or not P.DECL.match(c):
            continue
        name, expr = m.group(1), m.group(2)
        if "(" in expr or re.search(r"\b%s\b" % name, expr):
            continue
        rest = "\n".join(lines[k + 1:])
        if re.search(WR % (name, name), rest):
            continue
        if any(re.search(WR % (w, w), rest) for w in set(re.findall(r"[A-Za-z_]\w*", expr))):
            continue
        for j in range(max(lo, k + 1), min(hi, len(lines) - 1) + 1):
            cj = P.code_part(lines[j])
            if not re.search(r"(?<![.>\w])%s\b" % name, cj):
                continue
            new = re.sub(r"(?<![.>\w])%s\b" % name, expr, lines[j])
            out.append(Mut("inline_one", f"L{j + 1}: `{name}` -> `{expr}` (decl L{k + 1} kept)", [(j, j + 1, [new])]))
    return out


def negate(cond):
    """Logical negation of a condition, spelled plainly where that is safe."""
    c = cond.strip()
    if re.fullmatch(r"!\s*\w+(->\w+|\.\w+)*", c):
        return c[1:].strip()
    if c.startswith("!(") and c.endswith(")") and P.match_paren(c, 1) == len(c):
        return c[2:-1].strip()
    if not top_split(c, "&|?") and len([i for i in top_split(c, "=!<>")]) >= 1:
        for a, b in (("==", "!="), ("!=", "==")):
            parts = c.split(f" {a} ")
            if len(parts) == 2 and not top_split(parts[0], "=!<>") and not top_split(parts[1], "=!<>"):
                return f"{parts[0]} {b} {parts[1]}"
    if re.fullmatch(r"[\w.\->\[\]()]+", c) and c.count("(") == c.count(")") and not re.search(r"\w\(", c):
        return "!" + c
    return f"!({c})"


def m_if_swap(lines, win):
    """`if (c) {A} else {B}` -> `if (!(c)) {B} else {A}` for braced two-arm ifs in the window."""
    out = []
    lo, hi = win
    for h in range(max(lo - 3, 0), min(hi, len(lines) - 1) + 1):
        c = code(lines[h])
        m = re.match(r"^if\s*\((.*)\)\s*\{$", c)
        if not m:
            continue
        r = if_chain(lines, h)
        if not r or len(r[0]) != 2:
            continue
        (o1, c1), (o2, c2) = r[0]
        if not re.match(r"^(\}\s*)?else\s*\{$", code(lines[o2])):
            continue
        cond = m.group(1)
        neg = negate(cond)
        A = lines[h + 1:c1]
        B = lines[o2 + 1:c2]
        ii = ind(lines[h])
        new = [ii + f"if ({neg}) {{"] + B + [ii + "} else {"] + A + [ii + "}"]
        out.append(Mut("if_swap", f"L{h + 1}: if/else arms swapped, condition negated", [(h, c2 + 1, new)]))
    return out


# ---------------------------------------------------------------- per-WIP search

def find_tu(va):
    pat = re.compile(r"\bWIP_FUNC\(\s*0x0*%X\s*\)" % va, re.I)
    for cpp in M.all_marked():
        if pat.search(open(cpp, errors="replace").read()):
            return cpp
    return None


def listing_lines(asm, sym):
    on, line, out = False, 0, {}
    for l in open(asm, errors="replace"):
        if l.startswith(sym + "\tPROC") or l.startswith(sym + " PROC"):
            on = True
        elif on and " ENDP" in l:
            break
        elif on:
            m = re.match(r"; (\d+)\s+:", l)
            if m:
                line = int(m.group(1))
                continue
            m = re.match(r"\s+([0-9a-f]{5})\t", l)
            if m:
                out[int(m.group(1), 16)] = line
    return out


class Search:
    def __init__(self, va, cpp, args, catalog, log):
        self.va, self.cpp, self.args, self.catalog, self.log = va, cpp, args, catalog, log
        self.dir = os.path.join(OUT, "%06X" % va)
        shutil.rmtree(self.dir, ignore_errors=True)
        os.makedirs(self.dir)
        self.rel = os.path.dirname(os.path.relpath(cpp, ROOT))
        self.text = open(cpp, errors="replace").read()
        self.mstart, self.bstart, self.bend = P.find_function(self.text, va)
        self.head = self.text[:self.bstart]
        self.tail = self.text[self.bend:]
        self.body_line0 = self.text.count("\n", 0, self.bstart)    # 0-based file line of the body's `{`
        self.lines = self.text[self.bstart:self.bend].split("\n")
        self.n = 0
        self.compiles = 0
        self.timeouts = 0
        self.seen = {}
        self.ptargets, self.logkey, self.runs = [], None, {}

    def tu(self, lines):
        return self.head + "\n".join(lines) + self.tail

    def compile_many(self, bodies, listing=False):
        """bodies: list of line lists -> list of Fn (or None)."""
        files = []
        for b in bodies:
            f = os.path.join(self.dir, "v%05d.cpp" % self.n)
            self.n += 1
            open(f, "w").write(self.tu(b))
            files.append(f)
        for i in range(0, len(files), BATCH):
            chunk = files[i:i + BATCH]
            out = compile_batch(chunk, self.rel, listing=listing)
            if out == "timeout":
                self.timeouts += 1
                if len(chunk) > 1:               # find the hanging variant: one file per run
                    for f in chunk:
                        o1 = compile_batch([f], self.rel, listing=listing)
                        if o1 == "timeout":
                            self.timeouts += 1
                        elif PRIO_TREE:
                            split_log(o1, [f])
            elif PRIO_TREE:
                split_log(out, chunk)
            self.compiles += len(chunk)
        res = []
        for f in files:
            fn = Fn(os.path.splitext(f)[0] + ".obj", self.va, self.catalog)
            if fn.ok and PRIO_TREE:
                fn.prio = self.prio_of(os.path.splitext(f)[0] + ".log")
            res.append((fn if fn.ok else None, f))
        return res

    def prio_of(self, log):
        """{target spec: priority of its first row} from a candidate's colour log (--prio)."""
        out = {}
        if not os.path.exists(log) or not self.ptargets:
            return out
        import c2
        run, me, *files = [x for x in open(log).read().split("\n") if x]
        ok = [f for f in files if os.path.exists(os.path.splitext(f)[0] + ".obj")]   # a C1 error: no C2 pass
        if me not in ok:
            return out
        i, n = ok.index(me), len(ok)
        if run not in self.runs:
            allf = c2.ra_functions(run)
            groups, last = [], None      # the target's colour passes, one group per file (cl order)
            for j, f in enumerate(allf):
                if self.logkey in f["name"]:
                    if last is not None and last == j - 1:
                        groups[-1].append(f)
                    else:
                        groups.append([f])
                    last = j
            self.runs = {run: groups}    # one run at a time: keep only the latest
        groups = self.runs[run]
        if len(groups) != n:
            return out
        fs = groups[n - 1 - i]           # cl runs C2 on its files in reverse order (checked on 3 files)
        rows0 = fs[0]["rows"]
        for t in self.ptargets:
            rows = [r for r in rows0 if prio_match(r, t)]
            if rows:
                out[t["spec"]] = int(rows[0]["prio"])
                # the colour-order key (prio, tie) of the target and of its competitors (see order_progress)
                out["~" + t["spec"]] = (int(rows[0]["prio"]), int(rows[0]["tie"]))
                if "comp" not in t:                  # the base compile: find the rows the forced value crosses
                    t["comp"] = competitors(rows0, rows[0], t["needed"])
                for k, c in enumerate(t["comp"]):
                    r = find_comp(rows0, c)
                    if r is not None:
                        out[f"~{t['spec']}~{k}"] = (int(r["prio"]), int(r["tie"]))
        return out

    def probe_types(self, lines, probes):
        """{expression: VC6 type text} from one compile with `{ GsProbe_ q = (E); }` before each line."""
        if not probes:
            return {}
        ins = {}
        for k, e in probes:
            pk = prev_code(lines, k)
            if pk is not None and not re.search(r"[;{}:]$", code(lines[pk])):
                continue                        # braceless if/else/for header above: no room
            if k < len(lines) and re.match(r"^(\}|else|case\b|default\b)", code(lines[k])):
                continue
            ins.setdefault(k, []).append(e)
        new, where = [], {}
        for k, l in enumerate(lines):
            for e in ins.get(k, []):
                where[len(new)] = e
                new.append(f"{{ GsProbe_ gsq = ({e}); }}")
            new.append(l)
        head = self.head
        marker_line = head.rfind("\n", 0, self.mstart - 1) + 1
        text = head[:marker_line] + "struct GsProbe_ {};\n" + head[marker_line:] + "\n".join(new) + self.tail
        f = os.path.join(self.dir, "probe.cpp")
        open(f, "w").write(text)
        out = compile_batch([f], self.rel)
        self.compiles += 1
        base_line = text.count("\n", 0, len(head) + len("struct GsProbe_ {};\n"))  # 0-based line of body[0]
        types = {}
        for m in re.finditer(r"\((\d+)\) : error C2440: 'initializing' : cannot convert from '([^']+)' to '(?:struct )?GsProbe_'", out):
            ln = int(m.group(1)) - 1 - base_line
            if ln in where:
                types[where[ln]] = re.sub(r"\b(class|struct|union|enum) ", "", m.group(2)).replace(" *", "*").strip()
        return {e: t for e, t in types.items() if t.endswith("*") and "(" not in t or True}

    def window(self, fn, listing, sym, nlines):
        """Body-line centres of the first --windows distinct difference sites (original's order)."""
        if not fn.bk or not fn.bk.get("sites"):
            return []
        lines = listing_lines(listing, sym)
        offs = sorted(lines)
        out = []
        import bisect
        for _, ob in fn.bk["sites"]:
            i = bisect.bisect_right(offs, ob) - 1
            if i < 0:
                continue
            bl = lines[offs[i]] - 1 - self.body_line0
            if not 0 <= bl < nlines:
                continue
            if all(abs(bl - c) > 2 * self.args.window for c in out):
                out.append(bl)
            if len(out) >= self.args.windows:
                break
        return out

    def prio_centres(self, lines):
        """--prio: body lines that touch a target range (a named variable's uses; a temp's defining line)."""
        out = []
        for t in self.ptargets:
            if t["spec"].startswith("_"):
                nm = t["name"]
                ks = [k for k, l in enumerate(lines) if re.search(r"(?<![.>\w])%s\b" % re.escape(nm), code(l))]
            else:
                k = (t.get("line") or 0) - 1 - self.body_line0
                ks = [k] if 0 <= k < len(lines) else []
            if len(ks) > self.args.prio_sites:          # spread: first, last and evenly between
                step = (len(ks) - 1) / (self.args.prio_sites - 1)
                ks = sorted({ks[round(i * step)] for i in range(self.args.prio_sites)})
            out += ks
            # the competitors' sites too: an edit next to the competitor's uses flips the order as well
            # (0x52E380: naming a call argument in a block of `this` raised this over the loop pointer)
            for c in t.get("comp", []):
                nm = re.sub(r"^_|\$\d*$", "", c["name"])
                if c["name"] == "?" or nm == "this":
                    ks = [k for k in (getattr(self, "prio_base", 0) + r - 1 - self.body_line0 for r in c["lines"])
                          if 0 <= k < len(lines)] if c["name"] == "?" else \
                         [k for k, l in enumerate(lines) if re.search(r"\bthis\b|\w+_[0-9a-fA-F]{2,4}\b", code(l))]
                else:
                    ks = [k for k, l in enumerate(lines) if re.search(r"(?<![.>\w])%s\b" % re.escape(nm), code(l))]
                if len(ks) > self.args.prio_sites:
                    step = (len(ks) - 1) / (self.args.prio_sites - 1)
                    ks = sorted({ks[round(i * step)] for i in range(self.args.prio_sites)})
                out += ks
        res = []
        for k in sorted(set(out)):
            if all(abs(k - c) > self.args.window for c in res):
                res.append(k)
        return res

    def gen(self, lines, centres):
        stm = [k for k, l in enumerate(lines) if code(l) and code(l) not in ("{", "}")]
        if not centres or not stm:
            return []
        W = self.args.window
        wins = []
        for center in centres:
            pos = min(range(len(stm)), key=lambda i: abs(stm[i] - center))
            wins.append((stm[max(0, pos - W)], stm[min(len(stm) - 1, pos + W)]))
        probes = [p for win in wins for p in ptr_probes(lines, win) + temp_probes(lines, win)
                  + arg_probes(lines, win)]
        types = self.probe_types(lines, sorted(set(probes)))
        ptypes = {e: t for e, t in types.items() if t.endswith("*")}
        muts = []
        for win in wins:
            muts += self.gen_win(lines, win, types, ptypes)
        for m in muts:                           # body line numbers -> file line numbers
            m.desc = re.sub(r"\bL(\d+)", lambda x: "L%d" % (int(x.group(1)) + self.body_line0), m.desc)
        # dedupe by resulting text
        seen, uniq = set(), []
        for m in muts:
            r = apply(lines, [m])
            if r is None:
                continue
            key = hashlib.sha1("\n".join(r).encode()).hexdigest()
            if key in seen or r == lines or breaks_braceless(lines, r):
                continue
            seen.add(key)
            uniq.append(m)
        return uniq, wins

    def gen_win(self, lines, win, types, ptypes):
        muts = []
        for f in (m_goto_join, m_ret_goto, m_copy_add, m_tern_split, m_tern_join, m_full_arms,
                  m_narrow, m_assign_cond, m_swap, m_comm, m_cmp, m_split_decl, m_inline_local, m_if_swap,
                  m_switch_ret, m_select_arms, m_both_arms) + ((m_inline_one,) if self.args.prio else ()):
            try:
                muts += f(lines, win)
            except Exception:                    # noqa: BLE001 - a broken generator must not stop the run
                self.log(f"0x{self.va:X}: generator {f.__name__} failed:\n{traceback.format_exc()}")
        muts += m_ptr_local(lines, win, ptypes)
        muts += m_drop_temp(lines, win, types)
        # name_arg in the default mode only on statements with exactly two calls (the outer one and the named
        # argument), so hoisting the argument can't reorder it against another call
        muts += [m for m in m_name_arg(lines, win, types)
                 if self.args.prio or len(CALLARG.findall(P.code_part(lines[int(m.desc[1:].split(":")[0]) - 1]))) == 2]
        # low-yield kinds (results.json over 324 WIPs: comm 1253 generated / 1 hit, split_decl 1070 / 0,
        # cmp 500 / 3) are capped per window so the compiles go to the tail-shape kinds
        caps, n = {"comm": 4, "split_decl": 3, "cmp": 8}, collections.Counter()
        out = []
        for m in muts:
            n[m.kind] += 1
            if n[m.kind] <= caps.get(m.kind, 10 ** 9):
                out.append(m)
        return out

    def run(self):
        t0 = time.time()
        res = dict(addr=f"0x{self.va:X}", file=os.path.relpath(self.cpp, ROOT))
        (base, bf), = self.compile_many([self.lines], listing=True)
        if base is None:
            res.update(status="fail", why="base compile")
            return res
        res.update(base_blk=base.blk, base_diff=base.diff)
        if base.same:
            res.update(status="matched", best_blk=0, best_diff=0, muts=[])
            return res
        sym = M.find_symbol(M.read_coff(os.path.splitext(bf)[0] + ".obj"), self.va)
        listing = os.path.splitext(bf)[0] + ".cod"
        if self.args.prio:
            import c2
            self.logkey = c2.logkey(sym)
            self.prio_base = c2.first_line(listing, sym, bf)
            self.ptargets = prio_targets(self.va, self.prio_base)
            if not self.ptargets:
                res.update(status="fail", why="no prio_scan match/closer entry")
                return res
            base.prio = self.prio_of(os.path.splitext(bf)[0] + ".log")
            res["prio_targets"] = [dict(t, base=base.prio.get(t["spec"])) for t in self.ptargets]
        if self.args.dry:
            centres = self.window(base, listing, sym, len(self.lines))
            g = self.gen(self.lines, centres)
            print(f"0x{self.va:X}: centres {['L%d' % (c + self.body_line0 + 1) for c in centres]}, "
                  f"{len(g[0]) if g else 0} mutations")
            for m in (g[0] if g else []):
                b = apply(self.lines, [m])
                print(f"--- {m.kind}: {m.desc}")
                for l in list(difflib.unified_diff(self.lines, b, lineterm="", n=1))[2:]:
                    print("   ", l)
            res.update(status="dry")
            return res
        cur_lines, cur, applied = self.lines, base, []
        tried = singles_n = pairs_n = rejected = 0
        kinds = collections.Counter()
        hits = collections.Counter()
        rounds = []
        effects = []

        def progress(fn):
            """--prio: the colour order of each target against its competitors (order_progress), then how far
            fn moved the targets' priorities toward the forced values (from the base) as the tiebreak."""
            if any(t.get("comp") for t in self.ptargets):
                return order_progress(fn.prio, self.ptargets) * 1000 + progress_abs(fn)
            return progress_abs(fn)

        def progress_abs(fn):
            p = 0
            for t in self.ptargets:
                a, b0 = fn.prio.get(t["spec"]), base.prio.get(t["spec"])
                if a is None or b0 is None:
                    continue
                d = t["needed"] - t["before"]
                p += (a - b0) * (1 if d > 0 else -1) if d else 0
            return p

        def flips(fn):
            """--prio: how many target/competitor pairs have the forced colour order (order_progress // 1000)."""
            return order_progress(fn.prio, self.ptargets) // 1000 if fn.prio else 0

        def key(x):
            # --prio: a candidate that flips more target/competitor orders wins even at a worse distance (the
            # flip is the diagnosis; later rounds clean up the code), then the distance, then the progress
            return (-flips(x[2]), x[0], -progress(x[2])) if self.args.prio else x[0]
        for rnd in range(self.args.rounds):
            centres = (self.prio_centres(cur_lines) if self.args.prio
                       else self.window(cur, listing, sym, len(cur_lines)))
            g = self.gen(cur_lines, centres)
            if not g:
                break
            muts, wins = g
            kinds.update(m.kind for m in muts)
            bodies = [apply(cur_lines, [m]) for m in muts]
            scored = []
            for m, (fn, f), b in zip(muts, self.compile_many(bodies), bodies):
                tried += 1
                singles_n += 1
                if fn is None:
                    continue
                why = fn.guard(base)
                if why:
                    rejected += 1
                    continue
                if self.args.prio and rnd == 0:          # effects on the unedited body only
                    for t in self.ptargets:
                        a, b0 = fn.prio.get(t["spec"]), cur.prio.get(t["spec"])
                        if a is not None and b0 is not None:
                            effects.append([m.kind, t["name"], a - b0, fn.blk - cur.blk, m.desc[:80]])
                scored.append((fn.score, [m], fn, b, f))
            scored.sort(key=key)
            # pairs of the best singles (no worse than the current base)
            top = [s for s in scored if s[0] <= cur.score or self.args.prio and flips(s[2]) > flips(cur)][:self.args.pairs]
            pair_b, pair_m = [], []
            for i in range(len(top)):
                for j in range(i + 1, len(top)):
                    b = apply(cur_lines, top[i][1] + top[j][1])
                    if b is not None:
                        pair_b.append(b)
                        pair_m.append(top[i][1] + top[j][1])
            for ms, (fn, f), b in zip(pair_m, self.compile_many(pair_b), pair_b):
                tried += 1
                pairs_n += 1
                if fn is None:
                    continue
                if fn.guard(base):
                    rejected += 1
                    continue
                scored.append((fn.score, ms, fn, b, f))
            scored.sort(key=lambda x: (key(x), len(x[1])))
            rounds.append(dict(windows=[[a + self.body_line0 + 1, b + self.body_line0 + 1] for a, b in wins],
                               muts=len(muts), best=list(scored[0][0]) if scored else None))
            if not scored:
                break
            if self.args.prio:
                if key(scored[0]) >= key((cur.score, None, cur)):
                    break
            elif scored[0][0] >= cur.score:
                break
            sc, ms, fn, b, f = scored[0]
            for m in ms:
                hits[m.kind] += 1
            applied += [m.desc for m in ms]
            applied_kinds = [m.kind for m in ms]
            cur_lines, cur = b, fn
            # listing for the new base, to re-centre
            (fn2, f2), = self.compile_many([cur_lines], listing=True)
            if fn2 is None:
                break
            listing = os.path.splitext(f2)[0] + ".cod"
            if cur.same:
                break
        diff = "".join(difflib.unified_diff([l + "\n" for l in self.lines], [l + "\n" for l in cur_lines],
                                            "current", "best", n=2,))
        if self.args.prio:
            res["prio_effects"] = effects
            res["prio_best"] = cur.prio
        res.update(status="match" if cur.same else "closer" if cur.score < base.score else "no",
                   best_blk=cur.blk, best_diff=cur.diff, muts=applied, hit_kinds=dict(hits),
                   generated=dict(kinds), compiled=tried, singles=singles_n, pairs=pairs_n, rejected=rejected,
                   rounds=rounds, edit=diff, timeouts=self.timeouts, secs=round(time.time() - t0, 1),
                   # for Scripts/apply_hits.py: the searched body (by hash) and the best body, verbatim
                   base_body=hashlib.sha1("\n".join(self.lines).encode()).hexdigest(),
                   best_body="\n".join(cur_lines) if cur.score < base.score else None)
        return res


PRIOSCAN = os.path.join(ROOT, "build", "study", "prioscan", "results.json")


def prio_targets(va, base_line):
    """--prio: the ranges docs/prio_scan.md names for va (a match's specs; for a closer the best single and
    the best pair's specs): [{spec, name, k, line, rel, before, needed}]."""
    try:
        r = json.load(open(PRIOSCAN)).get("0x%06X" % va)
    except (OSError, ValueError):
        return []
    if not r or r.get("verdict") not in ("match", "closer"):
        return []
    if r["verdict"] == "match":
        specs = r["hit"]["specs"]
    else:
        specs = [f"{r['singles'][0]['spec']}={r['singles'][0]['value']}"]
        bp = r.get("best_pair")
        if bp and bp["score"] < r["singles"][0]["score"]:
            specs = bp["specs"]
    out = []
    for sp in specs:
        name, v = sp.rsplit("=", 1)
        t = next((x for x in r["targets"] if x["spec"] == name), None)
        if not t:
            continue
        kind = {"temp": 3, "local": 4, "param": 5, "global": 7, "const": 0xD}.get(t["kind"], 0)
        out.append(dict(spec=name, name=t["name"], k=kind, line=t.get("line"),
                        rel=(t["line"] - base_line) if t.get("line") else None,
                        before=t["prio"], needed=int(v)))
    return out


def tu_hash(cpp):
    return hashlib.sha1(open(cpp, "rb").read()).hexdigest()[:12]


def load_cache():
    return json.load(open(CACHE)) if os.path.exists(CACHE) else {}


def save_cache(c):
    os.makedirs(OUT, exist_ok=True)
    tmp = CACHE + ".tmp"
    json.dump(c, open(tmp, "w"), indent=1, sort_keys=True)
    os.replace(tmp, CACHE)


def one(va, cpp, args, catalog):
    logs = []
    s = Search(va, cpp, args, catalog, logs.append)
    try:
        r = s.run()
    except Exception:                            # noqa: BLE001
        r = dict(addr=f"0x{va:X}", file=os.path.relpath(cpp, ROOT), status="fail", why=traceback.format_exc()[-800:])
    r["log"] = logs[-3:]
    if not args.keep:
        shutil.rmtree(s.dir, ignore_errors=True)
    return r


def write_md(cache):
    rows = sorted(cache.values(), key=lambda r: (
        {"match": 0, "closer": 1, "no": 2, "matched": 3, "fail": 4}.get(r.get("status"), 5),
        -((r.get("base_blk") or 0) - (r.get("best_blk") or 0))))
    st = collections.Counter(r.get("status") for r in rows)
    hits = collections.Counter()
    gen = collections.Counter()
    for r in rows:
        hits.update(r.get("hit_kinds", {}))
        gen.update(r.get("generated", {}))
    secs = sum(r.get("secs", 0) for r in rows)
    L = ["# Guided search over the WIPs", "",
         f"Generated by `Scripts/guided_search.py` ({datetime.datetime.now():%Y-%m-%d %H:%M}) from "
         "build/study/gsearch/results.json; regenerate with `--md`. Method: the script's docstring and "
         "docs/matching.md \"Guided search\". Distances are match.py's `blk` (flat count in parentheses) "
         "for the TU as it was when searched.", "",
         f"**{len(rows)} WIPs searched:** " + ", ".join(f"{k} {v}" for k, v in sorted(st.items())) +
         f"; {sum(r.get('compiled', 0) for r in rows)} candidates compiled, "
         f"{sum(r.get('rejected', 0) for r in rows)} rejected by the logic guard; {secs / 3600:.1f} h of worker time.", "",
         "## Mutations", "", "| kind | generated | in a best edit |", "|---|---:|---:|"]
    for k in sorted(gen, key=lambda k: -hits[k]):
        L.append(f"| {k} | {gen[k]} | {hits[k]} |")
    L += ["", "## Per WIP", "",
          "| WIP | TU | status | blk before -> best (flat) | mutations of the best edit |", "|---|---|---|---|---|"]
    for r in rows:
        ms = "; ".join(r.get("muts", [])) or ("-" if r.get("status") != "fail" else (r.get("why", "")[-80:].replace("\n", " ").replace("|", "/")))
        ms = ms.replace("|", "/")
        L.append(f"| {r['addr']} | {r.get('file', '').replace('Source/', '')} | {r.get('status')} | "
                 f"{r.get('base_blk', '?')} -> {r.get('best_blk', '?')} ({r.get('base_diff', '?')} -> {r.get('best_diff', '?')}) | {ms} |")
    open(DOC, "w").write("\n".join(L) + "\n")
    print(f"-> {os.path.relpath(DOC, ROOT)}", file=sys.stderr)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("addrs", nargs="*")
    ap.add_argument("--all", action="store_true", help="every WIP_FUNC in Source/")
    ap.add_argument("--exclude", action="append", default=[], metavar="0xADDR")
    ap.add_argument("--exclude-file", action="append", default=[], metavar="Source/x.cpp")
    ap.add_argument("-j", type=int, default=6, help="WIPs searched in parallel (one cl.exe each)")
    ap.add_argument("--window", type=int, default=5, help="statements each side of the divergence")
    ap.add_argument("--windows", type=int, default=3, help="distinct difference sites to search round")
    ap.add_argument("--pairs", type=int, default=6, help="best singles combined pairwise")
    ap.add_argument("--rounds", type=int, default=2, help="greedy rounds (re-centre on the new first divergence)")
    ap.add_argument("--timeout", type=int, default=120, help="seconds per compiled file before the wine tree is killed")
    ap.add_argument("--prio", action="store_true",
                    help="directed by docs/prio_scan (build/study/prioscan/results.json): mutate the statements that "
                         "touch the named live ranges, compile with the logging C2, prefer moves toward the forced "
                         "priority; only WIPs with a match/closer verdict; own cache and doc")
    ap.add_argument("--prio-sites", type=int, default=6, help="--prio: uses of a target range used as centres")
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--keep", action="store_true", help="keep build/study/gsearch/<ADDR>/")
    ap.add_argument("--md", action="store_true")
    ap.add_argument("--dry", action="store_true", help="print the mutations of the first window, compile nothing more")
    ap.add_argument("--show", action="store_true", help="print the cached best edits")
    args = ap.parse_args()
    global COMPILE_TIMEOUT
    COMPILE_TIMEOUT = args.timeout
    global CACHE, PRIO_TREE
    if args.prio:
        CACHE = os.path.join(OUT, "results_prio.json")
        PRIO_TREE = prio_tree()
    cache = load_cache()
    if args.md:
        return write_prio_md(cache) if args.prio else write_md(cache)
    if args.show:
        for a in args.addrs:
            r = cache.get("0x%X" % int(a, 16))
            print(json.dumps({k: v for k, v in (r or {}).items() if k != "edit"}, indent=1))
            print((r or {}).get("edit", ""))
        return
    catalog = M.load_catalog()
    todo = []
    excl = {int(a, 16) for a in args.exclude}
    exf = {os.path.abspath(f) for f in args.exclude_file}
    if args.all and args.prio:
        try:
            ps = json.load(open(PRIOSCAN))
        except (OSError, ValueError):
            ps = {}
        for k, r in sorted(ps.items()):
            va = int(k, 16)
            if r.get("verdict") in ("match", "closer") and va not in excl:
                cpp = find_tu(va)
                if cpp and os.path.abspath(cpp) not in exf:
                    todo.append((va, cpp))
    elif args.all:
        for cpp in M.all_marked():
            if os.path.abspath(cpp) in exf:
                continue
            for kind, va in M.markers(cpp):
                if kind == "WIP" and va not in excl:
                    todo.append((va, cpp))
    for a in args.addrs:
        va = int(a, 16)
        cpp = find_tu(va)
        if cpp:
            todo.append((va, cpp))
        else:
            print(f"0x{va:X}: no WIP_FUNC marker")
    jobs = []
    for va, cpp in todo:
        key = f"0x{va:X}"
        h = f"{tu_hash(cpp)}-v{VERSION}" + ("-o3" if args.prio else "")   # -o1: --prio order scoring
        if not args.force and not args.dry and cache.get(key, {}).get("hash") == h and cache[key].get("status") != "fail":
            continue
        jobs.append((va, cpp, h))
    print(f"{len(todo)} WIPs, {len(jobs)} to search (-j {args.j})", flush=True)
    done = 0
    t0 = time.time()
    with cf.ThreadPoolExecutor(args.j) as ex:
        futs = {ex.submit(one, va, cpp, args, catalog): (va, cpp, h) for va, cpp, h in jobs}
        for fu in cf.as_completed(futs):
            va, cpp, h = futs[fu]
            r = fu.result()
            r["hash"] = h if tu_hash(cpp) == h.split("-")[0] else "stale"
            done += 1
            if args.dry:
                continue
            with LOCK:
                cache = load_cache()
                cache[r["addr"]] = r
                save_cache(cache)
            print(f"[{done}/{len(jobs)} {time.time() - t0:.0f}s] {r['addr']} {r.get('status')}: "
                  + (f"prio {r.get('prio_targets')} -> {r.get('prio_best')} " if args.prio else "") +
                  f"{r.get('base_blk')} -> {r.get('best_blk')} ({r.get('base_diff')} -> {r.get('best_diff')}) "
                  f"{'; '.join(r.get('muts', []))[:160]}", flush=True)
    write_prio_md(load_cache()) if args.prio else write_md(load_cache())


def write_prio_md(cache):
    """--prio: the results as the "## Applied" section of docs/prio_scan.md (prioscan.py keeps it)."""
    doc = os.path.join(ROOT, "docs", "prio_scan.md")
    rows = sorted(cache.values(), key=lambda r: (
        {"match": 0, "closer": 1, "no": 2, "matched": 3, "fail": 4}.get(r.get("status"), 5),
        -((r.get("base_blk") or 0) - (r.get("best_blk") or 0))))
    st = collections.Counter(r.get("status") for r in rows)
    eff = collections.defaultdict(list)
    for r in rows:
        for kind, name, d, db, _ in r.get("prio_effects", []):
            eff[kind].append(d)
    L = ["## Applied: directed search (`guided_search.py --prio`)", "",
         f"Generated {datetime.datetime.now():%Y-%m-%d %H:%M} from build/study/gsearch/results_prio.json "
         "(`./venv/bin/python Scripts/guided_search.py --prio --md`). The mutations of the guided search, applied only "
         "to the statements that touch the ranges named above (a match's ranges; a closer's best single or pair), "
         "compiled with the logging C2; among equal distances the candidate that moves the priorities toward the "
         "forced values wins.", "",
         f"**{len(rows)} WIPs:** " + ", ".join(f"{k} {v}" for k, v in sorted(st.items())) + ".", "",
         "Priority effect of each mutation kind on the target ranges (singles, all WIPs: number of candidates, "
         "how many moved the priority, mean |change| of those):", "",
         "| kind | candidates | moved | mean abs change |", "|---|---:|---:|---:|"]
    for k, ds in sorted(eff.items(), key=lambda x: -len([d for d in x[1] if d])):
        mv = [d for d in ds if d]
        L.append(f"| {k} | {len(ds)} | {len(mv)} | {sum(abs(d) for d in mv) / len(mv) if mv else 0:.1f} |")
    L += ["", "| WIP | TU | status | blk before -> best (flat) | ranges: prio before -> after (needed) | mutations |",
          "|---|---|---|---|---|---|"]
    for r in rows:
        pt = "; ".join(f"{t['name']} {t.get('base')} -> {(r.get('prio_best') or {}).get(t['spec'])} ({t['needed']})"
                       for t in r.get("prio_targets", []))
        ms = "; ".join(r.get("muts", [])).replace("|", "/") or (r.get("why", "")[-60:].replace("\n", " ").replace("|", "/"))
        L.append(f"| {r['addr']} | {r.get('file', '').replace('Source/', '')} | {r.get('status')} | "
                 f"{r.get('base_blk', '?')} -> {r.get('best_blk', '?')} ({r.get('base_diff', '?')} -> {r.get('best_diff', '?')}) | "
                 f"{pt} | {ms} |")
    old = open(doc).read() if os.path.exists(doc) else ""
    i = old.find("\n## Applied")
    keep = old[:i] if i >= 0 else old
    j = old.find("\n## Applied by hand")
    tail = old[j:] if j >= 0 else ""
    open(doc, "w").write(keep.rstrip("\n") + "\n\n" + "\n".join(L) + "\n" + tail)
    print(f"-> {os.path.relpath(doc, ROOT)}", file=sys.stderr)


if __name__ == "__main__":
    main()
