#!/usr/bin/env python3
"""raforce.py <tree_dir> NAME=PRIO [NAME=PRIO ...]
What-if register allocator: a ranames C2.DLL (Scripts/c2/rapatch.py logging) plus a hook on the
colour-list insert (0x1072215B, ecx = live range) that overwrites the priority [lr+0xC] of every live
range whose symbol's listing name starts with NAME (e.g. `_id$`, `_start$`), or (NAME = `@<hex>`) of the
one live range whose pointer is <hex> (ralog's `lr=`: compiler temps and constants too; C2's allocations
are deterministic for one TU, Scripts/c2/prioscan.py checks each forced row in the log). Each insert reapplies it,
so the override is idempotent across priority passes. Builds <tree_dir>/VC98/{Bin,Include}, Common.
Then: VC6_ROOT=<tree_dir> ./venv/bin/python Scripts/match.py <file.cpp> --func 0xADDR
(the compile also writes the @R ralog lines to stderr; match.py ignores them)."""
import os, sys
root = os.path.abspath(os.path.dirname(os.path.abspath(__file__)) + '/../../..')
sys.path.insert(0, root + '/Scripts/c2')
import rapatch as R
import pefile
from keystone import Ks, KS_ARCH_X86, KS_MODE_32

STOCK = root + '/build/c2/stock'
CFG = R.END - 0x200 - 0x100           # config table: 24-byte records {name[20], prio}
MAXSPECS = 9


def cfg_bytes(specs):
    """The config table for NAME=PRIO specs, zero-padded to its fixed size (prioscan.py rewrites only these
    bytes of a built C2.DLL per compile, at the offset build() returns)."""
    assert len(specs) <= MAXSPECS, specs
    cfg = b''
    for sp in specs:
        n, v = sp.rsplit('=', 1)
        if n.startswith('@'):            # @<lr hex>: one live range by its pointer (temps, constants)
            n = b'\1\0\0\0' + int(n[1:], 16).to_bytes(4, 'little')
        else:
            assert len(n) < 20, n
            n = n.encode()
        cfg += n.ljust(20, b'\0') + int(v).to_bytes(4, 'little', signed=True)
    return cfg.ljust(24 * (MAXSPECS + 1), b'\0')


def force_hook(s):
    return (0x1072215B, 6, f"""
      mov ebx, dword ptr [esp+0x18]
      mov edx, dword ptr [ebx]
      {R.name_of('edx', s['Q'])}
      mov esi, {CFG:#x}
    FL0:
      cmp byte ptr [esi], 0
      je FDONE
      cmp byte ptr [esi], 1
      jne FNM
      mov ecx, dword ptr [esi+4]
      cmp ecx, dword ptr [esp+0x18]
      je FMATCH
      jmp FNEXT
    FNM:
      mov edi, esi
      mov edx, eax
    FL1:
      mov cl, byte ptr [edi]
      test cl, cl
      je FMATCH
      cmp cl, byte ptr [edx]
      jne FNEXT
      inc edi
      inc edx
      jmp FL1
    FMATCH:
      mov ecx, dword ptr [esi+20]
      mov ebx, dword ptr [esp+0x18]
      mov dword ptr [ebx+0xc], ecx
      jmp FDONE
    FNEXT:
      add esi, 24
      jmp FL0
    FDONE:""", "push ebx\nmov bl, byte ptr [ecx+5]\nmov eax, edx", 0x10722161)

def build(src, dst, specs=()):
    """Write the patched C2.DLL to dst; returns the file offset of the config table."""
    pe = pefile.PE(src)
    d = bytearray(open(src, 'rb').read())
    def put(va, b):
        o = pe.get_offset_from_rva(va - R.BASE)
        d[o:o + len(b)] = b
    ks = Ks(KS_ARCH_X86, KS_MODE_32)
    s, va = {}, R.END - 0x200
    for k, t in R.STRS:
        s[k] = va; put(va, t.encode() + b'\0'); va += len(t) + 1
    put(CFG, cfg_bytes(specs))
    va = R.CAVE
    for at, n, body, orig, back in R.hooks(s) + [force_hook(s)]:
        code = bytes(ks.asm(f"pushfd\npushad\n{body}\npopad\npopfd\n{orig}\njmp {back:#x}", va)[0])
        put(va, code)
        j = bytes(ks.asm(f"jmp {va:#x}", at)[0])
        o = pe.get_offset_from_rva(at - R.BASE)
        d[o:o + n] = j + b'\x90' * (n - len(j))
        va += len(code) + 15 & ~15
    assert va < CFG, hex(va)
    open(dst, 'wb').write(d)
    return pe.get_offset_from_rva(CFG - R.BASE)


def link_tree(tree):
    """<tree>/VC98/{Bin,Include}, Common linked to the stock tree, except C2.DLL; returns that DLL's path."""
    b = os.path.join(tree, 'VC98', 'Bin'); os.makedirs(b, exist_ok=True)
    sb = os.path.join(STOCK, 'VC98', 'Bin')
    for f in os.listdir(sb):
        if f.upper() != 'C2.DLL' and not os.path.lexists(os.path.join(b, f)):
            os.symlink(os.path.realpath(os.path.join(sb, f)), os.path.join(b, f))
    for sub in (('VC98', 'Include'), ('Common',)):
        t = os.path.join(tree, *sub)
        if not os.path.lexists(t): os.symlink(os.path.realpath(os.path.join(STOCK, *sub)), t)
    return os.path.join(b, 'C2.DLL')


def stock_c2():
    return os.path.realpath(os.path.join(STOCK, 'VC98', 'Bin', 'C2.DLL'))


if __name__ == '__main__':
    tree, specs = sys.argv[1], sys.argv[2:]
    build(stock_c2(), link_tree(tree), specs)
    print(tree)
