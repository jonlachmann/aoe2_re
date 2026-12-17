#!/usr/bin/env python3
"""Build build/c2/ranames: a C2.DLL whose register allocator names every colour decision (docs/c2_tools.md).

Our own patch. The hook sites are the ones gta2_re reversed (refs/gta2_re/Scripts/regalloc/README.md) plus the
score loop of the select function 0x107233B6; the code is written here. It starts from the stock C2.DLL, only
adds logging (stderr), and the generated code is unchanged. Raw lines:

  @D lr= line= cnt= sym= k= | name   the web pass binds a definition to live range lr (0x1071A7EE; runs before
                                     the function's @F; cnt = the tie counter there)
  @F <function>                      colour pass starts (0x1071ACDF)
  @O lr= reg= wt=                    select: lr's own preference for reg (score -= wt)
  @N lr= nb= reg= wt= prio= k= c= | name   select: neighbour nb prefers reg (score += wt)
  @X lr= nb= reg= w= prio= k= c= | name    select: neighbour nb can only use reg (score += 100*w, w = [nb+0x3C])
  @R lr= sym= k= prio= tie= w= cls= reg= s=<8 scores> c= | name   the decision (end of select, 0x1072353B)
  @E lr= line=                       an instruction that defines lr now (walk of the function after @R)
  @L reg= via= cur= x= line=         a local pick of the code generator (0x1072EE00)
  @B block                           the load-split pass (0x10723BFD, VC6's Riscify) starts a block; it walks each
                                     block BACKWARDS, its cursor 0x107AC2DC reset here (next call starts at eax)
  @G reg= cur= op= line= ins= byte=  that pass asked GetReg 0x10729437 for a register for instruction ins (opcode
                                     op, flag 0x400: add/sub/cmp/test/push/...): reg (0 = none), cur = its cursor
                                     after the call (= reg's index; set by every call); byte=1: the byte retry
  @S reg= ins= line=                 the memory operand of ins was split into a load of reg (`mov reg,[m]; op ..reg`)
  @U busy=                           (just before each @G) the registers GetReg had to skip as busy/conflicting:
                                     bit n = C2 register n (2 eax, 4 ecx, 8 edx, 0x10 ebx, 0x40 ebp, 0x80 esi, 0x100 edi)

A live range's [lr] is its symbol record (0x1071EFAE sets it); the record's [0] is the front-end symbol whose
listing name (`_this$`, `_t$2848`, `?g_664520@@..`) comes from C2's 0x10731B0E. Compiler temps have none
(`?`). A constant (kind 0xD) has no name; c is its value ([[sym+0x28]+0x18]). Lines are C2's, relative to the
function's opening brace; c2.py maps them to file lines. Registers: 1 eax 2 ecx 3 edx 4 ebx 5 esp 6 ebp 7 esi 8 edi.

    ./venv/bin/python Scripts/c2/rapatch.py <stock C2.DLL> <out C2.DLL>     (c2.py setup does this)
"""
import os
import sys

import pefile
from keystone import Ks, KS_ARCH_X86, KS_MODE_32

BASE = 0x10700000
IOB, FFLUSH, VFPRINTF = 0x107A0074, 0x107A0094, 0x107A00C4   # msvcrt imports: _iob, fflush, vfprintf
FNAME, INDIR = 0x1073FFC7, 0x10783BCF   # function name (ecx sym, edx 1); follow an indirect symbol
SYMNAME = 0x10731B0E                    # ecx = symbol -> eax = listing name (static buffer)
SCORE = 0x1079D868                      # s32 score[9] of the select function
CURSOR, RRLIST = 0x1079D710, 0x107ADFF4
CAVE, END = 0x10798400, 0x10799000      # zero padding at the end of .text
CTX = 0x107AEF00                        # 2 spare dwords in .databe (past its virtual size, same page)


def pr(fmt, args, base=0x24):
    """printf(stderr, fmt, args...). args are asm operands, first argument first; `S+n` is [esp+n] as seen at
    the hook (before our pushfd/pushad, so +base)."""
    out, n = [], 0
    for a in reversed(args):
        if a.startswith("S+"):
            a = f"dword ptr [esp+{base + int(a[2:], 0) + 4 * n:#x}]"
        out.append(f"push {a}")
        n += 1
    out += ["mov eax, esp", "push eax", f"push {fmt:#x}", f"mov eax, dword ptr [{IOB:#x}]", "add eax, 0x40",
            "push eax", f"call dword ptr [{VFPRINTF:#x}]", f"add esp, {12 + 4 * n:#x}",
            f"mov eax, dword ptr [{IOB:#x}]", "add eax, 0x40", "push eax", f"call dword ptr [{FFLUSH:#x}]",
            "add esp, 4"]
    return "\n".join(out)


_n = [0]


def lbl():
    _n[0] += 1
    return f"L{_n[0]}"


def name_of(reg_sym, fallback):
    """eax = listing name of the symbol in reg_sym (kinds 1..9), else fallback string; clobbers ecx/edx."""
    e = lbl()
    return f"""
      mov eax, {fallback:#x}
      test {reg_sym}, {reg_sym}
      je {e}
      mov ecx, dword ptr [{reg_sym}]
      test ecx, ecx
      je {e}
      cmp byte ptr [ecx+4], 1
      jne {e}
      call {SYMNAME:#x}
    {e}:"""


def nb_name(s):
    """eax = name of neighbour ebp's symbol, ebx = its kind word (0 if none), ecx = a constant's value."""
    e, e2, e3 = lbl(), lbl(), lbl()
    return f"""
      mov edx, dword ptr [ebp]
      xor ebx, ebx
      test edx, edx
      je {e}
      mov ebx, dword ptr [edx+4]
    {e}:
      {name_of('edx', s['Q'])}
      mov ecx, dword ptr [ebp]
      test ecx, ecx
      je {e2}
      cmp byte ptr [ecx+4], 0xd
      jne {e3}
      mov ecx, dword ptr [ecx+0x28]
      test ecx, ecx
      je {e2}
      mov ecx, dword ptr [ecx+0x18]
      jmp {e2}
    {e3}:
      xor ecx, ecx
    {e2}:
"""


def hooks(s):
    """(address, bytes replaced, body, resume address). The body runs inside pushfd/pushad; the replaced
    instructions are appended after popad/popfd."""
    regs = "\n".join(f"push dword ptr [{SCORE + 4 * r:#x}]" for r in range(8, 0, -1))
    return [
        # colour pass entry: ecx = function context, [ecx] = function symbol
        (0x1071ACDF, 5, f"""
          mov ecx, dword ptr [ecx]
          test word ptr [ecx+0x36], 0x1000
          je X2
          call {INDIR:#x}
          mov ecx, eax
        X2:
          mov edx, 1
          call {FNAME:#x}
          {pr(s['F'], ['eax'])}
          mov eax, dword ptr [esp+0x18]
          mov dword ptr [{CTX:#x}], eax""", "mov eax, dword ptr [0x1079d854]", 0x1071ACE4),
        # web binding: ebp = operand, esi = symbol, edi = live range, eax = tie counter, [esp+0x14] = instruction
        (0x1071A7EE, 6, f"""
          mov edx, dword ptr [edi]
          {name_of('edx', s['Q'])}
          mov ecx, dword ptr [esp+0x24+0x14]
          movzx ecx, word ptr [ecx+0x10]
          mov edx, dword ptr [edi]
          xor ebx, ebx
          test edx, edx
          je X8
          mov ebx, dword ptr [edx+4]
        X8:
          mov ebp, dword ptr [esp+0x1c]
          {pr(s['D'], ['edi', 'ecx', 'ebp', 'edx', 'ebx', 'eax'])}""", "mov dword ptr [edi+0x40], eax\nmov eax, dword ptr [ecx+4]",
         0x1071A7F4),
        # select, own preferences: eax = entry {next, register record, weight}, ebx = lr
        (0x107233F3, 6, f"""
          mov ecx, dword ptr [eax+4]
          {pr(s['O'], ['ebx', 'dword ptr [ecx+0x1c]', 'dword ptr [eax+8]'])}""",
         "mov ecx, dword ptr [eax+4]\nmov edx, dword ptr [eax+8]", 0x107233F9),
        # select, a neighbour's preference: esi = entry, edi = register, ebp = neighbour, [esp+0x14] = lr
        (0x10723458, 10, nb_name(s) + pr(s['N'], ['S+0x14', 'ebp', 'edi', 'dword ptr [esi+8]', 'dword ptr [ebp+0xc]',
                                              'ebx', 'ecx', 'eax']),
         "mov ecx, dword ptr [esi+8]\nmov eax, dword ptr [edi*4+0x1079d868]", 0x10723462),
        # select, a neighbour that can only use one register: esi = register, ebp = neighbour, [esp+0x1c] = its w
        (0x107234C4, 7, nb_name(s) + pr(s['X'], ['S+0x14', 'ebp', 'esi', 'S+0x1c', 'dword ptr [ebp+0xc]', 'ebx', 'ecx',
                                             'eax']),
         "mov eax, dword ptr [esp+0x1c]\nlea eax, [eax+eax*4]", 0x107234CB),
        # end of select: ebx = lr, edi = chosen register, [esp+0x10] = class. Prints @R, then one @E line per
        # instruction that defines lr (walks the whole function: [ctx+8] -> blocks, [blk+0x1c] -> instructions)
        (0x1072353B, 9, f"""
          xor esi, esi
          mov edx, dword ptr [ebx]
          mov eax, {s['Q']:#x}
          test edx, edx
          je X3
          cmp byte ptr [edx+4], 0xd
          jne X4
          mov eax, dword ptr [edx+0x28]
          test eax, eax
          je X6
          mov esi, dword ptr [eax+0x18]
        X6:
          mov eax, {s['B']:#x}
          jmp X3
        X4:
          {name_of('edx', s['Q'])}
        X3:
          mov edx, dword ptr [ebx]
          push eax
          push esi
          {regs}
          push edi
          push dword ptr [esp+0x24+0x10+4*11]
          push dword ptr [ebx+0x3c]
          push dword ptr [ebx+0x40]
          push dword ptr [ebx+0x0c]
          xor eax, eax
          test edx, edx
          je X5
          mov eax, dword ptr [edx+4]
        X5:
          push eax
          push edx
          push ebx
          {pr(s['R'], [], 0)}
          add esp, 4*18
          mov eax, dword ptr [{CTX:#x}]
          test eax, eax
          je W9
          mov eax, dword ptr [eax+8]
          test eax, eax
          je W9
          mov edx, dword ptr [eax+4]
          test edx, edx
          je W9
          mov edx, dword ptr [edx+0x20]
          mov dword ptr [{CTX + 4:#x}], edx
          mov eax, dword ptr [eax]
          test eax, eax
          je W9
          mov eax, dword ptr [eax+0x1c]
          test eax, eax
          je W9
          mov esi, dword ptr [eax]
          mov ebp, 100000
        W1:
          test esi, esi
          je W9
          cmp esi, dword ptr [{CTX + 4:#x}]
          je W9
          cmp byte ptr [esi+8], 12
          je W2
          cmp byte ptr [esi+8], 14
          jne W5
        W2:
          mov edi, dword ptr [esi+0x1c]
        W3:
          test edi, edi
          je W5
          cmp dword ptr [edi+0x18], ebx
          jne W4
          movzx eax, word ptr [esi+0x10]
          {pr(s['E'], ['ebx', 'eax'])}
        W4:
          mov edi, dword ptr [edi]
          jmp W3
        W5:
          mov esi, dword ptr [esi]
          dec ebp
          jne W1
        W9:""", "lea eax, [edi*8]\nsub eax, edi", 0x10723544),
        # local pick: ecx = register, edx = temp, [esp] = caller
        (0x1072EE00, 10, f"""
          mov eax, dword ptr [{CURSOR:#x}]
          sub eax, {RRLIST:#x}
          sar eax, 2
          mov ebx, dword ptr [0x107ac354]
          mov esi, dword ptr [{CTX:#x}]
          test esi, esi
          je X7
          sub ebx, dword ptr [esi+0x24]
        X7:
          {pr(s['L'], ['ecx', 'S+0', 'eax', 'edx', 'ebx'])}""",
         "push esi\nmov esi, ecx\nmov dword ptr [esi*4+0x1079d6ec], edx", 0x1072EE0A),
        # per-block load split (VC6's Riscify, pass 0x10723BFD, a backward walk of each block): GetReg 0x10729437
        # returned eax for the instruction ebp (opcode flag 0x400); its own cursor 0x107AC2DC, reset per block
        (0x10723E8D, 10, getreg(s, 0, "ebp"), "mov esi, eax\ntest esi, esi\nje 0x10723d38", 0x10723E97),
        (0x10723F63, 6, getreg(s, 1, "S+0x10"), "mov esi, eax\ntest esi, esi\njne 0x10723f0b", 0x10723F69),
        # a block starts in that walk (its cursor is reset to the last entry, so the next call starts at eax)
        (0x10723C7B, 6, pr(s['K'], []), "mov dword ptr [0x107ac2dc], edx", 0x10723C81),
        # the split itself: a memory operand of instruction [esp+0x10] is loaded into esi (CopyOperand call)
        (0x10723F0B, 6, f"""
          mov ebx, dword ptr [0x107ac354]
          mov eax, dword ptr [{CTX:#x}]
          test eax, eax
          je S1
          sub ebx, dword ptr [eax+0x24]
        S1:
          {pr(s['S'], ['esi', 'S+0x10', 'ebx'])}""", "mov ecx, dword ptr [esp+0x10]\nxor edx, edx", 0x10723F11),
    ]


def getreg(s, byte, ins):
    """@G line for a GetReg return: eax = register, ins = the instruction (ebp at the first call; the byte retry
    has the register in ebp and the instruction in [esp+0x10]). First an @U line: the busy set GetReg was given
    (ecx at the call: ebx at the first site, [esp+0x18] at the retry), a sparse bitset whose first chunk (base 0)
    holds the register bits (1 << n, n = C2's register number)."""
    return f"""
          mov ecx, {"dword ptr [esp+0x3c]" if byte else "dword ptr [esp+0x10]"}
          xor edx, edx
          mov ecx, dword ptr [ecx]
          test ecx, ecx
          je U1
          cmp dword ptr [ecx], 0
          jne U1
          mov edx, dword ptr [ecx+8]
        U1:
          {pr(s['U'], ['edx'])}
          mov eax, dword ptr [esp+0x1c]
          mov ebx, dword ptr [0x107ac354]
          mov esi, dword ptr [{CTX:#x}]
          test esi, esi
          je G1
          sub ebx, dword ptr [esi+0x24]
        G1:
          mov ecx, {"dword ptr [esp+0x34]" if ins != "ebp" else "ebp"}
          mov ecx, dword ptr [ecx+4]
          mov edx, dword ptr [0x107ac2dc]
          {pr(s['G'], ['eax', 'edx', 'ecx', 'ebx', ins, str(byte)])}"""


STRS = [("F", "@F %s\n"), ("D", "@D lr=%x line=%d cnt=%d sym=%x k=%x | %s\n"), ("O", "@O lr=%x reg=%d wt=%d\n"),
        ("N", "@N lr=%x nb=%x reg=%d wt=%d prio=%d k=%x c=%x | %s\n"), ("X", "@X lr=%x nb=%x reg=%d w=%d prio=%d k=%x c=%x | %s\n"),
        ("R", "@R lr=%x sym=%x k=%x prio=%d tie=%d w=%d cls=%d reg=%d s=%d %d %d %d %d %d %d %d c=%x | %s\n"),
        ("E", "@E lr=%x line=%d\n"), ("B", "#const"), ("Q", "?"),
        ("L", "@L reg=%d via=%08x cur=%d x=%08x line=%d\n"),
        ("G", "@G reg=%d cur=%d op=%x line=%d ins=%x byte=%d\n"), ("S", "@S reg=%d ins=%x line=%d\n"), ("U", "@U busy=%x\n"),
        ("K", "@B block\n")]


def build(src, dst):
    pe = pefile.PE(src)
    d = bytearray(open(src, "rb").read())

    def put(va, b):
        o = pe.get_offset_from_rva(va - BASE)
        assert not any(d[o:o + len(b)]) or va < CAVE, hex(va)
        d[o:o + len(b)] = b

    ks = Ks(KS_ARCH_X86, KS_MODE_32)
    s, va = {}, END - 0x200
    for k, t in STRS:
        s[k] = va
        put(va, t.encode() + b"\0")
        va += len(t) + 1
    assert va < END
    va = CAVE
    for at, n, body, orig, back in hooks(s):
        code = bytes(ks.asm(f"pushfd\npushad\n{body}\npopad\npopfd\n{orig}\njmp {back:#x}", va)[0])
        put(va, code)
        j = bytes(ks.asm(f"jmp {va:#x}", at)[0])
        o = pe.get_offset_from_rva(at - BASE)
        d[o:o + n] = j + b"\x90" * (n - len(j))
        va += len(code) + 15 & ~15
    assert va < END - 0x200, hex(va)
    open(dst, "wb").write(d)


if __name__ == "__main__":
    build(*sys.argv[1:3])
