#!/usr/bin/env python3
"""Does the port compute the same floats as the original? Bit for bit, function by function.

Runs the exe's own x87 code and the port's version (compiled for 32-bit x86 with SSE2, whose
double arithmetic rounds as arm64's and x64's does) under unicorn on the same memory and
arguments, for every matched leaf function that computes floats, and compares results and
memory. Lockstep multiplayer needs this to hold (docs/sdl3_port_plan.md, D4).

    fp_compare.py [double|source]     how float expressions are evaluated (default double)

Needs build/matched/*.ll (Scripts/build_matched.sh) and the user's exe. Inputs are random and
partly absurd, so a few differences are out-of-range float-to-int conversions.
"""
import collections, glob, multiprocessing, os, random, re, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

import pefile
from unicorn import *
from unicorn.x86_const import *

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
sys.path.insert(0, "Scripts")
import native_bind as nb

mode = sys.argv[1] if len(sys.argv) > 1 else "double"
SDK = subprocess.run(["xcrun", "--show-sdk-path"], capture_output=True, text=True).stdout.strip()
TMP = tempfile.TemporaryDirectory()
S = TMP.name


def leaves():
    """functions that compute floats from their arguments alone: no calls, constants only"""
    out = []
    for p in glob.glob('build/matched/Source_*.ll'):
        txt=open(p).read()
        if 'fmul' not in txt and 'fadd' not in txt: continue
        sig,_=nb.read_ll(p)
        for m in re.finditer(r'^define [^\n]*@"?([\w.$]+)"?\([^\n]*\{\n(.*?)^\}',txt,re.S|re.M):
            n,body=m.groups(); g=sig.get(n)
            if not g or not g[0] or g[3] or not re.search(r'= f(add|sub|mul|div) ',body): continue
            if re.search(r'\bcall\b(?!.*@llvm\.(lifetime|memcpy|fabs|dbg))',body) or 'inttoptr' in body: continue
            if any(a[0] not in('ptr','float','i32','i16','i8','double') for a in g[2]) or g[1][0] not in('void','float','double','i32','i8','i1','i16'): continue
            a=re.findall(r'_([0-9A-F]{6})(?=[A-Z])',n)
            gl=set(re.findall(r'@"?(g_\w+)',body))
            if a and all(re.search(r'g_(flt|dbl)_',x) for x in gl): out.append((n,int(a[-1],16),g[1][0],[x[0] for x in g[2]],p))
    return out


fns=leaves()
tus=sorted({f[4] for f in fns}); names=open('build/matched/tus.txt').read().split(); src={n.replace('/','_')[:-4]:n for n in names}
def comp(p):
    k=os.path.basename(p)[:-3]; o='%s/%s.%s.o'%(S,k,mode)
    r=subprocess.run(['clang++','-target','i386-linux-gnu','-x','c++','-std=c++98','-w','-O2','-msse2','-mfpmath=sse','-ffp-eval-method='+mode,'-fno-strict-aliasing','-fwrapv','-ffp-contract=off','-DMATCHED_NATIVE','-D__APPLE__','-D__MACH__','-fms-extensions','-fno-stack-protector','-fno-pic','-fno-vectorize','-fno-slp-vectorize','-include','stdlib.h','-nostdinc++','-isystem',SDK+'/usr/include']+['-ISource'+d for d in ('','/ui','/game','/gfx','/sim','/app','/crt','/engine-late','/host','/lifted')]+['-c',src[k],'-o',o],capture_output=True,text=True)
    return p,(o if r.returncode==0 else None),r.stderr[:300]
with ThreadPoolExecutor(4) as ex: objs={p:(o,e) for p,o,e in ex.map(comp,tus)}
bad=[(p,e) for p,(o,e) in objs.items() if not o]; print('compiled',len(objs)-len(bad),'of',len(objs)); [print(e.split('\n')[0]) for p,e in bad[:3]]
pe=pefile.PE(os.environ.get('AOE_BIN') or 'reference/AOE2.EXE', fast_load=True); img=bytearray(0x400000)
for s in pe.sections:
    d=s.get_data(); d=d[:s.Misc_VirtualSize]; img[s.VirtualAddress:s.VirtualAddress+len(d)]=d
def elf(o,base):
    b=open(o,'rb').read(); shoff=struct.unpack_from('<I',b,32)[0]; n=struct.unpack_from('<H',b,48)[0]
    sh=[struct.unpack_from('<10I',b,shoff+i*40) for i in range(n)]; at={};pos=base;mem=bytearray()
    for i,s in enumerate(sh):
        if s[2]&2:
            a=max(s[8],16); pos=(pos+a-1)//a*a; at[i]=pos; mem.extend(b'\0'*(pos-base-len(mem))); mem.extend(b[s[4]:s[4]+s[5]] if s[1]!=8 else b'\0'*s[5]); pos+=s[5]
    st=next(s for s in sh if s[1]==2); strs=sh[st[6]]; syms=[];byname={}
    for k in range(st[5]//16):
        nm,v,sz,info,_,shn=struct.unpack_from('<IIIBBH',b,st[4]+k*16); e=b.index(b'\0',strs[4]+nm); nme=b[strs[4]+nm:e].decode()
        m=re.search(r'_([0-9a-fA-F]{6})$',nme); a=at[shn]+v if shn in at else (int(m.group(1),16) if m and nme.startswith('g_') else None); syms.append(a)
        if shn in at: byname[nme]=a
    for s in sh:
        if s[1]==9 and s[7] in at:
            for k in range(s[5]//8):
                off,inf=struct.unpack_from('<II',b,s[4]+k*8); t=inf&255; v=syms[inf>>8]; p=at[s[7]]+off
                if v is None: v=0x7f000000
                x=struct.unpack_from('<I',mem,p-base)[0]; struct.pack_into('<I',mem,p-base,(x+v-(p if t in(2,4) else 0))&0xffffffff)
    return bytes(mem),byname
BUF,STK,RET,OB=0x20000000,0x30000000,0x40000000,0x50000000
NB=9;BS=0x3000
def machine():
    u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(0x400000,0x400000); u.mem_write(0x400000,bytes(img)); u.mem_map(BUF,0x100000); u.mem_map(STK,0x100000); u.mem_map(RET,0x1000); u.mem_map(OB,0x800000); u.reg_write(UC_X86_REG_CR4,u.reg_read(UC_X86_REG_CR4)|0x600); return u
u=None
def run(ea,args,mem,this,ret):
    u.mem_write(BUF,mem); esp=STK+0x80000; a=args[1:] if this else args
    u.mem_write(esp,struct.pack('<I',RET)+b''.join(a)); u.reg_write(UC_X86_REG_ESP,esp); u.reg_write(UC_X86_REG_EBP,0)
    if this: u.reg_write(UC_X86_REG_ECX,struct.unpack('<I',args[0])[0])
    u.reg_write(UC_X86_REG_FPCW,0x27f); u.reg_write(UC_X86_REG_FPSW,0); u.reg_write(UC_X86_REG_FPTAG,0xffff); u.reg_write(UC_X86_REG_EAX,0)
    try: u.emu_start(ea,RET,count=200000)
    except UcError as e: return None
    if u.reg_read(UC_X86_REG_EIP)!=RET: return None
    r=None
    if ret in('float','double'):
        m,e=u.reg_read(UC_X86_REG_FP0); s=-1 if e&0x8000 else 1; e&=0x7fff
        try: r=s*m*2.0**(e-16383-63) if e!=0x7fff else 'nan'
        except OverflowError: r='big'
        if ret=='float' and not isinstance(r,str):
            try: r=struct.pack('<f',r)
            except OverflowError: r='big'
    elif ret!='void': r=u.reg_read(UC_X86_REG_EAX)&{'i1':0xff,'i8':0xff,'i16':0xffff,'i32':0xffffffff}[ret]
    return r,bytes(u.mem_read(BUF,NB*BS))
def image(rng, pointers):
    """argument memory: floats, small ints, and every other time pointers back into it"""
    mem=bytearray()
    for i in range(NB*BS//4):
        k=rng.random(); mem+=struct.pack('<f',rng.uniform(0.05,200)) if k<.5 else struct.pack('<i',rng.randint(0,60)) if k<.85 else struct.pack('<I',BUF+rng.randrange(NB)*BS) if pointers else struct.pack('<f',rng.uniform(0,1))
    return bytes(mem)

CASES=400
def check(job):
    """all functions of one object file, in its own process"""
    global u
    u=machine()   # a fresh one: unicorn keeps translations of code that was overwritten
    o,fs=job; code,by=elf(o,OB); u.mem_write(OB,code); rng=random.Random(3); out=[]
    for n,va,ret,args,p in fs:
        if n not in by: out.append((n,va,0,0)); continue
        this=n.startswith('_ZN'); ran=diff=0
        for it in range(CASES):
            mem=images[it]; ab=[];bi=0
            for a in args:
                if a=='ptr': ab.append(struct.pack('<I',BUF+bi*BS)); bi=(bi+1)%NB
                elif a=='float': ab.append(struct.pack('<f',rng.choice([rng.uniform(0,3),rng.uniform(0,250),float(rng.randint(0,50))])))
                elif a=='double': ab.append(struct.pack('<d',rng.uniform(0,100)))
                else: ab.append(struct.pack('<i',rng.randint(0,12)))
            x=run(va,ab,mem,this,ret)
            y=run(by[n],ab,mem,False,ret) if x is not None else None   # the port's `this` is on the stack
            if y is not None: ran+=1; diff+=x!=y
        out.append((n,va,ran,diff))
    return out

if __name__=='__main__':
    jobs=collections.defaultdict(list)
    for f in fns:
        if objs[f[4]][0]: jobs[objs[f[4]][0]].append(f)
    images=[image(random.Random(i),i%2) for i in range(CASES)]   # shared by the workers
    with multiprocessing.get_context('fork').Pool(4) as pool:
        res=sorted(r for out in pool.imap_unordered(check,sorted(jobs.items())) for r in out)
    ran=[r for r in res if r[2]]
    for n,va,k,d in ran:
        if d: print('  %-60s %x  %d of %d differ'%(n[:60],va,d,k))
    print('%s: %d functions, %d ran, %d bit-exact, %d of %d cases differ'%(mode,len(fns),len(ran),sum(not r[3] for r in ran),sum(r[3] for r in ran),sum(r[2] for r in ran)))
