#!/usr/bin/env python3
"""splitx.py FILE ADDR W [W2 ..] [--greedy] [--ops abc..]: copy-count / store-order levers (wave 11).
 o  `if (A || B) S` (S ends in a jump)      -> `if (A) S if (B) S`
 O  two consecutive ifs with the same jumping S -> one `||`
 e  `if (A || B) S` (no else)               -> `if (A) S else if (B) S`
 n  `if (A && B) S else T`                  -> `if (A) { if (B) S else T } else T`;  T jumping, no else: guards
 c  `case a: case b: body(jump)`            -> one body per label (every split of a label run)
 s  identical case bodies                   -> shared labels
 t  `if (x) x = E;`-style `if (C) v = E;`   -> `v = C ? E : v;` and, for params/locals, a new local
 m  move a simple statement within its run of simple statements (lexically independent)
Prints improved variants; with --greedy iterates. Best source: <first mirror>/build/sx_ADDR.cpp"""
import sys,re,os,subprocess,threading
a=sys.argv[1:]; greedy='--greedy' in a
if greedy: a.remove('--greedy')
OPS='oOenctsm'
if '--ops' in a: i=a.index('--ops'); OPS=a[i+1]; del a[i:i+2]
f,addr=a[:2]; Ws=a[2:]
S0=open(os.path.join(Ws[0],f),encoding='latin-1').read()
mm=re.search(r'(WIP|MATCH)_FUNC\(%s\)[^\n]*\n'%addr,S0,re.I); b0=S0.index('\n{',mm.end())+1; e0=S0.index('\n}\n',b0)+3
def mask(t):
    t=re.sub(r'//[^\n]*',lambda m:' '*len(m.group(0)),t); t=re.sub(r'/\*.*?\*/',lambda m:re.sub(r'[^\n]',' ',m.group(0)),t,flags=re.S)
    return re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])\'',lambda m:'"'+'_'*(len(m.group(0))-2)+'"',t)
def mp(t,i):
    o=t[i];c={'(':')','{':'}','[':']'}[o];d=0
    for k in range(i,len(t)):
        if t[k]==o:d+=1
        elif t[k]==c:
            d-=1
            if d==0:return k
    raise ValueError
def ws(t,k):
    while k<len(t) and t[k] in ' \t\n':k+=1
    return k
def send(t,k):
    k=ws(t,k)
    if t[k]=='{':return mp(t,k)+1
    m=re.match(r'(if|for|while|switch)\s*\(',t[k:])
    if m:
        j=mp(t,k+m.end()-1);e=send(t,j+1)
        if m.group(1)=='if':
            q=re.match(r'\s*else\b',t[e:])
            if q:return send(t,e+q.end())
        return e
    if re.match(r'do\b',t[k:]):
        e=send(t,k+2);q=re.match(r'\s*while\s*\(',t[e:]);return t.index(';',mp(t,e+q.end()-1))+1
    m=re.match(r'(case\b[^:?]*|default\s*|\w+\s*):(?!:)',t[k:])
    if m:return k+m.end()
    d=0
    for i in range(k,len(t)):
        if t[i] in '([{':d+=1
        elif t[i] in ')]}':
            d-=1
            if d<0:return i
        elif t[i]==';' and d==0:return i+1
    raise ValueError
def stmts(t,a,b):
    out=[];k=ws(t,a)
    while k<b:
        e=send(t,k)
        if e<=k:break
        out.append((k,e));k=ws(t,e)
    return out
def inner(t,s,e):
    return (s+1,e-1) if t[s]=='{' else (s,e)
def jumps(t,s,e):
    x=stmts(t,*inner(t,s,e))
    if not x:return False
    l=t[x[-1][0]:x[-1][1]]
    return bool(re.match(r'(return\b|break\s*;|continue\s*;|goto\b)',l))
def top(t,s,e,op):
    d=0;out=[];last=s;k=s
    while k<e:
        c=t[k]
        if c in '([{':d+=1
        elif c in ')]}':d-=1
        elif d==0 and t[k:k+2]==op:out.append((last,k));last=k+2;k+=1
        elif d==0 and c=='?':return [(s,e)]
        k+=1
    out.append((last,e));return out
def blocks(t):
    return [(m.start(),mp(t,m.start())) for m in re.finditer(r'\{',t)]
norm=lambda x:re.sub(r'\s+','',x)
simple=re.compile(r'(?!return\b|break\b|continue\b|goto\b|case\b|default\b|delete\b|if\b|for\b|while\b|do\b|switch\b|else\b)[\w*(][^{};]*;$',re.S)
def lhsrhs(x):
    m=re.match(r'^(.*?[^=!<>+\-*/%&|^])\s*([+\-*/|&^%]|<<|>>)?=(?!=)(.*);$',x,re.S)
    return (m.group(1).strip(),m.group(2),m.group(3)) if m else None
def words(x):return set(re.findall(r'[A-Za-z_]\w*',x))
def indep(x,y):
    a=lhsrhs(x);b=lhsrhs(y)
    if not a or not b:return False
    if re.search(r'\w\s*\(',re.sub(r'\bsizeof\b','',x)) and re.search(r'\w\s*\(',y):return False
    la=re.findall(r'\w+',re.sub(r'\[.*?\]','',a[0]))[-1];lb=re.findall(r'\w+',re.sub(r'\[.*?\]','',b[0]))[-1]
    if la==lb:return False
    return la not in words(y) and lb not in words(x) and not (('++' in x or '--' in x) and ('++' in y or '--' in y))
def variants(B):
    t=mask(B);out=[]
    ln=lambda k:S0[:b0].count('\n')+B[:k].count('\n')+1
    def add(op,k,nb):out.append(('%s%d'%(op,ln(k)),nb))
    for bs,be in blocks(t):
        try:ss=stmts(t,bs+1,be)
        except Exception:continue
        for n,(s,e) in enumerate(ss):
            m=re.match(r'if\s*\(',t[s:])
            if m:
                po=s+m.end()-1;pc=mp(t,po);a1=ws(t,pc+1);a2=send(t,a1)
                q=re.match(r'\s*else\b',t[a2:]);arm=B[a1:a2]
                ors=top(t,po+1,pc,'||');ands=top(t,po+1,pc,'&&')
                br=lambda x:x if x.strip().startswith('{') else '{ '+x+' }'
                if len(ors)>1:
                    for cut in range(1,len(ors)):
                        A=B[po+1:ors[cut-1][1]];C=B[ors[cut][0]:pc]
                        if not q and jumps(t,a1,a2) and 'o' in OPS:add('o%d_'%cut,s,B[:s]+'if (%s) %s\nif (%s) %s'%(A,br(arm),C,br(arm))+B[e:])
                        if 'e' in OPS and len(arm)<400:
                            add('e%d_'%cut,s,B[:s]+'if (%s) %s else if (%s) %s'%(A,br(arm),C,br(arm))+B[a2:])
                if len(ands)>1 and 'n' in OPS and q:
                    b1=ws(t,a2+q.end());T=B[b1:e]
                    if len(T)<500:
                        for cut in range(1,len(ands)):
                            A=B[po+1:ands[cut-1][1]];C=B[ands[cut][0]:pc]
                            add('n%d_'%cut,s,B[:s]+'if (%s) { if (%s) %s else %s } else %s'%(A,C,br(arm),br(T),br(T))+B[e:])
                if 'O' in OPS and not q and jumps(t,a1,a2) and n+1<len(ss):
                    s2,e2=ss[n+1];m2=re.match(r'if\s*\(',t[s2:])
                    if m2:
                        p2=s2+m2.end()-1;c2=mp(t,p2);x1=ws(t,c2+1);x2=send(t,x1)
                        if x2==e2 and norm(B[x1:x2]).strip('{}')==norm(arm).strip('{}'):
                            add('O',s,B[:s]+'if (%s || %s) %s'%(B[po+1:pc],B[p2+1:c2],arm)+B[e2:])
                if 't' in OPS and not q:
                    y=norm(arm).strip('{}');l=lhsrhs(arm.strip().strip('{}').strip())
                    if l and not l[1] and y.count(';')==1 and re.match(r'^[\w.\->\[\]]+$',l[0]):
                        C=B[po+1:pc]
                        add('t',s,B[:s]+'%s = (%s) ? %s : %s;'%(l[0],C,l[2],l[0])+B[e:])
                        add('ti',s,B[:s]+'%s = !(%s) ? %s : %s;'%(l[0],C,l[0],l[2])+B[e:])
                        if re.match(r'^\w+$',l[0]):
                            v=l[0];rest=B[e:be]
                            if not re.search(r'&\s*%s\b'%v,rest):
                                dt=re.search(r'\b((?:unsigned |const )?\w+\s*\**)\s*\b%s\b\s*[=;,)]'%v,S0[mm.end():b0]+B[:s])
                                ty=dt.group(1) if dt else 'int'
                                if ty.strip() in('return','else'):ty='int'
                                add('tn',s,B[:s]+'%s nv_ = (%s) ? %s : %s;'%(ty,C,l[2],v)+re.sub(r'(?<![\w.>])%s\b'%v,'nv_',rest)+B[be:])
        if 'm' in OPS:
            run=[]
            runs=[]
            for (s,e) in ss+[(be,be)]:
                x=t[s:e]
                if e>s and simple.match(x) and lhsrhs(x):run.append((s,e))
                else:
                    if len(run)>1:runs.append(run)
                    run=[]
            for r in runs:
                tx=[B[s:e] for s,e in r];mt=[t[s:e] for s,e in r]
                for i in range(len(r)):
                    for d in (1,-1):
                        j=i+d
                        while 0<=j<len(r) and indep(mt[i],mt[j]) and abs(j-i)<=12:
                            if d==1 or j<i-1:
                                o=list(range(len(r)));o.pop(i);o.insert(j,i)
                                nb=B[:r[0][0]]
                                for z in range(len(r)):nb+=tx[o[z]]+(B[r[z][1]:r[z+1][0]] if z+1<len(r) else '')
                                add('m%+d_'%(j-i),r[i][0],nb+B[r[-1][1]:])
                            j+=d
        # switch
        head=t[:bs].rstrip()
        if head.endswith(')') and ('c' in OPS or 's' in OPS):
            # find matching open paren
            d=0;k=len(head)-1
            while k>=0:
                if head[k]==')':d+=1
                elif head[k]=='(':
                    d-=1
                    if d==0:break
                k-=1
            if not re.search(r'switch\s*$',head[:k]):continue
            groups=[];cur=None
            for (s,e) in ss:
                if re.match(r'(case\b|default\b)',t[s:e]):
                    if cur is None or cur['body']:cur={'lab':[],'body':[]};groups.append(cur)
                    cur['lab'].append((s,e))
                elif cur is not None:cur['body'].append((s,e))
            for g in groups:
                if not g['body']:continue
                s=g['lab'][0][0];l1=g['body'][0][0];e=g['body'][-1][1]
                body=B[l1:e];last=t[g['body'][-1][0]:e]
                j=re.match(r'(return\b|break\s*;|continue\s*;|goto\b)',last) or (last.startswith('{') and jumps(t,g['body'][-1][0],e))
                g.update(s=s,l1=l1,e=e,txt=body,j=bool(j),labs=[B[x:y] for x,y in g['lab']])
                if 'c' in OPS and j and len(g['labs'])>1 and len(body)<1500:
                    for cut in range(1,len(g['labs'])):
                        add('c%d_'%cut,s,B[:s]+' '.join(g['labs'][:cut])+'\n{'+body+'}\n'+' '.join(g['labs'][cut:])+'\n{'+body+'}'+B[e:])
                    if len(g['labs'])>2:add('cA_',s,B[:s]+'\n'.join(x+'\n{'+body+'}' for x in g['labs'])+B[e:])
            if 's' in OPS:
                gg=[g for g in groups if g.get('j')]
                for i in range(len(gg)):
                    for k in range(i+1,len(gg)):
                        if norm(gg[i]['txt'])==norm(gg[k]['txt']):
                            A,C=gg[i],gg[k]
                            add('s',A['s'],B[:A['l1']]+' '.join(C['labs'])+'\n'+B[A['l1']:C['s']]+B[C['e']:])
                            add('sk',A['s'],B[:A['s']]+B[A['e']:C['s']]+' '.join(A['labs'])+'\n'+B[C['s']:])
    seen=set();r=[]
    for n,b in out:
        if b not in seen and b!=B:seen.add(b);r.append((n,b))
    return r
def score(W,b):
    p=os.path.join(W,f);open(p,'w',encoding='latin-1').write(S0[:b0]+b+S0[e0:])
    o=subprocess.run(['./venv/bin/python','Scripts/match.py',f,'--func',addr],cwd=W,capture_output=True,text=True);o=o.stdout+o.stderr
    A=addr.upper().replace('0X','0x');br=re.search(r'\[(\d+)/(\d+)\] MATCH',o)
    if not br or br.group(1)!=br.group(2):return (9999,9999)
    if re.search(r'_FUNC '+A+r' \S+: OK',o) or 'now matching' in o:return (0,0)
    m=re.search(A+r' .*?(\d+) instructions differ, blk (\d+)\)',o)
    return (int(m.group(2)),int(m.group(1))) if m else (9999,9999)
def scan(vs):
    res=[None]*len(vs);it=iter(range(len(vs)));L=threading.Lock()
    def w(W):
        while True:
            with L:
                i=next(it,None)
            if i is None:return
            res[i]=score(W,vs[i][1])
    ts=[threading.Thread(target=w,args=(W,)) for W in Ws];[x.start() for x in ts];[x.join() for x in ts]
    return res
try:
    cur=S0[b0:e0];best=score(Ws[0],cur);print('==',addr,'base',best,flush=True)
    while True:
        vs=variants(cur);res=scan(vs);r=sorted(zip(res,[v[0] for v in vs],range(len(vs))))
        err=sum(x==(9999,9999) for x in res)
        print(len(vs),'variants',err,'err; best',[(x[0],x[1]) for x in r[:4]],flush=True)
        if not r or r[0][0]>=best:break
        best=r[0][0];cur=vs[r[0][2]][1];print('accept',r[0][1],best,flush=True)
        open(os.path.join(Ws[0],'build','sx_%s.cpp'%addr),'w',encoding='latin-1').write(S0[:b0]+cur+S0[e0:])
        if best[0]==0 or not greedy:break
finally:
    for W in Ws:open(os.path.join(W,f),'w',encoding='latin-1').write(S0)
