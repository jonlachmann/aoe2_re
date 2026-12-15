// free_ui — ui-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "ui/C_vt622060.hpp"   // panel base C_vt621F6C + panel_ez C_vt622060
#include "ui/C_pnl_lst.hpp"
#include "ui/S4ACB60.hpp"      // authoritative player owner-link view (4ACB60)
#include "ui/S497D80.hpp"      // authoritative 0xC helper record (497D80/497D90)
#include "ui/Obs_496480.hpp"   // authoritative obstacle-polygon class

MATCH_FUNC(0x48BF10)
int __cdecl sub_48BF10(int a1)
{
    if (!a1)
        return 0;
    if (*(unsigned char*)(a1 + 78) == 80) {
        int cached = *(int*)(a1 + 452);
        if (cached)
            a1 = cached;
    }
    return a1;
}

// 0x4927D0 — fill the 24-float 0x653290 view/screen scale table from the
// three 0x621DDC scale floats (x, y, z), some entries negated. Called once by
// the matched 0x4927C0 forwarder. Each entry reads the source directly (no
// locals) so VC6 interleaves the integer copies with the fchs/fst chain.
extern float g_621ddc[3];   // view scale x, y, z
extern float g_653290[24];  // derived scale table
MATCH_FUNC(0x4927D0)
void sub_4927D0()
{
    g_653290[0] = g_621ddc[0];
    g_653290[1] = g_621ddc[0];
    g_653290[2] = g_621ddc[0];
    g_653290[3] = -g_621ddc[0];
    g_653290[4] = -g_621ddc[0];
    g_653290[5] = -g_621ddc[0];
    g_653290[6] = -g_621ddc[0];
    g_653290[7] = g_621ddc[0];
    g_653290[8] = g_621ddc[1];
    g_653290[9] = g_621ddc[2];
    g_653290[10] = g_621ddc[2];
    g_653290[11] = g_621ddc[1];
    g_653290[12] = g_621ddc[2];
    g_653290[13] = -g_621ddc[1];
    g_653290[14] = g_621ddc[2];
    g_653290[15] = -g_621ddc[1];
    g_653290[16] = -g_621ddc[1];
    g_653290[17] = -g_621ddc[2];
    g_653290[18] = -g_621ddc[2];
    g_653290[19] = -g_621ddc[1];
    g_653290[20] = -g_621ddc[2];
    g_653290[21] = g_621ddc[1];
    g_653290[22] = -g_621ddc[1];
    g_653290[23] = g_621ddc[2];
}

// 0x4927C0 — tail-call forwarder to the global-table init.
MATCH_FUNC(0x4927C0)
void sub_4927C0()
{
    sub_4927D0();
}

class S49F240 {
public:
    char pad_00[0x68];
    void Zero_49F240(int index);
};
MATCH_FUNC(0x49F240)
void S49F240::Zero_49F240(int index)
{
    *(int*)((char*)this + 0x68 + index * 4) = 0;
}

// Batch 20: verified leaf helpers written manually as class methods.
// Direct translations of Source/autopilot/auto_*.c with `self[N]` replaced by
// declared fields at the same byte offsets; arithmetic order preserved.

MATCH_FUNC(0x499BA0)
char __cdecl sub_499BA0(unsigned char* a1)
{
    unsigned char* v1 = a1;
    char result;
    for (result = (char)*a1; result; ++v1) {
        if (result == 95)
            *v1 = 32;
        result = (char)v1[1];
    }
    return result;
}

// 0x4A9630 — line-length helper: sort the two coordinate pairs, derive the
// smaller and larger leg, then table[smaller & 0xff] + (larger-small)*16.
// The original is an inline-asm block (it saves ebx/ecx/edx itself and swaps
// with xchg); the native build keeps the C equivalent.
extern int g_66f64c[];
MATCH_FUNC(0x4A9630)
int __cdecl sub_4A9630(int a1, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    int result;
    __asm {
        push ebx
        push ecx
        push edx
        mov eax, a3
        mov ebx, a4
        mov ecx, a1
        mov edx, a2
        cmp eax, ecx
        jge l1
        xchg eax, ecx
    l1:
        cmp ebx, edx
        jge l2
        xchg ebx, edx
    l2:
        sub eax, ecx
        sub ebx, edx
        cmp eax, ebx
        jl l3
        sub eax, ebx
        xchg ebx, eax
        jmp l4
    l3:
        sub ebx, eax
    l4:
        and eax, 0xff
        shl ebx, 4
        mov eax, g_66f64c[eax*4]
        add eax, ebx
        mov result, eax
        pop edx
        pop ecx
        pop ebx
    }
    return result;
#else
    if (a3 < a1) { int t = a1; a1 = a3; a3 = t; }
    if (a4 < a2) { int t = a2; a2 = a4; a4 = t; }
    int dx = a3 - a1;
    int dy = a4 - a2;
    int smaller = dx < dy ? dx : dy;
    int larger = dx < dy ? dy - dx : dx - dy;
    return ((int*)(0x66f64c))[smaller & 0xff] + (larger << 4);
#endif
}

// 0x4A9F20 — round a byte field up to a multiple of four.
class S4A9F20 {
public:
    char pad_00[20];
    int field_14;                 // +20

    char Round_4A9F20();
};

MATCH_FUNC(0x4A9F20)
char S4A9F20::Round_4A9F20()
{
    return (this->field_14 + 3) & ~3;
}

class S488310 {
public:
    int field_0;
    int field_4;
    int field_8;
    S488310* Init_488310(int a, int b, int c);
};

MATCH_FUNC(0x488310)
S488310* S488310::Init_488310(int a, int b, int c)
{
    field_0 = a;
    field_4 = b;
    field_8 = c;
    return this;
}

#include "ui/C_cluster_49F630.hpp"


#include "ui/S4ACC84.hpp"
#include "ui/C_pnl_btn.hpp"

// sub_48D440 (VA 0x48D440) - member: stores three args at +0xac, +172, +176.
class S48D440 {
public:
    char pad_00[0xac];
    int field_a;
    int field_b;
    int field_c;
    void M_48D440(int a, int b, int c);
};

MATCH_FUNC(0x48D440)
void S48D440::M_48D440(int a, int b, int c)
{
    field_a = a;
    field_b = b;
    field_c = c;
}

#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4 (was carried by the RMS section)
#endif

// Tail-jump forwarders (address order), unclassed ui-region starts.

// 0x492340 — call a free helper and consume one stacked argument.
extern int __stdcall sub_492210();
MATCH_FUNC(0x492340)
int __stdcall sub_492340(int a2)
{
    int result = sub_492210();
    return result;
}

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);
extern void __cdecl sub_5F90B0(void* p);   // overload: pointer callers
extern void __cdecl sub_5F90B0v(int a1);
// Growable int list (0x49AD80 ctor, 0x49ADC0 dtor): +0 data, +4 count,
// +8 capacity, +0xC growth step, +0x10 locked flag.
extern void* __cdecl sub_5F8F60(int size);
class T49AD80List {
public:
    int* data_0;                  // +0x00
    int count_4;                  // +0x04
    int cap_8;                    // +0x08
    int grow_c;                   // +0x0C
    char locked_10;               // +0x10
    int& At(int i) { return data_0[i]; }
    T49AD80List* Init_49AD80(int cap, int grow);
    void Add_49ADD0(int v);
    void Grow_49AE00();
    void Remove_49AE60(int v);
    int Collect_49AEB0(int id, int type, int player, int x0, int y0, int x1, int y1, int cls,
                       class C_vt61CE24** out);
};
MATCH_FUNC(0x49AD80)
T49AD80List* T49AD80List::Init_49AD80(int cap, int grow)
{
    cap_8 = cap;
    grow_c = grow;
    data_0 = (int*)sub_5F8F60(cap * 4);
    count_4 = 0;
    locked_10 = 0;
    return this;
}

class S49ADC0 {
public:
    int field_0;

    void M_49ADC0();
};
MATCH_FUNC(0x49ADC0)
void S49ADC0::M_49ADC0()
{
    sub_5F90B0v(field_0);
}

// 0x49ADD0 — append v, growing first when full.
// WIP: orig forms &data[count] first (lea eax,[edx+ecx*4]) and then loads v
// into ecx; ours stores v through [edx+ecx*4]. Tried a pointer local, an
// int& accessor, data[count++] and a 4-byte struct copy.
WIP_FUNC(0x49ADD0)
void T49AD80List::Add_49ADD0(int v)
{
    if (count_4 == cap_8)
        Grow_49AE00();
    int& slot = data_0[count_4];
    slot = v;
    count_4++;
}

// 0x49AE00 — grow the capacity by the growth step (copy, free the old data).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x49AE00)
void T49AD80List::Grow_49AE00()
{
    int cap = grow_c + cap_8;
    int* p = (int*)sub_5F8F60(cap * 4);
    memcpy(p, data_0, count_4 * 4);
    sub_5F90B0(data_0);
    cap_8 = cap;
    data_0 = p;
}
#pragma function(memcpy)

// 0x49AE60 — remove v (the last entry takes its slot); not while locked.
MATCH_FUNC(0x49AE60)
void T49AD80List::Remove_49AE60(int v)
{
    if (locked_10)
        return;
    for (int i = 0; i < count_4; i++) {
        if (data_0[i] == v) {
            count_4--;
            if (i < count_4)
                data_0[i] = data_0[count_4];
            return;
        }
    }
}

// 0x49AEB0 — 0x49AC80 over this list's entries (unit pointers).
#include "ui/C_cluster_49A240.hpp"   // TCollectMaster
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x49AEB0)
int T49AD80List::Collect_49AEB0(int id, int type, int player, int x0, int y0, int x1, int y1, int cls, C_vt61CE24** out)
{
    int n = 0;
    for (int i = 0; i < count_4; i++) {
        C_vt61CE24* u = (C_vt61CE24*)data_0[i];
        if (player >= 0 && u->state_48 != player)
            continue;
        if (id >= 0 && ((TCollectMaster*)u->field_08)->id_10 != id)
            continue;
        if (id < 0 && type >= 0 && ((TCollectMaster*)u->field_08)->type_16 != type)
            continue;
        if (id < 0 && type < 0 && cls >= 0 && ((TCollectMaster*)u->field_08)->cls_94 != cls)
            continue;
        if (x0 >= 0) {
            int x = (int)u->field_38;
            if (x < x0)
                continue;
            int y = (int)u->field_3C;
            if (y < y0 || x > x1 || y > y1)
                continue;
        }
        if (out)
            out[n] = u;
        n++;
    }
    return n;
}
#endif

// 0x48F980 — tail-call forwarder to 0x48F990.
extern void sub_48F990();
MATCH_FUNC(0x48F980)
void __cdecl sub_48F980()
{
    sub_48F990();
}

// 0x497D90 — call the helper on the nonzero field at +0.
// 0x4B27DF is not a function: the catalog entry is the `if (f8) f8->V53(0,0)`
// tail of the matched 0x4B27C0 (C_pnl_lst.cpp), so it has no entry here.


#include "ui/S498DC0.hpp"
extern "C" __declspec(dllimport) int __stdcall mciSendCommandA(int a1, unsigned int a2, unsigned int a3, int a4);


// 0x499BC0 — *dst = a + b in a fresh calloc'd buffer (zero-terminated by
// the calloc); the old *dst is freed.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
#pragma intrinsic(strlen)
#pragma intrinsic(memcpy)
MATCH_FUNC(0x499BC0)
void __cdecl sub_499BC0(char** dst, char* a, char* b)
{
    int la = strlen(a);
    int lb = strlen(b);
    char* p = (char*)sub_5F8FF0(la + lb + 1, 1);
    memcpy(p, a, la);
    memcpy(p + la, b, lb);
    if (*dst)
        sub_5F90B0(*dst);
    *dst = p;
}
#pragma function(memcpy)
#pragma function(strlen)

// 0x499C40 — replace a heap string: free the existing pointer, then allocate
// strlen(source)+1 and inline-copy the source into it.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
MATCH_FUNC(0x499C40)
#pragma intrinsic(strlen)
#pragma intrinsic(memcpy)
void __cdecl sub_499C40(void** a1, char* a2)
{
    if (*a1)
    {
        sub_5F90B0((int)*a1);
        *a1 = 0;
    }
    if (a2)
    {
        unsigned int n = (unsigned int)strlen(a2) + 1;
        *a1 = sub_5F8FF0(n, 1);
        memcpy(*a1, a2, n);
    }
}
#pragma function(memcpy)
#pragma function(strlen)

// 0x4A2120 — destroy the object a slot pointer holds: call its vtable slot 0
// with the delete flag, then clear the slot. Used on every +0x800-series
// child pointer in the view/screen objects.
class T4A2120Obj {
public:
    virtual void Vt_00(int a1);
};
MATCH_FUNC(0x4A2120)
void __stdcall Destroy_4A2120_4A2120(void** slot)
{
    if (*slot != 0)
    {
        ((T4A2120Obj*)*slot)->Vt_00(1);
        *slot = 0;
    }
}

// 0x49F730 / 0x49F960 (C_cluster_49F630) live in ui/C_cluster_49F630.cpp.

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4


// 0x473BF0 — tear down the singleton at 0x66DB6C: when it is present, hand it
// to the stdcall destructor through the import slot at 0x61C168 and clear the
// global so a second call is a no-op.
extern void (__stdcall *g_61c168)(void* a1);
extern int g_66db6c;
MATCH_FUNC(0x473BF0)
void sub_473BF0()
{
    if (g_66db6c != 0)
    {
        g_61c168((void*)g_66db6c);
        g_66db6c = 0;
    }
}


// 0x473AE0 — LoadStringA-backed string fetch through the shared 0x66DB6C
// buffer (grown to max(2*len, 0x1060) via GlobalFree/GlobalAlloc), copy into
// the destination, terminate, and DBCS-scan: truncate a dangling lead byte and
// return the scanned length. Matched once the Win32 calls were dllimport (VC6
// caches SetLastError in edi, then reuses edi for IsDBCSLeadByte).
extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int, unsigned long);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void*);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(int, unsigned int, char*, int);
extern "C" __declspec(dllimport) int __stdcall IsDBCSLeadByte(unsigned char);

#pragma intrinsic(memcpy)
MATCH_FUNC(0x473AE0)
int __stdcall sub_473AE0(int a1, int a2, char* a3, int a4)
{
    SetLastError(8);
    if (a4 <= 0 || a3 == 0)
        return 0;
    *a3 = 0;
    int want = a4 * 2;
    if (want > *(int*)ADDR(0x66db70))
    {
        if (g_66db6c != 0)
        {
            GlobalFree((void*)g_66db6c);
            g_66db6c = 0;
        }
        if (want < 0x1060)
            want = 0x1060;
        *(int*)ADDR(0x66db70) = want;
        g_66db6c = (int)GlobalAlloc(0x40, want);
        if (g_66db6c == 0)
            return 0;
    }
    SetLastError(0);
    if (LoadStringA(a1, a2, (char*)g_66db6c, a4) == 0)
    {
        SetLastError(GetLastError());
        return 0;
    }
    memcpy(a3, (char*)g_66db6c, a4);
    a3[a4 - 1] = 0;
    char* p = a3;
    while (*p)
    {
        if (IsDBCSLeadByte(*p))
        {
            if (p[1] == 0)
            {
                *p = 0;
                break;
            }
            p++;
        }
        p++;
    }
    SetLastError(0);
    return p - a3;
}
#pragma function(memcpy)

#include "sim/C_cluster_520CE0.hpp"

#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_pic.hpp"


// 0x4D6D40 / 0x4D6E50 — the incremental form of the timed palette fade
// 0x422FF0: 0x4D6D40 latches the arguments in globals and snapshots the start
// palette, 0x4D6E50 blends one frame (returns 1 once it clamped to 100 / 0).
#include "game/PalEntry422FF0.hpp"
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
class S4D6D40Area {
public:
    void CopyPalette_461C70(PalEntry422FF0* dest);
    void SetPalette_461CA0(PalEntry422FF0* pal);
};
extern void __cdecl Blend_422E20(PalEntry422FF0* from, PalEntry422FF0* out, int target,
                                 int percent, int a5, int a6);
extern PalEntry422FF0 g_740260[256];  // start palette
extern PalEntry422FF0 g_73fe60[256];  // blended palette
extern char g_740660;                 // fade in
extern int g_740664;                  // target colour
extern float g_73fe58;                // duration (s)
extern int g_73fe4c;                  // kept entry 1
extern int g_73fe48;                  // kept entry 2
extern S4D6D40Area* g_740668;         // draw area
extern int g_73fe5c;                  // start time
extern float g_73fe54;                // duration squared
extern int g_73fe50;                  // percent

MATCH_FUNC(0x4D6D40)
void __cdecl FadeStart_4D6D40(S4D6D40Area* area, int target, float duration, char fade_in,
                              PalEntry422FF0* src, int a5, int a6)
{
    int i;

    g_740668 = area;
    g_740664 = target;
    g_73fe58 = duration;
    g_740660 = fade_in;
    g_73fe4c = a5;
    g_73fe48 = a6;
    for (i = 0; i < 256; i++)
    {
        g_740260[i].r = 0;
        g_73fe60[i].r = 0;
        g_740260[i].b = 0;
        g_73fe60[i].b = 0;
        g_740260[i].g = 0;
        g_73fe60[i].g = 0;
        g_740260[i].f = 0;
        g_73fe60[i].f = 0;
    }
    if (src == 0)
    {
        area->CopyPalette_461C70(g_740260);
    }
    else
    {
        for (i = 0; i < 256; i++)
        {
            g_740260[i].r = src[i].r;
            g_740260[i].b = src[i].b;
            g_740260[i].g = src[i].g;
            g_740260[i].f = src[i].f;
        }
    }
    g_73fe5c = timeGetTime();
    g_73fe54 = g_73fe58 * g_73fe58;
    g_73fe50 = g_740660 == 1 ? 0 : 100;
}

MATCH_FUNC(0x4D6E50)
int __cdecl FadeStep_4D6E50()
{
    unsigned char done = 0;
    float t;

    if (g_740660 == 1)
    {
        t = (float)(int)(timeGetTime() - g_73fe5c) * 0.001f;
        if (g_73fe58 <= 0.0 || t > g_73fe58 || t < 0.0f ||
            (g_73fe50 = (int)(t * t / g_73fe54 * 100.0f)) >= 100)
        {
            g_73fe50 = 100;
            done = 1;
        }
    }
    else
    {
        t = g_73fe58 - (float)(int)(timeGetTime() - g_73fe5c) * 0.001f;
        if (g_73fe58 <= 0.0 || t > g_73fe58 || t < 0.0f ||
            (g_73fe50 = (int)(t * t / g_73fe54 * 100.0f)) <= 0)
        {
            g_73fe50 = 0;
            done = 1;
        }
    }
    Blend_422E20(g_740260, g_73fe60, g_740664, g_73fe50, g_73fe4c, g_73fe48);
    g_740668->SetPalette_461CA0(g_73fe60);
    return done;
}
#endif

// 0x4D6FC0 — the text / shadow colour pair of colour selector `v` (white
// otherwise).
MATCH_FUNC(0x4D6FC0)
extern "C" void __cdecl sub_4D6FC0(int v, int* color, int* shade)
{
    switch (v)
    {
    case 0:
        *color = 0xff0000;
        *shade = 0;
        return;
    case 1:
        *color = 0xff;
        *shade = 0;
        return;
    case 2:
        *color = 0xff00;
        *shade = 0;
        return;
    case 3:
        *color = 0xffff;
        *shade = 0;
        return;
    case 4:
        *color = 0xffff00;
        *shade = 0;
        return;
    case 5:
        *color = 0xff00ff;
        *shade = 0;
        return;
    case 6:
        *color = 0xdfdfdf;
        *shade = 0;
        return;
    case 7:
        *color = 0x182ff;
        *shade = 0;
        return;
    }
    *color = 0xffffff;
    *shade = 0;
}
