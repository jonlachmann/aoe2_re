#!/usr/bin/env python3
"""hoist.py FILE ADDR W [W2 ..] [--pairs N] [--top K]: named-local singles and pairs.
Singles: hoist any subexpression into a typed local (types read from C2440 errors), inline single-def locals, plus splitx.py's edits.
Pairs: any two non-overlapping singles that each change the code to a distinct listing (N max, lowest blk sum first)."""
import sys,re,os,subprocess,threading,itertools,hashlib
a=sys.argv[1:];NP=1200
if '--pairs' in a:i=a.index('--pairs');NP=int(a[i+1]);del a[i:i+2]
f,addr=a[:2];Ws=a[2:]
src=open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'splitx.py')).read()
sys.argv=['splitx.py',f,addr]+Ws
exec(src[:src.index("    seen=set();r=[]")]+"    seen=set();r=[]\n    for n,b in out:\n        if b not in seen and b!=B:seen.add(b);r.append((n,b))\n    return r\n")
B=S0[b0:e0];OPS=OPS.replace('m','')
KW=set('if else for while do switch case default return break continue goto sizeof new delete int char short long float double void unsigned signed const struct class static this'.split())
def chains(t,s,e):
    "all postfix-chain prefixes in t[s:e]"
    out=[]
    for m in re.finditer(r'[A-Za-z_]\w*|\(',t[s:e]):
        k=s+m.start();p=t[:k].rstrip()
        if m.group(0)!='(' and (p.endswith('->') or (p.endswith('.') and not p[-2:-1].isdigit()) or m.group(0) in KW and m.group(0)!='this'):continue
        if m.group(0)=='(':
            if re.search(r'[\w\])]$',p) and not re.search(r'\breturn$',p):continue
            j=mp(t,k)+1
            if re.match(r'^\(\s*(const |unsigned |class |struct )*\w+\s*\**\s*\)$',t[k:j]) :continue
            out.append((k,j))
        else:j=s+m.end()
        while j<e:
            q=re.match(r'\s*(->|\.)\s*~?\w+',t[j:e])
            if q:
                j+=q.end()
                if not re.match(r'\s*\(',t[j:]):out.append((k,j))
                continue
            q=re.match(r'\s*[\[(]',t[j:e])
            if q:
                j=mp(t,j+q.end()-1)+1;out.append((k,j));continue
            break
    # arguments, rhs, comparison sides
    for m in re.finditer(r'\(',t[s:e]):
        o=s+m.start()
        if not re.search(r'\w\s*$',t[:o]) :continue
        c=mp(t,o)
        if c>e:continue
        for x,y in top1(t,o+1,c):out.append((x,y))
    m=re.match(r'.*?[^=!<>+\-*/%&|^]\s*[+\-*/|&^%]?=(?!=)',t[s:e],re.S)
    if m and t[s:e].endswith(';'):out.append((s+m.end(),e-1))
    r=set()
    for x,y in out:
        while x<y and t[x].isspace():x+=1
        while y>x and t[y-1].isspace():y-=1
        z=t[x:y]
        if y-x<3 or re.match(r'^[\w.]+$',z) or z.startswith('"') or '=' in re.sub(r'[=!<>]=','',z) or '++' in z or '--' in z:continue
        n=t[y:].lstrip();p=t[:x].rstrip()
        if re.match(r'=(?!=)|[+\-*/|&^%]=|<<=|>>=|\+\+|--',n) or p.endswith('&') and not p.endswith('&&') or p.endswith('++') or p.endswith('--'):continue
        if n.startswith('.') :continue
        r.add((x,y))
    return sorted(r)
def top1(t,s,e):
    d=0;l=s
    for k in range(s,e):
        c=t[k]
        if c in '([{':d+=1
        elif c in ')]}':d-=1
        elif c==',' and d==0:yield(l,k);l=k+1
    if l<e:yield(l,e)
t=mask(B);cand=[]
for bs,be in blocks(t):
    try:ss=stmts(t,bs+1,be)
    except Exception:continue
    for s,e in ss:
        x=t[s:e];m=re.match(r'(if|switch)\s*\(',x)
        if re.match(r'(for|while|do|else|case|default|goto|\{)\b',x) or x[0]=='{':continue
        if m:r=(s+m.end(),mp(t,s+m.end()-1))
        else:r=(s,e)
        decl=bool(re.match(r'(const |unsigned |struct |class )*[A-Za-z_]\w*[\s*]+[A-Za-z_]\w*(\s*\[[^\]]*\])*\s*(=(?!=)|;|,)',x)) and not x.startswith('return')
        for p,q in chains(t,*r):cand.append((s,e,be,p,q,decl))
base_ln=S0[:b0].count('\n')
def comp(W,txt):
    p=os.path.join(W,f);open(p,'w',encoding='latin-1').write(txt)
    o=subprocess.run(['./venv/bin/python','Scripts/match.py',f,'--func',addr],cwd=W,capture_output=True,text=True);return o.stdout+o.stderr
A=addr.upper().replace('0X','0x')
def score(W,body):
    o=comp(W,S0[:b0]+body+S0[e0:])
    br=re.search(r'\[(\d+)/(\d+)\]',o)
    if re.search(r'now matching.*'+A,o) or re.search(r'_FUNC '+A+r' \S+: OK',o):b=0;h='0'
    else:
        m=re.search(A+r' .*?blk (\d+)\)',o)
        if not m:return 9999,'err'
        b=int(m.group(1));h=hashlib.md5('\n'.join(l for l in o.splitlines() if l.startswith('  ')).encode()).hexdigest()
    if br and br.group(1)!=br.group(2):b+=5000
    return b,h
def app(ed):
    r=B
    for s,e,n,_ in sorted(ed,key=lambda x:(x[0],x[1],x[3]),reverse=True):r=r[:s]+n+r[e:]
    return r
def probe():
    ty={}
    for c0 in range(0,len(cand),40):
        ed=[]
        ch=cand[c0:c0+40]
        for i,(s,e,be,p,q,d) in enumerate(ch):ed.append((s,s,'\n/*P%d*/{ ZZ_ z_ = %s; }\n'%(c0+i,B[p:q].replace('\n',' ')),i))
        body=app(ed);m0=S0.rfind('\n',0,mm.start())+1
        txt=S0[:m0]+'struct ZZ_ { int a[3]; };\n'+S0[m0:b0]+body+S0[e0:]
        o=comp(Ws[0],txt);L=txt.split('\n')
        o2=subprocess.run(['./venv/bin/python','Scripts/match.py',f,'--func',addr],cwd=Ws[0],capture_output=True,text=True);o+=o2.stdout+o2.stderr
        for g in re.finditer(r"\((\d+)\) : error C2440: 'initializing' : cannot convert from '(.*?)' to '",o):
            k=re.match(r'/\*P(\d+)\*/',L[int(g.group(1))-1])
            if k:ty[int(k.group(1))]=g.group(2)
    return ty
try:
    base=score(Ws[0],B);print('==',addr,'base',base[0],'cands',len(cand),flush=True)
    ty=probe();print('typed',len(ty),flush=True)
    E=[]
    for i,(s,e,be,p,q,d) in enumerate(cand):
        T=ty.get(i)
        if not T or '[' in T or '(' in T or T=='void' :continue
        T=re.sub(r'^const (?!.*\*)','',T);v='hv%d_'%i;x=B[p:q];ln=base_ln+B[:p].count('\n')+1
        n='h%d:%s'%(ln,x[:50].replace('\n',' '))
        dec='%s %s = %s;\n'%(T,v,x)
        E.append((n,[(s,s,('' if d else '{ ')+dec,i),(p,q,v,i)]+([] if d else [(e,e,' }',-i)])))
        # all later occurrences in the block
        occ=[k.start() for k in re.finditer(re.escape(x),B[s:be])]
        occ=[s+k for k in occ if not re.match(r'\s*(=(?!=)|[+\-*/|&^%]=|\+\+|--|\w)',B[s+k+len(x):]) and not re.search(r'(&|\w|->|\.)$',B[:s+k])]
        if len(occ)>1 and occ[0]>=s:E.append(('H'+n[1:],[(s,s,dec,i)]+[(k,k+len(x),v,i) for k in occ]))
    for bs,be in blocks(t):
        try:ss=stmts(t,bs+1,be)
        except Exception:continue
        for s,e in ss:
            m=re.match(r'((?:const |unsigned |struct |class )*[A-Za-z_]\w*[\s*]+)([A-Za-z_]\w*)\s*=(?!=)(.*);$',t[s:e],re.S)
            if not m or m.group(1).strip()=='return' or ',' in re.sub(r'\([^()]*\)','',m.group(3)):continue
            v=m.group(2);x=B[s+m.start(3):e-1].strip()
            if re.search(r'(?<![\w.>])%s\s*(=(?!=)|[+\-*/|&^%%]=|\+\+|--)|(\+\+|--|&)\s*%s\b'%(v,v),t[e:be]):continue
            u=[e+k.start() for k in re.finditer(r'(?<![\w.>])%s\b'%v,t[e:be])]
            if u:E.append(('i%d:%s'%(base_ln+B[:s].count('\n')+1,v),[(s,e,'',0)]+[(k,k+len(v),'((%s)(%s))'%(m.group(1).strip(),x),0) for k in u]))
    for n,b in variants(B):
        i=0
        while i<min(len(b),len(B)) and b[i]==B[i]:i+=1
        j=0
        while j<min(len(b),len(B))-i and b[-1-j]==B[-1-j]:j+=1
        E.append(('x'+n,[(i,len(B)-j,b[i:len(b)-j],0)]))
    def runall(items):
        res=[None]*len(items);it=iter(range(len(items)));lk=threading.Lock();stop=[0]
        def wk(W):
            while not stop[0]:
                with lk:
                    i=next(it,None)
                if i is None:return
                b=app(items[i][1]);r=score(W,b);res[i]=(r[0],r[1],items[i][0],items[i][1])
                if r[0]<best[0]:
                    best[0]=r[0];open(os.path.join(Ws[0],'build','ho_%s.cpp'%addr),'w',encoding='latin-1').write(S0[:b0]+b+S0[e0:]);print('BEST',r[0],items[i][0],flush=True)
                if r[0]==0:stop[0]=1
        th=[threading.Thread(target=wk,args=(W,)) for W in Ws];[x.start() for x in th];[x.join() for x in th]
        return [x for x in res if x]
    best=[base[0]]
    R=runall(E);sig={}
    for r in sorted(R,key=lambda x:x[0]):
        if r[0]<5000 and r[1]!=base[1]:sig.setdefault(r[1],r)
    D=sorted(sig.values(),key=lambda x:x[0])
    print(len(R),'singles',sum(r[0]==9999 for r in R),'err; distinct',len(D),[(r[0],r[2]) for r in D[:6]],flush=True)
    if best[0]:
        def ov(x,y):
            return any((s<e2 and s2<e) or (s==e and s2<s<e2) or (s2==e2 and s<s2<e) for s,e,_,_ in x for s2,e2,_,_ in y)
        P=sorted(((x[0]+y[0]+8*((x[2][:2]=='xm')+(y[2][:2]=='xm')),(x[2]+' + '+y[2],x[3]+y[3])) for x,y in itertools.combinations(D,2) if not ov(x[3],y[3])),key=lambda z:z[0])[:NP]
        R=runall([p[1] for p in P]);print(len(R),'pairs; best',[(r[0],r[2]) for r in sorted(R,key=lambda x:x[0])[:4]],flush=True)
finally:
    for W in Ws:open(os.path.join(W,f),'w',encoding='latin-1').write(S0)
