// this_cod_asm — the unmarked hand-written MASM helpers of the THIS_COD section
// (0x610000-0x61C000), transcribed as naked __asm by Scripts/asm_band.py --this-cod.
// Not decompiled (not compiler output). Regenerate, don't edit.
#include "Function.hpp"
#ifndef MATCHED_NATIVE
extern "C" {
void Asm_617461();
void Asm_6197C0();
void Asm_619860();
void Asm_6198A0();
void Asm_619940();
void Asm_619980();
void Asm_619A00();
void Asm_619BC0();
void Asm_619DE0();
void Asm_61AB40();
void Asm_61B100();
void Asm_61B1A0();
void Asm_61B1E0();
void Asm_61B3E0();
void Asm_61B740();

MATCH_FUNC(0x617461)
__declspec(naked) void Asm_617461()
{
    __asm {
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0x45
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0x1B
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0x85
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0xB3
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0x3E
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0xA9
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0x26
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0xEA
        _emit 0x01
        _emit 0x61
        _emit 0x00
        _emit 0xD2
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0x4F
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0xDE
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0x69
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0x7D
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0x0F
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0xFF
        _emit 0x01
        _emit 0x61
        _emit 0x00
        _emit 0x03
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0x45
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0x1B
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0x85
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0xB3
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0x3E
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0xA9
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0x26
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0xEA
        _emit 0x01
        _emit 0x61
        _emit 0x00
        _emit 0xD2
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0x4F
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0xDE
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0x69
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0x7D
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0x0F
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0xFF
        _emit 0x01
        _emit 0x61
        _emit 0x00
        _emit 0x03
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0x45
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0x1B
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0x85
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0xB3
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0x3E
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0xA9
        _emit 0x02
        _emit 0x61
        _emit 0x00
        _emit 0x26
        _emit 0x03
        _emit 0x61
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x61
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x61
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x61
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x61
        _emit 0x00
        _emit 0x83
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0x9B
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0x83
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0x9B
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0xB3
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0xD0
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0xB3
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0xF1
        _emit 0x04
        _emit 0x61
        _emit 0x00
        _emit 0x14
        _emit 0x05
        _emit 0x61
        _emit 0x00
        _emit 0x37
        _emit 0x05
        _emit 0x61
        _emit 0x00
        _emit 0x5B
        _emit 0x05
        _emit 0x61
        _emit 0x00
        _emit 0x8A
        _emit 0x05
        _emit 0x61
        _emit 0x00
        _emit 0xB9
        _emit 0x05
        _emit 0x61
        _emit 0x00
        _emit 0xD6
        _emit 0x05
        _emit 0x61
        _emit 0x00
        _emit 0x0C
        _emit 0x06
        _emit 0x61
        _emit 0x00
        _emit 0x40
        _emit 0x06
        _emit 0x61
        _emit 0x00
        _emit 0x75
        _emit 0x06
        _emit 0x61
        _emit 0x00
        _emit 0xA4
        _emit 0x06
        _emit 0x61
        _emit 0x00
        _emit 0xDF
        _emit 0x06
        _emit 0x61
        _emit 0x00
        _emit 0x19
        _emit 0x07
        _emit 0x61
        _emit 0x00
        _emit 0x48
        _emit 0x07
        _emit 0x61
        _emit 0x00
        _emit 0x7C
        _emit 0x07
        _emit 0x61
        _emit 0x00
        _emit 0xBD
        _emit 0x07
        _emit 0x61
        _emit 0x00
        _emit 0xF1
        _emit 0x07
        _emit 0x61
        _emit 0x00
        _emit 0x32
        _emit 0x08
        _emit 0x61
        _emit 0x00
        _emit 0x6C
        _emit 0x08
        _emit 0x61
        _emit 0x00
        _emit 0xA7
        _emit 0x08
        _emit 0x61
        _emit 0x00
        _emit 0xED
        _emit 0x08
        _emit 0x61
        _emit 0x00
        _emit 0x33
        _emit 0x09
        _emit 0x61
        _emit 0x00
        _emit 0xCE
        _emit 0x0A
        _emit 0x61
        _emit 0x00
        _emit 0xAA
        _emit 0x0B
        _emit 0x61
        _emit 0x00
        _emit 0x96
        _emit 0x0C
        _emit 0x61
        _emit 0x00
        _emit 0x05
        _emit 0x0A
        _emit 0x61
        _emit 0x00
        _emit 0xFC
        _emit 0x0B
        _emit 0x61
        _emit 0x00
        _emit 0xE9
        _emit 0x0C
        _emit 0x61
        _emit 0x00
        _emit 0x54
    }
}

MATCH_FUNC(0x6197C0)
__declspec(naked) void Asm_6197C0()
{
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        mov esi, dword ptr [ebp+8]
        mov eax, dword ptr [esi]
        mov ebx, dword ptr [esi+4]
        mov ecx, dword ptr [esi+8]
        mov edx, dword ptr [esi+0xc]
        _emit 0xA3
        _emit 0x60
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89
        _emit 0x1D
        _emit 0x64
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89
        _emit 0x0D
        _emit 0x68
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89
        _emit 0x15
        _emit 0x6C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov eax, dword ptr [esi+0x10]
        mov ebx, dword ptr [esi+0x14]
        mov ecx, dword ptr [esi+0x18]
        mov edx, dword ptr [esi+0x1c]
        _emit 0xA3
        _emit 0x70
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89
        _emit 0x1D
        _emit 0x74
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89
        _emit 0x0D
        _emit 0x78
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89
        _emit 0x15
        _emit 0x7C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

MATCH_FUNC(0x619860)
__declspec(naked) void Asm_619860()
{
    __asm {
        push ebp
        mov ebp, esp
        mov eax, dword ptr [ebp+8]
        mov cl, al
        mov ah, al
        bswap eax
        mov al, cl
        mov ah, cl
        _emit 0xA3
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3
        _emit 0x58
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3
        _emit 0x5C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        pop ebp
        ret
    }
}

MATCH_FUNC(0x6198A0)
__declspec(naked) void Asm_6198A0()
{
    __asm {
        push ebp
        mov ebp, esp
        mov eax, dword ptr [ebp+8]
        mov cl, al
        mov ah, al
        bswap eax
        mov al, cl
        mov ah, cl
        _emit 0xA3
        _emit 0x58
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov eax, dword ptr [ebp+0xc]
        mov cl, al
        mov ah, al
        bswap eax
        mov al, cl
        mov ah, cl
        _emit 0xA3
        _emit 0x5C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        pop ebp
        ret
    }
}

MATCH_FUNC(0x619940)
__declspec(naked) void Asm_619940()
{
    __asm {
        push ebp
        mov ebp, esp
        mov eax, dword ptr [ebp+8]
        mov cl, al
        mov ah, al
        bswap eax
        mov al, cl
        mov ah, cl
        _emit 0xA3
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov eax, dword ptr [ebp+0xc]
        mov cl, al
        mov ah, al
        bswap eax
        mov al, cl
        mov ah, cl
        _emit 0xA3
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        pop ebp
        ret
    }
}

MATCH_FUNC(0x619980)
__declspec(naked) void Asm_619980()
{
    __asm {
        push ebp
        mov ebp, esp
        mov eax, 0
        cmp dword ptr [ebp+8], 0
        je L619991
        or eax, 1
    L619991:
        cmp dword ptr [ebp+0xc], 0
        je L61999A
        or eax, 2
    L61999A:
        _emit 0xA3
        _emit 0x9C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        pop ebp
        ret
    }
}

MATCH_FUNC(0x619A00)
__declspec(naked) void Asm_619A00()
{
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        mov eax, dword ptr [ebp+0x10]
        _emit 0x3B
        _emit 0x05
        _emit 0x80
        _emit 0x40
        _emit 0x77
        _emit 0x00
        jl L619BBA
        _emit 0x3B
        _emit 0x05
        _emit 0x84
        _emit 0x40
        _emit 0x77
        _emit 0x00
        jg L619BBA
        mov eax, dword ptr [ebp+8]
        mov ebx, dword ptr [ebp+0xc]
        cmp eax, ebx
        jle L619A32
        xchg eax, ebx
        mov dword ptr [ebp+8], eax
        mov dword ptr [ebp+0xc], ebx
    L619A32:
        _emit 0x3B
        _emit 0x1D
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        jl L619BBA
        _emit 0x3B
        _emit 0x05
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        jg L619BBA
        _emit 0x3B
        _emit 0x05
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        jge L619A5A
        _emit 0xA1
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov dword ptr [ebp+8], eax
    L619A5A:
        _emit 0x3B
        _emit 0x1D
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        jle L619A6B
        _emit 0x8B
        _emit 0x1D
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov dword ptr [ebp+0xc], ebx
    L619A6B:
        mov ecx, dword ptr [ebp+0x10]
        _emit 0x8B
        _emit 0x35
        _emit 0x04
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov edi, dword ptr [esi+ecx*4]
        or edi, edi
        je L619BBA
        _emit 0x89
        _emit 0x3D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov edx, eax
        mov ecx, ebx
        sub ebx, eax
        inc ebx
        _emit 0x89
        _emit 0x1D
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xC7
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xBA
        _emit 0x9B
        _emit 0x61
        _emit 0x00
        _emit 0x8B
        _emit 0x35
        _emit 0x00
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov eax, dword ptr [ebp+0x10]
        mov eax, dword ptr [esi+eax*4]
        _emit 0xA3
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        add eax, edx
        _emit 0xA3
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
    L619AB4:
        cmp ecx, dword ptr [edi+8]
        jl L619BBA
        cmp edx, dword ptr [edi+0xc]
        jle L619ACD
        mov edi, dword ptr [edi]
        or edi, edi
        jne L619AB4
        jmp L619BBA
    L619ACD:
        cmp edx, dword ptr [edi+8]
        jl L619B12
        cmp ecx, dword ptr [edi+0xc]
        jg L619B12
        mov al, byte ptr [ebp+0x14]
        _emit 0x8B
        _emit 0x0D
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov ah, al
        mov edx, ecx
        shl eax, 0x10
        and edx, 0x7f
        cmp ecx, 0x80
        jl L619AF5
        or dl, 0x80
    L619AF5:
        _emit 0x8B
        _emit 0x3D
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov al, byte ptr [ebp+0x14]
        mov ebx, edi
        mov ah, al
        and ebx, 3
        or bl, byte ptr [edx+0x618300]
        jmp dword ptr [ebx*4+0x617700]
    L619B12:
        _emit 0x89
        _emit 0x3D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        jmp L619B3A
    L619B1A:
        _emit 0x8B
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov ebx, dword ptr [ebx]
        or ebx, ebx
        je L619BBA
        _emit 0x89
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xC7
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xBA
        _emit 0x9B
        _emit 0x61
        _emit 0x00
    L619B3A:
        _emit 0x8B
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov edi, dword ptr [ebp+8]
        mov edx, dword ptr [ebp+0xc]
        _emit 0x8B
        _emit 0x0D
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        cmp edx, dword ptr [ebx+8]
        jl L619BBA
        cmp edi, dword ptr [ebx+0xc]
        jg L619B1A
        xor eax, eax
        cmp edi, dword ptr [ebx+8]
        jge L619B64
        mov eax, dword ptr [ebx+8]
        sub eax, edi
        sub ecx, eax
    L619B64:
        _emit 0xA3
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        cmp edx, dword ptr [ebx+0xc]
        jle L619B7F
        mov eax, edx
        sub eax, dword ptr [ebx+0xc]
        sub ecx, eax
        _emit 0xC7
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x1A
        _emit 0x9B
        _emit 0x61
        _emit 0x00
    L619B7F:
        _emit 0x8B
        _emit 0x3D
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov al, byte ptr [ebp+0x14]
        mov edx, ecx
        mov ah, al
        and edx, 0x7f
        shl eax, 0x10
        cmp ecx, 0x80
        jl L619B9D
        or dl, 0x80
    L619B9D:
        _emit 0x03
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov al, byte ptr [ebp+0x14]
        mov ebx, edi
        mov ah, al
        and ebx, 3
        or bl, byte ptr [edx+0x618300]
        jmp dword ptr [ebx*4+0x617700]
    L619BBA:
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

MATCH_FUNC(0x619BC0)
__declspec(naked) void Asm_619BC0()
{
    __asm {
        _emit 0x55  // 619BC0: push ebp
        _emit 0x8B  // 619BC1: mov ebp, esp
        _emit 0xEC
        _emit 0x53  // 619BC3: push ebx
        _emit 0x56  // 619BC4: push esi
        _emit 0x57  // 619BC5: push edi
        _emit 0x8B  // 619BC6: mov eax, dword ptr [ebp + 0x10]
        _emit 0x45
        _emit 0x10
        _emit 0x8B  // 619BC9: mov ecx, dword ptr [ebp + 0x18]
        _emit 0x4D
        _emit 0x18
        _emit 0x33  // 619BCC: xor edx, edx
        _emit 0xD2
        _emit 0x8D  // 619BCE: lea ebx, [ecx + eax - 1]
        _emit 0x5C
        _emit 0x01
        _emit 0xFF
        _emit 0x3B  // 619BD2: cmp ebx, dword ptr [0x774080]
        _emit 0x1D
        _emit 0x80
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 619BD8: jl 0x61a6d4
        _emit 0x8C
        _emit 0xF6
        _emit 0x0A
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 619BDE: cmp eax, dword ptr [0x774084]
        _emit 0x05
        _emit 0x84
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 619BE4: jg 0x61a6d4
        _emit 0x8F
        _emit 0xEA
        _emit 0x0A
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 619BEA: cmp eax, dword ptr [0x774080]
        _emit 0x05
        _emit 0x80
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7D  // 619BF0: jge 0x619c04
        _emit 0x12
        _emit 0x8B  // 619BF2: mov edx, dword ptr [0x774080]
        _emit 0x15
        _emit 0x80
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 619BF8: sub edx, eax
        _emit 0xD0
        _emit 0x33  // 619BFA: xor eax, eax
        _emit 0xC0
        _emit 0x2B  // 619BFC: sub ecx, edx
        _emit 0xCA
        _emit 0xC1  // 619BFE: shl edx, 2
        _emit 0xE2
        _emit 0x02
        _emit 0x89  // 619C01: mov dword ptr [ebp + 0x10], eax
        _emit 0x45
        _emit 0x10
        _emit 0x3B  // 619C04: cmp ebx, dword ptr [0x774084]
        _emit 0x1D
        _emit 0x84
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7E  // 619C0A: jle 0x619c14
        _emit 0x08
        _emit 0x2B  // 619C0C: sub ebx, dword ptr [0x774084]
        _emit 0x1D
        _emit 0x84
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 619C12: sub ecx, ebx
        _emit 0xCB
        _emit 0x89  // 619C14: mov dword ptr [ebp + 0x18], ecx
        _emit 0x4D
        _emit 0x18
        _emit 0x33  // 619C17: xor ebx, ebx
        _emit 0xDB
        _emit 0x89  // 619C19: mov dword ptr [0x774038], ebx
        _emit 0x1D
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619C1F: mov eax, dword ptr [ebp + 0xc]
        _emit 0x45
        _emit 0x0C
        _emit 0xA3  // 619C22: mov dword ptr [0x774024], eax
        _emit 0x24
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 619C27: cmp eax, dword ptr [0x77408c]
        _emit 0x05
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 619C2D: jg 0x61a6d4
        _emit 0x8F
        _emit 0xA1
        _emit 0x0A
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 619C33: add eax, dword ptr [ebp + 0x14]
        _emit 0x45
        _emit 0x14
        _emit 0x48  // 619C36: dec eax
        _emit 0xA3  // 619C37: mov dword ptr [0x774028], eax
        _emit 0x28
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 619C3C: cmp eax, dword ptr [0x774088]
        _emit 0x05
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 619C42: jl 0x61a6d4
        _emit 0x8C
        _emit 0x8C
        _emit 0x0A
        _emit 0x00
        _emit 0x00
        _emit 0x8B  // 619C48: mov eax, dword ptr [ebp + 0x1c]
        _emit 0x45
        _emit 0x1C
        _emit 0x03  // 619C4B: add eax, dword ptr [ebp + 8]
        _emit 0x45
        _emit 0x08
        _emit 0x03  // 619C4E: add eax, edx
        _emit 0xC2
        _emit 0xA3  // 619C50: mov dword ptr [0x77400c], eax
        _emit 0x0C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619C55: mov eax, dword ptr [ebp + 0x20]
        _emit 0x45
        _emit 0x20
        _emit 0x03  // 619C58: add eax, dword ptr [ebp + 8]
        _emit 0x45
        _emit 0x08
        _emit 0x03  // 619C5B: add eax, edx
        _emit 0xC2
        _emit 0xA3  // 619C5D: mov dword ptr [0x774010], eax
        _emit 0x10
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619C62: mov eax, dword ptr [ebp + 0x24]
        _emit 0x45
        _emit 0x24
        _emit 0x33  // 619C65: xor ecx, ecx
        _emit 0xC9
        _emit 0xA9  // 619C67: test eax, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x74  // 619C6C: je 0x619c75
        _emit 0x07
        _emit 0xB9  // 619C6E: mov ecx, 0x80
        _emit 0x80
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 619C73: jmp 0x619c91
        _emit 0x1C
        _emit 0x8B  // 619C75: mov ebx, dword ptr [0x774040]
        _emit 0x1D
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 619C7B: mov dword ptr [0x774030], ecx
        _emit 0x0D
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xC7  // 619C81: mov dword ptr [0x77402c], 0xffffffff
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        _emit 0x89  // 619C8B: mov dword ptr [0x774034], ebx
        _emit 0x1D
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 619C91: mov dword ptr [0x774048], ecx
        _emit 0x0D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA9  // 619C97: test eax, 2
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x0F  // 619C9C: jne 0x61a6e0
        _emit 0x85
        _emit 0x3E
        _emit 0x0A
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 619CA2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619CA5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619CA8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619CAB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619CAE: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619CB1: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619CB4: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619CB7: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619CBA: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619CBD: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 619CC0: mov eax, dword ptr [ebp + 0x10]
        _emit 0x45
        _emit 0x10
        _emit 0x8B  // 619CC3: mov ebx, dword ptr [0x774038]
        _emit 0x1D
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 619CC9: add eax, ebx
        _emit 0xC3
        _emit 0x8B  // 619CCB: mov esi, dword ptr [0x774004]
        _emit 0x35
        _emit 0x04
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619CD1: mov edi, dword ptr [esi + eax*4]
        _emit 0x3C
        _emit 0x86
        _emit 0x0B  // 619CD4: or edi, edi
        _emit 0xFF
        _emit 0x0F  // 619CD6: je 0x61a6c0
        _emit 0x84
        _emit 0xE4
        _emit 0x09
        _emit 0x00
        _emit 0x00
        _emit 0x89  // 619CDC: mov dword ptr [0x77403c], edi
        _emit 0x3D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619CE2: mov ecx, dword ptr [0x774058]
        _emit 0x0D
        _emit 0x58
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 619CE8: mov dword ptr [0x774040], ecx
        _emit 0x0D
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xF6  // 619CEE: test byte ptr [0x774048], 0x80
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x80
        _emit 0x74  // 619CF5: je 0x619d22
        _emit 0x2B
        _emit 0x83  // 619CF7: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x8B  // 619CFA: mov edx, dword ptr [eax*4 + 0x774070]
        _emit 0x14
        _emit 0x85
        _emit 0x70
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619D01: mov ecx, dword ptr [eax*4 + 0x774060]
        _emit 0x0C
        _emit 0x85
        _emit 0x60
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA1  // 619D08: mov eax, dword ptr [0x774040]
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 619D0D: mov dword ptr [0x774030], edx
        _emit 0x15
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 619D13: mov dword ptr [0x77402c], ecx
        _emit 0x0D
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x23  // 619D19: and eax, ecx
        _emit 0xC1
        _emit 0x0B  // 619D1B: or eax, edx
        _emit 0xC2
        _emit 0xA3  // 619D1D: mov dword ptr [0x774034], eax
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619D22: mov esi, dword ptr [0x774010]
        _emit 0x35
        _emit 0x10
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 619D28: xor eax, eax
        _emit 0xC0
        _emit 0x66  // 619D2A: mov ax, word ptr [esi + ebx*4]
        _emit 0x8B
        _emit 0x04
        _emit 0x9E
        _emit 0x8B  // 619D2E: mov edx, dword ptr [0x774024]
        _emit 0x15
        _emit 0x24
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA9  // 619D34: test eax, 0x8000
        _emit 0x00
        _emit 0x80
        _emit 0x00
        _emit 0x00
        _emit 0x0F  // 619D39: jne 0x61a6c0
        _emit 0x85
        _emit 0x81
        _emit 0x09
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 619D3F: add edx, eax
        _emit 0xD0
        _emit 0x66  // 619D41: mov ax, word ptr [esi + ebx*4 + 2]
        _emit 0x8B
        _emit 0x44
        _emit 0x9E
        _emit 0x02
        _emit 0x8B  // 619D46: mov ecx, dword ptr [0x774028]
        _emit 0x0D
        _emit 0x28
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 619D4C: sub ecx, eax
        _emit 0xC8
        _emit 0x8B  // 619D4E: mov esi, dword ptr [0x774000]
        _emit 0x35
        _emit 0x00
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619D54: mov eax, dword ptr [ebp + 0x10]
        _emit 0x45
        _emit 0x10
        _emit 0x03  // 619D57: add eax, ebx
        _emit 0xC3
        _emit 0x8B  // 619D59: mov eax, dword ptr [esi + eax*4]
        _emit 0x04
        _emit 0x86
        _emit 0xA3  // 619D5C: mov dword ptr [0x774020], eax
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 619D61: add eax, edx
        _emit 0xC2
        _emit 0xA3  // 619D63: mov dword ptr [0x774014], eax
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619D68: mov esi, dword ptr [0x77400c]
        _emit 0x35
        _emit 0x0C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619D6E: mov eax, dword ptr [esi + ebx*4]
        _emit 0x04
        _emit 0x9E
        _emit 0x03  // 619D71: add eax, dword ptr [ebp + 8]
        _emit 0x45
        _emit 0x08
        _emit 0xA3  // 619D74: mov dword ptr [0x774018], eax
        _emit 0x18
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 619D79: cmp ecx, dword ptr [edi + 8]
        _emit 0x4F
        _emit 0x08
        _emit 0x0F  // 619D7C: jl 0x61a6c0
        _emit 0x8C
        _emit 0x3E
        _emit 0x09
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 619D82: cmp edx, dword ptr [edi + 0xc]
        _emit 0x57
        _emit 0x0C
        _emit 0x7E  // 619D85: jle 0x619d92
        _emit 0x0B
        _emit 0x8B  // 619D87: mov edi, dword ptr [edi]
        _emit 0x3F
        _emit 0x0B  // 619D89: or edi, edi
        _emit 0xFF
        _emit 0x75  // 619D8B: jne 0x619d79
        _emit 0xEC
        _emit 0xE9  // 619D8D: jmp 0x61a6c0
        _emit 0x2E
        _emit 0x09
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 619D92: cmp edx, dword ptr [edi + 8]
        _emit 0x57
        _emit 0x08
        _emit 0x7C  // 619D95: jl 0x619db7
        _emit 0x20
        _emit 0x3B  // 619D97: cmp ecx, dword ptr [edi + 0xc]
        _emit 0x4F
        _emit 0x0C
        _emit 0x7F  // 619D9A: jg 0x619db7
        _emit 0x1B
        _emit 0xB8  // 619D9C: mov eax, 0x61a3c0
        _emit 0xC0
        _emit 0xA3
        _emit 0x61
        _emit 0x00
        _emit 0xA3  // 619DA1: mov dword ptr [0x774044], eax
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619DA6: mov edi, dword ptr [0x774014]
        _emit 0x3D
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619DAC: mov esi, dword ptr [0x774018]
        _emit 0x35
        _emit 0x18
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 619DB2: jmp 0x61a3c0
        _emit 0x09
        _emit 0x06
        _emit 0x00
        _emit 0x00
        _emit 0xB8  // 619DB7: mov eax, 0x619e40
        _emit 0x40
        _emit 0x9E
        _emit 0x61
        _emit 0x00
        _emit 0xA3  // 619DBC: mov dword ptr [0x774044], eax
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 619DC1: mov dword ptr [0x77403c], edi
        _emit 0x3D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619DC7: mov edi, dword ptr [0x774014]
        _emit 0x3D
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619DCD: mov esi, dword ptr [0x774018]
        _emit 0x35
        _emit 0x18
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 619DD3: jmp 0x619e40
        _emit 0x68
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 619DD8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619DDB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 619DDE: mov eax, eax
        _emit 0xC0
    }
}

MATCH_FUNC(0x619DE0)
__declspec(naked) void Asm_619DE0()
{
    __asm {
        _emit 0x8B  // 619DE0: mov esi, dword ptr [0x774050]
        _emit 0x35
        _emit 0x50
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619DE6: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619DEC: mov ebx, dword ptr [0x77403c]
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619DF2: mov ebx, dword ptr [ebx]
        _emit 0x1B
        _emit 0x0B  // 619DF4: or ebx, ebx
        _emit 0xDB
        _emit 0x0F  // 619DF6: je 0x61a6c0
        _emit 0x84
        _emit 0xC4
        _emit 0x08
        _emit 0x00
        _emit 0x00
        _emit 0xC7  // 619DFC: mov dword ptr [0x774044], 0x619e40
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40
        _emit 0x9E
        _emit 0x61
        _emit 0x00
        _emit 0x33  // 619E06: xor eax, eax
        _emit 0xC0
        _emit 0x8A  // 619E08: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x2B  // 619E0A: sub edi, dword ptr [0x774020]
        _emit 0x3D
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619E10: mov ecx, eax
        _emit 0xC8
        _emit 0x46  // 619E12: inc esi
        _emit 0x83  // 619E13: and eax, 0xf
        _emit 0xE0
        _emit 0x0F
        _emit 0x89  // 619E16: mov dword ptr [0x77403c], ebx
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 619E1C: jmp dword ptr [eax*4 + 0x618400]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x84
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 619E23: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E26: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E29: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E2C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E2F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E32: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E35: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E38: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E3B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 619E3E: mov eax, eax
        _emit 0xC0
        _emit 0x89  // 619E40: mov dword ptr [0x774050], esi
        _emit 0x35
        _emit 0x50
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 619E46: xor eax, eax
        _emit 0xC0
        _emit 0x89  // 619E48: mov dword ptr [0x774054], edi
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 619E4E: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x2B  // 619E50: sub edi, dword ptr [0x774020]
        _emit 0x3D
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619E56: mov ecx, eax
        _emit 0xC8
        _emit 0x46  // 619E58: inc esi
        _emit 0x83  // 619E59: and eax, 0xf
        _emit 0xE0
        _emit 0x0F
        _emit 0x8B  // 619E5C: mov ebx, dword ptr [0x77403c]
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 619E62: jmp dword ptr [eax*4 + 0x618400]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x84
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 619E69: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E6C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E6F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E72: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E75: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E78: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E7B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 619E7E: mov eax, eax
        _emit 0xC0
        _emit 0x8B  // 619E80: mov eax, ecx
        _emit 0xC1
        _emit 0xC1  // 619E82: shr eax, 4
        _emit 0xE8
        _emit 0x04
        _emit 0xFF  // 619E85: jmp dword ptr [eax*4 + 0x618480]
        _emit 0x24
        _emit 0x85
        _emit 0x80
        _emit 0x84
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 619E8C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E8F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E92: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E95: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E98: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619E9B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 619E9E: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 619EA0: shr ecx, 2
        _emit 0xE9
        _emit 0x02
        _emit 0xEB  // 619EA3: jmp 0x619eab
        _emit 0x06
        _emit 0xC1  // 619EA5: shl ecx, 4
        _emit 0xE1
        _emit 0x04
        _emit 0x8A  // 619EA8: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 619EAA: inc esi
        _emit 0x8B  // 619EAB: mov edx, edi
        _emit 0xD7
        _emit 0x03  // 619EAD: add edx, ecx
        _emit 0xD1
        _emit 0x4A  // 619EAF: dec edx
        _emit 0x3B  // 619EB0: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7C  // 619EB3: jl 0x619f12
        _emit 0x5D
        _emit 0x3B  // 619EB5: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7F  // 619EB8: jg 0x619f21
        _emit 0x67
        _emit 0x33  // 619EBA: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 619EBC: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7D  // 619EBF: jge 0x619eca
        _emit 0x09
        _emit 0x8B  // 619EC1: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 619EC4: sub eax, edi
        _emit 0xC7
        _emit 0x03  // 619EC6: add esi, eax
        _emit 0xF0
        _emit 0x2B  // 619EC8: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 619ECA: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 619ECF: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7E  // 619ED2: jle 0x619ee5
        _emit 0x11
        _emit 0x8B  // 619ED4: mov eax, edx
        _emit 0xC2
        _emit 0x2B  // 619ED6: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x2B  // 619ED9: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 619EDB: mov dword ptr [0x774044], 0x619de0
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE0
        _emit 0x9D
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 619EE5: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 619EEB: xor ebx, ebx
        _emit 0xDB
        _emit 0x03  // 619EED: add edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2A  // 619EF3: sub bl, ch
        _emit 0xDD
        _emit 0x8B  // 619EF5: mov eax, edi
        _emit 0xC7
        _emit 0x80  // 619EF7: and bl, 0x80
        _emit 0xE3
        _emit 0x80
        _emit 0x83  // 619EFA: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 619EFD: or bl, cl
        _emit 0xD9
        _emit 0x0A  // 619EFF: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 619F05: or al, byte ptr [ebx + 0x618300]
        _emit 0x83
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0xFF  // 619F0B: jmp dword ptr [eax*4 + 0x617300]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x73
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 619F12: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 619F18: add esi, ecx
        _emit 0xF1
        _emit 0x03  // 619F1A: add edi, ecx
        _emit 0xF9
        _emit 0xE9  // 619F1C: jmp 0x619e40
        _emit 0x1F
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 619F21: mov ebx, dword ptr [ebx]
        _emit 0x1B
        _emit 0x0B  // 619F23: or ebx, ebx
        _emit 0xDB
        _emit 0x75  // 619F25: jne 0x619eb0
        _emit 0x89
        _emit 0xE9  // 619F27: jmp 0x61a6c0
        _emit 0x94
        _emit 0x07
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 619F2C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F2F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F32: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F35: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F38: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F3B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 619F3E: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 619F40: shr ecx, 2
        _emit 0xE9
        _emit 0x02
        _emit 0x8B  // 619F43: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 619F49: add edi, ecx
        _emit 0xF9
        _emit 0xFF  // 619F4B: jmp dword ptr [0x774044]
        _emit 0x25
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xC1  // 619F51: shl ecx, 4
        _emit 0xE1
        _emit 0x04
        _emit 0x8B  // 619F54: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 619F5A: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 619F5C: inc esi
        _emit 0x03  // 619F5D: add edi, ecx
        _emit 0xF9
        _emit 0xFF  // 619F5F: jmp dword ptr [0x774044]
        _emit 0x25
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2E  // 619F65: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F68: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F6B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F6E: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F71: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F74: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F77: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F7A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 619F7D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0xC1  // 619F80: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 619F83: jne 0x619f88
        _emit 0x03
        _emit 0x8A  // 619F85: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 619F87: inc esi
        _emit 0x8B  // 619F88: mov edx, edi
        _emit 0xD7
        _emit 0x03  // 619F8A: add edx, ecx
        _emit 0xD1
        _emit 0x4A  // 619F8C: dec edx
        _emit 0x3B  // 619F8D: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7C  // 619F90: jl 0x619fec
        _emit 0x5A
        _emit 0x3B  // 619F92: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7F  // 619F95: jg 0x619ffb
        _emit 0x64
        _emit 0x33  // 619F97: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 619F99: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7D  // 619F9C: jge 0x619fa7
        _emit 0x09
        _emit 0x8B  // 619F9E: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 619FA1: sub eax, edi
        _emit 0xC7
        _emit 0x03  // 619FA3: add esi, eax
        _emit 0xF0
        _emit 0x2B  // 619FA5: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 619FA7: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 619FAC: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7E  // 619FAF: jle 0x619fc2
        _emit 0x11
        _emit 0x8B  // 619FB1: mov eax, edx
        _emit 0xC2
        _emit 0x2B  // 619FB3: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x2B  // 619FB6: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 619FB8: mov dword ptr [0x774044], 0x619de0
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE0
        _emit 0x9D
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 619FC2: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 619FC8: add edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 619FCE: mov eax, edi
        _emit 0xC7
        _emit 0x83  // 619FD0: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 619FD3: or al, byte ptr [ecx + 0x618300]
        _emit 0x81
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 619FD9: mov ebx, dword ptr [0x774040]
        _emit 0x1D
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 619FDF: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 619FE5: jmp dword ptr [eax*4 + 0x617b00]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x7B
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 619FEC: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 619FF2: add esi, ecx
        _emit 0xF1
        _emit 0x03  // 619FF4: add edi, ecx
        _emit 0xF9
        _emit 0xE9  // 619FF6: jmp 0x619e40
        _emit 0x45
        _emit 0xFE
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 619FFB: mov ebx, dword ptr [ebx]
        _emit 0x1B
        _emit 0x0B  // 619FFD: or ebx, ebx
        _emit 0xDB
        _emit 0x75  // 619FFF: jne 0x619f8d
        _emit 0x8C
        _emit 0xE9  // 61A001: jmp 0x61a6c0
        _emit 0xBA
        _emit 0x06
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61A006: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A009: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A00C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A00F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A012: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A015: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A018: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A01B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A01E: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61A020: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61A023: jne 0x61a028
        _emit 0x03
        _emit 0x8A  // 61A025: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A027: inc esi
        _emit 0x8B  // 61A028: mov edx, edi
        _emit 0xD7
        _emit 0x03  // 61A02A: add edx, ecx
        _emit 0xD1
        _emit 0x4A  // 61A02C: dec edx
        _emit 0x3B  // 61A02D: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7C  // 61A030: jl 0x61a09c
        _emit 0x6A
        _emit 0x3B  // 61A032: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7F  // 61A035: jg 0x61a0aa
        _emit 0x73
        _emit 0x33  // 61A037: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61A039: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7D  // 61A03C: jge 0x61a045
        _emit 0x07
        _emit 0x8B  // 61A03E: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 61A041: sub eax, edi
        _emit 0xC7
        _emit 0x2B  // 61A043: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61A045: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61A04A: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7E  // 61A04D: jle 0x61a060
        _emit 0x11
        _emit 0x8B  // 61A04F: mov eax, edx
        _emit 0xC2
        _emit 0x2B  // 61A051: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x2B  // 61A054: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61A056: mov dword ptr [0x774044], 0x619de0
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE0
        _emit 0x9D
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A060: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61A066: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x03  // 61A068: add edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61A06E: mov ah, al
        _emit 0xE0
        _emit 0x8B  // 61A070: mov ebx, edi
        _emit 0xDF
        _emit 0xC1  // 61A072: shl eax, 0x10
        _emit 0xE0
        _emit 0x10
        _emit 0x83  // 61A075: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0x8A  // 61A078: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x0A  // 61A07A: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8A  // 61A080: mov ah, al
        _emit 0xE0
        _emit 0x0A  // 61A082: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x23  // 61A088: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61A08E: or eax, dword ptr [0x774030]
        _emit 0x05
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A094: inc esi
        _emit 0xFF  // 61A095: jmp dword ptr [ebx*4 + 0x617700]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x77
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A09C: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A0A2: inc esi
        _emit 0x03  // 61A0A3: add edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61A0A5: jmp 0x619e40
        _emit 0x96
        _emit 0xFD
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61A0AA: mov ebx, dword ptr [ebx]
        _emit 0x1B
        _emit 0x0B  // 61A0AC: or ebx, ebx
        _emit 0xDB
        _emit 0x0F  // 61A0AE: jne 0x61a02d
        _emit 0x85
        _emit 0x79
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        _emit 0xE9  // 61A0B4: jmp 0x61a6c0
        _emit 0x07
        _emit 0x06
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61A0B9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A0BC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A0BF: nop
        _emit 0xC1  // 61A0C0: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61A0C3: jne 0x61a0c8
        _emit 0x03
        _emit 0x8A  // 61A0C5: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A0C7: inc esi
        _emit 0x8B  // 61A0C8: mov edx, edi
        _emit 0xD7
        _emit 0x03  // 61A0CA: add edx, ecx
        _emit 0xD1
        _emit 0x4A  // 61A0CC: dec edx
        _emit 0x3B  // 61A0CD: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7C  // 61A0D0: jl 0x61a13c
        _emit 0x6A
        _emit 0x3B  // 61A0D2: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7F  // 61A0D5: jg 0x61a14a
        _emit 0x73
        _emit 0x33  // 61A0D7: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61A0D9: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7D  // 61A0DC: jge 0x61a0e5
        _emit 0x07
        _emit 0x8B  // 61A0DE: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 61A0E1: sub eax, edi
        _emit 0xC7
        _emit 0x2B  // 61A0E3: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61A0E5: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61A0EA: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7E  // 61A0ED: jle 0x61a100
        _emit 0x11
        _emit 0x8B  // 61A0EF: mov eax, edx
        _emit 0xC2
        _emit 0x2B  // 61A0F1: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x2B  // 61A0F4: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61A0F6: mov dword ptr [0x774044], 0x619de0
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE0
        _emit 0x9D
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A100: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61A106: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x03  // 61A108: add edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61A10E: mov ah, al
        _emit 0xE0
        _emit 0x8B  // 61A110: mov ebx, edi
        _emit 0xDF
        _emit 0xC1  // 61A112: shl eax, 0x10
        _emit 0xE0
        _emit 0x10
        _emit 0x83  // 61A115: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0x8A  // 61A118: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x0A  // 61A11A: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8A  // 61A120: mov ah, al
        _emit 0xE0
        _emit 0x0A  // 61A122: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A128: inc esi
        _emit 0x23  // 61A129: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61A12F: or eax, dword ptr [0x774034]
        _emit 0x05
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A135: jmp dword ptr [ebx*4 + 0x617700]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x77
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A13C: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A142: inc esi
        _emit 0x03  // 61A143: add edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61A145: jmp 0x619e40
        _emit 0xF6
        _emit 0xFC
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61A14A: mov ebx, dword ptr [ebx]
        _emit 0x1B
        _emit 0x0B  // 61A14C: or ebx, ebx
        _emit 0xDB
        _emit 0x0F  // 61A14E: jne 0x61a0cd
        _emit 0x85
        _emit 0x79
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        _emit 0xE9  // 61A154: jmp 0x61a6c0
        _emit 0x67
        _emit 0x05
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61A159: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A15C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A15F: nop
        _emit 0xC1  // 61A160: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61A163: jne 0x61a168
        _emit 0x03
        _emit 0x8A  // 61A165: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A167: inc esi
        _emit 0x8B  // 61A168: mov edx, edi
        _emit 0xD7
        _emit 0x03  // 61A16A: add edx, ecx
        _emit 0xD1
        _emit 0x4A  // 61A16C: dec edx
        _emit 0x3B  // 61A16D: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7C  // 61A170: jl 0x61a1cc
        _emit 0x5A
        _emit 0x3B  // 61A172: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7F  // 61A175: jg 0x61a1d9
        _emit 0x62
        _emit 0x33  // 61A177: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61A179: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7D  // 61A17C: jge 0x61a185
        _emit 0x07
        _emit 0x8B  // 61A17E: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 61A181: sub eax, edi
        _emit 0xC7
        _emit 0x2B  // 61A183: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61A185: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61A18A: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7E  // 61A18D: jle 0x61a1a0
        _emit 0x11
        _emit 0x8B  // 61A18F: mov eax, edx
        _emit 0xC2
        _emit 0x2B  // 61A191: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x2B  // 61A194: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61A196: mov dword ptr [0x774044], 0x619de0
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE0
        _emit 0x9D
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A1A0: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61A1A6: add edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A1AC: mov eax, edi
        _emit 0xC7
        _emit 0x83  // 61A1AE: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x33  // 61A1B1: xor edx, edx
        _emit 0xD2
        _emit 0x0A  // 61A1B3: or al, byte ptr [ecx + 0x618300]
        _emit 0x81
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A1B9: mov ebx, dword ptr [0x77401c]
        _emit 0x1D
        _emit 0x1C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61A1BF: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A1C5: jmp dword ptr [eax*4 + 0x617f00]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x7F
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A1CC: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61A1D2: add edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61A1D4: jmp 0x619e40
        _emit 0x67
        _emit 0xFC
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61A1D9: mov ebx, dword ptr [ebx]
        _emit 0x1B
        _emit 0x0B  // 61A1DB: or ebx, ebx
        _emit 0xDB
        _emit 0x75  // 61A1DD: jne 0x61a16d
        _emit 0x8E
        _emit 0xE9  // 61A1DF: jmp 0x61a6c0
        _emit 0xDC
        _emit 0x04
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61A1E4: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A1E7: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A1EA: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A1ED: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A1F0: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A1F3: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A1F6: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A1F9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A1FC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A1FF: nop
        _emit 0x33  // 61A200: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61A202: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61A207: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61A209: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A20E: inc esi
        _emit 0xB8  // 61A20F: mov eax, 2
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61A214: jmp 0x61a26a
        _emit 0x54
        _emit 0xA1  // 61A216: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61A21B: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61A220: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB8  // 61A225: mov eax, 2
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61A22A: jmp 0x61a26a
        _emit 0x3E
        _emit 0x2E  // 61A22C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A22F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A232: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A235: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A238: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A23B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A23E: mov eax, eax
        _emit 0xC0
        _emit 0x33  // 61A240: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61A242: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61A247: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61A249: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A24E: inc esi
        _emit 0xB8  // 61A24F: mov eax, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61A254: jmp 0x61a26a
        _emit 0x14
        _emit 0xA1  // 61A256: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61A25B: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61A260: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB8  // 61A265: mov eax, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x85  // 61A26A: test dword ptr [0x77409c], eax
        _emit 0x05
        _emit 0x9C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x74  // 61A270: je 0x61a2df
        _emit 0x6D
        _emit 0x8B  // 61A272: mov edx, edi
        _emit 0xD7
        _emit 0x03  // 61A274: add edx, ecx
        _emit 0xD1
        _emit 0x4A  // 61A276: dec edx
        _emit 0x3B  // 61A277: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7C  // 61A27A: jl 0x61a2df
        _emit 0x63
        _emit 0x3B  // 61A27C: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7F  // 61A27F: jg 0x61a2ec
        _emit 0x6B
        _emit 0x33  // 61A281: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61A283: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7D  // 61A286: jge 0x61a28f
        _emit 0x07
        _emit 0x8B  // 61A288: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 61A28B: sub eax, edi
        _emit 0xC7
        _emit 0x2B  // 61A28D: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61A28F: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61A294: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7E  // 61A297: jle 0x61a2aa
        _emit 0x11
        _emit 0x8B  // 61A299: mov eax, edx
        _emit 0xC2
        _emit 0x2B  // 61A29B: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x2B  // 61A29E: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61A2A0: mov dword ptr [0x774044], 0x619de0
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE0
        _emit 0x9D
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A2AA: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA1  // 61A2B0: mov eax, dword ptr [0x774090]
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61A2B5: add edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x23  // 61A2BB: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A2C1: mov ebx, edi
        _emit 0xDF
        _emit 0x0B  // 61A2C3: or eax, dword ptr [0x774030]
        _emit 0x05
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x83  // 61A2C9: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0x0A  // 61A2CC: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x0A  // 61A2D2: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A2D8: jmp dword ptr [ebx*4 + 0x617700]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x77
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A2DF: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61A2E5: add edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61A2E7: jmp 0x619e40
        _emit 0x54
        _emit 0xFB
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61A2EC: mov ebx, dword ptr [ebx]
        _emit 0x1B
        _emit 0x0B  // 61A2EE: or ebx, ebx
        _emit 0xDB
        _emit 0x75  // 61A2F0: jne 0x61a277
        _emit 0x85
        _emit 0xE9  // 61A2F2: jmp 0x61a6c0
        _emit 0xC9
        _emit 0x03
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61A2F7: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A2FA: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A2FD: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0xE8  // 61A300: call 0x61b100
        _emit 0xFB
        _emit 0x0D
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 61A305: add edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61A307: jmp 0x619e40
        _emit 0x34
        _emit 0xFB
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61A30C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A30F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A312: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A315: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A318: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A31B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A31E: mov eax, eax
        _emit 0xC0
        _emit 0xA1  // 61A320: mov eax, dword ptr [0x774058]
        _emit 0x58
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61A325: mov dword ptr [0x774040], eax
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xCC  // 61A32A: int3
        _emit 0x23  // 61A32B: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61A331: or edx, dword ptr [0x774030]
        _emit 0x15
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61A337: mov dword ptr [0x774034], eax
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 61A33C: jmp 0x619e40
        _emit 0xFF
        _emit 0xFA
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61A341: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A344: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A347: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A34A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A34D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A350: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A353: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A356: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A359: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A35C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A35F: nop
        _emit 0xA1  // 61A360: mov eax, dword ptr [0x77405c]
        _emit 0x5C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61A365: mov dword ptr [0x774040], eax
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xCC  // 61A36A: int3
        _emit 0x23  // 61A36B: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61A371: or edx, dword ptr [0x774030]
        _emit 0x15
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61A377: mov dword ptr [0x774034], eax
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 61A37C: jmp 0x619e40
        _emit 0xBF
        _emit 0xFA
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61A381: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A384: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A387: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A38A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A38D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A390: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A393: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A396: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A399: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A39C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A39F: nop
        _emit 0xCC  // 61A3A0: int3
        _emit 0xE9  // 61A3A1: jmp 0x619e40
        _emit 0x9A
        _emit 0xFA
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61A3A6: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3A9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3AC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3AF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3B2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3B5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3B8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3BB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A3BE: mov eax, eax
        _emit 0xC0
        _emit 0x33  // 61A3C0: xor eax, eax
        _emit 0xC0
        _emit 0x8A  // 61A3C2: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x8B  // 61A3C4: mov ecx, eax
        _emit 0xC8
        _emit 0x83  // 61A3C6: and eax, 0xf
        _emit 0xE0
        _emit 0x0F
        _emit 0x46  // 61A3C9: inc esi
        _emit 0xFF  // 61A3CA: jmp dword ptr [eax*4 + 0x618440]
        _emit 0x24
        _emit 0x85
        _emit 0x40
        _emit 0x84
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A3D1: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3D4: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3D7: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3DA: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3DD: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A3E0: mov eax, ecx
        _emit 0xC1
        _emit 0xC1  // 61A3E2: shr eax, 4
        _emit 0xE8
        _emit 0x04
        _emit 0xFF  // 61A3E5: jmp dword ptr [eax*4 + 0x6184c0]
        _emit 0x24
        _emit 0x85
        _emit 0xC0
        _emit 0x84
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A3EC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3EF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3F2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3F5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3F8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A3FB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A3FE: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61A400: shr ecx, 2
        _emit 0xE9
        _emit 0x02
        _emit 0x8B  // 61A403: mov eax, edi
        _emit 0xC7
        _emit 0x83  // 61A405: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 61A408: or al, byte ptr [ecx + 0x618300]
        _emit 0x81
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x0A  // 61A40E: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A414: jmp dword ptr [eax*4 + 0x617300]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x73
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A41B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A41E: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61A420: shl ecx, 4
        _emit 0xE1
        _emit 0x04
        _emit 0x33  // 61A423: xor ebx, ebx
        _emit 0xDB
        _emit 0x8A  // 61A425: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x2A  // 61A427: sub bl, ch
        _emit 0xDD
        _emit 0x8B  // 61A429: mov eax, edi
        _emit 0xC7
        _emit 0x80  // 61A42B: and bl, 0x80
        _emit 0xE3
        _emit 0x80
        _emit 0x83  // 61A42E: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 61A431: or bl, cl
        _emit 0xD9
        _emit 0x0A  // 61A433: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61A439: or al, byte ptr [ebx + 0x618300]
        _emit 0x83
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x46  // 61A43F: inc esi
        _emit 0xFF  // 61A440: jmp dword ptr [eax*4 + 0x617300]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x73
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A447: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A44A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A44D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A450: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A453: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A456: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A459: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A45C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A45F: nop
        _emit 0xC1  // 61A460: shr ecx, 2
        _emit 0xE9
        _emit 0x02
        _emit 0x03  // 61A463: add edi, ecx
        _emit 0xF9
        _emit 0xFF  // 61A465: jmp dword ptr [0x774044]
        _emit 0x25
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xC1  // 61A46B: shl ecx, 4
        _emit 0xE1
        _emit 0x04
        _emit 0x8A  // 61A46E: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A470: inc esi
        _emit 0x03  // 61A471: add edi, ecx
        _emit 0xF9
        _emit 0xFF  // 61A473: jmp dword ptr [0x774044]
        _emit 0x25
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2E  // 61A479: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A47C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A47F: nop
        _emit 0xC1  // 61A480: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61A483: jne 0x61a488
        _emit 0x03
        _emit 0x8A  // 61A485: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A487: inc esi
        _emit 0x8B  // 61A488: mov eax, edi
        _emit 0xC7
        _emit 0x83  // 61A48A: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 61A48D: or al, byte ptr [ecx + 0x618300]
        _emit 0x81
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A493: mov ebx, dword ptr [0x774040]
        _emit 0x1D
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61A499: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A49F: jmp dword ptr [eax*4 + 0x617b00]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x7B
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A4A6: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A4A9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A4AC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A4AF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A4B2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A4B5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A4B8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A4BB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A4BE: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61A4C0: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61A4C3: jne 0x61a4c8
        _emit 0x03
        _emit 0x8A  // 61A4C5: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A4C7: inc esi
        _emit 0x8A  // 61A4C8: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x8B  // 61A4CA: mov ebx, edi
        _emit 0xDF
        _emit 0x8A  // 61A4CC: mov ah, al
        _emit 0xE0
        _emit 0x83  // 61A4CE: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0xC1  // 61A4D1: shl eax, 0x10
        _emit 0xE0
        _emit 0x10
        _emit 0x0A  // 61A4D4: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8A  // 61A4DA: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x0A  // 61A4DC: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A4E2: inc esi
        _emit 0x8A  // 61A4E3: mov ah, al
        _emit 0xE0
        _emit 0x23  // 61A4E5: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61A4EB: or eax, dword ptr [0x774030]
        _emit 0x05
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A4F1: jmp dword ptr [ebx*4 + 0x617700]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x77
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A4F8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A4FB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A4FE: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61A500: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61A503: jne 0x61a508
        _emit 0x03
        _emit 0x8A  // 61A505: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A507: inc esi
        _emit 0x8A  // 61A508: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x8B  // 61A50A: mov ebx, edi
        _emit 0xDF
        _emit 0x8A  // 61A50C: mov ah, al
        _emit 0xE0
        _emit 0x83  // 61A50E: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0xC1  // 61A511: shl eax, 0x10
        _emit 0xE0
        _emit 0x10
        _emit 0x0A  // 61A514: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8A  // 61A51A: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x0A  // 61A51C: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A522: inc esi
        _emit 0x8A  // 61A523: mov ah, al
        _emit 0xE0
        _emit 0x23  // 61A525: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61A52B: or eax, dword ptr [0x774034]
        _emit 0x05
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A531: jmp dword ptr [ebx*4 + 0x617700]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x77
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A538: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A53B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A53E: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61A540: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61A543: jne 0x61a548
        _emit 0x03
        _emit 0x8A  // 61A545: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A547: inc esi
        _emit 0x8B  // 61A548: mov eax, edi
        _emit 0xC7
        _emit 0x83  // 61A54A: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 61A54D: or al, byte ptr [ecx + 0x618300]
        _emit 0x81
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A553: mov ebx, dword ptr [0x77401c]
        _emit 0x1D
        _emit 0x1C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61A559: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 61A55F: xor edx, edx
        _emit 0xD2
        _emit 0xFF  // 61A561: jmp dword ptr [eax*4 + 0x617f00]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x7F
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A568: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A56B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A56E: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A571: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A574: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A577: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A57A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A57D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x33  // 61A580: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61A582: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61A587: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61A589: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A58E: inc esi
        _emit 0xB8  // 61A58F: mov eax, 2
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61A594: jmp 0x61a5ea
        _emit 0x54
        _emit 0xA1  // 61A596: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61A59B: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61A5A0: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB8  // 61A5A5: mov eax, 2
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61A5AA: jmp 0x61a5ea
        _emit 0x3E
        _emit 0x2E  // 61A5AC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A5AF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A5B2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A5B5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A5B8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A5BB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A5BE: mov eax, eax
        _emit 0xC0
        _emit 0x33  // 61A5C0: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61A5C2: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61A5C7: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61A5C9: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A5CE: inc esi
        _emit 0xB8  // 61A5CF: mov eax, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61A5D4: jmp 0x61a5ea
        _emit 0x14
        _emit 0xA1  // 61A5D6: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61A5DB: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61A5E0: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB8  // 61A5E5: mov eax, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x85  // 61A5EA: test dword ptr [0x77409c], eax
        _emit 0x05
        _emit 0x9C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x74  // 61A5F0: je 0x61a61b
        _emit 0x29
        _emit 0xA1  // 61A5F2: mov eax, dword ptr [0x774090]
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A5F7: mov ebx, edi
        _emit 0xDF
        _emit 0x23  // 61A5F9: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x83  // 61A5FF: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0x0B  // 61A602: or eax, dword ptr [0x774030]
        _emit 0x05
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61A608: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x0A  // 61A60E: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A614: jmp dword ptr [ebx*4 + 0x617700]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x77
        _emit 0x61
        _emit 0x00
        _emit 0x03  // 61A61B: add edi, ecx
        _emit 0xF9
        _emit 0xFF  // 61A61D: jmp dword ptr [0x774044]
        _emit 0x25
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2E  // 61A623: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A626: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A629: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A62C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A62F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A632: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A635: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A638: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A63B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A63E: mov eax, eax
        _emit 0xC0
        _emit 0xE8  // 61A640: call 0x61b100
        _emit 0xBB
        _emit 0x0A
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 61A645: add edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61A647: jmp 0x61a3c0
        _emit 0x74
        _emit 0xFD
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61A64C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A64F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A652: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A655: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A658: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A65B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A65E: mov eax, eax
        _emit 0xC0
        _emit 0xA1  // 61A660: mov eax, dword ptr [0x774058]
        _emit 0x58
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61A665: mov dword ptr [0x774040], eax
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x23  // 61A66A: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61A670: or edx, dword ptr [0x774030]
        _emit 0x15
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61A676: mov dword ptr [0x774034], eax
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 61A67B: jmp 0x61a3c0
        _emit 0x40
        _emit 0xFD
        _emit 0xFF
        _emit 0xFF
        _emit 0xA1  // 61A680: mov eax, dword ptr [0x77405c]
        _emit 0x5C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61A685: mov dword ptr [0x774040], eax
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x23  // 61A68A: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61A690: or edx, dword ptr [0x774030]
        _emit 0x15
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61A696: mov dword ptr [0x774034], eax
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 61A69B: jmp 0x61a3c0
        _emit 0x20
        _emit 0xFD
        _emit 0xFF
        _emit 0xFF
        _emit 0xCC  // 61A6A0: int3
        _emit 0xE9  // 61A6A1: jmp 0x619e40
        _emit 0x9A
        _emit 0xF7
        _emit 0xFF
        _emit 0xFF
        _emit 0xCC  // 61A6A6: int3
        _emit 0xFF  // 61A6A7: jmp dword ptr [0x774044]
        _emit 0x25
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2E  // 61A6AD: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A6B0: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A6B3: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A6B6: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A6B9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A6BC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A6BF: nop
        _emit 0xA1  // 61A6C0: mov eax, dword ptr [0x774038]
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40  // 61A6C5: inc eax
        _emit 0xA3  // 61A6C6: mov dword ptr [0x774038], eax
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61A6CB: cmp eax, dword ptr [ebp + 0x18]
        _emit 0x45
        _emit 0x18
        _emit 0x0F  // 61A6CE: jl 0x619cc0
        _emit 0x8C
        _emit 0xEC
        _emit 0xF5
        _emit 0xFF
        _emit 0xFF
        _emit 0x5F  // 61A6D4: pop edi
        _emit 0x5E  // 61A6D5: pop esi
        _emit 0x5B  // 61A6D6: pop ebx
        _emit 0x5D  // 61A6D7: pop ebp
        _emit 0xC3  // 61A6D8: ret
        _emit 0x2E  // 61A6D9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A6DC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A6DF: nop
        _emit 0x8B  // 61A6E0: mov eax, dword ptr [ebp + 0x10]
        _emit 0x45
        _emit 0x10
        _emit 0x8B  // 61A6E3: mov ebx, dword ptr [0x774038]
        _emit 0x1D
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61A6E9: add eax, ebx
        _emit 0xC3
        _emit 0x8B  // 61A6EB: mov esi, dword ptr [0x774008]
        _emit 0x35
        _emit 0x08
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A6F1: mov edi, dword ptr [esi + eax*4]
        _emit 0x3C
        _emit 0x86
        _emit 0x0B  // 61A6F4: or edi, edi
        _emit 0xFF
        _emit 0x0F  // 61A6F6: je 0x61b0e0
        _emit 0x84
        _emit 0xE4
        _emit 0x09
        _emit 0x00
        _emit 0x00
        _emit 0x89  // 61A6FC: mov dword ptr [0x77403c], edi
        _emit 0x3D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A702: mov ecx, dword ptr [0x774058]
        _emit 0x0D
        _emit 0x58
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 61A708: mov dword ptr [0x774040], ecx
        _emit 0x0D
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xF6  // 61A70E: test byte ptr [0x774048], 0x80
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x80
        _emit 0x74  // 61A715: je 0x61a742
        _emit 0x2B
        _emit 0x83  // 61A717: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x8B  // 61A71A: mov edx, dword ptr [eax*4 + 0x774070]
        _emit 0x14
        _emit 0x85
        _emit 0x70
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A721: mov ecx, dword ptr [eax*4 + 0x774060]
        _emit 0x0C
        _emit 0x85
        _emit 0x60
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA1  // 61A728: mov eax, dword ptr [0x774040]
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 61A72D: mov dword ptr [0x774030], edx
        _emit 0x15
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 61A733: mov dword ptr [0x77402c], ecx
        _emit 0x0D
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x23  // 61A739: and eax, ecx
        _emit 0xC1
        _emit 0x0B  // 61A73B: or eax, edx
        _emit 0xC2
        _emit 0xA3  // 61A73D: mov dword ptr [0x774034], eax
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A742: mov esi, dword ptr [0x774010]
        _emit 0x35
        _emit 0x10
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 61A748: xor eax, eax
        _emit 0xC0
        _emit 0x66  // 61A74A: mov ax, word ptr [esi + ebx*4 + 2]
        _emit 0x8B
        _emit 0x44
        _emit 0x9E
        _emit 0x02
        _emit 0x8B  // 61A74F: mov edx, dword ptr [0x774024]
        _emit 0x15
        _emit 0x24
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA9  // 61A755: test eax, 0x8000
        _emit 0x00
        _emit 0x80
        _emit 0x00
        _emit 0x00
        _emit 0x0F  // 61A75A: jne 0x61b0e0
        _emit 0x85
        _emit 0x80
        _emit 0x09
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 61A760: add edx, eax
        _emit 0xD0
        _emit 0x66  // 61A762: mov ax, word ptr [esi + ebx*4]
        _emit 0x8B
        _emit 0x04
        _emit 0x9E
        _emit 0x8B  // 61A766: mov ecx, dword ptr [0x774028]
        _emit 0x0D
        _emit 0x28
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61A76C: sub ecx, eax
        _emit 0xC8
        _emit 0x8B  // 61A76E: mov esi, dword ptr [0x774000]
        _emit 0x35
        _emit 0x00
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A774: mov eax, dword ptr [ebp + 0x10]
        _emit 0x45
        _emit 0x10
        _emit 0x03  // 61A777: add eax, ebx
        _emit 0xC3
        _emit 0x8B  // 61A779: mov eax, dword ptr [esi + eax*4]
        _emit 0x04
        _emit 0x86
        _emit 0xA3  // 61A77C: mov dword ptr [0x774020], eax
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61A781: add eax, ecx
        _emit 0xC1
        _emit 0xA3  // 61A783: mov dword ptr [0x774014], eax
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A788: mov esi, dword ptr [0x77400c]
        _emit 0x35
        _emit 0x0C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A78E: mov eax, dword ptr [esi + ebx*4]
        _emit 0x04
        _emit 0x9E
        _emit 0x03  // 61A791: add eax, dword ptr [ebp + 8]
        _emit 0x45
        _emit 0x08
        _emit 0xA3  // 61A794: mov dword ptr [0x774018], eax
        _emit 0x18
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61A799: cmp edx, dword ptr [edi + 0xc]
        _emit 0x57
        _emit 0x0C
        _emit 0x0F  // 61A79C: jg 0x61b0e0
        _emit 0x8F
        _emit 0x3E
        _emit 0x09
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61A7A2: cmp ecx, dword ptr [edi + 8]
        _emit 0x4F
        _emit 0x08
        _emit 0x7D  // 61A7A5: jge 0x61a7b3
        _emit 0x0C
        _emit 0x8B  // 61A7A7: mov edi, dword ptr [edi + 4]
        _emit 0x7F
        _emit 0x04
        _emit 0x0B  // 61A7AA: or edi, edi
        _emit 0xFF
        _emit 0x75  // 61A7AC: jne 0x61a799
        _emit 0xEB
        _emit 0xE9  // 61A7AE: jmp 0x61b0e0
        _emit 0x2D
        _emit 0x09
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61A7B3: cmp edx, dword ptr [edi + 8]
        _emit 0x57
        _emit 0x08
        _emit 0x7C  // 61A7B6: jl 0x61a7d5
        _emit 0x1D
        _emit 0x3B  // 61A7B8: cmp ecx, dword ptr [edi + 0xc]
        _emit 0x4F
        _emit 0x0C
        _emit 0x7F  // 61A7BB: jg 0x61a7d5
        _emit 0x18
        _emit 0xB8  // 61A7BD: mov eax, 0x61a800
        _emit 0x00
        _emit 0xA8
        _emit 0x61
        _emit 0x00
        _emit 0xA3  // 61A7C2: mov dword ptr [0x774044], eax
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A7C7: mov edi, dword ptr [0x774014]
        _emit 0x3D
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A7CD: mov esi, dword ptr [0x774018]
        _emit 0x35
        _emit 0x18
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xEB  // 61A7D3: jmp 0x61a800
        _emit 0x2B
        _emit 0xB8  // 61A7D5: mov eax, 0x61aba0
        _emit 0xA0
        _emit 0xAB
        _emit 0x61
        _emit 0x00
        _emit 0xA3  // 61A7DA: mov dword ptr [0x774044], eax
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 61A7DF: mov dword ptr [0x77403c], edi
        _emit 0x3D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A7E5: mov edi, dword ptr [0x774014]
        _emit 0x3D
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61A7EB: mov esi, dword ptr [0x774018]
        _emit 0x35
        _emit 0x18
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 61A7F1: jmp 0x61aba0
        _emit 0xAA
        _emit 0x03
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61A7F6: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A7F9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A7FC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A7FF: nop
        _emit 0x33  // 61A800: xor eax, eax
        _emit 0xC0
        _emit 0x8A  // 61A802: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x8B  // 61A804: mov ecx, eax
        _emit 0xC8
        _emit 0x83  // 61A806: and eax, 0xf
        _emit 0xE0
        _emit 0x0F
        _emit 0x46  // 61A809: inc esi
        _emit 0xFF  // 61A80A: jmp dword ptr [eax*4 + 0x618540]
        _emit 0x24
        _emit 0x85
        _emit 0x40
        _emit 0x85
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A811: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A814: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A817: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A81A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A81D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A820: mov eax, ecx
        _emit 0xC1
        _emit 0xC1  // 61A822: shr eax, 4
        _emit 0xE8
        _emit 0x04
        _emit 0xFF  // 61A825: jmp dword ptr [eax*4 + 0x6185c0]
        _emit 0x24
        _emit 0x85
        _emit 0xC0
        _emit 0x85
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A82C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A82F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A832: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A835: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A838: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A83B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A83E: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61A840: shr ecx, 2
        _emit 0xE9
        _emit 0x02
        _emit 0x8B  // 61A843: mov eax, edi
        _emit 0xC7
        _emit 0x83  // 61A845: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 61A848: or al, byte ptr [ecx + 0x618300]
        _emit 0x81
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x0A  // 61A84E: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A854: jmp dword ptr [eax*4 + 0x618600]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x86
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A85B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A85E: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61A860: shl ecx, 4
        _emit 0xE1
        _emit 0x04
        _emit 0x33  // 61A863: xor ebx, ebx
        _emit 0xDB
        _emit 0x8A  // 61A865: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x2A  // 61A867: sub bl, ch
        _emit 0xDD
        _emit 0x8B  // 61A869: mov eax, edi
        _emit 0xC7
        _emit 0x80  // 61A86B: and bl, 0x80
        _emit 0xE3
        _emit 0x80
        _emit 0x83  // 61A86E: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 61A871: or bl, cl
        _emit 0xD9
        _emit 0x0A  // 61A873: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61A879: or al, byte ptr [ebx + 0x618300]
        _emit 0x83
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x46  // 61A87F: inc esi
        _emit 0xFF  // 61A880: jmp dword ptr [eax*4 + 0x618600]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x86
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A887: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A88A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A88D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A890: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A893: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A896: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A899: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A89C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A89F: nop
        _emit 0xC1  // 61A8A0: shr ecx, 2
        _emit 0xE9
        _emit 0x02
        _emit 0x2B  // 61A8A3: sub edi, ecx
        _emit 0xF9
        _emit 0xFF  // 61A8A5: jmp dword ptr [0x774044]
        _emit 0x25
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xC1  // 61A8AB: shl ecx, 4
        _emit 0xE1
        _emit 0x04
        _emit 0x8A  // 61A8AE: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A8B0: inc esi
        _emit 0x2B  // 61A8B1: sub edi, ecx
        _emit 0xF9
        _emit 0xFF  // 61A8B3: jmp dword ptr [0x774044]
        _emit 0x25
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2E  // 61A8B9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A8BC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61A8BF: nop
        _emit 0xC1  // 61A8C0: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61A8C3: jne 0x61a8c8
        _emit 0x03
        _emit 0x8A  // 61A8C5: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A8C7: inc esi
        _emit 0x8B  // 61A8C8: mov eax, edi
        _emit 0xC7
        _emit 0x83  // 61A8CA: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 61A8CD: or al, byte ptr [ecx + 0x618300]
        _emit 0x81
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A8D3: mov ebx, dword ptr [0x774040]
        _emit 0x1D
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61A8D9: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A8DF: jmp dword ptr [eax*4 + 0x618e00]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x8E
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A8E6: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A8E9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A8EC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A8EF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A8F2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A8F5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A8F8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A8FB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A8FE: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61A900: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61A903: jne 0x61a908
        _emit 0x03
        _emit 0x8A  // 61A905: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A907: inc esi
        _emit 0x8A  // 61A908: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x8B  // 61A90A: mov ebx, edi
        _emit 0xDF
        _emit 0x8A  // 61A90C: mov ah, al
        _emit 0xE0
        _emit 0x83  // 61A90E: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0xC1  // 61A911: shl eax, 0x10
        _emit 0xE0
        _emit 0x10
        _emit 0x0A  // 61A914: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8A  // 61A91A: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x0A  // 61A91C: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A922: inc esi
        _emit 0x8A  // 61A923: mov ah, al
        _emit 0xE0
        _emit 0x23  // 61A925: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61A92B: or eax, dword ptr [0x774030]
        _emit 0x05
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A931: jmp dword ptr [ebx*4 + 0x618a00]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x8A
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A938: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A93B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A93E: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61A940: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61A943: jne 0x61a948
        _emit 0x03
        _emit 0x8A  // 61A945: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A947: inc esi
        _emit 0x8A  // 61A948: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x8B  // 61A94A: mov ebx, edi
        _emit 0xDF
        _emit 0x8A  // 61A94C: mov ah, al
        _emit 0xE0
        _emit 0x83  // 61A94E: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0xC1  // 61A951: shl eax, 0x10
        _emit 0xE0
        _emit 0x10
        _emit 0x0A  // 61A954: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8A  // 61A95A: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x0A  // 61A95C: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A962: inc esi
        _emit 0x8A  // 61A963: mov ah, al
        _emit 0xE0
        _emit 0x23  // 61A965: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61A96B: or eax, dword ptr [0x774034]
        _emit 0x05
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61A971: jmp dword ptr [ebx*4 + 0x618a00]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x8A
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A978: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A97B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A97E: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61A980: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61A983: jne 0x61a988
        _emit 0x03
        _emit 0x8A  // 61A985: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61A987: inc esi
        _emit 0x8B  // 61A988: mov eax, edi
        _emit 0xC7
        _emit 0x83  // 61A98A: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 61A98D: or al, byte ptr [ecx + 0x618300]
        _emit 0x81
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61A993: mov ebx, dword ptr [0x77401c]
        _emit 0x1D
        _emit 0x1C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61A999: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 61A99F: xor edx, edx
        _emit 0xD2
        _emit 0xFF  // 61A9A1: jmp dword ptr [eax*4 + 0x619200]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x92
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61A9A8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9AB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9AE: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9B1: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9B4: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9B7: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9BA: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9BD: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x33  // 61A9C0: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61A9C2: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61A9C7: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61A9C9: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61A9CE: inc esi
        _emit 0xB8  // 61A9CF: mov eax, 2
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61A9D4: jmp 0x61aa2a
        _emit 0x54
        _emit 0xA1  // 61A9D6: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61A9DB: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61A9E0: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB8  // 61A9E5: mov eax, 2
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61A9EA: jmp 0x61aa2a
        _emit 0x3E
        _emit 0x2E  // 61A9EC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9EF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9F2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9F5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9F8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61A9FB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61A9FE: mov eax, eax
        _emit 0xC0
        _emit 0x33  // 61AA00: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61AA02: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61AA07: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61AA09: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61AA0E: inc esi
        _emit 0xB8  // 61AA0F: mov eax, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61AA14: jmp 0x61aa2a
        _emit 0x14
        _emit 0xA1  // 61AA16: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61AA1B: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61AA20: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB8  // 61AA25: mov eax, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x85  // 61AA2A: test dword ptr [0x77409c], eax
        _emit 0x05
        _emit 0x9C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x74  // 61AA30: je 0x61aa5b
        _emit 0x29
        _emit 0xA1  // 61AA32: mov eax, dword ptr [0x774090]
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61AA37: mov ebx, edi
        _emit 0xDF
        _emit 0x23  // 61AA39: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x83  // 61AA3F: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0x0B  // 61AA42: or eax, dword ptr [0x774030]
        _emit 0x05
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61AA48: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x0A  // 61AA4E: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61AA54: jmp dword ptr [ebx*4 + 0x618a00]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x8A
        _emit 0x61
        _emit 0x00
        _emit 0x2B  // 61AA5B: sub edi, ecx
        _emit 0xF9
        _emit 0xFF  // 61AA5D: jmp dword ptr [0x774044]
        _emit 0x25
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2E  // 61AA63: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA66: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA69: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA6C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA6F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA72: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA75: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA78: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA7B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61AA7E: mov eax, eax
        _emit 0xC0
        _emit 0xE8  // 61AA80: call 0x61b100
        _emit 0x7B
        _emit 0x06
        _emit 0x00
        _emit 0x00
        _emit 0x2B  // 61AA85: sub edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61AA87: jmp 0x61a800
        _emit 0x74
        _emit 0xFD
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61AA8C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA8F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA92: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA95: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA98: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AA9B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61AA9E: mov eax, eax
        _emit 0xC0
        _emit 0xA1  // 61AAA0: mov eax, dword ptr [0x774058]
        _emit 0x58
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61AAA5: mov dword ptr [0x774040], eax
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xCC  // 61AAAA: int3
        _emit 0x23  // 61AAAB: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61AAB1: or edx, dword ptr [0x774030]
        _emit 0x15
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61AAB7: mov dword ptr [0x774034], eax
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 61AABC: jmp 0x61a800
        _emit 0x3F
        _emit 0xFD
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61AAC1: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AAC4: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AAC7: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AACA: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AACD: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AAD0: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AAD3: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AAD6: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AAD9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AADC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61AADF: nop
        _emit 0xA1  // 61AAE0: mov eax, dword ptr [0x77405c]
        _emit 0x5C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61AAE5: mov dword ptr [0x774040], eax
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xCC  // 61AAEA: int3
        _emit 0x23  // 61AAEB: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61AAF1: or edx, dword ptr [0x774030]
        _emit 0x15
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61AAF7: mov dword ptr [0x774034], eax
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 61AAFC: jmp 0x61a800
        _emit 0xFF
        _emit 0xFC
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61AB01: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB04: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB07: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB0A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB0D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB10: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB13: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB16: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB19: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB1C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61AB1F: nop
        _emit 0xCC  // 61AB20: int3
        _emit 0xE9  // 61AB21: jmp 0x619e40
        _emit 0x1A
        _emit 0xF3
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61AB26: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB29: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB2C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB2F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB32: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB35: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB38: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB3B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61AB3E: mov eax, eax
        _emit 0xC0
    }
}

MATCH_FUNC(0x61AB40)
__declspec(naked) void Asm_61AB40()
{
    __asm {
        _emit 0x8B  // 61AB40: mov esi, dword ptr [0x774050]
        _emit 0x35
        _emit 0x50
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61AB46: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61AB4C: mov ebx, dword ptr [0x77403c]
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61AB52: mov ebx, dword ptr [ebx + 4]
        _emit 0x5B
        _emit 0x04
        _emit 0x0B  // 61AB55: or ebx, ebx
        _emit 0xDB
        _emit 0x0F  // 61AB57: je 0x61b0e0
        _emit 0x84
        _emit 0x83
        _emit 0x05
        _emit 0x00
        _emit 0x00
        _emit 0xC7  // 61AB5D: mov dword ptr [0x774044], 0x61aba0
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA0
        _emit 0xAB
        _emit 0x61
        _emit 0x00
        _emit 0x33  // 61AB67: xor eax, eax
        _emit 0xC0
        _emit 0x8A  // 61AB69: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x2B  // 61AB6B: sub edi, dword ptr [0x774020]
        _emit 0x3D
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61AB71: mov ecx, eax
        _emit 0xC8
        _emit 0x46  // 61AB73: inc esi
        _emit 0x83  // 61AB74: and eax, 0xf
        _emit 0xE0
        _emit 0x0F
        _emit 0x89  // 61AB77: mov dword ptr [0x77403c], ebx
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61AB7D: jmp dword ptr [eax*4 + 0x618500]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x85
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61AB84: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB87: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB8A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB8D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB90: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB93: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB96: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB99: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AB9C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61AB9F: nop
        _emit 0x89  // 61ABA0: mov dword ptr [0x774050], esi
        _emit 0x35
        _emit 0x50
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 61ABA6: xor eax, eax
        _emit 0xC0
        _emit 0x89  // 61ABA8: mov dword ptr [0x774054], edi
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61ABAE: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x2B  // 61ABB0: sub edi, dword ptr [0x774020]
        _emit 0x3D
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61ABB6: mov ecx, eax
        _emit 0xC8
        _emit 0x46  // 61ABB8: inc esi
        _emit 0x83  // 61ABB9: and eax, 0xf
        _emit 0xE0
        _emit 0x0F
        _emit 0x8B  // 61ABBC: mov ebx, dword ptr [0x77403c]
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61ABC2: jmp dword ptr [eax*4 + 0x618500]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x85
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61ABC9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ABCC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ABCF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ABD2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ABD5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ABD8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ABDB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61ABDE: mov eax, eax
        _emit 0xC0
        _emit 0x8B  // 61ABE0: mov eax, ecx
        _emit 0xC1
        _emit 0xC1  // 61ABE2: shr eax, 4
        _emit 0xE8
        _emit 0x04
        _emit 0xFF  // 61ABE5: jmp dword ptr [eax*4 + 0x618580]
        _emit 0x24
        _emit 0x85
        _emit 0x80
        _emit 0x85
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61ABEC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ABEF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ABF2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ABF5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ABF8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ABFB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61ABFE: mov eax, eax
        _emit 0xC0
        _emit 0xC1  // 61AC00: shr ecx, 2
        _emit 0xE9
        _emit 0x02
        _emit 0xEB  // 61AC03: jmp 0x61ac0b
        _emit 0x06
        _emit 0xC1  // 61AC05: shl ecx, 4
        _emit 0xE1
        _emit 0x04
        _emit 0x8A  // 61AC08: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61AC0A: inc esi
        _emit 0x8B  // 61AC0B: mov edx, edi
        _emit 0xD7
        _emit 0x2B  // 61AC0D: sub edx, ecx
        _emit 0xD1
        _emit 0x42  // 61AC0F: inc edx
        _emit 0x3B  // 61AC10: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7F  // 61AC13: jg 0x61ac72
        _emit 0x5D
        _emit 0x3B  // 61AC15: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7C  // 61AC18: jl 0x61ac81
        _emit 0x67
        _emit 0x33  // 61AC1A: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61AC1C: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7E  // 61AC1F: jle 0x61ac2a
        _emit 0x09
        _emit 0x8B  // 61AC21: mov eax, edi
        _emit 0xC7
        _emit 0x2B  // 61AC23: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x03  // 61AC26: add esi, eax
        _emit 0xF0
        _emit 0x2B  // 61AC28: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61AC2A: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61AC2F: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7D  // 61AC32: jge 0x61ac45
        _emit 0x11
        _emit 0x8B  // 61AC34: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 61AC37: sub eax, edx
        _emit 0xC2
        _emit 0x2B  // 61AC39: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61AC3B: mov dword ptr [0x774044], 0x61ab40
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40
        _emit 0xAB
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61AC45: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 61AC4B: xor ebx, ebx
        _emit 0xDB
        _emit 0x2B  // 61AC4D: sub edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2A  // 61AC53: sub bl, ch
        _emit 0xDD
        _emit 0x8B  // 61AC55: mov eax, edi
        _emit 0xC7
        _emit 0x80  // 61AC57: and bl, 0x80
        _emit 0xE3
        _emit 0x80
        _emit 0x83  // 61AC5A: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 61AC5D: or bl, cl
        _emit 0xD9
        _emit 0x0A  // 61AC5F: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61AC65: or al, byte ptr [ebx + 0x618300]
        _emit 0x83
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0xFF  // 61AC6B: jmp dword ptr [eax*4 + 0x618600]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x86
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61AC72: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61AC78: add esi, ecx
        _emit 0xF1
        _emit 0x2B  // 61AC7A: sub edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61AC7C: jmp 0x61aba0
        _emit 0x1F
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61AC81: mov ebx, dword ptr [ebx + 4]
        _emit 0x5B
        _emit 0x04
        _emit 0x0B  // 61AC84: or ebx, ebx
        _emit 0xDB
        _emit 0x75  // 61AC86: jne 0x61ac10
        _emit 0x88
        _emit 0xE9  // 61AC88: jmp 0x61b0e0
        _emit 0x53
        _emit 0x04
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61AC8D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AC90: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AC93: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AC96: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AC99: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AC9C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61AC9F: nop
        _emit 0xC1  // 61ACA0: shr ecx, 2
        _emit 0xE9
        _emit 0x02
        _emit 0x8B  // 61ACA3: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61ACA9: sub edi, ecx
        _emit 0xF9
        _emit 0xFF  // 61ACAB: jmp dword ptr [0x774044]
        _emit 0x25
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xC1  // 61ACB1: shl ecx, 4
        _emit 0xE1
        _emit 0x04
        _emit 0x8B  // 61ACB4: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61ACBA: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61ACBC: inc esi
        _emit 0x2B  // 61ACBD: sub edi, ecx
        _emit 0xF9
        _emit 0xFF  // 61ACBF: jmp dword ptr [0x774044]
        _emit 0x25
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2E  // 61ACC5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ACC8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ACCB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ACCE: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ACD1: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ACD4: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ACD7: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ACDA: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61ACDD: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0xC1  // 61ACE0: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61ACE3: jne 0x61ace8
        _emit 0x03
        _emit 0x8A  // 61ACE5: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61ACE7: inc esi
        _emit 0x8B  // 61ACE8: mov edx, edi
        _emit 0xD7
        _emit 0x2B  // 61ACEA: sub edx, ecx
        _emit 0xD1
        _emit 0x42  // 61ACEC: inc edx
        _emit 0x3B  // 61ACED: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7F  // 61ACF0: jg 0x61ad4c
        _emit 0x5A
        _emit 0x3B  // 61ACF2: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7C  // 61ACF5: jl 0x61ad5b
        _emit 0x64
        _emit 0x33  // 61ACF7: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61ACF9: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7E  // 61ACFC: jle 0x61ad07
        _emit 0x09
        _emit 0x8B  // 61ACFE: mov eax, edi
        _emit 0xC7
        _emit 0x2B  // 61AD00: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x03  // 61AD03: add esi, eax
        _emit 0xF0
        _emit 0x2B  // 61AD05: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61AD07: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61AD0C: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7D  // 61AD0F: jge 0x61ad22
        _emit 0x11
        _emit 0x8B  // 61AD11: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 61AD14: sub eax, edx
        _emit 0xC2
        _emit 0x2B  // 61AD16: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61AD18: mov dword ptr [0x774044], 0x61ab40
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40
        _emit 0xAB
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61AD22: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61AD28: sub edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61AD2E: mov eax, edi
        _emit 0xC7
        _emit 0x83  // 61AD30: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 61AD33: or al, byte ptr [ecx + 0x618300]
        _emit 0x81
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61AD39: mov ebx, dword ptr [0x774040]
        _emit 0x1D
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61AD3F: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61AD45: jmp dword ptr [eax*4 + 0x618e00]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x8E
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61AD4C: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61AD52: add esi, ecx
        _emit 0xF1
        _emit 0x2B  // 61AD54: sub edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61AD56: jmp 0x61aba0
        _emit 0x45
        _emit 0xFE
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61AD5B: mov ebx, dword ptr [ebx + 4]
        _emit 0x5B
        _emit 0x04
        _emit 0x0B  // 61AD5E: or ebx, ebx
        _emit 0xDB
        _emit 0x75  // 61AD60: jne 0x61aced
        _emit 0x8B
        _emit 0xE9  // 61AD62: jmp 0x61b0e0
        _emit 0x79
        _emit 0x03
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61AD67: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AD6A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AD6D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AD70: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AD73: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AD76: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AD79: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AD7C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61AD7F: nop
        _emit 0xC1  // 61AD80: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61AD83: jne 0x61ad88
        _emit 0x03
        _emit 0x8A  // 61AD85: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61AD87: inc esi
        _emit 0x8B  // 61AD88: mov edx, edi
        _emit 0xD7
        _emit 0x2B  // 61AD8A: sub edx, ecx
        _emit 0xD1
        _emit 0x42  // 61AD8C: inc edx
        _emit 0x3B  // 61AD8D: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7F  // 61AD90: jg 0x61adfc
        _emit 0x6A
        _emit 0x3B  // 61AD92: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7C  // 61AD95: jl 0x61ae0a
        _emit 0x73
        _emit 0x33  // 61AD97: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61AD99: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7E  // 61AD9C: jle 0x61ada5
        _emit 0x07
        _emit 0x8B  // 61AD9E: mov eax, edi
        _emit 0xC7
        _emit 0x2B  // 61ADA0: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x2B  // 61ADA3: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61ADA5: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61ADAA: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7D  // 61ADAD: jge 0x61adc0
        _emit 0x11
        _emit 0x8B  // 61ADAF: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 61ADB2: sub eax, edx
        _emit 0xC2
        _emit 0x2B  // 61ADB4: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61ADB6: mov dword ptr [0x774044], 0x61ab40
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40
        _emit 0xAB
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61ADC0: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61ADC6: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x2B  // 61ADC8: sub edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61ADCE: mov ah, al
        _emit 0xE0
        _emit 0x8B  // 61ADD0: mov ebx, edi
        _emit 0xDF
        _emit 0xC1  // 61ADD2: shl eax, 0x10
        _emit 0xE0
        _emit 0x10
        _emit 0x83  // 61ADD5: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0x8A  // 61ADD8: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x0A  // 61ADDA: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8A  // 61ADE0: mov ah, al
        _emit 0xE0
        _emit 0x0A  // 61ADE2: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x23  // 61ADE8: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61ADEE: or eax, dword ptr [0x774030]
        _emit 0x05
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61ADF4: inc esi
        _emit 0xFF  // 61ADF5: jmp dword ptr [ebx*4 + 0x618a00]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x8A
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61ADFC: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61AE02: inc esi
        _emit 0x2B  // 61AE03: sub edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61AE05: jmp 0x61aba0
        _emit 0x96
        _emit 0xFD
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61AE0A: mov ebx, dword ptr [ebx + 4]
        _emit 0x5B
        _emit 0x04
        _emit 0x0B  // 61AE0D: or ebx, ebx
        _emit 0xDB
        _emit 0x0F  // 61AE0F: jne 0x61ad8d
        _emit 0x85
        _emit 0x78
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        _emit 0xE9  // 61AE15: jmp 0x61b0e0
        _emit 0xC6
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61AE1A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AE1D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0xC1  // 61AE20: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61AE23: jne 0x61ae28
        _emit 0x03
        _emit 0x8A  // 61AE25: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61AE27: inc esi
        _emit 0x8B  // 61AE28: mov edx, edi
        _emit 0xD7
        _emit 0x2B  // 61AE2A: sub edx, ecx
        _emit 0xD1
        _emit 0x42  // 61AE2C: inc edx
        _emit 0x3B  // 61AE2D: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7F  // 61AE30: jg 0x61ae9c
        _emit 0x6A
        _emit 0x3B  // 61AE32: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7C  // 61AE35: jl 0x61aeaa
        _emit 0x73
        _emit 0x33  // 61AE37: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61AE39: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7E  // 61AE3C: jle 0x61ae45
        _emit 0x07
        _emit 0x8B  // 61AE3E: mov eax, edi
        _emit 0xC7
        _emit 0x2B  // 61AE40: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x2B  // 61AE43: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61AE45: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61AE4A: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7D  // 61AE4D: jge 0x61ae60
        _emit 0x11
        _emit 0x8B  // 61AE4F: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 61AE52: sub eax, edx
        _emit 0xC2
        _emit 0x2B  // 61AE54: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61AE56: mov dword ptr [0x774044], 0x61ab40
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40
        _emit 0xAB
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61AE60: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61AE66: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x2B  // 61AE68: sub edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61AE6E: mov ah, al
        _emit 0xE0
        _emit 0x8B  // 61AE70: mov ebx, edi
        _emit 0xDF
        _emit 0xC1  // 61AE72: shl eax, 0x10
        _emit 0xE0
        _emit 0x10
        _emit 0x83  // 61AE75: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0x8A  // 61AE78: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x0A  // 61AE7A: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8A  // 61AE80: mov ah, al
        _emit 0xE0
        _emit 0x0A  // 61AE82: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61AE88: inc esi
        _emit 0x23  // 61AE89: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61AE8F: or eax, dword ptr [0x774034]
        _emit 0x05
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61AE95: jmp dword ptr [ebx*4 + 0x618a00]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x8A
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61AE9C: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61AEA2: inc esi
        _emit 0x2B  // 61AEA3: sub edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61AEA5: jmp 0x61aba0
        _emit 0xF6
        _emit 0xFC
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61AEAA: mov ebx, dword ptr [ebx + 4]
        _emit 0x5B
        _emit 0x04
        _emit 0x0B  // 61AEAD: or ebx, ebx
        _emit 0xDB
        _emit 0x0F  // 61AEAF: jne 0x61ae2d
        _emit 0x85
        _emit 0x78
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        _emit 0xE9  // 61AEB5: jmp 0x61b0e0
        _emit 0x26
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61AEBA: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AEBD: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0xC1  // 61AEC0: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61AEC3: jne 0x61aec8
        _emit 0x03
        _emit 0x8A  // 61AEC5: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61AEC7: inc esi
        _emit 0x8B  // 61AEC8: mov edx, edi
        _emit 0xD7
        _emit 0x2B  // 61AECA: sub edx, ecx
        _emit 0xD1
        _emit 0x42  // 61AECC: inc edx
        _emit 0x3B  // 61AECD: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7F  // 61AED0: jg 0x61af2c
        _emit 0x5A
        _emit 0x3B  // 61AED2: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7C  // 61AED5: jl 0x61af39
        _emit 0x62
        _emit 0x33  // 61AED7: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61AED9: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7E  // 61AEDC: jle 0x61aee5
        _emit 0x07
        _emit 0x8B  // 61AEDE: mov eax, edi
        _emit 0xC7
        _emit 0x2B  // 61AEE0: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x2B  // 61AEE3: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61AEE5: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61AEEA: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7D  // 61AEED: jge 0x61af00
        _emit 0x11
        _emit 0x8B  // 61AEEF: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 61AEF2: sub eax, edx
        _emit 0xC2
        _emit 0x2B  // 61AEF4: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61AEF6: mov dword ptr [0x774044], 0x61ab40
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40
        _emit 0xAB
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61AF00: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61AF06: sub edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61AF0C: mov eax, edi
        _emit 0xC7
        _emit 0x83  // 61AF0E: and eax, 3
        _emit 0xE0
        _emit 0x03
        _emit 0x0A  // 61AF11: or al, byte ptr [ecx + 0x618300]
        _emit 0x81
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61AF17: mov ebx, dword ptr [0x77401c]
        _emit 0x1D
        _emit 0x1C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0A  // 61AF1D: or al, byte ptr [0x774048]
        _emit 0x05
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 61AF23: xor edx, edx
        _emit 0xD2
        _emit 0xFF  // 61AF25: jmp dword ptr [eax*4 + 0x619200]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x92
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61AF2C: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61AF32: sub edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61AF34: jmp 0x61aba0
        _emit 0x67
        _emit 0xFC
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61AF39: mov ebx, dword ptr [ebx + 4]
        _emit 0x5B
        _emit 0x04
        _emit 0x0B  // 61AF3C: or ebx, ebx
        _emit 0xDB
        _emit 0x75  // 61AF3E: jne 0x61aecd
        _emit 0x8D
        _emit 0xE9  // 61AF40: jmp 0x61b0e0
        _emit 0x9B
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61AF45: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF48: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF4B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF4E: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF51: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF54: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF57: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF5A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF5D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x33  // 61AF60: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61AF62: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61AF67: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61AF69: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61AF6E: inc esi
        _emit 0xB8  // 61AF6F: mov eax, 2
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61AF74: jmp 0x61afca
        _emit 0x54
        _emit 0xA1  // 61AF76: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61AF7B: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61AF80: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB8  // 61AF85: mov eax, 2
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61AF8A: jmp 0x61afca
        _emit 0x3E
        _emit 0x2E  // 61AF8C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF8F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF92: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF95: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF98: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61AF9B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61AF9E: mov eax, eax
        _emit 0xC0
        _emit 0x33  // 61AFA0: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61AFA2: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61AFA7: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61AFA9: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61AFAE: inc esi
        _emit 0xB8  // 61AFAF: mov eax, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xEB  // 61AFB4: jmp 0x61afca
        _emit 0x14
        _emit 0xA1  // 61AFB6: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61AFBB: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61AFC0: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB8  // 61AFC5: mov eax, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x85  // 61AFCA: test dword ptr [0x77409c], eax
        _emit 0x05
        _emit 0x9C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x74  // 61AFD0: je 0x61b03f
        _emit 0x6D
        _emit 0x8B  // 61AFD2: mov edx, edi
        _emit 0xD7
        _emit 0x2B  // 61AFD4: sub edx, ecx
        _emit 0xD1
        _emit 0x42  // 61AFD6: inc edx
        _emit 0x3B  // 61AFD7: cmp edx, dword ptr [ebx + 0xc]
        _emit 0x53
        _emit 0x0C
        _emit 0x7F  // 61AFDA: jg 0x61b03f
        _emit 0x63
        _emit 0x3B  // 61AFDC: cmp edi, dword ptr [ebx + 8]
        _emit 0x7B
        _emit 0x08
        _emit 0x7C  // 61AFDF: jl 0x61b04c
        _emit 0x6B
        _emit 0x33  // 61AFE1: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61AFE3: cmp edi, dword ptr [ebx + 0xc]
        _emit 0x7B
        _emit 0x0C
        _emit 0x7E  // 61AFE6: jle 0x61afef
        _emit 0x07
        _emit 0x8B  // 61AFE8: mov eax, edi
        _emit 0xC7
        _emit 0x2B  // 61AFEA: sub eax, dword ptr [ebx + 0xc]
        _emit 0x43
        _emit 0x0C
        _emit 0x2B  // 61AFED: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61AFEF: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61AFF4: cmp edx, dword ptr [ebx + 8]
        _emit 0x53
        _emit 0x08
        _emit 0x7D  // 61AFF7: jge 0x61b00a
        _emit 0x11
        _emit 0x8B  // 61AFF9: mov eax, dword ptr [ebx + 8]
        _emit 0x43
        _emit 0x08
        _emit 0x2B  // 61AFFC: sub eax, edx
        _emit 0xC2
        _emit 0x2B  // 61AFFE: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61B000: mov dword ptr [0x774044], 0x61ab40
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40
        _emit 0xAB
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61B00A: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA1  // 61B010: mov eax, dword ptr [0x774090]
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B015: sub edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x23  // 61B01B: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B021: mov ebx, edi
        _emit 0xDF
        _emit 0x0B  // 61B023: or eax, dword ptr [0x774030]
        _emit 0x05
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x83  // 61B029: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0x0A  // 61B02C: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0x0A  // 61B032: or bl, byte ptr [0x774048]
        _emit 0x1D
        _emit 0x48
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61B038: jmp dword ptr [ebx*4 + 0x618a00]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x8A
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61B03F: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B045: sub edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61B047: jmp 0x61aba0
        _emit 0x54
        _emit 0xFB
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61B04C: mov ebx, dword ptr [ebx + 4]
        _emit 0x5B
        _emit 0x04
        _emit 0x0B  // 61B04F: or ebx, ebx
        _emit 0xDB
        _emit 0x75  // 61B051: jne 0x61afd7
        _emit 0x84
        _emit 0xE9  // 61B053: jmp 0x61b0e0
        _emit 0x88
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61B058: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B05B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61B05E: mov eax, eax
        _emit 0xC0
        _emit 0xE8  // 61B060: call 0x61b100
        _emit 0x9B
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x2B  // 61B065: sub edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61B067: jmp 0x61aba0
        _emit 0x34
        _emit 0xFB
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61B06C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B06F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B072: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B075: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B078: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B07B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61B07E: mov eax, eax
        _emit 0xC0
        _emit 0xA1  // 61B080: mov eax, dword ptr [0x774058]
        _emit 0x58
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61B085: mov dword ptr [0x774040], eax
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x23  // 61B08A: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61B090: or edx, dword ptr [0x774030]
        _emit 0x15
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61B096: mov dword ptr [0x774034], eax
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 61B09B: jmp 0x61a800
        _emit 0x60
        _emit 0xF7
        _emit 0xFF
        _emit 0xFF
        _emit 0xA1  // 61B0A0: mov eax, dword ptr [0x77405c]
        _emit 0x5C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61B0A5: mov dword ptr [0x774040], eax
        _emit 0x40
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x23  // 61B0AA: and eax, dword ptr [0x77402c]
        _emit 0x05
        _emit 0x2C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0B  // 61B0B0: or edx, dword ptr [0x774030]
        _emit 0x15
        _emit 0x30
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61B0B6: mov dword ptr [0x774034], eax
        _emit 0x34
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 61B0BB: jmp 0x61a800
        _emit 0x40
        _emit 0xF7
        _emit 0xFF
        _emit 0xFF
        _emit 0xCC  // 61B0C0: int3
        _emit 0xE9  // 61B0C1: jmp 0x619e40
        _emit 0x7A
        _emit 0xED
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61B0C6: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B0C9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B0CC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B0CF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B0D2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B0D5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B0D8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B0DB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61B0DE: mov eax, eax
        _emit 0xC0
        _emit 0xA1  // 61B0E0: mov eax, dword ptr [0x774038]
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40  // 61B0E5: inc eax
        _emit 0xA3  // 61B0E6: mov dword ptr [0x774038], eax
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B0EB: cmp eax, dword ptr [ebp + 0x18]
        _emit 0x45
        _emit 0x18
        _emit 0x0F  // 61B0EE: jl 0x61a6e0
        _emit 0x8C
        _emit 0xEC
        _emit 0xF5
        _emit 0xFF
        _emit 0xFF
        _emit 0x5F  // 61B0F4: pop edi
        _emit 0x5E  // 61B0F5: pop esi
        _emit 0x5B  // 61B0F6: pop ebx
        _emit 0x5D  // 61B0F7: pop ebp
        _emit 0xC3  // 61B0F8: ret
    }
}

MATCH_FUNC(0x61B100)
__declspec(naked) void Asm_61B100()
{
    __asm {
        _emit 0x33  // 61B100: xor eax, eax
        _emit 0xC0
        _emit 0x8A  // 61B102: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x8B  // 61B104: mov ecx, eax
        _emit 0xC8
        _emit 0x46  // 61B106: inc esi
        _emit 0x83  // 61B107: and eax, 0xf
        _emit 0xE0
        _emit 0x0F
        _emit 0xFF  // 61B10A: jmp dword ptr [eax*4 + 0x619600]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x96
        _emit 0x61
        _emit 0x00
        _emit 0xC1  // 61B111: shr ecx, 2
        _emit 0xE9
        _emit 0x02
        _emit 0x03  // 61B114: add esi, ecx
        _emit 0xF1
        _emit 0xC3  // 61B116: ret
        _emit 0xC1  // 61B117: shr ecx, 2
        _emit 0xE9
        _emit 0x02
        _emit 0xC3  // 61B11A: ret
        _emit 0xC1  // 61B11B: shl ecx, 4
        _emit 0xE1
        _emit 0x04
        _emit 0x8A  // 61B11E: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61B120: inc esi
        _emit 0x03  // 61B121: add esi, ecx
        _emit 0xF1
        _emit 0xC3  // 61B123: ret
        _emit 0xC1  // 61B124: shl ecx, 4
        _emit 0xE1
        _emit 0x04
        _emit 0x8A  // 61B127: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61B129: inc esi
        _emit 0xC3  // 61B12A: ret
        _emit 0xC1  // 61B12B: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61B12E: jne 0x61b133
        _emit 0x03
        _emit 0x8A  // 61B130: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61B132: inc esi
        _emit 0x03  // 61B133: add esi, ecx
        _emit 0xF1
        _emit 0xC3  // 61B135: ret
        _emit 0xC1  // 61B136: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61B139: jne 0x61b13e
        _emit 0x03
        _emit 0x8A  // 61B13B: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61B13D: inc esi
        _emit 0x46  // 61B13E: inc esi
        _emit 0xC3  // 61B13F: ret
        _emit 0xC1  // 61B140: shr ecx, 4
        _emit 0xE9
        _emit 0x04
        _emit 0x75  // 61B143: jne 0x61b148
        _emit 0x03
        _emit 0x8A  // 61B145: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61B147: inc esi
        _emit 0xC3  // 61B148: ret
        _emit 0x8B  // 61B149: mov eax, ecx
        _emit 0xC1
        _emit 0xC1  // 61B14B: shr eax, 4
        _emit 0xE8
        _emit 0x04
        _emit 0xFF  // 61B14E: jmp dword ptr [eax*4 + 0x619640]
        _emit 0x24
        _emit 0x85
        _emit 0x40
        _emit 0x96
        _emit 0x61
        _emit 0x00
        _emit 0xB9  // 61B155: mov ecx, 0
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xC3  // 61B15A: ret
        _emit 0xCC  // 61B15B: int3
        _emit 0xB9  // 61B15C: mov ecx, 0
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xC3  // 61B161: ret
        _emit 0xB9  // 61B162: mov ecx, 0
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xC3  // 61B167: ret
        _emit 0xB9  // 61B168: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xC3  // 61B16D: ret
        _emit 0x8A  // 61B16E: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61B170: inc esi
        _emit 0xC3  // 61B171: ret
        _emit 0x8A  // 61B172: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0x46  // 61B174: inc esi
        _emit 0x03  // 61B175: add esi, ecx
        _emit 0xF1
        _emit 0x03  // 61B177: add ecx, ecx
        _emit 0xC9
        _emit 0x49  // 61B179: dec ecx
        _emit 0xC3  // 61B17A: ret
        _emit 0xCC  // 61B17B: int3
        _emit 0xB9  // 61B17C: mov ecx, 0
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xC3  // 61B181: ret
        _emit 0x2E  // 61B182: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B185: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B188: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B18B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B18E: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B191: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B194: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B197: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B19A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B19D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
    }
}

MATCH_FUNC(0x61B1A0)
__declspec(naked) void Asm_61B1A0()
{
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        mov ebx, dword ptr [ebp+8]
        _emit 0x89
        _emit 0x1D
        _emit 0xA0
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov eax, dword ptr [ebp+0xc]
        _emit 0xA3
        _emit 0xA4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov eax, dword ptr [ebp+0x10]
        _emit 0xA3
        _emit 0xA8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        add eax, dword ptr [ebx+4]
        dec eax
        _emit 0xA3
        _emit 0xAC
        _emit 0x40
        _emit 0x77
        _emit 0x00
        mov eax, dword ptr [ebx+0xc]
        _emit 0xA3
        _emit 0xB0
        _emit 0x40
        _emit 0x77
        _emit 0x00
        pop ebx
        pop ebp
        ret
    }
}

MATCH_FUNC(0x61B1E0)
__declspec(naked) void Asm_61B1E0()
{
    __asm {
        _emit 0x55  // 61B1E0: push ebp
        _emit 0x8B  // 61B1E1: mov ebp, esp
        _emit 0xEC
        _emit 0x53  // 61B1E3: push ebx
        _emit 0x56  // 61B1E4: push esi
        _emit 0x57  // 61B1E5: push edi
        _emit 0x8B  // 61B1E6: mov eax, dword ptr [ebp + 0x10]
        _emit 0x45
        _emit 0x10
        _emit 0x8B  // 61B1E9: mov ecx, dword ptr [ebp + 0x18]
        _emit 0x4D
        _emit 0x18
        _emit 0x33  // 61B1EC: xor edx, edx
        _emit 0xD2
        _emit 0x8D  // 61B1EE: lea ebx, [ecx + eax - 1]
        _emit 0x5C
        _emit 0x01
        _emit 0xFF
        _emit 0x3B  // 61B1F2: cmp ebx, dword ptr [0x774080]
        _emit 0x1D
        _emit 0x80
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B1F8: jl 0x61b974
        _emit 0x8C
        _emit 0x76
        _emit 0x07
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B1FE: cmp eax, dword ptr [0x774084]
        _emit 0x05
        _emit 0x84
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B204: jg 0x61b974
        _emit 0x8F
        _emit 0x6A
        _emit 0x07
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B20A: cmp ebx, dword ptr [0x7740a8]
        _emit 0x1D
        _emit 0xA8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B210: jl 0x61b974
        _emit 0x8C
        _emit 0x5E
        _emit 0x07
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B216: cmp eax, dword ptr [0x7740ac]
        _emit 0x05
        _emit 0xAC
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B21C: jg 0x61b974
        _emit 0x8F
        _emit 0x52
        _emit 0x07
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B222: cmp eax, dword ptr [0x774080]
        _emit 0x05
        _emit 0x80
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7D  // 61B228: jge 0x61b23c
        _emit 0x12
        _emit 0x8B  // 61B22A: mov edx, dword ptr [0x774080]
        _emit 0x15
        _emit 0x80
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B230: sub edx, eax
        _emit 0xD0
        _emit 0x33  // 61B232: xor eax, eax
        _emit 0xC0
        _emit 0x2B  // 61B234: sub ecx, edx
        _emit 0xCA
        _emit 0xC1  // 61B236: shl edx, 2
        _emit 0xE2
        _emit 0x02
        _emit 0x89  // 61B239: mov dword ptr [ebp + 0x10], eax
        _emit 0x45
        _emit 0x10
        _emit 0x3B  // 61B23C: cmp ebx, dword ptr [0x774084]
        _emit 0x1D
        _emit 0x84
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7E  // 61B242: jle 0x61b24c
        _emit 0x08
        _emit 0x2B  // 61B244: sub ebx, dword ptr [0x774084]
        _emit 0x1D
        _emit 0x84
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B24A: sub ecx, ebx
        _emit 0xCB
        _emit 0x89  // 61B24C: mov dword ptr [ebp + 0x18], ecx
        _emit 0x4D
        _emit 0x18
        _emit 0x33  // 61B24F: xor ebx, ebx
        _emit 0xDB
        _emit 0x89  // 61B251: mov dword ptr [0x774038], ebx
        _emit 0x1D
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B257: mov eax, dword ptr [ebp + 0xc]
        _emit 0x45
        _emit 0x0C
        _emit 0xA3  // 61B25A: mov dword ptr [0x774024], eax
        _emit 0x24
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B25F: cmp eax, dword ptr [0x77408c]
        _emit 0x05
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B265: jg 0x61b974
        _emit 0x8F
        _emit 0x09
        _emit 0x07
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 61B26B: add eax, dword ptr [ebp + 0x14]
        _emit 0x45
        _emit 0x14
        _emit 0x48  // 61B26E: dec eax
        _emit 0xA3  // 61B26F: mov dword ptr [0x774028], eax
        _emit 0x28
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B274: cmp eax, dword ptr [0x774088]
        _emit 0x05
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B27A: jl 0x61b974
        _emit 0x8C
        _emit 0xF4
        _emit 0x06
        _emit 0x00
        _emit 0x00
        _emit 0x8B  // 61B280: mov eax, dword ptr [ebp + 0x1c]
        _emit 0x45
        _emit 0x1C
        _emit 0x03  // 61B283: add eax, dword ptr [ebp + 8]
        _emit 0x45
        _emit 0x08
        _emit 0x03  // 61B286: add eax, edx
        _emit 0xC2
        _emit 0xA3  // 61B288: mov dword ptr [0x77400c], eax
        _emit 0x0C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B28D: mov eax, dword ptr [ebp + 0x20]
        _emit 0x45
        _emit 0x20
        _emit 0x03  // 61B290: add eax, dword ptr [ebp + 8]
        _emit 0x45
        _emit 0x08
        _emit 0x03  // 61B293: add eax, edx
        _emit 0xC2
        _emit 0xA3  // 61B295: mov dword ptr [0x774010], eax
        _emit 0x10
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B29A: mov eax, dword ptr [ebp + 0x24]
        _emit 0x45
        _emit 0x24
        _emit 0xA9  // 61B29D: test eax, 2
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x0F  // 61B2A2: jne 0x61b619
        _emit 0x85
        _emit 0x71
        _emit 0x03
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61B2A8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B2AB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B2AE: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B2B1: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B2B4: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B2B7: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B2BA: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B2BD: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61B2C0: mov eax, dword ptr [ebp + 0x10]
        _emit 0x45
        _emit 0x10
        _emit 0x8B  // 61B2C3: mov ebx, dword ptr [0x774038]
        _emit 0x1D
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61B2C9: add eax, ebx
        _emit 0xC3
        _emit 0x3B  // 61B2CB: cmp eax, dword ptr [0x7740a8]
        _emit 0x05
        _emit 0xA8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B2D1: jl 0x61b600
        _emit 0x8C
        _emit 0x29
        _emit 0x03
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B2D7: cmp eax, dword ptr [0x7740ac]
        _emit 0x05
        _emit 0xAC
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B2DD: jg 0x61b974
        _emit 0x8F
        _emit 0x91
        _emit 0x06
        _emit 0x00
        _emit 0x00
        _emit 0x2B  // 61B2E3: sub eax, dword ptr [0x7740a8]
        _emit 0x05
        _emit 0xA8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B2E9: mov esi, dword ptr [0x7740b0]
        _emit 0x35
        _emit 0xB0
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B2EF: mov edi, dword ptr [esi + eax*4]
        _emit 0x3C
        _emit 0x86
        _emit 0x83  // 61B2F2: add edi, 8
        _emit 0xC7
        _emit 0x08
        _emit 0x89  // 61B2F5: mov dword ptr [0x77403c], edi
        _emit 0x3D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B2FB: mov esi, dword ptr [0x774010]
        _emit 0x35
        _emit 0x10
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 61B301: xor eax, eax
        _emit 0xC0
        _emit 0x66  // 61B303: mov ax, word ptr [esi + ebx*4]
        _emit 0x8B
        _emit 0x04
        _emit 0x9E
        _emit 0x8B  // 61B307: mov edx, dword ptr [0x774024]
        _emit 0x15
        _emit 0x24
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA9  // 61B30D: test eax, 0x8000
        _emit 0x00
        _emit 0x80
        _emit 0x00
        _emit 0x00
        _emit 0x0F  // 61B312: jne 0x61b600
        _emit 0x85
        _emit 0xE8
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 61B318: add edx, eax
        _emit 0xD0
        _emit 0x66  // 61B31A: mov ax, word ptr [esi + ebx*4 + 2]
        _emit 0x8B
        _emit 0x44
        _emit 0x9E
        _emit 0x02
        _emit 0x8B  // 61B31F: mov ecx, dword ptr [0x774028]
        _emit 0x0D
        _emit 0x28
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B325: sub ecx, eax
        _emit 0xC8
        _emit 0x8B  // 61B327: mov esi, dword ptr [0x774000]
        _emit 0x35
        _emit 0x00
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B32D: mov eax, dword ptr [ebp + 0x10]
        _emit 0x45
        _emit 0x10
        _emit 0x03  // 61B330: add eax, ebx
        _emit 0xC3
        _emit 0x8B  // 61B332: mov eax, dword ptr [esi + eax*4]
        _emit 0x04
        _emit 0x86
        _emit 0xA3  // 61B335: mov dword ptr [0x774020], eax
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61B33A: add eax, edx
        _emit 0xC2
        _emit 0xA3  // 61B33C: mov dword ptr [0x774014], eax
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B341: mov esi, dword ptr [0x77400c]
        _emit 0x35
        _emit 0x0C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B347: mov eax, dword ptr [esi + ebx*4]
        _emit 0x04
        _emit 0x9E
        _emit 0x03  // 61B34A: add eax, dword ptr [ebp + 8]
        _emit 0x45
        _emit 0x08
        _emit 0xA3  // 61B34D: mov dword ptr [0x774018], eax
        _emit 0x18
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B352: mov eax, dword ptr [edi]
        _emit 0x07
        _emit 0x8B  // 61B354: mov ebx, dword ptr [edi + 4]
        _emit 0x5F
        _emit 0x04
        _emit 0xA9  // 61B357: test eax, 0x80000000
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x80
        _emit 0x0F  // 61B35C: jne 0x61b600
        _emit 0x85
        _emit 0x9E
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 61B362: add eax, dword ptr [0x7740a4]
        _emit 0x05
        _emit 0xA4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B368: cmp eax, dword ptr [0x774088]
        _emit 0x05
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7D  // 61B36E: jge 0x61b375
        _emit 0x05
        _emit 0xA1  // 61B370: mov eax, dword ptr [0x774088]
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61B375: add ebx, dword ptr [0x7740a4]
        _emit 0x1D
        _emit 0xA4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B37B: cmp ebx, dword ptr [0x774088]
        _emit 0x1D
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7C  // 61B381: jl 0x61b3a9
        _emit 0x26
        _emit 0x3B  // 61B383: cmp eax, dword ptr [0x77408c]
        _emit 0x05
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B389: jg 0x61b600
        _emit 0x8F
        _emit 0x71
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B38F: cmp ebx, dword ptr [0x77408c]
        _emit 0x1D
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7E  // 61B395: jle 0x61b39d
        _emit 0x06
        _emit 0x8B  // 61B397: mov ebx, dword ptr [0x77408c]
        _emit 0x1D
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B39D: cmp ecx, eax
        _emit 0xC8
        _emit 0x0F  // 61B39F: jl 0x61b600
        _emit 0x8C
        _emit 0x5B
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B3A5: cmp edx, ebx
        _emit 0xD3
        _emit 0x7E  // 61B3A7: jle 0x61b3ae
        _emit 0x05
        _emit 0x83  // 61B3A9: add edi, 8
        _emit 0xC7
        _emit 0x08
        _emit 0xEB  // 61B3AC: jmp 0x61b352
        _emit 0xA4
        _emit 0xB8  // 61B3AE: mov eax, 0x61b440
        _emit 0x40
        _emit 0xB4
        _emit 0x61
        _emit 0x00
        _emit 0xA3  // 61B3B3: mov dword ptr [0x774044], eax
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 61B3B8: mov dword ptr [0x77403c], edi
        _emit 0x3D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B3BE: mov edi, dword ptr [0x774014]
        _emit 0x3D
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B3C4: mov esi, dword ptr [0x774018]
        _emit 0x35
        _emit 0x18
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 61B3CA: jmp 0x61b440
        _emit 0x71
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61B3CF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B3D2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B3D5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B3D8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B3DB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61B3DE: mov eax, eax
        _emit 0xC0
    }
}

MATCH_FUNC(0x61B3E0)
__declspec(naked) void Asm_61B3E0()
{
    __asm {
        _emit 0x8B  // 61B3E0: mov esi, dword ptr [0x774050]
        _emit 0x35
        _emit 0x50
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B3E6: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B3EC: mov ebx, dword ptr [0x77403c]
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x83  // 61B3F2: add ebx, 8
        _emit 0xC3
        _emit 0x08
        _emit 0xF7  // 61B3F5: test dword ptr [ebx], 0x80000000
        _emit 0x03
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x80
        _emit 0x0F  // 61B3FB: jne 0x61b600
        _emit 0x85
        _emit 0xFF
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0xC7  // 61B401: mov dword ptr [0x774044], 0x61b440
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40
        _emit 0xB4
        _emit 0x61
        _emit 0x00
        _emit 0x33  // 61B40B: xor eax, eax
        _emit 0xC0
        _emit 0x8A  // 61B40D: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x2B  // 61B40F: sub edi, dword ptr [0x774020]
        _emit 0x3D
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B415: mov ecx, eax
        _emit 0xC8
        _emit 0x46  // 61B417: inc esi
        _emit 0x83  // 61B418: and eax, 0xf
        _emit 0xE0
        _emit 0x0F
        _emit 0x89  // 61B41B: mov dword ptr [0x77403c], ebx
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61B421: jmp dword ptr [eax*4 + 0x619680]
        _emit 0x24
        _emit 0x85
        _emit 0x80
        _emit 0x96
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61B428: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B42B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B42E: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B431: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B434: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B437: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B43A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B43D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x89  // 61B440: mov dword ptr [0x774050], esi
        _emit 0x35
        _emit 0x50
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 61B446: xor eax, eax
        _emit 0xC0
        _emit 0x89  // 61B448: mov dword ptr [0x774054], edi
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61B44E: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x2B  // 61B450: sub edi, dword ptr [0x774020]
        _emit 0x3D
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B456: mov ecx, eax
        _emit 0xC8
        _emit 0x46  // 61B458: inc esi
        _emit 0x83  // 61B459: and eax, 0xf
        _emit 0xE0
        _emit 0x0F
        _emit 0x8B  // 61B45C: mov ebx, dword ptr [0x77403c]
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61B462: jmp dword ptr [eax*4 + 0x619680]
        _emit 0x24
        _emit 0x85
        _emit 0x80
        _emit 0x96
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61B469: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B46C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B46F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B472: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B475: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B478: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B47B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61B47E: mov eax, eax
        _emit 0xC0
        _emit 0x4E  // 61B480: dec esi
        _emit 0xE8  // 61B481: call 0x61b100
        _emit 0x7A
        _emit 0xFC
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61B486: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61B48C: add edi, ecx
        _emit 0xF9
        _emit 0xEB  // 61B48E: jmp 0x61b440
        _emit 0xB0
        _emit 0xE8  // 61B490: call 0x61b100
        _emit 0x6B
        _emit 0xFC
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61B495: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61B49B: add edi, ecx
        _emit 0xF9
        _emit 0xEB  // 61B49D: jmp 0x61b440
        _emit 0xA1
        _emit 0x90  // 61B49F: nop
        _emit 0x8B  // 61B4A0: mov eax, ecx
        _emit 0xC1
        _emit 0xC1  // 61B4A2: shr eax, 4
        _emit 0xE8
        _emit 0x04
        _emit 0xFF  // 61B4A5: jmp dword ptr [eax*4 + 0x6196c0]
        _emit 0x24
        _emit 0x85
        _emit 0xC0
        _emit 0x96
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61B4AC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4AF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4B2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4B5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4B8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4BB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61B4BE: mov eax, eax
        _emit 0xC0
        _emit 0x33  // 61B4C0: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61B4C2: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61B4C7: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61B4C9: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61B4CE: inc esi
        _emit 0xEB  // 61B4CF: jmp 0x61b520
        _emit 0x4F
        _emit 0xA1  // 61B4D1: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61B4D6: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61B4DB: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xEB  // 61B4E0: jmp 0x61b520
        _emit 0x3E
        _emit 0x2E  // 61B4E2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4E5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4E8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4EB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4EE: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4F1: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4F4: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4F7: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4FA: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B4FD: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x33  // 61B500: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61B502: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61B507: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61B509: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61B50E: inc esi
        _emit 0xEB  // 61B50F: jmp 0x61b520
        _emit 0x0F
        _emit 0xA1  // 61B511: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61B516: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61B51B: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B520: mov edx, edi
        _emit 0xD7
        _emit 0x03  // 61B522: add edx, ecx
        _emit 0xD1
        _emit 0x4A  // 61B524: dec edx
        _emit 0x8B  // 61B525: mov eax, dword ptr [ebx]
        _emit 0x03
        _emit 0xA9  // 61B527: test eax, 0x4c4b400
        _emit 0x00
        _emit 0xB4
        _emit 0xC4
        _emit 0x04
        _emit 0x0F  // 61B52C: jne 0x61b600
        _emit 0x85
        _emit 0xCE
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 61B532: add eax, dword ptr [0x7740a4]
        _emit 0x05
        _emit 0xA4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B538: cmp eax, dword ptr [0x774088]
        _emit 0x05
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7D  // 61B53E: jge 0x61b545
        _emit 0x05
        _emit 0xA1  // 61B540: mov eax, dword ptr [0x774088]
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B545: cmp eax, dword ptr [0x77408c]
        _emit 0x05
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B54B: jg 0x61b600
        _emit 0x8F
        _emit 0xAF
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61B551: mov dword ptr [0x7740b4], eax
        _emit 0xB4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B556: mov eax, dword ptr [ebx + 4]
        _emit 0x43
        _emit 0x04
        _emit 0x03  // 61B559: add eax, dword ptr [0x7740a4]
        _emit 0x05
        _emit 0xA4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B55F: cmp eax, dword ptr [0x774088]
        _emit 0x05
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B565: jl 0x61b5f1
        _emit 0x8C
        _emit 0x86
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B56B: cmp eax, dword ptr [0x77408c]
        _emit 0x05
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7E  // 61B571: jle 0x61b578
        _emit 0x05
        _emit 0xA1  // 61B573: mov eax, dword ptr [0x77408c]
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61B578: mov dword ptr [0x7740b8], eax
        _emit 0xB8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B57D: cmp edx, dword ptr [0x7740b4]
        _emit 0x15
        _emit 0xB4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7C  // 61B583: jl 0x61b5e4
        _emit 0x5F
        _emit 0x3B  // 61B585: cmp edi, dword ptr [0x7740b8]
        _emit 0x3D
        _emit 0xB8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7F  // 61B58B: jg 0x61b5f1
        _emit 0x64
        _emit 0x33  // 61B58D: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61B58F: cmp edi, dword ptr [0x7740b4]
        _emit 0x3D
        _emit 0xB4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7D  // 61B595: jge 0x61b5a0
        _emit 0x09
        _emit 0xA1  // 61B597: mov eax, dword ptr [0x7740b4]
        _emit 0xB4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B59C: sub eax, edi
        _emit 0xC7
        _emit 0x2B  // 61B59E: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61B5A0: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B5A5: cmp edx, dword ptr [0x7740b8]
        _emit 0x15
        _emit 0xB8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7E  // 61B5AB: jle 0x61b5c1
        _emit 0x14
        _emit 0x8B  // 61B5AD: mov eax, edx
        _emit 0xC2
        _emit 0x2B  // 61B5AF: sub eax, dword ptr [0x7740b8]
        _emit 0x05
        _emit 0xB8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B5B5: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61B5B7: mov dword ptr [0x774044], 0x61b3e0
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE0
        _emit 0xB3
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61B5C1: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA1  // 61B5C7: mov eax, dword ptr [0x774090]
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61B5CC: add edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B5D2: mov ebx, edi
        _emit 0xDF
        _emit 0x83  // 61B5D4: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0x0A  // 61B5D7: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0xFF  // 61B5DD: jmp dword ptr [ebx*4 + 0x617700]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x77
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61B5E4: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61B5EA: add edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61B5EC: jmp 0x61b440
        _emit 0x4F
        _emit 0xFE
        _emit 0xFF
        _emit 0xFF
        _emit 0x83  // 61B5F1: add ebx, 8
        _emit 0xC3
        _emit 0x08
        _emit 0xE9  // 61B5F4: jmp 0x61b525
        _emit 0x2C
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61B5F9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B5FC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61B5FF: nop
        _emit 0xA1  // 61B600: mov eax, dword ptr [0x774038]
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40  // 61B605: inc eax
        _emit 0xA3  // 61B606: mov dword ptr [0x774038], eax
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B60B: cmp eax, dword ptr [ebp + 0x18]
        _emit 0x45
        _emit 0x18
        _emit 0x0F  // 61B60E: jl 0x61b2c0
        _emit 0x8C
        _emit 0xAC
        _emit 0xFC
        _emit 0xFF
        _emit 0xFF
        _emit 0x5F  // 61B614: pop edi
        _emit 0x5E  // 61B615: pop esi
        _emit 0x5B  // 61B616: pop ebx
        _emit 0x5D  // 61B617: pop ebp
        _emit 0xC3  // 61B618: ret
        _emit 0x8B  // 61B619: mov eax, dword ptr [ebp + 0x10]
        _emit 0x45
        _emit 0x10
        _emit 0x8B  // 61B61C: mov ebx, dword ptr [0x774038]
        _emit 0x1D
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61B622: add eax, ebx
        _emit 0xC3
        _emit 0x3B  // 61B624: cmp eax, dword ptr [0x7740a8]
        _emit 0x05
        _emit 0xA8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B62A: jl 0x61b960
        _emit 0x8C
        _emit 0x30
        _emit 0x03
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B630: cmp eax, dword ptr [0x7740ac]
        _emit 0x05
        _emit 0xAC
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B636: jg 0x61b974
        _emit 0x8F
        _emit 0x38
        _emit 0x03
        _emit 0x00
        _emit 0x00
        _emit 0x2B  // 61B63C: sub eax, dword ptr [0x7740a8]
        _emit 0x05
        _emit 0xA8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B642: mov esi, dword ptr [0x7740b0]
        _emit 0x35
        _emit 0xB0
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B648: mov edi, dword ptr [esi + eax*4 + 4]
        _emit 0x7C
        _emit 0x86
        _emit 0x04
        _emit 0x83  // 61B64C: sub edi, 8
        _emit 0xEF
        _emit 0x08
        _emit 0x89  // 61B64F: mov dword ptr [0x77403c], edi
        _emit 0x3D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B655: mov esi, dword ptr [0x774010]
        _emit 0x35
        _emit 0x10
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 61B65B: xor eax, eax
        _emit 0xC0
        _emit 0x66  // 61B65D: mov ax, word ptr [esi + ebx*4 + 2]
        _emit 0x8B
        _emit 0x44
        _emit 0x9E
        _emit 0x02
        _emit 0x8B  // 61B662: mov edx, dword ptr [0x774024]
        _emit 0x15
        _emit 0x24
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA9  // 61B668: test eax, 0x8000
        _emit 0x00
        _emit 0x80
        _emit 0x00
        _emit 0x00
        _emit 0x0F  // 61B66D: jne 0x61b960
        _emit 0x85
        _emit 0xED
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 61B673: add edx, eax
        _emit 0xD0
        _emit 0x66  // 61B675: mov ax, word ptr [esi + ebx*4]
        _emit 0x8B
        _emit 0x04
        _emit 0x9E
        _emit 0x8B  // 61B679: mov ecx, dword ptr [0x774028]
        _emit 0x0D
        _emit 0x28
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B67F: sub ecx, eax
        _emit 0xC8
        _emit 0x8B  // 61B681: mov esi, dword ptr [0x774000]
        _emit 0x35
        _emit 0x00
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B687: mov eax, dword ptr [ebp + 0x10]
        _emit 0x45
        _emit 0x10
        _emit 0x03  // 61B68A: add eax, ebx
        _emit 0xC3
        _emit 0x8B  // 61B68C: mov eax, dword ptr [esi + eax*4]
        _emit 0x04
        _emit 0x86
        _emit 0xA3  // 61B68F: mov dword ptr [0x774020], eax
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61B694: add eax, ecx
        _emit 0xC1
        _emit 0xA3  // 61B696: mov dword ptr [0x774014], eax
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B69B: mov esi, dword ptr [0x77400c]
        _emit 0x35
        _emit 0x0C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B6A1: mov eax, dword ptr [esi + ebx*4]
        _emit 0x04
        _emit 0x9E
        _emit 0x03  // 61B6A4: add eax, dword ptr [ebp + 8]
        _emit 0x45
        _emit 0x08
        _emit 0xA3  // 61B6A7: mov dword ptr [0x774018], eax
        _emit 0x18
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B6AC: mov eax, dword ptr [edi]
        _emit 0x07
        _emit 0x8B  // 61B6AE: mov ebx, dword ptr [edi + 4]
        _emit 0x5F
        _emit 0x04
        _emit 0xA9  // 61B6B1: test eax, 0x80000000
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x80
        _emit 0x0F  // 61B6B6: jne 0x61b960
        _emit 0x85
        _emit 0xA4
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 61B6BC: add eax, dword ptr [0x7740a4]
        _emit 0x05
        _emit 0xA4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B6C2: cmp eax, dword ptr [0x774088]
        _emit 0x05
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7D  // 61B6C8: jge 0x61b6cf
        _emit 0x05
        _emit 0xA1  // 61B6CA: mov eax, dword ptr [0x774088]
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x03  // 61B6CF: add ebx, dword ptr [0x7740a4]
        _emit 0x1D
        _emit 0xA4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B6D5: cmp ebx, dword ptr [0x774088]
        _emit 0x1D
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B6DB: jl 0x61b960
        _emit 0x8C
        _emit 0x7F
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B6E1: cmp eax, dword ptr [0x77408c]
        _emit 0x05
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7F  // 61B6E7: jg 0x61b703
        _emit 0x1A
        _emit 0x3B  // 61B6E9: cmp ebx, dword ptr [0x77408c]
        _emit 0x1D
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7E  // 61B6EF: jle 0x61b6f7
        _emit 0x06
        _emit 0x8B  // 61B6F1: mov ebx, dword ptr [0x77408c]
        _emit 0x1D
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B6F7: cmp edx, ebx
        _emit 0xD3
        _emit 0x0F  // 61B6F9: jg 0x61b960
        _emit 0x8F
        _emit 0x61
        _emit 0x02
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B6FF: cmp ecx, eax
        _emit 0xC8
        _emit 0x7D  // 61B701: jge 0x61b708
        _emit 0x05
        _emit 0x83  // 61B703: sub edi, 8
        _emit 0xEF
        _emit 0x08
        _emit 0xEB  // 61B706: jmp 0x61b6ac
        _emit 0xA4
        _emit 0xB8  // 61B708: mov eax, 0x61b7a0
        _emit 0xA0
        _emit 0xB7
        _emit 0x61
        _emit 0x00
        _emit 0xA3  // 61B70D: mov dword ptr [0x774044], eax
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x89  // 61B712: mov dword ptr [0x77403c], edi
        _emit 0x3D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B718: mov edi, dword ptr [0x774014]
        _emit 0x3D
        _emit 0x14
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B71E: mov esi, dword ptr [0x774018]
        _emit 0x35
        _emit 0x18
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xE9  // 61B724: jmp 0x61b7a0
        _emit 0x77
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x2E  // 61B729: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B72C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B72F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B732: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B735: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B738: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B73B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61B73E: mov eax, eax
        _emit 0xC0
    }
}

MATCH_FUNC(0x61B740)
__declspec(naked) void Asm_61B740()
{
    __asm {
        _emit 0x8B  // 61B740: mov esi, dword ptr [0x774050]
        _emit 0x35
        _emit 0x50
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B746: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B74C: mov ebx, dword ptr [0x77403c]
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x83  // 61B752: sub ebx, 8
        _emit 0xEB
        _emit 0x08
        _emit 0xF7  // 61B755: test dword ptr [ebx], 0x80000000
        _emit 0x03
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x80
        _emit 0x0F  // 61B75B: jne 0x61b960
        _emit 0x85
        _emit 0xFF
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0xC7  // 61B761: mov dword ptr [0x774044], 0x61b7a0
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA0
        _emit 0xB7
        _emit 0x61
        _emit 0x00
        _emit 0x33  // 61B76B: xor eax, eax
        _emit 0xC0
        _emit 0x8A  // 61B76D: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x2B  // 61B76F: sub edi, dword ptr [0x774020]
        _emit 0x3D
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B775: mov ecx, eax
        _emit 0xC8
        _emit 0x46  // 61B777: inc esi
        _emit 0x83  // 61B778: and eax, 0xf
        _emit 0xE0
        _emit 0x0F
        _emit 0x89  // 61B77B: mov dword ptr [0x77403c], ebx
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61B781: jmp dword ptr [eax*4 + 0x619700]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x97
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61B788: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B78B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B78E: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B791: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B794: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B797: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B79A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B79D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x89  // 61B7A0: mov dword ptr [0x774050], esi
        _emit 0x35
        _emit 0x50
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x33  // 61B7A6: xor eax, eax
        _emit 0xC0
        _emit 0x89  // 61B7A8: mov dword ptr [0x774054], edi
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61B7AE: mov al, byte ptr [esi]
        _emit 0x06
        _emit 0x2B  // 61B7B0: sub edi, dword ptr [0x774020]
        _emit 0x3D
        _emit 0x20
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B7B6: mov ecx, eax
        _emit 0xC8
        _emit 0x46  // 61B7B8: inc esi
        _emit 0x83  // 61B7B9: and eax, 0xf
        _emit 0xE0
        _emit 0x0F
        _emit 0x8B  // 61B7BC: mov ebx, dword ptr [0x77403c]
        _emit 0x1D
        _emit 0x3C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xFF  // 61B7C2: jmp dword ptr [eax*4 + 0x619700]
        _emit 0x24
        _emit 0x85
        _emit 0x00
        _emit 0x97
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61B7C9: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B7CC: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B7CF: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B7D2: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B7D5: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B7D8: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B7DB: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61B7DE: mov eax, eax
        _emit 0xC0
        _emit 0x4E  // 61B7E0: dec esi
        _emit 0xE8  // 61B7E1: call 0x61b100
        _emit 0x1A
        _emit 0xF9
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61B7E6: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B7EC: sub edi, ecx
        _emit 0xF9
        _emit 0xEB  // 61B7EE: jmp 0x61b7a0
        _emit 0xB0
        _emit 0xE8  // 61B7F0: call 0x61b100
        _emit 0x0B
        _emit 0xF9
        _emit 0xFF
        _emit 0xFF
        _emit 0x8B  // 61B7F5: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B7FB: sub edi, ecx
        _emit 0xF9
        _emit 0xEB  // 61B7FD: jmp 0x61b7a0
        _emit 0xA1
        _emit 0x90  // 61B7FF: nop
        _emit 0x8B  // 61B800: mov eax, ecx
        _emit 0xC1
        _emit 0xC1  // 61B802: shr eax, 4
        _emit 0xE8
        _emit 0x04
        _emit 0xFF  // 61B805: jmp dword ptr [eax*4 + 0x619740]
        _emit 0x24
        _emit 0x85
        _emit 0x40
        _emit 0x97
        _emit 0x61
        _emit 0x00
        _emit 0x2E  // 61B80C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B80F: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B812: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B815: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B818: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B81B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x8B  // 61B81E: mov eax, eax
        _emit 0xC0
        _emit 0x33  // 61B820: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61B822: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61B827: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61B829: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61B82E: inc esi
        _emit 0xEB  // 61B82F: jmp 0x61b880
        _emit 0x4F
        _emit 0xA1  // 61B831: mov eax, dword ptr [0x774098]
        _emit 0x98
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61B836: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61B83B: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xEB  // 61B840: jmp 0x61b880
        _emit 0x3E
        _emit 0x2E  // 61B842: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B845: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B848: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B84B: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B84E: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B851: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B854: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B857: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B85A: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B85D: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x33  // 61B860: xor ecx, ecx
        _emit 0xC9
        _emit 0xA1  // 61B862: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8A  // 61B867: mov cl, byte ptr [esi]
        _emit 0x0E
        _emit 0xA3  // 61B869: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x46  // 61B86E: inc esi
        _emit 0xEB  // 61B86F: jmp 0x61b880
        _emit 0x0F
        _emit 0xA1  // 61B871: mov eax, dword ptr [0x774094]
        _emit 0x94
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xB9  // 61B876: mov ecx, 1
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61B87B: mov dword ptr [0x774090], eax
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B880: mov edx, edi
        _emit 0xD7
        _emit 0x2B  // 61B882: sub edx, ecx
        _emit 0xD1
        _emit 0x42  // 61B884: inc edx
        _emit 0x8B  // 61B885: mov eax, dword ptr [ebx]
        _emit 0x03
        _emit 0xA9  // 61B887: test eax, 0x4c4b400
        _emit 0x00
        _emit 0xB4
        _emit 0xC4
        _emit 0x04
        _emit 0x0F  // 61B88C: jne 0x61b960
        _emit 0x85
        _emit 0xCE
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x03  // 61B892: add eax, dword ptr [0x7740a4]
        _emit 0x05
        _emit 0xA4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B898: cmp eax, dword ptr [0x774088]
        _emit 0x05
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7D  // 61B89E: jge 0x61b8a5
        _emit 0x05
        _emit 0xA1  // 61B8A0: mov eax, dword ptr [0x774088]
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B8A5: cmp eax, dword ptr [0x77408c]
        _emit 0x05
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B8AB: jg 0x61b951
        _emit 0x8F
        _emit 0xA0
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0xA3  // 61B8B1: mov dword ptr [0x7740b4], eax
        _emit 0xB4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B8B6: mov eax, dword ptr [ebx + 4]
        _emit 0x43
        _emit 0x04
        _emit 0x03  // 61B8B9: add eax, dword ptr [0x7740a4]
        _emit 0x05
        _emit 0xA4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B8BF: cmp eax, dword ptr [0x774088]
        _emit 0x05
        _emit 0x88
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x0F  // 61B8C5: jl 0x61b960
        _emit 0x8C
        _emit 0x95
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x3B  // 61B8CB: cmp eax, dword ptr [0x77408c]
        _emit 0x05
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7E  // 61B8D1: jle 0x61b8d8
        _emit 0x05
        _emit 0xA1  // 61B8D3: mov eax, dword ptr [0x77408c]
        _emit 0x8C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA3  // 61B8D8: mov dword ptr [0x7740b8], eax
        _emit 0xB8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B8DD: cmp edx, dword ptr [0x7740b8]
        _emit 0x15
        _emit 0xB8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7F  // 61B8E3: jg 0x61b944
        _emit 0x5F
        _emit 0x3B  // 61B8E5: cmp edi, dword ptr [0x7740b4]
        _emit 0x3D
        _emit 0xB4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7C  // 61B8EB: jl 0x61b951
        _emit 0x64
        _emit 0x33  // 61B8ED: xor eax, eax
        _emit 0xC0
        _emit 0x3B  // 61B8EF: cmp edi, dword ptr [0x7740b8]
        _emit 0x3D
        _emit 0xB8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7E  // 61B8F5: jle 0x61b901
        _emit 0x0A
        _emit 0x8B  // 61B8F7: mov eax, edi
        _emit 0xC7
        _emit 0x2B  // 61B8F9: sub eax, dword ptr [0x7740b8]
        _emit 0x05
        _emit 0xB8
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B8FF: sub ecx, eax
        _emit 0xC8
        _emit 0xA3  // 61B901: mov dword ptr [0x77404c], eax
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B906: cmp edx, dword ptr [0x7740b4]
        _emit 0x15
        _emit 0xB4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x7D  // 61B90C: jge 0x61b921
        _emit 0x13
        _emit 0xA1  // 61B90E: mov eax, dword ptr [0x7740b4]
        _emit 0xB4
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B913: sub eax, edx
        _emit 0xC2
        _emit 0x2B  // 61B915: sub ecx, eax
        _emit 0xC8
        _emit 0xC7  // 61B917: mov dword ptr [0x774044], 0x61b740
        _emit 0x05
        _emit 0x44
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40
        _emit 0xB7
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61B921: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0xA1  // 61B927: mov eax, dword ptr [0x774090]
        _emit 0x90
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B92C: sub edi, dword ptr [0x77404c]
        _emit 0x3D
        _emit 0x4C
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x8B  // 61B932: mov ebx, edi
        _emit 0xDF
        _emit 0x83  // 61B934: and ebx, 3
        _emit 0xE3
        _emit 0x03
        _emit 0x0A  // 61B937: or bl, byte ptr [ecx + 0x618300]
        _emit 0x99
        _emit 0x00
        _emit 0x83
        _emit 0x61
        _emit 0x00
        _emit 0xFF  // 61B93D: jmp dword ptr [ebx*4 + 0x618a00]
        _emit 0x24
        _emit 0x9D
        _emit 0x00
        _emit 0x8A
        _emit 0x61
        _emit 0x00
        _emit 0x8B  // 61B944: mov edi, dword ptr [0x774054]
        _emit 0x3D
        _emit 0x54
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x2B  // 61B94A: sub edi, ecx
        _emit 0xF9
        _emit 0xE9  // 61B94C: jmp 0x61b7a0
        _emit 0x4F
        _emit 0xFE
        _emit 0xFF
        _emit 0xFF
        _emit 0x83  // 61B951: sub ebx, 8
        _emit 0xEB
        _emit 0x08
        _emit 0xE9  // 61B954: jmp 0x61b885
        _emit 0x2C
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        _emit 0x2E  // 61B959: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x2E  // 61B95C: mov eax, eax
        _emit 0x8B
        _emit 0xC0
        _emit 0x90  // 61B95F: nop
        _emit 0xA1  // 61B960: mov eax, dword ptr [0x774038]
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x40  // 61B965: inc eax
        _emit 0xA3  // 61B966: mov dword ptr [0x774038], eax
        _emit 0x38
        _emit 0x40
        _emit 0x77
        _emit 0x00
        _emit 0x3B  // 61B96B: cmp eax, dword ptr [ebp + 0x18]
        _emit 0x45
        _emit 0x18
        _emit 0x0F  // 61B96E: jl 0x61b619
        _emit 0x8C
        _emit 0xA5
        _emit 0xFC
        _emit 0xFF
        _emit 0xFF
        _emit 0x5F  // 61B974: pop edi
        _emit 0x5E  // 61B975: pop esi
        _emit 0x5B  // 61B976: pop ebx
        _emit 0x5D  // 61B977: pop ebp
        _emit 0xC3  // 61B978: ret
    }
}
}
#else
#include "crt/this_cod_native.hpp"
#endif
