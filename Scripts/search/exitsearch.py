#!/usr/bin/env python3
"""exitsearch.py FILE ADDR ITER SEED W [W2 ...] [--toggles FILE]: annealed search over exit spellings.
Sites = `CALL(..); return V;` pairs (and lone `return V;` where V==0 with --lone). Each site: R (as is),
B (`CALL; break;`, only where the break provably reaches `return 0;` at switch level: given by B-able test =
enclosing innermost loop/switch is a switch), G<k> (goto a label at site k with the same text, k literal).
Toggles: file with lines `old|||new` (exact text, once in the body) that may be switched."""
import sys,re,os,random,threading,queue,subprocess
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
args=sys.argv[1:]; tog=[]
if '--toggles' in args:
    i=args.index('--toggles'); tog=[tuple(x.replace('\\n','\n') for x in l.rstrip('\n').split('|||')) for l in open(args[i+1]) if '|||' in l]; del args[i:i+2]
nob='--nobreak' in args
if nob: args.remove('--nobreak')
f,addr,it,seed=args[:4]; Ws=args[4:]; it=int(it); rnd=random.Random(int(seed))
S0=open(os.path.join(Ws[0],f),encoding='latin-1').read()
m=re.search(r'(WIP|MATCH)_FUNC\(%s\)[^\n]*\n'%addr,S0,re.I); b0=S0.index('\n{',m.end())+1; e0=S0.index('\n}\n',b0)+3
BODY=S0[b0:e0]
pat=re.compile(r'(\b\w+\([^;{}]*\);)\s*return (\w+);')
sites=[x for x in pat.finditer(BODY)]
def encl(pos):
    st=[];i=0
    for x in re.finditer(r'\b(switch|for|while|do)\b|[{}()]',BODY[:pos]):
        t=x.group(0)
        if t in('switch','for','while','do'): pend=t; st.append(['k',t]); continue
        if t=='{':
            k='b'
            if st and st[-1][0]=='k': k=st.pop()[1]
            st.append(['{',k])
        elif t=='}':
            while st and st[-1][0]=='k': st.pop()
            if st: st.pop()
    for a,k in reversed(st):
        if a=='{' and k in('switch','for','while','do'): return k
    return None
info=[]
for x in sites:
    info.append((x.group(1),x.group(2),(not nob) and x.group(2)=='0' and encl(x.start())=='switch'))
groups={}
for i,x in enumerate(info): groups.setdefault((re.sub(r'\s+','',x[0]),x[1]),[]).append(i)
print(len(sites),'sites',[len(v) for v in groups.values()],len(tog),'toggles',flush=True)
def render(st,tg):
    out=[];last=0
    tgt={s[1] for s in st if isinstance(s,tuple)}
    for i,x in enumerate(sites):
        out.append(BODY[last:x.start()]); s=st[i]; t=x.group(0)
        lab='X%d_: '%i if i in tgt else ''
        if s=='R': r=lab+t
        elif s=='B': r=lab+x.group(1)+' break;'
        else: r='goto X%d_;'%s[1]
        # brace if single-statement context is safe because sites are inside braces already
        out.append(r); last=x.end()
    out.append(BODY[last:]); b=''.join(out)
    for (o,n),on in zip(tog,tg):
        if on:
            if b.count(o)!=1: return None
            b=b.replace(o,n)
    return S0[:b0]+b+S0[e0:]
cache={}
def score(W,src):
    p=os.path.join(W,f); open(p,'w',encoding='latin-1').write(src)
    o=subprocess.run(['./venv/bin/python','Scripts/match.py',f,'--func',addr],cwd=W,capture_output=True,text=True); o=o.stdout+o.stderr
    A=addr.upper().replace('0X','0x'); br=re.search(r'\[(\d+)/(\d+)\] MATCH',o)
    if not br or br.group(1)!=br.group(2): return (9999,9999)
    if re.search(r'_FUNC '+A+r' \S+: OK',o) or 'now matching' in o: return (0,0)
    mm=re.search(A+r' .*?(\d+) instructions differ, blk (\d+)\)',o)
    return (int(mm.group(2)),int(mm.group(1))) if mm else (9999,9999)
def mutate(st,tg):
    st=list(st);tg=list(tg)
    for _ in range(rnd.choice([1,1,1,2,2,3])):
        if tog and (rnd.random()<0.15 or not sites): i=rnd.randrange(len(tog)); tg[i]^=1; continue
        i=rnd.randrange(len(sites)); g=[k for k in groups[(re.sub(r'\s+','',info[i][0]),info[i][1])] if k!=i and not isinstance(st[k],tuple)]
        ch=['R']+(['B'] if info[i][2] else [])
        if not any(isinstance(s,tuple) and s[1]==i for s in st): ch+=[('G',k) for k in g]
        ch=[c for c in ch if c!=st[i]]
        if ch: st[i]=rnd.choice(ch)
    return st,tg
cur=(['R']*len(sites),[0]*len(tog)); lock=threading.Lock()
cs=score(Ws[0],render(*cur)); best=(cs,cur); print('base',cs,flush=True); n=[0]
import math
def desc(s): return ' '.join('%d:%s'%(i,x if isinstance(x,str) else 'G%d'%x[1]) for i,x in enumerate(s[0]) if x!='R')+' T'+''.join(map(str,s[1]))
state=[cs,cur,best]
def work(W):
    while True:
        with lock:
            if n[0]>=it or state[2][0][0]==0: return
            n[0]+=1; T=max(0.3,3.0*(1-n[0]/it)); c=mutate(*state[1]); src=render(*c)
            if src is None: continue
            k=desc(c)
            if k in cache: s=cache[k]; src=None
        if src: s=score(W,src)
        with lock:
            cache[k]=s; d=(s[0]-state[0][0])+0.05*(s[1]-state[0][1])
            if s[0]<9999 and (d<=0 or rnd.random()<math.exp(-d/T)): state[0]=s; state[1]=c
            if s<state[2][0]: state[2]=(s,c); print(n[0],s,k,flush=True); open(os.path.join(Ws[0],'build','es_%s.cpp'%addr),'w',encoding='latin-1').write(render(*c))
            if n[0]%150==0: state[0],state[1]=state[2]
try:
    ts=[threading.Thread(target=work,args=(W,)) for W in Ws]; [t.start() for t in ts]; [t.join() for t in ts]
finally:
    for W in Ws: open(os.path.join(W,f),'w',encoding='latin-1').write(S0)
print('BEST',state[2][0],desc(state[2][1]))
