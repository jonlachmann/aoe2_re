"""mv.py: many variants of ONE function per compile (each as a member of its own derived view struct).
W = a mirror made by mkmirror.sh. Constructors are cloned with their class; one that cannot be cloned needs grid.py --tu.
batch(W, file, addr, [body_text,...]) -> [(blk, nd, same, code) or None]; body_text = full function definition text (head+body).
func_text(src, addr) -> (start, end, text) of the definition."""
import sys, os, re, functools, tempfile, hashlib
def setup(W):
    sys.path.insert(0, os.path.join(W, 'Scripts')); import match
    match.original = functools.lru_cache(None)(match.original); return match
def mpar(t, i):
    d = 0; k = i; n = len(t)
    while k < n:
        c = t[k]
        if t.startswith('//', k): k = t.index('\n', k)
        elif t.startswith('/*', k): k = t.index('*/', k) + 1
        elif c in '"\'':
            k += 1
            while t[k] != c: k += 2 if t[k] == '\\' else 1
        elif c == '{': d += 1
        elif c == '}':
            d -= 1
            if d == 0: return k
        k += 1
    raise ValueError
def func_text(S, addr):
    m = re.search(r'(WIP|MATCH)_FUNC\(%s\)[^\n]*\n' % addr, S, re.I)
    b = S.index('{', m.end()); return m.start(), mpar(S, b) + 1, S[m.end():mpar(S, b) + 1]
def split_head(txt):
    b = txt.index('{'); head = txt[:b]; body = txt[b:]
    m = re.match(r'(?s)(.*?)\b(?:(\w+)\s*::\s*)?(~?\w+)\s*(\(.*)$', head)
    return m.group(1), m.group(2), m.group(3), m.group(4), body
def cut_prefix(S, start):
    P = S[:start]; d = 0
    for l in P.splitlines():
        if re.match(r'\s*#\s*if', l): d += 1
        elif re.match(r'\s*#\s*endif', l): d -= 1
    return P, d
_cat = {}; LAST = {}
def batch(W, f, addr, texts, prefix_edit=None, show_err=True, pre=None):
    M = setup(W); cat = _cat.setdefault(W, M.load_catalog()); va = int(addr, 16)
    S0 = open(os.path.join(W, f), encoding='latin-1').read(); st, en, _ = func_text(S0, addr)
    P, depth = cut_prefix(S0, st)
    if prefix_edit: P = prefix_edit(P)
    out = P
    for k, t in enumerate(texts):
        cd = None
        if isinstance(t, tuple): cd, t = t          # (class definition text, function text)
        mc = re.match(r'(?s)((?:\s*#[^\n]*\n)*)\s*(\w+)\s*::\s*(~?\w+)\s*\(', t)
        if mc and mc.group(2) == mc.group(3).lstrip('~'):          # constructor: clone the class
            c = mc.group(2)
            if cd is None:
                m = re.search(r'(?m)^(?:class|struct) %s\b[^;{]*\{' % c, P); cd = P[m.start():mpar(P, m.end() - 1) + 1] + ';'
            out += '\n' + re.sub(r'\b%s\b' % c, 'MVC%d_' % k, cd) + '\n' + mc.group(1) + re.sub(r'\b%s\b' % c, 'MVC%d_' % k, t[mc.end(1):]) + '\n'
            continue
        ret, cls, name, par, body = split_head(t)
        sp = re.sub(r'\s*:[^:].*$', '', par, flags=re.S)
        if pre: out += '\n' + pre(k)
        if cls: out += '\nstruct VV%d_ : %s { %s mvfn%d_%s; };\n%s VV%d_::mvfn%d_%s\n%s\n' % (k, cls, ret.strip(), k, re.sub(r'=\s*[^,)]+', '', sp).strip(), ret.strip(), k, k, par.strip(), body)
        else: out += '\n%s mvfn%d_%s\n%s\n' % (ret.strip(), k, par.strip(), body)
    out += '\n#endif' * depth + '\n'
    d = os.path.dirname(os.path.join(W, f)); n = 'mv_%d' % os.getpid(); src = os.path.join(d, n + '.cpp')
    od = os.path.join(W, 'build', 'mv'); os.makedirs(od, exist_ok=True)
    open(src, 'w', encoding='latin-1').write(out)
    import io, contextlib
    try:
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf): M.compile_tus([src], out_dir=od, tu_dir=os.path.dirname(f))
        errs = [l for l in buf.getvalue().splitlines() if 'error' in l]
        obj = os.path.join(od, n + '.obj')
        if not os.path.exists(obj):
            # drop the failing variants and retry
            lines = out.split('\n'); bad = set()
            starts = {}
            for i, l in enumerate(lines):
                m = re.match(r'struct VV(\d+)_', l) or re.match(r'.*\bmvfn(\d+)_\(', l)
                if m: starts.setdefault(int(m.group(1)), i + 1)
            for e in errs:
                m = re.search(r'\((\d+)\) :', e)
                if m:
                    ln = int(m.group(1)); c = [k for k, s in starts.items() if s <= ln]
                    if c: bad.add(max(c))
            if show_err: print('ERR', len(bad), errs[:3])
            if not bad or len(bad) == len(texts): return [None] * len(texts)
            good = [k for k in range(len(texts)) if k not in bad]
            r = batch(W, f, addr, [texts[k] for k in good], prefix_edit, show_err, pre)
            res = [None] * len(texts)
            for k, x in zip(good, r): res[k] = x
            return res
        full = M.read_coff_full(obj)
    finally:
        for x in (src, os.path.join(od, n + '.obj')):
            if os.path.exists(x): os.remove(x)
    res = [None] * len(texts); memo = {}
    for nme, (code, masked, rels) in full.items():
        m = re.match(r'\?mvfn(\d+)_@', nme) or re.match(r'\?\?[01]MVC(\d+)_@@', nme)
        if not m: continue
        h = hashlib.md5(bytes(0 if i in masked else c for i, c in enumerate(code))).hexdigest()
        if h not in memo:
            same, nd, size, n_, body = M.analyze(code, masked, va, cat)
            bk = None if same else M.blk_of(va, size, code, masked, rels)
            LAST[h] = (code, masked, size)
            memo[h] = (0 if same else bk['blk'] if bk else 999, nd, same, h)
        res[int(m.group(1))] = memo[h]
    return res
def masked(W, addr, h):
    import difflib
    M = setup(W); code, mk, size = LAST[h]; va = int(addr, 16)
    if h in _mk: return _mk[h]
    body = M.analyze(code, mk, va, _cat[W])[4]
    def N(L): return [re.sub(r'(?<=esp \+ )(<reloc>|0x[0-9a-f]+)', 'N', re.sub(r'^(call|j\w+) .*', r'\1', re.sub(r'0x[56][0-9a-f]{5}\b|<reloc>', 'G', t))) for _, t in L]
    k = ('o', va, size)
    A = N(M.asm_lines(M.original(va, max(size, len(code)))[:size], 0, set())); B = N(M.asm_lines(body, 0, mk))
    A=[x.replace('[G]','[R]') for x in A]; B=[x.replace('[G]','[R]') for x in B]
    r = sum(max(b - a, d - c) for t, a, b, c, d in difflib.SequenceMatcher(None, A, B, False).get_opcodes() if t != 'equal')
    _mk[h] = r; return r
_mk = {}
def show(W, addr, h):
    import difflib
    M = setup(W); code, masked, size = LAST[h]; va = int(addr, 16)
    _, _, _, _, body = M.analyze(code, masked, va, _cat[W])
    a = M.asm_lines(M.original(va, max(size, len(code)))[:size], 0, masked); b = M.asm_lines(body, 0, masked)
    A = [t for _, t in a]; B = [t for _, t in b]
    if 'J' not in os.environ: A = [re.sub(r'^(j\w+) .*', r'\1 L', t) for t in A]; B = [re.sub(r'^(j\w+) .*', r'\1 L', t) for t in B]
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(a=A, b=B, autojunk=False).get_opcodes():
        if tag == 'equal':
            r = list(range(i1, i2)); c = int(os.environ.get('C', '2'))
            for k in (r if len(r) <= 2 * c else r[:c] + [None] + r[-c:]):
                print('      ..' if k is None else '      %04x %-46s %04x %s' % (a[k][0], a[k][1], b[k - i1 + j1][0], b[k - i1 + j1][1]))
        else:
            for k in range(max(i2 - i1, j2 - j1)):
                l = '%04x %s' % a[i1 + k] if i1 + k < i2 else ''; r = '%04x %s' % b[j1 + k] if j1 + k < j2 else ''
                print('    ! %-51s %s' % (l, r))
if __name__ == '__main__':
    W, f, a = sys.argv[1:4]; S = open(os.path.join(W, f), encoding='latin-1').read()
    print(batch(W, f, a, [func_text(S, a)[2]] * 3))
