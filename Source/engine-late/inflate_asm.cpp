// inflate_asm — the hand-written asm bands (Scripts/match.py ASM_BANDS),
// transcribed as naked __asm by Scripts/asm_band.py. Not decompiled: the
// originals are MASM (register arguments, no frames). Regenerate, don't edit.
#include "Function.hpp"
#ifndef MATCHED_NATIVE
extern "C" {
void Asm_5EC8E8();
void Asm_5EC8EF();
void Asm_5EC8FC();
void Asm_5EC90F();
void Asm_5EC91E();
void Asm_5EC92A();
void Asm_5EC939();
void Asm_5EC945();
void Asm_5EC954();
void Asm_5EC960();
void Asm_5EC96F();
void Asm_5EC97B();
void Asm_5EC98A();
void Asm_5EC996();
void Asm_5EC9A2();
void Asm_5EC9AF();
void Asm_5EC9BE();
void Asm_5EC9CA();
void Asm_5EC9D9();
void Asm_5EC9E5();
void Asm_5EC9F4();
void Asm_5ECA00();
void Asm_5ECA0F();
void Asm_5ECA1B();
void Asm_5ECA2A();
void Asm_5ECA36();
void Asm_5ECA42();
void Asm_5ECA4F();
void Asm_5ECA5E();
void Asm_5ECA6A();
void Asm_5ECA79();
void Asm_5ECA85();
void Asm_5ECA94();
void Asm_5ECAA0();
void Asm_5ECAAF();
void Asm_5ECABB();
void Asm_5ECACA();
void Asm_5ECAD6();
void Asm_5ECAE2();
void Asm_5ECAF2();
void Asm_5ECB01();
void Asm_5ECB0D();
void Asm_5ECB1C();
void Asm_5ECB28();
void Asm_5ECB37();
void Asm_5ECB43();
void Asm_5ECB52();
void Asm_5ECB5E();
void Asm_5ECB6D();
void Asm_5ECB79();
void Asm_5ECB85();
void Asm_5ECB92();
void Asm_5ECBA1();
void Asm_5ECBAD();
void Asm_5ECBBC();
void Asm_5ECBC8();
void Asm_5ECBD7();
void Asm_5ECBE3();
void Asm_5ECBF2();
void Asm_5ECBFE();
void Asm_5ECC0D();
void Asm_5ECC19();
void Asm_5ECC25();
void Asm_5ECC2C();
void Asm_5ECC3B();
void Asm_5ECC47();
void Asm_5ECC56();
void Asm_5ECC62();
void Asm_5ECC71();
void Asm_5ECC7D();
void Asm_5ECC8C();
void Asm_5ECC98();
void Asm_5ECCA7();
void Asm_5ECCB3();
void Asm_5ECCC6();
void Asm_5ECCD5();
void Asm_5ECCE1();
void Asm_5ECCF0();
void Asm_5ECCFC();
void Asm_5ECD0B();
void Asm_5ECD17();
void Asm_5ECD26();
void Asm_5ECD32();
void Asm_5ECD41();
void Asm_5ECD4D();
void Asm_5ECD63();
void Asm_5ECD72();
void Asm_5ECD7E();
void Asm_5ECD8D();
void Asm_5ECD99();
void Asm_5ECDA8();
void Asm_5ECDB4();
void Asm_5ECDC3();
void Asm_5ECDCF();
void Asm_5ECDDE();
void Asm_5ECDEA();
void Asm_5ED0C0();
void Asm_5ED22E();
void Asm_5ED25D();
void Asm_5ED30C();
void Asm_5ED384();
void Asm_5ED47D();
void Asm_5ED7D0();
void Asm_5ED91B();

MATCH_FUNC(0x5EC8E8)
__declspec(naked) void Asm_5EC8E8()
{
    __asm {
        mov al, byte ptr [esi-1]
        mov byte ptr [edi-1], al
    }
}

MATCH_FUNC(0x5EC8EF)
__declspec(naked) void Asm_5EC8EF()
{
    __asm {
        mov al, byte ptr [esi-2]
        mov ah, byte ptr [esi-1]
        mov byte ptr [edi-2], al
        mov byte ptr [edi-1], ah
        ret
    }
}

MATCH_FUNC(0x5EC8FC)
__declspec(naked) void Asm_5EC8FC()
{
    __asm {
        mov al, byte ptr [esi-3]
        mov ah, byte ptr [esi-2]
        mov bl, byte ptr [esi-1]
        mov byte ptr [edi-3], al
        mov byte ptr [edi-2], ah
        mov byte ptr [edi-1], bl
        ret
    }
}

MATCH_FUNC(0x5EC90F)
__declspec(naked) void Asm_5EC90F()
{
    __asm {
        mov cl, byte ptr [edi-0x50]
        mov eax, dword ptr [esi-0x60]
        mov ebx, dword ptr [esi-0x5c]
        mov dword ptr [edi-0x60], eax
        mov dword ptr [edi-0x5c], ebx
    }
}

MATCH_FUNC(0x5EC91E)
__declspec(naked) void Asm_5EC91E()
{
    __asm {
        mov eax, dword ptr [esi-0x58]
        mov ebx, dword ptr [esi-0x54]
        mov dword ptr [edi-0x58], eax
        mov dword ptr [edi-0x54], ebx
    }
}

MATCH_FUNC(0x5EC92A)
__declspec(naked) void Asm_5EC92A()
{
    __asm {
        mov cl, byte ptr [edi-0x40]
        mov eax, dword ptr [esi-0x50]
        mov ebx, dword ptr [esi-0x4c]
        mov dword ptr [edi-0x50], eax
        mov dword ptr [edi-0x4c], ebx
    }
}

MATCH_FUNC(0x5EC939)
__declspec(naked) void Asm_5EC939()
{
    __asm {
        mov eax, dword ptr [esi-0x48]
        mov ebx, dword ptr [esi-0x44]
        mov dword ptr [edi-0x48], eax
        mov dword ptr [edi-0x44], ebx
    }
}

MATCH_FUNC(0x5EC945)
__declspec(naked) void Asm_5EC945()
{
    __asm {
        mov cl, byte ptr [edi-0x30]
        mov eax, dword ptr [esi-0x40]
        mov ebx, dword ptr [esi-0x3c]
        mov dword ptr [edi-0x40], eax
        mov dword ptr [edi-0x3c], ebx
    }
}

MATCH_FUNC(0x5EC954)
__declspec(naked) void Asm_5EC954()
{
    __asm {
        mov eax, dword ptr [esi-0x38]
        mov ebx, dword ptr [esi-0x34]
        mov dword ptr [edi-0x38], eax
        mov dword ptr [edi-0x34], ebx
    }
}

MATCH_FUNC(0x5EC960)
__declspec(naked) void Asm_5EC960()
{
    __asm {
        mov cl, byte ptr [edi-0x20]
        mov eax, dword ptr [esi-0x30]
        mov ebx, dword ptr [esi-0x2c]
        mov dword ptr [edi-0x30], eax
        mov dword ptr [edi-0x2c], ebx
    }
}

MATCH_FUNC(0x5EC96F)
__declspec(naked) void Asm_5EC96F()
{
    __asm {
        mov eax, dword ptr [esi-0x28]
        mov ebx, dword ptr [esi-0x24]
        mov dword ptr [edi-0x28], eax
        mov dword ptr [edi-0x24], ebx
    }
}

MATCH_FUNC(0x5EC97B)
__declspec(naked) void Asm_5EC97B()
{
    __asm {
        mov cl, byte ptr [edi-0x10]
        mov eax, dword ptr [esi-0x20]
        mov ebx, dword ptr [esi-0x1c]
        mov dword ptr [edi-0x20], eax
        mov dword ptr [edi-0x1c], ebx
    }
}

MATCH_FUNC(0x5EC98A)
__declspec(naked) void Asm_5EC98A()
{
    __asm {
        mov eax, dword ptr [esi-0x18]
        mov ebx, dword ptr [esi-0x14]
        mov dword ptr [edi-0x18], eax
        mov dword ptr [edi-0x14], ebx
    }
}

MATCH_FUNC(0x5EC996)
__declspec(naked) void Asm_5EC996()
{
    __asm {
        mov eax, dword ptr [esi-0x10]
        mov ebx, dword ptr [esi-0xc]
        mov dword ptr [edi-0x10], eax
        mov dword ptr [edi-0xc], ebx
    }
}

MATCH_FUNC(0x5EC9A2)
__declspec(naked) void Asm_5EC9A2()
{
    __asm {
        mov eax, dword ptr [esi-8]
        mov ebx, dword ptr [esi-4]
        mov dword ptr [edi-8], eax
        mov dword ptr [edi-4], ebx
        ret
    }
}

MATCH_FUNC(0x5EC9AF)
__declspec(naked) void Asm_5EC9AF()
{
    __asm {
        mov cl, byte ptr [edi-0x50]
        mov eax, dword ptr [esi-0x5f]
        mov ebx, dword ptr [esi-0x5b]
        mov dword ptr [edi-0x5f], eax
        mov dword ptr [edi-0x5b], ebx
    }
}

MATCH_FUNC(0x5EC9BE)
__declspec(naked) void Asm_5EC9BE()
{
    __asm {
        mov eax, dword ptr [esi-0x57]
        mov ebx, dword ptr [esi-0x53]
        mov dword ptr [edi-0x57], eax
        mov dword ptr [edi-0x53], ebx
    }
}

MATCH_FUNC(0x5EC9CA)
__declspec(naked) void Asm_5EC9CA()
{
    __asm {
        mov cl, byte ptr [edi-0x40]
        mov eax, dword ptr [esi-0x4f]
        mov ebx, dword ptr [esi-0x4b]
        mov dword ptr [edi-0x4f], eax
        mov dword ptr [edi-0x4b], ebx
    }
}

MATCH_FUNC(0x5EC9D9)
__declspec(naked) void Asm_5EC9D9()
{
    __asm {
        mov eax, dword ptr [esi-0x47]
        mov ebx, dword ptr [esi-0x43]
        mov dword ptr [edi-0x47], eax
        mov dword ptr [edi-0x43], ebx
    }
}

MATCH_FUNC(0x5EC9E5)
__declspec(naked) void Asm_5EC9E5()
{
    __asm {
        mov cl, byte ptr [edi-0x30]
        mov eax, dword ptr [esi-0x3f]
        mov ebx, dword ptr [esi-0x3b]
        mov dword ptr [edi-0x3f], eax
        mov dword ptr [edi-0x3b], ebx
    }
}

MATCH_FUNC(0x5EC9F4)
__declspec(naked) void Asm_5EC9F4()
{
    __asm {
        mov eax, dword ptr [esi-0x37]
        mov ebx, dword ptr [esi-0x33]
        mov dword ptr [edi-0x37], eax
        mov dword ptr [edi-0x33], ebx
    }
}

MATCH_FUNC(0x5ECA00)
__declspec(naked) void Asm_5ECA00()
{
    __asm {
        mov cl, byte ptr [edi-0x20]
        mov eax, dword ptr [esi-0x2f]
        mov ebx, dword ptr [esi-0x2b]
        mov dword ptr [edi-0x2f], eax
        mov dword ptr [edi-0x2b], ebx
    }
}

MATCH_FUNC(0x5ECA0F)
__declspec(naked) void Asm_5ECA0F()
{
    __asm {
        mov eax, dword ptr [esi-0x27]
        mov ebx, dword ptr [esi-0x23]
        mov dword ptr [edi-0x27], eax
        mov dword ptr [edi-0x23], ebx
    }
}

MATCH_FUNC(0x5ECA1B)
__declspec(naked) void Asm_5ECA1B()
{
    __asm {
        mov cl, byte ptr [edi-0x10]
        mov eax, dword ptr [esi-0x1f]
        mov ebx, dword ptr [esi-0x1b]
        mov dword ptr [edi-0x1f], eax
        mov dword ptr [edi-0x1b], ebx
    }
}

MATCH_FUNC(0x5ECA2A)
__declspec(naked) void Asm_5ECA2A()
{
    __asm {
        mov eax, dword ptr [esi-0x17]
        mov ebx, dword ptr [esi-0x13]
        mov dword ptr [edi-0x17], eax
        mov dword ptr [edi-0x13], ebx
    }
}

MATCH_FUNC(0x5ECA36)
__declspec(naked) void Asm_5ECA36()
{
    __asm {
        mov eax, dword ptr [esi-0xf]
        mov ebx, dword ptr [esi-0xb]
        mov dword ptr [edi-0xf], eax
        mov dword ptr [edi-0xb], ebx
    }
}

MATCH_FUNC(0x5ECA42)
__declspec(naked) void Asm_5ECA42()
{
    __asm {
        mov eax, dword ptr [esi-7]
        mov ebx, dword ptr [esi-4]
        mov dword ptr [edi-7], eax
        mov dword ptr [edi-4], ebx
        ret
    }
}

MATCH_FUNC(0x5ECA4F)
__declspec(naked) void Asm_5ECA4F()
{
    __asm {
        mov cl, byte ptr [edi-0x50]
        mov eax, dword ptr [esi-0x5e]
        mov ebx, dword ptr [esi-0x5a]
        mov dword ptr [edi-0x5e], eax
        mov dword ptr [edi-0x5a], ebx
    }
}

MATCH_FUNC(0x5ECA5E)
__declspec(naked) void Asm_5ECA5E()
{
    __asm {
        mov eax, dword ptr [esi-0x56]
        mov ebx, dword ptr [esi-0x52]
        mov dword ptr [edi-0x56], eax
        mov dword ptr [edi-0x52], ebx
    }
}

MATCH_FUNC(0x5ECA6A)
__declspec(naked) void Asm_5ECA6A()
{
    __asm {
        mov cl, byte ptr [edi-0x40]
        mov eax, dword ptr [esi-0x4e]
        mov ebx, dword ptr [esi-0x4a]
        mov dword ptr [edi-0x4e], eax
        mov dword ptr [edi-0x4a], ebx
    }
}

MATCH_FUNC(0x5ECA79)
__declspec(naked) void Asm_5ECA79()
{
    __asm {
        mov eax, dword ptr [esi-0x46]
        mov ebx, dword ptr [esi-0x42]
        mov dword ptr [edi-0x46], eax
        mov dword ptr [edi-0x42], ebx
    }
}

MATCH_FUNC(0x5ECA85)
__declspec(naked) void Asm_5ECA85()
{
    __asm {
        mov cl, byte ptr [edi-0x30]
        mov eax, dword ptr [esi-0x3e]
        mov ebx, dword ptr [esi-0x3a]
        mov dword ptr [edi-0x3e], eax
        mov dword ptr [edi-0x3a], ebx
    }
}

MATCH_FUNC(0x5ECA94)
__declspec(naked) void Asm_5ECA94()
{
    __asm {
        mov eax, dword ptr [esi-0x36]
        mov ebx, dword ptr [esi-0x32]
        mov dword ptr [edi-0x36], eax
        mov dword ptr [edi-0x32], ebx
    }
}

MATCH_FUNC(0x5ECAA0)
__declspec(naked) void Asm_5ECAA0()
{
    __asm {
        mov cl, byte ptr [edi-0x20]
        mov eax, dword ptr [esi-0x2e]
        mov ebx, dword ptr [esi-0x2a]
        mov dword ptr [edi-0x2e], eax
        mov dword ptr [edi-0x2a], ebx
    }
}

MATCH_FUNC(0x5ECAAF)
__declspec(naked) void Asm_5ECAAF()
{
    __asm {
        mov eax, dword ptr [esi-0x26]
        mov ebx, dword ptr [esi-0x22]
        mov dword ptr [edi-0x26], eax
        mov dword ptr [edi-0x22], ebx
    }
}

MATCH_FUNC(0x5ECABB)
__declspec(naked) void Asm_5ECABB()
{
    __asm {
        mov cl, byte ptr [edi-0x10]
        mov eax, dword ptr [esi-0x1e]
        mov ebx, dword ptr [esi-0x1a]
        mov dword ptr [edi-0x1e], eax
        mov dword ptr [edi-0x1a], ebx
    }
}

MATCH_FUNC(0x5ECACA)
__declspec(naked) void Asm_5ECACA()
{
    __asm {
        mov eax, dword ptr [esi-0x16]
        mov ebx, dword ptr [esi-0x12]
        mov dword ptr [edi-0x16], eax
        mov dword ptr [edi-0x12], ebx
    }
}

MATCH_FUNC(0x5ECAD6)
__declspec(naked) void Asm_5ECAD6()
{
    __asm {
        mov eax, dword ptr [esi-0xe]
        mov ebx, dword ptr [esi-0xa]
        mov dword ptr [edi-0xe], eax
        mov dword ptr [edi-0xa], ebx
    }
}

MATCH_FUNC(0x5ECAE2)
__declspec(naked) void Asm_5ECAE2()
{
    __asm {
        mov eax, dword ptr [esi-6]
        mov ebx, dword ptr [esi-2]
        mov dword ptr [edi-6], eax
        mov byte ptr [edi-2], bl
        mov byte ptr [edi-1], bh
        ret
    }
}

MATCH_FUNC(0x5ECAF2)
__declspec(naked) void Asm_5ECAF2()
{
    __asm {
        mov cl, byte ptr [edi-0x50]
        mov eax, dword ptr [esi-0x5d]
        mov ebx, dword ptr [esi-0x59]
        mov dword ptr [edi-0x5d], eax
        mov dword ptr [edi-0x59], ebx
    }
}

MATCH_FUNC(0x5ECB01)
__declspec(naked) void Asm_5ECB01()
{
    __asm {
        mov eax, dword ptr [esi-0x55]
        mov ebx, dword ptr [esi-0x51]
        mov dword ptr [edi-0x55], eax
        mov dword ptr [edi-0x51], ebx
    }
}

MATCH_FUNC(0x5ECB0D)
__declspec(naked) void Asm_5ECB0D()
{
    __asm {
        mov cl, byte ptr [edi-0x40]
        mov eax, dword ptr [esi-0x4d]
        mov ebx, dword ptr [esi-0x49]
        mov dword ptr [edi-0x4d], eax
        mov dword ptr [edi-0x49], ebx
    }
}

MATCH_FUNC(0x5ECB1C)
__declspec(naked) void Asm_5ECB1C()
{
    __asm {
        mov eax, dword ptr [esi-0x45]
        mov ebx, dword ptr [esi-0x41]
        mov dword ptr [edi-0x45], eax
        mov dword ptr [edi-0x41], ebx
    }
}

MATCH_FUNC(0x5ECB28)
__declspec(naked) void Asm_5ECB28()
{
    __asm {
        mov cl, byte ptr [edi-0x30]
        mov eax, dword ptr [esi-0x3d]
        mov ebx, dword ptr [esi-0x39]
        mov dword ptr [edi-0x3d], eax
        mov dword ptr [edi-0x39], ebx
    }
}

MATCH_FUNC(0x5ECB37)
__declspec(naked) void Asm_5ECB37()
{
    __asm {
        mov eax, dword ptr [esi-0x35]
        mov ebx, dword ptr [esi-0x31]
        mov dword ptr [edi-0x35], eax
        mov dword ptr [edi-0x31], ebx
    }
}

MATCH_FUNC(0x5ECB43)
__declspec(naked) void Asm_5ECB43()
{
    __asm {
        mov cl, byte ptr [edi-0x20]
        mov eax, dword ptr [esi-0x2d]
        mov ebx, dword ptr [esi-0x29]
        mov dword ptr [edi-0x2d], eax
        mov dword ptr [edi-0x29], ebx
    }
}

MATCH_FUNC(0x5ECB52)
__declspec(naked) void Asm_5ECB52()
{
    __asm {
        mov eax, dword ptr [esi-0x25]
        mov ebx, dword ptr [esi-0x21]
        mov dword ptr [edi-0x25], eax
        mov dword ptr [edi-0x21], ebx
    }
}

MATCH_FUNC(0x5ECB5E)
__declspec(naked) void Asm_5ECB5E()
{
    __asm {
        mov cl, byte ptr [edi-0x10]
        mov eax, dword ptr [esi-0x1d]
        mov ebx, dword ptr [esi-0x19]
        mov dword ptr [edi-0x1d], eax
        mov dword ptr [edi-0x19], ebx
    }
}

MATCH_FUNC(0x5ECB6D)
__declspec(naked) void Asm_5ECB6D()
{
    __asm {
        mov eax, dword ptr [esi-0x15]
        mov ebx, dword ptr [esi-0x11]
        mov dword ptr [edi-0x15], eax
        mov dword ptr [edi-0x11], ebx
    }
}

MATCH_FUNC(0x5ECB79)
__declspec(naked) void Asm_5ECB79()
{
    __asm {
        mov eax, dword ptr [esi-0xd]
        mov ebx, dword ptr [esi-9]
        mov dword ptr [edi-0xd], eax
        mov dword ptr [edi-9], ebx
    }
}

MATCH_FUNC(0x5ECB85)
__declspec(naked) void Asm_5ECB85()
{
    __asm {
        mov eax, dword ptr [esi-5]
        mov bl, byte ptr [esi-1]
        mov dword ptr [edi-5], eax
        mov byte ptr [edi-1], bl
        ret
    }
}

MATCH_FUNC(0x5ECB92)
__declspec(naked) void Asm_5ECB92()
{
    __asm {
        mov cl, byte ptr [edi-0x50]
        mov eax, dword ptr [esi-0x5c]
        mov ebx, dword ptr [esi-0x58]
        mov dword ptr [edi-0x5c], eax
        mov dword ptr [edi-0x58], ebx
    }
}

MATCH_FUNC(0x5ECBA1)
__declspec(naked) void Asm_5ECBA1()
{
    __asm {
        mov eax, dword ptr [esi-0x54]
        mov ebx, dword ptr [esi-0x50]
        mov dword ptr [edi-0x54], eax
        mov dword ptr [edi-0x50], ebx
    }
}

MATCH_FUNC(0x5ECBAD)
__declspec(naked) void Asm_5ECBAD()
{
    __asm {
        mov cl, byte ptr [edi-0x40]
        mov eax, dword ptr [esi-0x4c]
        mov ebx, dword ptr [esi-0x48]
        mov dword ptr [edi-0x4c], eax
        mov dword ptr [edi-0x48], ebx
    }
}

MATCH_FUNC(0x5ECBBC)
__declspec(naked) void Asm_5ECBBC()
{
    __asm {
        mov eax, dword ptr [esi-0x44]
        mov ebx, dword ptr [esi-0x40]
        mov dword ptr [edi-0x44], eax
        mov dword ptr [edi-0x40], ebx
    }
}

MATCH_FUNC(0x5ECBC8)
__declspec(naked) void Asm_5ECBC8()
{
    __asm {
        mov cl, byte ptr [edi-0x30]
        mov eax, dword ptr [esi-0x3c]
        mov ebx, dword ptr [esi-0x38]
        mov dword ptr [edi-0x3c], eax
        mov dword ptr [edi-0x38], ebx
    }
}

MATCH_FUNC(0x5ECBD7)
__declspec(naked) void Asm_5ECBD7()
{
    __asm {
        mov eax, dword ptr [esi-0x34]
        mov ebx, dword ptr [esi-0x30]
        mov dword ptr [edi-0x34], eax
        mov dword ptr [edi-0x30], ebx
    }
}

MATCH_FUNC(0x5ECBE3)
__declspec(naked) void Asm_5ECBE3()
{
    __asm {
        mov cl, byte ptr [edi-0x20]
        mov eax, dword ptr [esi-0x2c]
        mov ebx, dword ptr [esi-0x28]
        mov dword ptr [edi-0x2c], eax
        mov dword ptr [edi-0x28], ebx
    }
}

MATCH_FUNC(0x5ECBF2)
__declspec(naked) void Asm_5ECBF2()
{
    __asm {
        mov eax, dword ptr [esi-0x24]
        mov ebx, dword ptr [esi-0x20]
        mov dword ptr [edi-0x24], eax
        mov dword ptr [edi-0x20], ebx
    }
}

MATCH_FUNC(0x5ECBFE)
__declspec(naked) void Asm_5ECBFE()
{
    __asm {
        mov cl, byte ptr [edi-0x10]
        mov eax, dword ptr [esi-0x1c]
        mov ebx, dword ptr [esi-0x18]
        mov dword ptr [edi-0x1c], eax
        mov dword ptr [edi-0x18], ebx
    }
}

MATCH_FUNC(0x5ECC0D)
__declspec(naked) void Asm_5ECC0D()
{
    __asm {
        mov eax, dword ptr [esi-0x14]
        mov ebx, dword ptr [esi-0x10]
        mov dword ptr [edi-0x14], eax
        mov dword ptr [edi-0x10], ebx
    }
}

MATCH_FUNC(0x5ECC19)
__declspec(naked) void Asm_5ECC19()
{
    __asm {
        mov eax, dword ptr [esi-0xc]
        mov ebx, dword ptr [esi-8]
        mov dword ptr [edi-0xc], eax
        mov dword ptr [edi-8], ebx
    }
}

MATCH_FUNC(0x5ECC25)
__declspec(naked) void Asm_5ECC25()
{
    __asm {
        mov eax, dword ptr [esi-4]
        mov dword ptr [edi-4], eax
        ret
    }
}

MATCH_FUNC(0x5ECC2C)
__declspec(naked) void Asm_5ECC2C()
{
    __asm {
        mov cl, byte ptr [edi-0x50]
        mov eax, dword ptr [esi-0x5b]
        mov ebx, dword ptr [esi-0x57]
        mov dword ptr [edi-0x5b], eax
        mov dword ptr [edi-0x57], ebx
    }
}

MATCH_FUNC(0x5ECC3B)
__declspec(naked) void Asm_5ECC3B()
{
    __asm {
        mov eax, dword ptr [esi-0x53]
        mov ebx, dword ptr [esi-0x4f]
        mov dword ptr [edi-0x53], eax
        mov dword ptr [edi-0x4f], ebx
    }
}

MATCH_FUNC(0x5ECC47)
__declspec(naked) void Asm_5ECC47()
{
    __asm {
        mov cl, byte ptr [edi-0x40]
        mov eax, dword ptr [esi-0x4b]
        mov ebx, dword ptr [esi-0x47]
        mov dword ptr [edi-0x4b], eax
        mov dword ptr [edi-0x47], ebx
    }
}

MATCH_FUNC(0x5ECC56)
__declspec(naked) void Asm_5ECC56()
{
    __asm {
        mov eax, dword ptr [esi-0x43]
        mov ebx, dword ptr [esi-0x3f]
        mov dword ptr [edi-0x43], eax
        mov dword ptr [edi-0x3f], ebx
    }
}

MATCH_FUNC(0x5ECC62)
__declspec(naked) void Asm_5ECC62()
{
    __asm {
        mov cl, byte ptr [edi-0x30]
        mov eax, dword ptr [esi-0x3b]
        mov ebx, dword ptr [esi-0x37]
        mov dword ptr [edi-0x3b], eax
        mov dword ptr [edi-0x37], ebx
    }
}

MATCH_FUNC(0x5ECC71)
__declspec(naked) void Asm_5ECC71()
{
    __asm {
        mov eax, dword ptr [esi-0x33]
        mov ebx, dword ptr [esi-0x2f]
        mov dword ptr [edi-0x33], eax
        mov dword ptr [edi-0x2f], ebx
    }
}

MATCH_FUNC(0x5ECC7D)
__declspec(naked) void Asm_5ECC7D()
{
    __asm {
        mov cl, byte ptr [edi-0x20]
        mov eax, dword ptr [esi-0x2b]
        mov ebx, dword ptr [esi-0x27]
        mov dword ptr [edi-0x2b], eax
        mov dword ptr [edi-0x27], ebx
    }
}

MATCH_FUNC(0x5ECC8C)
__declspec(naked) void Asm_5ECC8C()
{
    __asm {
        mov eax, dword ptr [esi-0x23]
        mov ebx, dword ptr [esi-0x1f]
        mov dword ptr [edi-0x23], eax
        mov dword ptr [edi-0x1f], ebx
    }
}

MATCH_FUNC(0x5ECC98)
__declspec(naked) void Asm_5ECC98()
{
    __asm {
        mov cl, byte ptr [edi-0x10]
        mov eax, dword ptr [esi-0x1b]
        mov ebx, dword ptr [esi-0x17]
        mov dword ptr [edi-0x1b], eax
        mov dword ptr [edi-0x17], ebx
    }
}

MATCH_FUNC(0x5ECCA7)
__declspec(naked) void Asm_5ECCA7()
{
    __asm {
        mov eax, dword ptr [esi-0x13]
        mov ebx, dword ptr [esi-0xf]
        mov dword ptr [edi-0x13], eax
        mov dword ptr [edi-0xf], ebx
    }
}

MATCH_FUNC(0x5ECCB3)
__declspec(naked) void Asm_5ECCB3()
{
    __asm {
        mov eax, dword ptr [esi-0xb]
        mov ebx, dword ptr [esi-7]
        mov ecx, dword ptr [esi-4]
        mov dword ptr [edi-0xb], eax
        mov dword ptr [edi-7], ebx
        mov dword ptr [edi-4], ecx
        ret
    }
}

MATCH_FUNC(0x5ECCC6)
__declspec(naked) void Asm_5ECCC6()
{
    __asm {
        mov cl, byte ptr [edi-0x4c]
        mov eax, dword ptr [esi-0x5a]
        mov ebx, dword ptr [esi-0x56]
        mov dword ptr [edi-0x5a], eax
        mov dword ptr [edi-0x56], ebx
    }
}

MATCH_FUNC(0x5ECCD5)
__declspec(naked) void Asm_5ECCD5()
{
    __asm {
        mov eax, dword ptr [esi-0x52]
        mov ebx, dword ptr [esi-0x4e]
        mov dword ptr [edi-0x52], eax
        mov dword ptr [edi-0x4e], ebx
    }
}

MATCH_FUNC(0x5ECCE1)
__declspec(naked) void Asm_5ECCE1()
{
    __asm {
        mov cl, byte ptr [edi-0x3c]
        mov eax, dword ptr [esi-0x4a]
        mov ebx, dword ptr [esi-0x46]
        mov dword ptr [edi-0x4a], eax
        mov dword ptr [edi-0x46], ebx
    }
}

MATCH_FUNC(0x5ECCF0)
__declspec(naked) void Asm_5ECCF0()
{
    __asm {
        mov eax, dword ptr [esi-0x42]
        mov ebx, dword ptr [esi-0x3e]
        mov dword ptr [edi-0x42], eax
        mov dword ptr [edi-0x3e], ebx
    }
}

MATCH_FUNC(0x5ECCFC)
__declspec(naked) void Asm_5ECCFC()
{
    __asm {
        mov cl, byte ptr [edi-0x2c]
        mov eax, dword ptr [esi-0x3a]
        mov ebx, dword ptr [esi-0x36]
        mov dword ptr [edi-0x3a], eax
        mov dword ptr [edi-0x36], ebx
    }
}

MATCH_FUNC(0x5ECD0B)
__declspec(naked) void Asm_5ECD0B()
{
    __asm {
        mov eax, dword ptr [esi-0x32]
        mov ebx, dword ptr [esi-0x2e]
        mov dword ptr [edi-0x32], eax
        mov dword ptr [edi-0x2e], ebx
    }
}

MATCH_FUNC(0x5ECD17)
__declspec(naked) void Asm_5ECD17()
{
    __asm {
        mov cl, byte ptr [edi-0x1c]
        mov eax, dword ptr [esi-0x2a]
        mov ebx, dword ptr [esi-0x26]
        mov dword ptr [edi-0x2a], eax
        mov dword ptr [edi-0x26], ebx
    }
}

MATCH_FUNC(0x5ECD26)
__declspec(naked) void Asm_5ECD26()
{
    __asm {
        mov eax, dword ptr [esi-0x22]
        mov ebx, dword ptr [esi-0x1e]
        mov dword ptr [edi-0x22], eax
        mov dword ptr [edi-0x1e], ebx
    }
}

MATCH_FUNC(0x5ECD32)
__declspec(naked) void Asm_5ECD32()
{
    __asm {
        mov cl, byte ptr [edi-0xc]
        mov eax, dword ptr [esi-0x1a]
        mov ebx, dword ptr [esi-0x16]
        mov dword ptr [edi-0x1a], eax
        mov dword ptr [edi-0x16], ebx
    }
}

MATCH_FUNC(0x5ECD41)
__declspec(naked) void Asm_5ECD41()
{
    __asm {
        mov eax, dword ptr [esi-0x12]
        mov ebx, dword ptr [esi-0xe]
        mov dword ptr [edi-0x12], eax
        mov dword ptr [edi-0xe], ebx
    }
}

MATCH_FUNC(0x5ECD4D)
__declspec(naked) void Asm_5ECD4D()
{
    __asm {
        mov eax, dword ptr [esi-0xa]
        mov ebx, dword ptr [esi-6]
        mov dword ptr [edi-0xa], eax
        mov dword ptr [edi-6], ebx
        mov eax, dword ptr [esi-2]
        mov byte ptr [edi-2], al
        mov byte ptr [edi-1], ah
        ret
    }
}

MATCH_FUNC(0x5ECD63)
__declspec(naked) void Asm_5ECD63()
{
    __asm {
        mov cl, byte ptr [edi-0x4c]
        mov eax, dword ptr [esi-0x59]
        mov ebx, dword ptr [esi-0x55]
        mov dword ptr [edi-0x59], eax
        mov dword ptr [edi-0x55], ebx
    }
}

MATCH_FUNC(0x5ECD72)
__declspec(naked) void Asm_5ECD72()
{
    __asm {
        mov eax, dword ptr [esi-0x51]
        mov ebx, dword ptr [esi-0x4d]
        mov dword ptr [edi-0x51], eax
        mov dword ptr [edi-0x4d], ebx
    }
}

MATCH_FUNC(0x5ECD7E)
__declspec(naked) void Asm_5ECD7E()
{
    __asm {
        mov cl, byte ptr [edi-0x3c]
        mov eax, dword ptr [esi-0x49]
        mov ebx, dword ptr [esi-0x45]
        mov dword ptr [edi-0x49], eax
        mov dword ptr [edi-0x45], ebx
    }
}

MATCH_FUNC(0x5ECD8D)
__declspec(naked) void Asm_5ECD8D()
{
    __asm {
        mov eax, dword ptr [esi-0x41]
        mov ebx, dword ptr [esi-0x3d]
        mov dword ptr [edi-0x41], eax
        mov dword ptr [edi-0x3d], ebx
    }
}

MATCH_FUNC(0x5ECD99)
__declspec(naked) void Asm_5ECD99()
{
    __asm {
        mov cl, byte ptr [edi-0x2c]
        mov eax, dword ptr [esi-0x39]
        mov ebx, dword ptr [esi-0x35]
        mov dword ptr [edi-0x39], eax
        mov dword ptr [edi-0x35], ebx
    }
}

MATCH_FUNC(0x5ECDA8)
__declspec(naked) void Asm_5ECDA8()
{
    __asm {
        mov eax, dword ptr [esi-0x31]
        mov ebx, dword ptr [esi-0x2d]
        mov dword ptr [edi-0x31], eax
        mov dword ptr [edi-0x2d], ebx
    }
}

MATCH_FUNC(0x5ECDB4)
__declspec(naked) void Asm_5ECDB4()
{
    __asm {
        mov cl, byte ptr [edi-0x1c]
        mov eax, dword ptr [esi-0x29]
        mov ebx, dword ptr [esi-0x25]
        mov dword ptr [edi-0x29], eax
        mov dword ptr [edi-0x25], ebx
    }
}

MATCH_FUNC(0x5ECDC3)
__declspec(naked) void Asm_5ECDC3()
{
    __asm {
        mov eax, dword ptr [esi-0x21]
        mov ebx, dword ptr [esi-0x1d]
        mov dword ptr [edi-0x21], eax
        mov dword ptr [edi-0x1d], ebx
    }
}

MATCH_FUNC(0x5ECDCF)
__declspec(naked) void Asm_5ECDCF()
{
    __asm {
        mov cl, byte ptr [edi-0xc]
        mov eax, dword ptr [esi-0x19]
        mov ebx, dword ptr [esi-0x15]
        mov dword ptr [edi-0x19], eax
        mov dword ptr [edi-0x15], ebx
    }
}

MATCH_FUNC(0x5ECDDE)
__declspec(naked) void Asm_5ECDDE()
{
    __asm {
        mov eax, dword ptr [esi-0x11]
        mov ebx, dword ptr [esi-0xd]
        mov dword ptr [edi-0x11], eax
        mov dword ptr [edi-0xd], ebx
    }
}

MATCH_FUNC(0x5ECDEA)
__declspec(naked) void Asm_5ECDEA()
{
    __asm {
        mov eax, dword ptr [esi-9]
        mov ebx, dword ptr [esi-5]
        mov cl, byte ptr [esi-1]
        mov dword ptr [edi-9], eax
        mov dword ptr [edi-5], ebx
        mov byte ptr [edi-1], cl
        ret
    }
}

MATCH_FUNC(0x5ED0C0)
__declspec(naked) void Asm_5ED0C0()
{
    __asm {
        push eax
        push ebx
        push ecx
        push edx
        push edi
        push ebp
        lea edi, [esi+0x8274]
        mov ecx, 0x11
        xor eax, eax
        rep stosd
        push ebx
        push esi
        mov ecx, dword ptr [ebx]
        lea eax, [esi+0x8274]
        mov esi, dword ptr [ebx+8]
        mov ebx, eax
    L5ED0E4:
        mov edi, dword ptr [esi]
        add esi, 4
        inc dword ptr [ebx+edi*4]
        dec ecx
        jne L5ED0E4
        pop esi
        pop ebx
        push esi
        lea edi, [esi+0x8234]
        lea esi, [esi+0x8278]
        xor eax, eax
        stosd
        mov cl, 0xf
    L5ED103:
        add eax, dword ptr [esi]
        add esi, 4
        add eax, eax
        mov dword ptr [edi], eax
        add edi, 4
        dec ecx
        jne L5ED103
        pop esi
        cmp eax, 0x10000
        je L5ED139
        push esi
        lea esi, [esi+0x8278]
        mov cl, 0x10
        xor edx, edx
    L5ED125:
        add edx, dword ptr [esi]
        add esi, 4
        dec ecx
        jne L5ED125
        pop esi
        cmp edx, 1
        jbe L5ED139
        stc
        jmp L5ED1D4
    L5ED139:
        push esi
        push ebx
        lea edx, [esi+0x8230]
        mov edi, dword ptr [ebx+4]
        mov ecx, dword ptr [ebx]
        mov esi, dword ptr [ebx+8]
    L5ED149:
        mov eax, dword ptr [esi]
        add esi, 4
        and eax, eax
        je L5ED159
        lea ebx, [edx+eax*4]
        mov eax, dword ptr [ebx]
        inc dword ptr [ebx]
    L5ED159:
        mov dword ptr [edi], eax
        add edi, 4
        dec ecx
        jne L5ED149
        pop ebx
        pop esi
        mov edi, dword ptr [ebx+0xc]
        mov ecx, 0x100
        xor eax, eax
        rep stosd
        mov edi, dword ptr [ebx+0x10]
        mov ecx, dword ptr [ebx]
        shl ecx, 1
        rep stosd
        push esi
        mov esi, dword ptr [ebx+8]
        mov ecx, dword ptr [ebx]
        mov ebp, 0xffffffff
    L5ED183:
        mov eax, dword ptr [esi]
        add esi, 4
        and eax, eax
        je L5ED1CF
        push ecx
        push ebx
        push esi
        sub esi, dword ptr [ebx+8]
        sub esi, 4
        mov edi, esi
        add edi, dword ptr [ebx+4]
        mov edx, dword ptr [edi]
        mov ecx, eax
        xor edi, edi
    L5ED1A0:
        shr edx, 1
        rcl edi, 1
        dec ecx
        jne L5ED1A0
        mov ecx, eax
        cmp cl, 8
        ja L5ED1DB
        mov edx, 4
        shl edx, cl
        mov eax, 0x100
        shr eax, cl
        mov ecx, eax
        shl edi, 2
        mov ebx, dword ptr [ebx+0xc]
    L5ED1C4:
        mov dword ptr [edi+ebx], esi
        add edi, edx
        dec ecx
        jne L5ED1C4
    L5ED1CC:
        pop esi
        pop ebx
        pop ecx
    L5ED1CF:
        dec ecx
        jne L5ED183
        pop esi
        clc
    L5ED1D4:
        pop ebp
        pop edi
        pop edx
        pop ecx
        pop ebx
        pop eax
        ret
    L5ED1DB:
        mov eax, edi
        and edi, 0xff
        shl edi, 2
        add edi, dword ptr [ebx+0xc]
        mov edx, dword ptr [edi]
        and edx, edx
        je L5ED225
    L5ED1EF:
        mov ebx, dword ptr [ebx+0x10]
        sub cl, 9
        je L5ED209
    L5ED1F7:
        mov edi, edx
        not edi
        shr ah, 1
        adc edi, 0
        mov edx, dword ptr [ebx+edi*4]
        and edx, edx
        loopne L5ED1F7
        je L5ED217
    L5ED209:
        mov edi, edx
        not edi
        shr ah, 1
        adc edi, 0
        mov dword ptr [ebx+edi*4], esi
        jmp L5ED1CC
    L5ED217:
        mov dword ptr [ebx+edi*4], ebp
        mov edx, ebp
        sub ebp, 2
        and ecx, ecx
        jne L5ED1F7
        jmp L5ED209
    L5ED225:
        mov dword ptr [edi], ebp
        mov edx, ebp
        sub ebp, 2
        jmp L5ED1EF
        push eax
        push ebp
        push edi
        mov ebp, dword ptr [esi+0xad88]
        mov edi, dword ptr [ebp+0x10]
        mov eax, dword ptr [esi+0x822c]
        sub eax, dword ptr [esi+0x8224]
        mov dword ptr [edi], eax
        mov edi, dword ptr [ebp+0x1c]
        mov eax, dword ptr [esi+0x8218]
        sub eax, dword ptr [esi+0x8210]
        mov dword ptr [edi], eax
        pop edi
        pop ebp
        pop eax
        ret
        mov dword ptr [esi+0xad64], eax
        mov dword ptr [esi+0xad68], ebx
        mov dword ptr [esi+0xad6c], ecx
        mov dword ptr [esi+0xad70], edx
        mov dword ptr [esi+0xad74], ebp
        mov dword ptr [esi+0xad78], edi
        pop ebx
        mov ecx, dword ptr [esi+0xad8c]
        sub ecx, esp
        shr ecx, 2
        mov dword ptr [esi+0xad60], ecx
        lea edi, [esi+0xa95c]
    L5ED299:
        pop eax
        mov dword ptr [edi], eax
        add edi, 4
        dec ecx
        jne L5ED299
        sub edi, 4
        mov dword ptr [esi+0xad5c], edi
        jmp ebx
        pop dword ptr [esi+0xad7c]
        mov ebx, dword ptr [esi+0xad5c]
        mov ecx, dword ptr [esi+0xad60]
    L5ED2BF:
        push dword ptr [ebx]
        sub ebx, 4
        dec ecx
        jne L5ED2BF
        mov eax, dword ptr [esi+0xad64]
        mov ebx, dword ptr [esi+0xad68]
        mov ecx, dword ptr [esi+0xad6c]
        mov edx, dword ptr [esi+0xad70]
        mov ebp, dword ptr [esi+0xad74]
        mov edi, dword ptr [esi+0xad78]
        jmp dword ptr [esi+0xad7c]
    L5ED2F1:
        jecxz L5ED30B
        test edi, 3
        je L5ED2FF
        movsb
        dec ecx
        jmp L5ED2F1
    L5ED2FF:
        push ecx
        shr ecx, 2
        rep movsd
        pop ecx
        and ecx, 3
        rep movsb
    L5ED30B:
        ret
    L5ED30C:
        cmp dword ptr [esi+0x8224], 0
        je L5ED32D
        push ebx
        mov ebx, dword ptr [esi+0x8220]
        mov dh, byte ptr [ebx]
        inc ebx
        mov dword ptr [esi+0x8220], ebx
        pop ebx
        dec dword ptr [esi+0x8224]
        ret
    L5ED32D:
        cmp dword ptr [esi+0xad80], 0
        je L5ED339
        mov dh, 0xff
        ret
    L5ED339:
        mov dword ptr [esi+0xa958], 1
        call Asm_5ED22E
        call Asm_5ED25D
        _emit 0xE9
        _emit 0x6D
        _emit 0x06
        _emit 0x00
        _emit 0x00
        _emit 0xE8
        _emit 0x56
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        jmp L5ED30C
        xchg ebx, ebx
        nop
    L5ED35C:
        sub ch, cl
        ja L5ED370
        add cl, ch
        shr edx, cl
        call L5ED30C
        mov cl, ch
        neg cl
        add ch, 8
    L5ED370:
        shr edx, cl
        ret
        nop
        mov cl, ch
        shr edx, cl
        call L5ED30C
        mov cl, 8
        sub cl, ch
        shr edx, cl
        ret
        cmp cl, 8
        ja L5ED3AA
        mov eax, 1
        shl eax, cl
        dec eax
        and eax, edx
        sub ch, cl
        ja L5ED3A7
        add cl, ch
        shr edx, cl
        call L5ED30C
        mov cl, ch
        neg cl
        add ch, 8
    L5ED3A7:
        shr edx, cl
        ret
    L5ED3AA:
        sub cl, 8
        mov al, dl
        mov ah, ch
        xchg cl, ch
        shr edx, cl
        call L5ED30C
        mov cl, 8
        sub cl, ah
        shr edx, cl
        mov cl, ch
        mov ch, ah
        mov ah, 1
        shl ah, cl
        dec ah
        and ah, dl
        sub ch, cl
        jbe L5ED3D3
        shr edx, cl
        ret
    L5ED3D3:
        add cl, ch
        shr edx, cl
        call L5ED30C
        mov cl, ch
        neg cl
        shr edx, cl
        add ch, 8
        ret
        xchg ebx, ebx
        movzx ebx, dl
        mov ebx, dword ptr [esi+ebx*4+0x8bc0]
        mov eax, ebx
        and eax, eax
        js L5ED407
        shr eax, 2
        mov cl, byte ptr [ebx+esi+0x8740]
        jmp L5ED35C
    L5ED407:
        _emit 0xE8
        _emit 0x68
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
    L5ED40C:
        not ebx
        dec ch
        jl L5ED428
    L5ED412:
        shr edx, 1
        adc bl, 0
        mov ebx, dword ptr [esi+ebx*4+0x8fc0]
        and ebx, ebx
        js L5ED40C
        mov eax, ebx
        shr eax, 2
        ret
    L5ED428:
        call L5ED30C
        mov ch, 7
        jmp L5ED412
        xchg ebx, ebx
        nop
        movzx ebx, dl
        mov ebx, dword ptr [esi+ebx*4+0x99c0]
        mov eax, ebx
        and eax, eax
        js L5ED453
        shr eax, 2
        mov cl, byte ptr [ebx+esi+0x9940]
        jmp L5ED35C
    L5ED453:
        _emit 0xE8
        _emit 0x1C
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
    L5ED458:
        not ebx
        dec ch
        jl L5ED474
    L5ED45E:
        shr edx, 1
        adc bl, 0
        mov ebx, dword ptr [esi+ebx*4+0x9dc0]
        and ebx, ebx
        js L5ED458
        mov eax, ebx
        shr eax, 2
        ret
    L5ED474:
        call L5ED30C
        mov ch, 7
        jmp L5ED45E
        push eax
        push ebx
        push ecx
        push edx
        mov eax, dword ptr [esi+0x8200]
        mov dword ptr [esi+0x8204], eax
        sub eax, esi
        mov ebx, esi
    L5ED491:
        mov ecx, eax
        cmp ecx, dword ptr [esi+0x8210]
        jbe L5ED4A1
        mov ecx, dword ptr [esi+0x8210]
    L5ED4A1:
        sub eax, ecx
        sub dword ptr [esi+0x8210], ecx
        mov edi, dword ptr [esi+0x820c]
        xchg ebx, esi
        call L5ED2F1
        xchg ebx, esi
        mov dword ptr [esi+0x820c], edi
        cmp dword ptr [esi+0x8210], 0
        je L5ED4D6
    L5ED4C7:
        and eax, eax
        jne L5ED491
        pop edx
        pop ecx
        pop ebx
        pop eax
        mov dword ptr [esi+0x8200], esi
        ret
    L5ED4D6:
        mov dword ptr [esi+0xa958], 2
        call Asm_5ED22E
        call Asm_5ED25D
        _emit 0xE9
        _emit 0xD0
        _emit 0x04
        _emit 0x00
        _emit 0x00
        _emit 0xE8
        _emit 0xB9
        _emit 0xFD
        _emit 0xFF
        _emit 0xFF
        jmp L5ED4C7
    L5ED4F6:
        lea ebx, [esi+0xa8e0]
        call Asm_5ED0C0
        jae L5ED504
        ret
    L5ED504:
        lea ebx, [esi+0xa908]
        call Asm_5ED0C0
        jae L5ED512
        ret
    L5ED512:
        mov edi, dword ptr [esi+0x8200]
        jmp L5ED52C
    L5ED51A:
        mov dword ptr [esi+0x8200], edi
        clc
        ret
    L5ED522:
        mov dword ptr [esi+0x8200], edi
        stc
        ret
        xchg ebx, ebx
    L5ED52C:
        _emit 0xE8
        _emit 0xB7
        _emit 0xFE
        _emit 0xFF
        _emit 0xFF
        and ah, ah
        jne L5ED554
        mov byte ptr [edi], al
        inc edi
        cmp edi, dword ptr [esi+0x8208]
        jb L5ED52C
        mov dword ptr [esi+0x8200], edi
        call Asm_5ED47D
        mov edi, dword ptr [esi+0x8200]
        jmp L5ED52C
        nop
    L5ED554:
        and al, al
        je L5ED51A
        mov cl, byte ptr cs:[ebx+0x5ecab8]
        call Asm_5ED384
        add eax, dword ptr cs:[ebx+0x5ecb34]
        cmp eax, 0x102
        ja L5ED522
        mov ebp, eax
        _emit 0xE8
        _emit 0xBB
        _emit 0xFE
        _emit 0xFF
        _emit 0xFF
        mov cl, byte ptr cs:[ebx+0x5ecfb4]
        call Asm_5ED384
        add eax, dword ptr cs:[ebx+0x5ed02c]
        push esi
        xchg ecx, ebp
        mov ebx, edi
        sub ebx, eax
        jb L5ED5BE
        cmp ebx, esi
        jb L5ED5BE
    L5ED599:
        mov esi, ebx
        rep movsb
        pop esi
        mov ecx, ebp
        cmp edi, dword ptr [esi+0x8208]
        jb L5ED52C
        mov dword ptr [esi+0x8200], edi
        call Asm_5ED47D
        mov edi, dword ptr [esi+0x8200]
        jmp L5ED52C
    L5ED5BE:
        mov eax, esi
        sub eax, ebx
        mov ebx, dword ptr [esi+0x8204]
        sub ebx, eax
        cmp eax, ecx
        jae L5ED599
        sub ecx, eax
        xchg eax, ecx
        xchg ebx, esi
        rep movsb
        mov ecx, eax
        jmp L5ED599
        push ecx
        xor eax, eax
        lea edi, [esi+0x8740]
        mov ecx, 0x120
        rep stosd
        lea edi, [esi+0x9940]
        mov ecx, 0x20
        rep stosd
        lea edi, [esi+0x9f0c]
        mov ecx, 0x13
        rep stosd
        pop ecx
        mov cl, 5
        call Asm_5ED384
        add eax, 0x101
        mov dword ptr [esi+0x82b8], eax
        cmp eax, 0x11e
        jbe L5ED61F
        stc
        ret
    L5ED61F:
        mov cl, 5
        call Asm_5ED384
        inc eax
        mov dword ptr [esi+0x82bc], eax
        cmp eax, 0x1e
        jbe L5ED634
        stc
        ret
    L5ED634:
        mov cl, 4
        call Asm_5ED384
        add eax, 4
        mov ebp, eax
        mov ebx, 0x5ece70
        lea edi, [esi+0x9f0c]
    L5ED64B:
        mov cl, 3
        call Asm_5ED384
        push ebx
        mov ebx, dword ptr cs:[ebx]
        mov dword ptr [edi+ebx], eax
        pop ebx
        add ebx, 4
        dec ebp
        jne L5ED64B
        lea ebx, [esi+0xa930]
        call Asm_5ED0C0
        jae L5ED66E
        ret
    L5ED66E:
        mov ebp, dword ptr [esi+0x82bc]
        add ebp, dword ptr [esi+0x82b8]
        lea edi, [esi+0xa3f0]
    L5ED680:
        movzx ebx, dl
        mov ebx, dword ptr [esi+ebx*4+0x9f58]
        mov cl, byte ptr [ebx+esi+0x9f0c]
        call L5ED35C
        mov eax, ebx
        shr eax, 2
        cmp al, 0xf
        ja L5ED6A5
        stosd
        dec ebp
        jne L5ED680
        jmp L5ED6E1
    L5ED6A5:
        cmp al, 0x10
        jne L5ED6B8
        mov cl, 2
        call Asm_5ED384
        add eax, 3
        mov ebx, dword ptr [edi-4]
        jmp L5ED6D4
    L5ED6B8:
        cmp al, 0x11
        jne L5ED6C8
        mov cl, 3
        call Asm_5ED384
        add eax, 3
        jmp L5ED6D2
    L5ED6C8:
        mov cl, 7
        call Asm_5ED384
        add eax, 0xb
    L5ED6D2:
        xor ebx, ebx
    L5ED6D4:
        xchg eax, ebx
        sub ebp, ebx
        jb L5ED712
    L5ED6D9:
        stosd
        dec ebx
        jne L5ED6D9
        and ebp, ebp
        jne L5ED680
    L5ED6E1:
        push ecx
        push esi
        mov ecx, dword ptr [esi+0x82b8]
        lea edi, [esi+0x8740]
        lea esi, [esi+0xa3f0]
        rep movsd
        mov ebx, esi
        pop esi
        push esi
        mov ecx, dword ptr [esi+0x82bc]
        lea edi, [esi+0x9940]
        mov esi, ebx
        rep movsd
        pop esi
        pop ecx
        jmp L5ED4F6
    L5ED712:
        stc
        ret
        push ecx
        lea edi, [esi+0x8740]
        mov ecx, 0x90
        mov eax, 8
        rep stosd
        mov ecx, 0x70
        mov eax, 9
        rep stosd
        mov ecx, 0x18
        mov eax, 7
        rep stosd
        mov ecx, 8
        mov eax, 8
        rep stosd
        lea edi, [esi+0x9940]
        mov ecx, 0x20
        mov eax, 5
        rep stosd
        pop ecx
        jmp L5ED4F6
        cmp ch, 8
        je L5ED76F
        mov cl, ch
        call L5ED35C
    L5ED76F:
        movzx ecx, dx
        call L5ED30C
        movzx eax, dh
        call L5ED30C
        mov ah, dh
        not ax
        cmp eax, ecx
        jne L5ED7BB
        mov edi, dword ptr [esi+0x8200]
        jecxz L5ED7A3
    L5ED790:
        call L5ED30C
        mov byte ptr [edi], dh
        inc edi
        cmp edi, dword ptr [esi+0x8208]
        jae L5ED7BD
    L5ED7A0:
        dec ecx
        jne L5ED790
    L5ED7A3:
        mov dword ptr [esi+0x8200], edi
        xor edx, edx
        call L5ED30C
        mov dl, dh
        call L5ED30C
        mov ch, 8
        clc
        ret
    L5ED7BB:
        stc
        ret
    L5ED7BD:
        mov dword ptr [esi+0x8200], edi
        call Asm_5ED47D
        mov edi, dword ptr [esi+0x8200]
        jmp L5ED7A0
    }
}

MATCH_FUNC(0x5ED22E)
__declspec(naked) void Asm_5ED22E()
{
    __asm {
        push eax
        push ebp
        push edi
        mov ebp, dword ptr [esi+0xad88]
        mov edi, dword ptr [ebp+0x10]
        mov eax, dword ptr [esi+0x822c]
        sub eax, dword ptr [esi+0x8224]
        mov dword ptr [edi], eax
        mov edi, dword ptr [ebp+0x1c]
        mov eax, dword ptr [esi+0x8218]
        sub eax, dword ptr [esi+0x8210]
        mov dword ptr [edi], eax
        pop edi
        pop ebp
        pop eax
        ret
    }
}

MATCH_FUNC(0x5ED25D)
__declspec(naked) void Asm_5ED25D()
{
    __asm {
        mov dword ptr [esi+0xad64], eax
        mov dword ptr [esi+0xad68], ebx
        mov dword ptr [esi+0xad6c], ecx
        mov dword ptr [esi+0xad70], edx
        mov dword ptr [esi+0xad74], ebp
        mov dword ptr [esi+0xad78], edi
        pop ebx
        mov ecx, dword ptr [esi+0xad8c]
        sub ecx, esp
        shr ecx, 2
        mov dword ptr [esi+0xad60], ecx
        lea edi, [esi+0xa95c]
    L5ED299:
        pop eax
        mov dword ptr [edi], eax
        add edi, 4
        dec ecx
        jne L5ED299
        sub edi, 4
        mov dword ptr [esi+0xad5c], edi
        jmp ebx
    }
}

MATCH_FUNC(0x5ED30C)
__declspec(naked) void Asm_5ED30C()
{
    __asm {
    L5ED30C:
        cmp dword ptr [esi+0x8224], 0
        je L5ED32D
        push ebx
        mov ebx, dword ptr [esi+0x8220]
        mov dh, byte ptr [ebx]
        inc ebx
        mov dword ptr [esi+0x8220], ebx
        pop ebx
        dec dword ptr [esi+0x8224]
        ret
    L5ED32D:
        cmp dword ptr [esi+0xad80], 0
        je L5ED339
        mov dh, 0xff
        ret
    L5ED339:
        mov dword ptr [esi+0xa958], 1
        call Asm_5ED22E
        call Asm_5ED25D
        _emit 0xE9
        _emit 0x6D
        _emit 0x06
        _emit 0x00
        _emit 0x00
        _emit 0xE8
        _emit 0x56
        _emit 0xFF
        _emit 0xFF
        _emit 0xFF
        jmp L5ED30C
        xchg ebx, ebx
        nop
    }
}

MATCH_FUNC(0x5ED384)
__declspec(naked) void Asm_5ED384()
{
    __asm {
        cmp cl, 8
        ja L5ED3AA
        mov eax, 1
        shl eax, cl
        dec eax
        and eax, edx
        sub ch, cl
        ja L5ED3A7
        add cl, ch
        shr edx, cl
        call Asm_5ED30C
        mov cl, ch
        neg cl
        add ch, 8
    L5ED3A7:
        shr edx, cl
        ret
    L5ED3AA:
        sub cl, 8
        mov al, dl
        mov ah, ch
        xchg cl, ch
        shr edx, cl
        call Asm_5ED30C
        mov cl, 8
        sub cl, ah
        shr edx, cl
        mov cl, ch
        mov ch, ah
        mov ah, 1
        shl ah, cl
        dec ah
        and ah, dl
        sub ch, cl
        jbe L5ED3D3
        shr edx, cl
        ret
    L5ED3D3:
        add cl, ch
        shr edx, cl
        call Asm_5ED30C
        mov cl, ch
        neg cl
        shr edx, cl
        add ch, 8
        ret
    }
}

MATCH_FUNC(0x5ED47D)
__declspec(naked) void Asm_5ED47D()
{
    __asm {
        push eax
        push ebx
        push ecx
        push edx
        mov eax, dword ptr [esi+0x8200]
        mov dword ptr [esi+0x8204], eax
        sub eax, esi
        mov ebx, esi
    L5ED491:
        mov ecx, eax
        cmp ecx, dword ptr [esi+0x8210]
        jbe L5ED4A1
        mov ecx, dword ptr [esi+0x8210]
    L5ED4A1:
        sub eax, ecx
        sub dword ptr [esi+0x8210], ecx
        mov edi, dword ptr [esi+0x820c]
        xchg ebx, esi
        _emit 0xE8
        _emit 0x3B
        _emit 0xFE
        _emit 0xFF
        _emit 0xFF
        xchg ebx, esi
        mov dword ptr [esi+0x820c], edi
        cmp dword ptr [esi+0x8210], 0
        je L5ED4D6
    L5ED4C7:
        and eax, eax
        jne L5ED491
        pop edx
        pop ecx
        pop ebx
        pop eax
        mov dword ptr [esi+0x8200], esi
        ret
    L5ED4D6:
        mov dword ptr [esi+0xa958], 2
        call Asm_5ED22E
        call Asm_5ED25D
        _emit 0xE9
        _emit 0xD0
        _emit 0x04
        _emit 0x00
        _emit 0x00
        _emit 0xE8
        _emit 0xB9
        _emit 0xFD
        _emit 0xFF
        _emit 0xFF
        jmp L5ED4C7
    }
}

MATCH_FUNC(0x5ED7D0)
__declspec(naked) void Asm_5ED7D0()
{
    __asm {
        mov cl, 1
        call Asm_5ED384
        mov dword ptr [esi+0xad84], eax
        mov cl, 2
        call Asm_5ED384
        jmp dword ptr cs:[eax*4+0x5ed0b0]
        stc
        ret
        mov dword ptr [esi+0xa8e0], 0x120
        lea eax, [esi+0x82c0]
        mov dword ptr [esi+0xa8e4], eax
        lea eax, [esi+0x8740]
        mov dword ptr [esi+0xa8e8], eax
        lea eax, [esi+0x8bc0]
        mov dword ptr [esi+0xa8ec], eax
        lea eax, [esi+0x8fc0]
        mov dword ptr [esi+0xa8f0], eax
        mov dword ptr [esi+0xa908], 0x20
        lea eax, [esi+0x98c0]
        mov dword ptr [esi+0xa90c], eax
        lea eax, [esi+0x9940]
        mov dword ptr [esi+0xa910], eax
        lea eax, [esi+0x99c0]
        mov dword ptr [esi+0xa914], eax
        lea eax, [esi+0x9dc0]
        mov dword ptr [esi+0xa918], eax
        mov dword ptr [esi+0xa930], 0x13
        lea eax, [esi+0x9ec0]
        mov dword ptr [esi+0xa934], eax
        lea eax, [esi+0x9f0c]
        mov dword ptr [esi+0xa938], eax
        lea eax, [esi+0x9f58]
        mov dword ptr [esi+0xa93c], eax
        lea eax, [esi+0xa358]
        mov dword ptr [esi+0xa940], eax
        lea eax, [esi+0x8000]
        mov dword ptr [esi+0x8204], eax
        mov dword ptr [esi+0x8208], eax
        mov dword ptr [esi+0x8200], esi
        xor edx, edx
        call Asm_5ED30C
        mov dl, dh
        call Asm_5ED30C
        mov ch, 8
    L5ED8C4:
        call Asm_5ED7D0
        jb L5ED8E3
        cmp dword ptr [esi+0xad84], 1
        jne L5ED8C4
        call Asm_5ED47D
        call Asm_5ED22E
        jmp L5ED9C8
    L5ED8E3:
        call Asm_5ED47D
        push eax
        push ebp
        push edi
        mov ebp, dword ptr [esi+0xad88]
        mov edi, dword ptr [ebp+0x10]
        mov eax, dword ptr [esi+0x822c]
        mov dword ptr [edi], eax
        mov edi, dword ptr [ebp+0x1c]
        mov eax, dword ptr [esi+0x8218]
        sub eax, dword ptr [esi+0x8210]
        mov dword ptr [edi], eax
        pop edi
        pop ebp
        pop eax
        jmp L5ED9CF
        mov eax, 0xad90
        ret
        push ebp
        mov ebp, esp
        push ebx
        push ecx
        push edx
        push esi
        push edi
        mov esi, dword ptr [ebp+0x20]
        mov dword ptr [esi+0xad88], ebp
        mov dword ptr [esi+0xad8c], esp
        mov eax, dword ptr [ebp+8]
        mov dword ptr [esi+0x8228], eax
        mov eax, dword ptr [ebp+0xc]
        mov dword ptr [esi+0x8230], eax
        mov eax, dword ptr [ebp+0x10]
        mov eax, dword ptr [eax]
        mov dword ptr [esi+0x822c], eax
        mov eax, dword ptr [esi+0x8228]
        add eax, dword ptr [esi+0x8230]
        mov dword ptr [esi+0x8220], eax
        mov eax, dword ptr [esi+0x822c]
        mov dword ptr [esi+0x8224], eax
        mov eax, dword ptr [ebp+0x14]
        mov dword ptr [esi+0x8214], eax
        mov eax, dword ptr [ebp+0x18]
        mov dword ptr [esi+0x821c], eax
        mov eax, dword ptr [ebp+0x1c]
        mov eax, dword ptr [eax]
        mov dword ptr [esi+0x8218], eax
        mov eax, dword ptr [esi+0x8214]
        add eax, dword ptr [esi+0x821c]
        mov dword ptr [esi+0x820c], eax
        mov eax, dword ptr [esi+0x8218]
        mov dword ptr [esi+0x8210], eax
        mov eax, dword ptr [ebp+0x24]
        mov dword ptr [esi+0xad80], eax
        mov ebx, dword ptr [esi+0xa958]
        jmp dword ptr cs:[ebx*4+0x5ed0a4]
        xor eax, eax
    L5ED9C1:
        pop edi
        pop esi
        pop edx
        pop ecx
        pop ebx
        pop ebp
        ret
    L5ED9C8:
        mov eax, 0xffffffff
        jmp L5ED9C1
    L5ED9CF:
        mov eax, 0xfffffffe
        jmp L5ED9C1
        _emit 0xFF
        _emit 0x25
        _emit 0xA8
        _emit 0xC0
        _emit 0x61
        _emit 0x00
        _emit 0xFF
        _emit 0x25
        _emit 0xB4
        _emit 0xC0
        _emit 0x61
        _emit 0x00
        _emit 0xFF
        _emit 0x25
        _emit 0xAC
        _emit 0xC0
        _emit 0x61
        _emit 0x00
        _emit 0xFF
        _emit 0x25
        _emit 0xB0
        _emit 0xC0
        _emit 0x61
        _emit 0x00
        _emit 0xFF
        _emit 0x25
        _emit 0xC0
        _emit 0xC0
        _emit 0x61
        _emit 0x00
        _emit 0xFF
        _emit 0x25
        _emit 0xB8
        _emit 0xC0
        _emit 0x61
        _emit 0x00
        _emit 0xFF
        _emit 0x25
        _emit 0xBC
        _emit 0xC0
        _emit 0x61
        _emit 0x00
    }
}

MATCH_FUNC(0x5ED91B)
__declspec(naked) void Asm_5ED91B()
{
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push ecx
        push edx
        push esi
        push edi
        mov esi, dword ptr [ebp+0x20]
        mov dword ptr [esi+0xad88], ebp
        mov dword ptr [esi+0xad8c], esp
        mov eax, dword ptr [ebp+8]
        mov dword ptr [esi+0x8228], eax
        mov eax, dword ptr [ebp+0xc]
        mov dword ptr [esi+0x8230], eax
        mov eax, dword ptr [ebp+0x10]
        mov eax, dword ptr [eax]
        mov dword ptr [esi+0x822c], eax
        mov eax, dword ptr [esi+0x8228]
        add eax, dword ptr [esi+0x8230]
        mov dword ptr [esi+0x8220], eax
        mov eax, dword ptr [esi+0x822c]
        mov dword ptr [esi+0x8224], eax
        mov eax, dword ptr [ebp+0x14]
        mov dword ptr [esi+0x8214], eax
        mov eax, dword ptr [ebp+0x18]
        mov dword ptr [esi+0x821c], eax
        mov eax, dword ptr [ebp+0x1c]
        mov eax, dword ptr [eax]
        mov dword ptr [esi+0x8218], eax
        mov eax, dword ptr [esi+0x8214]
        add eax, dword ptr [esi+0x821c]
        mov dword ptr [esi+0x820c], eax
        mov eax, dword ptr [esi+0x8218]
        mov dword ptr [esi+0x8210], eax
        mov eax, dword ptr [ebp+0x24]
        mov dword ptr [esi+0xad80], eax
        mov ebx, dword ptr [esi+0xa958]
        jmp dword ptr cs:[ebx*4+0x5ed0a4]
    }
}
}
#endif
