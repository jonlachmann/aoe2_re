#!/usr/bin/env python3
"""tu_prune.py: drop TU-local record definitions (class/struct/union/enum bodies) that a file no longer
uses and another file also defines (left behind when structure pass 3 split a file)."""
import os, re, sys, collections
sys.path.insert(0, 'Scripts')
import tu_move as T
REC = re.compile(r'^\s*(?:class|struct|union|enum)\s+(?:__declspec\([^)]*\)\s*)?(\w+)\s*(?::[^{;]*)?\{')
files = []
for dp, dn, fn in os.walk('Source'):
    if '/lifted' in dp or dp.endswith('/host') or '/lib' in dp: continue
    files += [os.path.join(dp, f) for f in fn if f.endswith('.cpp')]
defs = collections.defaultdict(set)
info = {}
for f in files:
    s = T.Src(f); ch = s.chunks(); inside = set()
    for _, a, b in ch: inside.update(range(a, b + 1))
    items = [it for it in T.decl_items(s, [k for k in range(len(s.lines)) if k not in inside]) if it[0] == 'decl']
    recs = []
    for kind, idx, key in items:
        code = ' '.join(s.code[k] for k in idx)
        m = REC.match(code)
        if m and '#' not in code: recs.append((m.group(1), idx)); defs[m.group(1)].add(f)
    info[f] = (s, recs)
total = 0
for f in files:
    s, recs = info[f]
    drop = set()
    changed = True
    while changed:
        changed = False
        kept_code = ' '.join(c for k, c in enumerate(s.code) if k not in drop)
        for name, idx in recs:
            if idx[0] in drop or len(defs[name]) < 2: continue
            own = ' '.join(s.code[k] for k in idx)
            n_all = len(re.findall(r'\b%s\b' % name, kept_code))
            n_own = len(re.findall(r'\b%s\b' % name, own))
            if n_all == n_own:
                # comments directly above belong to it
                a = idx[0]
                while a > 0 and s.lines[a - 1].lstrip().startswith('//') and (a - 1) not in drop: a -= 1
                drop.update(range(a, idx[-1] + 1)); changed = True
    if drop:
        total += 1
        open(f, 'w').write('\n'.join(T.tidy([l for k, l in enumerate(s.lines) if k not in drop])))
print('files pruned', total)
