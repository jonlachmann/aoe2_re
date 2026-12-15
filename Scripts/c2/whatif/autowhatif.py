#!/usr/bin/env python3
"""autowhatif.py [-j 8] [-r 10] copy.cpp 0xADDR [copy.cpp 0xADDR ...]
For each function: read the colour order (Scripts/c2/ralog.sh), then for every named live range in the
top R rows force its priority (raforce.py) just above / just below every other row's priority, compile,
and report which single re-orderings make the function match (or lower its diff). A hit means the WIP is a
pure colour-order problem: find the source lever that moves that range's priority by the shown amount."""
import os, re, shutil, subprocess, sys, json
from concurrent.futures import ThreadPoolExecutor
root = os.path.abspath(os.path.dirname(os.path.abspath(__file__)) + '/../../..')
py = root + '/venv/bin/python'
a = sys.argv[1:]
J = int(a[a.index('-j') + 1]) if '-j' in a else 8
B = a[a.index('-b') + 1].split(',') if '-b' in a else []   # fixed extra NAME=PRIO specs (second-order search)
R = int(a[a.index('-r') + 1]) if '-r' in a else 10
a = [x for i, x in enumerate(a) if not (x in ('-j', '-r', '-b') or (i and a[i - 1] in ('-j', '-r', '-b')))]
pairs = list(zip(a[::2], a[1::2]))
row = re.compile(r'^\s+(\d+)\s+prio=(-?\d+)\s+tie=(-?\d+).*?->\s+(\w+)\s+.*?\s(\S+) \((local|param)')

def diff(cpp, addr, env=None):
    p = subprocess.run([py, root + '/Scripts/match.py', cpp, '--func', addr], stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, cwd=root, env=env)
    for l in p.stdout.splitlines():
        if addr[2:].upper() in l.upper() and 'WIP_FUNC' in l:
            m = re.search(r'(\d+) instructions differ', l)
            return int(m.group(1)) if m else 0
    return -1

def prep(pa):
    cpp, addr = pa
    tag = os.path.splitext(os.path.basename(cpp))[0] + '_' + addr[2:]
    out = subprocess.run([root + '/Scripts/c2/ralog.sh', cpp, addr], stdin=subprocess.DEVNULL, capture_output=True,
                         text=True, cwd=root, env=dict(os.environ, C2_OUT=root + '/build/study/c2out/aw_' + tag)).stdout
    rows = []
    for l in out.splitlines():
        m = row.match(l)
        if m: rows.append((int(m.group(2)), m.group(5)))
        elif re.match(r'^\s+\d+\s+prio=', l):
            rows.append((int(re.search(r'prio=(-?\d+)', l).group(1)), None))
    rows = rows[:R]
    base = diff(cpp, addr)
    fixed = set(b.split('=')[0].strip('_$') for b in B)
    jobs = set()
    for n in set(n for _, n in rows if n and n not in fixed):
        mine = set(p for p, nn in rows if nn == n)
        for p, nn in rows:
            if nn == n: continue
            for v in (p + 1, p - 1):
                if v not in mine: jobs.add((cpp, addr, tag, n, v))
    return cpp, addr, base, rows, sorted(jobs)

def run(job):
    cpp, addr, tag, n, v = job
    k = '%s_%s_%d' % (tag, re.sub(r'\W', '', n), v + 100000)
    tree = root + '/build/study/force/aw_' + k
    spec = (n if n.startswith('$') else '_' + n + '$') + '=%d' % v
    subprocess.run([py, root + '/Scripts/c2/whatif/raforce.py', tree, spec] + B, capture_output=True)
    dst = root + '/build/study/aw/%s.cpp' % k
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    shutil.copy(cpp, dst)
    d = diff(dst, addr, dict(os.environ, VC6_ROOT=tree))
    shutil.rmtree(tree, ignore_errors=True); os.remove(dst)
    return addr, n, v, d

with ThreadPoolExecutor(J) as ex:
    preps = list(ex.map(prep, pairs))
alljobs = [j for p in preps for j in p[4]]
with ThreadPoolExecutor(J) as ex:
    res = list(ex.map(run, alljobs))
for cpp, addr, base, rows, _ in preps:
    rr = sorted([r for r in res if r[0] == addr], key=lambda r: r[3] if r[3] >= 0 else 1e9)
    hits = [r for r in rr if r[3] == 0]
    print('== %s %s base=%d rows=%s' % (cpp, addr, base, ' '.join('%s:%d' % (n or '?', p) for p, n in rows)))
    for _, n, v, d in (hits or rr[:2]):
        print('   %-10s prio->%-5d diff=%d%s' % (n, v, d, '  MATCH' if d == 0 else ''))
