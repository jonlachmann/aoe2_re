#!/usr/bin/env python3
"""Symbol-counter pad scan (docs/type_consolidation.md, "Cleanup batch 10").

    ./venv/bin/python Scripts/types/sympad.py FILE 0xADDR [MAX] [N]

Some MATCH/WIP bodies are tuned to the C1 symbol count (docs/matching.md, 0x556D50): a header that gains or
loses names moves them. This tries an anonymous enum of 0..MAX enumerators (`kSymPadADDR_i`) right above the
function's marker (replacing the one already there, single- or multi-line, keeping its trailing comment), runs
match.py on FILE for each, and leaves the middle of the longest run of best results (no MATCH of the TU
broken) in the file; N tries just that count. Prints one line per count and the pick.
"""
import sys,re,subprocess,os
root=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
f,addr=sys.argv[1],sys.argv[2].upper().replace("0X","")
mx=int(sys.argv[3]) if len(sys.argv)>3 else 48
fixed=int(sys.argv[4]) if len(sys.argv)>4 and sys.argv[4]!="-" else None
p=os.path.join(root,f); orig=open(p).read()
mk=re.search(r"^[ \t]*(?:WIP_FUNC|MATCH_FUNC)\(0x%s\)"%addr,orig,re.M|re.I)
assert mk
lines=orig[:mk.start()].split("\n")   # last element "" = start of marker line
blk=None
for i in range(len(lines)-2,max(-1,len(lines)-12),-1):
    if re.match(r"^enum\b",lines[i]) and ("kSymPad%s_"%addr in lines[i] or "SymPad_%s"%addr in lines[i]):
        j=i
        while "};" not in lines[j]: j+=1
        blk=(i,j);break
tailc=""; named=""
if blk:
    m=re.search(r"\};(.*)$",lines[blk[1]]); tailc=m.group(1) if m else ""
    mm=re.match(r"^enum (SymPad_\w+) ",lines[blk[0]]); named=(mm.group(1)+" ") if mm else ""
    cur="\n".join(lines[blk[0]:blk[1]+1]).count("kSymPad")
else: cur=None
def build(n):
    L=list(lines)
    pos=len(L)-1
    if blk: del L[blk[0]:blk[1]+1]; pos=blk[0]
    if n>0:
        e="enum "+named+"{ "+", ".join("kSymPad%s_%d"%(addr,i) for i in range(n))+" };"+tailc
        L.insert(pos,e)
    return "\n".join(L)+orig[mk.start():]
def run():
    r=subprocess.run([os.path.join(root,"venv/bin/python"),"Scripts/match.py",f],cwd=root,capture_output=True,text=True)
    res={}
    for l in r.stdout.splitlines():
        m=re.match(r"^(MATCH|WIP)_FUNC 0x([0-9A-F]+) \S+: (OK|FAIL!|differs)(?:.*?(\d+) instructions differ, blk (\d+))?",l)
        if m: res[m.group(2)]=(m.group(1),m.group(3),int(m.group(4) or 0),int(m.group(5) or 0))
    return res
print("current n:",cur)
rs=[]
rng=[fixed] if fixed is not None else range(0,mx+1)
for n in rng:
    open(p,"w").write(build(n)); r=run()
    me=r.get(addr); bad=[k for k,v in r.items() if v[0]=="MATCH" and v[1]!="OK"]
    rs.append((n,me,bad))
    print(n, me and me[2], "broken:"+",".join(bad) if bad else "", flush=True)
ok=[x for x in rs if not x[2] and x[1]]
if not ok:
    open(p,"w").write(orig); print("NONE"); sys.exit(1)
bestv=min((x[1][2],x[1][3]) for x in ok)
cands=[x[0] for x in ok if (x[1][2],x[1][3])==bestv]
# prefer the middle of the longest run of consecutive best values
runs=[];r0=[cands[0]]
for c in cands[1:]:
    if c==r0[-1]+1: r0.append(c)
    else: runs.append(r0); r0=[c]
runs.append(r0)
lr=max(runs,key=len); pick=lr[len(lr)//2]
open(p,"w").write(build(pick))
print("BEST",pick,bestv,"runs",[ (r[0],r[-1]) for r in runs])
