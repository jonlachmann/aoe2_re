#!/usr/bin/env python3
"""Joint search over many spelling choices of ONE function (coordinate descent, pairs, restarts), batched.

  Scripts/search/mkmirror.sh build/mirror/a
  ./venv/bin/python Scripts/search/grid.py build/mirror/a Source/x/y.cpp 0xADDR SPEC.py [--secs 120] [--seed 1] [--masked] [--tu]

SPEC.py is python with T = the function's current text (signature included). It defines either
  G = [[[], [(old, new), ..], ..], ..]   one list per choice; every option is a list of exact replacements (old occurs once)
or
  dim = {name: count} and body(c) -> text  a whole body built from c[name]; return None (or fail an assert) to skip.
Optional: start = {name: value}; PRE(prefix) -> prefix edits the code above the function (default engine only).

--masked  rank by distance with [esp+X] ignored first: use it while the frame size is wrong.
--tu      compile the whole TU per variant (slower): for constructors that cannot be cloned and TU-sensitive functions.
The mirror's source is not changed. The best body goes to <mirror>/build/grid_ADDR.txt. Every option must keep the
logic, and a hit must be re-checked with match.py in the real TU (the default engine compiles clones of the function).
"""
import argparse, os, random, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mv

BAD = (9999, 9999)


def tu_batch(W, f, addr, texts):
    """like mv.batch, but every variant is its own copy of the whole TU"""
    M = mv.setup(W); cat = mv._cat.setdefault(W, M.load_catalog()); va = int(addr, 16)
    p = os.path.join(W, f); S = open(p, encoding='latin-1').read(); end = mv.func_text(S, addr)[1]
    s = end - len(mv.func_text(S, addr)[2]); od = os.path.join(W, 'build', 'mv'); os.makedirs(od, exist_ok=True)
    fs = [os.path.join(os.path.dirname(p), 'mv_%d_%d.cpp' % (os.getpid(), k)) for k in range(len(texts))]
    objs = [os.path.join(od, os.path.basename(x)[:-4] + '.obj') for x in fs]; res = []
    try:
        for x, t in zip(fs, texts): open(x, 'w', encoding='latin-1').write(S[:s] + t + S[end:])
        M.compile_tus(fs, out_dir=od, tu_dir=os.path.dirname(f), quiet=True)
        for o in objs:
            full = M.read_coff_full(o) if os.path.exists(o) else {}
            sym = M.find_symbol(full, va) if full else None
            if sym not in full: res.append(None); continue
            code, mk, rels = full[sym]; same, nd, size, _, _ = M.analyze(code, mk, va, cat)
            bk = None if same else M.blk_of(va, size, code, mk, rels); h = '%s#%s' % (addr, hash(bytes(code)))
            mv.LAST[h] = (code, mk, size); res.append((0 if same else bk['blk'] if bk else 999, nd, same, h))
    finally:
        for x in fs + objs:
            if os.path.exists(x): os.remove(x)
    return res


def edits(T, G, c):
    for i, g in enumerate(G):
        for old, new in g[c[i]]:
            if T.count(old) != 1: return None
            T = T.replace(old, new)
    return T


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for a in ('mirror', 'file', 'addr', 'spec'): ap.add_argument(a)
    ap.add_argument('--secs', type=float, default=120); ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--masked', action='store_true'); ap.add_argument('--tu', action='store_true')
    a = ap.parse_args(); random.seed(a.seed); W = os.path.abspath(a.mirror)
    g = {'T': mv.func_text(open(os.path.join(W, a.file), encoding='latin-1').read(), a.addr)[2], '__file__': a.spec}
    exec(compile(open(a.spec).read(), a.spec, 'exec'), g)
    if 'G' in g: dim = {i: len(o) for i, o in enumerate(g['G'])}; body = lambda c: edits(g['T'], g['G'], c)
    else: dim, body = g['dim'], g['body']
    if a.tu and 'PRE' in g: ap.error('PRE does not work with --tu')
    chunk = 16 if a.tu else 50; seen = {}; t0 = time.time(); left = lambda: time.time() - t0 < a.secs

    def text(c):
        try: return body(c)
        except AssertionError: return None

    def score(cs):
        ts = [text(c) for c in cs]; new = list(dict.fromkeys(t for t in ts if t and t not in seen))
        if new:
            rs = tu_batch(W, a.file, a.addr, new) if a.tu else mv.batch(W, a.file, a.addr, new, g.get('PRE'), show_err=False)
            for t, r in zip(new, rs):
                seen[t] = BAD if not r else (0, 0) if r[2] else (mv.masked(W, a.addr, r[3]), r[0]) if a.masked else r[:2]
        return [seen[t] if t else BAD for t in ts]

    start = {k: g.get('start', {}).get(k, 0) for k in dim}; best = score([start])[0]; bc = cur = start
    print('start', best, flush=True); singles = True
    if best == BAD: sys.exit('the start body does not compile here (try --tu)')
    while left() and best != (0, 0):
        b = score([cur])[0]; improved = True
        while improved and left():
            improved = False
            n = [cur | {k: v} for k in dim for v in range(dim[k]) if v != cur[k]]
            if singles:                      # report options that never compile: usually a typo in the spec
                for c, r in zip(n, score(n)):
                    if r == BAD: print('  no code:', {k: v for k, v in c.items() if v != cur[k]}, flush=True)
                singles = False
            n += [cur | {k: random.randrange(dim[k]) for k in random.sample(list(dim), min(2, len(dim)))} for _ in range(len(n))]
            random.shuffle(n)
            for i in range(0, len(n), chunk):
                r = score(n[i:i + chunk]); m = min(r)
                if m < b: b, cur, improved = m, n[i:i + chunk][r.index(m)], True; break
                if not left(): break
        if b < best:
            best, bc = b, cur; print('%5.0fs' % (time.time() - t0), best, {k: v for k, v in bc.items() if v}, flush=True)
            open(os.path.join(W, 'build', 'grid_%s.txt' % a.addr), 'w', encoding='latin-1').write(text(bc))
        p = random.choice((.05, .15, .3)); cur = {k: random.randrange(v) if random.random() < p else bc[k] for k, v in dim.items()}
    print('END', best, 'distinct bodies', len(seen), 'no code', sum(v == BAD for v in seen.values()))


if __name__ == '__main__':
    main()
