#!/usr/bin/env python3
"""Symbolic x87 tracer: prints the expression trees consumed by stores/calls/compares.

    ./venv/bin/python Scripts/x87tree.py 0xADDR SIZE [--sp]        # the original
    ./venv/bin/python Scripts/x87tree.py 0xADDR build/vc6/.../X.obj [--sp]   # ours

Equal trees + different bytes = a pure x87 scheduling diff (fxch/fld placement),
not a source-expression error. --sp normalises esp offsets across pushes.
(From the XAudio kernel study, docs/matching.md.)
"""
import os, sys, re, pefile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
start = int(sys.argv[1], 16)
if len(sys.argv) > 2 and sys.argv[2].endswith('.obj'):
    sys.path.insert(0, os.path.join(ROOT, 'Scripts'))
    import match
    funcs = match.read_coff(sys.argv[2])
    data = funcs[match.find_symbol(funcs, start)][0]
else:
    exe = pefile.PE(os.path.abspath(os.environ.get('AOE_BIN') or os.path.join(ROOT, 'reference', 'AOE2.EXE')), fast_load=True)
    size = int(sys.argv[2])
    base = exe.OPTIONAL_HEADER.ImageBase
    data = exe.get_memory_mapped_image()[start-base:start-base+size]
md = Cs(CS_ARCH_X86, CS_MODE_32)
st = []
delta = [0]
def mem(op):
    t = op.replace('dword ptr ','').replace('qword ptr ','q').replace(' ', '')
    m = re.match(r'(q?)\[esp(?:\+(0x[0-9a-f]+|\d+))?\]$', t)
    if m and '--sp' in sys.argv:
        o = int(m.group(2), 0) if m.group(2) else 0
        return '%s[sp%+d]' % (m.group(1), o + delta[0])
    return t
def reg(s):
    m = re.match(r'st\((\d)\)', s.strip()); return int(m.group(1)) if m else 0
binop = {'fadd':'+','fsub':'-','fsubr':'r-','fmul':'*','fdiv':'/','fdivr':'r/'}
def comb(op, a, b):  # a op b
    if op.startswith('r'): a, b, op = b, a, op[1:]
    return '(%s %s %s)' % (a, op, b)
for i in md.disasm(data, start):
    m, o = i.mnemonic, i.op_str
    if m == 'push': delta[0] -= 4
    elif m == 'pop': delta[0] += 4
    elif m == 'sub' and o.startswith('esp, '): delta[0] -= int(o.split(', ')[1], 0)
    elif m == 'add' and o.startswith('esp, '): delta[0] += int(o.split(', ')[1], 0)
    if m == 'fld':
        if o.startswith('st'): st.insert(0, st[reg(o)])
        else: st.insert(0, mem(o))
    elif m == 'fild': st.insert(0, 'int'+mem(o))
    elif m == 'fldz': st.insert(0, '0')
    elif m == 'fld1': st.insert(0, '1')
    elif m == 'fchs': st[0] = '-' + st[0]
    elif m == 'fabs': st[0] = 'abs' + st[0]
    elif m == 'fxch':
        k = reg(o) if o else 1; st[0], st[k] = st[k], st[0]
    elif m in ('fst', 'fstp'):
        if o.startswith('st'):
            st[reg(o)] = st[0]
        else: print('%x STORE %s = %s' % (i.address, mem(o), st[0]))
        if m == 'fstp': st.pop(0)
    elif m in ('fistp',):
        print('%x ISTORE %s = %s' % (i.address, mem(o), st[0])); st.pop(0)
    elif m.rstrip('p') in binop and m != 'fsubp' or m in ('fsubp','faddp','fmulp','fdivp','fsubrp','fdivrp'):
        base = m[:-1] if m.endswith('p') and m not in ('fsubrp','fdivrp') or m in('faddp','fmulp','fsubp','fdivp') else m
        if m in ('fsubrp',): base='fsubr'
        if m in ('fdivrp',): base='fdivr'
        if m.endswith('p') and m not in ('fsubrp','fdivrp'): base = m[:-1]
        op = binop[base]
        ops = [x.strip() for x in o.split(',')] if o else []
        if not ops or (len(ops)==1 and not ops[0].startswith('st')) :
            if not ops:  # faddp implied st1,st0
                st[1] = comb(op, st[1], st[0]); st.pop(0)
            else:
                st[0] = comb(op, st[0], mem(ops[0]))
        else:
            if len(ops) == 1:
                k = reg(ops[0])
                if m.endswith('p'):  # st(k) = st(k) op st0 ; pop
                    st[k] = comb(op, st[k], st[0]); st.pop(0)
                else:  # fadd st(k) => st0 = st0 op st(k)
                    st[0] = comb(op, st[0], st[k])
            else:
                d, s_ = reg(ops[0]), reg(ops[1])
                st[d] = comb(op, st[d], st[s_])
                if m.endswith('p'): st.pop(0)
    elif m.startswith('fcom') or m.startswith('fucom'):
        other = mem(o) if o and not o.startswith('st') else (st[reg(o)] if o else st[1])
        print('%x CMP %s vs %s' % (i.address, st[0], other))
        n = 2 if m.endswith('pp') else (1 if m.endswith('p') else 0)
        for _ in range(n): st.pop(0)
    elif m == 'call':
        if st: print('%x CALL %s arg st0= %s' % (i.address, o, st[0])); st.pop(0)
    elif m.startswith('f') and m not in ('fnstsw','fldcw','fnstcw','fwait'):
        print('%x ?? %s %s' % (i.address, m, o))
    if len(st) > 8: print('overflow'); break
print('remaining', st)
