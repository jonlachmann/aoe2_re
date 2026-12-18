#!/usr/bin/env python3
# Original-frame slot map (slot-layout wave 2026-12-18): walks the target function, tracks push depth, and lists
# the instructions that touch each frame offset, to set beside c2.py slotlog. See docs/matching.md slot-layout lessons.
# usage: espmap.py ADDR SIZE NPUSH  -> per original frame offset: refs & lines (frame offset = esp-relative minus depth minus callee-saved pushes)
import os, sys, pefile, capstone, re, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXE = os.path.abspath(os.environ.get("AOE_BIN") or os.path.join(ROOT, "reference", "AOE2.EXE"))
pe=pefile.PE(EXE); img=pe.get_memory_mapped_image(); base=pe.OPTIONAL_HEADER.ImageBase
addr=int(sys.argv[1],16); size=int(sys.argv[2],0)
md=capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
ins=list(md.disasm(img[addr-base:addr-base+size], addr))
def retn(t):
    for i in md.disasm(img[t-base:t-base+0x4000], t):
        if i.mnemonic=='ret': return int(i.op_str,0) if i.op_str else 0
    return 0
targets=set()
for i in ins:
    if i.mnemonic.startswith('j') and i.op_str.startswith('0x'): targets.add(int(i.op_str,16))
depth=0; saved=0; frame=None; out=collections.defaultdict(list)
for k,i in enumerate(ins):
    if i.address in targets and frame is not None: depth=0
    m=i.mnemonic; o=i.op_str
    if m=='sub' and o.startswith('esp,') and frame is None: frame=int(o.split(',')[1],0); continue
    for mm in re.finditer(r'\[esp \+ (0x[0-9a-f]+|\d+)\]|\[esp\]', o):
        off=int(mm.group(1),0) if mm.group(1) else 0
        fo=off-depth-saved*4
        out[fo].append('%x %s %s'%(i.address,m,o))
    if m=='push':
        if frame is None or (saved<4 and o in('ebx','ebp','esi','edi') and depth==0 and k<12): saved+=1
        else: depth+=4
    elif m=='pop': depth-=4 if depth>0 else 0
    elif m=='add' and o.startswith('esp,'): depth-=int(o.split(',')[1],0)
    elif m=='call':
        nxt=ins[k+1] if k+1<len(ins) else None
        if nxt and nxt.mnemonic=='add' and nxt.op_str.startswith('esp,'): pass
        elif o.startswith('0x'): depth-=retn(int(o,16))
        else: depth=0
    elif m in('ret','jmp'): pass
for fo in sorted(out):
    print('%5s n=%-3d %s'%(hex(fo),len(out[fo]),' | '.join(out[fo][:4])))
