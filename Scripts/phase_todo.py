#!/usr/bin/env python3
"""Unmarked functions on the phase-5/6 path (start game, match idle), grouped by
class-map owner (or file / region when unowned), hottest group first.
usage: ./venv/bin/python Scripts/phase_todo.py [N_GROUPS=40]
Each entry is ADDR/size; a trailing * means phase 6 only.
Run Scripts/class_map.py + Scripts/decomp_dashboard.py first so data/function_map.json is fresh."""
import json,re,glob,collections,sys
ph=collections.defaultdict(int); phase={}
for l in open('data/call_phases.tsv'):
    p,_,a,n=l.split('\t'); a=int(a,16)
    if p[0] in '56': phase.setdefault(a,p[0]); ph[a]+=int(n)
marked=set()
for f in glob.glob('Source/*/*.cpp')+glob.glob('Source/*/*/*.cpp'):
    if '/lifted/' in f: continue
    for m in re.findall(r'(?:MATCH|WIP|LIBRARY)_FUNC\(0x([0-9A-Fa-f]+)\)',open(f,errors='ignore').read()): marked.add(int(m,16))
fm={int(f['address'],16):f for f in json.load(open('data/function_map.json'))}
g=collections.defaultdict(list)
for a in ph:
    if a in marked or a not in fm or fm[a]['region'] in ('crt','runtime-data') or a>=0x5F8000: continue  # ponytail: CRT/library cut at 0x5F8000
    f=fm[a]; key=f['class'] or ('file:'+f['file'].split('/')[-1][:-4] if f['file'] else 'region:%s:%X'%(f['region'],a>>16))
    g[key].append((a,f['size'],ph[a],phase[a]))
rows=sorted(g.items(),key=lambda kv:-sum(x[2] for x in kv[1]))
print(len(ph),'phase5/6 fns,',sum(len(v) for v in g.values()),'unmarked')
for k,v in rows[:int(sys.argv[1]) if len(sys.argv)>1 else 40]:
    v.sort(key=lambda x:-x[2])
    print('%-30s n=%3d calls=%9d bytes=%6d  %s'%(k,len(v),sum(x[2] for x in v),sum(x[1] for x in v),' '.join('%X/%d%s'%(a,s,'' if p=='5' else '*') for a,s,_,p in v)))
