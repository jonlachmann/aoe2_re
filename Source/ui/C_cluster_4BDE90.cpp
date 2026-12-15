// C_cluster_4BDE90 — registry-key wrapper (the app object's +0x1D4 member,
// built by 0x41DC10/0x41F200 in app/C_vt61DF78.cpp): ctor 0x4BDE90 opens the
// HKCU/HKLM keys through the ADVAPI32 import slots (0x61C008 RegCreateKeyExA)
// into +0x00/+0x04/+0x08, then 0x4BDF50 writes (0x61C000 RegSetValueExA) and
// 0x4BE010/0x4BE080 read values (0x61C004 RegQueryValueExA).
#include "Function.hpp"

// 0x4BDE90 — zero the three +0x00..+0x08 handles, then run the three 9-argument
// 0x61C008 table calls that populate them (+0x04/+0x0C, this/+0x0C, +0x08/+0x0C)
// and return the object.
#include "ui/C_cluster_4BDE90.hpp"
extern int (__stdcall *g_61C008)(int a1, int a2, int a3, int a4, int a5,
                                 int a6, int a7, void* a8, void* a9);

MATCH_FUNC(0x4BDE90)
S4BDE90* S4BDE90::Open_4BDE90(int a1)
{
    hklm_00 = 0;
    hkcu_04 = 0;
    hklmRead_08 = 0;
    g_61C008(0x80000001, a1, 0, 0, 0, 0xf003f, 0, &hkcu_04, &disposition_0c);
    g_61C008(0x80000002, a1, 0, 0, 0, 0xf003f, 0, this, &disposition_0c);
    g_61C008(0x80000002, a1, 0, 0, 0, 1, 0, &hklmRead_08, &disposition_0c);
    return this;
}

// 0x4BDF10 — close the three key handles (0x61C00C RegCloseKey): +0x04,
// +0x00, +0x08.
extern int (__stdcall *g_61C00C)(int h);
MATCH_FUNC(0x4BDF10)
void S4BDF10::Close_4BDF10()
{
    int (__stdcall *close)(int) = g_61C00C;
    if (hkcu_04)
    {
        close(hkcu_04);
        hkcu_04 = 0;
    }
    if (hklm_00)
    {
        close(hklm_00);
        hklm_00 = 0;
    }
    if (hklmRead_08)
    {
        close(hklmRead_08);
        hklmRead_08 = 0;
    }
}

// 0x4BDF50 — overwrite through the 0x61C000 six-argument helper: field +0x04
// for a non-zero mode, field +0x00 otherwise, and report whether it returned 0.
extern int (__stdcall *g_61C000)(void* a1, int a2, int a3, int a4, int* a5,
                                 int a6);

MATCH_FUNC(0x4BDF50)
int S4BDF50::WriteInt_4BDF50(int a1, int a2, int a3)
{
    int result;
    if (a1 != 0)
        result = g_61C000(hkcu_04, a2, 0, 4, &a3, 4);
    else
        result = g_61C000(hklm_00, a2, 0, 4, &a3, 4);
    return result == 0;
}

// 0x4BDFB0 — write a string value (REG_SZ) through the +0x04 (a1 set) or
// +0x00 key; 1 on success.
MATCH_FUNC(0x4BDFB0)
int S4BE010::WriteString_4BDFB0(int a1, int a2, int a3, int a4)
{
    int result;
    if (a1)
        result = g_61C000(hkcu_04, a2, 0, 1, (int*)a3, a4);
    else
        result = g_61C000(*(void**)this, a2, 0, 1, (int*)a3, a4);
    return result == 0;
}

// 0x4BE010 — build a six-argument request through the field_04 or field_08
// object depending on a1, using the two one/-one locals and the +0x10 object,
// then report the +0x10 object on success (a zero result).
extern int (__stdcall *g_61C004)(void*, int, int, int*, void*, int*);

MATCH_FUNC(0x4BE010)
void* S4BE010::ReadString_4BE010(int a1, int a2)
{
    int b = 1;
    int a = 0xff;
    void* self = (void*)((char*)this + 0x10);
    int rc;
    if (a1)
        rc = g_61C004(hkcu_04, a2, 0, &b, self, &a);
    else
        rc = g_61C004(hklmRead_08, a2, 0, &b, self, &a);
    return rc == 0 ? self : 0;
}

// 0x4BE080 — build the two-element {4,4} block and run the six-argument
// request through the field_04 or field_08 object; on success return the
// call-updated a2 parameter, otherwise -1.

MATCH_FUNC(0x4BE080)
int S4BE080::ReadInt_4BE080(int a1, int a2)
{
    int block[2] = { 4, 4 };
    int rc;
    if (a1)
        rc = g_61C004(hkcu_04, a2, 0, &block[1], &a2, &block[0]);
    else
        rc = g_61C004(hklmRead_08, a2, 0, &block[1], &a2, &block[0]);
    if (rc == 0)
        return a2;
    return -1;
}




