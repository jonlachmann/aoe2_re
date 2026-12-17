#!/usr/bin/env python3
"""rrshift: the what-if round-robin hook. Builds build/c2/rrwhatif, the ranames C2.DLL (Scripts/c2/rapatch.py,
all its logging) plus three hooks that shift the rr cursor of one function at chosen picks
(docs/c2_tools.md "pickwhatif"). Used by Scripts/c2/pickwhatif.py; `c2.py raw rrwhatif <file.cpp>` works too.

Control: the environment variable RRSHIFT (wine passes it through to cl.exe), read once per compile:

    RRSHIFT="F N1 K1 [N2 K2 ...]"    (decimal, spaces; up to 8 pairs)

  F  the function's ordinal in the TU: the number of local-allocator starts (0x10723B6F, where C2 resets the rr
     cursor to eax once per function) so far, 1-based. Each start logs `@W fn=<F>` in this tree.
  N  a pick index: the number of local picks (`@L` lines, rr/pref/any, = pickdiff's row number) the function made
     before. The first rr scan (0x1072EB6A: the cursor is read, then eax/ecx/edx are scanned from it) made when
     at least N picks were made gets the shift, once. So N can name a pref pick: the shift lands on the next rr.
  K  steps to advance the cursor (eax -> ecx -> edx -> eax) before that scan; 1 = as if the function had made one
     more rr pick just before, 2 = one fewer (mod 3). Each applied shift logs `@W shift at=<picks> n=<N> k=<K>
     cur=<cursor index after>`.

Without RRSHIFT (or an empty/unparsable one) the hooks only count and log `@W fn=`: the code is the stock
compiler's (checked by `pickwhatif.py --identity`).

    ./venv/bin/python Scripts/c2/rrshift.py [<tree dir>]     (default build/c2/rrwhatif)
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import rapatch as R  # noqa: E402

import pefile  # noqa: E402
from keystone import Ks, KS_ARCH_X86, KS_MODE_32  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(HERE))
STOCK = os.path.join(ROOT, "build", "c2", "stock")
GETENV, STRTOL = 0x107A007C, 0x107A00D4       # msvcrt imports of C2.DLL
RESET = 0x10723B6F                            # mov [cursor], eax entry (per function, 10 bytes)
SCAN = 0x1072EB6A                             # mov esi, [cursor] (6 bytes): the rr scan starts
PICK = 0x1072EE00                             # the local pick record (rapatch's @L hook)
ST = 0x107AEF40                               # state in .databe past its virtual size (rapatch's CTX is 0x107AEF00)
INIT, ON, FT, FN, CNT, NE, END_ = (ST + 4 * i for i in range(7))
TAB = ST + 0x20                               # 8 x {N, K, applied}
STRBASE = R.END - 0x380                       # our strings (rapatch: END-0x200.., raforce: END-0x300)
WSTR = [("env", "RRSHIFT"), ("fn", "@W fn=%d\n"), ("sh", "@W shift at=%d n=%d k=%d cur=%d\n")]


def hooks(s, w):
    init = f"""
      cmp dword ptr [{INIT:#x}], 0
      jne WI9
      mov dword ptr [{INIT:#x}], 1
      push {w['env']:#x}
      call dword ptr [{GETENV:#x}]
      add esp, 4
      test eax, eax
      je WI9
      mov esi, eax
      push 10
      push {END_:#x}
      push esi
      call dword ptr [{STRTOL:#x}]
      add esp, 12
      mov edx, dword ptr [{END_:#x}]
      cmp edx, esi
      je WI9
      mov dword ptr [{FT:#x}], eax
      mov esi, edx
      mov edi, {TAB:#x}
      xor ebx, ebx
    WI1:
      cmp ebx, 8
      jae WI8
      push 10
      push {END_:#x}
      push esi
      call dword ptr [{STRTOL:#x}]
      add esp, 12
      mov edx, dword ptr [{END_:#x}]
      cmp edx, esi
      je WI8
      mov dword ptr [edi], eax
      mov esi, edx
      push 10
      push {END_:#x}
      push esi
      call dword ptr [{STRTOL:#x}]
      add esp, 12
      mov edx, dword ptr [{END_:#x}]
      cmp edx, esi
      je WI8
      mov dword ptr [edi+4], eax
      mov esi, edx
      add edi, 12
      inc ebx
      jmp WI1
    WI8:
      mov dword ptr [{NE:#x}], ebx
      test ebx, ebx
      je WI9
      mov dword ptr [{ON:#x}], 1
    WI9:"""
    reset = init + f"""
      inc dword ptr [{FN:#x}]
      mov dword ptr [{CNT:#x}], 0
      mov edi, {TAB + 8:#x}
      mov ecx, 8
    WR1:
      mov dword ptr [edi], 0
      add edi, 12
      dec ecx
      jne WR1
      {R.pr(w['fn'], [f'dword ptr [{FN:#x}]'])}"""
    shift = f"""
      cmp dword ptr [{ON:#x}], 0
      je QAD
      mov eax, dword ptr [{FN:#x}]
      cmp eax, dword ptr [{FT:#x}]
      jne QAD
      mov edi, {TAB:#x}
      mov ebx, dword ptr [{NE:#x}]
    QAL:
      test ebx, ebx
      je QAD
      cmp dword ptr [edi+8], 0
      jne QAN
      mov eax, dword ptr [{CNT:#x}]
      cmp eax, dword ptr [edi]
      jl QAN
      mov dword ptr [edi+8], 1
      mov ecx, dword ptr [edi+4]
    QAS:
      test ecx, ecx
      jle QAP
      mov eax, dword ptr [{R.CURSOR:#x}]
      add eax, 4
      mov edx, dword ptr [eax]
      test edx, edx
      je QAW
      cmp edx, 4
      jb QAK
    QAW:
      mov eax, {R.RRLIST:#x}
    QAK:
      mov dword ptr [{R.CURSOR:#x}], eax
      dec ecx
      jmp QAS
    QAP:
      mov eax, dword ptr [{R.CURSOR:#x}]
      sub eax, {R.RRLIST:#x}
      sar eax, 2
      {R.pr(w['sh'], [f'dword ptr [{CNT:#x}]', 'dword ptr [edi]', 'dword ptr [edi+4]', 'eax'])}
    QAN:
      add edi, 12
      dec ebx
      jmp QAL
    QAD:"""
    out = []
    for at, n, body, orig, back in R.hooks(s):
        if at == PICK:              # count every local pick of the function (after rapatch's @L line)
            body = body + f"\n      inc dword ptr [{CNT:#x}]"
        out.append((at, n, body, orig, back))
    out.append((RESET, 10, reset, f"mov dword ptr [{R.CURSOR:#x}], {R.RRLIST:#x}", RESET + 10))
    out.append((SCAN, 6, shift, f"mov esi, dword ptr [{R.CURSOR:#x}]", SCAN + 6))
    return out


def build(src, dst):
    pe = pefile.PE(src)
    d = bytearray(open(src, "rb").read())

    def put(va, b):
        o = pe.get_offset_from_rva(va - R.BASE)
        d[o:o + len(b)] = b

    st = pe.get_offset_from_rva(ST - R.BASE)
    assert not any(d[st:st + 0x80]), "state area not zero"
    ks = Ks(KS_ARCH_X86, KS_MODE_32)
    s, va = {}, R.END - 0x200
    for k, t in R.STRS:
        s[k] = va
        put(va, t.encode() + b"\0")
        va += len(t) + 1
    w, va = {}, STRBASE
    for k, t in WSTR:
        w[k] = va
        put(va, t.encode() + b"\0")
        va += len(t) + 1
    assert va < R.END - 0x300
    va = R.CAVE
    for at, n, body, orig, back in hooks(s, w):
        code = bytes(ks.asm(f"pushfd\npushad\n{body}\npopad\npopfd\n{orig}\njmp {back:#x}", va)[0])
        put(va, code)
        j = bytes(ks.asm(f"jmp {va:#x}", at)[0])
        o = pe.get_offset_from_rva(at - R.BASE)
        d[o:o + n] = j + b"\x90" * (n - len(j))
        va += len(code) + 15 & ~15
    assert va < STRBASE, hex(va)
    open(dst, "wb").write(d)


def make_tree(tree=None):
    """build/c2/rrwhatif: stock tree links + our C2.DLL (rebuilt when this file or rapatch.py is newer)."""
    tree = tree or os.path.join(ROOT, "build", "c2", "rrwhatif")
    b = os.path.join(tree, "VC98", "Bin")
    dll = os.path.join(b, "C2.DLL")
    srcs = [os.path.abspath(__file__), os.path.join(HERE, "rapatch.py")]
    if os.path.exists(dll) and os.path.getmtime(dll) > max(os.path.getmtime(x) for x in srcs):
        return tree
    sb = os.path.join(STOCK, "VC98", "Bin")
    if not os.path.isdir(sb):
        sys.exit("no build/c2/stock: run ./venv/bin/python Scripts/c2/c2.py setup")
    os.makedirs(b, exist_ok=True)
    for f in os.listdir(sb):
        if f.upper() != "C2.DLL" and not os.path.lexists(os.path.join(b, f)):
            os.symlink(os.path.realpath(os.path.join(sb, f)), os.path.join(b, f))
    for sub in (("VC98", "Include"), ("Common",)):
        t = os.path.join(tree, *sub)
        if not os.path.lexists(t):
            os.symlink(os.path.realpath(os.path.join(STOCK, *sub)), t)
    build(os.path.realpath(os.path.join(sb, "C2.DLL")), dll + ".new")
    os.replace(dll + ".new", dll)
    return tree


if __name__ == "__main__":
    print(make_tree(sys.argv[1] if len(sys.argv) > 1 else None))
