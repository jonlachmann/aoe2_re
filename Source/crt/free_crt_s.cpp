// Function order: not address order on purpose (structure pass 5, decision 4): these hand-written
// CRT stubs match with their padding only in this order.
// free_crt_s — size-optimized CRT leaves migrated from Source/simple.
// CRT code at 0x5FE000+ is compiled with #pragma optimize("s", on).
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"

#pragma optimize("s", on)
#pragma intrinsic(memset)

extern unsigned char g_mbctype_plus1_772bc1[256];   // _mbctype + 1

// _mbsinc: skip a lead byte's trail byte. CRT code is size-optimized (movzx
// instead of xor+mov).

MATCH_FUNC(0x5FF5E6)
char* mbsinc_5FF5E6(char* p)
{
    if (g_mbctype_plus1_772bc1[(unsigned char)*p++] & 4)
        ++p;
    return p;
}

extern double g_dbl_0_61c690;

// CRT code (0x5FE000+) is size-optimized: sahf/jb and `push 1; pop eax`.

MATCH_FUNC(0x600FB9)
int Cmp_600FB9(double* value)
{
    if (*value >= g_dbl_0_61c690)
        return 1;
    return 0;
}

// Trivial constant-one CRT leaves (size-optimized).
MATCH_FUNC(0x600D09)
int M_600D09() { return 1; }
MATCH_FUNC(0x600E29)
int M_600E29() { return 1; }
MATCH_FUNC(0x600E7F)
int M_600E7F() { return 1; }
MATCH_FUNC(0x60435A)
int M_60435A() { return 1; }
MATCH_FUNC(0x6048F0)
int M_6048F0() { return 1; }
MATCH_FUNC(0x6049A4)
int M_6049A4() { return 1; }
MATCH_FUNC(0x608472)
int M_608472() { return 1; }
MATCH_FUNC(0x6084E1)
int M_6084E1() { return 1; }

// Size-optimized CRT one-argument wrappers.
MATCH_FUNC(0x5FCC68)
int __cdecl unlink_5FCC68(const char* path) { return remove_5FCC3E(path); }

MATCH_FUNC(0x5FD067)
int __cdecl atoi_5FD067(const char* s) { return atol_5FCFDC(s); }

MATCH_FUNC(0x5FD839)
long __cdecl mktime_5FD839(TTm* tm) { return make_time_t_5FD847(tm, 1); }

MATCH_FUNC(0x5FDFA4)
long __cdecl tell_5FDFA4(int fh) { return lseek_5FDFB5(fh, 0, 1); }

MATCH_FUNC(0x5FE23F)
void __cdecl sub_5FE23F(int a1) { doexit_5FE261(a1, 0, 0); }

MATCH_FUNC(0x5FE250)
void __cdecl sub_5FE250(int a1) { doexit_5FE261(a1, 1, 0); }

MATCH_FUNC(0x607006)
void __cdecl sub_607006() { amsg_exit_600377(2); }

MATCH_FUNC(0x607A35)
void __cdecl sub_607A35(int a1) { x_ismbbtype_607A46(a1, 0, 4); }

// 0x6068C6 — call the function pointer global with the global argument.
extern int g_772A34;
extern void (__stdcall *g_iat_SetUnhandledExceptionFilter_61C14C)(int a1);
MATCH_FUNC(0x6068C6)
void __cdecl sub_6068C6()
{
    g_iat_SetUnhandledExceptionFilter_61C14C(g_772A34);
}

// 0x606BCF — zero three dwords through a pointer argument.
MATCH_FUNC(0x606BCF)
void __cdecl sub_606BCF(int* p)
{
    memset(p, 0, 12);
}

// 0x6087E0.. — function-pointer global thunks.
extern void (__cdecl *g_iat_WSAStartup_61C3F0)();
extern int (__stdcall *g_iat_WSACleanup_61C3F8)();   // WSACleanup
extern void (__cdecl *g_iat_gethostname_61C3EC)();
extern void (__cdecl *g_iat_gethostbyname_61C3F4)();
extern void (__cdecl *g_iat_RtlUnwind_61C224)();
MATCH_FUNC(0x6087E0)
void __cdecl sub_6087E0() { g_iat_WSAStartup_61C3F0(); }
MATCH_FUNC(0x6087E6)
int __stdcall sub_6087E6() { return g_iat_WSACleanup_61C3F8(); }
MATCH_FUNC(0x6087EC)
void __cdecl sub_6087EC() { g_iat_gethostname_61C3EC(); }
MATCH_FUNC(0x6087F2)
void __cdecl sub_6087F2() { g_iat_gethostbyname_61C3F4(); }
MATCH_FUNC(0x6087F8)
void __cdecl sub_6087F8() { g_iat_RtlUnwind_61C224(); }

// 0x603B83 — call the helper then forward when the global flag is set.
extern unsigned char g_772780;
MATCH_FUNC(0x603B83)
void __cdecl sub_603B83()
{
    flushall_5FD518();
    if (g_772780)
        fcloseall_607382();
}

// 0x5FF22D — forward two arguments plus a zero default.
MATCH_FUNC(0x5FF22D)
char* __cdecl getcwd_5FF22D(char* buf, int maxlen)
{
    return getdcwd_5FF240(0, buf, maxlen);
}

// 0x5FCE01 — forward two arguments plus the 0x40 constant.
MATCH_FUNC(0x5FCE01)
void* __cdecl fopen_5FCE01(const char* name, const char* mode)
{
    return fsopen_5FCDE1(name, mode, 0x40);
}

// 0x6032E5 — pop four bytes from an advancing stack cursor.
MATCH_FUNC(0x6032E5)
int __cdecl sub_6032E5(PTRINT* p)
{
    *p += 4;
    return *(int*)(*p - 4);
}

// 0x5FD62D — -1 when 0x5FD5C0 returns zero, else 0.
MATCH_FUNC(0x5FD62D)
int __cdecl atexit_5FD62D(void* fn)
{
    if (onexit_5FD5C0(fn) == 0)
        return -1;
    return 0;
}

// 0x6033C4 — one-time lazy initializer: run 0x6033D9 on first use and bump
// the global gate.
extern int g_772878;
MATCH_FUNC(0x6033C4)
void __cdecl sub_6033C4()
{
    if (g_772878 == 0)
    {
        tzset_6033D9();
        g_772878++;
    }
}

// 0x5FE2FA — call every non-null function pointer over [a1, a2).
MATCH_FUNC(0x5FE2FA)
void __cdecl sub_5FE2FA(void** a1, void** a2)
{
    while (a1 < a2)
    {
        void (*fn)() = (void (*)())*a1;
        if (fn != 0)
            fn();
        ++a1;
    }
}

// 0x6026DB — one-byte cursor: decrement +4, consume *+0 when available, else
// refresh through 0x602730.
LIBRARY_FUNC(0x6026DB)
int __cdecl sub_6026DB(PTRINT a1)
{
    int* p = (int*)a1;
    if (--*(int*)((char*)p + 4) < 0)
        return filbuf_602730(a1);
    unsigned char* q = *(unsigned char**)((char*)p);
    unsigned char c = *q;
    *(int*)((char*)p) = (PTRINT)(q + 1);
    return c;
}

// 0x6026F5 — skip when the first argument is -1, else forward both.
MATCH_FUNC(0x6026F5)
void __cdecl sub_6026F5(int a1, int a2)
{
    if (a1 != -1)
        ungetc_6070DA(a1, a2);
}

// 0x604208 — one-time lazy -3 invocation gate.
extern int g_773e0c;
MATCH_FUNC(0x604208)
void __cdecl sub_604208()
{
    if (g_773e0c == 0)
    {
        setmbcp_603E44(-3);
        g_773e0c = 1;
    }
}

// 0x606958 — mask bit 0x80000 out of the second argument before forwarding
// to the FPU-control helper 0x606923.
MATCH_FUNC(0x606958)
void __cdecl controlfp_606958(int a1, int a2)
{
    control87_606923(a1, a2 & 0xfff7ffff);
}

// 0x5FCDE1 — four-argument forwarder gated by a 0x602979 result.
// 0x5FDCD4 — four-argument forwarder with the 0x40 option constant in slot 3.
MATCH_FUNC(0x5FDCD4)
void __cdecl sub_5FDCD4(int a1, int a2, int a3, int a4)
{
    sopen_5FDCEB(a1, a2, 0x40, a3);
}

// 0x5FD7A5 — zero for a null pointer, else the 0x6043AA total plus the
// pointer value itself.
MATCH_FUNC(0x5FD7A5)
PTRINT __cdecl mbsninc_5FD7A5(PTRINT a1, int a2)
{
    if (a1 == 0)
        return 0;
    return mbsnbcnt_6043AA(a1, a2) + a1;
}

// 0x5FD0C8 — table lookup fallback for the 0x662160 gate; otherwise probe
// the 0x661F54 pair table and mask bit 8.
extern int g_mb_cur_max_662160;
extern PTRINT g_pctype_661f54;
MATCH_FUNC(0x5FD0C8)
int __cdecl sub_5FD0C8(int a1)
{
    if (g_mb_cur_max_662160 > 1)
        return isctype_603310(a1, 8);
    unsigned char v = *(unsigned char*)(g_pctype_661f54 + a1 * 2);
    return v & 8;
}

// 0x600E98 — two-argument cdecl wrapper with constant arguments.
MATCH_FUNC(0x600E98)
void __cdecl setdefaultprecision_600E98()
{
    controlfp_606958(0x10000, 0x30000);
}

// 0x61006E — function-pointer global thunk.
extern void (__cdecl *g_774044)();
MATCH_FUNC(0x61006E)
void __cdecl sub_61006E()
{
    g_774044();
}
// 0x5F9750 — pop one node from the +0x14 free-list head; the first-use
// branch refreshes it through 0x5F94D0 and returns null on failure.
class S5F9750 {
public:
    char pad_00[0x14];
    void* field_14;               // +0x14 free-list head
    void* M_5F9750();
};

LIBRARY_FUNC(0x5F9750)
void* S5F9750::M_5F9750()
{
    if (field_14 == 0)
    {
        void* r = shi_initPageHeaders_5F94D0();
        if (r == 0)
            return 0;
    }
    void* node = field_14;
    field_14 = *(void**)((char*)node + 8);
    *(int*)((char*)node + 4) = -1;
    return node;
}

