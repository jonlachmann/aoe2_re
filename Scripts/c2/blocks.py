"""blocks.py <file.cpp> <0xADDR> [code_end]: original vs ours, one line per basic block.

Compile the TU with Scripts/match.py first (reads its .obj). Each line: block offset, F when
the block is entered by fall-through, p[...] the offsets that jump to it, n the instruction
count, then a summary: the register of each vptr load `mov r,[r2]`, vcalls as V<slot>(<last
pushed immediate>), direct calls, branches and rets. Shows where cross-jumping and dupB put
shared tails and which register each copy got (docs/c2_tools.md, 0x404850). code_end (hex)
cuts the original before its jump tables."""
import os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import match as M

cpp, va = sys.argv[1], int(sys.argv[2], 16)
end = int(sys.argv[3], 16) if len(sys.argv) > 3 else None
obj = os.path.join(M.OUT, os.path.splitext(os.path.relpath(os.path.abspath(cpp), M.ROOT))[0] + ".obj")
funcs = M.read_coff(obj)
ours = funcs[M.find_symbol(funcs, va)][0]
orig = M.original(va, end or M.load_catalog()[va]["size"])


def blocks(code):
    ins = list(M.md.disasm(code, 0))
    tgt = {}
    for i in ins:
        if i.mnemonic.startswith("j") and i.op_str.startswith("0x"):
            tgt.setdefault(int(i.op_str, 16), []).append(i.address)
    out, cur, ended = [], None, True
    for i in ins:
        if cur is None or i.address in tgt or ended:
            cur = {"off": i.address, "preds": tgt.get(i.address, []), "ins": [], "fall": not ended}
            out.append(cur)
        cur["ins"].append(i)
        ended = i.mnemonic in ("ret", "jmp")
        if i.mnemonic.startswith("j") and not ended:
            cur = None
    return out


def summ(b):
    s, imm = [], None
    for i in b["ins"]:
        m, o = i.mnemonic, i.op_str
        if m == "mov" and re.fullmatch(r"e\w\w, dword ptr \[e\w\w\]", o):
            s.append(o[:3])
        if m == "push":
            imm = o if re.fullmatch(r"0x[0-9a-f]+|\d+|-1", o) else None
        if m == "call":
            v = re.search(r"\+ (0x[0-9a-f]+)\]", o)
            s.append(f"V{v.group(1)[2:]}" + (f"({imm})" if imm else "") if v else "call")
            imm = None
        if m.startswith("j") or m == "ret":
            s.append(f"{m} {o}".strip())
    return " ".join(s)


def show(code):
    return [f"{b['off']:04x} {'F' if b['fall'] else ' '} p[{','.join('%x' % p for p in b['preds'])}] "
            f"n={len(b['ins'])}: {summ(b)}" for b in blocks(code)]


a, b = show(orig), show(ours)
for k in range(max(len(a), len(b))):
    x = a[k] if k < len(a) else ""
    y = b[k] if k < len(b) else ""
    key = lambda t: re.sub(r"0x[0-9a-f]+|p\[[^]]*\]|^\w+ ", "", t)   # ignore offsets
    same = key(x) == key(y)
    print(f"{' ' if same else '!'} {x[:70]:<70} | {y[:70]}")
