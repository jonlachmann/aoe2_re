#!/usr/bin/env python3
"""localprobe.py [-n 16] [-j 8] [addr ...]
ra2-decomp's localprobe idea: insert n dead named locals `int lpK = K;` at the top of each
parked WIP body (all parked WIPs of a TU at once), n = 0..N-1, compile the copy and record
the per-function diff count. Prints functions whose count changes, best n first.
Copies go to build/study/lp/<tu>_<n>.cpp (include paths rewritten like mkcopy.py)."""
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
root = os.path.abspath(os.path.dirname(os.path.abspath(__file__)) + '/../../..')
args = sys.argv[1:]
N = int(args[args.index('-n') + 1]) if '-n' in args else 16
J = int(args[args.index('-j') + 1]) if '-j' in args else 8
KIND = args[args.index('-k') + 1] if '-k' in args else 'local'
addrs = [a for a in args if a.startswith('0x')]
parked = json.load(open(root + '/data/parked.json'))
byfile = {}
for a, v in parked.items():
    if v.get('file') and (not addrs or a in addrs):
        byfile.setdefault(v['file'], []).append(a)
os.makedirs(root + '/build/study/lp', exist_ok=True)

def fixinc(text, src):
    mod = os.path.dirname(os.path.relpath(src, 'Source'))
    def fix(m):
        inc = m.group(1)
        if os.path.exists(os.path.join(root, 'Source', mod, inc)):
            return '#include "%s/%s"' % (mod, inc)
        return m.group(0)
    return re.sub(r'#include "([^"]+)"', fix, text)

def pad(n, k):
    if KIND == 'local':
        return ''.join('    int lp%d_%d = %d;\n' % (k, i, i) for i in range(n))
    if KIND == 'uninit':      # declared, never referenced
        return ''.join('    int lp%d_%d;\n' % (k, i) for i in range(n))
    raise SystemExit('kind?')

def variant(f, n):
    L = fixinc(open(os.path.join(root, f)).read(), f).split('\n')
    out = []; want = None; k = 0
    for l in L:
        m = re.search(r'\bWIP_FUNC\(\s*(0x[0-9A-Fa-f]+)\s*\)', l)
        if m and m.group(1).upper().replace('0X', '0x') in byfile[f]:
            want = True
        out.append(l)
        if want and l.startswith('{'):
            out.append(pad(n, k).rstrip('\n')) if n else None
            want = None; k += 1
    name = os.path.splitext(os.path.basename(f))[0]
    p = root + '/build/study/lp/%s_%s%d.cpp' % (name, KIND[0], n)
    open(p, 'w').write('\n'.join(out))
    return p

def run(job):
    f, n = job
    p = variant(f, n)
    r = subprocess.run([root + '/venv/bin/python', root + '/Scripts/match.py', p] +
                       sum([['--func', a] for a in byfile[f]], []),
                       stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, cwd=root)
    res = {}
    for a in byfile[f]:
        h = a[2:].upper()
        for l in r.stdout.splitlines():
            if re.search(r'WIP_FUNC 0x0*%s\b' % h, l, re.I):
                m = re.search(r'(\d+) instructions differ', l)
                res[a] = int(m.group(1)) if m else (0 if 'OK' in l or 'now matching' in l else -1)
    return f, n, res

jobs = [(f, n) for f in byfile for n in range(N)]
table = {}
with ThreadPoolExecutor(J) as ex:
    for f, n, res in ex.map(run, jobs):
        for a, d in res.items():
            table.setdefault(a, {})[n] = d
json.dump(table, open(root + '/build/study/lp/result_%s.json' % KIND, 'w'), indent=0)
for a in sorted(table):
    row = [table[a].get(n, '?') for n in range(N)]
    vals = set(x for x in row if isinstance(x, int) and x >= 0)
    flag = '*' if len(vals) > 1 else ' '
    print(flag, a, ' '.join('%3s' % x for x in row))
