#!/usr/bin/env python3
"""Move functions into their original translation unit (docs/source_layout.md, structure pass 3).

    tu_move.py DEST.cpp LO HI SRC1.cpp [SRC2.cpp ...]     # explicit range and sources
    tu_move.py --tu TU084 [--dest Source/gfx/x.cpp]       # range from data/source_layout.json,
                                                           # sources = every file with a marker in it
    tu_move.py --tu TU084 --plan                           # print the plan only

Every source is split into function chunks and everything else. A chunk is the MATCH/WIP
marker, the comment / #pragma / SymPad-enum lines attached above it, the body (brace-matched;
a body written as a macro ends at the next blank line) and the trailing `#pragma ... on`,
`function` and `intrinsic` resets. DEST gets every source's other lines (declarations,
includes, macros) in source order, sources ordered by their first moved function, and then
all moved chunks in address order. Each chunk is wrapped in the preprocessor state it had in
its source, undone after it:
  - the #if/#ifdef/#ifndef/#else nesting around it (a body inside `#ifndef MATCHED_NATIVE`
    stays inside it),
  - the #define macros still active (each under its own conditions),
  - the `#pragma optimize` flags switched off outside the chunk,
  - the intrinsic/function state of every name any source switches, where it differs from
    the default (memset `function` (Function.hpp), the rest `intrinsic`: /O2 implies /Oi).
Each source's macros are #undef'd at the end of its declaration block, so they do not leak
into another source's chunks. The assembled file is then reduced by dedupe() (also
`tu_move.py --dedupe FILE...` for files assembled before it existed): every macro / pragma
line between the functions is dropped and replayed only where the state a function needs
differs from the state the file has reached, so a macro all its users agree on is defined
once (before its first use) and restated only where its definition really differs, and a
pragma state is switched only where it changes (structure pass 5).

Declarations that are textually identical to one already emitted under the same conditions
(a view or helper two sources both declared) are emitted once. A source whose chunks all move
is deleted (or renamed to DEST with `git mv` when it is the only source and DEST is new, so
history follows: the file is then not rewritten at all). A source that keeps chunks is
rewritten without the moved ones; its declarations are copied, except unmarked definitions
with external linkage (globals, non-inline functions), which stay in the source only (a copy
would be a duplicate symbol in the native link) and are listed as warnings.
"""
import argparse
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MARK = re.compile(r'\b(MATCH|WIP)_FUNC\(\s*0x([0-9A-Fa-f]+)\s*\)')
DEF = re.compile(r'\s*#\s*define\s+([A-Za-z_]\w*)')
UNDEF = re.compile(r'\s*#\s*undef\s+([A-Za-z_]\w*)')
INTR = re.compile(r'\s*#\s*pragma\s+(intrinsic|function)\s*\(([^)]*)\)')
OPT = re.compile(r'\s*#\s*pragma\s+optimize\(\s*"([a-z]*)"\s*,\s*(on|off)\s*\)')
COND_OPEN = re.compile(r'\s*#\s*(if|ifdef|ifndef)\b\s*(.*?)\s*(//.*)?$')
COND_ELSE = re.compile(r'\s*#\s*(else|elif)\b\s*(.*?)\s*(//.*)?$')
COND_END = re.compile(r'\s*#\s*endif\b')
SYMPAD = re.compile(r'^\s*enum\b.*SymPad')
DEFAULT_FUNCTION = {'memset'}          # Source/Function.hpp: #pragma function(memset)


def default_intr(nm):
    return 'function' if nm in DEFAULT_FUNCTION else 'intrinsic'


# ---------------------------------------------------------------- lexing
def code_of(line, in_block):
    """(code text without comments/strings, still inside a /* */ comment at line end)."""
    out = []
    i, n = 0, len(line)
    while i < n:
        if in_block:
            j = line.find('*/', i)
            if j < 0:
                return ''.join(out), True
            i = j + 2
            in_block = False
            continue
        if line.startswith('//', i):
            break
        if line.startswith('/*', i):
            in_block = True
            i += 2
            continue
        c = line[i]
        if c in '"\'':
            q = c
            i += 1
            while i < n and line[i] != q:
                if line[i] == '\\':
                    i += 1
                i += 1
            i += 1
            out.append(q + q)
            continue
        out.append(c)
        i += 1
    return ''.join(out), in_block


class Src:
    """One source file: per-line code text, brace depth before the line (first #if branch
    only, as the preprocessor would see one configuration), and comment state."""

    def __init__(self, path):
        self.path = path
        self.lines = open(path, errors='replace').read().split('\n')
        self.code = []
        self.depth = []
        self.incomment = []
        depth = 0
        inb = False
        pstack = []                    # [depth at #if, depth after first branch or None]
        cont = False
        self.pdepth = []                 # #if nesting before each line
        for l in self.lines:
            self.depth.append(depth)
            self.pdepth.append(len(pstack))
            self.incomment.append(inb)
            s, inb2 = code_of(l, inb)
            self.code.append(s)
            st = s.strip()
            if cont or st.startswith('#'):
                cont = st.endswith('\\')
                if COND_OPEN.match(s):
                    pstack.append([depth, None])
                elif COND_ELSE.match(s) and pstack:
                    if pstack[-1][1] is None:
                        pstack[-1][1] = depth
                    depth = pstack[-1][0]
                elif COND_END.match(s) and pstack:
                    a, b = pstack.pop()
                    if b is not None:
                        depth = b
            else:
                depth += s.count('{') - s.count('}')
            inb = inb2

    def is_directive(self, k):
        return self.code[k].lstrip().startswith('#')

    def chunks(self):
        """[(addrs, start, end)] for every marked function (lines start..end inclusive)."""
        L = self.lines
        out = []
        i, n = 0, len(L)
        while i < n:
            m = MARK.search(self.code[i]) if not self.incomment[i] else None
            if not m or self.depth[i] != 0:
                i += 1
                continue
            start = i
            floor = out[-1][2] if out else -1
            while start - 1 > floor:
                p = L[start - 1].lstrip()
                if p.startswith('//') or p.startswith('#pragma') or SYMPAD.match(L[start - 1]) \
                        or (self.incomment[start - 1] and p):
                    start -= 1
                    continue
                if p.startswith('/*') and '*/' in p and not self.code[start - 1].strip():
                    start -= 1
                    continue
                break
            addrs = [int(m.group(2), 16)]
            j = i
            opened = False
            end = None
            while j < n:
                if j > i:
                    mm = MARK.search(self.code[j]) if not self.incomment[j] else None
                    if mm and not opened:
                        # a stacked marker (two catalog entries, one body)
                        addrs.append(int(mm.group(2), 16))
                    if not opened and not L[j].strip():
                        end = j - 1    # a body written as a macro: ends at the blank line
                        break
                s = self.code[j]
                if not self.is_directive(j) and '{' in s:
                    opened = True
                if opened and j + 1 < n and self.depth[j + 1] <= 0 and not self.is_directive(j):
                    end = j
                    break
                j += 1
            if end is None:
                end = n - 1
            # a body written per configuration (`#ifdef MATCHED_NATIVE` body `#else` body
            # `#endif` after the marker) ends at the #endif that closes what it opened
            while end + 1 < n and self.pdepth[end + 1] > self.pdepth[start]:
                end += 1
            # the marker on an inline helper whose (unmarked) caller of the same address follows
            # directly: `MATCH_FUNC(0x4159D0) inline ... Target_4159D0(...) {..}` `int F_4159D0(..) {..}`
            while end + 1 < n and L[end + 1].strip() and not MARK.search(self.code[end + 1]) \
                    and re.search(r'_%X\s*\(' % addrs[0], self.code[end + 1], re.I) \
                    and not self.code[end + 1].rstrip().endswith(';') and self.depth[end + 1] == 0:
                j = end + 1
                opened = False
                while j < n:
                    if not self.is_directive(j) and '{' in self.code[j]:
                        opened = True
                    if opened and j + 1 < n and self.depth[j + 1] <= 0 and not self.is_directive(j):
                        break
                    j += 1
                end = j
            while end + 1 < n and re.match(r'\s*#pragma\s+(optimize\(.*,\s*on\)|function|intrinsic)', L[end + 1]):
                end += 1
            out.append((addrs, start, end))
            i = end + 1
        return out


# ---------------------------------------------------------------- preprocessor state
def cond_expr(kind, arg):
    if kind == 'ifdef':
        return 'defined(%s)' % arg.strip()
    if kind == 'ifndef':
        return '!defined(%s)' % arg.strip()
    return '(%s)' % arg.strip()


def neg(e):
    if e.startswith('!defined(') and e.count('(') == 1:
        return e[1:]
    if e.startswith('defined(') and e.count('(') == 1:
        return '!' + e
    return '!' + e if e.startswith('(') else '!(%s)' % e


class State:
    """Preprocessor state walked line by line through a source."""

    def __init__(self, intr_names):
        self.conds = []                # per level: (list of earlier branch exprs, current expr or None=else)
        self.defs = {}                 # name -> [(conds key, text)]
        self.opts = {}                 # flag -> line ('' = all)
        self.intr = {nm: default_intr(nm) for nm in intr_names}

    def cond_list(self):
        """Effective condition per level, as #if expressions."""
        out = []
        for prev, cur in self.conds:
            parts = [neg(p) for p in prev] + ([cur] if cur is not None else [])
            out.append(' && '.join(parts) if parts else '1')
        return out

    def key(self):
        return tuple(self.cond_list())

    def step(self, src, k, inside):
        """Apply line k. inside: k is in a chunk (only conditionals and intrinsic pragmas count)."""
        l = src.lines[k]
        s = src.code[k]
        if not s.lstrip().startswith('#'):
            return
        m = COND_OPEN.match(s)
        if m:
            self.conds.append(([], cond_expr(m.group(1), l.split(m.group(1), 1)[1].split('//')[0])))
            return
        m = COND_ELSE.match(s)
        if m and self.conds:
            prev, cur = self.conds[-1]
            prev = prev + ([cur] if cur is not None else [])
            if m.group(1) == 'elif':
                self.conds[-1] = (prev, '(%s)' % l.split('elif', 1)[1].split('//')[0].strip())
            else:
                self.conds[-1] = (prev, None)
            return
        if COND_END.match(s) and self.conds:
            self.conds.pop()
            return
        m = INTR.match(l)
        if m:
            for nm in m.group(2).split(','):
                self.intr[nm.strip()] = m.group(1)
            return
        if inside:
            return
        m = DEF.match(l)
        if m:
            txt = l
            kk = k
            while txt.endswith('\\') and kk + 1 < len(src.lines):
                kk += 1
                txt += '\n' + src.lines[kk]
            key = self.key()
            ent = [e for e in self.defs.get(m.group(1), []) if e[0] != key]
            self.defs[m.group(1)] = ent + [(key, txt)]
            return
        m = UNDEF.match(l)
        if m:
            key = self.key()
            if not key:
                self.defs.pop(m.group(1), None)
            else:
                ent = [e for e in self.defs.get(m.group(1), []) if e[0] != key]
                if ent:
                    self.defs[m.group(1)] = ent
                else:
                    self.defs.pop(m.group(1), None)
            return
        m = OPT.match(l)
        if m:
            fl, v = m.groups()
            if fl == '':
                self.opts = {} if v == 'on' else {'': l.strip()}
            else:
                for c in fl:
                    if v == 'off':
                        self.opts[c] = '#pragma optimize("%s", off)' % c
                    else:
                        self.opts.pop(c, None)


def wrap(lines, key):
    if not key:
        return lines
    head = []
    for e in key:
        if e == '!defined(MATCHED_NATIVE)':
            head.append('#ifndef MATCHED_NATIVE')
        elif e == 'defined(MATCHED_NATIVE)':
            head.append('#ifdef MATCHED_NATIVE')
        else:
            head.append('#if ' + e)
    return head + lines + ['#endif'] * len(key)


# ---------------------------------------------------------------- declarations
def decl_items(src, keep):
    """Split the non-chunk lines (indices in keep, in order) into items:
    [(kind, [line indices], cond key)] kind = 'dir' (preprocessor line), 'blank', 'comment',
    'decl' (a top-level declaration/definition with the comments directly above it)."""
    items = []
    st = State(set())
    pend = []                      # comment lines waiting for their item
    cur = None
    cont = False
    for k in keep:
        l = src.lines[k]
        s = src.code[k]
        key_before = st.key()
        if cur is None and (cont or s.lstrip().startswith('#')):
            for c in pend:
                items.append(('comment', [c], key_before))
            pend = []
            items.append(('dir', [k], key_before))
            cont = s.rstrip().endswith('\\')
            st.step(src, k, False)
            continue
        if cur is None:
            if not l.strip():
                for c in pend:
                    items.append(('comment', [c], key_before))
                pend = []
                items.append(('blank', [k], key_before))
                continue
            if not s.strip():                   # a comment line
                pend.append(k)
                continue
            cur = pend + [k]
            pend = []
            ckey = key_before
        else:
            cur.append(k)
        # an item ends at depth 0 on a line ending with ; or }
        nxt = src.depth[k + 1] if k + 1 < len(src.depth) else 0
        t = s.strip()
        if s.lstrip().startswith('#'):
            st.step(src, k, False)
        if nxt <= 0 and (t.endswith(';') or t.endswith('}') or t.endswith('};')):
            items.append(('decl', cur, ckey))
            cur = None
    if cur:
        items.append(('decl', cur, ckey))
    for c in pend:
        items.append(('comment', [c], st.key()))
    return items


STORAGE_SKIP = re.compile(r'^\s*(typedef|class|struct|union|enum|extern|static|inline|__inline|__forceinline|'
                          r'template|namespace|using|friend|const\b|#)')


IDENT = re.compile(r'[A-Za-z_]\w*')


def free_head(src, a, b):
    """(name, prototype) of a marked free function's chunk lines a..b, else None (members,
    statics and inline functions need no prototype elsewhere or cannot have one)."""
    txt = []
    for k in range(a, b + 1):
        c = src.code[k]
        if MARK.search(c) or c.lstrip().startswith('#') or not c.strip():
            continue
        if '{' in c:
            txt.append(c.split('{', 1)[0])
            break
        txt.append(c)
    t = ' '.join(' '.join(txt).split())
    m = re.search(r'([A-Za-z_][\w:]*)\s*\(', t)
    if not m or '::' in t.split('(', 1)[0] or re.search(r'\b(static|inline|__inline|__forceinline)\b', t) \
            or ';' in t or ')' not in t or t.startswith(('typedef', 'extern', 'class', 'struct')):
        return None
    t = re.sub(r'\)\s*:[^)]*$', ')', t)
    return m.group(1), t + ';'


def defined_name(code):
    """The name a top-level item declares (record, typedef, function, variable), or None."""
    t = ' '.join(code.split())
    m = re.match(r'^(?:template\s*<[^>]*>\s*)?(?:class|struct|union|enum)\s+(?:__declspec\([^)]*\)\s*)?(\w+)', t)
    if m:
        return m.group(1)
    if t.startswith('typedef'):
        m = re.search(r'\(\s*(?:__\w+\s+)?\*\s*(\w+)\s*\)', t) or re.search(r'(\w+)\s*(?:\[[^\]]*\])?\s*;\s*$', t)
        return m.group(1) if m else None
    head = re.sub(r'__declspec\s*\([^)]*\)|\bextern\s+""', ' ', t.split('{', 1)[0].split('=', 1)[0])
    m = re.search(r'([A-Za-z_][\w:~]*)\s*\(', head)
    if m and not re.search(r'\(\s*(?:__\w+\s+)?\*', head):
        return m.group(1).split('::')[-1] if '::' not in m.group(1) else m.group(1).split('::')[0]
    m = re.search(r'\(\s*(?:__\w+\s+)?\*\s*(\w+)\s*\)', head) or re.search(r'(\w+)\s*(?:\[[^\]]*\])*\s*;?\s*$', head)
    return m.group(1) if m else None


def has_external_storage(src, idx):
    """An unmarked definition with external linkage: a global variable definition or a
    non-inline, non-static function definition (not a class/struct/typedef/extern decl)."""
    text = ' '.join(src.code[k] for k in idx if not src.lines[k].lstrip().startswith('//')).strip()
    m = re.match(r'^extern\s+""\s+(?!\{)', text)
    if m:                                      # extern "C" T x = v; defines x
        rest = text[m.end():]
        return '=' in rest.split('(', 1)[0] or bool(re.search(r'\(\s*\*\s*\w+\s*\)[^=]*=', rest)) \
            or ('{' in rest and '(' in rest.split('{', 1)[0])
    if not text or STORAGE_SKIP.match(text) or re.match(r'^[A-Z][A-Z0-9_]*\s*\(', text):
        return False                           # (a macro invocation declares, e.g. a class)
    if re.match(r'^\s*extern\s+"C"\s*\{', text):
        return False
    head = text.split('{', 1)[0]
    if '{' in text:
        if '(' in head and not re.search(r'=\s*$', head.strip()):
            return True                        # function definition
        return '=' in head                     # aggregate initializer: `T g = { ... };`
    # declaration ending with ';': a function prototype has '(' before any '='
    stmt = text.rstrip(';').strip()
    if '(' in stmt.split('=', 1)[0] and not re.search(r'\(\s*\*', stmt.split('=', 1)[0]):
        return False                           # prototype
    return True                                # variable (or function pointer variable)


# ---------------------------------------------------------------- CRT callee prototypes
CRT_HEADER = 'crt/crt_callees.hpp'
PROTO = re.compile(r'^(extern\s+""\s+)?(?:extern\s+)?(.*?)\b(\w+)\s*\(([^()]*)\)$')


def norm_params(p):
    ps = [x.strip() for x in p.split(',')] if p.strip() else []
    out = []
    for x in ps:
        x = re.sub(r'\s*=.*$', '', x)
        toks = re.findall(r'\w+|\*|&|\.\.\.', x)
        if len(toks) > 1 and re.match(r'^[A-Za-z_]\w*$', toks[-1]) and toks[-1] not in (
                'int', 'char', 'short', 'long', 'float', 'double', 'void', 'unsigned', 'signed', '__cdecl', '__stdcall'):
            toks = toks[:-1]
        out.append(' '.join(toks).replace('unsigned int', 'unsigned'))
    if out == ['void']:
        out = []
    return tuple(out)


def proto_of(code):
    """(name, C linkage, return incl. calling convention, params) of a one-statement prototype."""
    stmt = ' '.join(code.strip().rstrip(';').split())
    if not code.strip().endswith(';') or '{' in stmt or stmt.startswith('typedef'):
        return None
    m = PROTO.match(stmt)
    if not m:
        return None
    ret = ' '.join(m.group(2).split())
    cc = '__stdcall' if '__stdcall' in ret else '__cdecl'
    ret = ' '.join(ret.replace('__cdecl', '').replace('__stdcall', '').split())
    return m.group(3), bool(m.group(1)), (ret, cc), norm_params(m.group(4))


_CRT = None


def crt_header():
    """{name: {params: (ret, cc)}} declared in Source/crt/crt_callees.hpp."""
    global _CRT
    if _CRT is None:
        _CRT = {}
        p = os.path.join(ROOT, 'Source', CRT_HEADER)
        if os.path.exists(p):
            for l in open(p):
                if l.startswith(('//', '#')) or not l.strip():
                    continue
                pr = proto_of(l)
                if pr:
                    _CRT.setdefault(pr[0], {})[pr[3]] = pr[2]
    return _CRT


# ---------------------------------------------------------------- the move
PLAIN_PROTO = re.compile(r'^\s*(?:extern\s+)?(?!extern\b)[A-Za-z_][\w\s\*&]*?\b(\w+)\s*\([^;{]*\)\s*;')
C_PROTO = re.compile(r'^(\s*)extern\s+"C"\s+(?!\{)(.*?\b(\w+)\s*\([^;{]*\)\s*;.*)$')


def c_linkage_fix(lines):
    """A callee one source declared with C++ linkage and a later one `extern "C"` (C2732
    once they meet): the later declaration drops its `extern "C"`."""
    plain = set()
    out = []
    for l in lines:
        m = C_PROTO.match(l)
        if m and m.group(3) in plain:
            l = m.group(1) + m.group(2)
        else:
            m2 = PLAIN_PROTO.match(l)
            if m2 and not l.lstrip().startswith(('return', 'typedef')):
                plain.add(m2.group(1))
        out.append(l)
    return out


def git(*args):
    subprocess.run(['git', *args], cwd=ROOT, check=True, stdout=subprocess.DEVNULL)


def normalize(src, idx):
    return '\n'.join(' '.join(src.code[k].split()) for k in idx if src.code[k].strip())


def tidy(lines):
    """Drop empty #if/#endif pairs and runs of more than one blank line."""
    out = []
    for l in lines:
        if COND_END.match(l) and out:
            j = len(out) - 1
            while j >= 0 and not out[j].strip():
                j -= 1
            if j >= 0 and COND_OPEN.match(out[j]):
                del out[j:]
                continue
        if not l.strip() and out and not out[-1].strip():
            continue
        out.append(l)
    return out


INCLUDE = re.compile(r'^(\s*#\s*include\s*)"([^"/]+)"')


def fix_includes(lines, srcdir, destdir):
    """A quoted include found next to its source (same directory) is spelled from Source/
    when the line moves to another directory (VC6 looks in the including file's directory
    and in /I Source only)."""
    if os.path.abspath(srcdir) == os.path.abspath(destdir):
        return lines
    out = []
    for l in lines:
        m = INCLUDE.match(l)
        if m and os.path.exists(os.path.join(srcdir, m.group(2))) \
                and not os.path.exists(os.path.join(destdir, m.group(2))):
            sub = os.path.relpath(srcdir, os.path.join(ROOT, 'Source'))
            l = '%s"%s/%s"%s' % (m.group(1), sub, m.group(2), l[m.end():])
        out.append(l)
    return out


def move(dest, lo, hi, sources, banner=None, dry=False, quiet=False, keep=()):
    """Returns (moved count, warnings). keep: addresses in [lo,hi) that stay where they are
    (edge functions whose side of a boundary the evidence does not settle)."""
    warn = []
    keep = set(keep)
    srcs = [Src(os.path.join(ROOT, s)) for s in sources]
    plan = []
    for s in srcs:
        ch = s.chunks()
        mv = [c for c in ch if lo <= c[0][0] < hi and c[0][0] not in keep]
        for a, _, _ in mv:
            if any(not lo <= x < hi for x in a):
                warn.append('%s: stacked markers %s straddle the range' % (s.path, [hex(x) for x in a]))
        plan.append((s, ch, mv))
    plan = [p for p in plan if p[2]]
    if not plan:
        return 0, ['nothing to move']
    plan.sort(key=lambda p: min(c[0][0] for c in p[2]))
    destabs = os.path.join(ROOT, dest)
    rel = [os.path.relpath(p[0].path, ROOT) for p in plan]
    if dry:
        for s, ch, mv in plan:
            print('  %s: %d of %d chunks' % (os.path.relpath(s.path, ROOT), len(mv), len(ch)))
        return sum(len(p[2]) for p in plan), warn
    # pure rename: one source, all of it, new DEST
    if len(plan) == 1 and len(plan[0][2]) == len(plan[0][1]) and not os.path.exists(destabs):
        os.makedirs(os.path.dirname(destabs), exist_ok=True)
        git('mv', rel[0], dest)
        return len(plan[0][2]), warn
    intr_names = set()
    for s, _, _ in plan:
        for l in s.lines:
            m = INTR.match(l)
            if m:
                intr_names.update(x.strip() for x in m.group(2).split(','))
    pre = []
    moved = []
    seen = {}                                  # (cond key, normalized text) of emitted decl items
    # a prototype (name, parameter list) already emitted under the same or an enclosing
    # condition is dropped: two sources declaring one callee, once extern "C" and once not
    # (or with another spelling of the return type), contradict each other in one TU (C2732)
    protos = {}
    heads_moved = {}                           # addr -> ((name, prototype), cond key) of moved free functions
    for s, ch, mv in plan:
        inside = set()
        for _, a, b in ch:
            inside.update(range(a, b + 1))
        chunk_at = {a: (addrs, a, b) for addrs, a, b in ch}
        mvset = {c[1] for c in mv}
        st = State(intr_names)
        k = 0
        n = len(s.lines)
        while k < n:
            if k in chunk_at:
                addrs, a, b = chunk_at[k]
                if a in mvset:
                    head = []
                    for nm, ents in st.defs.items():
                        for key, txt in ents:
                            head += wrap(txt.split('\n'), key)
                    head += list(st.opts.values())
                    odd = [nm for nm in sorted(intr_names) if st.intr[nm] != default_intr(nm)]
                    head += ['#pragma %s(%s)' % (st.intr[nm], nm) for nm in odd]
                    # names the chunk itself switches (a leading `#pragma intrinsic(memset)` whose
                    # reset in the source belonged to the next function) are set back too
                    touched = set(odd)
                    for l in s.lines[a:b + 1]:
                        mi = INTR.match(l)
                        if mi:
                            touched.update(x.strip() for x in mi.group(2).split(','))
                    tail = ['#undef %s' % d for d in st.defs] + (['#pragma optimize("", on)'] if st.opts else []) \
                        + ['#pragma %s(%s)' % (default_intr(nm), nm) for nm in sorted(touched)]
                    body = wrap(fix_includes(s.lines[a:b + 1], os.path.dirname(s.path), os.path.dirname(destabs)), st.key())
                    moved.append((addrs[0], '\n'.join(head + body + tail)))
                    fh = free_head(s, a, b)
                    if fh:
                        heads_moved[addrs[0]] = (fh, st.key())
                for kk in range(a, b + 1):
                    st.step(s, kk, True)
                k = b + 1
                continue
            st.step(s, k, False)
            k += 1
        # declarations
        consumed = len(mv) == len(ch)
        outside = [k for k in range(n) if k not in inside]
        items = decl_items(s, outside)
        # a source that keeps functions gives the new TU only the unmarked function
        # definitions and prototypes its moved functions need (by name, closed over what is copied); the
        # rest (other functions' helpers, native-only shims) stays with their users
        needed = None
        if not consumed:
            needed = set()
            for _, a, b in mv:
                needed.update(IDENT.findall(' '.join(s.code[a:b + 1])))
            names = []
            for kind, idx, key in items:
                code = ' '.join(s.code[k] for k in idx)
                # only unmarked function definitions are filtered (types, typedefs,
                # prototypes and variables are cheap and may be needed indirectly, as the
                # member types of a class header)
                fdef = kind == 'decl' and '{' in code and '(' in code.split('{', 1)[0] \
                    and not re.match(r'^\s*(class|struct|union|enum|typedef|namespace|extern\s+""\s*\{)', code)
                nm = defined_name(code) if fdef or (kind == 'decl' and proto_of(code)) else None
                if nm and (re.match(r'^[A-Z0-9_]+$', nm) or re.match(r'^\s*[A-Z][A-Z0-9_]*\s*\(', code)
                           or nm.startswith('operator')):
                    nm = None                  # a macro invocation (declares something): keep
                names.append(nm)
            changed = True
            take = set()
            while changed:
                changed = False
                for i, (kind, idx, key) in enumerate(items):
                    if kind != 'decl' or i in take:
                        continue
                    if names[i] is None or names[i] in needed:
                        take.add(i)
                        needed.update(IDENT.findall(' '.join(s.code[k] for k in idx)))
                        changed = True
            # a dropped item keeps its #if/#else/#endif lines so the nesting stays balanced
            items = [it if it[0] != 'decl' or i in take else ('conds', it[1], it[2]) for i, it in enumerate(items)]
        out = ['', '// ---- from %s' % os.path.relpath(s.path, ROOT)]
        movedids = set()
        for _, a, b in mv:
            movedids.update(IDENT.findall(' '.join(s.code[a:b + 1])))
        macros = []
        pintr = set()
        for kind, idx, key in items:
            if kind == 'dir':
                l = s.lines[idx[0]]
                if OPT.match(l):
                    continue
                mi = INTR.match(l)
                if mi:
                    # kept: an inline helper defined after it compiles in that state; reset
                    # to the default at the end of this source's declarations
                    pintr.update(x.strip() for x in mi.group(2).split(','))
                    out.append(l)
                    continue
                m = DEF.match(l)
                if m and m.group(1) not in macros:
                    macros.append(m.group(1))
                # continuation lines of a multi-line macro are their own 'dir' items
                out.append(l)
                continue
            if kind == 'conds':
                out.extend(s.lines[k] for k in idx if COND_OPEN.match(s.code[k]) or COND_ELSE.match(s.code[k])
                           or COND_END.match(s.code[k]))
                continue
            if kind == 'decl':
                pr = proto_of(' '.join(s.code[k] for k in idx))
                if pr and '...' in pr[3]:
                    # two variadic spellings of one callee from different sources make a cast
                    # of its address ambiguous; the first spelling serves both
                    other = [v for (n2, p2), v in protos.items() if n2 == pr[0] and '...' in p2
                             and v[1] != os.path.abspath(s.path) and key[:len(v[0])] == v[0]]
                    if other:
                        continue
                if pr:
                    prev = protos.get((pr[0], pr[3]))
                    if prev and key[:len(prev[0])] == prev[0] and prev[1] != os.path.abspath(s.path):
                        if prev[2] != pr[2]:
                            warn.append('%s: %s(%s) declared returning %s and %s'
                                        % (os.path.relpath(s.path, ROOT), pr[0], ', '.join(pr[3]), prev[2][0], pr[2][0]))
                        else:
                            continue
                    elif not prev:
                        protos[(pr[0], pr[3])] = (key, os.path.abspath(s.path), pr[2])
                if not consumed and has_external_storage(s, idx):
                    warn.append('%s:%d: external definition stays in the source: %s'
                                % (os.path.relpath(s.path, ROOT), idx[0] + 1, s.lines[idx[0]].strip()[:80]))
                    # a one-line variable definition the moved code uses: declare it extern here
                    raw = ' '.join(s.lines[k].split('//')[0].strip() for k in idx if not s.lines[k].lstrip().startswith('//'))
                    mv_ = re.match(r'^(extern\s+"C"\s+)?([^=(;{]*?\b(\w+)(\s*\[[^\]]*\])?)\s*=[^;]*;$', raw)
                    if mv_ and mv_.group(3) in (needed if needed is not None else movedids):
                        out.append('extern %s%s;   // defined in %s' % ('"C" ' if mv_.group(1) else '', mv_.group(2).strip(),
                                                                        os.path.relpath(s.path, ROOT)))
                    out.extend(s.lines[k] for k in idx if COND_OPEN.match(s.code[k]) or COND_ELSE.match(s.code[k])
                               or COND_END.match(s.code[k]))
                    continue
                norm = normalize(s, idx)
                if '#' in norm:
                    norm = None                # holds #if/#else lines: never folded with another
                if norm and (key, norm) in seen:
                    continue
                seen[(key, norm)] = 1
            out.extend(s.lines[k] for k in idx)
        if macros:
            out.append('#undef ' + '\n#undef '.join(macros))
        out += ['#pragma %s(%s)' % (default_intr(nm), nm) for nm in sorted(pintr)]
        pre.extend(fix_includes(out, os.path.dirname(s.path), os.path.dirname(destabs)))
    movedcode = set(IDENT.findall(' '.join(t for _, t in moved)))
    stay = []
    for s, ch, mv in plan:
        mvs = {c[1] for c in mv}
        st = State(set())
        for k in range(len(s.lines)):
            for addrs, a, b in ch:
                if a == k and a not in mvs:
                    fh = free_head(s, a, b)
                    if fh and fh[0] in movedcode:
                        stay += wrap([fh[1] + '   // defined in %s' % os.path.relpath(s.path, ROOT)], st.key())
            st.step(s, k, False)
    if stay:
        pre += ['', '// ---- functions of the source files the moved code calls'] + stay
    moved.sort(key=lambda t: t[0])
    # a free function that address order now places after a function calling it (the source
    # had it earlier) gets a prototype with the declarations
    early = []
    inpre = {}                                 # insert position in pre -> prototype lines
    depth, inb, pdep = 0, False, []
    for l in pre:
        pdep.append(depth)
        c, inb = code_of(l, inb)
        if not c.lstrip().startswith('#'):
            depth += c.count('{') - c.count('}')
    for i, (va, t) in enumerate(moved):
        if va not in heads_moved:
            continue
        (nm, proto), key = heads_moved[va]
        rx = re.compile(r'\b%s\b' % re.escape(nm))
        use = next((k for k, l in enumerate(pre) if rx.search(l)), None)
        if use is not None:
            j = use
            while j > 0 and (pdep[j] > 0 or (pre[j - 1].strip() and not pre[j - 1].rstrip().endswith((';', '}'))
                                             and not pre[j - 1].lstrip().startswith('#'))):
                j -= 1
            inpre.setdefault(j, []).extend(wrap([proto + '   // defined below'], key))
        elif any(rx.search(t2) for _, t2 in moved[:i]):
            early += wrap([proto], key)
    if inpre:
        npre = []
        for k, l in enumerate(pre):
            npre.extend(inpre.get(k, []))
            npre.append(l)
        pre = npre
    if early:
        pre += ['', '// ---- functions defined below that earlier ones call'] + early
    text = []
    if banner:
        text += banner
    pre = c_linkage_fix(pre)
    text += tidy(pre)
    text += ['']
    for _, t in moved:
        text += [t, '']
    dest_was_source = any(os.path.abspath(p[0].path) == os.path.abspath(destabs) for p in plan)
    # rewrite / delete the sources
    for s, ch, mv in plan:
        relp = os.path.relpath(s.path, ROOT)
        if os.path.abspath(s.path) == os.path.abspath(destabs):
            continue
        if len(mv) == len(ch):
            git('rm', '-q', relp)
            continue
        drop = set()
        for _, a, b in mv:
            drop.update(range(a, b + 1))
        restcode = ' '.join(c for k, c in enumerate(s.code) if k not in drop)
        used = set(IDENT.findall(restcode))
        # a moved free function the source still calls gets a prototype where it was
        proto_at = {}
        st = State(set())
        for k in range(len(s.lines)):
            for addrs, a, b in mv:
                if a == k:
                    fh = free_head(s, a, b)
                    if fh and fh[0] in used:
                        proto_at[a] = wrap([fh[1] + '   // moved to %s' % dest], st.key())
            st.step(s, k, k in drop)
        rest = []
        for k, l in enumerate(s.lines):
            if k in proto_at:
                rest.extend(proto_at[k])
            if k not in drop:
                rest.append(l)
        rest = tidy(rest)
        open(s.path, 'w').write('\n'.join(rest))
    os.makedirs(os.path.dirname(destabs), exist_ok=True)
    open(destabs, 'w').write('\n'.join(text).rstrip('\n') + '\n')
    dedupe(destabs)
    if not dest_was_source:
        git('add', '-N', dest)
    if not quiet:
        print('moved %d functions from %d files into %s' % (len(moved), len(plan), dest))
        for w in warn:
            print('  warning:', w)
    return len(moved), warn


# ---------------------------------------------------------------- macro / pragma state, once per file
PRAGMA_STATE = re.compile(r'\s*#\s*pragma\s+(optimize\s*\(|intrinsic\s*\(|function\s*\()')


def _removable_kind(src, k):
    """A preprocessor line that only sets state: #define / #undef (and a define's continuation
    lines), #pragma optimize / intrinsic / function, #if / #else / #endif, or a blank line."""
    s = src.code[k].strip()
    if not src.lines[k].strip():
        return True
    if k > 0 and src.lines[k - 1].rstrip().endswith('\\') and _removable_kind(src, k - 1) \
            and src.code[k - 1].strip():
        return True                            # continuation of a #define
    if not s.startswith('#'):
        return False
    return bool(DEF.match(s) or UNDEF.match(s) or PRAGMA_STATE.match(s) or COND_OPEN.match(s)
                or COND_ELSE.match(s) or COND_END.match(s))


def _snap(st):
    return ({n: sorted(v) for n, v in st.defs.items()}, dict(st.opts), dict(st.intr))


def dedupe_lines(path):
    """The lines of PATH with the macro / pragma restatements around its function chunks reduced
    to the transitions the code needs (structure pass 5): every #define / #undef and #pragma
    optimize / intrinsic / function line at the top level of the function area (from the state
    lines right before the first marked function to the end) is dropped and replayed only where
    the state a function (or other code) saw in the original differs from the state the new
    text has reached: a macro the code names (directly or through another macro's body; every
    macro for code that #includes) is (re)defined or #undef'd before it, the optimize flags and
    the intrinsic / function state of each name are switched where they change. A macro all
    its users agree on is therefore defined once, before its first use."""
    src = Src(path)
    L, n = src.lines, len(src.lines)
    ch = src.chunks()
    if not ch:
        return None
    # State models `optimize("x", on)` as "back to the command line", which is wrong for a flag
    # the command line leaves off (`optimize("s", on)` switches /Os on): leave such files alone
    if any(c.lstrip().startswith('#') and re.match(r'\s*#\s*pragma\s+optimize\s*\(\s*"[a-z]+"\s*,\s*on', l)
           for c, l in zip(src.code, L)):
        return None
    first = ch[0][1]
    while first > 0 and src.pdepth[first] > 0:
        first -= 1                             # the #if that wraps the first chunk
    R = first
    k = first
    while k > 0 and _removable_kind(src, k - 1):
        k -= 1
        if src.pdepth[k] == 0:
            R = k
    names = set()
    for l in L:
        m = INTR.match(l)
        if m:
            names.update(x.strip() for x in m.group(2).split(','))
    orig = State(names)
    for k in range(R):
        orig.step(src, k, False)
    import copy
    cur = copy.deepcopy(orig)
    chunk_at = {a: (b, addrs) for addrs, a, b in ch}
    out = L[:R]

    def stepboth(k):
        orig.step(src, k, False)
        cur.step(src, k, False)

    def transition(lines_idx, code_lines):
        """Emit what makes cur's state equal orig's for code_lines."""
        ids = set()
        for k in code_lines:
            ids.update(IDENT.findall(src.code[k]))
        need, have = orig.defs, cur.defs
        if any(re.match(r'\s*#\s*include\b', src.code[k]) for k in code_lines):
            rel = set(need) | set(have)
        else:
            rel = set()
            todo = [i for i in ids if i in need or i in have]
            while todo:
                nm = todo.pop()
                if nm in rel:
                    continue
                rel.add(nm)
                for key, txt in need.get(nm, []) + have.get(nm, []):
                    for i in IDENT.findall(txt.split(nm, 1)[-1]):
                        if (i in need or i in have) and i not in rel:
                            todo.append(i)
        emit = []
        for nm in sorted(rel):
            nv, cv = sorted(need.get(nm, [])), sorted(have.get(nm, []))
            if nv == cv:
                continue
            if cv:
                emit.append('#undef %s' % nm)
            for key, txt in need.get(nm, []):
                emit += wrap(txt.split('\n'), key)
            if nv:
                have[nm] = list(need[nm])
            else:
                have.pop(nm, None)
        if orig.opts != cur.opts:
            if cur.opts:
                emit.append('#pragma optimize("", on)')
            emit += list(orig.opts.values())
            cur.opts = dict(orig.opts)
        for nm in sorted(names):
            if orig.intr.get(nm) != cur.intr.get(nm):
                emit.append('#pragma %s(%s)' % (orig.intr[nm], nm))
                cur.intr[nm] = orig.intr[nm]
        return emit

    def is_state_line(k):
        return src.pdepth[k] == 0 and src.depth[k] == 0 and bool(PRAGMA_STATE.match(src.code[k]))

    k = R
    while k < n:
        if k in chunk_at and src.pdepth[k] == 0:
            b, _ = chunk_at[k]
            # the state lines above the first code line and below the last one are replayed as
            # transitions; the ones in between stay (the code after them depends on them)
            codel = [j for j in range(k, b + 1) if src.code[j].strip() and not is_state_line(j)]
            c0, c1 = (codel[0], codel[-1]) if codel else (b + 1, b)
            keep = []
            for j in range(k, c0):
                if is_state_line(j):
                    orig.step(src, j, False)
                else:
                    keep.append(j)
            out.extend(transition(None, codel))
            for j in keep:
                out.append(L[j])
            for j in range(c0, c1 + 1):
                out.append(L[j])
                stepboth(j)
            for j in range(c1 + 1, b + 1):
                if is_state_line(j):
                    orig.step(src, j, False)
                else:
                    out.append(L[j])
            k = b + 1
            continue
        if COND_OPEN.match(src.code[k]) and src.pdepth[k] == 0:
            j = k + 1
            while j < n and src.pdepth[j] > 0 and not (COND_END.match(src.code[j]) and src.pdepth[j] == 1):
                j += 1
            j = min(j, n - 1)
            idx = list(range(k, j + 1))
            if all(_removable_kind(src, x) for x in idx):
                for x in idx:
                    orig.step(src, x, False)
                k = j + 1
                continue
            code = [x for x in idx if src.code[x].strip() and not src.code[x].lstrip().startswith('#')
                    or re.match(r'\s*#\s*include\b', src.code[x])]
            out.extend(transition(idx, code))
            for x in idx:
                out.append(L[x])
                stepboth(x)
            k = j + 1
            continue
        if _removable_kind(src, k) and L[k].strip():
            orig.step(src, k, False)
            k += 1
            continue
        if not src.code[k].strip():            # blank or comment
            out.append(L[k])
            k += 1
            continue
        # other code at the top level: one declaration / definition
        j = k
        while j + 1 < n and (src.depth[j + 1] > 0 or (src.code[j].strip() and not src.code[j].rstrip().endswith((';', '}'))
                                                      and not src.is_directive(j) and not src.is_directive(j + 1))):
            j += 1
        idx = list(range(k, j + 1))
        out.extend(transition(idx, [x for x in idx if src.code[x].strip()]))
        for x in idx:
            out.append(L[x])
            stepboth(x)
        k = j + 1
    return tidy(out)


def dedupe(path):
    """Rewrite PATH with dedupe_lines(); True when it changed."""
    new = dedupe_lines(path)
    if new is None:
        return False
    old = open(path, errors='replace').read()
    txt = '\n'.join(new).rstrip('\n') + '\n'
    if txt == old:
        return False
    open(path, 'w').write(txt)
    return True


def files_with_markers_in(lo, hi):
    out = []
    for dp, dn, fn in os.walk(os.path.join(ROOT, 'Source')):
        if '/lifted' in dp or dp.endswith('/host'):
            continue
        for f in fn:
            if not f.endswith('.cpp'):
                continue
            p = os.path.join(dp, f)
            s = Src(p)
            if any(lo <= c[0][0] < hi for c in s.chunks()):
                out.append(os.path.relpath(p, ROOT))
    return sorted(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('args', nargs='*')
    ap.add_argument('--tu')
    ap.add_argument('--dest')
    ap.add_argument('--plan', action='store_true')
    ap.add_argument('--dedupe', action='store_true',
                    help='rewrite the given files with each macro / pragma state stated once where the code needs it')
    ap.add_argument('--keep', default='',
                    help='comma-separated addresses in the range that stay in their current file')
    ap.add_argument('--why', default='placeholder',
                    help='how the name was chosen (FILE / stem / inferred: ... / placeholder), recorded '
                         'in data/source_layout.json and Source/link_order.txt')
    a = ap.parse_args()
    if a.dedupe:
        for f in a.args:
            print('%s: %s' % (f, 'rewritten' if dedupe(os.path.join(ROOT, f)) else 'unchanged'))
        sys.exit(0)
    if a.tu:
        lpath = os.path.join(ROOT, 'data', 'source_layout.json')
        layout = json.load(open(lpath))
        lay = layout[a.tu]
        lo = int(lay['ranges'][0][0], 16)
        hi = int(lay['ranges'][-1][1], 16)
        srcs = files_with_markers_in(lo, hi)
        dest = a.dest
        if not dest:
            sys.exit('--dest needed')
        print('%s %X-%X -> %s from %s' % (a.tu, lo, hi, dest, ', '.join(srcs)))
        cls = ' '.join(['vt:' + v for v in lay.get('vtables', [])] + lay.get('classes', []))
        banner = ['// %s: %s of the original link order (0x%X-0x%X), %s confidence; name: %s.'
                  % (os.path.basename(dest), a.tu, lo, hi, lay['confidence'], a.why),
                  '// Classes: %s%s' % (cls or 'none', ('; ' + lay['about']) if lay.get('about') else ''),
                  '// Assembled by Scripts/tu_move.py from %s; functions in address order'
                  % ', '.join(srcs) + ' (docs/source_layout.md).']
        keep = [int(x, 16) for x in a.keep.split(',') if x]
        if keep:
            banner.append('// Left in their files (boundary not settled by the evidence): %s.'
                          % ', '.join('0x%X' % x for x in keep))
        n, w = move(dest, lo, hi, srcs, banner=banner, dry=a.plan, keep=keep)
        if n and not a.plan:
            lay['path'] = dest
            lay['path_name'] = a.why
            if keep:
                lay['path_left'] = ['0x%X' % x for x in keep]
            open(lpath, 'w').write(json.dumps(layout, indent=1))
    else:
        dest, lo, hi = a.args[0], int(a.args[1], 16), int(a.args[2], 16)
        n, w = move(dest, lo, hi, a.args[3:], dry=a.plan)
    sys.exit(0 if n else 1)


if __name__ == '__main__':
    main()
