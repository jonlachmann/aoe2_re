#!/usr/bin/env python3
"""cjwhatif.py <variant> 0xADDR...: diff each parked function (its aw_ copy) under stock and under a
build/c2/<variant> tree (e.g. cjrev = every cross-jump candidate list reversed). Copies are made per run."""
import json, os, re, shutil, subprocess, sys
root = os.path.abspath(os.path.dirname(os.path.abspath(__file__)) + '/../../..')
d = json.load(open(root + '/data/parked.json'))
var = sys.argv[1]
def diff(cpp, addr, env=None):
    p = subprocess.run([root + '/venv/bin/python', root + '/Scripts/match.py', cpp, '--func', addr], stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, cwd=root, env=env)
    for l in p.stdout.splitlines():
        if addr[2:].upper() in l.upper() and 'WIP_FUNC' in l:
            m = re.search(r'(\d+) instructions differ', l)
            return int(m.group(1)) if m else 0
    return -1
for a in sys.argv[2:]:
    src = root + '/build/study/aw_%s.cpp' % os.path.splitext(os.path.basename(d[a]['file']))[0]
    dst = root + '/build/study/cj_%s_%s.cpp' % (var, a[2:])
    shutil.copy(src, dst)
    print(a, 'stock', diff(src, a), var, diff(dst, a, dict(os.environ, VC6_ROOT=root + '/build/c2/' + var)))
    os.remove(dst)
