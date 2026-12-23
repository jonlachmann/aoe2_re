#!/usr/bin/env python3
"""Compare the native layouts of classes that set the same vtable.

A constructor or destructor often lives on its own class with its own field list. If a field sits at
another offset natively, the constructor initialises the wrong place. Element types that only share the
file with the real class also show up: judge each line. Known harmless: 61D890 S9CArray, 62094C, 622D6C,
623318, 62AA3C (RGE_Task), 62B024.
"""
import sys,re,glob,collections
sys.path.insert(0, 'Scripts')
import view_pads as V
from concurrent.futures import ThreadPoolExecutor
# classes sharing a vtable: SET_VTABLE(this, X) in a ctor/dtor of class C, and headers "// vtable 0xX (was ..)" before class
vt=collections.defaultdict(set)
files=[p for e in('cpp','hpp') for p in glob.glob('Source/**/*.'+e,recursive=True) if not re.search('/(lifted|host|platform|crt)/',p)]
for p in files:
    s=open(p,encoding='latin1').read(); cur=None
    for m in re.finditer(r'^[\w:<>*& ]*?(\w+)::~?\w+\([^;{]*\)[^;{]*\{|SET_VTABLE\(this, ([0-9A-F]{6})\)|vtable 0x([0-9A-F]{6})[^\n]*\n(?:\s*//[^\n]*\n)*\s*(?:class|struct) (\w+)',s,re.M):
        if m[1]: cur=m[1]
        elif m[2] and cur: vt[m[2]].add(cur)
        elif m[3]: vt[m[3]].add(m[4])
import json,struct
import check_args as CA
o=CA.Original(); own=collections.defaultdict(set)
for c in json.load(open('data/class_map.json')):
    if c['kind']=='vtable':
        for a in struct.unpack('<%dI'%c['slots'],o.read(int(c['vtable'],16),4*c['slots'])): own[a].add(c['vtable'][2:].upper())
for p in files:
    s=open(p,encoding='latin1').read()
    for m in re.finditer(r'^(?:MATCH|WIP)_FUNC\(0x([0-9A-F]+)\)\n[^\n]*?(\w+)::~?\w+\(',s,re.M):
        t=own.get(int(m[1],16),())
        if len(t)==1: vt[next(iter(t))].add(m[2])
want={c for v in vt.values() for c in v}
rec={}
def tu(p): return V.tu(p)[1]
with ThreadPoolExecutor(8) as ex:
    for r in ex.map(tu,[p for p in files if p.endswith('.cpp')]):
        for c in want&r.keys(): rec.setdefault(c,r[c])
n=0
for v,cs in sorted(vt.items()):
    cs=[c for c in cs if c in rec]
    if len(cs)<2: continue
    at=collections.defaultdict(lambda: collections.defaultdict(list))
    for c in cs:
        for f in rec[c][0]:
            o32,o64,t,name=f[0],f[1],f[2],f[3]
            if not V.PADN.match(str(name)) : at[o32][o64].append(c+'.'+str(name))
    bad=[(o,d) for o,d in sorted(at.items()) if len(d)>1]
    if bad:
        n+=1; o,d=bad[0]
        print('%s: %d fields differ, first +0x%X: %s'%(v,len(bad),o,'; '.join('%d %s'%(k,','.join(x)) for k,x in d.items())))
print(n,'tables of',len(vt))
