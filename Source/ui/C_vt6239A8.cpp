// C_vt6239A8 — bodies + codegen helpers; the class lives in the authoritative
// header C_vt6239A8.hpp.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_vt6239A8.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);
extern int g_73fe44;                                       // RmsParser log handle
extern void __cdecl sub_4378C0_2(int, const char*);         // empty debug log

// Object read by 4C82B0/4C8E20: the +0x68 category/reference dword (S4C82Arg
// is in the authoritative header).

// 0x4C5540 — vtable-0x6239A8 constructor. Shadow base carries the 0x38-byte
// grid prefix and an out-of-line non-virtual dtor (EH frame). Base ctor runs
// with (0,0,0); then the 0x6239A8 vptr, +0x13C = arg2, the +0x38 buffer gets
// the arg1 string (byte 0 first when arg1 is null), and the large zero tail.
class B6239A8 {
public:
    void* vtbl_00;               // +0x00
    char pad_04[0x38 - 4];
    B6239A8(int a1, int a2, char a3);
    ~B6239A8();
};
class C_vt6239A8_4C5540 : public B6239A8 {
public:
    char buf_38[0x104];          // +0x38..+0x13C string buffer
    int field_13c;               // +0x13C
    int pad_140;
    int field_144;               // +0x144
    int field_148;               // +0x148
    int field_14c;               // +0x14C
    int field_150;               // +0x150
    int field_154;               // +0x154
    int field_158;               // +0x158
    char pad_15c[0x2884c - 0x15c];
    unsigned char b_2884c;       // +0x2884C
    unsigned char b_2884d;       // +0x2884D
    unsigned char b_2884e;       // +0x2884E
    unsigned char b_2884f;       // +0x2884F
    unsigned char b_28850;       // +0x28850
    int field_28854;             // +0x28854
    int field_28858;             // +0x28858
    int field_2885c;             // +0x2885C
    int field_28860;             // +0x28860
    int field_28864;             // +0x28864
    int field_28868;             // +0x28868
    char pad_2886c[0x289f8 - 0x2886c];
    int field_289f8;             // +0x289F8
    char pad_289fc[0x2ef8c - 0x289fc];
    int field_2ef8c;             // +0x2EF8C
    unsigned char b_2ef90;       // +0x2EF90
    C_vt6239A8_4C5540(char* s, int v);
};

// 0x4C5640 — class destructor (vtable 0x6239A8): release the RMS command tree
// rooted at +0x28854 through the member-shaped recursive free 4C78B0 (takes
// the field's address), then the automatic base dtor 4BF2A0. Helper name
// carries the address suffix; the shadow base gives the vptr store + EH frame.
class SdBase5640 {
public:
    virtual void Vt_00();
    ~SdBase5640();
    char pad_04[0x28854 - 4];
};
struct RmsCmd9A8;
class C_vt6239A8_4C5640 : public SdBase5640 {
public:
    RmsCmd9A8* root_28854;        // +0x28854
    ~C_vt6239A8_4C5640();
    void sub_4C78B0(RmsCmd9A8** pp);
};
class Sd4C5620 {
public:
    Sd4C5620* D_4C5620(int flags);
};

#pragma intrinsic(strcpy)
MATCH_FUNC(0x4C5540)
C_vt6239A8_4C5540::C_vt6239A8_4C5540(char* s, int v)
    : B6239A8(0, 0, 0)
{
    vtbl_00 = (void*)0x6239a8;
    field_13c = v;
    buf_38[0] = 0;
    if (s != 0)
        strcpy(buf_38, s);
    field_144 = 0;
    field_2885c = -1;
    field_2ef8c = -1;
    field_148 = 0;
    field_14c = 0;
    field_150 = 0;
    field_154 = 0;
    field_158 = 0;
    b_2884c = 0;
    b_2884d = 0;
    b_2884e = 0;
    b_2884f = 0;
    b_28850 = 0;
    field_28854 = 0;
    field_28858 = 0;
    field_28860 = 0;
    field_28864 = 0;
    field_289f8 = 0;
    field_28868 = 2;
    b_2ef90 = 0;
}
#pragma function(strcpy)

MATCH_FUNC(0x4C5620)
Sd4C5620* Sd4C5620::D_4C5620(int flags)
{
    ((C_vt6239A8_4C5640*)this)->~C_vt6239A8_4C5640();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4C5640)
C_vt6239A8_4C5640::~C_vt6239A8_4C5640()
{
    if (root_28854 != 0)
        sub_4C78B0(&root_28854);
}

// 0x4C5A50 — zero the six large parser-state blocks (0x15C/0x10DC/0x23C34/
// 0x25370/0x26F50/0x27414) through intrinsic memset (rep stosd), then set the
// +0x26F50 pair/list defaults {3,9,5,0x24,2,2,9}.
#pragma intrinsic(memset)
MATCH_FUNC(0x4C5A50)
void C_vt6239A8::Init_4C5A50()
{
    char* b = (char*)this;
    memset(b + 0x15c, 0, 0xf80);
    memset(b + 0x10dc, 0, 0x22b58);
    memset(b + 0x23c34, 0, 0x173c);
    memset(b + 0x25370, 0, 0x1be0);
    int* p = (int*)(b + 0x26f50);
    memset(p, 0, 0x4c4);
    memset(b + 0x27414, 0, 0x1438);
    p[0] = 3;
    *(int*)(b + 0x26f54) = 9;
    *(int*)(b + 0x26f5c) = 9;
    *(int*)(b + 0x26f58) = 5;
    *(int*)(b + 0x26f60) = 0x24;
    *(int*)(b + 0x26f68) = 2;
    *(int*)(b + 0x26f64) = 2;
}
#pragma function(memset)

// 0x4C82B0 — accept only a +0x68 value in 0xC..0x10, else report through the
// empty 0x4378C0 logger; always returns 1.
// 0x4C8E20 — switch on (arg->+0x68) - 0x23 to copy the +0x2F7DC dword into
// the +0x26F50 default pairs; values outside 0..6 log through 0x4378C0.
MATCH_FUNC(0x4C8E20)
char C_vt6239A8::M_4C8E20(S4C82Arg* a1)
{
    int v = a1->field_68 + -0x23;
    int* b = (int*)((char*)this + 0x2f7dc);
    switch (v)
    {
    case 0: *(int*)((char*)this + 0x26f50) = b[0]; return 1;
    case 1: *(int*)((char*)this + 0x26f54) = b[0]; return 1;
    case 2: *(int*)((char*)this + 0x26f58) = b[0]; return 1;
    case 3: *(int*)((char*)this + 0x26f5c) = b[0]; return 1;
    case 4: *(int*)((char*)this + 0x26f60) = b[0]; return 1;
    case 5: *(int*)((char*)this + 0x26f68) = b[0]; return 1;
    case 6: *(int*)((char*)this + 0x26f64) = b[0]; return 1;
    default:
        sub_4378C0_2(g_73fe44, (const char*)0x653d04);
        return 1;
    }
}

MATCH_FUNC(0x4C82B0)
char C_vt6239A8::M_4C82B0(S4C82Arg* a1)
{
    int v = a1->field_68;
    if (v < 0xc || v > 0x10)
        sub_4378C0_2(g_73fe44, (const char*)0x653d04);
    return 1;
}

// 0x4C8A60 — fill the 52-byte record +0x27414 and the +0x26924/+0x26928 pair
// for index a1. WIP: the +0x2742C byte store and the first index lea are
// hoisted above the +0x27440/+0x27430 stores (original puts them after), and
// the f18 reload then lands in edx instead of ebx; permute found no variant.
WIP_FUNC(0x4C8A60)
void C_vt6239A8::M_4C8A60(int a1, int a2)
{
    char* blk = (char*)this + a1 * 16;
    *(int*)(blk + 0x26928) = a2;
    if (a2 > 0)
        *(int*)(blk + 0x26924) = 1;
    else
        *(int*)(blk + 0x26924) = 0;
    *(int*)((char*)this + 0x26f4c) = a1 + 1;
    char* rec = (char*)this + a1 * 52;
    *(int*)(rec + 0x27434) = 0;
    *(int*)(rec + 0x27438) = 0;
    *(int*)(rec + 0x2743c) = *(int*)((char*)this + 0x14);
    *(int*)(rec + 0x27440) = *(int*)((char*)this + 0x18);
    *(int*)(rec + 0x27430) = 8;
    *(char*)(rec + 0x2742c) = (char)a2;
    int j = a1 + a1 * 2 + 0x243f;
    *(int*)(rec + 0x27428) = 0;
    int k = a1 + j * 4 + 0xc15;
    *(char*)((char*)this + k * 4) = 0x14;
    *(int*)(rec + 0x27424) = 3;
    int v = -1;
    *(int*)(rec + 0x2741c) = v;
    *(int*)(rec + 0x27420) = v;
    *(int*)(rec + 0x27414) = *(int*)((char*)this + 0x18) * *(int*)((char*)this + 0x14);
    *(int*)((char*)this + a1 * 4 + 0x2f2c0) = v;
}

// 0x4C8B20 — row-table record fill/update. On the first call (state +0x28864
// zero) category 0x2b takes the next free row from +0x24D38 and seeds the
// 0x3C-byte record fields (+0x23C34 row base) plus the +0x2F450 byte and the
// +0xD02 row's first dword; afterwards a sparse switch on the category fills
// one record field, the byte or the +0xD02 dword from the +0x2F97C/+0x2F7DC/
// +0x2F7E0 values; invalid category/negative row log and return.
// WIP: logic/offsets/switch decode; diff is only the original's constant-return
// register and address-scale SIB: original pushes ebx and keeps `ok=1` in ebx
// (`mov al,bl` at every arm, stores `ebx` into the 1-valued fields), reads the
// arg at [esp+0xc] and scales idx via `lea esi,[idx*5]; lea eax,[idx+esi*2]`;
// ours folds `1` (mov al,1) and `lea eax,[eax+eax*2]; lea eax,[eax+eax*4]`.
// Tried an `int ok=1` local (still folded), `(char)ok`, literal paths; same.
WIP_FUNC(0x4C8B20)
char C_vt6239A8::M_4C8B20(S4C82Arg* a1)
{
    int ok = 1;
    if (field_28864 == 0)
    {
        if (a1->field_68 != 0x2b)
            return ok;
        int row = *(int*)((char*)this + 0x24d38);
        *(int*)((char*)this + 0x2f44c) = row;
        *(int*)((char*)this + 0x24d38) = row + 1;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 8) =
            *(int*)(*(int*)((char*)this + 0x2f97c) + 0x68);
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c) =
            *(int*)((char*)this + 0x14);
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0xc) = ok;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x10) = 0;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x18) = 0x14;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x1c) = 0;
        *(char*)((char*)this + *(int*)((char*)this + 0x2f44c) + 0x2f450) = 0;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x20) = 0;
        *(int*)((char*)this + (*(int*)((char*)this + 0x2f44c) + 0xd02) * 0x3c) = 0xff;
        *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x28) = 0;
        return ok;
    }
    if (*(int*)((char*)this + 0x2f44c) < 0)
        sub_4378C0_2(g_73fe44, (const char*)0x653e28);
    else
    {
        switch (a1->field_68)
        {
        case 0x13:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x14) =
                *(int*)(*(int*)((char*)this + 0x2f97c) + 0x68);
            break;
        case 0x12:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c) =
                -*(int*)((char*)this + 0x2f7dc);
            break;
        case 0x4a:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c) =
                *(int*)((char*)this + 0x2f7dc);
            break;
        case 0x2d:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0xc) =
                *(int*)((char*)this + 0x2f7dc);
            break;
        case 0x2e:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x10) =
                *(int*)((char*)this + 0x2f7dc);
            break;
        case 0x49:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x18) =
                *(int*)((char*)this + 0x2f7dc);
            break;
        case 0x4d:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x1c) = ok;
            break;
        case 0x4b:
            *(char*)((char*)this + *(int*)((char*)this + 0x2f44c) + 0x2f450) = 2;
            break;
        case 0x4c:
            *(char*)((char*)this + *(int*)((char*)this + 0x2f44c) + 0x2f450) = (char)ok;
            break;
        case 0x58:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x20) =
                *(int*)((char*)this + 0x2f7dc);
            *(int*)((char*)this + (*(int*)((char*)this + 0x2f44c) + 0xd02) * 0x3c) =
                *(int*)((char*)this + 0x2f7e0);
            break;
        case 0x59:
            *(int*)((char*)((char*)this + 0x23c34) + *(int*)((char*)this + 0x2f44c) * 0x3c + 0x28) = ok;
            break;
        default:
            sub_4378C0_2(g_73fe44, (const char*)0x653d04);
            break;
        }
    }
    return ok;
}

// 0x4C94B0 — register one terrain-row sample: on the first call (state
// +0x28864 zero) take the next free row from +0x23C30, seed 40 entries of
// four tables with 1.0f/1/0/-1 and record the category at +0x2F650[row];
// afterwards switch on (category - 0x52) to fill one table from the
// +0x2F97C command pair or the +0x2F7E0/+0x2F7E4 value pair.
// WIP: logic exact; 544 vs 524 bytes is register-allocation/scheduling — the
// original keeps i in eax and -1 in edi (or edi,-1), ours keeps i in edx and
// folds -1/-1 immediates with 1 hoisted in eax; final row store reload order
// also differs. permute.py 6 rounds/60 variants kept 71 diff lines.
WIP_FUNC(0x4C94B0)
char C_vt6239A8::M_4C94B0(S4C82Arg* a1)
{
    if (field_28864 == 0)
    {
        if (a1->field_68 < 0x3f || a1->field_68 > 0x42)
        {
            sub_4378C0_2(g_73fe44, (const char*)0x653d04);
            return 1;
        }
        int row = *(int*)((char*)this + 0x23c30);
        *(int*)((char*)this + 0x2f64c) = row;
        *(int*)((char*)this + 0x23c30) = row + 1;
        int i;
        int neg = -1;
        for (i = 0; i < 0x28; i++)
        {
            *(int*)((char*)this + 0x15d8 +
                (*(int*)((char*)this + 0x2f64c) * 359 + i) * 4) = 0x3f800000;
            *(int*)((char*)this + 0x13f8 +
                (*(int*)((char*)this + 0x2f64c) * 359 + i) * 4) = 1;
            *(int*)((char*)this + 0x1498 +
                (*(int*)((char*)this + 0x2f64c) * 359 + i) * 4) = 0;
            *(int*)((char*)this + 0x1538 +
                (*(int*)((char*)this + 0x2f64c) * 359 + i) * 4) = neg;
        }
        *(int*)((char*)this + 0x2f650 +
            *(int*)((char*)this + 0x2f64c) * 4) = a1->field_68;
        return 1;
    }

    int row = *(int*)((char*)this + 0x2f64c);
    if (row < 0)
    {
        sub_4378C0_2(g_73fe44, (const char*)0x653e28);
        return 1;
    }
    switch (a1->field_68 - 0x52)
    {
    case 0:
    {
        int j;
        for (j = 0; j < 0x28; j++)
        {
            *(int*)((char*)this + 0x1538 +
                (*(int*)((char*)this + 0x2f64c) * 359 + j) * 4) =
                ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68;
        }
        return 1;
    }
    case 1:
        *(int*)((char*)this + 0x1538 +
            (row * 359 +
             ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68) * 4) =
            ((S4C82Arg*)*(void**)((char*)this + 0x2f980))->field_68;
        return 1;
    case 2:
        *(float*)((char*)this + 0x15d8 +
            (row * 359 +
             ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68) * 4) =
            (float)*(int*)((char*)this + 0x2f7e0);
        return 1;
    case 3:
        *(int*)((char*)this + 0x13f8 +
            (row * 359 +
             ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68) * 4) =
            *(int*)((char*)this + 0x2f7e0);
        *(int*)((char*)this + 0x1498 +
            (*(int*)((char*)this + 0x2f64c) * 359 +
             ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68) * 4) =
            *(int*)((char*)this + 0x2f7e4);
        break;
    default:
        break;
    }
    return 1;
}

// 0x4C96D0 — map the +0xAA4..+0x2F4B8 row window onto the 0x18-byte six-int
// row records at +0x15C (+0x15C/+0x160/+0x164/+0x168/+0x16C/+0x170) and the
// +0x2F4BC flag array. First call (state +0x28864 zero) requires category 0x50,
// then seeds each row's columns; later calls switch on (category - 0x13):
// 0 fills +0x170 from the +0x2F97C command, 26/55/62 fill the
// +0x164/+0x15C/+0x168 columns from +0x2F7DC, 56/57 set the flags to 1/2,
// all other values log 0x653D04.
// WIP: logic/tables/arms exact; 688 vs 592 bytes is register rotation — zero
// path matches except the +0x2F4B4 re-read is ebx ours vs ebp original; the
// nonzero guard keeps start/end in eax/esi ours vs esi/edx original, so each
// arm's counter/base pair rotates (counter edx/base eax ours vs eax/edx orig).
// Tried shared vs per-arm counters and member-bound loops; no change.
WIP_FUNC(0x4C96D0)
char C_vt6239A8::M_4C96D0(S4C82Arg* a1)
{
    if (field_28864 == 0)
    {
        if (a1->field_68 != 0x50)
            return 1;
        int i = *(int*)((char*)this + 0xaa4);
        int end = *(int*)((char*)this + 0x2f7dc) + i;
        *(int*)((char*)this + 0x2f4b4) = i;
        *(int*)((char*)this + 0xaa4) = end;
        *(int*)((char*)this + 0x2f4b8) = end;
        if (i >= end)
            return 1;
        for (; i < *(int*)((char*)this + 0x2f4b8); i++)
        {
            *(int*)((char*)this + i * 0x18 + 0x15c) = *(int*)((char*)this + 0x14);
            int d = i - *(int*)((char*)this + 0x2f4b4) + 1;
            *(int*)((char*)this + i * 0x18 + 0x160) = d;
            if (d > 7)
                *(int*)((char*)this + i * 0x18 + 0x160) = 7;
            *(int*)((char*)this + i * 0x18 + 0x164) = 1;
            int e = i == *(int*)((char*)this + 0x2f4b4);
            *(int*)((char*)this + i * 0x18 + 0x168) = e + 1;
            *(int*)((char*)this + i * 0x18 + 0x16c) = i - *(int*)((char*)this + 0x2f4b4);
            *(int*)((char*)this + i * 4 + 0x2f4bc) = 0;
        }
        return 1;
    }

    int start = *(int*)((char*)this + 0x2f4b4);
    int end = *(int*)((char*)this + 0x2f4b8);
    if (start < 0 || end < 0)
    {
        sub_4378C0_2(g_73fe44, (const char*)0x653e28);
        return 1;
    }
    switch (a1->field_68 - 0x13)
    {
    case 0:
    {
        int j;
        for (j = start; j < *(int*)((char*)this + 0x2f4b8); j++)
            *(int*)((char*)this + j * 0x18 + 0x170) =
                ((S4C82Arg*)*(void**)((char*)this + 0x2f97c))->field_68;
        return 1;
    }
    case 26:
    {
        int j;
        for (j = start; j < *(int*)((char*)this + 0x2f4b8); j++)
            *(int*)((char*)this + j * 0x18 + 0x164) =
                *(int*)((char*)this + 0x2f7dc);
        return 1;
    }
    case 55:
    {
        int j;
        for (j = start; j < *(int*)((char*)this + 0x2f4b8); j++)
            *(int*)((char*)this + j * 0x18 + 0x15c) =
                *(int*)((char*)this + 0x2f7dc);
        return 1;
    }
    case 56:
    {
        int j;
        for (j = start; j < *(int*)((char*)this + 0x2f4b8); j++)
            *(int*)((char*)this + j * 4 + 0x2f4bc) = 1;
        return 1;
    }
    case 57:
    {
        int j;
        for (j = start; j < *(int*)((char*)this + 0x2f4b8); j++)
            *(int*)((char*)this + j * 4 + 0x2f4bc) = 2;
        return 1;
    }
    case 62:
    {
        if (*(int*)((char*)this + 0x2f7dc) > 0)
        {
            int j;
            for (j = start + 1; j < *(int*)((char*)this + 0x2f4b8); j++)
                *(int*)((char*)this + j * 0x18 + 0x168) =
                    *(int*)((char*)this + 0x2f7dc);
        }
        return 1;
    }
    default:
        sub_4378C0_2(g_73fe44, (const char*)0x653d04);
        return 1;
    }
}
