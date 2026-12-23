// free_crt — CRT-region free functions migrated from Source/simple.
// Standard /O2 bodies (the size-optimized pair lives in free_crt_s.cpp).
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>

#include "app/C_vt61CE24.hpp"
#include "app/C_vt61CE24.hpp"
#include "ui/C_TRIBE_Screen_Options.hpp"
#include "ui/C_TRIBE_Screen_Options.hpp"
#include "ui/C_TribePopUpHelp.hpp"
#include "app/C_vt61CE24.hpp"
#include "ui/C_TribePopUpHelp.hpp"
#include "app/C_vt61CE24.hpp"
#include "app/C_vt61C524.hpp"
#include "app/C_vt61C524.hpp"
#include "app/C_vt61DA40.hpp"
#include "app/C_vt61DA40.hpp"
#include "app/C_vt61DA40.hpp"
#include "app/C_vt61DA40.hpp"
#include "ui/C_TRIBE_Screen_Options.hpp"
#include "ui/C_vt6213C0.hpp"
#include "app/C_vt61D890.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_TRIBE_Screen_Options.hpp"
#include "engine-late/C_view.hpp"
#include "crt/Three46.hpp"

#include "gfx/C_vt620A64.hpp"

#include "gfx/C_vt620A64.hpp"

// 0x5F9100 — returns -1 (_HEAPEMPTY; sits next to the HeapWalk-based
// _heapwalk at 0x5F9110). WIP: original is `mov eax,-1` (6 bytes); VC6 SP5
// emits `or eax,-1` (4) under every flag/pragma tried (/O1 /O2 /Ox, /G3-/G6,
// pragma s/t/p/a/w/g, C and C++; /Og off just adds a push ebp frame).
// Only 13 `b8 ffffffff` exist in .text, all in 0x5E0000-0x5FFFFF (CRT), so
// this lib came from a different code generator.
LIBRARY_FUNC(0x5F9100)
int M_5F9100()
{
    return -1;
}

#include "app/C_vt61CE24.hpp"

extern int g_rand_seed_661c14;

extern int g_77279c;

// 0x5FCA45 — LCG rand: seed state kept in g_rand_seed_661C14.
LIBRARY_FUNC(0x5FCA45)
int __cdecl rand_5FCA45()
{
    int s = g_rand_seed_661c14;
    s = s * 214013 + 2531011;
    g_rand_seed_661c14 = s;
    return (s >> 16) & 0x7fff;
}

// Host replacements for the CRT heap band (0x5F0000-0x610000 is library code,
// exempt from match effort). The game calls 0x5F8F60(size) for malloc, which
// forwards to 0x5F8EE0(size,0,0); 0x5F8FF0(count,size) is the array allocator
// used by the 0x4732xx tables, and 0x5FA280 is the deallocator behind 0x5F90B0.
// These keep the original call signatures so the native bodies link directly.
// The game passes its objects' 32-bit sizes as constants. With 64-bit pointers an object is at
// most twice that, so natively every block is that big, and cleared so runs repeat.
#ifdef MATCHED_NATIVE
#define HOST_BLOCK(n, size) calloc((size_t)(n) * (size) * 2 + 64, 1)
#else
#define HOST_BLOCK(n, size) calloc(n, size)
#endif
void* __cdecl sub_5F8EE0(void* p, int a1, int a2)
{
    (void)a1; (void)a2;
#ifdef MATCHED_NATIVE
    return HOST_BLOCK((size_t)p, 1);
#else
    return malloc((size_t)p);
#endif
}
void* __cdecl calloc_5F8FF0(unsigned int a1, unsigned int a2)
{
    return HOST_BLOCK(a1, a2);
}
void __stdcall sub_5FA280(void* p)
{
    free(p);
}

// 0x5FCE14 — variadic sprintf front end (write-formatted-string helper).
int __cdecl sub_5FCE14(char* dst, char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int r = vsprintf(dst, fmt, ap);
    va_end(ap);
    return r;
}

// 0x5FC8D4 — CRT init/refresh sequence.
extern int g_fdiv_bug_772704;
void Init_5FC8EC();   // defined below
LIBRARY_FUNC(0x5FC8D4)
void __cdecl sub_5FC8D4()
{
    Init_5FC8EC();
    g_fdiv_bug_772704 = ms_p5_mp_test_fdiv_600EE8();
    setdefaultprecision_600E98();
}

// 0x5F9AA0 — fastcall tail wrapper: mask the pointer argument and pass zero
// in edx to 0x5F9930.
extern int __fastcall sub_5F9930(int a1, int a2);
LIBRARY_FUNC(0x5F9AA0)
int __fastcall sub_5F9AA0(int a1)
{
    a1 = a1 & 0xffff0000;
    return sub_5F9930(a1, 0);
}

// 0x5F9A20 — initialize the CRT object slots at +0x08/+0x0C/+0x10/+0x16 and
// return zero (short).
LIBRARY_FUNC(0x5F9A20)
short __fastcall sub_5F9A20(char* a1, unsigned char a2)
{
    short r = 0;
    a2 = a2 & 2;
    *(int*)(a1 + 8) = 0x5f9aa0;
    *(int*)(a1 + 0x10) = 0;
    *(short*)(a1 + 0xc) = 1;
    *(unsigned char*)(a1 + 0x16) = a2;
    return r;
}

// 0x5FC430 — flag test at +0x22, else fastcall-forward edx to 0x5FBCE0.
extern int __fastcall sub_5FBCE0(int a1);

// 0x5F9D00 — initialize a CRT cursor object: self-relative +0x14 extent,
// +0x10 pointer to self+0x20, +0x08 method pointer; returns short 1.
LIBRARY_FUNC(0x5F9D00)
short __fastcall sub_5F9D00(char* a1, int a2)
{
    *(int*)(a1 + 0x14) = a2 + (PTRINT)a1;
    *(int*)(a1 + 0x10) = (PTRINT)(a1 + 0x20);
    *(int*)(a1 + 8) = 0x5f9ef0;
    return 1;
}

// 0x5FCDE1 — four-argument forwarder gated by a 0x602979 result.
LIBRARY_FUNC(0x5FCDE1)
void* __cdecl fsopen_5FCDE1(const char* name, const char* mode, int share)
{
    void* r = getstream_602979();
    if (r != 0)
        r = openfile_602809(name, mode, share, r);
    return r;
}

// 0x5F9EF0 — fastcall free-list push: the low byte before the block indexes
// the 0x64-based slot array, then the block header's +0x0C count drops.
LIBRARY_FUNC(0x5F9EF0)
void __fastcall sub_5F9EF0(PTRINT* p)
{
    unsigned char idx = *(unsigned char*)((char*)p - 1);
    PTRINT base = (PTRINT)p & 0xffff0000;
    PTRINT* slot = (PTRINT*)(*(int*)base + idx * 4 + 0x64);
    *p = *slot;
    *slot = (PTRINT)p;
    --*(short*)((char*)base + 0xc);
}

extern int g_772a1c;

// Tail-jump forwarders (CRT region).

// 0x5F91F0 — mask the helper result to a multiple of four.
// WIP: matches byte-exact when compiled with /G6 (original `and eax,-4`, P6
// tuning avoids the partial-register `and al,0FCh` the default /GB emits).
// match.py has one global flag set; /G6 on this whole TU breaks 3 MATCHes
// (5F0CB0, 5F3FB0, 5FC8EC scheduling). Needs a per-TU flag hook + its own
// /G6 TU. No source variant (~3u, unsigned, shifts, pragma s) avoids `and al`.
LIBRARY_FUNC(0x5F91F0)
int __cdecl sub_5F91F0(int a1)
{
    return MemSizePtr_5FA940(a1) & 0xFFFFFFFC;
}

// 0x6198E0 — low byte of the global dword.
extern int g_774040;

// 0x6199C0 — store the argument in the global dword (frame pointer kept).
extern PTRINT g_77401C;

// 0x619780 — publish four 4-byte values to paired globals (8 slots).
extern int g_774060;
extern int g_774068;
extern int g_774070;
extern int g_774078;
extern int g_774064;
extern int g_77406c;
extern int g_774074;
extern int g_77407c;

// 0x619820 — publish seven values to 0x774000..0x77408C (store order a1, a2,
// a3, a5, a7, a4, a6).
extern PTRINT g_774000;
extern PTRINT g_774004;
extern PTRINT g_774008;
extern int g_774080;
extern int g_774084;
extern int g_774088;
extern int g_77408c;

// 0x5FB470 — heap-init wrapper: forwards one stack argument plus fixed
// constants to the __fastcall heap initializer at 0x5FB490 (callee stores cx
// as a word, so a1 is really 16-bit; ret 0x1c = 7 stack args). WIP: original
// loads `xor edx,edx; mov ecx,18h` after all 7 pushes, VC6 interleaves them
// after push 2/3. Tried short/ushort/char first arg, void* second, local temp,
// pragma w/a/p, /G5 /G6 /O1 /Ox, C vs C++: scheduling never moves. Same
// foreign-codegen region as 0x5F9100; probably not reachable with VC6 SP5.
extern int __fastcall Hook_5FB490(int a1, int a2, int a3, int a4, int a5,
                                   int a6, int a7, int a8, int a9);
LIBRARY_FUNC(0x5FB470)
int __stdcall sub_5FB470(int a1)
{
    return Hook_5FB490(0x18, 0, 0, a1, 0, 0, 0, 0, 0);
}

// Host replacements for the DC80 path-parser helpers in the CRT/library band
// (exempt from match effort): 0x5FCB40 is strncpy, 0x5FD7C3 is strstr,
// 0x5FD7A5 advances one character, 0x5FD716 is _ismbcspace (0x8140: the double-byte space), and 0x5FD66E
// copies n bytes into the LOGDIR/LOGNAME buffers.
char* __cdecl strncpy_5FCB40(char* dst, char* src, int n)
{
    return strncpy(dst, src, (size_t)n);
}
char* __cdecl mbsstr_5FD7C3(char* a1, char* a2)
{
    return strstr(a1, a2);
}
char* __cdecl mbsninc_5FD7A5(char* a1, int a2)
{
    (void)a2;
    if (a1 == 0)
        return 0;
    return a1 + 1;
}
int __cdecl ismbcspace_5FD716(unsigned int a1)
{
    return a1 == ' ' || (a1 >= 9 && a1 <= 13) || a1 == 0x8140;
}
char* __cdecl mbsupr_60020F(char* a1)
{
    for (char* p = a1; *p != 0; p++)
        if (*p >= 'a' && *p <= 'z')
            *p -= 'a' - 'A';
    return a1;
}
char* __cdecl mbsncat_5FD66E(char* a1, char* a2, int a3)
{
    if (a3 != 0)
        while ((a3--) != 0)
            *a1++ = *a2++;
    return a1;
}


// 0x5F8F60 — malloc wrapper forwarding two zero defaults.
MATCH_FUNC(0x5F8F60)
void* __cdecl new_5F8F60(UPTRINT a1)
{
    return sub_5F8EE0((void*)(size_t)a1, 0, 0);
}

// 0x5F90B0 — free wrapper: only calls the deallocator for non-null pointers.
MATCH_FUNC(0x5F90B0)
void __cdecl free_5F90B0(void* p)
{
    if (p != 0)
        sub_5FA280(p);
}

MATCH_FUNC(0x5F9230)
void sub_5F9230()
{
    heapchk_5F9200();
}

// 0x5F9780 — fastcall two-pointer splice: +0x14 link moves to the second
// object's +0x08 slot.
MATCH_FUNC(0x5F9780)
void __fastcall sub_5F9780(int* a1, int* a2)
{
    *(int*)((char*)a2 + 8) = *(int*)((char*)a1 + 0x14);
    *(int*)((char*)a1 + 0x14) = (PTRINT)a2;
}

MATCH_FUNC(0x5FB450)
int M_5FB450()
{
    return 1;
}

MATCH_FUNC(0x5FB460)
void M_5FB460()
{
}

MATCH_FUNC(0x5FBDE7)
int M_5FBDE7()
{
    return 1;
}

MATCH_FUNC(0x5FC430)
int __fastcall sub_5FC430(char* a1, int a2)
{
    if (*(unsigned char*)(a1 + 0x22) & 0x11)
        return 0x10000;
    return sub_5FBCE0(a2);
}

MATCH_FUNC(0x5FC8EB)
void M_5FC8EB()
{
}

MATCH_FUNC(0x5FC8EC)
void Init_5FC8EC()
{
    *(int*)0x661cac = 0x600f6b;
    *(int*)0x661ca8 = 0x6012d6;
    *(int*)0x661cb0 = 0x600fd1;
    *(int*)0x661cb4 = 0x600f11;
    *(int*)0x661cb8 = 0x600fb9;
    *(int*)0x661cbc = 0x6012d6;
}

MATCH_FUNC(0x5FCA3B)
void srand_5FCA3B(unsigned int v)
{
    g_rand_seed_661c14 = v;
}

// 0x5FD518 — cdecl helper call with constant one.
MATCH_FUNC(0x5FD518)
void __cdecl flushall_5FD518()
{
    flsall_5FD521(1);
}

MATCH_FUNC(0x6004B7)
int Get_6004B7()
{
    return g_77279c;
}

MATCH_FUNC(0x6004BD)
int Get_6004BD()
{
    return g_772a1c;
}

MATCH_FUNC(0x600E3D)
void sub_600E3D()
{
    abort_6005A4();
}

MATCH_FUNC(0x600E93)
void sub_600E93()
{
    sub_600DEC();
}

MATCH_FUNC(0x60700F)
int M_60700F()
{
    return 0;
}

#pragma optimize("y", off)
MATCH_FUNC(0x619780)
void __cdecl sub_619780(int a1, int a2, int a3, int a4)
{
    g_774060 = a1;
    g_774068 = a1;
    g_774070 = a2;
    g_774078 = a2;
    g_774064 = a3;
    g_77406c = a3;
    g_774074 = a4;
    g_77407c = a4;
}
#pragma optimize("y", on)

#pragma optimize("s", on)
#pragma optimize("y", off)
MATCH_FUNC(0x619820)
void __cdecl sub_619820(PTRINT a1, PTRINT a2, PTRINT a3, int a4, int a5, int a6, int a7)
{
    PTRINT v;
    v = a1; g_774000 = v;
    v = a2; g_774004 = v;
    v = a3; g_774008 = v;
    v = a5; g_774080 = v;
    v = a7; g_774084 = v;
    v = a4; g_774088 = v;
    v = a6; g_77408c = v;
}
#pragma optimize("y", on)
#pragma optimize("", on)

MATCH_FUNC(0x6198E0)
int M_6198E0()
{
    return g_774040 & 0xFF;
}

#pragma optimize("y", off)
MATCH_FUNC(0x6199C0)
void __cdecl sub_6199C0(PTRINT a1)
{
    g_77401C = a1;
}
#pragma optimize("y", on)
