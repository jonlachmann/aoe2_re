# compare virtual slot declarations (+0xNN / _NN names) with the body the exe's table holds; report pointer/int disagreements
import re,glob,struct,sys
sys.path.insert(0,'Scripts')
import pefile
pe=pefile.PE('reference/AOE2.EXE',fast_load=True); base=pe.OPTIONAL_HEADER.ImageBase
def dw(va):
    return struct.unpack('<I',pe.get_data(va-base,4))[0]
defs={}
for f in glob.glob('Source/**/*.cpp',recursive=True):
    s=open(f,encoding='latin1').read()
    for m in re.finditer(r'_FUNC\(0x([0-9A-F]+)\)[^\n]*\n(?:#[^\n]*\n)*([^;{]*?)\{',s): defs[int(m[1],16)]=(f,re.sub(r'\s+',' ',m[2]).strip())
def params(sig):
    a=sig[sig.index('(')+1:sig.rindex(')')].strip()
    return [] if a in('','void') else [re.sub(r'\b\w+$','',x.strip()) if len(x.split())>1 or '*' in x else x for x in a.split(',')]
wide=lambda t:'*' in t or 'PTRINT' in t or '&' in t
SZ=4
for f in sorted(glob.glob('Source/**/*.?pp',recursive=True)):
    s=open(f,encoding='latin1').read()
    for c in re.finditer(r'(?m)^// vtable 0x([0-9A-F]{6})[^\n]*\n(?:(?!^class )[^\n]*\n)*?^(?:class|struct) (\w+)[^\n]*\{',s):
        vt=int(c[1],16); e=s.find('\n};',c.end())
        for v in re.finditer(r'virtual ([^;]*?_([0-9A-Fa-f]{2,3})\([^;]*\));',s[c.end():e]):
            off=int(v[2],16)
            if off%4: continue
            try: t=dw(vt+off)
            except Exception: continue
            if t not in defs: continue
            sig=re.sub(r'\s+',' ',v[1]); a,b=params(sig),params(defs[t][1])
            if len(a)!=len(b): 
                if '-n' in sys.argv: print('COUNT',c[2],sig,'|',defs[t][1])
                continue
            bad=[i for i in range(len(a)) if wide(a[i])!=wide(b[i])]
            ra,rb=wide(sig.split('(')[0]),wide(defs[t][1].split('(')[0])
            if bad: print(f[7:],c[2],sig,'\n      ',defs[t][0][7:],defs[t][1],bad)
