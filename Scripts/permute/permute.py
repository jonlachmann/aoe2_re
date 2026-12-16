#!/usr/bin/env python3
"""VC6 source permuter for near-miss WIP_FUNCs (decomp-permuter style).

Mutates only the target function body with tree-sitter-cpp, compiles many
candidate TU copies per cl.exe run under wine, scores with match.py's COFF /
diff helpers, and keeps the best variant.  All scratch files live in
build/permute/<ADDR>/ (git-ignored); Source/ and build/vc6/ are never written
while searching.

CLI:
  permute.py 0xADDR [--time 2h] [--jobs N] [--seed S] [--pop K]
  permute.py --parked --max-diff 20 --time-each 30m [--jobs N] [--addr-jobs N] [--seed S]
  permute.py --all --min-diff A --max-diff B --time-each 3m --addr-jobs 2 --jobs 2
  permute.py --report
  permute.py 0xADDR --git-rev <rev>   (rediscovery test against an old source)

Mutations (weighted table below): swap independent statements, reorder
declarations, add/inline a temporary, swap commutative operands, add/remove
parentheses, negate an if and swap arms, ternary <-> if, for(;;)/while(1)/
do-while flag loops, break <-> return (switch/loop tails), split a hot
reassigned variable (Rule 2), duplicate merged case bodies (Rule 1), dead pad
locals, name a field pointer as a local, pre/post ++, x op= y <-> x = x op y.
"""
import argparse
import concurrent.futures
import contextlib
import hashlib
import json
import math
import os
import random
import re
import shutil
import subprocess
import sys
import threading
import time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import match as M  # noqa: E402
import tree_sitter_cpp  # noqa: E402
from tree_sitter import Language, Parser  # noqa: E402

PARSER = Parser(Language(tree_sitter_cpp.language()))
_TL = threading.local()
PREFIX = b"void __permute_target__() "
OUT_ROOT = os.path.join(ROOT, "build", "permute")
PARKED = os.path.join(ROOT, "data", "parked.json")
WIP_STATUS = os.path.join(M.OUT, "wip_status.json")
MAX_BATCH = 40
STMT_TYPES = {"expression_statement", "declaration", "return_statement", "if_statement",
              "for_statement", "while_statement", "do_statement", "switch_statement",
              "compound_statement", "break_statement", "continue_statement",
              "goto_statement", "labeled_statement", "case_statement", "empty_statement"}
TYPE_KW = {"const", "unsigned", "signed", "int", "short", "char", "long", "float",
           "double", "bool", "void", "static", "extern", "register", "volatile"}


def parse_duration(s):
    m = re.fullmatch(r"(\d+(?:\.\d+)?)([smh]?)", s.strip().lower())
    if not m:
        raise argparse.ArgumentTypeError("duration must look like 30m, 2h, 10s")
    n, u = float(m.group(1)), m.group(2)
    return n * {"": 1, "s": 1, "m": 60, "h": 3600}[u]


BARE_MACRO_RE = re.compile(rb'(?<![A-Za-z0-9_])([A-Z][A-Z0-9_]{1,})\(([^()\n]*)\)(?![ \t]*;)')


def mask_bare_macro_calls(data):
    """Mask all-caps macro declaration lists not ending in ';' with spaces.

    Macro-expanded member declarations like V8(a, 0) V8(a, 1) are valid C++
    after preprocessing but tree-sitter cannot expand them and poisons the
    parse for later function definitions. Masking preserves byte offsets.
    """
    out = []
    for line in data.splitlines(keepends=True):
        stripped = line.lstrip()
        if stripped.startswith(b'#'):
            out.append(line)
            continue
        out.append(BARE_MACRO_RE.sub(lambda m: b' ' * len(m.group(0)), line))
    return b''.join(out)


def parse_text(text):
    """Parse bytes/str into a tree-sitter tree (one parser per thread)."""
    if isinstance(text, str):
        text = text.encode("utf-8")
    text = mask_bare_macro_calls(text)
    parser = getattr(_TL, "parser", None)
    if parser is None:
        parser = Parser(Language(tree_sitter_cpp.language()))
        _TL.parser = parser
    return parser.parse(text)


def walk(node):
    yield node
    for c in node.children:
        yield from walk(c)


def node_bytes(src, node):
    return src[node.start_byte:node.end_byte]


def node_text(src, node):
    return node_bytes(src, node).decode("utf-8", "replace")


def apply_edits(src_bytes, edits):
    """edits: list of (start, end, replacement_bytes), non-overlapping."""
    edits = sorted(edits, key=lambda e: (e[0], e[1]))
    out, pos = bytearray(), 0
    for s, e, rep in edits:
        if s < pos or s > len(src_bytes) or e < s:
            return None
        out += src_bytes[pos:s]
        out += rep
        pos = e
    out += src_bytes[pos:]
    return bytes(out)


def find_marker(src_bytes, addr):
    pat = rb"\b(?:WIP|MATCH)_FUNC\(\s*0x0*%X\s*\)" % addr
    m = re.search(pat, src_bytes, re.I)
    return m


def find_target_node(tree, src_bytes, addr):
    m = find_marker(src_bytes, addr)
    if not m:
        return None
    marker_end = src_bytes.find(b"\n", m.end())
    if marker_end < 0:
        marker_end = len(src_bytes)
    best = None
    for node in walk(tree.root_node):
        if node.type == "function_definition" and node.start_byte >= marker_end:
            if best is None or node.start_byte < best.start_byte:
                best = node
    return best


def function_body_node(fn_node):
    body = fn_node.child_by_field_name("body")
    if body is None:
        for c in fn_node.children:
            if c.type == "compound_statement":
                return c
    return body


def strip_other_bodies(src_bytes, addr):
    tree = parse_text(src_bytes)
    target = find_target_node(tree, src_bytes, addr)
    if target is None:
        return None
    edits = []
    for node in walk(tree.root_node):
        if node.type == "function_definition" and node.start_byte != target.start_byte:
            body = function_body_node(node)
            if body is not None and body.type == "compound_statement":
                edits.append((body.start_byte, body.end_byte, b"{}"))
    return apply_edits(src_bytes, edits)


def rewrite_includes(text, mod):
    def fix(m):
        inc = m.group(1)
        if os.path.exists(os.path.join(ROOT, "Source", mod, inc)):
            return '#include "%s/%s"' % (mod, inc)
        return m.group(0)
    return re.sub(r'#include "([^"]+)"', fix, text)


def find_tu_path(addr):
    for c in sorted(M.all_marked()):
        if any(va == addr for _, va in M.markers(c)):
            return c
    return None


def load_tu_text(path, git_rev=None):
    rel = os.path.relpath(path, ROOT)
    if git_rev:
        r = subprocess.run(["git", "-C", ROOT, "show", f"{git_rev}:{rel}"],
                           capture_output=True)
        if r.returncode != 0:
            sys.exit(f"git show {git_rev}:{rel} failed: {r.stderr.decode(errors='replace')}")
        return r.stdout.decode("utf-8", "replace")
    return open(path, encoding="utf-8", errors="replace").read()


def collect_field_types(src_bytes):
    """{field_name: C++ type text} from struct/class field declarations in the TU."""
    tree = parse_text(src_bytes)
    types = {}
    for node in walk(tree.root_node):
        if node.type != "field_declaration":
            continue
        type_node = node.child_by_field_name("type")
        if type_node is None:
            for c in node.children:
                if c.type in ("primitive_type", "type_identifier", "sized_type_specifier",
                              "qualified_identifier", "template_type"):
                    type_node = c
                    break
        if type_node is None:
            continue
        base = node_text(src_bytes, type_node).strip()
        for child in node.children:
            decl = child
            if child.type == "init_declarator":
                decl = child.child_by_field_name("declarator") or child.children[0]
            elif child.type in ("field_identifier", "pointer_declarator", "array_declarator",
                                "reference_declarator"):
                decl = child
            else:
                continue
            if decl.type == "array_declarator":
                continue
            stars = sum(1 for n in walk(decl) if n.type == "*")
            for n in walk(decl):
                if n.type == "field_identifier":
                    types[node_text(src_bytes, n)] = base + "*" * stars
    return types


class BodyAST:
    def __init__(self, body):
        self.body = body
        src = PREFIX + body
        self.src = src
        self.off = len(PREFIX)
        tree = parse_text(src)
        fn = None
        for c in tree.root_node.children:
            if c.type == "function_definition":
                fn = c
                break
        self.fn = fn
        self.root = tree.root_node
        self.body_node = function_body_node(fn) if fn else None

    def rel(self, node):
        return node.start_byte - self.off, node.end_byte - self.off

    def text(self, node):
        return node_text(self.src, node)

    def ids(self):
        return {self.text(n) for n in walk(self.body_node) if n.type == "identifier"}

    def decls(self):
        out = []
        for n in walk(self.body_node):
            if n.type == "declaration":
                out.append(n)
        return out


def decl_type_for_name(b, decl_node, name):
    """Type text of variable `name` in a declaration node, e.g. 'int', 'U*'."""
    type_node = decl_node.child_by_field_name("type")
    if type_node is None:
        for c in decl_node.children:
            if c.type in ("primitive_type", "type_identifier", "sized_type_specifier",
                          "qualified_identifier", "template_type"):
                type_node = c
                break
    base = b.text(type_node).strip() if type_node else None
    for child in decl_node.children:
        decl = child
        if child.type == "init_declarator":
            decl = child.child_by_field_name("declarator") or child.children[0]
        elif child.type in ("identifier", "pointer_declarator", "array_declarator",
                            "reference_declarator"):
            decl = child
        else:
            continue
        if decl.type == "array_declarator":
            continue
        stars = sum(1 for n in walk(decl) if n.type == "*")
        for n in walk(decl):
            if n.type == "identifier" and b.text(n) == name:
                return (base + "*" * stars) if base else None
    return None


def declared_vars(b):
    """[(name, type_text, decl_node)] for declarations in the target body."""
    out = []
    for decl in b.decls():
        for child in decl.children:
            d = child
            if child.type == "init_declarator":
                d = child.child_by_field_name("declarator") or child.children[0]
            elif child.type in ("identifier", "pointer_declarator", "array_declarator",
                                "reference_declarator"):
                d = child
            else:
                continue
            if d.type == "array_declarator":
                continue
            for n in walk(d):
                if n.type == "identifier":
                    nm = b.text(n)
                    ty = decl_type_for_name(b, decl, nm)
                    if ty:
                        out.append((nm, ty, decl))
    return out


def find_decl_of(b, name, before_pos=None):
    for decl in b.decls():
        if before_pos is not None and decl.start_byte - b.off > before_pos:
            continue
        ty = decl_type_for_name(b, decl, name)
        if ty:
            return decl, ty
    return None, None


def line_indent(body, pos):
    ls = body.rfind(b"\n", 0, pos) + 1
    seg = body[ls:pos]
    if seg and all(x in (32, 9) for x in seg):
        return seg.decode()
    return ""


def statement_children(node):
    return [c for c in node.children if c.type in STMT_TYPES]


def invert_condition(text):
    t = text.strip()
    if t.startswith("!") and not t.startswith("!="):
        inner = t[1:].strip()
        if inner.startswith("(") and inner.endswith(")"):
            return inner[1:-1].strip()
        return inner
    return "!(" + t + ")"


def code_part(line):
    return line.split("//", 1)[0].rstrip()


def simple_stmt_line(line):
    c = code_part(line)
    return bool(c.strip()) and c.endswith(";") and not re.match(
        r"^\s*(return|break|continue|goto|case|default|if|else|for|while|do|switch|#|[{}])", c)


def lhs_of(line):
    m = re.match(r"^\s*(?:(?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:\s*\*+)?\s+)?([\w.\->\[\]*]+?)\s*([-+*/|&^]?=)(?!=)", code_part(line))
    if m:
        return m.group(1)
    m = re.match(r"^\s*(?:\+\+|--)?\s*([\w.\->\[\]]+)\s*(?:\+\+|--)?\s*;", code_part(line))
    return m.group(1) if m else None


def independent_lines(a, b, all_lines):
    """Conservative independence test (no shared writes/reads, calls only pass
    stores to declared locals)."""
    ta, tb = set(re.findall(r"\w+", code_part(a))), set(re.findall(r"\w+", code_part(b)))
    la, lb = lhs_of(a), lhs_of(b)
    wa = set(re.findall(r"\w+", la or "")) - TYPE_KW
    wb = set(re.findall(r"\w+", lb or "")) - TYPE_KW
    root = lambda l: re.findall(r"\w+", l or "")[-1:] if l and not re.search(r"->|\.|\[|\*", l) else []
    if (root(la) and root(la)[0] in tb) or (root(lb) and root(lb)[0] in ta):
        return False
    if la and lb and (wa & wb):
        return False
    if (la and re.search(r"->|\.|\[|\*", la) and wa & tb) or (lb and re.search(r"->|\.|\[|\*", lb) and wb & ta):
        return False
    ca, cb = "(" in code_part(a).split("=")[-1], "(" in code_part(b).split("=")[-1]
    if ca and cb:
        return False
    locs = set(re.findall(r"(?m)^\s*[A-Za-z_][\w:<>]*\**\s+(\w+)", "\n".join(all_lines)))
    if ca and not (lb and lb in locs) or cb and not (la and la in locs):
        return False
    return True

# ---- mutation helpers -------------------------------------------------------

def mutate_swap_stmts(body, rng, ctx):
    b = BodyAST(body)
    all_lines = body.decode("utf-8", "replace").splitlines()
    pairs = []
    for node in walk(b.body_node):
        if node.type != "compound_statement":
            continue
        stmts = [c for c in statement_children(node)
                 if c.type in ("expression_statement", "declaration")]
        for i in range(len(stmts)):
            for j in range(i + 1, min(len(stmts), i + 4)):
                pairs.append((stmts, i, j))
    if not pairs:
        return None
    stmts, i, j = rng.choice(pairs)
    a, c = stmts[i], stmts[j]
    ta, tc = b.text(a), b.text(c)
    if not (simple_stmt_line(ta) and simple_stmt_line(tc)):
        return None
    between = stmts[i + 1:j]
    if not all(simple_stmt_line(b.text(x)) and independent_lines(ta, b.text(x), all_lines)
               and independent_lines(tc, b.text(x), all_lines) for x in between):
        return None
    if not independent_lines(ta, tc, all_lines):
        return None
    sa, ea = b.rel(a)
    sc, ec = b.rel(c)
    new = apply_edits(body, [(sa, ea, tc.encode()), (sc, ec, ta.encode())])
    return (new, f"swap statements {ta[:28]!r} and {tc[:28]!r}") if new else None


def mutate_reorder_decls(body, rng, ctx):
    b = BodyAST(body)
    pairs = []
    for node in walk(b.body_node):
        if node.type != "compound_statement":
            continue
        decls = [c for c in statement_children(node) if c.type == "declaration"]
        for i in range(len(decls) - 1):
            pairs.append((decls[i], decls[i + 1]))
    if not pairs:
        return None
    d1, d2 = rng.choice(pairs)
    n1 = declared_vars_in_decl(b, d1)
    n2 = declared_vars_in_decl(b, d2)
    t1, t2 = b.text(d1), b.text(d2)
    idents1 = set(re.findall(r"\b[A-Za-z_]\w*\b", t1)) - TYPE_KW
    idents2 = set(re.findall(r"\b[A-Za-z_]\w*\b", t2)) - TYPE_KW
    if (set(n2) & idents1) or (set(n1) & idents2):
        return None
    s1, e1 = b.rel(d1)
    s2, e2 = b.rel(d2)
    new = apply_edits(body, [(s1, e1, t2.encode()), (s2, e2, t1.encode())])
    return (new, f"reorder declarations {t1[:24]!r} / {t2[:24]!r}") if new else None


def declared_vars_in_decl(b, decl):
    names = []
    for child in decl.children:
        d = child
        if child.type == "init_declarator":
            d = child.child_by_field_name("declarator") or child.children[0]
        elif child.type in ("identifier", "pointer_declarator", "array_declarator",
                            "reference_declarator"):
            d = child
        else:
            continue
        for n in walk(d):
            if n.type == "identifier":
                names.append(b.text(n))
    return names


def modified_after(rest_text, names):
    for nm in names:
        pat = (r"(?<![=!<>])\b%s\b\s*([-+*/|&^]?=(?!=)|\+\+|--)|"
               r"(\+\+|--|&)\s*\b%s\b") % (nm, nm)
        if re.search(pat, rest_text):
            return True
    return False


def mutate_inline_temp(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for decl in b.decls():
        if decl.child_by_field_name("declarator") and decl.child_by_field_name("declarator").type != "init_declarator":
            # simple declaration (may still have init_declarator as field declarator)
            pass
        decl_part = decl.child_by_field_name("declarator")
        if decl_part is None or decl_part.type != "init_declarator":
            continue
        d = decl_part.child_by_field_name("declarator")
        val = decl_part.child_by_field_name("value")
        if d is None or d.type != "identifier" or val is None:
            continue
        name = b.text(d)
        if val.type not in ("identifier", "field_expression", "subscript_expression",
                            "number_literal"):
            continue
        expr = b.text(val)
        if name in re.findall(r"\b[A-Za-z_]\w*\b", expr):
            continue
        cands.append((decl, name, expr))
    if not cands:
        return None
    decl, name, expr = rng.choice(cands)
    ds, de = b.rel(decl)
    rest_text = body[de:].decode("utf-8", "replace")
    if not re.search(r"\b%s\b" % re.escape(name), rest_text):
        return None
    if modified_after(rest_text, [name] + list(set(re.findall(r"\b[A-Za-z_]\w*\b", expr)) - TYPE_KW)):
        return None
    uses = [n for n in walk(b.body_node) if n.type == "identifier"
            and b.text(n) == name and n.start_byte > decl.end_byte]
    if not uses:
        return None
    edits = [(ds, de, b"")]
    for n in uses:
        s, e = b.rel(n)
        edits.append((s, e, expr.encode()))
    new = apply_edits(body, edits)
    return (new, f"inline temporary {name} = {expr[:30]!r}") if new else None


def mutate_add_temp(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for stmt in walk(b.body_node):
        if stmt.type != "expression_statement" or stmt.parent is None or stmt.parent.type != "compound_statement":
            continue
        expr = None
        for c in stmt.children:
            if c.type != ";":
                expr = c
                break
        if expr is None or expr.type != "assignment_expression":
            continue
        op = expr.child_by_field_name("operator")
        if op is None or b.text(op) != "=":
            continue
        left = expr.child_by_field_name("left")
        right = expr.child_by_field_name("right")
        if left is None or right is None or left.type not in ("identifier", "field_expression", "subscript_expression"):
            continue
        if right.type in ("identifier", "number_literal"):
            continue
        if any(n.type in ("call_expression", "update_expression", "assignment_expression") for n in walk(left)):
            continue
        ty = None
        if left.type == "identifier":
            decl, ty = find_decl_of(b, b.text(left), b.rel(stmt)[0])
        elif left.type == "field_expression":
            fld = left.child_by_field_name("field")
            if fld:
                ty = ctx["field_types"].get(b.text(fld))
        if not ty:
            continue
        cands.append((stmt, expr, left, right, ty))
    # variant 2: cache a typed field expression before its containing statement
    for call in walk(b.body_node):
        if call.type != "call_expression":
            continue
        args = call.child_by_field_name("arguments")
        if args is None:
            continue
        for arg in args.children:
            if arg.type == "field_expression":
                fld = arg.child_by_field_name("field")
                if not fld:
                    continue
                ty = ctx["field_types"].get(b.text(fld))
                if not ty:
                    continue
                st = arg
                while st.parent is not None and st.parent.type != "compound_statement":
                    st = st.parent
                if st.parent is None or st.parent.type != "compound_statement":
                    continue
                cands.append(("fieldarg", st, arg, None, ty))
    if not cands:
        return None
    pick = rng.choice(cands)
    if pick[0] == "fieldarg":
        _, stmt, arg, _, ty = pick
        name = unique_name(b, "tmp")
        expr_text = b.text(arg)
        ss, se = b.rel(stmt)
        indent = line_indent(body, ss)
        ins = f"{ty} {name} = {expr_text};\n{indent}".encode()
        as_, ae = b.rel(arg)
        new = apply_edits(body, [(ss, ss, ins), (as_, ae, name.encode())])
        return (new, f"add temp {ty} {name} = {expr_text[:28]!r}") if new else None
    stmt, expr, left, right, ty = pick
    name = unique_name(b, "tmp")
    ss, _ = b.rel(stmt)
    indent = line_indent(body, ss)
    rs, re_ = b.rel(right)
    ins = f"{ty} {name} = {b.text(right)};\n{indent}".encode()
    new = apply_edits(body, [(ss, ss, ins), (rs, re_, name.encode())])
    return (new, f"add temp {ty} {name} = {b.text(right)[:28]!r}") if new else None


def unique_name(b, stem):
    ids = b.ids()
    for k in range(1, 1000):
        n = f"{stem}{k}"
        if n not in ids:
            return n
    return stem + "_p"

def cond_parts(b, node):
    c = node.child_by_field_name("condition")
    t = node.child_by_field_name("consequence")
    f = node.child_by_field_name("alternative")
    if c and t and f:
        return c, t, f
    named = [n for n in node.children if n.type not in ("?", ":")]
    if len(named) >= 3:
        return named[0], named[1], named[2]
    return None


PREC = {"*": 13, "/": 13, "%": 13, "+": 12, "-": 12, "<<": 11, ">>": 11,
        "<": 10, "<=": 10, ">": 10, ">=": 10, "==": 9, "!=": 9,
        "&": 8, "^": 7, "|": 6, "&&": 5, "||": 4}
ATOMIC = {"identifier", "field_expression", "call_expression", "number_literal",
          "subscript_expression", "string_literal", "true", "false", "null",
          "this", "parenthesized_expression"}


def mutate_comm_swap(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for n in walk(b.body_node):
        if n.type != "binary_expression":
            continue
        op = n.child_by_field_name("operator")
        left = n.child_by_field_name("left")
        right = n.child_by_field_name("right")
        if not (op and left and right):
            continue
        ot = b.text(op)
        if ot not in ("+", "*", "&", "|", "^", "==", "!="):
            continue
        lt, rt = b.text(left), b.text(right)
        if lt == rt:
            continue
        if any(x.type in ("call_expression", "update_expression", "assignment_expression")
               for x in walk(left)) or any(x.type in ("call_expression", "update_expression", "assignment_expression")
                                           for x in walk(right)):
            continue
        cands.append((left, right, lt, rt, ot))
    if not cands:
        return None
    left, right, lt, rt, ot = rng.choice(cands)
    ls, le = b.rel(left)
    rs, re_ = b.rel(right)
    new = apply_edits(body, [(ls, le, rt.encode()), (rs, re_, lt.encode())])
    return (new, f"swap operands of {ot}: {lt[:22]} / {rt[:22]}") if new else None


def mutate_paren_add(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for n in walk(b.body_node):
        if n.parent is None or n.parent.type == "parenthesized_expression":
            continue
        if n.type not in ("identifier", "field_expression", "binary_expression",
                          "unary_expression", "call_expression", "subscript_expression",
                          "number_literal", "conditional_expression"):
            continue
        if n.parent.type in ("binary_expression", "unary_expression", "argument_list",
                             "condition_clause", "assignment_expression", "return_statement",
                             "init_declarator", "subscript_argument_list"):
            cands.append(n)
    if not cands:
        return None
    # bias toward operands of comparisons/conditions
    weighted = []
    for n in cands:
        if n.parent.type == "binary_expression" and n.parent.child_by_field_name("operator") and \
                b.text(n.parent.child_by_field_name("operator")) in ("<", "<=", ">", ">=", "==", "!="):
            weighted.extend([n, n, n])
        else:
            weighted.append(n)
    n = rng.choice(weighted)
    s, e = b.rel(n)
    t = b.text(n).encode()
    new = apply_edits(body, [(s, e, b"(" + t + b")")])
    return (new, f"add parens around {b.text(n)[:32]!r}") if new else None


def mutate_paren_remove(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for n in walk(b.body_node):
        if n.type != "parenthesized_expression":
            continue
        inner = None
        for c in n.children:
            if c.is_named and c.type not in ("(", ")"):
                inner = c
                break
        if inner is None:
            continue
        parent = n.parent
        if parent is None:
            continue
        safe = False
        if parent.type == "binary_expression":
            pop = parent.child_by_field_name("operator")
            ptxt = b.text(pop) if pop else ""
            if inner.type in ATOMIC or inner.type == "unary_expression":
                safe = True
            elif inner.type == "binary_expression":
                iop = inner.child_by_field_name("operator")
                itxt = b.text(iop) if iop else ""
                if PREC.get(itxt, 0) > PREC.get(ptxt, 0):
                    safe = True
        elif parent.type in ("unary_expression", "pointer_expression"):
            safe = inner.type in ATOMIC
        elif parent.type in ("argument_list", "condition_clause", "expression_statement",
                             "return_statement", "subscript_argument_list", "init_declarator"):
            safe = True
        elif parent.type == "assignment_expression":
            left = parent.child_by_field_name("left")
            right = parent.child_by_field_name("right")
            if right is not None and n.start_byte >= right.start_byte:
                safe = True
            elif left is not None and inner.type in ATOMIC:
                safe = True
        elif parent.type == "conditional_expression":
            safe = inner.type in ATOMIC or inner.type in ("binary_expression", "unary_expression", "call_expression")
        if not safe:
            continue
        cands.append((n, inner))
    if not cands:
        return None
    n, inner = rng.choice(cands)
    s, e = b.rel(n)
    new = apply_edits(body, [(s, e, b.text(inner).encode())])
    return (new, f"remove parens around {b.text(inner)[:32]!r}") if new else None


def mutate_if_negate_swap(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for n in walk(b.body_node):
        if n.type != "if_statement":
            continue
        cond_clause = n.child_by_field_name("condition")
        cons = n.child_by_field_name("consequence")
        alt = n.child_by_field_name("alternative")
        if not (cond_clause and cons and alt):
            continue
        cond = None
        for c in cond_clause.children:
            if c.is_named and c.type not in ("(", ")"):
                cond = c
                break
        if cond is None:
            continue
        alt_stmt = None
        for c in alt.children:
            if c.is_named and c.type != "else":
                alt_stmt = c
                break
        if alt_stmt is None:
            continue
        cond_text = b.text(cond).strip()
        if cond.type == "unary_expression":
            op = cond.child_by_field_name("operator")
            arg = cond.child_by_field_name("argument")
            if op and arg and b.text(op) == "!":
                neg = b.text(arg)
            else:
                neg = invert_condition(cond_text)
        else:
            neg = invert_condition(cond_text)
        def arm(node):
            t = b.text(node)
            if node.type == "compound_statement":
                return t
            return "{" + t + "}"
        new_text = f"if ({neg}) {arm(alt_stmt)} else {arm(cons)}"
        s, e = b.rel(n)
        new = apply_edits(body, [(s, e, new_text.encode())])
        return (new, f"negate if and swap arms: {cond_text[:28]}") if new else None
    return None


def single_stmt(node):
    if node.type == "compound_statement":
        stmts = statement_children(node)
        if len(stmts) == 1:
            return stmts[0]
        return None
    return node if node.type in STMT_TYPES else None


def mutate_ternary_to_if(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for n in walk(b.body_node):
        if n.type != "conditional_expression":
            continue
        parts = cond_parts(b, n)
        if not parts:
            continue
        cond, tval, fval = parts
        ct, tt, ft = b.text(cond), b.text(tval), b.text(fval)
        parent = n.parent
        if parent is None:
            continue
        if parent.type == "assignment_expression":
            op = parent.child_by_field_name("operator")
            left = parent.child_by_field_name("left")
            if op is None or b.text(op) != "=" or left is None:
                continue
            if left.type not in ("identifier", "field_expression", "subscript_expression"):
                continue
            if any(x.type in ("call_expression", "update_expression", "assignment_expression") for x in walk(left)):
                continue
            es = parent.parent
            if es is None or es.type != "expression_statement":
                continue
            cands.append(("assign", es, b.text(left), ct, tt, ft))
        elif parent.type == "return_statement":
            cands.append(("return", parent, None, ct, tt, ft))
        elif parent.type == "expression_statement":
            cands.append(("stmt", parent, None, ct, tt, ft))
    if not cands:
        return None
    kind, node, lhs, ct, tt, ft = rng.choice(cands)
    if kind == "assign":
        new_text = f"if ({ct}) {lhs} = {tt}; else {lhs} = {ft};"
    elif kind == "return":
        new_text = f"if ({ct}) return {tt}; else return {ft};"
    else:
        new_text = f"if ({ct}) {tt}; else {ft};"
    s, e = b.rel(node)
    new = apply_edits(body, [(s, e, new_text.encode())])
    return (new, f"ternary -> if: {ct[:28]}") if new else None


def mutate_if_to_ternary(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for n in walk(b.body_node):
        if n.type != "if_statement":
            continue
        cond_clause = n.child_by_field_name("condition")
        cons = n.child_by_field_name("consequence")
        alt = n.child_by_field_name("alternative")
        if not (cond_clause and cons and alt):
            continue
        cond = None
        for c in cond_clause.children:
            if c.is_named and c.type not in ("(", ")"):
                cond = c
                break
        if cond is None:
            continue
        alt_stmt = None
        for c in alt.children:
            if c.is_named and c.type != "else":
                alt_stmt = c
                break
        if alt_stmt is None:
            continue
        s1, s2 = single_stmt(cons), single_stmt(alt_stmt)
        if not (s1 and s2):
            continue
        if s1.type == s2.type == "expression_statement":
            e1 = next((c for c in s1.children if c.type != ";"), None)
            e2 = next((c for c in s2.children if c.type != ";"), None)
            if not (e1 and e2):
                continue
            if e1.type == e2.type == "assignment_expression" and b.text(e1.child_by_field_name("operator") or e1) == "=":
                l1, l2 = e1.child_by_field_name("left"), e2.child_by_field_name("left")
                if l1 and l2 and b.text(l1) == b.text(l2) and l1.type in ("identifier", "field_expression", "subscript_expression"):
                    cands.append((n, b.text(cond), b.text(e1.child_by_field_name("right")),
                                  b.text(e2.child_by_field_name("right")), b.text(l1)))
                    continue
            cands.append((n, b.text(cond), b.text(e1), b.text(e2), None))
        elif s1.type == s2.type == "return_statement":
            r1 = next((c for c in s1.children if c.type not in ("return", ";")), None)
            r2 = next((c for c in s2.children if c.type not in ("return", ";")), None)
            if r1 and r2:
                cands.append((n, b.text(cond), b.text(r1), b.text(r2), "ret"))
    if not cands:
        return None
    n, ct, x1, x2, lhs = rng.choice(cands)
    if lhs == "ret":
        new_text = f"return {ct} ? {x1} : {x2};"
    elif lhs:
        new_text = f"{lhs} = {ct} ? {x1} : {x2};"
    else:
        new_text = f"{ct} ? ({x1}) : ({x2});"
    s, e = b.rel(n)
    new = apply_edits(body, [(s, e, new_text.encode())])
    return (new, f"if -> ternary: {ct[:28]}") if new else None

def mutate_loop_form(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for n in walk(b.body_node):
        if n.type == "for_statement":
            body_node = n.child_by_field_name("body")
            if body_node is None:
                continue
            pre = b.text(n)[:body_node.start_byte - n.start_byte]
            if re.fullmatch(r"for\s*\(\s*;\s*;\s*\)\s*", pre):
                cands.append((n, body_node, b"while (1) "))
        elif n.type == "while_statement":
            cond_clause = n.child_by_field_name("condition")
            body_node = n.child_by_field_name("body")
            if not (cond_clause and body_node):
                continue
            inner = None
            for c in cond_clause.children:
                if c.is_named and c.type not in ("(", ")"):
                    inner = c
                    break
            if inner is None or b.text(inner).strip() not in ("1", "true"):
                continue
            cands.append((n, body_node, b"for (;;) "))
    if not cands:
        return None
    n, body_node, repl = rng.choice(cands)
    s = n.start_byte - b.off
    bs = body_node.start_byte - b.off
    new = apply_edits(body, [(s, bs, repl)])
    kind = "for(;;) -> while(1)" if repl == b"while (1) " else "while(1) -> for(;;)"
    return (new, kind) if new else None


def mutate_do_while_flag(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for n in walk(b.body_node):
        if n.type == "while_statement":
            cond_clause = n.child_by_field_name("condition")
            body_node = n.child_by_field_name("body")
            if not (cond_clause and body_node and body_node.type == "compound_statement"):
                continue
            inner = next((c for c in cond_clause.children if c.is_named and c.type not in ("(", ")")), None)
            if inner is None or b.text(inner).strip() not in ("1", "true"):
                continue
            stmts = statement_children(body_node)
            if not stmts or stmts[-1].type != "if_statement":
                continue
            last = stmts[-1]
            cond2_clause = last.child_by_field_name("condition")
            cons2 = last.child_by_field_name("consequence")
            alt2 = last.child_by_field_name("alternative")
            if not (cond2_clause and cons2 and alt2 is None):
                continue
            cond2 = next((c for c in cond2_clause.children if c.is_named and c.type not in ("(", ")")), None)
            if cond2 is None:
                continue
            brk = cons2 if cons2.type == "break_statement" else None
            if brk is None and cons2.type == "compound_statement":
                st = statement_children(cons2)
                if len(st) == 1 and st[0].type == "break_statement":
                    brk = st[0]
            if brk is None:
                continue
            cands.append(("while1", n, body_node, last, cond2))
        elif n.type == "do_statement":
            body_node = n.child_by_field_name("body")
            cond = None
            for c in n.children:
                if c.type == "parenthesized_expression":
                    cond = c
                    break
            if cond is None:
                cond = n.child_by_field_name("condition")
            if not (body_node and cond):
                continue
            inner = next((c for c in cond.children if c.is_named and c.type not in ("(", ")")), None)
            if inner is None:
                continue
            cands.append(("do", n, body_node, None, inner))
    if not cands:
        return None
    kind, n, body_node, last, cond = rng.choice(cands)
    if kind == "while1":
        if_start = last.start_byte - b.off
        if_end = last.end_byte - b.off
        bs, be = b.rel(body_node)
        body_text = body[bs:if_start] + body[if_end:be]
        neg = invert_condition(b.text(cond))
        new_text = b"do " + body_text + b" while (" + neg.encode() + b");"
        ns, ne = b.rel(n)
        new = apply_edits(body, [(ns, ne, new_text)])
        return (new, "while(1) + break -> flag do-while") if new else None
    bs, be = b.rel(body_node)
    body_text = body[bs:be]
    neg = invert_condition(b.text(cond))
    indent = line_indent(body, bs) + "    "
    ins = b"\n" + indent.encode() + b"if (" + neg.encode() + b") break;"
    new_body = body_text[:-1] + ins + b"\n" + body_text[-1:]
    new_text = b"while (1) " + new_body
    ns, ne = b.rel(n)
    new = apply_edits(body, [(ns, ne, new_text)])
    return (new, "do-while -> while(1) + break") if new else None


def nearest_breakable(node):
    p = node.parent
    while p is not None:
        if p.type in ("switch_statement", "for_statement", "while_statement", "do_statement"):
            return p
        p = p.parent
    return None


def mutate_break_return(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for construct in walk(b.body_node):
        if construct.type not in ("switch_statement", "for_statement", "while_statement", "do_statement"):
            continue
        parent = construct.parent
        if parent is None or parent.type != "compound_statement":
            continue
        stmts = statement_children(parent)
        if construct not in stmts:
            continue
        idx = stmts.index(construct)
        tail = stmts[idx + 1:]
        tail_ret = None
        if len(tail) == 0:
            if ctx["return_type"] == "void":
                tail_ret = "return;"
        elif len(tail) == 1 and tail[0].type == "return_statement":
            tail_ret = b.text(tail[0]).strip()
        if tail_ret is None:
            continue
        for node in walk(construct):
            if node.type == "break_statement":
                if nearest_breakable(node) != construct:
                    continue
                cands.append(("break->return", node, tail_ret))
            elif node.type == "return_statement":
                if nearest_breakable(node) != construct:
                    continue
                if b.text(node).strip() == tail_ret:
                    cands.append(("return->break", node, "break;"))
    if not cands:
        return None
    kind, node, repl = rng.choice(cands)
    s, e = b.rel(node)
    new = apply_edits(body, [(s, e, repl.encode())])
    return (new, kind) if new else None


def mut_split_reassigned(body, rng, ctx):
    b = BodyAST(body)
    vars_before = {}
    for decl in b.decls():
        for child in decl.children:
            d = child
            if child.type == "init_declarator":
                d = child.child_by_field_name("declarator") or child.children[0]
            elif child.type in ("identifier", "pointer_declarator", "array_declarator",
                                "reference_declarator"):
                d = child
            else:
                continue
            if d.type == "array_declarator":
                continue
            for n in walk(d):
                if n.type == "identifier":
                    nm = b.text(n)
                    ty = decl_type_for_name(b, decl, nm)
                    if ty:
                        vars_before[nm] = (ty, decl)
    if not vars_before:
        return None
    cands = []
    for loop in walk(b.body_node):
        if loop.type not in ("for_statement", "while_statement", "do_statement"):
            continue
        if loop.parent is None or loop.parent.type != "compound_statement":
            continue
        # variable must be declared in a scope ancestor of the loop, before it
        loop_pos = loop.start_byte - b.off
        scope = loop.parent
        ancestors = set()
        p = loop.parent
        while p is not None:
            if p.type == "compound_statement":
                ancestors.add(id(p))
            p = p.parent
        for nm, (ty, decl) in vars_before.items():
            if decl.end_byte > loop.start_byte or id(decl.parent) not in ancestors:
                continue
            # skip address-taken variables
            if any(x.type == "pointer_expression" and x.child_by_field_name("argument") and
                   b.text(x.child_by_field_name("argument")) == nm for x in walk(b.body_node)):
                continue
            writes = False
            shadow = False
            for n in walk(loop):
                if n.type == "assignment_expression":
                    left = n.child_by_field_name("left")
                    if left and left.type == "identifier" and b.text(left) == nm:
                        writes = True
                elif n.type == "update_expression":
                    arg = n.child_by_field_name("argument")
                    if arg and arg.type == "identifier" and b.text(arg) == nm:
                        writes = True
                elif n.type == "declaration":
                    if nm in declared_vars_in_decl(b, n):
                        shadow = True
            if shadow or not writes:
                continue
            # skip goto loops
            if any(n.type == "goto_statement" for n in walk(loop)):
                continue
            cands.append((loop, nm, ty))
    if not cands:
        return None
    loop, nm, ty = rng.choice(cands)
    newname = unique_name(b, nm + "_s")
    ls, le = b.rel(loop)
    indent = line_indent(body, ls)
    edits = []
    edits.append((ls, ls, f"{ty} {newname} = {nm};\n{indent}".encode()))
    for n in walk(loop):
        if n.type == "identifier" and b.text(n) == nm:
            s, e = b.rel(n)
            edits.append((s, e, newname.encode()))
    # assignment after the loop
    edits.append((le, le, f"\n{indent}{nm} = {newname};".encode()))
    # optionally use the copy for reads after the loop in the same block
    parent = loop.parent
    after_writes = False
    for n in walk(parent):
        if n.start_byte >= loop.end_byte:
            if n.type == "assignment_expression" and n.child_by_field_name("left") and \
                    b.text(n.child_by_field_name("left")) == nm:
                after_writes = True
            if n.type == "update_expression" and n.child_by_field_name("argument") and \
                    b.text(n.child_by_field_name("argument")) == nm:
                after_writes = True
    if not after_writes and rng.random() < 0.6:
        for n in walk(parent):
            if n.start_byte >= loop.end_byte and n.type == "identifier" and b.text(n) == nm:
                s, e = b.rel(n)
                edits.append((s, e, newname.encode()))
    new = apply_edits(body, edits)
    return (new, f"split reassigned {nm} in loop -> {newname}") if new else None

def mutate_dup_case(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for sw in walk(b.body_node):
        if sw.type != "switch_statement":
            continue
        body_node = sw.child_by_field_name("body")
        if body_node is None:
            for c in sw.children:
                if c.type == "compound_statement":
                    body_node = c
                    break
        if body_node is None:
            continue
        cases = [c for c in body_node.children if c.type == "case_statement"]
        for k in range(len(cases) - 1):
            if cases[k].end_byte != case_colon_end(cases[k]):
                continue
            # consecutive labels ending in a body-bearing case
            run = [cases[k]]
            j = k + 1
            while j < len(cases) and cases[j].end_byte == case_colon_end(cases[j]):
                run.append(cases[j])
                j += 1
            if j < len(cases) and cases[j].end_byte > case_colon_end(cases[j]):
                body_case = cases[j]
                run.append(body_case)
                cands.append(run)
    if not cands:
        return None
    run = rng.choice(cands)
    body_case = run[-1]
    colon_end = case_colon_end(body_case)
    body_bytes = b.src[colon_end:body_case.end_byte]
    edits = []
    for c in run[:-1]:
        s, e = b.rel(c)
        label_bytes = node_bytes(b.src, c)
        edits.append((s, e, label_bytes + body_bytes))
    new = apply_edits(body, edits)
    labels = ", ".join(b.text(c).split(":", 1)[0].strip() for c in run[:-1])
    return (new, f"duplicate merged case body for {labels}") if new else None


def case_colon_end(node):
    for c in node.children:
        if c.type == ":":
            return c.end_byte
    return node.end_byte


def mutate_pad_local(body, rng, ctx):
    b = BodyAST(body)
    if rng.random() < 0.2:
        pads = []
        for decl in b.decls():
            names = declared_vars_in_decl(b, decl)
            if len(names) == 1 and re.fullmatch(r"pad\d+", names[0]):
                pads.append(decl)
        if pads:
            decl = rng.choice(pads)
            s, e = b.rel(decl)
            new = apply_edits(body, [(s, e, b"")])
            return (new, f"remove dead pad {b.text(decl)[:24]!r}") if new else None
    scopes = [n for n in walk(b.body_node) if n.type == "compound_statement"]
    if not scopes:
        return None
    scope = rng.choice(scopes)
    stmts = statement_children(scope)
    if stmts:
        pos = stmts[0].start_byte - b.off
    else:
        close = next((c for c in scope.children if c.type == "}"), None)
        if close is None:
            return None
        pos = close.start_byte - b.off
    indent = line_indent(body, pos)
    ids = b.ids()
    count = rng.choice([1, 1, 2, 3])
    decls = []
    for k in range(count):
        nm = "pad1"
        n = 1
        while nm in ids or nm in [d.split()[1] for d in decls]:
            n += 1
            nm = f"pad{n}"
        decls.append(f"int {nm} = 0;")
    ins = ("\n" + indent).join(decls) + "\n" + indent
    new = apply_edits(body, [(pos, pos, ins.encode())])
    return (new, f"add dead pad locals ({len(decls)})") if new else None


def mutate_field_ptr(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for fe in walk(b.body_node):
        if fe.type != "field_expression":
            continue
        arg = fe.child_by_field_name("argument")
        fld = fe.child_by_field_name("field")
        if not (arg and fld):
            continue
        fname = b.text(fld)
        ty = ctx["field_types"].get(fname)
        if not ty:
            continue
        obj_text = b.text(arg).strip()
        if not (re.fullmatch(r"[A-Za-z_]\w*", obj_text) or obj_text == "this"):
            continue
        scope = fe.parent
        while scope is not None and scope.type != "compound_statement":
            scope = scope.parent
        if scope is None:
            continue
        # object must be declared outside scope / not written or declared inside it
        if obj_text != "this":
            for n in walk(scope):
                if n.type == "declaration" and obj_text in declared_vars_in_decl(b, n):
                    obj_text = None
                    break
                if n.type == "assignment_expression":
                    left = n.child_by_field_name("left")
                    if left and left.type == "identifier" and b.text(left) == obj_text:
                        obj_text = None
                        break
                if n.type == "update_expression":
                    a = n.child_by_field_name("argument")
                    if a and a.type == "identifier" and b.text(a) == obj_text:
                        obj_text = None
                        break
            if obj_text is None:
                continue
        cands.append((fe, scope, obj_text, fname, ty))
    if not cands:
        return None
    fe, scope, obj_text, fname, ty = rng.choice(cands)
    ptr_type = ty + "*" if ty.endswith("*") else ty + "*"
    name = unique_name(b, "fp")
    stmts = statement_children(scope)
    if stmts:
        pos = stmts[0].start_byte - b.off
    else:
        close = next((c for c in scope.children if c.type == "}"), None)
        if close is None:
            return None
        pos = close.start_byte - b.off
    indent = line_indent(body, pos)
    decl_text = f"{ptr_type} {name} = &{obj_text}->{fname};\n{indent}"
    edits = [(pos, pos, decl_text.encode())]
    replaced = 0
    for n in walk(scope):
        if n.type == "field_expression":
            a = n.child_by_field_name("argument")
            f = n.child_by_field_name("field")
            if a and f and b.text(a).strip() == obj_text and b.text(f) == fname:
                s, e = b.rel(n)
                edits.append((s, e, f"(*{name})".encode()))
                replaced += 1
    if not replaced:
        return None
    new = apply_edits(body, edits)
    return (new, f"field pointer local {ptr_type} {name} = &{obj_text}->{fname}") if new else None


def mutate_inc_post_pre(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for n in walk(b.body_node):
        if n.type != "update_expression":
            continue
        op = n.child_by_field_name("operator")
        arg = n.child_by_field_name("argument")
        if not (op and arg):
            continue
        ot = b.text(op)
        if ot not in ("++", "--"):
            continue
        p = n.parent
        discarded = False
        if p is not None and p.type == "expression_statement" and any(c.type == "update_expression" for c in p.children):
            discarded = True
        elif p is not None and p.type == "for_statement":
            discarded = True
        if not discarded:
            continue
        if any(x.type in ("call_expression", "update_expression", "assignment_expression") for x in walk(arg)):
            continue
        cands.append((n, op, arg, ot))
    if not cands:
        return None
    n, op, arg, ot = rng.choice(cands)
    at, otb = b.text(arg), b.text(op)
    if op.start_byte < arg.start_byte:
        new_text = at + otb
    else:
        new_text = otb + at
    s, e = b.rel(n)
    new = apply_edits(body, [(s, e, new_text.encode())])
    return (new, f"pre/post {ot} toggle on {at[:20]}") if new else None


COMPOUND_OPS = {"+=": "+", "-=": "-", "*=": "*", "/=": "/", "%=": "%",
                "&=": "&", "|=": "|", "^=": "^", "<<=": "<<", ">>=": ">>"}
REVERSE_OPS = {v: k for k, v in COMPOUND_OPS.items()}


def mutate_compound_expand(body, rng, ctx):
    b = BodyAST(body)
    cands = []
    for n in walk(b.body_node):
        if n.type != "assignment_expression":
            continue
        op = n.child_by_field_name("operator")
        left = n.child_by_field_name("left")
        right = n.child_by_field_name("right")
        if not (op and left and right):
            continue
        ot = b.text(op)
        if left.type not in ("identifier", "field_expression", "subscript_expression"):
            continue
        if any(x.type in ("call_expression", "update_expression", "assignment_expression") for x in walk(left)):
            continue
        lt, rt = b.text(left), b.text(right)
        if ot in COMPOUND_OPS:
            cands.append(("expand", n, ot, lt, rt))
        elif ot == "=" and right.type == "binary_expression":
            rop = right.child_by_field_name("operator")
            rleft = right.child_by_field_name("left")
            rright = right.child_by_field_name("right")
            if rop and rleft and rright and b.text(rop) in REVERSE_OPS and b.text(rleft) == lt:
                cands.append(("collapse", n, REVERSE_OPS[b.text(rop)], lt, b.text(rright)))
    if not cands:
        return None
    kind, n, op, lt, rt = rng.choice(cands)
    if kind == "expand":
        binop = COMPOUND_OPS[op]
        need_paren = True
        if rt and re.fullmatch(r"[A-Za-z_]\w*(?:->\w+|\.\w+|\[\w+\])*|\d+", rt):
            need_paren = False
        else:
            # if the right expression binds tighter than the binary op, parens are optional
            if rt.strip().startswith("("):
                need_paren = False
        rhs = f"({rt})" if need_paren else rt
        new_text = f"{lt} = {lt} {binop} {rhs}"
    else:
        new_text = f"{lt} {op} {rt}"
    s, e = b.rel(n)
    new = apply_edits(body, [(s, e, new_text.encode())])
    return (new, f"compound op {op} ({kind}) on {lt[:20]}") if new else None


MUTATIONS = [
    ("swap_stmts", 10, mutate_swap_stmts),
    ("reorder_decls", 8, mutate_reorder_decls),
    ("inline_temp", 6, mutate_inline_temp),
    ("add_temp", 6, mutate_add_temp),
    ("comm_swap", 10, mutate_comm_swap),
    ("paren_add", 8, mutate_paren_add),
    ("paren_remove", 8, mutate_paren_remove),
    ("if_negate_swap", 8, mutate_if_negate_swap),
    ("ternary_to_if", 4, mutate_ternary_to_if),
    ("if_to_ternary", 4, mutate_if_to_ternary),
    ("loop_form", 5, mutate_loop_form),
    ("do_while_flag", 4, mutate_do_while_flag),
    ("break_return", 4, mutate_break_return),
    ("split_reassigned", 5, mut_split_reassigned),
    ("dup_case", 4, mutate_dup_case),
    ("pad_local", 5, mutate_pad_local),
    ("field_ptr", 4, mutate_field_ptr),
    ("inc_post_pre", 5, mutate_inc_post_pre),
    ("compound_expand", 6, mutate_compound_expand),
]

# ---- compiling / scoring ----------------------------------------------------

def score_pair(r):
    if r is None:
        return (999, 999)
    return (r[0], r[1])


def compile_and_score(texts, addr_dir, addr, catalog, tu_dir, jobs, tag):
    """Compile candidate TU byte strings in parallel cl.exe runs and score them."""
    if not texts:
        return []
    jobs = max(1, jobs)
    if jobs == 1:
        batch_size = MAX_BATCH
    else:
        batch_size = max(1, min(MAX_BATCH, math.ceil(len(texts) / jobs)))
    batches = [texts[i:i + batch_size] for i in range(0, len(texts), batch_size)]

    def work(idx, batch):
        src_dir = os.path.join(addr_dir, "src", f"{tag}_{idx:03d}")
        obj_dir = os.path.join(addr_dir, "obj", f"{tag}_{idx:03d}")
        shutil.rmtree(src_dir, ignore_errors=True)
        shutil.rmtree(obj_dir, ignore_errors=True)
        os.makedirs(src_dir, exist_ok=True)
        os.makedirs(obj_dir, exist_ok=True)
        files = []
        for k, text in enumerate(batch):
            f = os.path.join(src_dir, f"v{k:04d}.cpp")
            with open(f, "wb") as fp:
                fp.write(text)
            files.append(f)
        M.compile_tus(files, out_dir=obj_dir, tu_dir=tu_dir, quiet=True)
        scores = []
        for f in files:
            obj = os.path.join(obj_dir, os.path.splitext(os.path.basename(f))[0] + ".obj")
            scores.append(M.score_obj(obj, addr, catalog))
        shutil.rmtree(src_dir, ignore_errors=True)
        shutil.rmtree(obj_dir, ignore_errors=True)
        return scores

    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as ex:
        results = list(ex.map(lambda p: work(p[0], p[1]), enumerate(batches)))
    return [s for batch in results for s in batch]


def ensure_wineserver():
    ws = shutil.which("wineserver")
    if ws:
        try:
            subprocess.run([ws, "-p"], capture_output=True, timeout=10)
        except Exception:
            pass


class Search:
    def __init__(self, addr, path, catalog, git_rev=None, jobs=1, pop=120, resume=False):
        self.addr = addr
        self.path = path
        self.catalog = catalog
        self.jobs = jobs
        self.pop = pop
        self.addr_dir = os.path.join(OUT_ROOT, f"{addr:06X}")
        if resume and os.path.isdir(self.addr_dir):
            pass
        else:
            shutil.rmtree(self.addr_dir, ignore_errors=True)
        os.makedirs(self.addr_dir, exist_ok=True)
        tu_text = load_tu_text(path, git_rev)
        mod = os.path.dirname(os.path.relpath(path, os.path.join(ROOT, "Source")))
        self.tu_dir = os.path.dirname(os.path.relpath(path, ROOT))
        rewritten = rewrite_includes(tu_text, mod)
        full = rewritten.encode("utf-8")
        stripped = strip_other_bodies(full, addr)
        self.field_types = collect_field_types(full)
        tree = parse_text(full)
        fn = find_target_node(tree, full, addr)
        if fn is None:
            sys.exit(f"no function_definition after marker for 0x{addr:X} in {path}")
        ret_node = fn.child_by_field_name("type")
        if ret_node is None:
            for c in fn.children:
                if c.type in ("primitive_type", "type_identifier", "sized_type_specifier"):
                    ret_node = c
                    break
        self.return_type = node_text(full, ret_node).strip() if ret_node else ""
        self.ctx = {"field_types": self.field_types, "return_type": self.return_type}

        base_texts = [full]
        if stripped is not None and stripped != full:
            base_texts.append(stripped)
        base_scores = compile_and_score(base_texts, self.addr_dir, addr, catalog,
                                        self.tu_dir, jobs, "base")
        full_score = score_pair(base_scores[0])
        self.baseline_compiles = len(base_texts)
        if len(base_texts) == 2 and base_scores[1] is not None and \
                base_scores[0][:2] == base_scores[1][:2]:
            chosen = stripped
            self.used_stripped = True
        else:
            chosen = full
            self.used_stripped = False
        self.full_score = full_score
        tree2 = parse_text(chosen)
        fn2 = find_target_node(tree2, chosen, addr)
        body_node = function_body_node(fn2)
        if body_node is None:
            sys.exit(f"target 0x{addr:X} has no compound_statement body")
        self.pre = chosen[:body_node.start_byte]
        self.post = chosen[body_node.end_byte:]
        self.initial_body = chosen[body_node.start_byte:body_node.end_byte]

        self.resumed = False
        self.best_body = self.initial_body
        self.best_score = full_score
        self.best_chain = []
        if resume:
            bests = []
            for f in os.listdir(self.addr_dir):
                m = re.fullmatch(r"best_(\d+)\.cpp", f)
                if m:
                    bests.append((int(m.group(1)), f))
            if bests:
                bests.sort()
                fpath = os.path.join(self.addr_dir, bests[0][1])
                cpath = fpath + ".chain.json"
                try:
                    chain = json.load(open(cpath))
                except Exception:
                    chain = {}
                data = open(fpath, "rb").read()
                t = parse_text(data)
                fn3 = find_target_node(t, data, addr)
                bn = function_body_node(fn3) if fn3 else None
                if bn is not None:
                    self.best_body = data[bn.start_byte:bn.end_byte]
                    self.best_score = (chain.get("diff", bests[0][0]),
                                       chain.get("size_diff", 999))
                    self.best_chain = chain.get("mutations", [])
                    self.resumed = True
        if not self.resumed:
            self.save_best(self.initial_body, self.best_score, self.best_chain)

    def save_best(self, body, score, chain):
        diff, size_diff = score
        fpath = os.path.join(self.addr_dir, f"best_{diff}.cpp")
        with open(fpath, "wb") as fp:
            fp.write(self.pre + body + self.post)
        with open(fpath + ".chain.json", "w") as fp:
            json.dump({"diff": diff, "size_diff": size_diff, "mutations": chain,
                       "stripped": self.used_stripped}, fp, indent=1)

    def run(self, duration, seed=None, stall_rounds=15):
        rng = random.Random(seed)
        names = [m[0] for m in MUTATIONS]
        weights = [m[1] for m in MUTATIONS]
        funcs = {m[0]: m[2] for m in MUTATIONS}
        start = time.time()
        if self.resumed:
            current_body = self.best_body
            current_score = self.best_score
            current_chain = list(self.best_chain)
            print(f"resume 0x{self.addr:X}: best diff {self.best_score[0]} "
                  f"(size diff {self.best_score[1]}), chain {len(current_chain)}")
        else:
            current_body = self.initial_body
            current_score = self.full_score
            current_chain = []
        best_body, best_score, best_chain = self.best_body, self.best_score, list(self.best_chain)
        initial_diff = self.best_score[0] if self.resumed else self.full_score[0]
        print(f"0x{self.addr:X} {self.path} baseline diff {self.full_score[0]} "
              f"(size diff {self.full_score[1]}) | stripped TU: {self.used_stripped} | "
              f"jobs {self.jobs}")
        total_compiles = self.baseline_compiles
        round_no = 0
        stagnant = 0
        no_best_rounds = 0
        while time.time() - start < duration and best_score[0] > 0:
            round_no += 1
            cand_bodies, cand_chains, seen = [], [], set()
            tries = 0
            while len(cand_bodies) < self.pop and tries < self.pop * 4:
                tries += 1
                body = current_body
                chain = list(current_chain)
                n_muts = rng.choices([1, 2, 3], weights=[0.55, 0.32, 0.13])[0]
                ok = True
                for _ in range(n_muts):
                    applied = None
                    for _try in range(4):
                        name = rng.choices(names, weights=weights, k=1)[0]
                        res = funcs[name](body, rng, self.ctx)
                        if res is not None:
                            body, detail = res
                            chain.append({"mutation": name, "detail": detail})
                            applied = True
                            break
                    if not applied:
                        ok = False
                        break
                if not ok:
                    continue
                h = hashlib.sha1(body).hexdigest()
                if h in seen:
                    continue
                seen.add(h)
                cand_bodies.append(body)
                cand_chains.append(chain)
            if not cand_bodies:
                continue
            texts = [self.pre + b + self.post for b in cand_bodies]
            results = compile_and_score(texts, self.addr_dir, self.addr, self.catalog,
                                        self.tu_dir, self.jobs, f"r{round_no:04d}")
            total_compiles += len(cand_bodies)
            elapsed = time.time() - start
            cpm = total_compiles / (elapsed / 60.0) if elapsed > 0 else 0.0
            pairs = [score_pair(r) for r in results]
            idx = min(range(len(pairs)), key=lambda i: pairs[i])
            cand_score, cand_body, cand_chain = pairs[idx], cand_bodies[idx], cand_chains[idx]
            improved = False
            if cand_score < best_score:
                best_score, best_body, best_chain = cand_score, cand_body, cand_chain
                improved = True
                no_best_rounds = 0
                self.save_best(best_body, best_score, best_chain)
                print(f"[0x{self.addr:X}] NEW BEST diff {best_score[0]} "
                      f"size_diff {best_score[1]} "
                      f"chain: {cand_chain[-1]['detail'] if cand_chain else 'initial'}")
            if cand_score < current_score or (cand_score == current_score and rng.random() < 0.3):
                current_body, current_score, current_chain = cand_body, cand_score, cand_chain
            stagnant = 0 if improved else stagnant + 1
            if not improved:
                no_best_rounds += 1
            if stall_rounds and no_best_rounds >= stall_rounds:
                print(f"[0x{self.addr:X}] stall stop after {no_best_rounds} rounds with no new best")
                break
            if stagnant >= 6 or round_no % 20 == 0:
                current_body, current_score, current_chain = best_body, best_score, list(best_chain)
                stagnant = 0
            print(f"[0x{self.addr:X}] round {round_no}: {len(cand_bodies)} variants, "
                  f"best-this {pairs[idx][0]} (size {pairs[idx][1]}), global best "
                  f"{best_score[0]} (size {best_score[1]}), compiles/min {cpm:.1f} total "
                  f"{cpm / self.jobs:.1f}/job, elapsed {elapsed:.1f}s")
            if best_score[0] == 0:
                break
        elapsed = time.time() - start
        cpm = total_compiles / (elapsed / 60.0) if elapsed > 0 else 0.0
        print(f"RESULT 0x{self.addr:X}: best diff {best_score[0]} size_diff {best_score[1]}, "
              f"initial diff {initial_diff}, compiles {total_compiles}, "
              f"time {elapsed:.1f}s, compiles/min {cpm:.1f} total {cpm / self.jobs:.1f}/job, "
              f"best file {os.path.join(self.addr_dir, f'best_{best_score[0]}.cpp')}")
        return {"addr": self.addr, "initial_diff": initial_diff, "best_diff": best_score[0],
                "size_diff": best_score[1], "compiles": total_compiles,
                "elapsed": elapsed, "cpm": cpm, "chain_len": len(best_chain),
                "best_file": os.path.join(self.addr_dir, f"best_{best_score[0]}.cpp")}

# ---- batch mode / report / CLI ----------------------------------------------

STATE_PATH = os.path.join(OUT_ROOT, "batch_state.json")
FINISHED_STATES = {"done", "plateau", "matched_candidate"}


def source_fingerprint(path, addr):
    """SHA-1 of the target function body in Source, used to requeue changed sources."""
    src = open(path, "rb").read()
    tree = parse_text(src)
    fn = find_target_node(tree, src, addr)
    if fn is None:
        return None
    body = function_body_node(fn)
    if body is None:
        return None
    return hashlib.sha1(node_bytes(src, body)).hexdigest()


def load_state():
    if os.path.exists(STATE_PATH):
        try:
            return json.load(open(STATE_PATH))
        except Exception:
            return {}
    return {}


def save_state(state):
    os.makedirs(OUT_ROOT, exist_ok=True)
    tmp = STATE_PATH + ".tmp"
    with open(tmp, "w") as fp:
        json.dump(state, fp, indent=1, sort_keys=True)
    os.replace(tmp, STATE_PATH)


def run_batch(args, catalog):
    parked = json.load(open(PARKED))
    ws = json.load(open(WIP_STATUS)) if os.path.exists(WIP_STATUS) else {}
    state = load_state()
    min_diff = args.min_diff or 0
    max_diff = args.max_diff
    if max_diff is None:
        max_diff = 20 if args.parked else 999999
    items = []
    if args.all:
        source = ws
        for key, info in source.items():
            try:
                addr = int(key, 16)
            except ValueError:
                continue
            d = info.get("diff")
            if d is None or d < min_diff or d > max_diff:
                continue
            items.append((d, catalog.get(addr, {}).get("size", 0), addr, ""))
    else:
        for key, info in parked.items():
            try:
                addr = int(key, 16)
            except ValueError:
                continue
            d = ws.get(key, {}).get("diff")
            if d is None or d < min_diff or d > max_diff:
                continue
            items.append((d, catalog.get(addr, {}).get("size", 0), addr, info.get("file", "")))
    items.sort(key=lambda x: (x[0], x[1]))
    mode = "all-WIP" if args.all else "parked"
    addr_jobs = max(1, args.addr_jobs)
    print(f"# {mode} batch: {len(items)} addresses with {min_diff} <= diff <= {max_diff}, "
          f"closest first, addr-jobs {addr_jobs}")
    tasks = []
    for i, (d0, size, addr, note_file) in enumerate(items):
        key = f"0x{addr:X}"
        path = find_tu_path(addr)
        if not path:
            print(f"skip 0x{addr:X}: no marker in Source")
            continue
        cur = {va for _, va in M.markers(path)}
        if addr not in cur:
            print(f"skip 0x{addr:X}: marker not found in {path}")
            continue
        fp = source_fingerprint(path, addr)
        ent = state.get(key, {})
        st = ent.get("status")
        old_fp = ent.get("source_hash")
        resume = False
        if st in FINISHED_STATES:
            if old_fp is None:
                # legacy entry from before fingerprints: record current source and skip
                ent["source_hash"] = fp
                state[key] = ent
                save_state(state)
                print(f"skip 0x{addr:X} ({st}, best {ent.get('best_diff')})")
                continue
            if old_fp == fp:
                print(f"skip 0x{addr:X} ({st}, best {ent.get('best_diff')})")
                continue
            print(f"requeue 0x{addr:X}: source changed since last run ({st})")
            resume = False
        elif st == "running":
            resume = old_fp == fp
        state[key] = {"status": "running", "file": os.path.relpath(path, ROOT),
                      "initial_diff": d0, "committed_diff": d0,
                      "source_hash": fp,
                      "started": time.strftime("%Y-%m-%d %H:%M:%S")}
        save_state(state)
        seed = None if args.seed is None else args.seed + addr
        tasks.append({"key": key, "addr": addr, "path": path, "d0": d0, "size": size,
                      "note_file": note_file, "fp": fp, "resume": resume, "seed": seed})

    def run_task(t):
        print(f"\n== {t['key']} diff {t['d0']} size {t['size']} ({t['note_file']}) ==")
        search = Search(t["addr"], t["path"], catalog, git_rev=None, jobs=args.jobs,
                        pop=args.pop, resume=t["resume"])
        res = search.run(args.time_each, seed=t["seed"], stall_rounds=args.stall_rounds)
        return res

    def finish_task(t, res):
        key = t["key"]
        status = "matched_candidate" if res["best_diff"] == 0 else "done"
        state[key] = {
            "status": status, "file": os.path.relpath(t["path"], ROOT),
            "initial_diff": res["initial_diff"], "best_diff": res["best_diff"],
            "committed_diff": t["d0"],
            "size_diff": res["size_diff"], "compiles": res["compiles"],
            "elapsed": round(res["elapsed"], 1), "cpm": round(res["cpm"], 1),
            "chain_len": res["chain_len"], "best_file": res["best_file"],
            "source_hash": t["fp"],
            "finished": time.strftime("%Y-%m-%d %H:%M:%S"),
        }
        save_state(state)
        if res["best_diff"] == 0:
            print(f"** {key} reached 0 diff -> {res['best_file']} (integrate into Source/)")

    if addr_jobs == 1:
        for t in tasks:
            try:
                res = run_task(t)
            except Exception as e:
                print(f"error {t['key']}: {e}")
                continue
            finish_task(t, res)
    else:
        with concurrent.futures.ThreadPoolExecutor(max_workers=addr_jobs) as ex:
            futures = {ex.submit(run_task, t): t for t in tasks}
            for fut in concurrent.futures.as_completed(futures):
                t = futures[fut]
                try:
                    res = fut.result()
                except Exception as e:
                    print(f"error {t['key']}: {e}")
                    continue
                finish_task(t, res)
    print("\n# batch finished")


def report():
    state = load_state()
    ws = json.load(open(WIP_STATUS)) if os.path.exists(WIP_STATUS) else {}
    ws = {f"0x{int(k, 16):X}": v for k, v in ws.items()}
    rows = {}
    for key, v in state.items():
        rows[key] = dict(v)
    if os.path.isdir(OUT_ROOT):
        for d in sorted(os.listdir(OUT_ROOT)):
            p = os.path.join(OUT_ROOT, d)
            if not os.path.isdir(p) or not re.fullmatch(r"[0-9A-Fa-f]{6}", d):
                continue
            bests = []
            for f in os.listdir(p):
                m = re.fullmatch(r"best_(\d+)\.cpp", f)
                if m:
                    bests.append((int(m.group(1)), f))
            if not bests:
                continue
            bests.sort()
            diff, fname = bests[0]
            key = f"0x{int(d, 16):X}"
            chain = {}
            try:
                chain = json.load(open(os.path.join(p, fname + ".chain.json")))
            except Exception:
                pass
            if key not in rows:
                rows[key] = {"initial_diff": chain.get("diff"), "best_diff": diff,
                             "size_diff": chain.get("size_diff"),
                             "chain_len": len(chain.get("mutations", []))}
            else:
                rows[key]["best_diff"] = diff
                rows[key]["size_diff"] = chain.get("size_diff", rows[key].get("size_diff"))
                if not rows[key].get("chain_len"):
                    rows[key]["chain_len"] = len(chain.get("mutations", []))
    print(f"{'addr':8} {'init':>5} {'best':>5} {'comm':>5} {'sizeD':>5} {'compiles':>9} "
          f"{'min':>6} {'cpm':>7} {'chain':>5} status")
    for key in sorted(rows, key=lambda k: (rows[k].get("best_diff", 999), k)):
        r = rows[key]
        elapsed = r.get("elapsed") or 0
        if key in ws:
            committed = ws[key].get("diff")
        elif r.get("status") == "matched_candidate":
            committed = 0
        else:
            committed = r.get("committed_diff", "-")
        print(f"{key:8} {str(r.get('initial_diff')):>5} {str(r.get('best_diff')):>5} "
              f"{str(committed):>5} {str(r.get('size_diff')):>5} "
              f"{str(r.get('compiles')):>9} "
              f"{elapsed:6.1f} {str(r.get('cpm')):>7} {str(r.get('chain_len')):>5} "
              f"{r.get('status', '-')}")


def main():
    # Keep redirected logs readable while a long run is in progress.
    for stream in (sys.stdout, sys.stderr):
        try:
            stream.reconfigure(line_buffering=True)
        except Exception:
            pass
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("addr", nargs="?", help="target function address, e.g. 0x467310")
    ap.add_argument("--time", type=parse_duration, default=parse_duration("1h"),
                    help="single-run time budget (2h, 30m, 10s)")
    ap.add_argument("--jobs", type=int, default=1, help="parallel cl.exe workers per function")
    ap.add_argument("--addr-jobs", type=int, default=1,
                    help="batch: functions processed concurrently (total cl.exe workers = addr-jobs * jobs)")
    ap.add_argument("--seed", type=int, default=None)
    ap.add_argument("--pop", type=int, default=120, help="variants per round")
    ap.add_argument("--parked", action="store_true", help="batch over parked near-misses")
    ap.add_argument("--all", action="store_true", help="batch over every WIP in wip_status.json")
    ap.add_argument("--min-diff", type=int, default=0)
    ap.add_argument("--max-diff", type=int, default=None)
    ap.add_argument("--time-each", type=parse_duration, default=parse_duration("30m"))
    ap.add_argument("--stall-rounds", type=int, default=15,
                    help="stop early after N rounds with no new best (0 disables)")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--git-rev", default=None,
                    help="rediscovery test: load TU text from this git revision")
    args = ap.parse_args()
    if args.report:
        return report()
    catalog = M.load_catalog()
    ensure_wineserver()
    if args.parked or args.all:
        return run_batch(args, catalog)
    if not args.addr:
        sys.exit("usage: permute.py 0xADDR [--time 2h] [--jobs N] [--seed S] | --parked | --all | --report")
    addr = int(args.addr, 16)
    path = find_tu_path(addr)
    if not path:
        sys.exit(f"no TU with a marker for 0x{addr:X} in Source/")
    search = Search(addr, path, catalog, git_rev=args.git_rev, jobs=args.jobs,
                    pop=args.pop, resume=False)
    res = search.run(args.time, seed=args.seed, stall_rounds=args.stall_rounds)
    if res["best_diff"] == 0:
        print(f"0 diff found -> {res['best_file']}; clean and integrate into Source/.")


if __name__ == "__main__":
    main()
