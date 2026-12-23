// C_cluster_4BDE90 — registry-key wrapper (the app object's +0x1D4 member,
// built by 0x41DC10/0x41F200 in app/C_vt61DF78.cpp): ctor 0x4BDE90 opens the
// HKCU/HKLM keys through the ADVAPI32 import slots (0x61C008 RegCreateKeyExA)
// into +0x00/+0x04/+0x08, then 0x4BDF50 writes (0x61C000 RegSetValueExA) and
// 0x4BE010/0x4BE080 read values (0x61C004 RegQueryValueExA).
#include "ptrint.h"
#include "Function.hpp"

// 0x4BDE90 — zero the three +0x00..+0x08 handles, then run the three 9-argument
// 0x61C008 table calls that populate them (+0x04/+0x0C, this/+0x0C, +0x08/+0x0C)
// and return the object.
#include "ui/C_cluster_4BDE90.hpp"
extern int (__stdcall *g_iat_RegCreateKeyExA_61C008)(int hkey, const char* subkey, int a3, int a4, int a5,
                                 int sam, int a7, void* out, void* disposition);   // RegCreateKeyExA

MATCH_FUNC(0x4BDE90)
TRegistry::TRegistry(const char* a1)
{
    hklm_00 = 0;
    hkcu_04 = 0;
    hklmRead_08 = 0;
    g_iat_RegCreateKeyExA_61C008(0x80000001, a1, 0, 0, 0, 0xf003f, 0, &hkcu_04, &disposition_0c);
    g_iat_RegCreateKeyExA_61C008(0x80000002, a1, 0, 0, 0, 0xf003f, 0, this, &disposition_0c);
    g_iat_RegCreateKeyExA_61C008(0x80000002, a1, 0, 0, 0, 1, 0, &hklmRead_08, &disposition_0c);
}

// 0x4BDF10 — close the three key handles (0x61C00C RegCloseKey): +0x04,
// +0x00, +0x08.
extern int (__stdcall *g_iat_RegCloseKey_61C00C)(void* h);   // RegCloseKey
MATCH_FUNC(0x4BDF10)
TRegistry::~TRegistry()
{
    int (__stdcall *close)(void*) = g_iat_RegCloseKey_61C00C;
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
extern int (__stdcall *g_iat_RegSetValueExA_61C000)(void* key, const char* name, int a3, int type, const void* data,
                                 int size);   // RegSetValueExA

MATCH_FUNC(0x4BDF50)
int TRegistry::WriteInt_4BDF50(int a1, const char* a2, PTRINT a3)
{
    int result;
    if (a1 != 0)
        result = g_iat_RegSetValueExA_61C000(hkcu_04, a2, 0, 4, &a3, 4);
    else
        result = g_iat_RegSetValueExA_61C000(hklm_00, a2, 0, 4, &a3, 4);
    return result == 0;
}

// 0x4BDFB0 — write a string value (REG_SZ) through the +0x04 (a1 set) or
// +0x00 key; 1 on success.
MATCH_FUNC(0x4BDFB0)
int TRegistry::WriteString_4BDFB0(int a1, const char* a2, const char* a3, int a4)
{
    int result;
    if (a1)
        result = g_iat_RegSetValueExA_61C000(hkcu_04, a2, 0, 1, a3, a4);
    else
        result = g_iat_RegSetValueExA_61C000(hklm_00, a2, 0, 1, a3, a4);
    return result == 0;
}

// 0x4BE010 — build a six-argument request through the field_04 or field_08
// object depending on a1, using the two one/-one locals and the +0x10 object,
// then report the +0x10 object on success (a zero result).
extern int (__stdcall *g_iat_RegQueryValueExA_61C004)(void* key, const char* name, int a3, int* type, void* data, int* size);   // RegQueryValueExA

MATCH_FUNC(0x4BE010)
char* TRegistry::ReadString_4BE010(int a1, const char* a2)
{
    int b = 1;
    int a = 0xff;
    char* self = value_10;
    int rc;
    if (a1)
        rc = g_iat_RegQueryValueExA_61C004(hkcu_04, a2, 0, &b, self, &a);
    else
        rc = g_iat_RegQueryValueExA_61C004(hklmRead_08, a2, 0, &b, self, &a);
    return rc == 0 ? self : 0;
}

// 0x4BE080 — build the two-element {4,4} block and run the six-argument
// request through the field_04 or field_08 object; on success return the
// DWORD read (VC6 keeps it in the dead `name` parameter's home), otherwise -1.

MATCH_FUNC(0x4BE080)
int TRegistry::ReadInt_4BE080(int a1, const char* a2)
{
    int block[2] = { 4, 4 };
    int value;
    int rc;
    if (a1)
        rc = g_iat_RegQueryValueExA_61C004(hkcu_04, a2, 0, &block[1], &value, &block[0]);
    else
        rc = g_iat_RegQueryValueExA_61C004(hklmRead_08, a2, 0, &block[1], &value, &block[0]);
    if (rc == 0)
        return value;
    return -1;
}




