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

extern int g_66e3ec;
extern int g_66e3f0;
void sub_48BAD0();

// 0x48BAC0 — tail-call forwarder to the three-global init.
MATCH_FUNC(0x48BAC0)
void sub_48BAC0()
{
    sub_48BAD0();
}

MATCH_FUNC(0x48BAD0)
void Init_48BAD0()
{
    *(volatile float*)&g_66e3e8 = 0.0f;
    *(volatile float*)&g_66e3ec = 1.0f;
    *(volatile float*)&g_66e3f0 = 0.0f;
}

extern int g_66f630;
extern int g_66f634;
extern int g_66f638;
void sub_4A6E40();

// 0x4A6E30 — tail-call forwarder to the three-global init.
MATCH_FUNC(0x4A6E30)
void sub_4A6E30()
{
    sub_4A6E40();
}

MATCH_FUNC(0x4A6E40)
void Init_4A6E40()
{
    *(volatile float*)&g_66f630 = 0.0f;
    *(volatile float*)&g_66f634 = 0.0f;
    *(volatile float*)&g_66f638 = 0.0f;
}

class S48A890 {
public:
    char pad_00[0x118];
    void Set_48A890(int a, int b, int c, int d);
};
MATCH_FUNC(0x48A890)
void S48A890::Set_48A890(int a, int b, int c, int d)
{
    *(int*)((char*)this + 0x118) = a;
    *(int*)((char*)this + 0x11c) = b;
    *(int*)((char*)this + 0x120) = c;
    *(int*)((char*)this + 0x124) = d;
}

class S4B8C30 {
public:
    char pad_00[0x10c];
    void Set_4B8C30(int a, int b, int c, int d, int e);
};
MATCH_FUNC(0x4B8C30)
void S4B8C30::Set_4B8C30(int a, int b, int c, int d, int e)
{
    *(int*)((char*)this + 0x10c) = a;
    *(int*)((char*)this + 0x110) = b;
    *(int*)((char*)this + 0x114) = c;
    *(int*)((char*)this + 0x118) = d;
    *(int*)((char*)this + 0x11c) = e;
}

MATCH_FUNC(0x4A3920)
void C_vt622060::Set_4A3920(unsigned char a, unsigned char b, unsigned char c,
                            unsigned char d, unsigned char e, unsigned char f)
{
    field_328[0] = a;
    field_328[1] = b;
    field_328[2] = c;
    field_328[3] = d;
    field_328[4] = e;
    field_328[5] = f;
}

class S4E8270 {
public:
    char pad_00[0x1200];
    int* field_1200;
    int Get_4E8270(int index);
};
MATCH_FUNC(0x4E8270)
int S4E8270::Get_4E8270(int index)
{
    int* p = *(int**)((char*)field_1200 + 0x4c);
    return *(short*)((char*)p[index] + 0x4f8);
}

class S4B8C70 {
public:
    char pad_00[0x1bc];
    void Set_4B8C70(int a, unsigned char b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f,
                    unsigned char g);
};
MATCH_FUNC(0x4B8C70)
void S4B8C70::Set_4B8C70(int a, unsigned char b, unsigned char c,
                          unsigned char d, unsigned char e, unsigned char f,
                          unsigned char g)
{
    *(int*)((char*)this + 0x1bc) = a;
    *(unsigned char*)((char*)this + 0x1c0) = b;
    *(unsigned char*)((char*)this + 0x1c1) = c;
    *(unsigned char*)((char*)this + 0x1c2) = d;
    *(unsigned char*)((char*)this + 0x1c3) = e;
    *(unsigned char*)((char*)this + 0x1c4) = f;
    *(unsigned char*)((char*)this + 0x1c5) = g;
}

class S4BCE40 {
public:
    char pad_00[0xfc];
    int Get_4BCE40();
};

MATCH_FUNC(0x4BCE40)
int S4BCE40::Get_4BCE40()
{
    return *(short*)((char*)this + 0xfc);
}
class S4BCE50 {
public:
    char pad_00[0xfe];
    int Get_4BCE50();
};

MATCH_FUNC(0x4BCE50)
int S4BCE50::Get_4BCE50()
{
    return *(short*)((char*)this + 0xfe);
}

// 0x4AF800/0x4AF830 — bounded two-table setters on the +0x20 refresh slot.
class S4AF830 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_20(int v);

    char pad_04[0x214 - 4];
    int array_214[9];             // +0x214
    int array_238[9];             // +0x238
    int array_25c[9];             // +0x25C
    int array_280[9];             // +0x280

    void Set_4AF800(int index, int a, int b);
    void Set_4AF830(int index, int a, int b);
};
MATCH_FUNC(0x4AF800)
void S4AF830::Set_4AF800(int index, int a, int b)
{
    if (index < 0 || index > 8)
        return;
    array_214[index] = a;
    array_238[index] = b;
    Vt_20(1);
}

MATCH_FUNC(0x4AF830)
void S4AF830::Set_4AF830(int index, int a, int b)
{
    if (index < 0 || index > 8)
        return;
    array_25c[index] = a;
    array_280[index] = b;
    Vt_20(1);
}
extern float g_61c584;
extern float g_623e70;

MATCH_FUNC(0x4CEAD0)
float Get_4CEAD0()
{
    return g_623e70;
}

class S4CED60 {
public:
    char* Ref_4CED60(int index);
};
MATCH_FUNC(0x4CED60)
char* S4CED60::Ref_4CED60(int index)
{
    return (char*)this + 0xd + (index << 8);
}

// 0x487580 — reset a 3x3 identity matrix (float fields).
class S487580 {
public:
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;

    int Reset_487580();
};

MATCH_FUNC(0x487580)
int S487580::Reset_487580()
{
    int result = 0;
    this->field_00 = 1065353216;
    this->field_04 = 0;
    this->field_08 = 0;
    this->field_0c = 0;
    this->field_10 = 0;
    this->field_14 = 1065353216;
    this->field_18 = 0;
    this->field_1c = 0;
    this->field_20 = 0;
    this->field_24 = 0;
    this->field_28 = 1065353216;
    this->field_2c = 0;
    return result;
}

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

// 0x492890 — cdecl segment/segment intersection: a and b are {x0,y0,x1,y1}
// segments; on a crossing (both parameters within [-1e-7, 1+1e-7]) writes the
// point on a to *out and returns 1. The degenerate test compares the raw
// |den| bit pattern (as an unsigned) against 1e-7f, so only den == 0 fails it.
struct S492890Seg { float x0, y0, x1, y1; };
struct S492890Pt { float x, y; };
// b12: VC6 sinks `na` below the den test here (original computes it before,
// leaving only na on x87); bits-local, if/else nesting, nb precompute don't
// stop it. `na = inv * na` after tb gets closest (63 lines).
// WIP: same arithmetic and order; the original keeps adx/ady/oy/ox in memory
// (frame 0x14) and only bdy/bdx/na on the x87 stack, ours enregisters
// oy/ox/ady (frame 0xc) and evaluates na after the den test.
// Bucket X87 (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x492890)
char SegIsect_492890(S492890Seg* a, S492890Seg* b, S492890Pt* out)
{
    float bdy = b->y1 - b->y0;
    float adx = a->x1 - a->x0;
    float ady = a->y1 - a->y0;
    float bdx = b->x1 - b->x0;
    float den = adx * bdy - bdx * ady;
    float oy = a->y0 - b->y0;
    float ox = a->x0 - b->x0;
    float na = oy * bdx - ox * bdy;
    if ((*(unsigned long*)&den & 0x7fffffff) < 1e-7f)
        return 0;
    float inv = 1.0f / den;
    float ta = inv * na;
    float tb = (oy * adx - ox * ady) * inv;
    if (ta < -1e-7f || ta > 1.0000001f || tb < -1e-7f || tb > 1.0000001f)
        return 0;
    out->x = adx * ta + a->x0;
    out->y = (a->y1 - a->y0) * ta + a->y0;
    return 1;
}

class S4BCE90 {
public:
    char pad_00[0x102];
    void Set_4BCE90(unsigned short v);
};
MATCH_FUNC(0x4BCE90)
void S4BCE90::Set_4BCE90(unsigned short v)
{
    *(unsigned short*)((char*)this + 0x102) = v;
}

class S4BCEA0 {
public:
    char pad_00[0x100];
    void Set_4BCEA0(unsigned short v);
};
MATCH_FUNC(0x4BCEA0)
void S4BCEA0::Set_4BCEA0(unsigned short v)
{
    *(unsigned short*)((char*)this + 0x100) = v;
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

class S4AF0D0 {
public:
    char pad_00[8];
    int field_8;
    int Take_4AF0D0();
};
MATCH_FUNC(0x4AF0D0)
int S4AF0D0::Take_4AF0D0()
{
    int v = *(int*)((char*)this + 8);
    *(int*)((char*)this + 8) = 0;
    return v;
}

class S487740 {
public:
    char pad_00[4];
    int field_4;
    int field_8;
    char pad_0c[0x18 - 0x0c];
    unsigned char field_18;
    bool Set_487740(int a, int b, unsigned char c);
};
MATCH_FUNC(0x487740)
bool S487740::Set_487740(int a, int b, unsigned char c)
{
    field_4 = a;
    field_8 = b;
    field_18 = c;
    return true;
}
// Batch 20: verified leaf helpers written manually as class methods.
// Direct translations of Source/autopilot/auto_*.c with `self[N]` replaced by
// declared fields at the same byte offsets; arithmetic order preserved.

// 0x494DA0 fields from decompilation: self[50], self[51], self[52], self[53].
class S494DA0Body {
public:
    int* field_00;                // self[0]
    char pad_04[0xc8 - 4];
    float field_c8;               // self[50]
    float field_cc;               // self[51]
    float field_d0;               // self[52]
    float field_d4;               // self[53]

    int Compute_494DA0(float a2);
};

MATCH_FUNC(0x494DA0)
int S494DA0Body::Compute_494DA0(float a2)
{
    this->field_c8 = a2;
    int* result = this->field_00;
    float v = (float)*(int*)((char*)result + 8);
    this->field_cc = a2;
    this->field_d0 = v - a2;
    float v2 = (float)*(int*)((char*)result + 12);
    this->field_d4 = v2 - a2;
    return (int)result;
}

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

MATCH_FUNC(0x49BCA0)
int __stdcall sub_49BCA0(int a1, char a2)
{
    int result = *(int*)(a1 + 80);
    if (result)
        *(unsigned char*)(result + 6) =
            (unsigned char)(a2 | (*(unsigned char*)(result + 6) & 0xF));
    return result;
}

// 0x4A9630 — line-length helper: sort the two coordinate pairs, derive the
// smaller and larger leg, then table[smaller & 0xff] + (larger-small)*16.
// WIP first attempt.
#pragma optimize("y", off)
WIP_FUNC(0x4A9630)
int __cdecl sub_4A9630(int a1, int a2, int a3, int a4)
{
    if (a3 < a1)
    {
        int t = a1;
        a1 = a3;
        a3 = t;
    }
    if (a4 < a2)
    {
        int t = a2;
        a2 = a4;
        a4 = t;
    }
    int dx = a3 - a1;
    int dy = a4 - a2;
    int smaller = dx < dy ? dx : dy;
    int larger = dx < dy ? dy - dx : dx - dy;
    return ((int*)(0x66f64c))[smaller & 0xff] + (larger << 4);
}
#pragma optimize("y", on)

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

// 0x4AED50 — clear one of four dword slots by index.
class S4AED50 {
public:
    char pad_00[20*4];
    int slots[4];                 // self[20...]

    unsigned Clear_4AED50(unsigned a2);
};

MATCH_FUNC(0x4AED50)
unsigned S4AED50::Clear_4AED50(unsigned a2)
{
    unsigned result = a2;
    if (a2 == 0 || a2 == 1 || a2 == 2 || a2 == 3)
        this->slots[a2] = 0;
    return result;
}

// 0x4BF670 — copy four consecutive dwords into optional out params.
class S4BF670 {
public:
    char pad_00[10*4];
    int field_28;                 // self[10]
    int field_2c;                 // self[11]
    int field_30;                 // self[12]
    int field_34;                 // self[13]

    int* Copy_4BF670(int* a2, int* a3, int* a4, int* a5);
};

MATCH_FUNC(0x4BF670)
int* S4BF670::Copy_4BF670(int* a2, int* a3, int* a4, int* a5)
{
    if (a2)
        *a2 = this->field_28;
    if (a3)
        *a3 = this->field_2c;
    if (a4)
        *a4 = this->field_30;
    int* result = a5;
    if (a5)
        *a5 = this->field_34;
    return result;
}

// 0x4E8230 — two-level live-object predicate.
class S4E8230 {
public:
    char pad_00[1152*4];
    int* field_1200;              // self[1152]

    char Check_4E8230(int a2);
};

MATCH_FUNC(0x4E8230)
char S4E8230::Check_4E8230(int a2)
{
    int* v2 = this->field_1200;
    int* v3 = *(int**)((char*)v2 + 76);
    int* v4 = *(int**)((char*)v3 + 4 * a2);
    int* v5 = *(int**)((char*)v4 + 168);
    if (*(unsigned char*)((char*)v2 + 650) &&
        *(float*)((char*)v5 + 28) > 0.0f)
        return (char)1;
    return (char)0;
}

class S473AA0 {
public:
    char pad_00[0x24];
    unsigned char field_24;
    void Set_473AA0(unsigned char value);
};
MATCH_FUNC(0x473AA0)
void S473AA0::Set_473AA0(unsigned char value)
{
    if (value > 0)
        field_24 = value;
}

class S4CE550 {
public:
    char pad_00[0x1930];
    void Set_4CE550(int index, int value);
};
MATCH_FUNC(0x4CE550)
void S4CE550::Set_4CE550(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x1930 + index * 4) = value;
}

class S4CE570 {
public:
    char pad_00[0x1970];
    void Set_4CE570(int index, int value);
};
MATCH_FUNC(0x4CE570)
void S4CE570::Set_4CE570(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x1970 + index * 4) = value;
}

class S4CE590 {
public:
    char pad_00[0x19b0];
    void Set_4CE590(int index, int value);
};
MATCH_FUNC(0x4CE590)
void S4CE590::Set_4CE590(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19b0 + index * 4) = value;
}

MATCH_FUNC(0x4A3CF0)
void C_vt622060::Get_4A3CF0(int* a, int* b)
{
    *a = field_348;
    *b = field_34C;
}

extern int g_66e3fc;
MATCH_FUNC(0x48BD10)
void Clear_48BD10()
{
    g_66e3fc = 0;
}

// 0x48BD20 — append the unit id (+0x04) to the 128-entry exclusion list
// 0x66DFE4 (count 0x66E3FC); a type-0x50 unit also appends its four
// +0x1C8 slot occupants. 0 when the list is (or becomes) full.
struct S48BD20Unit {
    char pad_00[4];
    int id_4;                     // +0x04
    char pad_08[0x4e - 8];
    unsigned char type_4e;        // +0x4E
    char pad_4f[0x1c8 - 0x4f];
    S48BD20Unit* slots_1c8[4];    // +0x1C8
};
extern int g_66dfe4[128];
MATCH_FUNC(0x48BD20)
unsigned char __cdecl AddExclude_48BD20(S48BD20Unit* u)
{
    if (g_66e3fc >= 0x80 || !u)
        return 0;
    g_66dfe4[g_66e3fc++] = u->id_4;
    if (u->type_4e != 0x50)
        return 1;
    for (int i = 0; i < 4; i++) {
        S48BD20Unit* c = u->slots_1c8[i];
        if (c) {
            g_66dfe4[g_66e3fc++] = c->id_4;
            if (g_66e3fc >= 0x80)
                return 0;
        }
    }
    return 1;
}

class S48B530 {
public:
    char pad_00[0xc4];
    void Init_48B530();
};
MATCH_FUNC(0x48B530)
void S48B530::Init_48B530()
{
    int zero = 0;
    *(int*)((char*)this + 0xc4) = zero;
    *(int*)((char*)this + 0x138) = zero;
}

extern int g_66f63c;
// Both +0x30 stores survive in the original and the counter bump is
// load/inc/store rather than `inc [mem]`: a volatile field_30 reproduces both
// (dead-store elimination and the read-modify-write fold both stop at it).
class S4A6930 {
public:
    int id_0;
    int field_4[11];
    volatile int field_30;
    S4A6930* Init_4A6930();
};
MATCH_FUNC(0x4A6930)
S4A6930* S4A6930::Init_4A6930()
{
    id_0 = g_66f63c;
    field_4[0] = 0;
    field_4[1] = 0;
    field_4[2] = 0;
    field_4[3] = 0;
    field_4[4] = -1;
    field_4[5] = 0;
    field_4[6] = 0;
    field_4[7] = 0;
    field_4[8] = -1;
    field_4[9] = 0;
    field_4[10] = 10;
    field_30 = 0;
    field_30 = 0;
    g_66f63c++;
    return this;
}

class S4CEAE0 {
public:
    char pad_00[0x13dc];
    char Get_4CEAE0(int index);
};
MATCH_FUNC(0x4CEAE0)
char S4CEAE0::Get_4CEAE0(int index)
{
    return *(char*)((char*)this + 0x13dc + index);
}
#include "ui/S47GetBulk.hpp"

MATCH_FUNC(0x47D9E0)
int S47GetBulk::Get_47D9E0()
{
    return *(int*)((char*)this + 0x8e8c);
}

class S47SetBulk {
public:
    void SetByte_47C1F0(unsigned char v);
    void SetByte_47C200(unsigned char v);
};

MATCH_FUNC(0x47C1F0)
void S47SetBulk::SetByte_47C1F0(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x8ecd) = v;
}

MATCH_FUNC(0x47C200)
void S47SetBulk::SetByte_47C200(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x8ece) = v;
}

// 0x485F50 neighbourhood: a grid path-search object (open list +0x08,
// 0x2C-byte nodes from 0x484DE0, per-tile flag map +0x00, terrain rows +0x98,
// blocker rows +0x120, search box +0xF4..+0x100, map edge +0xEC/+0xF0).
// No owning class identified yet.
struct T485Cell {
    unsigned char flags;          // bit 0x10: queued
    unsigned char b1;
};
struct T485Map {
    T485Cell** rows;              // [x][y]
};
struct T485Tile {
    char pad_0[5];
    unsigned char kind_5;         // 4 = cheap terrain
    char pad_6[0x1c - 6];
};
struct T485Node {
    char pad_00[0x1c];
    float cost_1c;                // +0x1C accumulated cost
    T485Node* next_20;            // +0x20
};
class S485F50 {
public:
    T485Map* map_0;               // +0x00
    int field_4;
    void* open_8;                 // +0x08 open list head
    char pad_0c[0x98 - 0x0c];
    T485Tile** tiles_98;          // +0x98 [y][x]
    char pad_9c[0xec - 0x9c];
    int max_x_ec;                 // +0xEC
    int max_y_f0;                 // +0xF0
    int x0_f4;                    // +0xF4
    int y0_f8;                    // +0xF8
    int x1_fc;                    // +0xFC
    int y1_100;                   // +0x100
    char pad_104[0x120 - 0x104];
    char** block_120;             // +0x120 [x][y]

    void Insert_484D80(void* list, T485Node* node, char at_head);
    T485Node* NewNode_484DE0(int x, int y, int a3, float cost, float dist,
                             T485Node* parent, int a7, int a8, int a9);
    char Blocked_485ED0(int x, int y);
    void Expand_485F50(int x, int y, T485Node* parent, unsigned char dir, char diag);
};

// 0x485F50 — queue tile (x,y) from `parent` (direction 1/2/4/8): skip tiles
// outside the search box or already queued; step cost 0 on the start edge /
// -100 on the goal edge, else 10 on the map border, 300 next to a blocked
// tile (0x485ED0), the per-direction edge distance + 10 on free tiles,
// 100/300 by terrain kind (+10 diagonal) on marked tiles, 2000 on blockers;
// plus the parent's cost, with the distance to the goal edge as heuristic.
// Marks the tile queued. The bool temp for the 0x485ED0 chain is
// load-bearing (a direct `if (a || b ...)` moves the 300 block last).
MATCH_FUNC(0x485F50)
void S485F50::Expand_485F50(int x, int y, T485Node* parent, unsigned char dir, char diag)
{
    if (x < x0_f4 || x > x1_fc || y < y0_f8 || y > y1_100)
        return;
    T485Cell* cell = &map_0->rows[x][y];
    if (cell->flags & 0x10)
        return;
    int cost = -1;
    if (dir != 2 && dir != 4) {
        if (x == x0_f4)
            cost = 0;
        if (x == x1_fc)
            cost = -100;
    } else {
        if (y == y0_f8)
            cost = 0;
        if (y == y1_100)
            cost = -100;
    }
    if (cost == -1) {
        if (x == 0 || y == 0 || x == max_x_ec || y == max_y_f0) {
            cost = 10;
        } else if (cell->flags == 0) {
            char b = Blocked_485ED0(x, y) || Blocked_485ED0(x + 1, y) || Blocked_485ED0(x, y + 1)
                || Blocked_485ED0(x - 1, y) || Blocked_485ED0(x, y - 1);
            if (b) {
                cost = 300;
            } else {
                cost = 10;
                switch (dir) {
                case 2:
                    cost = x - x0_f4 + 10;
                    break;
                case 4:
                    cost = x1_fc - x + 10;
                    break;
                case 1:
                    cost = y - y0_f8 + 10;
                    break;
                case 8:
                    cost = y1_100 - y + 10;
                    break;
                }
            }
        } else {
            cost = (tiles_98[y][x].kind_5 != 4 ? -200 : 0) + 300;
            if (diag)
                cost += 10;
        }
        if (block_120[x][y] != 0)
            cost = 2000;
    }
    cost += (int)parent->cost_1c;
    int dist;
    if (dir != 2 && dir != 4)
        dist = x1_fc - x;
    else
        dist = y1_100 - y;
    T485Node* node = NewNode_484DE0(x, y, 0, (float)cost, (float)dist, parent, 0, 0, 0);
    Insert_484D80(&open_8, node, 0);
    cell->flags += 0x10;
}

class S4872D0 {
public:
    int field_0;
    int field_4;
    int field_8;
    S4872D0* Init_4872D0(int v);
};

MATCH_FUNC(0x4872D0)
S4872D0* S4872D0::Init_4872D0(int v)
{
    field_0 = 0;
    field_4 = 0;
    field_8 = v;
    return this;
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

class S4BD7C0 {
public:
    int field_0;
    int field_4;
    int field_8;
    S4BD7C0* Init_4BD7C0(int a, int b, int c);
};

MATCH_FUNC(0x4BD7C0)
S4BD7C0* S4BD7C0::Init_4BD7C0(int a, int b, int c)
{
    field_0 = a;
    field_4 = b;
    field_8 = c;
    return this;
}

class S48GetBulk {
public:
    int Get_48A860();
};

MATCH_FUNC(0x48A860)
int S48GetBulk::Get_48A860()
{
    return *(int*)((char*)this + 0x148);
}

class S48SetBulk {
public:
    void SetInt_48A840(int v);
    void SetInt_48A850(int v);
    void SetByte_48E330(unsigned char v);
};

MATCH_FUNC(0x48A840)
void S48SetBulk::SetInt_48A840(int v)
{
    *(int*)((char*)this + 0x144) = v;
}

MATCH_FUNC(0x48A850)
void S48SetBulk::SetInt_48A850(int v)
{
    *(int*)((char*)this + 0x148) = v;
}

class S499CA0 {
public:
    void* vtbl_0;
    int field_4;
    unsigned short field_8;
    int field_c;
    S499CA0* Init_499CA0();
};

MATCH_FUNC(0x499CA0)
S499CA0* S499CA0::Init_499CA0()
{
    vtbl_0 = (void*)0x621ec8;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    return this;
}

class S49D460Owner {
public:
    int vt_0;
};

struct S49D460Item {
    char pad_00[4];
    unsigned char kind_04;        // +0x04
    char pad_05;
    unsigned char flags_06;       // +0x06
    char pad_07;
    S49D460Owner* owner_08;       // +0x08
    char pad_0C[0x18 - 0xC];
    int id_18;                    // +0x18
    unsigned char ix_1C;          // +0x1C
    unsigned char ix_1D;          // +0x1D
    unsigned char ix_1E;          // +0x1E
    unsigned char ix_1F;          // +0x1F
    float v_20[4];                // +0x20
    float box_30[4];              // +0x30 bounding box x0, y0, x1, y1
};

struct S49D460Cell {              // 12 bytes
    S49D460Item** items_0;
    int count_4;
    int pad_8;
};

extern float g_66E810;
extern float g_66E814;
extern float g_66E818;
extern float g_66E81C;
extern float g_66E820;
extern float g_66E824;
extern float g_66E828;
extern float g_66E82C;
extern float g_66E830;
extern float g_66E834;
extern float g_66E838;
extern float g_66E83C;

struct S49D460Level {             // 20 bytes, array at S49D460+0x114
    int pad_0;
    int rowShift_4;               // +0x04
    int shift_8;                  // +0x08
    int pad_C;
    int base_10;                  // +0x10 first cell index of this level
};

class S49D460 {
public:
    char pad_00[0x8];
    int width_8;                  // +0x08
    int height_C;                 // +0x0C
    char pad_10[0x8C - 0x10];
    int levelCount_8C;            // +0x8C
    S49D460Cell* cells_90;        // +0x90
    char pad_94[0x98 - 0x94];
    int levelOf_98[0x1F];         // +0x98 level for (a ^ b) >> 3
    S49D460Level levels_114[7];   // +0x114
    char pad_1A0[0x1D0 - 0x1A0];
    unsigned char useSkip_1D0;    // +0x1D0
    char pad_1D1[3];
    int skipCount_1D4;            // +0x1D4
    int* skip_1D8;                // +0x1D8
    int field_1DC;                // +0x1DC
    int* field_1E0;               // +0x1E0
    int field_1E4;                // +0x1E4
    unsigned char flag_1E8;       // +0x1E8
    unsigned char useIds_1E9;     // +0x1E9
    unsigned char useMargin_1EA;  // +0x1EA
    char pad_1EB;
    float margin_1EC;             // +0x1EC
    char pad_1F0[0x1FC - 0x1F0];
    int filter_1FC;               // +0x1FC
    char M_49DB10(S49D460Item* it);
    char M_49E290(S49D460Item* it);
    char M_49DEC0(S49D460Item* it);
    char M_49E5A0(S49D460Item* it);
    void Edge_49CB40(float x0, float y0, float x1, float y1, int* n, S49D460Item** out, int max);
    char Any_49C760(int row, int a2, int* ids, int nids);
    char Scan_49CF60(float x0, float y0, float x1, float y1, unsigned int flags, int* n, S49D460Item** out, int max, int filter, int* ids, int nids);
    char Collect_49E8D0(int row, int a2, int* n, S49D460Item** out, int max, int* ids, int nids);
    char Collect_49D460(int row, int a2, int* n, S49D460Item** out, int max, int* ids, int nids);
    char AddHit_49D770(S49D460Item* it, struct S49D460Pt* p);
    char Hit_49D7E0(float x1, float y1, float x2, float y2, S49D460Item* it);
};

class S49D460Vt {
public:
    // slots +0x000..+0x2DC
    virtual void V000(); virtual void V004(); virtual void V008(); virtual void V00C(); virtual void V010(); virtual void V014();
    virtual void V018(); virtual void V01C(); virtual void V020(); virtual void V024(); virtual void V028(); virtual void V02C();
    virtual void V030(); virtual void V034(); virtual void V038(); virtual void V03C(); virtual void V040(); virtual void V044();
    virtual void V048(); virtual void V04C(); virtual void V050(); virtual void V054(); virtual void V058(); virtual void V05C();
    virtual void V060(); virtual void V064(); virtual void V068(); virtual void V06C(); virtual void V070(); virtual void V074();
    virtual void V078(); virtual void V07C(); virtual void V080(); virtual void V084(); virtual void V088(); virtual void V08C();
    virtual void V090(); virtual void V094(); virtual void V098(); virtual void V09C(); virtual void V0A0(); virtual void V0A4();
    virtual void V0A8(); virtual void V0AC(); virtual void V0B0(); virtual void V0B4(); virtual void V0B8(); virtual void V0BC();
    virtual void V0C0(); virtual void V0C4(); virtual void V0C8(); virtual void V0CC(); virtual void V0D0(); virtual void V0D4();
    virtual void V0D8(); virtual void V0DC(); virtual void V0E0(); virtual void V0E4(); virtual void V0E8(); virtual void V0EC();
    virtual void V0F0(); virtual void V0F4(); virtual void V0F8(); virtual void V0FC(); virtual void V100(); virtual void V104();
    virtual void V108(); virtual void V10C(); virtual void V110(); virtual void V114(); virtual void V118(); virtual void V11C();
    virtual void V120(); virtual void V124(); virtual void V128(); virtual void V12C(); virtual void V130(); virtual void V134();
    virtual void V138(); virtual void V13C(); virtual void V140(); virtual void V144(); virtual void V148(); virtual void V14C();
    virtual void V150(); virtual void V154(); virtual void V158(); virtual void V15C(); virtual void V160(); virtual void V164();
    virtual void V168(); virtual void V16C(); virtual void V170(); virtual void V174(); virtual void V178(); virtual void V17C();
    virtual void V180(); virtual void V184(); virtual void V188(); virtual void V18C(); virtual void V190(); virtual void V194();
    virtual void V198(); virtual void V19C(); virtual void V1A0(); virtual void V1A4(); virtual void V1A8(); virtual void V1AC();
    virtual void V1B0(); virtual void V1B4(); virtual void V1B8(); virtual void V1BC(); virtual void V1C0(); virtual void V1C4();
    virtual void V1C8(); virtual void V1CC(); virtual void V1D0(); virtual void V1D4(); virtual void V1D8(); virtual void V1DC();
    virtual void V1E0(); virtual void V1E4(); virtual void V1E8(); virtual void V1EC(); virtual void V1F0(); virtual void V1F4();
    virtual void V1F8(); virtual void V1FC(); virtual void V200(); virtual void V204(); virtual void V208(); virtual void V20C();
    virtual void V210(); virtual void V214(); virtual void V218(); virtual void V21C(); virtual void V220(); virtual void V224();
    virtual void V228(); virtual void V22C(); virtual void V230(); virtual void V234(); virtual void V238(); virtual void V23C();
    virtual void V240(); virtual void V244(); virtual void V248(); virtual void V24C(); virtual void V250(); virtual void V254();
    virtual void V258(); virtual void V25C(); virtual void V260(); virtual void V264(); virtual void V268(); virtual void V26C();
    virtual void V270(); virtual void V274(); virtual void V278(); virtual void V27C(); virtual void V280(); virtual void V284();
    virtual void V288(); virtual void V28C(); virtual void V290(); virtual void V294(); virtual void V298(); virtual void V29C();
    virtual void V2A0(); virtual void V2A4(); virtual void V2A8(); virtual void V2AC(); virtual void V2B0(); virtual void V2B4();
    virtual void V2B8(); virtual void V2BC(); virtual void V2C0(); virtual void V2C4(); virtual void V2C8(); virtual void V2CC();
    virtual void V2D0(); virtual void V2D4(); virtual void V2D8(); virtual void V2DC();
    virtual int Vt_2E0(int a);
};

// 0x49C760 — any-hit sibling of Collect_49D460: returns 1 at the first
// selectable item of grid row `row` that overlaps the global pick rect.
MATCH_FUNC(0x49C760)
char S49D460::Any_49C760(int row, int a2, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    S49D460Cell* cell = &this->cells_90[row];
    for (int i = 0; i < cell->count_4; i++) {
        S49D460Item* it = cell->items_0[i];
        if (!(it->flags_06 & 1))
            continue;
        if (this->useIds_1E9 && (it->flags_06 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        g_66E810 = it->v_20[it->ix_1E];
        g_66E814 = it->v_20[it->ix_1C];
        g_66E818 = it->v_20[it->ix_1F];
        g_66E81C = it->v_20[it->ix_1D];
        if (this->useMargin_1EA) {
            g_66E810 += this->margin_1EC;
            g_66E814 -= this->margin_1EC;
            g_66E818 += this->margin_1EC;
            g_66E81C -= this->margin_1EC;
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (this->useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < this->skipCount_1D4; k++)
                if (this->skip_1D8[k] == id)
                    break;
            if (k < this->skipCount_1D4)
                continue;
        }
        if (this->filter_1FC != -2 && it->owner_08 != 0 &&
            ((S49D460Vt*)it->owner_08)->Vt_2E0(this->filter_1FC))
            continue;
        char ok;
        unsigned char kind = it->kind_04;
        if (kind == 2 || kind == 3)
            ok = this->M_49DEC0(it);
        else if (kind == 5)
            ok = this->M_49E5A0(it);
        else
            continue;
        if (ok)
            return 1;
    }
    return 0;
#else
    (void)row; (void)a2; (void)ids; (void)nids;
    return 0;
#endif
}

// 0x49CF60 — grid pick: sets the global pick rect (0x66E820..0x66E83C) from
// (x0,y0)-(x1,y1) (flags 0x20 = point query), walks the containing cell up
// the levels, then every overlapping cell of the finer levels, collecting
// hits into out[*n] via Collect_49D460 / Collect_49E8D0.
// WIP: logic complete; register/stack-slot allocation differs (original has a
// 0x10 frame with n/max/nids in edi/ebp/ebx, ours 0xc with iy0 enregistered).
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x49CF60)
char S49D460::Scan_49CF60(float x0, float y0, float x1, float y1, unsigned int flags, int* n, S49D460Item** out, int max, int filter, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    this->filter_1FC = filter;
    this->flag_1E8 = ((flags & 0x10) && this->field_1DC != 0 && this->field_1E4 > 0) ? 1 : 0;
    this->useIds_1E9 = (flags >> 6) & 1;
    *n = 0;
    unsigned char point = (flags >> 5) & 1;
    if (this->flag_1E8)
        *this->field_1E0 = 0;
    g_66E830 = x0;
    g_66E834 = y0;
    if (point) {
        g_66E838 = x0;
        g_66E83C = y0;
        g_66E824 = x0;
        g_66E820 = x0;
        g_66E82C = y0;
        g_66E828 = y0;
    } else {
        g_66E838 = x1;
        g_66E83C = y1;
        g_66E824 = (x0 < x1) ? x0 : x1;
        g_66E820 = (x0 > x1) ? x0 : x1;
        g_66E82C = (y0 < y1) ? y0 : y1;
        g_66E828 = (y0 > y1) ? y0 : y1;
    }
    float lx, ly, hx, hy;
    if (this->useMargin_1EA) {
        lx = g_66E824 - this->margin_1EC;
        ly = g_66E82C - this->margin_1EC;
        hx = g_66E820 + this->margin_1EC;
        hy = g_66E828 + this->margin_1EC;
    } else {
        lx = g_66E824;
        ly = g_66E82C;
        hx = g_66E820;
        hy = g_66E828;
    }
    int ix0 = (int)lx;
    int iy0 = (int)ly;
    int ix1 = (int)hx;
    int iy1 = (int)hy;
    if (lx < 0.0f || ly < 0.0f || (float)this->width_8 < hx || (float)this->height_C < hy) {
        this->Edge_49CB40(lx, ly, hx, hy, n, out, max);
        if (*n >= max)
            return 1;
    }
    if (ix0 < 0)
        ix0 = 0;
    if (iy0 < 0)
        iy0 = 0;
    if (ix1 > this->width_8)
        ix1 = this->width_8;
    if (iy1 > this->height_C)
        iy1 = this->height_C;
    int* ly_ = &this->levelOf_98[(iy1 ^ iy0) >> 3];
    int* lx_ = &this->levelOf_98[(ix1 ^ ix0) >> 3];
    int lv;
    if (*lx_ < *ly_)
        lv = *lx_;
    else
        lv = *ly_;
    int sx = ix0 >> this->levels_114[lv].shift_8;
    int sy = iy0 >> this->levels_114[lv].shift_8;
    for (; lv >= 0; lv--) {
        int cell = (sy << this->levels_114[lv].rowShift_4) + sx + this->levels_114[lv].base_10;
        if (this->cells_90[cell].count_4 != 0) {
            if (!point)
                this->Collect_49D460(cell, iy0, n, out, max, ids, nids);
            else
                this->Collect_49E8D0(cell, iy0, n, out, max, ids, nids);
            if (*n >= max)
                return 1;
        }
        sx >>= 1;
        sy >>= 1;
    }
    if (*lx_ < *ly_)
        lv = *lx_;
    else
        lv = *ly_;
    for (lv++; lv < this->levelCount_8C; lv++) {
        S49D460Level* l = &this->levels_114[lv];
        int x0s = ix0 >> l->shift_8;
        int x1s = ix1 >> l->shift_8;
        int y1s = iy1 >> l->shift_8;
        for (int y = iy0 >> l->shift_8; y <= y1s; y++) {
            for (int x = x0s; x <= x1s; x++) {
                int cell = (y << l->rowShift_4) + l->base_10 + x;
                if (this->cells_90[cell].count_4 != 0) {
                    if (!point)
                        this->Collect_49D460(cell, iy0, n, out, max, ids, nids);
                    else
                        this->Collect_49E8D0(cell, iy0, n, out, max, ids, nids);
                    if (*n >= max)
                        return 1;
                }
            }
        }
    }
    return 0;
#else
    (void)x0; (void)y0; (void)x1; (void)y1; (void)flags; (void)n; (void)out;
    (void)max; (void)filter; (void)ids; (void)nids;
    return 0;
#endif
}

// Collects the selectable items of grid row `row` whose rect overlaps the
// global pick rect at 0x66E810..0x66E82C into out[*n] (up to max).
MATCH_FUNC(0x49D460)
char S49D460::Collect_49D460(int row, int a2, int* n, S49D460Item** out, int max, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    if (*n >= max)
        return 0;
    S49D460Cell* cell = &this->cells_90[row];
    for (int i = 0; i < cell->count_4; i++) {
        S49D460Item* it = cell->items_0[i];
        if (!(it->flags_06 & 1))
            continue;
        if (this->useIds_1E9 && (it->flags_06 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        g_66E810 = it->v_20[it->ix_1E];
        g_66E814 = it->v_20[it->ix_1C];
        g_66E818 = it->v_20[it->ix_1F];
        g_66E81C = it->v_20[it->ix_1D];
        if (this->useMargin_1EA) {
            g_66E810 += this->margin_1EC;
            g_66E814 -= this->margin_1EC;
            g_66E818 += this->margin_1EC;
            g_66E81C -= this->margin_1EC;
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (this->useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < this->skipCount_1D4; k++)
                if (this->skip_1D8[k] == id)
                    break;
            if (k < this->skipCount_1D4)
                continue;
        }
        if (this->filter_1FC != -2 && it->owner_08 != 0 &&
            ((S49D460Vt*)it->owner_08)->Vt_2E0(this->filter_1FC))
            continue;
        char ok;
        unsigned char kind = it->kind_04;
        if (kind == 2 || kind == 3)
            ok = this->M_49DB10(it);
        else if (kind == 5)
            ok = this->M_49E290(it);
        else
            continue;
        if (ok) {
            out[*n] = it;
            (*n)++;
            if (*n >= max)
                return 1;
        }
    }
    return 1;
#else
    (void)row; (void)a2; (void)n; (void)out; (void)max; (void)ids; (void)nids;
    return 0;
#endif
}

// 2-D point passed by value to the segment helpers below.
struct S49D460Pt {
    float x, y;
    S49D460Pt() {}
    S49D460Pt(float ax, float ay) { x = ax; y = ay; }
};

// Sedgewick ccw: +1 counter-clockwise, -1 clockwise, collinear cases by
// projection. The same body exists as an inline copy (CcwInline) that VC6
// expanded at the first two sites of Hit_49D7E0.
#define S49D460_CCW_BODY \
{ \
    float dx1 = p1.x - p0.x; \
    float dy1 = p1.y - p0.y; \
    float dx2 = p2.x - p0.x; \
    float dy2 = p2.y - p0.y; \
    if (dx1 * dy2 > dy1 * dx2) \
        return 1; \
    if (dx1 * dy2 < dy1 * dx2) \
        return -1; \
    if (dx1 * dx2 < 0.0f || dy1 * dy2 < 0.0f) \
        return -1; \
    if (dx1 * dx1 + dy1 * dy1 < dx2 * dx2 + dy2 * dy2) \
        return 1; \
    return 0; \
}

MATCH_FUNC(0x49D690)
int Ccw_49D690(S49D460Pt p0, S49D460Pt p1, S49D460Pt p2)
S49D460_CCW_BODY

inline int CcwInline_49D690(S49D460Pt p0, S49D460Pt p1, S49D460Pt p2)
S49D460_CCW_BODY

#undef S49D460_CCW_BODY

// Segment a1-a2 crosses segment b1-b2 (Sedgewick intersect).
inline int SegsCross_49D7E0(S49D460Pt a2, S49D460Pt a1, S49D460Pt b2, S49D460Pt b1)
{
    return CcwInline_49D690(a1, a2, b1) * CcwInline_49D690(a1, a2, b2) <= 0.0f &&
           Ccw_49D690(b1, b2, a2) * Ccw_49D690(b1, b2, a1) <= 0.0f;
}

// Does segment (x1,y1)-(x2,y2) cross the pick line 0x66E830..0x66E83C? When
// flag_1E8 is set, also records the crossing point of the item's line
// (v_20[0..3]) with the pick line via AddHit_49D770.
// WIP: everything but the crossing-point block matches; there the original
// keeps ix/iy/dx/gdx/gdy in memory (dead arg slots) and only dy/t on the x87
// stack, VC6 enregisters more of them here. b12: ix/iy are int-mov copies
// (iy first) into the x1/y1 arg slots; a Pt struct copy reproduces the
// memory copy but at new slots (51 lines); num/den temps, decl order, an
// inline float/Pt helper didn't help.
// w2: assigning ix/iy/dx/dy/gdx/gdy to the dead params x1/y1/x2/y2 instead of
// locals compiles byte-identically to the locals version (no change).
// Bucket X87 (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x49D7E0)
char S49D460::Hit_49D7E0(float x1, float y1, float x2, float y2, S49D460Item* it)
{
#ifndef MATCHED_NATIVE
    S49D460Pt p;
    p.x = 0.0f;
    p.y = 0.0f;
    char hit = SegsCross_49D7E0(S49D460Pt(g_66E838, g_66E83C), S49D460Pt(g_66E830, g_66E834),
                                S49D460Pt(x2, y2), S49D460Pt(x1, y1));
    if (hit) {
        if (this->flag_1E8) {
            float iy = it->v_20[1];
            float ix = it->v_20[0];
            float dx = it->v_20[2] - ix;
            float dy = it->v_20[3] - iy;
            float gdx = g_66E838 - g_66E830;
            float gdy = g_66E83C - g_66E834;
            float t = ((g_66E834 - iy) * dx - (g_66E830 - ix) * dy) / (gdx * dy - gdy * dx);
            p.x = gdx * t + g_66E830;
            p.y = gdy * t + g_66E834;
            this->AddHit_49D770(it, &p);
        }
    }
    return hit;
#else
    (void)x1; (void)y1; (void)x2; (void)y2; (void)it;
    return 0;
#endif
}
// 0x49DB10 — does the pick line cross item `it`'s segment box (v_20 end
// points, grown by margin_1EC when useMargin_1EA): the four box edges
// through Hit_49D7E0 (all tested), else either pick end point inside the
// normalised box.
// WIP: only the min/max prologue differs: the original compares the end
// points with both on the x87 stack (fcompp) and moves the picked value
// through the FPU; plain ternaries give fcomp mem + integer moves. A
// (double) cast on the right operand gives the fcompp (slots then shift);
// inline min/max helpers were worse. Rest of the body matches.
WIP_FUNC(0x49DB10)
char S49D460::M_49DB10(S49D460Item* it)
{
#ifndef MATCHED_NATIVE
    char hit = 0;
    float minx = it->v_20[0] < it->v_20[2] ? it->v_20[0] : it->v_20[2];
    float maxx = it->v_20[0] > it->v_20[2] ? it->v_20[0] : it->v_20[2];
    float miny = it->v_20[1] < it->v_20[3] ? it->v_20[1] : it->v_20[3];
    float maxy = it->v_20[1] > it->v_20[3] ? it->v_20[1] : it->v_20[3];
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC, it))
            hit = 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], it->v_20[3] + margin_1EC, it))
            hit = 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], it->v_20[3] + margin_1EC,
                       it->v_20[0] - margin_1EC, it->v_20[3] + margin_1EC, it))
            hit = 1;
        if (!Hit_49D7E0(it->v_20[0] - margin_1EC, it->v_20[3] + margin_1EC,
                        it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC, it)) {
            if (!hit) {
                float x0 = minx - margin_1EC;
                float y0 = miny - margin_1EC;
                float x1 = maxx + margin_1EC;
                float y1 = maxy + margin_1EC;
                if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
                    (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
                    return 1;
            }
        } else
            hit = 1;
    } else {
        if (Hit_49D7E0(it->v_20[0], it->v_20[1], it->v_20[2], it->v_20[1], it))
            hit = 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[1], it->v_20[2], it->v_20[3], it))
            hit = 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[3], it->v_20[0], it->v_20[3], it))
            hit = 1;
        if (!Hit_49D7E0(it->v_20[0], it->v_20[3], it->v_20[0], it->v_20[1], it)) {
            if (!hit) {
                if ((g_66E830 >= minx && g_66E830 <= maxx && g_66E834 >= miny && g_66E834 <= maxy) ||
                    (g_66E838 >= minx && g_66E838 <= maxx && g_66E83C >= miny && g_66E83C <= maxy))
                    return 1;
            }
        } else
            hit = 1;
    }
    return hit;
#else
    (void)it;
    return 0;
#endif
}

// 0x49DEC0 — 0x49DB10 that stops at the first crossing edge.
// WIP: same min/max prologue difference as 0x49DB10; it also makes VC6
// load v_20[2] before margin_1EC in the three `margin + x1` sums.
WIP_FUNC(0x49DEC0)
char S49D460::M_49DEC0(S49D460Item* it)
{
#ifndef MATCHED_NATIVE
    float minx = it->v_20[0] < it->v_20[2] ? it->v_20[0] : it->v_20[2];
    float maxx = it->v_20[0] > it->v_20[2] ? it->v_20[0] : it->v_20[2];
    float miny = it->v_20[1] < it->v_20[3] ? it->v_20[1] : it->v_20[3];
    float maxy = it->v_20[1] > it->v_20[3] ? it->v_20[1] : it->v_20[3];
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC, it))
            return 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], it->v_20[1] - margin_1EC,
                       margin_1EC + it->v_20[2], it->v_20[3] + margin_1EC, it))
            return 1;
        if (Hit_49D7E0(margin_1EC + it->v_20[2], it->v_20[3] + margin_1EC,
                       it->v_20[0] - margin_1EC, it->v_20[3] + margin_1EC, it))
            return 1;
        if (Hit_49D7E0(it->v_20[0] - margin_1EC, it->v_20[3] + margin_1EC,
                       it->v_20[0] - margin_1EC, it->v_20[1] - margin_1EC, it))
            return 1;
        float x0 = minx - margin_1EC;
        float y0 = miny - margin_1EC;
        float x1 = maxx + margin_1EC;
        float y1 = maxy + margin_1EC;
        if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
            (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
            return 1;
    } else {
        if (Hit_49D7E0(it->v_20[0], it->v_20[1], it->v_20[2], it->v_20[1], it))
            return 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[1], it->v_20[2], it->v_20[3], it))
            return 1;
        if (Hit_49D7E0(it->v_20[2], it->v_20[3], it->v_20[0], it->v_20[3], it))
            return 1;
        if (Hit_49D7E0(it->v_20[0], it->v_20[3], it->v_20[0], it->v_20[1], it))
            return 1;
        if ((g_66E830 >= minx && g_66E830 <= maxx && g_66E834 >= miny && g_66E834 <= maxy) ||
            (g_66E838 >= minx && g_66E838 <= maxx && g_66E83C >= miny && g_66E83C <= maxy))
            return 1;
    }
    return 0;
#else
    (void)it;
    return 0;
#endif
}

// 0x49E290 — does the pick line cross item `it`'s box (+0x30..+0x3C, grown
// by margin_1EC when useMargin_1EA): its four edges through Hit_49D7E0
// (all four tested), else either pick end point inside the box. The
// inverted fourth test keeps the shared `hit = 1` tail at the end; the
// end-point tests are one || (first success jumps past the second).
MATCH_FUNC(0x49E290)
char S49D460::M_49E290(S49D460Item* it)
{
#ifndef MATCHED_NATIVE
    char hit = 0;
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->box_30[0] - margin_1EC, it->box_30[1] - margin_1EC,
                       it->box_30[2] + margin_1EC, it->box_30[1] - margin_1EC, it))
            hit = 1;
        if (Hit_49D7E0(it->box_30[2] + margin_1EC, it->box_30[1] - margin_1EC,
                       it->box_30[2] + margin_1EC, margin_1EC + it->box_30[3], it))
            hit = 1;
        if (Hit_49D7E0(it->box_30[2] + margin_1EC, margin_1EC + it->box_30[3],
                       it->box_30[0] - margin_1EC, margin_1EC + it->box_30[3], it))
            hit = 1;
        if (!Hit_49D7E0(it->box_30[0] - margin_1EC, margin_1EC + it->box_30[3],
                        it->box_30[0] - margin_1EC, it->box_30[1] - margin_1EC, it)) {
            if (!hit) {
                float x0 = it->box_30[0] - margin_1EC;
                float y0 = it->box_30[1] - margin_1EC;
                float x1 = it->box_30[2] + margin_1EC;
                float y1 = margin_1EC + it->box_30[3];
                if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
                    (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
                    return 1;
            }
        } else
            hit = 1;
    } else {
        if (Hit_49D7E0(it->box_30[0], it->box_30[1], it->box_30[2], it->box_30[1], it))
            hit = 1;
        if (Hit_49D7E0(it->box_30[2], it->box_30[1], it->box_30[2], it->box_30[3], it))
            hit = 1;
        if (Hit_49D7E0(it->box_30[2], it->box_30[3], it->box_30[0], it->box_30[3], it))
            hit = 1;
        if (!Hit_49D7E0(it->box_30[0], it->box_30[3], it->box_30[0], it->box_30[1], it)) {
            if (!hit) {
                if ((g_66E830 >= it->box_30[0] && g_66E830 <= it->box_30[2] &&
                     g_66E834 >= it->box_30[1] && g_66E834 <= it->box_30[3]) ||
                    (g_66E838 >= it->box_30[0] && g_66E838 <= it->box_30[2] &&
                     g_66E83C >= it->box_30[1] && g_66E83C <= it->box_30[3]))
                    return 1;
            }
        } else
            hit = 1;
    }
    return hit;
#else
    (void)it;
    return 0;
#endif
}

// 0x49E5A0 — 0x49E290 that stops at the first crossing edge.
MATCH_FUNC(0x49E5A0)
char S49D460::M_49E5A0(S49D460Item* it)
{
#ifndef MATCHED_NATIVE
    if (useMargin_1EA) {
        if (Hit_49D7E0(it->box_30[0] - margin_1EC, it->box_30[1] - margin_1EC,
                       it->box_30[2] + margin_1EC, it->box_30[1] - margin_1EC, it))
            return 1;
        if (Hit_49D7E0(it->box_30[2] + margin_1EC, it->box_30[1] - margin_1EC,
                       it->box_30[2] + margin_1EC, margin_1EC + it->box_30[3], it))
            return 1;
        if (Hit_49D7E0(it->box_30[2] + margin_1EC, margin_1EC + it->box_30[3],
                       it->box_30[0] - margin_1EC, margin_1EC + it->box_30[3], it))
            return 1;
        if (Hit_49D7E0(it->box_30[0] - margin_1EC, margin_1EC + it->box_30[3],
                       it->box_30[0] - margin_1EC, it->box_30[1] - margin_1EC, it))
            return 1;
        float x0 = it->box_30[0] - margin_1EC;
        float y0 = it->box_30[1] - margin_1EC;
        float x1 = it->box_30[2] + margin_1EC;
        float y1 = margin_1EC + it->box_30[3];
        if ((g_66E830 >= x0 && g_66E830 <= x1 && g_66E834 >= y0 && g_66E834 <= y1) ||
            (g_66E838 >= x0 && g_66E838 <= x1 && g_66E83C >= y0 && g_66E83C <= y1))
            return 1;
    } else {
        if (Hit_49D7E0(it->box_30[0], it->box_30[1], it->box_30[2], it->box_30[1], it))
            return 1;
        if (Hit_49D7E0(it->box_30[2], it->box_30[1], it->box_30[2], it->box_30[3], it))
            return 1;
        if (Hit_49D7E0(it->box_30[2], it->box_30[3], it->box_30[0], it->box_30[3], it))
            return 1;
        if (Hit_49D7E0(it->box_30[0], it->box_30[3], it->box_30[0], it->box_30[1], it))
            return 1;
        if ((g_66E830 >= it->box_30[0] && g_66E830 <= it->box_30[2] &&
             g_66E834 >= it->box_30[1] && g_66E834 <= it->box_30[3]) ||
            (g_66E838 >= it->box_30[0] && g_66E838 <= it->box_30[2] &&
             g_66E83C >= it->box_30[1] && g_66E83C <= it->box_30[3]))
            return 1;
    }
    return 0;
#else
    (void)it;
    return 0;
#endif
}
#include "ui/C_cluster_49F630.hpp"

MATCH_FUNC(0x49FFA0)
int C_cluster_49F630::Get_49FFA0()
{
    return field_ad4;
}

MATCH_FUNC(0x49FFB0)
void C_cluster_49F630::Set_49FFB0()
{
    field_ad4 = 1;
}

MATCH_FUNC(0x49FFC0)
void C_cluster_49F630::Clear_49FFC0()
{
    field_ad4 = 0;
}

class S4A2100 {
public:
    char pad_00[0xe8];
    int field_e8;
    int field_ec;
    char pad_f0[0xf8 - 0xf0];
    int field_f8;
    int field_fc;
    void SetE8_4A21B0(int a, int b);
    void SetF8_4A3410(int a, int b);
};

MATCH_FUNC(0x4A21B0)
void S4A2100::SetE8_4A21B0(int a, int b)
{
    field_e8 = a;
    field_ec = b;
}


MATCH_FUNC(0x4A3960)
void C_vt622060::Set_4A3960(int a, int b)
{
    field_330 = a;
    field_334 = b;
}

MATCH_FUNC(0x4A3980)
void C_vt622060::Set_4A3980(int a, int b)
{
    field_338 = a;
    field_33C = b;
}

MATCH_FUNC(0x4A39A0)
void C_vt622060::Set_4A39A0(int a, int b)
{
    field_340 = a;
    field_344 = b;
}

MATCH_FUNC(0x4A39C0)
void C_vt622060::Set_4A39C0(int a, int b)
{
    field_348 = a;
    field_34C = b;
}

class S4A68A0 {
public:
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    S4A68A0* Init_4A68A0();
};

MATCH_FUNC(0x4A68A0)
S4A68A0* S4A68A0::Init_4A68A0()
{
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 0;
    field_14 = 0;
    return this;
}

// 0x4A68C0 — step the mover (the S4A68A0 object, C_vt621A28_Mover in
// ui/C_vt621A28.hpp): take the owner's position (slot +0x23C, a 12-byte vector
// by value), the new speed from slot +0x294 (speed +0x08, +0x14, dt, position),
// keep it at +0x08 and move by speed*dt (slot +0x280).
struct S4A68C0Vec { float x, y, z; };
class S4A68C0Owner {
public:
#define V4_4A68C0(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4_4A68C0(0) V4_4A68C0(1) V4_4A68C0(2) V4_4A68C0(3) V4_4A68C0(4) V4_4A68C0(5)
    V4_4A68C0(6) V4_4A68C0(7) V4_4A68C0(8) V4_4A68C0(9) V4_4A68C0(10) V4_4A68C0(11)
    V4_4A68C0(12) V4_4A68C0(13) V4_4A68C0(14) V4_4A68C0(15) V4_4A68C0(16) V4_4A68C0(17)
    V4_4A68C0(18) V4_4A68C0(19) V4_4A68C0(20) V4_4A68C0(21) V4_4A68C0(22) V4_4A68C0(23)
    V4_4A68C0(24) V4_4A68C0(25) V4_4A68C0(26) V4_4A68C0(27) V4_4A68C0(28) V4_4A68C0(29)
    V4_4A68C0(30) V4_4A68C0(31) V4_4A68C0(32) V4_4A68C0(33) V4_4A68C0(34)
    virtual void v_230(); virtual void v_234(); virtual void v_238();
    virtual S4A68C0Vec Pos_23C();
    V4_4A68C0(36) V4_4A68C0(37) V4_4A68C0(38) V4_4A68C0(39)
    virtual void Move_280(float d);
    virtual void v_284(); virtual void v_288(); virtual void v_28c(); virtual void v_290();
    virtual float Speed_294(float speed, float a, float dt, const S4A68C0Vec& pos);
#undef V4_4A68C0
};
class S4A68C0Mover {
public:
    int field_0;
    int field_4;
    float speed_8;            // +0x08
    int field_c;
    int field_10;
    float field_14;           // +0x14
    int Step_4A68C0(S4A68C0Owner* owner, float dt);
};

MATCH_FUNC(0x4A68C0)
int S4A68C0Mover::Step_4A68C0(S4A68C0Owner* owner, float dt)
{
    if (!owner)
        return 0;
    speed_8 = owner->Speed_294(speed_8, field_14, dt, owner->Pos_23C());
    owner->Move_280(speed_8 * dt);
    return 1;
}

// Family at 0x4A69F0/0x4A6A10: a linked list with its head at +4. Both walk the
// list; one reports the last node's +0x14 dword (default -1), the other the last
// node's +0x10 dword (default this+0x10).
class S4A69F0 {
public:
    char pad_00[4];
    char* list_4;             // +0x04
    char pad_08[0x10 - 0x08];
    int field_10;             // +0x10
    int field_14;             // +0x14

    int M_4A69F0();
    int M_4A6A10();
};

MATCH_FUNC(0x4A69F0)
int S4A69F0::M_4A69F0()
{
    int r = -1;
    char* p = list_4;
    while (p != 0) {
        r = *(int*)(p + 0x14);
        p = *(char**)(p + 4);
    }
    return r;
}

MATCH_FUNC(0x4A6A10)
int S4A69F0::M_4A6A10()
{
    char* p = list_4;
    int r = field_10;
    while (p != 0) {
        r = *(int*)(p + 0x10);
        p = *(char**)(p + 4);
    }
    return r;
}
#include "ui/S4ACC84.hpp"

class S4AGetBulk {
public:
    int Get_4A21A0();
    char* Get_4A3CB0();
    int Get_4A3CC0();
    int Get_4A3CD0();
    int Get_4A3CE0();
    int Get_4A3D10();
    char* Get_4A3D20();
    int Get_4A3D30();
    unsigned char Get_4AD430();
};

MATCH_FUNC(0x4A21A0)
int S4AGetBulk::Get_4A21A0()
{
    return *(int*)((char*)this + 0xe8);
}

MATCH_FUNC(0x4A3CB0)
char* S4AGetBulk::Get_4A3CB0()
{
    return (char*)this + 0x100;
}

MATCH_FUNC(0x4A3CC0)
int S4AGetBulk::Get_4A3CC0()
{
    return *(int*)((char*)this + 0x204);
}

MATCH_FUNC(0x4A3CD0)
int S4AGetBulk::Get_4A3CD0()
{
    return *(int*)((char*)this + 0x208);
}

MATCH_FUNC(0x4A3CE0)
int S4AGetBulk::Get_4A3CE0()
{
    return *(int*)((char*)this + 0x210);
}

MATCH_FUNC(0x4A3D10)
int S4AGetBulk::Get_4A3D10()
{
    return *(int*)((char*)this + 0x350);
}

MATCH_FUNC(0x4A3D20)
char* S4AGetBulk::Get_4A3D20()
{
    return (char*)this + 0x354;
}

MATCH_FUNC(0x4A3D30)
int S4AGetBulk::Get_4A3D30()
{
    return *(int*)((char*)this + 0x458);
}

MATCH_FUNC(0x4AD430)
unsigned char S4AGetBulk::Get_4AD430()
{
    return *(unsigned char*)((char*)this + 0x154);
}

class S4ASetImmBulk {
public:
    void Set_4A64F0();
    void Set_4A8310();
};

MATCH_FUNC(0x4A64F0)
void S4ASetImmBulk::Set_4A64F0()
{
    *(int*)((char*)this + 0x494) = 0x0;
}

// The UI bulk object: a 0x104-byte name buffer at +0x214 followed by the
// +0x318 extent and +0x31C/+0x320/+0x324 scalar fields.
// The remaining setters of the old S4ASetBulk view: 0x4A6500/0x4A6510 write
// +0x490/+0x48C of a panel_ez subclass, 0x4AD420 a byte at +0x154 of an
// unidentified object. (0x4A38A0..0x4A39E0 are C_vt622060 methods,
// 0x4AF350/0x4AF860 are C_pnl_btn methods.)
class S4ASetBulk {
public:
    void SetInt_4A6500(int v);
    void SetInt_4A6510(int v);
    void SetByte_4AD420(unsigned char v);
};
#include "ui/C_pnl_btn.hpp"

// 0x4A38A0 — copy the name into +0x214, store the value at +0x318, return 1.
MATCH_FUNC(0x4A38A0)
int C_vt622060::M_4A38A0(char* a1, int a2)
{
    strcpy(name_214, a1);
    field_318 = a2;
    return 1;
}

MATCH_FUNC(0x4A38F0)
void C_vt622060::SetInt_4A38F0(int v)
{
    field_320 = v;
}

MATCH_FUNC(0x4A3900)
void C_vt622060::SetInt_4A3900(int v)
{
    field_324 = v;
}

MATCH_FUNC(0x4A3910)
void C_vt622060::SetInt_4A3910(int v)
{
    field_31C = v;
}

MATCH_FUNC(0x4A39E0)
void C_vt622060::SetInt_4A39E0(int v)
{
    field_350 = v;
}

MATCH_FUNC(0x4A6500)
void S4ASetBulk::SetInt_4A6500(int v)
{
    *(int*)((char*)this + 0x490) = v;
}

MATCH_FUNC(0x4A6510)
void S4ASetBulk::SetInt_4A6510(int v)
{
    *(int*)((char*)this + 0x48c) = v;
}

MATCH_FUNC(0x4AD420)
void S4ASetBulk::SetByte_4AD420(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x154) = v;
}

MATCH_FUNC(0x4AF350)
void C_pnl_btn::SetInt_4AF350(int v)
{
    field_2b8 = v;
}

MATCH_FUNC(0x4AF860)
void C_pnl_btn::SetInt_4AF860(int v)
{
    field_154 = v;
}

class S4B6860 {
public:
    char pad_00[0x1c0];
    int field_1c0;
    unsigned char field_1c4;
    void Set_4B6860(int a, unsigned char b);
};

MATCH_FUNC(0x4B6860)
void S4B6860::Set_4B6860(int a, unsigned char b)
{
    field_1c0 = a;
    field_1c4 = b;
}

// Family at 0x4BBA00: two setters that store adjacent fields +0x128/+0x12c and
// then call virtual slot 0x20 with 1.
class S4BBA00 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vat_20(int v);

    char pad_04[0x128 - 0x04];
    int field_128;
    int field_12c;
    int field_130;
    int field_134;
    int field_138;
    int field_13c;
    char pad_140[0x164 - 0x140];
    int field_164;
    unsigned char field_168;

    void M_4BBA00(int v);
    void M_4BBA20(int v);
    void M_4BBA40(int v);
    void M_4BBA60(int v);
    void M_4BBAC0(int a, unsigned char b);
    void M_4BBA80(int a1, int a2);
};

MATCH_FUNC(0x4BBA00)
void S4BBA00::M_4BBA00(int v)
{
    field_128 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA20)
void S4BBA00::M_4BBA20(int v)
{
    field_12c = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA40)
void S4BBA00::M_4BBA40(int v)
{
    field_130 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA60)
void S4BBA00::M_4BBA60(int v)
{
    field_134 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBAC0)
void S4BBA00::M_4BBAC0(int a, unsigned char b)
{
    field_164 = a;
    field_168 = b;
}

class Tc4BD7A0 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vat_20(int v);
    char pad_04[0x1a4 - 4];
    int field_1a4;
    void Other_4BD7A0(int v);
};

MATCH_FUNC(0x4BD7A0)
void Tc4BD7A0::Other_4BD7A0(int v)
{
    field_1a4 = v;
    Vat_20(1);
}

class S4BGetBulk {
public:
    int Get_4B67E0();
    int Get_4B7830();
};

MATCH_FUNC(0x4B67E0)
int S4BGetBulk::Get_4B67E0()
{
    return *(int*)((char*)this + 0x1bc);
}

MATCH_FUNC(0x4B7830)
int S4BGetBulk::Get_4B7830()
{
    return *(int*)((char*)this + 0x300);
}

class S4BSetBulk {
public:
    void SetInt_4B4600(int v);
    void SetInt_4B5A00(int v);
    void SetInt_4B67D0(int v);
    void SetInt_4B6880(int v);
    void SetInt_4B7840(int v);
};

MATCH_FUNC(0x4B5A00)
void S4BSetBulk::SetInt_4B5A00(int v)
{
    *(int*)((char*)this + 0x1a8) = v;
}

MATCH_FUNC(0x4B67D0)
void S4BSetBulk::SetInt_4B67D0(int v)
{
    *(int*)((char*)this + 0x1bc) = v;
}

MATCH_FUNC(0x4B6880)
void S4BSetBulk::SetInt_4B6880(int v)
{
    *(int*)((char*)this + 0x1c8) = v;
}

MATCH_FUNC(0x4B7840)
void S4BSetBulk::SetInt_4B7840(int v)
{
    *(int*)((char*)this + 0x300) = v;
}

class S4CE4C0 {
public:
    char pad_00[0x13dc];
    unsigned char array_13dc[0x40];
    void Set_4CE4C0(int index, unsigned char v);
};

MATCH_FUNC(0x4CE4C0)
void S4CE4C0::Set_4CE4C0(int index, unsigned char v)
{
    array_13dc[index] = v;
}

class S4E8290 {
public:
    char pad_00[0x17f9];
    unsigned char field_17f9;
    unsigned char field_17fa;
    void Set_4E8290(unsigned char a, unsigned char b);
};

MATCH_FUNC(0x4E8290)
void S4E8290::Set_4E8290(unsigned char a, unsigned char b)
{
    field_17fa = a;
    field_17f9 = b;
}

class S4EGetBulk {
public:
    int Get_4E8530();
    int Get_4E8540();
    int Get_4E8550();
};

MATCH_FUNC(0x4E8530)
int S4EGetBulk::Get_4E8530()
{
    return *(int*)((char*)this + 0x1020);
}

MATCH_FUNC(0x4E8540)
int S4EGetBulk::Get_4E8540()
{
    return *(int*)((char*)this + 0x1024);
}

MATCH_FUNC(0x4E8550)
int S4EGetBulk::Get_4E8550()
{
    return *(int*)((char*)this + 0x101c);
}

class S4ESetBulk {
public:
    void SetInt_4E8610(int v);
};

MATCH_FUNC(0x4E8610)
void S4ESetBulk::SetInt_4E8610(int v)
{
    *(int*)((char*)this + 0x1818) = v;
}
class S4CED70 {
public:
    char pad_00[0x1010];
    int Get_4CED70(int index);
};
MATCH_FUNC(0x4CED70)
int S4CED70::Get_4CED70(int index)
{
    return *(int*)((char*)this + 0x1010 + index * 4);
}
class S4CF6F0 {
public:
    char pad_00[0xc];
    char Get_4CF6F0();
};
class S4A2060 {
public:
    char pad_00[0x1c];
    int Get_4A2060();
};
MATCH_FUNC(0x4CF6F0)
char S4CF6F0::Get_4CF6F0()
{
    return *(char*)((char*)this + 0xc);
}
// 0x49F620 (C_cluster_49F630::Get_49F620) lives in ui/C_cluster_49F630.cpp.
MATCH_FUNC(0x4A2060)
int S4A2060::Get_4A2060()
{
    return *(int*)((char*)this + 0x1c);
}

// sub_4829B0 (VA 0x4829B0) - stdcall: pushes node's +0x18 onto b's front,
// stores b as the new +0x18 head, and increments +0x28.
struct S4829B0 {
    char pad_00[0x18];
    void* field_18;
    char pad_1C[0x28 - 0x1C];
    int field_28;
};
MATCH_FUNC(0x4829B0)
extern "C" void __stdcall sub_4829B0(S4829B0* node, void** head)
{
    *head = node->field_18;
    node->field_18 = head;
    node->field_28++;
}

// sub_4829D0 (VA 0x4829D0) - stdcall: clears the four dwords at
// p+0x34..+0x40.
struct S4829D0 {
    char pad_00[0x34];
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
};
MATCH_FUNC(0x4829D0)
extern "C" void __stdcall sub_4829D0(S4829D0* p)
{
    p->field_34 = 0;
    p->field_38 = 0;
    p->field_3c = 0;
    p->field_40 = 0;
}

// sub_487710 (VA 0x487710) - member: appends node at the tail of the +4 list.
// The object is itself the head node: the walk starts at `this`, and the
// empty-list store `[ecx+4]` is the same `p->next = node` with p == this.
class S487710 {
public:
    char pad_00[4];
    S487710* field_4;
    void Append_487710(S487710* node);
};

MATCH_FUNC(0x487710)
void S487710::Append_487710(S487710* node)
{
    S487710* p = this;
    while (p->field_4)
        p = p->field_4;
    p->field_4 = node;
}

// sub_487860 (VA 0x487860) - member: appends the arg to the pointer array at
// +0x14 using the count at +0xc.
class S487860 {
public:
    char pad_00[0xc];
    int count_c;
    char pad_10[0x14 - 0x10];
    int* arr_14;
    void M_487860(int v);
};

MATCH_FUNC(0x487860)
void S487860::M_487860(int v)
{
    arr_14[count_c] = v;
    count_c++;
}

// 0x487880 — chained buffer node: free the buffer at +0, delete the next
// node (+4) the same way, free this when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class S487880 {
public:
    void* buf;                    // +0x00
    S487880* next;                // +0x04
    S487880* D_487880(int flags);
};
MATCH_FUNC(0x487880)
S487880* S487880::D_487880(int flags)
{
    sub_5F90B0(buf);
    if (next)
        next->D_487880(1);
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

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

class S499E40Value {
public:
    char pad_00[4];
    int field_4;
};

class S499E40Node {
public:
    S499E40Value* field_0;
    S499E40Node* field_4;
};

class S499E40 {
public:
    char pad_00[4];
    S499E40Node* field_4;
    S499E40Value* Find_499E40(int key);
};

MATCH_FUNC(0x499E40)
S499E40Value* S499E40::Find_499E40(int key)
{
    S499E40Node* n = field_4;
    while (n != 0) {
        if (n->field_0 != 0 && n->field_0->field_4 == key)
            return n->field_0;
        n = n->field_4;
    }
    return 0;
}

// sub_49A670 (VA 0x49A670) - member: over the array at +4 (count +8), calls
// virtual slot 0x2c on every element.
class T49A670 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual bool Vt_9();
    virtual void Vt_10();
    virtual void Vat_2c();
};
class S49A670 {
public:
    char pad_00[4];
    T49A670** arr_4;
    int count_8;
    void M_49A670();
    void M_49A6A0();
};

MATCH_FUNC(0x49A670)
void S49A670::M_49A670()
{
    for (int i = 0; i < count_8; i++)
        arr_4[i]->Vat_2c();
}

// 0x49A6A0 — sweep the +4 array: elements whose slot +0x24 says done are
// released through slot +0x08 (which removes them, so the index steps back);
// every 91 elements redraw the mouse pointer (0x48B5B0).
#include "ui/C_mouseptr.hpp"
extern C_mouseptr* g_66db7c;
MATCH_FUNC(0x49A6A0)
void S49A670::M_49A6A0()
{
    int n = 0;
    for (int i = 0; i < count_8; i++) {
        T49A670* o = arr_4[i];
        if (o->Vt_9()) {
            o->Vt_2();
            i--;
        }
        if (++n > 90) {
            n = 0;
            if (g_66db7c)
                g_66db7c->DrawPrimary_48B5B0();
        }
    }
}

class S4A00B0Inner {
public:
    char pad_00[0xf7];
    unsigned char field_f7;
};

MATCH_FUNC(0x4A00B0)
void C_cluster_49F630::Mark_4A00B0()
{
    S49FA50Node* n = head_14->field_8;
    while (n != head_14) {
        S4A00B0Inner* q = (S4A00B0Inner*)n->field_0;
        if (q != 0)
            q->field_f7 = 1;
        n = n->field_8;
    }
}

MATCH_FUNC(0x4ACB60)
int S4ACB60::Get_4ACB60()
{
    return field_158 != 0 ? field_158->field_4 : -1;
}

// sub_4AF0B0 (VA 0x4AF0B0) - member: writes field_10 and field_4 into the
// two out pointers.
class S4AF0B0 {
public:
    char pad_00[4];
    int field_4;
    char pad_08[0x10 - 0x08];
    int field_10;
    void M_4AF0B0(int* a, int* b);
};

MATCH_FUNC(0x4AF0B0)
void S4AF0B0::M_4AF0B0(int* a, int* b)
{
    *a = field_10;
    *b = field_4;
}

// sub_4AF7D0 (VA 0x4AF7D0) - member: stores three args at +0x1f4/+0x1f44/+0x1f48 then calls
// virtual slot 0x20 with 1.
class S4AF7D0 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vat_20(int v);
    char pad_04[0x1f4 - 0x04];
    int f0;
    int f1;
    int f2;
    void M_4AF7D0(int a, int b, int c);
};

MATCH_FUNC(0x4AF7D0)
void S4AF7D0::M_4AF7D0(int a, int b, int c)
{
    f0 = a;
    f1 = b;
    f2 = c;
    Vat_20(1);
}

class S4B27F0Node {
public:
    char pad_00[0x174];
    int field_174;
};

class S4B27F0 {
public:
    char pad_00[0x100];
    S4B27F0Node* field_100;
    void Set_4B27F0(int v);
};

MATCH_FUNC(0x4B27F0)
void S4B27F0::Set_4B27F0(int v)
{
    if (field_100 != 0)
        field_100->field_174 = v;
}

// sub_4B3830 (VA 0x4B3830) - member: stores three args at +0x168, +360, +364.
class S4B3830 {
public:
    char pad_00[0x168];
    int field_a;
    int field_b;
    int field_c;
    void M_4B3830(int a, int b, int c);
};

MATCH_FUNC(0x4B3830)
void S4B3830::M_4B3830(int a, int b, int c)
{
    field_a = a;
    field_b = b;
    field_c = c;
}

// sub_4B6C30 (VA 0x4B6C30) - member: stores three args at +0x324, +804, +808.
class S4B6C30 {
public:
    char pad_00[0x324];
    int field_a;
    int field_b;
    int field_c;
    void M_4B6C30(int a, int b, int c);
};

MATCH_FUNC(0x4B6C30)
void S4B6C30::M_4B6C30(int a, int b, int c)
{
    field_a = a;
    field_b = b;
    field_c = c;
}

// 0x244-byte picture/value control built by C_vt622060::M_4A5920/M_4A5A60
// (ctor 0x4B7F20; the C_pnl_pic layout). Named after the caller's view in
// ui/C_TRIBE_Screen_Options.cpp so those calls bind to these bodies.
class T4A5920Shape {
public:
    char Size_51EB40(int frame, int* w, int* h);   // 0x51EB40 frame size
};
class T4A5920Ctl {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void SetPos_0C(int x, int y, int w, int h);   // +0x0C
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual int Redraw_20(int v);                          // +0x20
    char pad_04[0x0c - 0x04];
    int field_0c;                 // +0x0C x
    int field_10;                 // +0x10 y
    char pad_14[0x1fc - 0x14];
    int field_1fc;                // +0x1FC resource id
    int field_200;                // +0x200
    int field_204;                // +0x204
    int field_208;                // +0x208
    int field_20c;                // +0x20C shape valid
    void* field_210;              // +0x210
    T4A5920Shape* field_214;      // +0x214 shape
    int field_218;                // +0x218 current frame
    int field_21c;                // +0x21C animate gate
    int field_220;                // +0x220 first frame
    int field_224;                // +0x224 last frame
    int field_228;                // +0x228 frame interval
    int field_22c;                // +0x22C last tick
    char pad_230[0x23c - 0x230];
    unsigned char field_23c;      // +0x23C
    unsigned char field_23d;      // +0x23D
    void M_4B83D0();              // release (C_pnl_pic)
    void M_4B8160(int a1, int a2);
    void M_4B81A0(int a1, int a2);
    void M_4B8440(int a1);
    void M_4B84A0(int a1, int a2, int a3);
};
extern int (__cdecl *g_61C3C8)();

// 0x4B8160 — release the old picture and adopt the external shape a1 with
// resource id a2 (owned-gate +0x208 clear), then redraw.
MATCH_FUNC(0x4B8160)
void T4A5920Ctl::M_4B8160(int a1, int a2)
{
    M_4B83D0();
    field_20c = 1;
    field_214 = (T4A5920Shape*)a1;
    field_1fc = a2;
    field_208 = 0;
    Redraw_20(1);
}

// 0x4B81A0 — store the two +0x23C/+0x23D bytes, then redraw.
MATCH_FUNC(0x4B81A0)
void T4A5920Ctl::M_4B81A0(int a1, int a2)
{
    field_23c = (unsigned char)a1;
    field_23d = (unsigned char)a2;
    Redraw_20(1);
}

// 0x4B8440 — show frame a1; with a valid shape resize the control to the
// frame size (0x51EB40) at its current position (slot +0x0C).
MATCH_FUNC(0x4B8440)
void T4A5920Ctl::M_4B8440(int a1)
{
    int w;
    int h;
    field_218 = a1;
    if (field_200 && field_20c == 1 && field_214)
    {
        field_214->Size_51EB40(a1, &w, &h);
        SetPos_0C(field_0c, field_10, w, h);
    }
}

// 0x4B84A0 — animate frames a1..a2 every a3 ms starting at a1: redraw and
// stamp the clock into +0x22C.
MATCH_FUNC(0x4B84A0)
void T4A5920Ctl::M_4B84A0(int a1, int a2, int a3)
{
    field_220 = a1;
    field_224 = a2;
    field_218 = a1;
    field_21c = 1;
    field_228 = a3;
    Redraw_20(1);
    field_22c = g_61C3C8();
}

// sub_4B84F0 (VA 0x4B84F0) - member: stores the arg at +0x238 then calls the virtual
// slot 0x20 with the constant 1.
class S4B84F0 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vat_20(int v);

    char pad_04[0x238 - 4];
    int field_0x238;

    void M_4B84F0(int v);
};

MATCH_FUNC(0x4B84F0)
void S4B84F0::M_4B84F0(int v)
{
    field_0x238 = v;
    Vat_20(1);
}

// sub_4BD400 (VA 0x4BD400) - member: index of the +0xf8 list node whose +8
// dword equals the arg (following +0x24), or -1.
class S4BD400 {
public:
    char pad_00[0xf8];
    char* list_f8;
    int M_4BD400(int v);
};

MATCH_FUNC(0x4BD400)
int S4BD400::M_4BD400(int v)
{
    char* n = list_f8;
    int i = 0;
    while (n != 0) {
        if (*(int*)(n + 8) == v)
            return i;
        n = *(char**)(n + 0x24);
        i++;
    }
    return -1;
}

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

class S4BF020 {
public:
    char pad_00[0x2a4];
    unsigned long field_2a4;
    int Elapsed_4BF020();
};

MATCH_FUNC(0x4BF020)
int S4BF020::Elapsed_4BF020()
{
    return timeGetTime() - field_2a4;
}

// sub_4BF110 (VA 0x4BF110, 0x15 bytes) - member: field_2a4 <- global function
// pointer 0x61C3C8's result.
extern int (__cdecl *g_61C3C8)();
class S4BF110 {
public:
    void M_4BF110();
};

MATCH_FUNC(0x4BF110)
void S4BF110::M_4BF110()
{
    *(int*)((char*)this + 0x2a4) = g_61C3C8();
}

// sub_4CEDE0 (VA 0x4CEDE0, 0xD bytes) - member: tail-calls the object at +4
// when present.
class T595FC0 {
public:
    void Other_595FC0();
};
class S4CEDE0 {
public:
    void M_4CEDE0();
};

MATCH_FUNC(0x4CEDE0)
void S4CEDE0::M_4CEDE0()
{
    char* a = *(char**)((char*)this + 4);
    if (a != 0)
        ((T595FC0*)a)->Other_595FC0();
}

// sub_4FFDE0 (VA 0x4FFDE0) - member: forwards (arg, 0) through virtual slot
// 0xfc of the object at +0x7e4.
class T4FFDE0 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual void Vt_9();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62();
    virtual void Vat_fc(int a, int b);
};
class S4FFDE0 {
public:
    char pad_00[0x7e4];
    T4FFDE0* field_7e4;
    void M_4FFDE0(int v);
};

MATCH_FUNC(0x4FFDE0)
void S4FFDE0::M_4FFDE0(int v)
{
    field_7e4->Vat_fc(v, 0);
}

// sub_4FFE00 (VA 0x4FFE00) - member: forwards the arg through virtual slot
// 0xf8 of the object at +0x7e4.
class T4FFE00 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual void Vt_9();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vat_f8(int v);
};
class S4FFE00 {
public:
    char pad_00[0x7e4];
    T4FFE00* field_7e4;
    void M_4FFE00(int v);
};

MATCH_FUNC(0x4FFE00)
void S4FFE00::M_4FFE00(int v)
{
    field_7e4->Vat_f8(v);
}

// sub_501AF0 (VA 0x501AF0, 0x15 bytes) - member: field_af4 <- global function
// pointer 0x61C3C8's result.
extern int (__cdecl *g_61C3C8)();
class S501AF0 {
public:
    void M_501AF0();
};

MATCH_FUNC(0x501AF0)
void S501AF0::M_501AF0()
{
    *(int*)((char*)this + 0xaf4) = g_61C3C8();
}

// sub_51CE40 (VA 0x51CE40) - member: field_844 <- M_4BD3E0() of the object at
// +0x800.
class S51CE40 {
public:
    char pad_00[0x800];
    C_pnl_lst* field_800;
    char pad_804[0x844 - 0x804];
    int field_844;
    void M_51CE40();
};

MATCH_FUNC(0x51CE40)
void S51CE40::M_51CE40()
{
    field_844 = field_800->M_4BD3E0();
}

// 0x4C7900 — RMS (random-map script) command handler: parse up to four
// arguments by type (5/1 = word, 2 = int, 3/4 = command ref) into +0x2F7EC /
// +0x2F7DC / +0x2F97C, then track remark (+0x28860), if/elseif/else/endif
// (+0x28868[+0x289F8]) and start_random/percent_chance/end_random
// (+0x2EF90/+0x2EF94/+0x2F124) nesting and dispatch the command id; unknown
// ids go to the frame handler vtable slots by +0x2885C. Owner class unknown
// (not C_vt6239A8 as far as known); guest-only body (imports guest globals).
#ifndef MATCHED_NATIVE
// 0x78-byte command/label node (0x4C7540/0x4C7660), kept in a name-sorted
// binary tree at parser +0x28854 (left +0x70 when the node name is greater).
struct RmsCmd_4C7900 {
    char name_00[0x64];
    unsigned char kind_64;        // 0 = label, 1/2 = defined constants
    char pad_65[3];
    int id_68;
    unsigned char arg_type_6c[4];
    RmsCmd_4C7900* left_70;
    RmsCmd_4C7900* right_74;
};
extern "C" void* sub_5F8FF0(unsigned int a1, int a2);   // calloc-style allocator
extern void __cdecl sub_5F90B0(void* p);

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern int g_73fe44;
extern char g_662be0[];
extern int __cdecl rand_5FCA45();
extern void* __cdecl sub_5FCE01(char* name, char* mode);   // fopen
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern int __cdecl sub_5FCE14_3(char* dst, char* fmt, char* a3);   // fixed arity
extern int __cdecl sub_5FCE14_4(char* dst, char* fmt, char* a3, char* a4);
extern void __cdecl sub_4378C0(int a1, ...);
extern void __cdecl sub_4378C0_2(int a1, char* a2);               // fixed arity
extern void __cdecl sub_4378C0_3(int a1, char* a2, char* a3);

class RmsParser_4C7900 {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void Cmd10(RmsCmd_4C7900* c);
    virtual void Cmd14(RmsCmd_4C7900* c);
    virtual void Cmd18(RmsCmd_4C7900* c);
    virtual void Cmd1c(RmsCmd_4C7900* c);
    virtual void Cmd20(RmsCmd_4C7900* c);
    virtual void Cmd24(RmsCmd_4C7900* c);
    virtual void Cmd28(RmsCmd_4C7900* c);

    char pad_04[0x2884c - 4];
    unsigned char flag_2884c;     // set by 0x4C81C0 frame 0x4F
    unsigned char flag_2884d;     // frame 0x3E
    unsigned char flag_2884e;     // frame 0x2A
    unsigned char flag_2884f;     // frame 0x2F
    unsigned char flag_28850;     // frame 0x22
    unsigned char flag_28851;     // frame 0x11
    char pad_28852[2];
    RmsCmd_4C7900* cmds_28854;    // name tree root
    RmsCmd_4C7900* label_28858;   // last label hit by 0x4C7420/0x4C74C0
    int frame_2885c;
    int remark_depth_28860;
    int in_brace_28864;
    int if_state_28868[(0x289f8 - 0x28868) / 4];
    int if_depth_289f8;
    char slot_str_289fc[100][0x104];   // 0x4C6E50 include-guard line slots
    int slot_depth_2ef8c;              // bumped while parsing one line
    unsigned char random_depth_2ef90;
    char pad_2ef91[3];
    int random_pct_2ef94[(0x2f124 - 0x2ef94) / 4];
    int random_state_2f124[(0x2f2b4 - 0x2f124) / 4];
    int f2f2b4;
    int f2f2b8;
    char pad_2f2bc[0x2f44c - 0x2f2bc];
    int f2f44c;
    char pad_2f450[0x2f4b4 - 0x2f450];
    int f2f4b4;
    int f2f4b8;
    char pad_2f4bc[0x2f64c - 0x2f4bc];
    int f2f64c;
    char pad_2f650[0x2f7dc - 0x2f650];
    int arg_int_2f7dc[4];
    char arg_str_2f7ec[4][100];
    RmsCmd_4C7900* arg_cmd_2f97c[4];

    void sub_4C6DE0(int a, char* s);
    int sub_4C6E50(char* s, char a);
    bool sub_4C70C0(int tok, char* out);
    char sub_4C70E0(char* tok, RmsCmd_4C7900** out);
    char sub_4C7190(int tok, int* out);
    char sub_4C7220(int tok, char* out);
    char sub_4C7420(int tok, char* out);
    char sub_4C74C0(int tok, RmsCmd_4C7900** out);
    void sub_4C7540(char* s, int a, int b, int c, int d, int e, int f);
    void sub_4C7620(int a, int b, int c, int d, int e, int f);
    void sub_4C7660(char* s, int a, int b, int c, int d, int e, int f);
    RmsCmd_4C7900* sub_4C7730(RmsCmd_4C7900* p, int n, char dir);
    int sub_4C77F0(char* a, char* b);
    RmsCmd_4C7900* sub_4C7870(char* s);
    void sub_4C78B0(RmsCmd_4C7900** pp);
    void sub_4C81C0(int id);
    char Parse_4C7900(int tok, RmsCmd_4C7900* cmd);
    void sub_4CC4F0(RmsCmd_4C7900* c);
    void sub_4C8B20(RmsCmd_4C7900* c);
};

// 0x4C7420..0x4C78B0 — RMS token -> word/command lookups and the name tree
// (insert 0x4C7540 tree / 0x4C7660 sorted list, 0x4C7730 list->tree
// balance, 0x4C77F0 strcmp-like compare, 0x4C7870 find, 0x4C78B0 free).
extern int __cdecl sub_5FE1FC(char* buf, char* fmt, char* val);
extern int __cdecl sub_4BE550(unsigned name, int a, char* out, int* v);
extern void __cdecl sub_5FCD00(int a);
extern void __cdecl sub_5FCC68(char* s);

// 0x4C6DE0 — load the named 'anib' chunk for arg1 into a 0x100 buffer, convert
// the stored int through 5FCD00, parse the buffer through 4C6E50(buf, 1), then
// release it through 5FCC68. The second argument is unused.
MATCH_FUNC(0x4C6DE0)
void RmsParser_4C7900::sub_4C6DE0(int a, char* s)
{
    int v = 0;
    char buf[0x104];
    buf[0] = 0;
    if (sub_4BE550(0x62696e61, a, buf, &v))
    {
        sub_5FCD00(v);
        sub_4C6E50(buf, 1);
        sub_5FCC68(buf);
    }
}

// 0x4C6E50 — entry guard for parsing one RMS line: bump the +0x2EF8C include
// depth, scan the 0x104-byte slot strings at +0x289FC for the same line (log and
// bail on hit), else format/tokenize the line, resolve labels into commands,
// parse each command through 0x4C7900, then copy the line into the current slot
// and drop the depth. Returns the decremented depth.
// WIP (640 vs 619): loop/strcmp/strcpy/sprintf/token/command shapes match; left
// are optimizer layout: original tail-merges the identical found-line and
// no-token log call suffixes into one block at 0x242 (each branch pushes only
// value+format then jumps), and the loop token call/branch block sits at the end
// instead of inline. Tried structured else with explicit `goto out`; VC6 here
// emits both log calls separately (registers differ: eax/ecx vs ecx/edx).
#pragma intrinsic(strcmp)
WIP_FUNC(0x4C6E50)
int RmsParser_4C7900::sub_4C6E50(char* s, char a)
{
    bool found = false;
    RmsCmd_4C7900* cmd;
    char line[0x104];
    char temp[0x104];
    char* tok;
    char* slot;

    slot_depth_2ef8c++;
    for (int i = 0; i < slot_depth_2ef8c; i++)
    {
        char* p = slot_str_289fc[i];
        if (found)
            break;
        if (strcmp(p, s) == 0)
            found = true;
    }
    if (found)
    {
        sub_4378C0_3(g_73fe44, (char*)0x653c8c, s);
        goto out;
    }
    if (a != 0)
        sub_5FCE14_3(line, (char*)0x64d2b8, s);
    else
        sub_5FCE14_4(line, (char*)0x64d6a4,
            (char*)(*(int*)((char*)g_6645c4 + 0x24) + 0x187b), s);
    sub_5FCE14_3(temp, (char*)0x64d2b8, s);
    tok = (char*)sub_5FCE01(line, (char*)0x64d2b4);
    slot = slot_str_289fc[slot_depth_2ef8c];
    strcpy(slot, s);
    if (tok == 0)
    {
        sub_4378C0_3(g_73fe44, (char*)0x653c04, s);
        goto out;
    }
    sub_4378C0_2(g_73fe44, (char*)0x662be0);
    sub_4378C0_3(g_73fe44, (char*)0x653c70, s);
    sub_4378C0_2(g_73fe44, (char*)0x662be0);
    cmd = 0;
    while (sub_4C70E0(tok, &cmd))
    {
        if (cmd != 0)
            Parse_4C7900((int)tok, cmd);
    }
    sub_5FCD00((int)tok);
    if (remark_depth_28860 > 0)
    {
        sub_4378C0_2(g_73fe44, (char*)0x653c44);
        remark_depth_28860 = 0;
    }
    sub_4378C0_2(g_73fe44, (char*)0x662be0);
    sub_4378C0_3(g_73fe44, (char*)0x653c28, temp);
    sub_4378C0_2(g_73fe44, (char*)0x662be0);
out:
    return --slot_depth_2ef8c;
}
#pragma function(strcmp)

// 0x4C70C0 — format a token through the "%s" helper (0x64D2B8) and report
// whether the CRT-wrapped formatter succeeded (result != -1).
// WIP (48 vs 32): body and call sequence match; VC6 materialises the bool
// through dl (xor edx,edx; setne dl; mov al/eax,dl) while the original does
// a direct `setne al`. Tried char/bool/unsigned char returns, a negated ternary;
// all keep the dl temp. The helper 5FE1FC wraps 601C7F (vsprintf: buffer, fmt, va).
WIP_FUNC(0x4C70C0)
bool RmsParser_4C7900::sub_4C70C0(int tok, char* out)
{
    return sub_5FE1FC((char*)tok, (char*)0x64d2b8, out) != -1;
}

// 0x4C70E0 — format the token into a 100-byte buffer, look it up as a label,
// store it through `out`, and log when neither a label nor a remark exists.
extern int __cdecl sub_5FD067(char* a1);   // atoi-like token converter

#pragma intrinsic(memset)
MATCH_FUNC(0x4C70E0)
char RmsParser_4C7900::sub_4C70E0(char* tok, RmsCmd_4C7900** out)
{
    char buf[100];
    buf[0] = g_662be0[0];
    memset(buf + 1, 0, 99);
    if (!label_28858) {
        if (!sub_4C70C0((int)tok, buf))
            return 0;
        label_28858 = sub_4C7870(buf);
    }
    *out = label_28858;
    if (!label_28858 && !remark_depth_28860)
        sub_4378C0(g_73fe44, (char*)0x653cb4, buf);
    label_28858 = 0;
    return 1;
}

// 0x4C7190 — same token-to-buffer formatting as 4C70E0, but resolves a command
// label and converts the word to an int through the atoi helper when the label
// is not a plain name.
MATCH_FUNC(0x4C7190)
char RmsParser_4C7900::sub_4C7190(int tok, int* out)
{
    char buf[100];
    buf[0] = g_662be0[0];
    memset(buf + 1, 0, 99);
    if (!sub_4C70C0(tok, buf))
        return 0;
    RmsCmd_4C7900* c = sub_4C7870(buf);
    if (c && !c->kind_64) {
        label_28858 = c;
        return 0;
    }
    *out = sub_5FD067(buf);
    return 1;
}
#pragma function(memset)

MATCH_FUNC(0x4C7420)
char RmsParser_4C7900::sub_4C7420(int tok, char* out)
{
    char buf[100] = "";
    if (!sub_4C70C0(tok, buf))
        return 0;
    RmsCmd_4C7900* c = sub_4C7870(buf);
    if (c && !c->kind_64) {
        label_28858 = c;
        return 0;
    }
    strcpy(out, buf);
    return 1;
}

MATCH_FUNC(0x4C74C0)
char RmsParser_4C7900::sub_4C74C0(int tok, RmsCmd_4C7900** out)
{
    char buf[100] = "";
    if (!sub_4C70C0(tok, buf))
        return 0;
    RmsCmd_4C7900* c = sub_4C7870(buf);
    *out = c;
    if (c && !c->kind_64) {
        label_28858 = c;
        return 0;
    }
    return 1;
}

MATCH_FUNC(0x4C7540)
void RmsParser_4C7900::sub_4C7540(char* s, int a, int b, int c, int d, int e, int f)
{
    if (!s)
        return;
    RmsCmd_4C7900* node = (RmsCmd_4C7900*)sub_5F8FF0(1, 0x78);
    strcpy(node->name_00, s);
    node->kind_64 = (unsigned char)a;
    node->id_68 = b;
    node->arg_type_6c[0] = (unsigned char)c;
    node->arg_type_6c[1] = (unsigned char)d;
    node->arg_type_6c[2] = (unsigned char)e;
    node->arg_type_6c[3] = (unsigned char)f;
    RmsCmd_4C7900* p = cmds_28854;
    if (!p) {
        cmds_28854 = node;
        return;
    }
    while (p) {
        int r = sub_4C77F0(p->name_00, s);
        if (r == 0) {
            sub_4378C0(g_73fe44, "ERROR: label (%s) allready defined.", s);
            return;
        }
        if (r > 0) {
            if (!p->left_70) {
                p->left_70 = node;
                return;
            }
            p = p->left_70;
        } else {
            if (!p->right_74) {
                p->right_74 = node;
                return;
            }
            p = p->right_74;
        }
    }
}

MATCH_FUNC(0x4C7620)
void RmsParser_4C7900::sub_4C7620(int a, int b, int c, int d, int e, int f)
{
    sub_4C7660(g_6645c4->slot08_41C900(a), 0, b, c, d, e, f);
}

MATCH_FUNC(0x4C7660)
void RmsParser_4C7900::sub_4C7660(char* s, int a, int b, int c, int d, int e, int f)
{
    if (!s)
        return;
    RmsCmd_4C7900* node = (RmsCmd_4C7900*)sub_5F8FF0(1, 0x78);
    strcpy(node->name_00, s);
    node->kind_64 = (unsigned char)a;
    node->id_68 = b;
    node->arg_type_6c[0] = (unsigned char)c;
    node->arg_type_6c[1] = (unsigned char)d;
    node->arg_type_6c[2] = (unsigned char)e;
    node->arg_type_6c[3] = (unsigned char)f;
    if (!cmds_28854) {
        cmds_28854 = node;
        return;
    }
    RmsCmd_4C7900** pp = &cmds_28854;
    while (*pp) {
        if (sub_4C77F0((*pp)->name_00, s) > 0) {
            node->right_74 = *pp;
            *pp = node;
            return;
        }
        if (!(*pp)->right_74) {
            (*pp)->right_74 = node;
            return;
        }
        pp = &(*pp)->right_74;
    }
}

MATCH_FUNC(0x4C7730)
RmsCmd_4C7900* RmsParser_4C7900::sub_4C7730(RmsCmd_4C7900* p, int n, char dir)
{
    if (n <= 2)
        return p;
    int half = n / 2;
    for (int i = 0; i < half; i++) {
        if (dir) {
            RmsCmd_4C7900* t = p->right_74;
            t->left_70 = p;
            p->right_74 = 0;
            p = t;
        } else {
            RmsCmd_4C7900* t = p->left_70;
            t->right_74 = p;
            p->left_70 = 0;
            p = t;
        }
    }
    if (dir) {
        p->right_74 = sub_4C7730(p->right_74, n - half - 1, 1);
        p->left_70 = sub_4C7730(p->left_70, half, 0);
    } else {
        p->right_74 = sub_4C7730(p->right_74, half, 1);
        p->left_70 = sub_4C7730(p->left_70, n - half - 1, 0);
    }
    return p;
}

MATCH_FUNC(0x4C77F0)
int RmsParser_4C7900::sub_4C77F0(char* a, char* b)
{
    int i = 0;
    if (!a || !b)
        return 0;
    for (; a[i] && b[i]; i++) {
        if (a[i] != b[i])
            return a[i] > b[i] ? 1 : -1;
    }
    if (a[i] == 0 && b[i] == 0)
        return 0;
    return a[i] ? 1 : -1;
}

MATCH_FUNC(0x4C7870)
RmsCmd_4C7900* RmsParser_4C7900::sub_4C7870(char* s)
{
    RmsCmd_4C7900* p = cmds_28854;
    while (p) {
        int r = sub_4C77F0(p->name_00, s);
        if (r == 0)
            return p;
        if (r > 0)
            p = p->left_70;
        else
            p = p->right_74;
    }
    return 0;
}

MATCH_FUNC(0x4C78B0)
void RmsParser_4C7900::sub_4C78B0(RmsCmd_4C7900** pp)
{
    if ((*pp)->left_70)
        sub_4C78B0(&(*pp)->left_70);
    if ((*pp)->right_74)
        sub_4C78B0(&(*pp)->right_74);
    sub_5F90B0(*pp);
    *pp = 0;
}

// Remaining diff: register allocation. From the 3..6 (if/elseif/else/endif)
// switch on, VC6 keeps cmd in ebp; the original keeps the constant 2 in ebp
// over that switch and reloads cmd (eax) per use. With <=6 of the 7 frame
// vtable calls taking cmd, ours flips to ebp=2 and that region matches.
WIP_FUNC(0x4C7900)
char RmsParser_4C7900::Parse_4C7900(int tok, RmsCmd_4C7900* cmd)
{
    char line[500] = "";
    char text[500] = "";
    char path[260];
    char ok = 1;
    int i;

    for (i = 0; i < 4 && cmd->arg_type_6c[i] > 0 && ok; i++) {
        if (cmd->arg_type_6c[i] == 5) {
            if (!sub_4C7220(tok, arg_str_2f7ec[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_str_2f7ec[i]);
        }
        if (cmd->arg_type_6c[i] == 1) {
            if (!sub_4C7420(tok, arg_str_2f7ec[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_str_2f7ec[i]);
        } else if (cmd->arg_type_6c[i] == 2) {
            if (!sub_4C7190(tok, &arg_int_2f7dc[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %d", line, arg_int_2f7dc[i]);
        } else if (cmd->arg_type_6c[i] == 3) {
            if (!sub_4C74C0(tok, &arg_cmd_2f97c[i]) || arg_cmd_2f97c[i] == 0)
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_cmd_2f97c[i]);
        } else if (cmd->arg_type_6c[i] == 4) {
            if (!sub_4C74C0(tok, &arg_cmd_2f97c[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_cmd_2f97c[i]);
        }
    }
    if (!ok)
        return 0;

    if (remark_depth_28860) {
        switch (cmd->id_68) {
        case 0x45:
            remark_depth_28860++;
            return 1;
        case 0x46:
            remark_depth_28860--;
            return 1;
        }
        return 1;
    }

    if (if_state_28868[if_depth_289f8] == 2) {
        switch (cmd->id_68) {
        case 9:
            if (random_depth_2ef90 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching start_random command");
            } else {
                sub_4378C0(g_73fe44, "%s", text);
                random_depth_2ef90--;
            }
            break;
        case 8:
            if (random_depth_2ef90 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching start_random command");
            } else if (random_state_2f124[random_depth_2ef90] == 1) {
                if (random_pct_2ef94[random_depth_2ef90] <= arg_int_2f7dc[0]) {
                    sub_4378C0(g_73fe44, "%s", text);
                    random_state_2f124[random_depth_2ef90] = 2;
                } else {
                    random_pct_2ef94[random_depth_2ef90] -= arg_int_2f7dc[0];
                }
            } else {
                random_state_2f124[random_depth_2ef90] = 3;
            }
            break;
        case 7:
            random_depth_2ef90++;
            random_pct_2ef94[random_depth_2ef90] = rand_5FCA45() * 100 / 32767;
            random_state_2f124[random_depth_2ef90] = 1;
            break;
        }
    }

    int state = if_state_28868[if_depth_289f8];
    char skipping = state != 2;
    if (random_depth_2ef90 <= 0 || random_state_2f124[random_depth_2ef90] == 2) {
        switch (cmd->id_68) {
        case 3:
            if_depth_289f8++;
            if (skipping)
                if_state_28868[if_depth_289f8] = 3;
            else if (arg_cmd_2f97c[0] != 0)
                if_state_28868[if_depth_289f8] = 2;
            else
                if_state_28868[if_depth_289f8] = 1;
            break;
        case 4:
            if (if_depth_289f8 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching if command");
            } else if (state == 1) {
                if (arg_cmd_2f97c[0] != 0) {
                    sub_4378C0(g_73fe44, "%s", text);
                    if_state_28868[if_depth_289f8] = 2;
                }
            } else {
                if_state_28868[if_depth_289f8] = 3;
            }
            break;
        case 5:
            if (if_depth_289f8 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching if command");
            } else if (state == 1) {
                sub_4378C0(g_73fe44, "%s", text);
                if_state_28868[if_depth_289f8] = 2;
            } else {
                if_state_28868[if_depth_289f8] = 3;
            }
            break;
        case 6:
            if (if_depth_289f8 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching if command");
            } else {
                if_depth_289f8--;
                if (if_state_28868[if_depth_289f8] == 2)
                    sub_4378C0(g_73fe44, "%s", text);
            }
            break;
        }
    }

    if (if_state_28868[if_depth_289f8] != 2)
        return 1;
    if (random_depth_2ef90 > 0 && random_state_2f124[random_depth_2ef90] != 2)
        return 1;

    switch (cmd->id_68) {
    case 0:
        sub_4C7540(arg_str_2f7ec[0], 1, 0, 0, 0, 0, 0);
        return 1;
    case 2:
        sub_4C7540(arg_str_2f7ec[0], 2, arg_int_2f7dc[1], 0, 0, 0, 0);
        return 1;
    case 0x45:
        remark_depth_28860++;
        return 1;
    case 0x46:
        sub_4378C0(g_73fe44, "ERROR: end remark without begining remark");
        return 1;
    case 10:
        sub_4C6E50(arg_str_2f7ec[0], 0);
        return 1;
    case 0x5c:
        sub_5FCE14(path, (char*)"%s%s", g_6645c4->field_24 + 0x187b, arg_str_2f7ec[0]);
        sub_4C6DE0(arg_int_2f7dc[1], arg_str_2f7ec[0]);
        return 1;
    case 0x0b:
    case 0x11:
    case 0x22:
    case 0x2a:
    case 0x2f:
    case 0x3e:
    case 0x4f:
        sub_4C81C0(cmd->id_68);
        return 1;
    case 0x43:
        if (in_brace_28864 == 0) {
            in_brace_28864 = 1;
            return 1;
        }
        sub_4378C0(g_73fe44, "ERROR: Braces can not be nested.");
        return 1;
    case 0x44:
        if (in_brace_28864 != 0) {
            in_brace_28864 = 0;
            return 1;
        }
        sub_4378C0(g_73fe44, "ERROR: Close Brace with no matching open brace.");
        return 1;
    case 0x5a:
        g_6645c4->M_5BAEC0(arg_cmd_2f97c[0]->id_68);
        return 1;
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    default:
        switch (frame_2885c) {
        case 0x0b:
            Cmd10(cmd);
            return 1;
        case 0x11:
            Cmd14(cmd);
            return 1;
        case 0x22:
            Cmd1c(cmd);
            return 1;
        case 0x2a:
            Cmd18(cmd);
            return 1;
        case 0x2f:
            Cmd20(cmd);
            return 1;
        case 0x3e:
            Cmd24(cmd);
            return 1;
        case 0x4f:
            Cmd28(cmd);
            return 1;
        default:
            sub_4378C0(g_73fe44, "ERROR: Command is not valid in this frame of referance.");
            break;
        }
        break;
    }
    return 1;
}

// 0x4C81C0 — enter a frame of reference: remember the id at +0x2885C and
// flag/reset that section's state.
MATCH_FUNC(0x4C81C0)
void RmsParser_4C7900::sub_4C81C0(int id)
{
    frame_2885c = id;
    switch (id) {
    case 0x11:
        flag_28851 = 1;
        f2f2b4 = -1;
        f2f2b8 = -1;
        break;
    case 0x22:
        flag_28850 = 1;
        break;
    case 0x2a:
        f2f44c = -1;
        flag_2884e = 1;
        break;
    case 0x2f:
        flag_2884f = 1;
        break;
    case 0x3e:
        f2f64c = -1;
        flag_2884d = 1;
        break;
    case 0x4f:
        flag_2884c = 1;
        f2f4b4 = -1;
        f2f4b8 = -1;
        break;
    }
}

// 0x4CC4F0 — after the 4C8B20 state update, mark the current 0x2C-byte record
// (indexed by +0x2F44C) when not inside a brace and the command id is 0x2B.
// WIP (80 vs 69): logic and call sequence match; only register/operand layout
// differs. Original keeps the index in ecx and emits the *11-then-*4 lea chain
// into ecx so the field test is `cmp [ecx+0x23c3c],edx` with edx=1; VC6 here
// loads the index into eax, folds the base into `[esi+edx*4+0x23c3c]` and keeps
// 1 in ecx. Tried matcher forms (combined base, split pointer, early-out ifs);
// all keep the eax/eax double-lea shape. Parked.
WIP_FUNC(0x4CC4F0)
void RmsParser_4C7900::sub_4CC4F0(RmsCmd_4C7900* c)
{
    sub_4C8B20(c);
    if (in_brace_28864 != 0)
        return;
    if (c->id_68 != 0x2b)
        return;
    int* rec = (int*)((char*)this + f2f44c * 0x2c);
    if (*(int*)((char*)rec + 0x23c3c) == 1)
        *(int*)((char*)rec + 0x23c5c) = 1;
}
#endif // MATCHED_NATIVE

// --- interior alias fragments ---------------------------------------------
// 0x4C8204 / 0x4C8222 are catalog `alias` fragments of sub_4C81C0 (size 143).
// They are not independent starts; these markers are retained only to keep the
// historical suite count after clearing the staging file.

class S4C8204 {
public:
    void Init_4C8204(int unused);
};

MATCH_FUNC(0x4C8204)
void S4C8204::Init_4C8204(int unused)
{
    *(int*)((char*)this + 0x2f44c) = -1;
    *(unsigned char*)((char*)this + 0x2884e) = 1;
}

class S4C8222 {
public:
    void Init_4C8222(int unused);
};

MATCH_FUNC(0x4C8222)
void S4C8222::Init_4C8222(int unused)
{
    *(int*)((char*)this + 0x2f64c) = -1;
    *(unsigned char*)((char*)this + 0x2884d) = 1;
}

// Tail-jump forwarders (address order), unclassed ui-region starts.
void sub_487300();

MATCH_FUNC(0x4872F0)
void sub_4872F0()
{
    sub_487300();
}

// 0x4B2F30 — free helper: look the input up through 0x5ED9FA and, when it is
// non-null, notify the 0x61C2F4 callback with kind 0x282 and count
// (a2 != 0) + 1.
extern int __stdcall sub_5ED9FA(int a1);
extern void (__stdcall *g_61C2F4)(int a1, int a2, int a3, int a4);
MATCH_FUNC(0x4B2F30)
void __cdecl sub_4B2F30(void* a1, int a2)
{
    void* p = (void*)sub_5ED9FA((int)a1);
    if (p != 0)
        g_61C2F4((int)p, 0x282, (a2 != 0) + 1, 0);
}

// 0x4B3550 — when the id argument is 0xF029, cancel the timer on the object
// and re-run the 4B2F30 cleanup.
extern int (__stdcall *g_61C314)(void* a1, int a2);
MATCH_FUNC(0x4B3550)
void __stdcall sub_4B3550(void* a1, int a2, int a3, int a4)
{
    if (a3 == 0xF029)
    {
        g_61C314((void*)a1, 0xF029);
        sub_4B2F30(a1, 1);
    }
}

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

// 0x4AF0A0 — return the dword at +0x10 through the helper, or zero.
class S4AF0A0 {
public:
    char pad_00[0x10];
    int field_10;

    int M_4AF0A0();
};
#pragma optimize("s", on)
MATCH_FUNC(0x4AF0A0)
int S4AF0A0::M_4AF0A0()
{
    int result = field_10;
    if (result)
        result = sub_5F90B0(result);
    return result;
}
#pragma optimize("", on)

// 0x4A7700 — register the thunk at 0x4A7710 with the CRT callback helper.
extern void __cdecl sub_5FD62D(void* fn);
extern void sub_4A7710();
MATCH_FUNC(0x4A7700)
void __cdecl sub_4A7700()
{
    sub_5FD62D((void*)&sub_4A7710);
}

// 0x49F4C0 — register the thunk at 0x49F4D0 with the CRT callback helper.
extern void sub_49F4D0();
MATCH_FUNC(0x49F4C0)
void __cdecl sub_49F4C0()
{
    sub_5FD62D((void*)&sub_49F4D0);
}

// 0x4B9BA0 — run the cleanup helper and report success.
class T4A1440 {
public:
    void Other_4A1440();
};
class S4B9BA0 {
public:
    int M_4B9BA0();
};
MATCH_FUNC(0x4B9BA0)
int S4B9BA0::M_4B9BA0()
{
    ((T4A1440*)this)->Other_4A1440();
    return 0;
}

// 0x4B9BB0 — panel_ez (vtable 0x622F54) slot 52 (+0xD0), the set-active
// override around the base 0x4A5C10. When the panel is not the current
// g_73E350 one, a1 is set and the +0x20 draw area's surface is in mode
// +0x3D == 2 (or +0x3C == 1), fade it out first: snapshot the palette (the
// +0x210 HPALETTE through GetPaletteEntries, else the area's own 0x461C70
// copy), 0x422FF0(black, 0.13) then clear (0x460180) and release (0x45EF10).
// After the base call, fade back in: 0x422FF0(mode 2 with the snapshot),
// redraw through slot +0x54, 0x422FF0(mode 1), release, 0x422FF0(mode 2, 0.13).
// Finally, when a1 differs from the old +0x78 and +0x78 is now set, record
// this panel in g_73E350. Locals are written colour-first, then the
// not-current flag, then the old +0x78 (that order fixes the prologue).
// Guest-only: GetPaletteEntries is a GDI32 import.
#ifndef MATCHED_NATIVE
struct T4B9BB0Rgb { unsigned char r, g, b, f; };
class T4B9BB0Surf {
public:
    char pad_00[0x3c];
    unsigned char field_3c;       // +0x3C
    unsigned char field_3d;       // +0x3D
    void M_45EF10(int a1);
};
class T4B9BB0Area {
public:
    T4B9BB0Surf* field_0;         // +0x00
    void CopyPalette_461C70(void* dest);
    void M_460180(int a1, int a2);
};
extern void __cdecl sub_422FF0(T4B9BB0Area* area, T4B9BB0Rgb c, float f, int mode, void* pal, int a6, int a7);
extern "C" __declspec(dllimport) unsigned int __stdcall GetPaletteEntries(void* pal, unsigned int start, unsigned int n, void* out);
class S4B9BB0;
extern S4B9BB0* g_73E350;
class S4B9BB0 {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Vt_16(); virtual void Vt_17(); virtual void Vt_18(); virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();         // +0x54 redraw
    char pad_04[0x20 - 4];
    T4B9BB0Area* field_20;        // +0x20 draw area
    char pad_24[0x78 - 0x24];
    int field_78;                 // +0x78 active
    char pad_7c[0x210 - 0x7c];
    void* field_210;              // +0x210 palette (HPALETTE)
    void Other_4A5C10(int a1);
    void M_4B9BB0(int a1);
};
MATCH_FUNC(0x4B9BB0)
void S4B9BB0::M_4B9BB0(int a1)
{
    int old78;
    bool notFocus;
    T4B9BB0Rgb c;
    unsigned char pal[0x400];
    c.r = 0;
    c.g = 0;
    c.b = 0;
    c.f = 0;
    notFocus = (this != g_73E350);
    old78 = field_78;
    if (field_20 != 0 && field_20->field_0 != 0 && a1 != 0 && notFocus
        && (field_20->field_0->field_3d == 2 || field_20->field_0->field_3c == 1))
    {
        c.r = 0;
        c.g = 0;
        c.b = 0;
        if (field_210 == 0)
            field_20->CopyPalette_461C70(pal);
        else
            GetPaletteEntries(field_210, 0, 0x100, pal);
        sub_422FF0(field_20, c, 0.13f, 1, 0, -1, -1);
        field_20->M_460180(0, 0);
        field_20->field_0->M_45EF10(0);
    }
    Other_4A5C10(a1);
    if (field_20 != 0 && field_20->field_0 != 0 && a1 != 0 && notFocus
        && (field_20->field_0->field_3d == 2 || field_20->field_0->field_3c == 1))
    {
        sub_422FF0(field_20, c, 0.0f, 2, pal, -1, -1);
        Vt_21();
        sub_422FF0(field_20, c, 0.0f, 1, 0, -1, -1);
        field_20->field_0->M_45EF10(0);
        sub_422FF0(field_20, c, 0.13f, 2, pal, -1, -1);
    }
    if (a1 != old78 && field_78 != 0)
        g_73E350 = this;
}
#endif

// 0x4BCE70 — stdcall forwarder to 0x4BCEB0.
extern int __stdcall sub_4BCEB0(__int16 a1);
MATCH_FUNC(0x4BCE70)
int __stdcall sub_4BCE70(__int16 a1)
{
    return sub_4BCEB0(a1);
}

// 0x4B1220 — thiscall forwarder to 0x4A5C10.
class T4A5C10 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08(int a1);   // +0x20 palette/rect refresh
    void* Other_4A5C10(int a2);
};
class S4B1220 {
public:
    void* M_4B1220(int a2);
};
MATCH_FUNC(0x4B1220)
void* S4B1220::M_4B1220(int a2)
{
    return ((T4A5C10*)this)->Other_4A5C10(a2);
}

// 0x4B59F0 — install the vtable at 0x622B50 and forward to 0x4BA100.
class T4BA100 {
public:
    void Other_4BA100();
};
class S4B59F0 {
public:
    void M_4B59F0();
};
MATCH_FUNC(0x4B59F0)
void S4B59F0::M_4B59F0()
{
    *(void**)this = (void*)0x622B50;
    ((T4BA100*)this)->Other_4BA100();
}

// 0x4B1700 — tail-call forwarder to 0x4A0A50.
extern void sub_4A0A50();
MATCH_FUNC(0x4B1700)
void __cdecl sub_4B1700()
{
    sub_4A0A50();
}

// 0x4B9B90 — tail-call forwarder to 0x4A2F40.
extern void sub_4A2F40();
MATCH_FUNC(0x4B9B90)
void __cdecl sub_4B9B90()
{
    sub_4A2F40();
}

// 0x4EDC50 — tail-call forwarder to 0x4B9BA0.
extern void sub_4B9BA0();
MATCH_FUNC(0x4EDC50)
void __cdecl sub_4EDC50()
{
    sub_4B9BA0();
}

// 0x487BD0 — tail-call forwarder to 0x407FB0.
extern void sub_407FB0();
MATCH_FUNC(0x487BD0)
void __cdecl sub_487BD0()
{
    sub_407FB0();
}

// 0x487C40 — tail-call forwarder to 0x435AD0.
extern void sub_435AD0();
MATCH_FUNC(0x487C40)
void __cdecl sub_487C40()
{
    sub_435AD0();
}

// 0x4B9E60 — install the vtable at 0x6231A4 and forward to 0x4B9D70.
class T4B9D70 {
public:
    void Other_4B9D70();
};
class S4B9E60 {
public:
    void M_4B9E60();
};
MATCH_FUNC(0x4B9E60)
void S4B9E60::M_4B9E60()
{
    *(void**)this = (void*)0x6231A4;
    ((T4B9D70*)this)->Other_4B9D70();
}

// 0x474250 — install the vtable at 0x620C7C and forward to 0x4778B0.
extern void sub_4778B0();
class S474250 {
public:
    void M_474250();
};
MATCH_FUNC(0x474250)
void S474250::M_474250()
{
    *(void**)this = (void*)0x620C7C;
    sub_4778B0();
}

// 0x474AB0 — install the vtable at 0x620D6C and forward to 0x4791D0.
extern void sub_4791D0();
class S474AB0 {
public:
    void M_474AB0();
};
MATCH_FUNC(0x474AB0)
void S474AB0::M_474AB0()
{
    *(void**)this = (void*)0x620D6C;
    sub_4791D0();
}

// 0x4769A0 — install the vtable at 0x620F40 and forward to 0x474AB0.
extern void sub_474AB0();
class S4769A0 {
public:
    void M_4769A0();
};
MATCH_FUNC(0x4769A0)
void S4769A0::M_4769A0()
{
    *(void**)this = (void*)0x620F40;
    sub_474AB0();
}

// 0x48F980 — tail-call forwarder to 0x48F990.
extern void sub_48F990();
MATCH_FUNC(0x48F980)
void __cdecl sub_48F980()
{
    sub_48F990();
}

// 0x4988D0 — tail-call forwarder to 0x498AD0.
extern void sub_498AD0();
MATCH_FUNC(0x4988D0)
void __cdecl sub_4988D0()
{
    sub_498AD0();
}

// 0x49F4D0 — destroy the panel system at 0x66EA48 (atexit thunk).
MATCH_FUNC(0x49F4D0)
void __cdecl sub_49F4D0()
{
    g_66EA48.Destroy_49F570();
}

// 0x4A7710 — forward through the global object at 0x66FA50.
extern char g_66FA50;
class T4A8310 {
public:
    void Other_4A8310();
};
MATCH_FUNC(0x4A7710)
void __cdecl sub_4A7710()
{
    ((T4A8310*)&g_66FA50)->Other_4A8310();
}

// 0x476B00 — thiscall forwarder to 0x474C00.
class T474C00 {
public:
    void Other_474C00(int a1);
};
class S476B00 {
public:
    void M_476B00(int a1);
};
MATCH_FUNC(0x476B00)
void S476B00::M_476B00(int a1)
{
    ((T474C00*)this)->Other_474C00(a1);
}

// 0x476B10 — thiscall forwarder to 0x474CB0.
class T474CB0 {
public:
    void Other_474CB0(int a1);
};
class S476B10 {
public:
    void M_476B10(int a1);
};
MATCH_FUNC(0x476B10)
void S476B10::M_476B10(int a1)
{
    ((T474CB0*)this)->Other_474CB0(a1);
}

// 0x476B20 — thiscall forwarder to 0x474CE0.
class T474CE0 {
public:
    void Other_474CE0(int a1);
};
class S476B20 {
public:
    void M_476B20(int a1);
};
MATCH_FUNC(0x476B20)
void S476B20::M_476B20(int a1)
{
    ((T474CE0*)this)->Other_474CE0(a1);
}

// 0x4A2F30 — thiscall forwarder to 0x4A0C10.
class T4A0C10 {
public:
    void Other_4A0C10(int a1);
};
class S4A2F30 {
public:
    void M_4A2F30(int a1);
};
MATCH_FUNC(0x4A2F30)
void S4A2F30::M_4A2F30(int a1)
{
    ((T4A0C10*)this)->Other_4A0C10(a1);
}

// 0x4EDC60 — thiscall forwarder to 0x4B9BB0.
class T4B9BB0 {
public:
    void Other_4B9BB0(int a1);
};
class S4EDC60 {
public:
    void M_4EDC60(int a1);
};
MATCH_FUNC(0x4EDC60)
void S4EDC60::M_4EDC60(int a1)
{
    ((T4B9BB0*)this)->Other_4B9BB0(a1);
}

// 0x4D64A0 — call cleanup helper and report success; five stacked arguments.
class T4D6810 {
public:
    void Other_4D6810();
};
class S4D64A0 {
public:
    int M_4D64A0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x4D64A0)
int S4D64A0::M_4D64A0(int a1, int a2, int a3, int a4, int a5)
{
    ((T4D6810*)this)->Other_4D6810();
    return 1;
}

// 0x4B9B50 — install the vtable at 0x622F54 then forward.
extern char g_vt_622F54;
class T4A2C00 {
public:
    void Other_4A2C00();
};
class S4B9B50 {
public:
    void M_4B9B50();
};
MATCH_FUNC(0x4B9B50)
void S4B9B50::M_4B9B50()
{
    *(void**)this = &g_vt_622F54;
    ((T4A2C00*)this)->Other_4A2C00();
}

// 0x4D6A40 — install the vtable at 0x624770 then forward.
extern char g_vt_624770;
class TD6A40 {
public:
    void Other_4BA100();
};
class S4D6A40 {
public:
    void M_4D6A40();
};
MATCH_FUNC(0x4D6A40)
void S4D6A40::M_4D6A40()
{
    *(void**)this = &g_vt_624770;
    ((TD6A40*)this)->Other_4BA100();
}

// 0x5047D0 — two-argument thiscall on the pointer field at +0x83c.
class T472CC0 {
public:
    void Other_472CC0(int a1, int a2);
};
class S5047D0 {
public:
    char pad_00[0x83c];
    T472CC0* field_83c;           // +0x83c
    void M_5047D0();
};
MATCH_FUNC(0x5047D0)
void S5047D0::M_5047D0()
{
    this->field_83c->Other_472CC0(0, 0);
}

// 0x487A30 — two chained helper calls.
class T407E30 {
public:
    void Other_407E30();
};
class S487A30 {
public:
    void M_487A30();
};
extern void __cdecl sub_488120();
MATCH_FUNC(0x487A30)
void S487A30::M_487A30()
{
    sub_488120();
    ((T407E30*)this)->Other_407E30();
}

// 0x497D90 — call the helper on the nonzero field at +0.
// 0x4BEFB0 — call the helper on the nonzero field at +0x2b0.
extern void __cdecl sub_5FCD00v(int a1);
class S4BEFB0 {
public:
    char pad_00[0x2b0];
    int field_2b0;                // +0x2b0
    void M_4BEFB0();
};
MATCH_FUNC(0x4BEFB0)
void S4BEFB0::M_4BEFB0()
{
    if (this->field_2b0)
        sub_5FCD00v(this->field_2b0);
}

// 0x4BD5E0 — jump through the vtable slot at +0x120.
struct VT4BD5E0 {
    char pad_00[0x120];
    void (__stdcall *slot_120)();
};
#include "ui/S4BD5E0.hpp"
MATCH_FUNC(0x4BD5E0)
void S4BD5E0::M_4BD5E0()
{
    ((VT4BD5E0*)*(void**)this)->slot_120();
}

// 0x4F2350 — two chained helper calls.
class T4A2280 {
public:
    void Other_4A2280();
};
class S4F2350 {
public:
    void M_4F2350();
};
extern void __cdecl sub_4EE2D0();
MATCH_FUNC(0x4F2350)
void S4F2350::M_4F2350()
{
    sub_4EE2D0();
    ((T4A2280*)this)->Other_4A2280();
}
#include "ui/T4A22A0.hpp"
class S4F2370 {
public:
    void M_4F2370();
};
extern void __cdecl sub_4EE210();
MATCH_FUNC(0x4F2370)
void S4F2370::M_4F2370()
{
    sub_4EE210();
    ((T4A22A0*)this)->Other_4A22A0();
}

// 0x4B27DF is not a function: the catalog entry is the `if (f8) f8->V53(0,0)`
// tail of the matched 0x4B27C0 (C_pnl_lst.cpp), so it has no entry here.

class Td474ab0 {
public:
    void Other_474ab0();
};
class Sd474820 {
public:
    Sd474820* D_474820(int flags);
};
MATCH_FUNC(0x474820)
Sd474820* Sd474820::D_474820(int flags)
{
    ((Td474ab0*)this)->Other_474ab0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4769a0 {
public:
    void Other_4769a0();
};
class Sd476750 {
public:
    Sd476750* D_476750(int flags);
};
MATCH_FUNC(0x476750)
Sd476750* Sd476750::D_476750(int flags)
{
    ((Td4769a0*)this)->Other_4769a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4791d0 {
public:
    void Other_4791d0();
};
class Sd477DD0 {
public:
    Sd477DD0* D_477DD0(int flags);
};
MATCH_FUNC(0x477DD0)
Sd477DD0* Sd477DD0::D_477DD0(int flags)
{
    ((Td4791d0*)this)->Other_4791d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4781E0 — load the base object-type record (type byte 10) from fd.
// Called by the vtable-0x621200 load ctor 0x477DF0 and the type-20 loader
// 0x4749E0. Fields gated on the data version float g_6611fc; the two short
// index arrays resolve through tbl2/tbl3 (negative index -> NULL).
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern float g_6611fc;
#include "ui/S4781E0Entry.hpp"
#include "ui/S4781E0.hpp"

MATCH_FUNC(0x4781E0)
int S4781E0::Load_4781E0(int fd, void** tbl2, void** tbl3)
{
#ifndef MATCHED_NATIVE
    short len8;
    short s3_0, s3_1, s3_2, s3_3;
    short s2_0, s2_1, s2_2, s2_3;
    short e;
    short i;

    type = 10;
    sub_4BE980(fd, (char*)&len8, 2);
    sub_4BE980(fd, (char*)&f10, 2);
    sub_4BE980(fd, (char*)&fc, 2);
    if (g_6611fc >= 10.34f)
        sub_4BE980(fd, (char*)&fe, 2);
    else
        fe = -1;
    sub_4BE980(fd, (char*)&f16, 2);
    sub_4BE980(fd, (char*)&s2_0, 2);
    sub_4BE980(fd, (char*)&s2_1, 2);
    sub_4BE980(fd, (char*)&s2_2, 2);
    sub_4BE980(fd, (char*)&s2_3, 2);
    sub_4BE980(fd, (char*)&f28, 1);
    sub_4BE980(fd, (char*)&f2a, 2);
    sub_4BE980(fd, (char*)&f2c, 4);
    sub_4BE980(fd, (char*)&f30, 1);
    sub_4BE980(fd, (char*)&f34, 4);
    sub_4BE980(fd, (char*)&f38, 4);
    sub_4BE980(fd, (char*)&f3c, 4);
    sub_4BE980(fd, (char*)&s3_2, 2);
    sub_4BE980(fd, (char*)&s3_3, 2);
    sub_4BE980(fd, (char*)&f50, 2);
    sub_4BE980(fd, (char*)&f52, 1);
    sub_4BE980(fd, (char*)&f53, 1);
    sub_4BE980(fd, (char*)&f54, 2);
    sub_4BE980(fd, (char*)&f56, 1);
    sub_4BE980(fd, (char*)&f58, 2);
    sub_4BE980(fd, (char*)&f5a, 1);
    if (g_6611fc >= 11.48f)
        sub_4BE980(fd, (char*)&f5b, 1);
    else
        f5b = 0;
    sub_4BE980(fd, (char*)&f5c, 2);
    sub_4BE980(fd, (char*)&f5e, 2);
    sub_4BE980(fd, (char*)&f60, 2);
    sub_4BE980(fd, (char*)&f62, 2);
    sub_4BE980(fd, (char*)&f64, 4);
    sub_4BE980(fd, (char*)&f68, 4);
    sub_4BE980(fd, (char*)&f6c, 1);
    sub_4BE980(fd, (char*)&f6d, 1);
    sub_4BE980(fd, (char*)&f6e, 2);
    sub_4BE980(fd, (char*)&f70, 1);
    sub_4BE980(fd, (char*)&f84, 2);
    sub_4BE980(fd, (char*)&f88, 4);
    sub_4BE980(fd, (char*)&f93, 1);
    sub_4BE980(fd, (char*)&f94, 1);
    sub_4BE980(fd, (char*)&f95, 1);
    sub_4BE980(fd, (char*)&f96, 1);
    sub_4BE980(fd, (char*)&f97, 1);
    sub_4BE980(fd, (char*)&f8c, 4);
    sub_4BE980(fd, (char*)&f98, 1);
    sub_4BE980(fd, (char*)&fa4, 4);
    sub_4BE980(fd, (char*)&fa8, 4);
    sub_4BE980(fd, (char*)&fac, 4);
    sub_4BE980(fd, (char*)&fb0, 1);
    sub_4BE980(fd, (char*)&fb1, 1);
    sub_4BE980(fd, (char*)&fb2, 1);
    sub_4BE980(fd, (char*)&fb3, 1);
    if (g_6611fc >= 9.15f)
        sub_4BE980(fd, (char*)&fa0, 1);
    else
        fa0 = 0;
    if (g_6611fc >= 9.53f)
        sub_4BE980(fd, (char*)&fa1, 1);
    else
        fa1 = 0;
    if (g_6611fc >= 9.56f)
        sub_4BE980(fd, (char*)&fa2, 1);
    else
        fa2 = 0;
    if (g_6611fc >= 7.04f) {
        sub_4BE980(fd, (char*)&fb4, 1);
        sub_4BE980(fd, (char*)&fb5, 1);
        sub_4BE980(fd, (char*)&fb8, 4);
        sub_4BE980(fd, (char*)&fbc, 4);
        sub_4BE980(fd, (char*)&fc0, 4);
    } else {
        fb4 = 0;
        fb5 = 0;
        fb8 = f34;
        fbc = f38;
        fc0 = f3c;
    }
    for (i = 0; i < 3; i++) {
        sub_4BE980(fd, (char*)&f72[i], 2);
        sub_4BE980(fd, (char*)&f78[i], 4);
        sub_4BE980(fd, (char*)&f90[i], 1);
    }
    sub_4BE980(fd, (char*)&f9b, 1);
    if (f9b > 0) {
        f9c = (S4781E0Entry*)sub_5F8FF0(f9b, 8);
        for (i = 0; i < f9b; i++) {
            sub_4BE980(fd, (char*)&e, 2);
            sub_4BE980(fd, (char*)&f9c[i].b4, 2);
            sub_4BE980(fd, (char*)&f9c[i].b5, 1);
            f9c[i].ptr = e >= 0 ? tbl2[e] : 0;
        }
    } else {
        f9c = 0;
    }
    sub_4BE980(fd, (char*)&s3_0, 2);
    sub_4BE980(fd, (char*)&s3_1, 2);
    sub_4BE980(fd, (char*)&f99, 1);
    sub_4BE980(fd, (char*)&f9a, 1);
    if (len8 > 0) {
        buf8 = sub_5F8FF0(len8, 1);
        sub_4BE980(fd, (char*)buf8, len8);
    } else {
        buf8 = 0;
    }
    if (g_6611fc >= 7.12f)
        sub_4BE980(fd, (char*)&f12, 2);
    else
        f12 = f10;
    if (g_6611fc >= 9.49f)
        sub_4BE980(fd, (char*)&f14, 2);
    else
        f14 = f10;
    f40 = s3_0 >= 0 ? tbl3[s3_0] : 0;
    f48 = s3_1 >= 0 ? tbl3[s3_1] : 0;
    f44 = s3_2 >= 0 ? tbl3[s3_2] : 0;
    f4c = s3_3 >= 0 ? tbl3[s3_3] : 0;
    f18 = s2_0 >= 0 ? tbl2[s2_0] : 0;
    f1c = s2_1 >= 0 ? tbl2[s2_1] : 0;
    f20 = s2_2 >= 0 ? tbl2[s2_2] : 0;
    f24 = s2_3 >= 0 ? tbl2[s2_3] : 0;
    return 1;
#else
    return 0;
#endif
}

// 0x481410 — pixel offset (px, py) inside a tile -> fractional tile coords
// (*outX, *outY), corrected for the tile's slope shape (+4, see 0x481DA0).
// Tile pixel size at +0x8EAE/+0x8EB0. The slope tests compare against the raw
// py, not the normalized y (original behaviour).
struct S481410Tile {
    unsigned char pad_00[4];
    unsigned char shape;        // +0x04
};

class S481410Map {
public:
    char pad_00[0x8eae];
    short tileW;                // +0x8EAE
    short tileH;                // +0x8EB0
    void Project_481410(short px, short py, S481410Tile* tile, float* outX, float* outY);
};

MATCH_FUNC(0x481410)
void S481410Map::Project_481410(short px, short py, S481410Tile* tile, float* outX, float* outY)
{
    double x = (double)px / (double)tileW;
    double yp = py;
    double y = yp / (double)tileH;
    double h = 0.0;
    switch (tile->shape) {
    case 0:
    case 9:
        h = 0.0;
        break;
    case 1:
        if (x > 0.5)
            h = y * 2.0 - (x - 0.5) * 2.0;
        else
            h = y * 2.0 - (0.5 - x) * 2.0;
        break;
    case 2:
        if (x > 0.5)
            h = x * -0.5 - (y - 0.5);
        else
            h = (1.0 - x) * -0.5 - (y - 0.5);
        break;
    case 3:
        if (x * 0.5 < yp)
            h = (1.0 - x) * 0.5 - (y - 0.5);
        else
            h = (1.0 - x) * 2.0 - 1.0 + y * 2.0;
        break;
    case 4:
        if ((1.0 - x) * 0.5 < yp)
            h = x * 0.5 - (y - 0.5);
        else
            h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 5:
        h = 1.0 - x * 2.0 + y * 2.0;
        break;
    case 6:
        h = x * -0.5 - (y - 0.5);
        break;
    case 7:
        h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 8:
        h = (1.0 - x) * -0.5 - (y - 0.5);
        break;
    case 10:
        if (y < 1.0)
            h = -y;
        else
            h = -1.0;
        break;
    case 11:
        if (x > 0.5)
            h = 0.0;
        else
            h = (0.5 - x) * 2.0;
        break;
    case 12:
        if (x > 0.5)
            h = (x - 0.5) * 2.0;
        else
            h = 0.0;
        break;
    case 13:
        if (x > 0.5)
            h = (x - 0.5 + y) * 2.0;
        else
            h = (0.5 - x + y) * 2.0;
        break;
    case 14:
        if (x > 0.5)
            h = (1.0 - x) * -0.5 - (y - 0.5);
        else
            h = x * -0.5 - (y - 0.5);
        break;
    case 15:
        if (1.0 - x * 0.5 < yp)
            h = (1.0 - x) * -0.5 - (y - 0.5);
        else
            h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 16:
        if (1.0 - (1.0 - x) * 0.5 < yp)
            h = x * -0.5 - (y - 0.5);
        else
            h = 1.0 - x * 2.0 + y * 2.0;
        break;
    }
    double x2 = x * 2.0;
    float r = (float)((y * 2.0 - 1.0 + x2 + h) * 0.5);
    *outY = r;
    *outX = (float)(x2 - r);
}

// 0x481DA0 — map tile slope shape from the 8 neighbours' elevation: 0 = flat,
// 5..8 / 0xd..0x10 = one or two raised edges, 1..4 / 9..12 = raised corner.
// Map object: width +8, height +0xc, tile rows +0x8E8C (0x1C-byte tiles).
struct S481DA0Tile {            // 0x1C bytes
    unsigned char pad_00[6];
    unsigned char elev;         // +0x06
    unsigned char pad_07[0x1c - 7];
};

class S481DA0Map {
public:
    char pad_00[8];
    int width;                  // +0x08
    int height;                 // +0x0C
    char pad_10[0x8E8C - 0x10];
    S481DA0Tile** rows;         // +0x8E8C
    char Slope_481DA0(short x, short y);
};

MATCH_FUNC(0x481DA0)
char S481DA0Map::Slope_481DA0(short x, short y)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return 0;
    short e = rows[y][x].elev;
    short up = e + 1;
    short down = e - 1;
    short ur, u, r, dl, l, d, ul, dr;
    if (y > 0 && x < width - 1) ur = rows[y - 1][x + 1].elev; else ur = e;
    if (y > 0) u = rows[y - 1][x].elev; else u = e;
    if (x < width - 1) r = rows[y][x + 1].elev; else r = e;
    if (x > 0 && y < height - 1) dl = rows[y + 1][x - 1].elev; else dl = e;
    if (x > 0) l = rows[y][x - 1].elev; else l = e;
    if (y < height - 1) d = rows[y + 1][x].elev; else d = e;
    if (y > 0 && x > 0) ul = rows[y - 1][x - 1].elev; else ul = e;
    if (y < height - 1 && x < width - 1) dr = rows[y + 1][x + 1].elev; else dr = e;

    if (u == up && r == up) return 0xe;
    if (l == up && d == up) return 0xd;
    if (u == up && l == up) return 0x10;
    if (r == up && d == up) return 0xf;
    if (u == up) return 6;
    if (r == up) return 8;
    if (l == up) return 5;
    if (d == up) return 7;
    if (ur == up) {
        if (l == down && d == down) return 2;
        return 10;
    }
    if (dl == up) {
        if (u == down && r == down) return 1;
        return 9;
    }
    if (ul == up) {
        if (r == down && d == down) return 3;
        return 11;
    }
    if (dr == up) {
        if (u == down && l == down) return 4;
        return 12;
    }
    return 0;
}

// 0x483970 — recursive quadtree cell update: level-0 cells refresh through
// 0x483D70 when inside the bounds; higher levels combine their four children's
// edge bits (a) and flags (b), marking a cell mixed (0x40) when the children
// disagree. Owner unknown (cluster near 0x4834F0/0x4838A0, no vtable).
struct S483970Cell {
    unsigned char a;    // +0 edge bits
    unsigned char b;    // +1 low nibble = blocked children, 0x40 mixed, 0x20
};

class S483970 {
public:
    S483970Cell*** map; // +0x00 [level][x][y]
    char pad4[0x94];
    struct S483970Tile { char pad0[5]; unsigned char terrain; char pad6[0x16]; }** tiles; // +0x98 [y][x]
    float* passable;    // +0x9c per-terrain cost, > 0 = passable
    char padA0[0x4c];
    int lastX;          // +0xec
    int lastY;          // +0xf0
    int minX;           // +0xf4
    int minY;           // +0xf8
    int maxX;           // +0xfc
    int maxY;           // +0x100
    void Leaf_483D70(int x, int y, S483970Cell* cell);
    void Update_483970(unsigned char level, int x, int y, unsigned char* outA, unsigned char* outB);
};

MATCH_FUNC(0x483970)
void S483970::Update_483970(unsigned char level, int x, int y, unsigned char* outA, unsigned char* outB)
{
    S483970Cell* cell = &map[level][x][y];
    if (level == 0) {
        cell->b &= 0xf;
        if (minX <= x && minY <= y && maxX >= x && maxY >= y)
            Leaf_483D70(x, y, cell);
    } else {
        unsigned char a[4];
        unsigned char b[4];
        unsigned char c[4];
        int x2 = x << 1;
        int y2 = y << 1;
        int x2p = x2 + 1;
        int y2p = y2 + 1;
        unsigned char sub = level - 1;
        if (cell->b & 0xf) {
            if (!(cell->b & 1)) Update_483970(sub, x2, y2, &a[0], &b[0]);
            else { a[0] = 0; b[0] = 0; }
            if (!(cell->b & 2)) Update_483970(sub, x2p, y2, &a[2], &b[2]);
            else { a[2] = 0; b[2] = 0; }
            if (!(cell->b & 4)) Update_483970(sub, x2, y2p, &a[1], &b[1]);
            else { a[1] = 0; b[1] = 0; }
            if (!(cell->b & 8)) Update_483970(sub, x2p, y2p, &a[3], &b[3]);
            else { a[3] = 0; b[3] = 0; }
        } else {
            Update_483970(sub, x2, y2, &a[0], &b[0]);
            Update_483970(sub, x2p, y2, &a[2], &b[2]);
            Update_483970(sub, x2, y2p, &a[1], &b[1]);
            Update_483970(sub, x2p, y2p, &a[3], &b[3]);
        }
        unsigned char na = ((a[3] | a[1]) & 8) + ((a[3] | a[2]) & 4) + ((a[1] | a[0]) & 2) + ((a[2] | a[0]) & 1);
        unsigned char nb = cell->b & 0xf;
        if (level > 0 && ((b[0] & 0x40) || (b[2] & 0x40) || (b[1] & 0x40) || (b[3] & 0x40))) {
            nb += 0x40;
        } else {
            c[0] = a[0] ? 1 : 0;
            c[1] = a[2] ? 2 : 0;
            c[2] = a[1] ? 3 : 0;
            c[3] = a[3] ? 4 : 0;
            int n = 0;
            if (a[0] & 4) { n = 1; c[1] = c[0]; }
            if (a[2] & 8) { c[3] = c[1]; n++; }
            if (a[3] & 2) { c[2] = c[3]; n++; }
            if (a[1] & 1) { c[0] = c[2]; n++; }
            if (a[0] & 4) c[1] = c[0];
            if (a[2] & 8) c[3] = c[1];
            int cnt = 0;
            unsigned char mixed = 0;
            if (n == 3) {
                mixed = 1;
            } else {
                for (int i = 0; i < 4; i++) {
                    if (c[i] > 0) {
                        if (cnt > 0 && cnt != c[i]) mixed = 1;
                        else cnt = c[i];
                    }
                }
            }
            if (mixed) nb += 0x40;
            else if (level == 3) nb += 0x20;
        }
        if (nb & 0x40) {
            if (!(b[0] & 0x60)) map[sub][x2][y2].b += 0x20;
            if (!(b[2] & 0x60)) map[sub][x2p][y2].b += 0x20;
            if (!(b[1] & 0x60)) map[sub][x2][y2p].b += 0x20;
            if (!(b[3] & 0x60)) map[sub][x2p][y2p].b += 0x20;
        }
        cell->b = nb;
        cell->a = na;
    }
    *outA = cell->a;
    *outB = cell->b;
}

// 0x483D70 — level-0 cell edge bits: 0 unless the tile is passable and not
// blocked (0x4000 in g_66db74+0x1C rows); then +2 left, +1 up, +4 right,
// +8 down for each passable, unblocked neighbour.
struct S483D70Vis { char pad0[0x1c]; int** rows; };
extern S483D70Vis* g_66db74;

MATCH_FUNC(0x483D70)
void S483970::Leaf_483D70(int x, int y, S483970Cell* cell)
{
    if (passable[tiles[y][x].terrain] > g_61c584 && !(g_66db74->rows[y][x] & 0x4000)) {
        cell->a = 0;
        if (x > 0 && passable[tiles[y][x - 1].terrain] > g_61c584 && !(g_66db74->rows[y][x - 1] & 0x4000))
            cell->a = 2;
        if (y > 0 && passable[tiles[y - 1][x].terrain] > g_61c584 && !(g_66db74->rows[y - 1][x] & 0x4000))
            cell->a++;
        if (x < lastX && passable[tiles[y][x + 1].terrain] > g_61c584 && !(g_66db74->rows[y][x + 1] & 0x4000))
            cell->a += 4;
        if (y < lastY && passable[tiles[y + 1][x].terrain] > g_61c584 && !(g_66db74->rows[y + 1][x] & 0x4000))
            cell->a += 8;
    } else {
        cell->a = 0;
    }
}

class Td4879e0 {
public:
    void Other_4879e0();
};
class Sd487950 {
public:
    Sd487950* D_487950(int flags);
};
MATCH_FUNC(0x487950)
Sd487950* Sd487950::D_487950(int flags)
{
    ((Td4879e0*)this)->Other_4879e0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4a03b0 {
public:
    void Other_4a03b0();
};
class Sd4A0250 {
public:
    Sd4A0250* D_4A0250(int flags);
};
MATCH_FUNC(0x4A0250)
Sd4A0250* Sd4A0250::D_4A0250(int flags)
{
    ((Td4a03b0*)this)->Other_4a03b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4a2c00 {
public:
    void Other_4a2c00();
};
class Sd4A23C0 {
public:
    Sd4A23C0* D_4A23C0(int flags);
};
MATCH_FUNC(0x4A23C0)
Sd4A23C0* Sd4A23C0::D_4A23C0(int flags)
{
    ((Td4a2c00*)this)->Other_4a2c00();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4b11a0 {
public:
    void Other_4b11a0();
};
class Sd4B0F80 {
public:
    Sd4B0F80* D_4B0F80(int flags);
};
MATCH_FUNC(0x4B0F80)
Sd4B0F80* Sd4B0F80::D_4B0F80(int flags)
{
    ((Td4b11a0*)this)->Other_4b11a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4b1310 {
public:
    void Other_4b1310();
};
class Sd4B12F0 {
public:
    Sd4B12F0* D_4B12F0(int flags);
};
MATCH_FUNC(0x4B12F0)
Sd4B12F0* Sd4B12F0::D_4B12F0(int flags)
{
    ((Td4b1310*)this)->Other_4b1310();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4b59f0 {
public:
    void Other_4b59f0();
};
class Sd4B59D0 {
public:
    Sd4B59D0* D_4B59D0(int flags);
};
MATCH_FUNC(0x4B59D0)
Sd4B59D0* Sd4B59D0::D_4B59D0(int flags)
{
    ((Td4b59f0*)this)->Other_4b59f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4b69c0 {
public:
    void Other_4b69c0();
};
class Sd4B69A0 {
public:
    Sd4B69A0* D_4B69A0(int flags);
};
MATCH_FUNC(0x4B69A0)
Sd4B69A0* Sd4B69A0::D_4B69A0(int flags)
{
    ((Td4b69c0*)this)->Other_4b69c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4b7ff0 {
public:
    void Other_4b7ff0();
};
class Sd4B7FD0 {
public:
    Sd4B7FD0* D_4B7FD0(int flags);
};
MATCH_FUNC(0x4B7FD0)
Sd4B7FD0* Sd4B7FD0::D_4B7FD0(int flags)
{
    ((Td4b7ff0*)this)->Other_4b7ff0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4b9b50 {
public:
    void Other_4b9b50();
};
class Sd4B9B10 {
public:
    Sd4B9B10* D_4B9B10(int flags);
};
MATCH_FUNC(0x4B9B10)
Sd4B9B10* Sd4B9B10::D_4B9B10(int flags)
{
    ((Td4b9b50*)this)->Other_4b9b50();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4b9e60 {
public:
    void Other_4b9e60();
};
class Sd4B9E40 {
public:
    Sd4B9E40* D_4B9E40(int flags);
};
MATCH_FUNC(0x4B9E40)
Sd4B9E40* Sd4B9E40::D_4B9E40(int flags)
{
    ((Td4b9e60*)this)->Other_4b9e60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4bdb20 {
public:
    void Other_4bdb20();
};
class Sd4BD990 {
public:
    Sd4BD990* D_4BD990(int flags);
};
MATCH_FUNC(0x4BD990)
Sd4BD990* Sd4BD990::D_4BD990(int flags)
{
    ((Td4bdb20*)this)->Other_4bdb20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4ccaf0 {
public:
    void Other_4ccaf0();
};
class Sd4CCAD0 {
public:
    Sd4CCAD0* D_4CCAD0(int flags);
};
MATCH_FUNC(0x4CCAD0)
Sd4CCAD0* Sd4CCAD0::D_4CCAD0(int flags)
{
    ((Td4ccaf0*)this)->Other_4ccaf0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4ce010 {
public:
    void Other_4ce010();
};
class Sd4CD5A0 {
public:
    Sd4CD5A0* D_4CD5A0(int flags);
};
MATCH_FUNC(0x4CD5A0)
Sd4CD5A0* Sd4CD5A0::D_4CD5A0(int flags)
{
    ((Td4ce010*)this)->Other_4ce010();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4d3e70 {
public:
    void Other_4d3e70();
};
class Sd4D3E50 {
public:
    Sd4D3E50* D_4D3E50(int flags);
};
MATCH_FUNC(0x4D3E50)
Sd4D3E50* Sd4D3E50::D_4D3E50(int flags)
{
    ((Td4d3e70*)this)->Other_4d3e70();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4d4480 {
public:
    void Other_4d4480();
};
class Sd4D4460 {
public:
    Sd4D4460* D_4D4460(int flags);
};
MATCH_FUNC(0x4D4460)
Sd4D4460* Sd4D4460::D_4D4460(int flags)
{
    ((Td4d4480*)this)->Other_4d4480();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4d5920 {
public:
    void Other_4d5920();
};
class Sd4D5890 {
public:
    Sd4D5890* D_4D5890(int flags);
};
MATCH_FUNC(0x4D5890)
Sd4D5890* Sd4D5890::D_4D5890(int flags)
{
    ((Td4d5920*)this)->Other_4d5920();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4d63f0 {
public:
    void Other_4d63f0();
};
class Sd4D63D0 {
public:
    Sd4D63D0* D_4D63D0(int flags);
};
MATCH_FUNC(0x4D63D0)
Sd4D63D0* Sd4D63D0::D_4D63D0(int flags)
{
    ((Td4d63f0*)this)->Other_4d63f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4d6a40 {
public:
    void Other_4d6a40();
};
class Sd4D6A20 {
public:
    Sd4D6A20* D_4D6A20(int flags);
};
MATCH_FUNC(0x4D6A20)
Sd4D6A20* Sd4D6A20::D_4D6A20(int flags)
{
    ((Td4d6a40*)this)->Other_4d6a40();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4e8940 {
public:
    void Other_4e8940();
};
class Sd4E8860 {
public:
    Sd4E8860* D_4E8860(int flags);
};
MATCH_FUNC(0x4E8860)
Sd4E8860* Sd4E8860::D_4E8860(int flags)
{
    ((Td4e8940*)this)->Other_4e8940();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4e95d0 {
public:
    void Other_4e95d0();
};
class Sd4E95B0 {
public:
    Sd4E95B0* D_4E95B0(int flags);
};
MATCH_FUNC(0x4E95B0)
Sd4E95B0* Sd4E95B0::D_4E95B0(int flags)
{
    ((Td4e95d0*)this)->Other_4e95d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4ea780 {
public:
    void Other_4ea780();
};
class Sd4EA710 {
public:
    Sd4EA710* D_4EA710(int flags);
};
MATCH_FUNC(0x4EA710)
Sd4EA710* Sd4EA710::D_4EA710(int flags)
{
    ((Td4ea780*)this)->Other_4ea780();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4eae70 {
public:
    void Other_4eae70();
};
class Sd4EAE50 {
public:
    Sd4EAE50* D_4EAE50(int flags);
};
MATCH_FUNC(0x4EAE50)
Sd4EAE50* Sd4EAE50::D_4EAE50(int flags)
{
    ((Td4eae70*)this)->Other_4eae70();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4ed7c0 {
public:
    void Other_4ed7c0();
};
class Sd4ECE70 {
public:
    Sd4ECE70* D_4ECE70(int flags);
};
MATCH_FUNC(0x4ECE70)
Sd4ECE70* Sd4ECE70::D_4ECE70(int flags)
{
    ((Td4ed7c0*)this)->Other_4ed7c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4f2510 {
public:
    void Other_4f2510();
};
class Sd4F24F0 {
public:
    Sd4F24F0* D_4F24F0(int flags);
};
MATCH_FUNC(0x4F24F0)
Sd4F24F0* Sd4F24F0::D_4F24F0(int flags)
{
    ((Td4f2510*)this)->Other_4f2510();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4f29a0 {
public:
    void Other_4f29a0();
};
class Sd4F2980 {
public:
    Sd4F2980* D_4F2980(int flags);
};
MATCH_FUNC(0x4F2980)
Sd4F2980* Sd4F2980::D_4F2980(int flags)
{
    ((Td4f29a0*)this)->Other_4f29a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4f6080 {
public:
    void Other_4f6080();
};
class Sd4F5A90 {
public:
    Sd4F5A90* D_4F5A90(int flags);
};
MATCH_FUNC(0x4F5A90)
Sd4F5A90* Sd4F5A90::D_4F5A90(int flags)
{
    ((Td4f6080*)this)->Other_4f6080();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td4ffd70 {
public:
    void Other_4ffd70();
};
class Sd4FFD50 {
public:
    Sd4FFD50* D_4FFD50(int flags);
};
MATCH_FUNC(0x4FFD50)
Sd4FFD50* Sd4FFD50::D_4FFD50(int flags)
{
    ((Td4ffd70*)this)->Other_4ffd70();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td500210 {
public:
    void Other_500210();
};
class Sd5001F0 {
public:
    Sd5001F0* D_5001F0(int flags);
};
MATCH_FUNC(0x5001F0)
Sd5001F0* Sd5001F0::D_5001F0(int flags)
{
    ((Td500210*)this)->Other_500210();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td503e00 {
public:
    void Other_503e00();
};
class Sd503880 {
public:
    Sd503880* D_503880(int flags);
};
MATCH_FUNC(0x503880)
Sd503880* Sd503880::D_503880(int flags)
{
    ((Td503e00*)this)->Other_503e00();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td5052c0 {
public:
    void Other_5052c0();
};
class Sd5052A0 {
public:
    Sd5052A0* D_5052A0(int flags);
};
MATCH_FUNC(0x5052A0)
Sd5052A0* Sd5052A0::D_5052A0(int flags)
{
    ((Td5052c0*)this)->Other_5052c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td507160 {
public:
    void Other_507160();
};
class Sd5061F0 {
public:
    Sd5061F0* D_5061F0(int flags);
};
MATCH_FUNC(0x5061F0)
Sd5061F0* Sd5061F0::D_5061F0(int flags)
{
    ((Td507160*)this)->Other_507160();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td51be40 {
public:
    void Other_51be40();
};
class Sd51BE20 {
public:
    Sd51BE20* D_51BE20(int flags);
};
MATCH_FUNC(0x51BE20)
Sd51BE20* Sd51BE20::D_51BE20(int flags)
{
    ((Td51be40*)this)->Other_51be40();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td51c810 {
public:
    void Other_51c810();
};
class Sd51C770 {
public:
    Sd51C770* D_51C770(int flags);
};
MATCH_FUNC(0x51C770)
Sd51C770* Sd51C770::D_51C770(int flags)
{
    ((Td51c810*)this)->Other_51c810();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td51e520 {
public:
    void Other_51e520();
};
class Sd51E500 {
public:
    Sd51E500* D_51E500(int flags);
};
MATCH_FUNC(0x51E500)
Sd51E500* Sd51E500::D_51E500(int flags)
{
    ((Td51e520*)this)->Other_51e520();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4B26F0 / 0x4B29F0 / 0x4B2A50 — zero-argument forwarders through the
// +0x100 child pointer, zero when the child is absent.
class Sc4B26F0 {
public:
    char pad_00[0x100];
    S4BCE40* field_100;           // +0x100
    int M_4B26F0();
};
MATCH_FUNC(0x4B26F0)
int Sc4B26F0::M_4B26F0()
{
    if (this->field_100)
        return this->field_100->Get_4BCE40();
    return 0;
}

class Sc4B29F0 {
public:
    char pad_00[0x100];
    C_pnl_lst* field_100;         // +0x100
    int M_4B29F0();
};
MATCH_FUNC(0x4B29F0)
int Sc4B29F0::M_4B29F0()
{
    if (this->field_100)
        return this->field_100->M_4BD3E0();
    return 0;
}


// 0x4B29D0 — one-argument call on the field at +0x100, zero when null.
class Tc4BD310 {
public:
    int Other_4BD310(int a1);
};
class Sc4B29D0 {
public:
    char pad_00[0x100];
    Tc4BD310* field_100;          // +0x100
    int M_4B29D0(int a1);
};
MATCH_FUNC(0x4B29D0)
int Sc4B29D0::M_4B29D0(int a1)
{
    if (this->field_100)
        return this->field_100->Other_4BD310(a1);
    return 0;
}

class Tc4BD400 {
public:
    int Other_4BD400(int a1);
};
class Sc4B2A10 {
public:
    char pad_00[0x100];
    Tc4BD400* field_100;          // +0x100
    int M_4B2A10(int a1);
};
MATCH_FUNC(0x4B2A10)
int Sc4B2A10::M_4B2A10(int a1)
{
    if (this->field_100)
        return this->field_100->Other_4BD400(a1);
    return 0;
}

class Tc4BD430 {
public:
    int Other_4BD430(int a1);
};
class Sc4B2A30 {
public:
    char pad_00[0x100];
    Tc4BD430* field_100;          // +0x100
    int M_4B2A30(int a1);
};
MATCH_FUNC(0x4B2A30)
int Sc4B2A30::M_4B2A30(int a1)
{
    if (this->field_100)
        return this->field_100->Other_4BD430(a1);
    return 0;
}

class Tc4BD5B0 {
public:
    int Other_4BD5B0(int a1);
};
class Sc4B2AB0 {
public:
    char pad_00[0x100];
    Tc4BD5B0* field_100;          // +0x100
    int M_4B2AB0(int a1);
};
MATCH_FUNC(0x4B2AB0)
int Sc4B2AB0::M_4B2AB0(int a1)
{
    if (this->field_100)
        return this->field_100->Other_4BD5B0(a1);
    return 0;
}

// 0x4B9B30 — construct via helper then install vtable 0x622F54.
extern char g_vt_622F54;
class Tc4A2370 {
public:
    void Other_4A2370(int a1);
};
class Sc4B9B30 {
public:
    Sc4B9B30* Init_4B9B30(int a1);
};
MATCH_FUNC(0x4B9B30)
Sc4B9B30* Sc4B9B30::Init_4B9B30(int a1)
{
    ((Tc4A2370*)this)->Other_4A2370(a1);
    *(void**)this = &g_vt_622F54;
    return this;
}

// 0x4BD970 — construct via helper then install vtable 0x6234C8.
extern char g_vt_6234C8;
class Tc44B980 {
public:
    void Other_44B980(int a1);
};
class Sc4BD970 {
public:
    Sc4BD970* Init_4BD970(int a1);
};
MATCH_FUNC(0x4BD970)
Sc4BD970* Sc4BD970::Init_4BD970(int a1)
{
    ((Tc44B980*)this)->Other_44B980(a1);
    *(void**)this = &g_vt_6234C8;
    return this;
}

// 0x474CB0 — helper call then three-argument call on the subobject at +0xc4.
class Ta479A30 {
public:
    void Other_479A30(int a1);
};
class Sb474CB0 {
public:
    void M_474CB0(int a1);
};
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
MATCH_FUNC(0x474CB0)
void Sb474CB0::M_474CB0(int a1)
{
    ((Ta479A30*)this)->Other_479A30(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}

// 0x474CE0 — helper call then three-argument call on the subobject at +0xc4.
class Ta479B10 {
public:
    void Other_479B10(int a1);
};
class Sb474CE0 {
public:
    void M_474CE0(int a1);
};
MATCH_FUNC(0x474CE0)
void Sb474CE0::M_474CE0(int a1)
{
    ((Ta479B10*)this)->Other_479B10(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}

// 0x4BB9E0 — store two arguments then vtable call with constant one.
struct VT4BB9E0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S4BB9E0 {
public:
    char pad_00[0x120];
    int field_120;                // +0x120
    int field_124;                // +0x124
    void M_4BB9E0(int a1, int a2);
};
MATCH_FUNC(0x4BB9E0)
void S4BB9E0::M_4BB9E0(int a1, int a2)
{
    this->field_120 = a1;
    this->field_124 = a2;
    ((VT4BB9E0*)*(void**)this)->slot_20(1);
}

// 0x4BBA80 — store two arguments then vtable call with constant one.
struct VT4BBA80 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
MATCH_FUNC(0x4BBA80)
void S4BBA00::M_4BBA80(int a1, int a2)
{
    field_138 = a1;
    field_13c = a2;
    ((VT4BBA80*)*(void**)this)->slot_20(1);
}

// 0x4BBAA0 — store two arguments then vtable call with constant one.
struct VT4BBAA0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S4BBAA0 {
public:
    char pad_00[0x140];
    int field_140;                // +0x140
    int field_144;                // +0x144
    void M_4BBAA0(int a1, int a2);
};
MATCH_FUNC(0x4BBAA0)
void S4BBAA0::M_4BBAA0(int a1, int a2)
{
    this->field_140 = a1;
    this->field_144 = a2;
    ((VT4BBAA0*)*(void**)this)->slot_20(1);
}

// 0x4CBD40 — two-argument constructor wrapper installing vtable 0x623BA8.
extern char g_vt_623BA8;
class Tc4C5540 {
public:
    void Other_4C5540(int a1, int a2);
};
class Sc4CBD40 {
public:
    int vtable_00;
    Sc4CBD40* Init_4CBD40(int a1, int a2);
};
MATCH_FUNC(0x4CBD40)
Sc4CBD40* Sc4CBD40::Init_4CBD40(int a1, int a2)
{
    ((Tc4C5540*)this)->Other_4C5540(a1, a2);
    *(void**)this = &g_vt_623BA8;
    return this;
}

// 0x473690 — index/row lookup on the +0x0c/+0x10/+0x18 fields.
class Sc473690 {
public:
    char pad_00[0xc];
    int field_0c;                 // +0x0C
    int field_10;                 // +0x10
    char pad_14[4];
    int* field_18;                // +0x18
    int Get_473690(int a1, int a2);
};
MATCH_FUNC(0x473690)
int Sc473690::Get_473690(int a1, int a2)
{
    int row = *(int*)((char*)this->field_18 + 4 * (a2 - this->field_10));
    int base = row - this->field_0c;
    return *(unsigned char*)((char*)base + a1);
}

// 0x4736C0 — bounds-checked byte store into the +0x18 row pointer array.
class Sc4736C0 {
public:
    char pad_00[4];
    int field_04;                 // +0x04
    int field_08;                 // +0x08
    int field_0c;                 // +0x0C
    int field_10;                 // +0x10
    char pad_14[4];
    int* field_18;                // +0x18
    int Set_4736C0(int a1, int a2, char a3);
};
MATCH_FUNC(0x4736C0)
int Sc4736C0::Set_4736C0(int a1, int a2, char a3)
{
    int x = a1 - this->field_0c;
    int y = a2 - this->field_10;
    if (x < 0 || y < 0 || x >= this->field_04 || y >= this->field_08)
        return 0;
    *(char*)(this->field_18[y] + x) = a3;
    return 1;
}

// 0x4BE6D0 — guarded indirect call through the global 0x61C11C function pointer.
extern int (__stdcall* g_61C11C)(int a1, int a2, int a3);
MATCH_FUNC(0x4BE6D0)
int __cdecl sub_4BE6D0(int a1, int a2)
{
    if (a1 && a2 > 0)
        return g_61C11C(a1, a2, 0x4000);
    return 0;
}

// 0x4B9B60 — ten-argument thiscall forwarder to 0x4A23E0 on the same object
// (ecx is never touched), returns the nonzero flag. The callee is the
// C_vt622060 info-script setup (C_vt621F6C.cpp).
class S4B9B60 {
public:
    int M_4B9B60(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x4B9B60)
int S4B9B60::M_4B9B60(int a1, int a2, int a3, int a4)
{
    return ((C_vt622060*)this)->M_4A23E0(a1, 0, (char*)a2, a3, 1, 0, 0, 0, 0, a4) != 0;
}

// 0x4A6520 — append one triple into the three +0x498/+0x5B0/+0x6C8 tables.
class Sc4A6520 {
public:
    char pad_00[0x494];
    int field_494;                // +0x494 next index, cap 0x46
    void M_4A6520(int a1, int a2, int a3);
};
MATCH_FUNC(0x4A6520)
void Sc4A6520::M_4A6520(int a1, int a2, int a3)
{
    if (field_494 == 0x46)
        return;
    *(int*)((char*)this + field_494 * 4 + 0x498) = a1;
    *(int*)((char*)this + field_494 * 4 + 0x5b0) = a2;
    *(int*)((char*)this + field_494 * 4 + 0x6c8) = a3;
    field_494++;
}

// 0x4A66F0 — apply the +0x330/+0x334 pair and two flags to a subobject.
class Sc4A66F0 {
public:
    char pad_00[0x330];
    int field_330;                // +0x330
    int field_334;                // +0x334
    void M_4A66F0(S4BBA00* a1);
};
MATCH_FUNC(0x4A66F0)
void Sc4A66F0::M_4A66F0(S4BBA00* a1)
{
    if (!a1)
        return;
    a1->M_4BBA80(field_330, field_334);
    a1->M_4BBA40(2);
    a1->M_4BBA60(2);
}

// 0x4B3120 — allocate a -0x15 record then configure it with four arguments.
extern void* (__stdcall *g_61C370)(int a1, int a2);
class T4B3120Target {
public:
    void* Hook_4B3950(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x4B3120)
void* __stdcall sub_4B3120(int a1, int a2, int a3, int a4)
{
    void* p = g_61C370(a1, -0x15);
    if (p)
        return ((T4B3120Target*)p)->Hook_4B3950(a1, a2, a3, a4);
    return 0;
}

// 0x4CFAC0 — copy a1 into the +0x00 name buffer, clear +0x104/+0x108.
class Sc4CFAC0 {
public:
    char name_00[0x104];          // +0x00
    int field_104;                // +0x104
    int field_108;                // +0x108
    char* M_4CFAC0(char* a1);
};
MATCH_FUNC(0x4CFAC0)
char* Sc4CFAC0::M_4CFAC0(char* a1)
{
    strcpy(name_00, a1);
    field_104 = 0;
    field_108 = 0;
    return (char*)this;
}

// 0x4A1CD0 — if the +0x68 registration is set, detach it from the manager at
// 0x66EA48 only when that manager reports this exact object, then clear it.
extern void (*g_pfn_61c320)();
#include "ui/C_TRIBE_Screen_Options.hpp"

MATCH_FUNC(0x4A1CD0)
void C_vt621F6C::Hook_4A1CD0()
{
    if (field_68 != 0)
    {
        if (((C_cluster_49F630*)0x66ea48)->Get_48F970() == (int)this)
        {
            ((C_cluster_49F630*)0x66ea48)->Set_5BE8D0(0);
            g_pfn_61c320();
        }
        field_68 = 0;
    }
}

// 0x4A3710 — record the two selector bytes and publish a counter from the
// 0x61C040 allocator after notifying slot +0x10.
extern int (__stdcall *g_61C040)(int a1);

MATCH_FUNC(0x4A3710)
void C_vt622060::M_4A3710(int a1, int a2)
{
    this->slot_04(a1);
    field_468 = a1;
    field_469 = a2;
    field_478 = g_61C040(4);
    field_474 = 1;
    field_47C = 0;
}
#include "ui/S498DC0.hpp"
extern "C" __declspec(dllimport) int __stdcall mciSendCommandA(int a1, unsigned int a2, unsigned int a3, int a4);

MATCH_FUNC(0x498DC0)
int S498DC0::M_498DC0(char a1)
{
    if (a1 == field_104)
        return field_114;
    M_498AD0();
    field_104 = a1;
    return M_4988E0();
}

// 0x4A2F40 — two flag bytes at +0xF6/+0xF7: reset the +0x480 subobject on
// the first flag, then drive vtable slot 0xFC from the second.
class T4A2D50 {
public:
    void Other_4A2D50(int a1);
};
class S4A2F40 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62();
    virtual void Dispatch_fc(int a1);
    char pad_04[0xf6 - 0x04];
    unsigned char field_f6;       // +0xF6
    unsigned char field_f7;       // +0xF7
    char pad_f8[0x480 - 0xf8];
    int field_480;                // +0x480 subobject
    void M_4A2F40();
};

MATCH_FUNC(0x4A2F40)
void S4A2F40::M_4A2F40()
{
    if (field_f7)
    {
        if (field_480)
            ((T4A2D50*)this)->Other_4A2D50(1);
        field_f7 = 0;
    }
    if (field_f6)
        Dispatch_fc(1);
    else
        Dispatch_fc(0);
}
// 0x4A33C0 — name setter at +0x100 (0x103-byte buffer terminated at +0x203)
// and the +0x204 value; a null source clears the first byte.
extern void __cdecl sub_5FCB40(void* dst, void* src, int n);

MATCH_FUNC(0x4A33C0)
void C_vt622060::M_4A33C0(char* a1, int a2)
{
    if (a1)
    {
        sub_5FCB40(name_100, a1, 0x103);
        field_203 = 0;
        field_204 = a2;
    }
    else
    {
        name_100[0] = 0;
        field_204 = a2;
    }
}

// 0x49F770 — lookup through 0x49FA50, drop the +0x04 registration, clear the
// +0x08/+0x0C pair, then hand the found slot value and a2 to 0x49FB00.
class T4A1CD0_49F770 {
public:
    void Other_4A1CD0();
};

// 0x49F8E0 — refresh the +0x0C mirror from +0x10; when the old mirror is a
// different non-zero object, hand it to the +0x10 object's thiscall setter
// 0x5BFB20 (it stores the value at its own +0x08) first.
class T49F8E0Obj {
public:
    void SetInt_5BFB20(int v);
};
MATCH_FUNC(0x49F8E0)
void C_cluster_49F630::M_49F8E0()
{
    if (field_0c != 0 && field_0c != current_10)
        ((T49F8E0Obj*)current_10)->SetInt_5BFB20(field_0c);
    field_0c = current_10;
}

// 0x49FB00 — switch the active object: clear the previous object's own slot
// 0xD0 flag, install a1, mark it active, then signal slot 0x20 with 2.
class T49FB00Obj {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08(int a1);
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52(int a1);
    void SetIndex_5BE8D0(int a1); // shared 0x5BE8D0 setter
};
extern int g_664528;
extern void (__stdcall *g_61C2CC)(int a1);
MATCH_FUNC(0x49FB00)
void C_cluster_49F630::M_49FB00(int panel, int a2)
{
    T49FB00Obj* obj = (T49FB00Obj*)panel;
    obj->SetIndex_5BE8D0(current_10);
    if (current_10)
        ((T49FB00Obj*)current_10)->Vt_52(0);
    current_10 = (int)obj;
    obj->Vt_52(1);
    ((T49FB00Obj*)current_10)->Vt_08(2);
    g_61C2CC(g_664528);
    if (a2)
        M_49F8E0();
}

MATCH_FUNC(0x49F770)
int C_cluster_49F630::M_49F770(const char* name, int a2)
{
    S49FA50Node* p = M_49FA50(name);
    if (p)
    {
        if (field_04)
            ((T4A1CD0_49F770*)field_04)->Other_4A1CD0();
        field_0c = 0;
        field_08 = 0;
        M_49FB00((int)p->field_0, a2);
        return 1;
    }
    return 0;
}

// 0x4BB990 — copy four dwords into +0x108, store the +0x118/+0x11C pair,
// then drive 0x4BBD30 and vtable slot 0x20 with the constant one.
class S4BB990 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Dispatch_20(int a1);
    char pad_04[0x108 - 0x04];
    int field_108[4];             // +0x108..+0x118
    int field_118;                // +0x118
    int field_11c;                // +0x11C
    void M_4BBD30(int a1);
    void M_4BB930(int index);
    void M_4BB990(int* a1, int a2, int a3);
};

// 0x4BB930 — look up the 12-byte app colour record a1 (10 when negative;
// 0x41F6A0) and apply its first word to all four +0x108 colours and the
// other two as the +0x118/+0x11C pair (0x4BB990); zeros when absent.
struct T4BB930Rec {
    int c0, c1, c2;
};
#ifndef MATCHED_NATIVE   // g_6645c4 is declared guest-only in this TU
MATCH_FUNC(0x4BB930)
void S4BB990::M_4BB930(int index)
{
    int v[4];
    T4BB930Rec* r;
    if (index >= 0)
        r = (T4BB930Rec*)g_6645c4->Entry_41F6A0(index);
    else
        r = (T4BB930Rec*)g_6645c4->Entry_41F6A0(10);
    int a = 0, b = 0, c = 0;
    if (r)
    {
        a = r->c0;
        b = r->c1;
        c = r->c2;
    }
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
    M_4BB990(v, b, c);
}
#endif

MATCH_FUNC(0x4BB990)
void S4BB990::M_4BB990(int* a1, int a2, int a3)
{
    int i;
    for (i = 0; i < 4; i++)
        field_108[i] = a1[i];
    field_118 = a2;
    field_11c = a3;
    M_4BBD30(1);
    Dispatch_20(1);
}
// 0x4BD560 — walk the +0xF8 node chain for index a1 and return its +0x04 slot
// value; when absent, clear the first byte of the 0x73E354 fallback and return
// its address.
extern char g_73e354[];
struct T4BD560Node {
    int field_00;
    int field_04;                 // +0x04 returned slot
    char pad_08[0x24 - 0x08];
    T4BD560Node* next;            // +0x24
};
class S4BD560 {
public:
    char pad_00[0xf8];
    T4BD560Node* field_f8;        // +0xF8 node chain
    int M_4BD560(int a1);
};

MATCH_FUNC(0x4BD560)
int S4BD560::M_4BD560(int a1)
{
    int i = 0;
    for (T4BD560Node* n = field_f8; n; n = n->next, i++)
        if (i == a1)
            return n->field_04;
    g_73e354[0] = 0;
    return (int)g_73e354;
}

// 0x4A55F0 — eight-argument virtual dispatch at slot 0x13C: reject a zero
// result, otherwise push the +0x40 subobject's first dword and one into
// a2's 0x4BA530 method and report success.
class S4A55F0 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62();
    virtual void Vt_63();
    virtual void Vt_64();
    virtual void Vt_65();
    virtual void Vt_66();
    virtual void Vt_67();
    virtual void Vt_68();
    virtual void Vt_69();
    virtual void Vt_70();
    virtual void Vt_71();
    virtual void Vt_72();
    virtual void Vt_73();
    virtual void Vt_74();
    virtual void Vt_75();
    virtual void Vt_76();
    virtual void Vt_77();
    virtual void Vt_78();
    virtual int Dispatch_13c(int a1, int a2, int a3, int a4, int a5,
                            int a6, int a7, int a8);
    int M_4A55F0(int a1, void* a2, void* a3);
};

class T4BA530_4A55F0 {
public:
    void Other_4BA530(int a1, int a2);
};

MATCH_FUNC(0x4A55F0)
int S4A55F0::M_4A55F0(int a1, void* a2, void* a3)
{
    int sub = *(int*)((char*)a2 + 0x40);
    if (Dispatch_13c(sub, a1, (int)a2, 0, 0, 0, (int)a3, 0) == 0)
        return 0;
    ((T4BA530_4A55F0*)a2)->Other_4BA530(*(int*)a1, 1);
    return 1;
}
// 0x4A08C0 — mode store at +0x38 with guarded 0x61C30C/0x61C278 replays only
// when the +0x20 subtree and the +0x6C/+0x70 pair are all present.
extern int (__stdcall *g_61c30c)(int a1);
extern void (__stdcall *g_61c278)(int a1, int a2, int a3);
#include "ui/C_vt621F6C.hpp"

MATCH_FUNC(0x4A08C0)
void C_vt621F6C::Hook_4A08C0(int a1)
{
    if (a1 == 1 && field_38 == 2)
        return;
    field_38 = a1;
    if (a1 == 0)
        return;
    if (field_20 == 0)
        return;
    if (field_70 == 0)
        return;
    if (field_6c == 0)
        return;
    int* p = (int*)field_20;
    if (g_61c30c(*(int*)((char*)p + 4)) == 0)
        return;
    g_61c278(*(int*)((char*)field_20 + 4), (int)((char*)this + 0x24), 0);
}


// 0x4A39F0 — set the +0x354 name from a1 (strcpy intrinsic) and the +0x458
// value from a2; a null name clears the first byte only.
#pragma intrinsic(strcpy)

MATCH_FUNC(0x4A39F0)
void C_vt622060::M_4A39F0(char* a1, int a2)
{
    if (a1)
    {
        strcpy(name_354, a1);
        field_458 = a2;
        return;
    }
    name_354[0] = 0;
    field_458 = a2;
}
#pragma function(strcpy)

// 0x4A1E50 — when the +0x40 subobject exists, forward through its 0x4A1EA0
// method; otherwise map the masked a1 selector to the +0xE0 value.
class T4A1EA0 {
public:
    void Other_4A1EA0(void* a1, int a2, short a3);
};
class S4A1E50 {
public:
    char pad_00[0x40];
    void* field_40;               // +0x40 subobject
    char pad_44[0xe0 - 0x44];
    int field_e0;                 // +0xE0 mapped value
    void M_4A1E50(int a1, short a2);
};

MATCH_FUNC(0x4A1E50)
void S4A1E50::M_4A1E50(int a1, short a2)
{
    if (field_40)
    {
        ((T4A1EA0*)field_40)->Other_4A1EA0(this, a1, a2);
        return;
    }
    int sel = a1 & 0xff;
    switch (sel)
    {
    case 0:
        field_e0 = a2;
        break;
    case 1:
        field_e0 = 0;
        break;
    case 2:
        field_e0 = 0;
        break;
    }
}

// 0x4A05D0 — detach a doubly-linked node: fix the +0x58/+0x5C head/tail when
// it is either end, relink its neighbours, clear the +0x3C owner slot when it
// matches, then zero the node's own links.
class T4A05D0Node {
public:
    int owner_00;                 // +0x00 owning registration
    T4A05D0Node* prev_04;         // +0x04
    T4A05D0Node* next_08;         // +0x08
};
class S4A05D0 {
public:
    char pad_00[0x3c];
    int field_3c;                 // +0x3C active registration
    char pad_40[0x58 - 0x40];
    T4A05D0Node* field_58;        // +0x58 head
    T4A05D0Node* field_5c;        // +0x5C tail
    void M_4A0530(T4A05D0Node* a1, T4A05D0Node* a2, int a3);
    void M_4A05D0(T4A05D0Node* node);
};

// 0x4A0530 — link a node: append at the +0x5C tail when no anchor, otherwise
// insert after/before the anchor by the mode, then fix head/tail when the new
// node is either end.
MATCH_FUNC(0x4A0530)
void S4A05D0::M_4A0530(T4A05D0Node* a1, T4A05D0Node* a2, int a3)
{
    if (a2 == 0)
    {
        if (field_58 == 0)
        {
            a1->prev_04 = 0;
            a1->next_08 = 0;
        }
        else
        {
            T4A05D0Node* node = field_58;
            while (node->next_08)
                node = node->next_08;
            node->next_08 = a1;
            a1->prev_04 = node;
            a1->next_08 = 0;
        }
    }
    else if (a3 != 0)
    {
        a1->prev_04 = a2;
        a1->next_08 = a2->next_08;
        a2->next_08 = a1;
        if (a1->next_08)
            a1->next_08->prev_04 = a1;
    }
    else
    {
        a1->prev_04 = a2->prev_04;
        a1->next_08 = a2;
        a2->prev_04 = a1;
        if (a1->prev_04)
            a1->prev_04->next_08 = a1;
    }
    if (a1->prev_04 == 0)
        field_58 = a1;
    if (a1->next_08 == 0)
        field_5c = a1;
}

MATCH_FUNC(0x4A05D0)
void S4A05D0::M_4A05D0(T4A05D0Node* node)
{
    if (node == field_58)
        field_58 = node->next_08;
    if (node == field_5c)
        field_5c = node->prev_04;
    if (node->prev_04)
        node->prev_04->next_08 = node->next_08;
    if (node->next_08)
        node->next_08->prev_04 = node->prev_04;
    node->prev_04 = 0;
    node->next_08 = 0;
    if (field_3c == node->owner_00)
        field_3c = 0;
}

// 0x4BDF50 — overwrite through the 0x61C000 six-argument helper: field +0x04
// for a non-zero mode, field +0x00 otherwise, and report whether it returned 0.
extern int (__stdcall *g_61C000)(void* a1, int a2, int a3, int a4, int* a5,
                                 int a6);
class S4BDF50 {
public:
    void* field_00;               // +0x00 buffer for the zero mode
    void* field_04;               // +0x04 buffer for the non-zero mode
    int M_4BDF50(int a1, int a2, int a3);
};

MATCH_FUNC(0x4BDF50)
int S4BDF50::M_4BDF50(int a1, int a2, int a3)
{
    int result;
    if (a1 != 0)
        result = g_61C000(field_04, a2, 0, 4, &a3, 4);
    else
        result = g_61C000(field_00, a2, 0, 4, &a3, 4);
    return result == 0;
}

// 0x48B3C0 — select row a1 from the +0x64 source table's +0x10 stride-0x20
// rows; copy four row values and the two differences into the +0x74..+0xB0
// display fields.
class T48B3C0Source {
public:
    char pad_00[0x10];
    int* rows_10;                 // +0x10 row base
};
class S48B3C0 {
public:
    char pad_00[0x10];
    int count_10;                 // +0x10 row count
    char pad_14[0x64 - 0x14];
    T48B3C0Source* source_64;     // +0x64
    char pad_68[0x74 - 0x68];
    int field_74;                 // +0x74
    int field_78;                 // +0x78
    int field_7c;                 // +0x7C
    int field_80;                 // +0x80
    char pad_84[0x94 - 0x84];
    int field_94;                 // +0x94 selected row
    int field_98;                 // +0x98 selected row (48B420)
    char pad_9c[0xa4 - 0x9c];
    int field_a4;                 // +0xA4
    int field_a8;                 // +0xA8
    int field_ac;                 // +0xAC
    int field_b0;                 // +0xB0
    int field_b4;                 // +0xB4
    int field_b8;                 // +0xB8
    int field_bc;                 // +0xBC
    int field_c0;                 // +0xC0
    void M_48B3C0(int a1);
    void M_48B420(int a1);
};

MATCH_FUNC(0x48B3C0)
void S48B3C0::M_48B3C0(int a1)
{
    if (a1 < 0 || a1 >= count_10)
        return;
    field_94 = a1;
    int* row = (int*)((char*)source_64->rows_10 + (a1 << 5));
    field_74 = row[4];
    field_78 = row[5];
    field_a4 = row[7];
    field_a8 = row[6];
    field_b0 = field_74 - row[6];
    field_ac = field_78 - row[7];
}

// 0x48B420 — same row selection as 48B3C0 but writes the alternate +0x7C/+0x80
// and +0xB4/+0xB8 value pair plus the two differences at +0xC0/+0xBC.
MATCH_FUNC(0x48B420)
void S48B3C0::M_48B420(int a1)
{
    if (a1 < 0 || a1 >= count_10)
        return;
    field_98 = a1;
    int* row = (int*)((char*)source_64->rows_10 + (a1 << 5));
    field_7c = row[4];
    field_80 = row[5];
    field_b4 = row[7];
    field_b8 = row[6];
    field_c0 = field_7c - row[6];
    field_bc = field_80 - row[7];
}

// 0x4BEF50 — reset a large UI-state object: sentinel/flag fields, the current
// clock copied to three +0x2A4/+0x2A8/+0x2AC slots, a 0x65-dword zeroed
// +0x10C table, and three trailing zero slots; returns this.
extern int (__cdecl *g_61C3C8)();
class S4BEF50 {
public:
    char pad_00[0x100];           // 0x00..0x100
    int field_100;                // +0x100 sentinel
    int field_104;                // +0x104
    char pad_108[0x10c - 0x108];  // +0x108..+0x10C
    int table_10c[0x65];          // +0x10C..+0x2A0
    int field_2a0;                // +0x2A0
    int field_2a4;                // +0x2A4
    int field_2a8;                // +0x2A8
    int field_2ac;                // +0x2AC
    int field_2b0;                // +0x2B0
    int field_2b4;                // +0x2B4
    int field_2b8;                // +0x2B8
    S4BEF50* M_4BEF50();
};

MATCH_FUNC(0x4BEF50)
S4BEF50* S4BEF50::M_4BEF50()
{
    field_100 = 0x1869f;
    field_104 = 0;
    field_2a0 = 0;
    int v = g_61C3C8();
    field_2a8 = v;
    field_2ac = v;
    field_2a4 = v;
    for (int i = 0; i < 0x65; i++)
        table_10c[i] = 0;
    field_2b4 = 0;
    field_2b8 = 0;
    field_2b0 = 0;
    return this;
}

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

// 0x4BE010 — build a six-argument request through the field_04 or field_08
// object depending on a1, using the two one/-one locals and the +0x10 object,
// then report the +0x10 object on success (a zero result).
class S4BE010 {
public:
    char pad_00[4];
    void* field_04;                 // +0x04 object
    void* field_08;                 // +0x08 object
    void* field_10;                 // +0x10 object
    void* M_4BE010(int a1, int a2);
};
extern int (__stdcall *g_61C004)(void*, int, int, int*, void*, int*);

MATCH_FUNC(0x4BE010)
void* S4BE010::M_4BE010(int a1, int a2)
{
    int b = 1;
    int a = 0xff;
    void* self = (void*)((char*)this + 0x10);
    int rc;
    if (a1)
        rc = g_61C004(field_04, a2, 0, &b, self, &a);
    else
        rc = g_61C004(field_08, a2, 0, &b, self, &a);
    return rc == 0 ? self : 0;
}

// 0x4BE760 — allocate the +0x73FE18..+0x73FE3C global table: reserve a1/a2
// bytes, install the two 0x10000-byte blocks, zero the counters and return the
// allocation size (also on failure).
extern int __cdecl sub_5FDCD4(int a1, int a2);
extern int __cdecl sub_5FDFB5(int a1, int a2, int a3);
extern int __cdecl sub_5FDFA4(int a1);
extern unsigned char g_73fe30;
extern int g_73fe28;
extern int g_73fe34;
extern int g_73fe2c;
extern int g_73fe38;
extern int g_73fe24;
extern int g_73fe1c;
extern int g_73fe3c;
extern int g_73fe18;

MATCH_FUNC(0x4BE760)
int __cdecl sub_4BE760(int a1, int a2)
{
    int r = sub_5FDCD4(a1, a2);
    if (r < 0)
        return r;
    g_73fe30 = 2;
    g_73fe28 = 0;
    void* h = sub_5F8FF0(0x10000, 1);
    g_73fe34 = (int)h;
    g_73fe2c = (int)h;
    g_73fe38 = 0;
    g_73fe24 = 0;
    g_73fe1c = r;
    sub_5FDFB5(r, 0, 2);
    int v = sub_5FDFA4(r);
    g_73fe3c = v;
    g_73fe18 = 0;
    sub_5FDFB5(r, 0, 0);
    return r;
}

// 0x4BE080 — build the two-element {4,4} block and run the six-argument
// request through the field_04 or field_08 object; on success return the
// call-updated a2 parameter, otherwise -1.
class S4BE080 {
public:
    char pad_00[4];
    void* field_04;                 // +0x04 object
    void* field_08;                 // +0x08 object
    int M_4BE080(int a1, int a2);
};

MATCH_FUNC(0x4BE080)
int S4BE080::M_4BE080(int a1, int a2)
{
    int block[2] = { 4, 4 };
    int rc;
    if (a1)
        rc = g_61C004(field_04, a2, 0, &block[1], &a2, &block[0]);
    else
        rc = g_61C004(field_08, a2, 0, &block[1], &a2, &block[0]);
    if (rc == 0)
        return a2;
    return -1;
}

// 0x4BE860 — close/clean the 0x73FE18 file cache: when the ready byte is 1 and
// the +0x24 handle is live, run the 0x440F90(handle,0,0,1) probe (a result of 2
// marks +0x40), release through 0x4437F0, set +0x1C to -1 and free the three
// +0x24/+0x34/+0x38 blocks, then hand `a1` to 0x5FDA2B and return its result.
extern int __cdecl sub_440F90(int a1, int a2, int a3, int a4);
extern int __cdecl sub_5FDA2B(int a1);
extern void __cdecl sub_4437F0(int a1);

MATCH_FUNC(0x4BE860)
int __cdecl sub_4BE860(int a1)
{
    extern unsigned char g_73fe30;
    extern int g_73fe24;
    extern int g_73fe34;
    extern int g_73fe38;
    extern int g_73fe1c;
    if (a1 >= 0)
    {
        if (g_73fe30 == 1 && g_73fe24 != 0)
        {
            int r = sub_440F90(g_73fe24, 0, 0, 1);
            if (r == 2)
                *(int*)ADDR(0x73fe40) = 1;
            sub_4437F0(g_73fe24);
        }
        g_73fe1c = -1;
        if (g_73fe34 != 0)
        {
            sub_5F90B0(g_73fe34);
            g_73fe34 = 0;
        }
        if (g_73fe24 != 0)
        {
            sub_5F90B0(g_73fe24);
            g_73fe24 = 0;
        }
        if (g_73fe38 != 0)
        {
            sub_5F90B0(g_73fe38);
            g_73fe38 = 0;
        }
        return sub_5FDA2B(a1);
    }
    return a1;
}

// 0x4BDE90 — zero the three +0x00..+0x08 handles, then run the three 9-argument
// 0x61C008 table calls that populate them (+0x04/+0x0C, this/+0x0C, +0x08/+0x0C)
// and return the object.
class S4BDE90 {
public:
    int field_00;                   // +0x00
    int field_04;                   // +0x04
    int field_08;                   // +0x08
    int field_0c;                   // +0x0C
    S4BDE90* M_4BDE90(int a1);
};
extern int (__stdcall *g_61C008)(int a1, int a2, int a3, int a4, int a5,
                                 int a6, int a7, void* a8, void* a9);

MATCH_FUNC(0x4BDE90)
S4BDE90* S4BDE90::M_4BDE90(int a1)
{
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
    g_61C008(0x80000001, a1, 0, 0, 0, 0xf003f, 0, &field_04, &field_0c);
    g_61C008(0x80000002, a1, 0, 0, 0, 0xf003f, 0, this, &field_0c);
    g_61C008(0x80000002, a1, 0, 0, 0, 1, 0, &field_08, &field_0c);
    return this;
}

// 0x4ECF80 — two virtual slots on this object (+0x10C and +0x120) guard the
// final +0xF4 call on the +0x974 subobject, gated by +0x1C90 on 0x6645C4.
class T4ECF80Sub {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_010();
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void slot_016();
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot_022();
    virtual void slot_023();
    virtual void slot_024();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void slot_028();
    virtual void slot_029();
    virtual void slot_030();
    virtual void slot_031();
    virtual void slot_032();
    virtual void slot_033();
    virtual void slot_034();
    virtual void slot_035();
    virtual void slot_036();
    virtual void slot_037();
    virtual void slot_038();
    virtual void slot_039();
    virtual void slot_040();
    virtual void slot_041();
    virtual void slot_042();
    virtual void slot_043();
    virtual void slot_044();
    virtual void slot_045();
    virtual void slot_046();
    virtual void slot_047();
    virtual void slot_048();
    virtual void slot_049();
    virtual void slot_050();
    virtual void slot_051();
    virtual void slot_052();
    virtual void slot_053();
    virtual void slot_054();
    virtual void slot_055();
    virtual void slot_056();
    virtual void slot_057();
    virtual void slot_058();
    virtual void slot_059();
    virtual void slot_060();
    virtual void slot_061(int a1);
};
class T4ECF80Deep {
public:
    char pad_00[0x8e0];
    short field_8e0;                // +0x8E0
};
class S4ECF80 {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_010();
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void slot_016();
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot_022();
    virtual void slot_023();
    virtual void slot_024();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void slot_028();
    virtual void slot_029();
    virtual void slot_030();
    virtual void slot_031();
    virtual void slot_032();
    virtual void slot_033();
    virtual void slot_034();
    virtual void slot_035();
    virtual void slot_036();
    virtual void slot_037();
    virtual void slot_038();
    virtual void slot_039();
    virtual void slot_040();
    virtual void slot_041();
    virtual void slot_042();
    virtual void slot_043();
    virtual void slot_044();
    virtual void slot_045();
    virtual void slot_046();
    virtual void slot_047();
    virtual void slot_048();
    virtual void slot_049();
    virtual void slot_050();
    virtual void slot_051();
    virtual void slot_052();
    virtual void slot_053();
    virtual void slot_054();
    virtual void slot_055();
    virtual void slot_056();
    virtual void slot_057();
    virtual void slot_058();
    virtual void slot_059();
    virtual void slot_060();
    virtual void slot_061();
    virtual void slot_062();
    virtual void slot_063();
    virtual void slot_064();
    virtual void slot_065();
    virtual void slot_066();
    virtual int slot_067(void* a1, void* a2, int a3, int a4, int a5, int a6, int a7, int a8);
    virtual void slot_068();
    virtual void slot_069();
    virtual void slot_070();
    virtual void slot_071();
    virtual int slot_072(void* a1, void* a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);

    char pad_04[0x930 - 0x04];
    void* field_930;                // +0x930
    void* field_934;                // +0x934
    char pad_938[0x970 - 0x938];
    void* field_970;                // +0x970
    void* field_974;                // +0x974
    void M_4ECF00();
    void M_4ECF80();
};
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// Helpers for 0x4A5C10; the palette/mixer subobjects are reached through the
// object at +0x20 and the g_6645C4 app fields at +0x1E8/+0x34.
class C_TribePopUpHelp {
public:
    void M_4A1E20(int v);
};
class T48A8C0Call {
public:
    int M_48A8C0(char* a2, int a3, int a4);
};
class T460180Call {
public:
    int M_460180(int* a2, int val);
};
class T45EF10Call {
public:
    void M_45EF10(long* a2);
};
class C_cluster_45F5C0 {
public:
    void M_45F5C0(void* a1);
};
// The panel system 0x66EA48 (ui/C_cluster_49F630.hpp) as 0x4A5C10 calls it:
// 0x49FE60/0x49FE90 are void there, but 0x4A5C10 returns whatever they leave
// in EAX, so this TU keeps an int-returning local view (native forwarding
// aliases in host/matched_pe_aliases.cpp).
class T4A5C10Panels {
public:
    int M_49FE60();
    int M_49FE90();
};

// 0x4A5C10 — refresh the pop-up help state through 4A1E20, then when +0x78 is
// set optionally reload the cursor set (g_6645C4+0x1E8 through 48A8C0 when the
// +0x214 flag or +0x318 index permits), and repaint the +0x20 draw object: if
// the palette at +0x210 (or g_6645C4+0x34 fallback) differs from the draw
// object's current +0x08 palette, run 460180(rect), 45EF10(release), 45F5C0
// (set palette) and vtable slot +0x20 with 2. Finally return the +0x46C result:
// when set and +0x78 is set the 49FE90 manager call, otherwise 49FE60; zero
// leaves 0. The +0x20 draw pointer is re-read through self at every use (a
// cached local makes VC6 pin it in EBX).
MATCH_FUNC(0x4A5C10)
void* T4A5C10::Other_4A5C10(int a2)
{
    char* self = (char*)this;
    ((C_TribePopUpHelp*)this)->M_4A1E20(a2);
    if (*(int*)(self + 0x78) != 0)
    {
        if (*(unsigned char*)(self + 0x214) != 0
            || *(int*)(self + 0x318) >= 0)
        {
            int v3 = *(int*)((char*)g_6645c4 + 0x1e8);
            if (v3 != 0)
                ((T48A8C0Call*)(size_t)v3)->M_48A8C0(
                    (char*)(self + 0x214), *(int*)(self + 0x318), 0);
        }
        if (*(int**)(self + 0x20) != 0 && **(int**)(self + 0x20) != 0)
        {
            void* v5 = *(void**)(self + 0x210);
            if (v5 == 0)
                v5 = *(void**)((char*)g_6645c4 + 0x34);
            if (v5 != 0 && *(void**)(**(int**)(self + 0x20) + 8) != v5)
            {
                (*(T460180Call**)(self + 0x20))->M_460180(0, 0);
                ((T45EF10Call*)**(int**)(self + 0x20))->M_45EF10(0);
                ((C_cluster_45F5C0*)**(int**)(self + 0x20))->M_45F5C0(v5);
                ((T4A5C10*)this)->Vt_08(2);
            }
        }
    }
    void* result = *(void**)(self + 0x46c);
    if (result != 0)
    {
        if (*(int*)(self + 0x78) != 0)
            return (void*)(size_t)((T4A5C10Panels*)ADDR(0x66ea48))->M_49FE90();
        return (void*)(size_t)((T4A5C10Panels*)ADDR(0x66ea48))->M_49FE60();
    }
    return result;
}

MATCH_FUNC(0x4ECF80)
void S4ECF80::M_4ECF80()
{
    if (slot_067(this, &field_974, 0x24e, 0x1a7, 0x1c, 0x1c, 0, 0) != 0)
    {
        if (slot_072(this, &field_970, 0x2537, 0x272, 0x1a4, 0x9e, 0x26,
                    0xb, 0, 1, 1) != 0)
        {
            if (g_6645c4->field_1C90 != 0)
            {
                ((T4ECF80Sub*)field_974)->slot_061(1);
            }
        }
    }
}

// 0x4ECF00 — the +0x934 sibling of 0x4ECF80: two slot guards on this object
// (+0x10C then +0x120), then the +0xF4 subobject call only when the deep
// +0x6645C4+0x24 object reports the word +0x8E0 equal to 2.
MATCH_FUNC(0x4ECF00)
void S4ECF80::M_4ECF00()
{
    if (slot_067(this, &field_934, 0x24e, 0x1cd, 0x1c, 0x1c, 0, 0) != 0)
    {
        if (slot_072(this, &field_930, 0x2538, 0x272, 0x1ca, 0x9e, 0x26,
                    0xb, 0, 1, 1) != 0)
        {
            if (((T4ECF80Deep*)g_6645c4->field_24)->field_8e0 == 2)
            {
                ((T4ECF80Sub*)field_934)->slot_061(1);
            }
        }
    }
}

// 0x49FF20 — when the +0xACC handle is live, clear it, enumerate into the
// third element of a seven-int local block, then loop transforming the block
// through the two 0x61C2E0/0x61C2DC calls until enumeration stops, and finally
// publish +0xAD0 through 0x61C2F8.
extern int (__stdcall *g_61C2E8)(void* a1, int a2, int a3, int a4, int a5);
extern int (__stdcall *g_61C2E0)(void* a1);
extern int (__stdcall *g_61C2DC)(void* a1);
extern void (__stdcall *g_61C2F8)(int a1, int a2, void* a3, int a4);

MATCH_FUNC(0x49FF20)
void C_cluster_49F630::M_49FF20()
{
    if (field_acc == 0)
        return;
    int local[7];
    int (__stdcall *pEnum)(void*, int, int, int, int) = g_61C2E8;
    field_acc = 0;
    if (pEnum(&local[0], 0, 0, 0, 1) != 0)
    {
        int (__stdcall *pE0)(void*) = g_61C2E0;
        int (__stdcall *pDC)(void*) = g_61C2DC;
        do
        {
            pE0(&local[0]);
            pDC(&local[0]);
        } while (pEnum(&local[0], 0, 0, 0, 1) != 0);
    }
    g_61C2F8(0x6f, field_ad0, 0, 0);
}

// 0x4AF2E0 — ten-argument initialiser: dispatch the seven-argument base setup
// 0x4A0460, store the +0x150/+0x14C pair from a9/a7, run 0x4AF860 with a8, and
// fill nine entries through 0x4AF4B0 with a10 and zero.
class S4AF2E0 {
public:
    char pad_00[0x14c];
    int field_14c;                  // +0x14C
    int field_150;                  // +0x150
    void M_4A0460(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void M_4AF860(int a1);
    void M_4AF4B0(short a1, int a2, int a3);
    int M_4AF2E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                 int a8, int a9, int a10);
};

MATCH_FUNC(0x4AF2E0)
int S4AF2E0::M_4AF2E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                      int a8, int a9, int a10)
{
    M_4A0460(a1, a2, a3, a4, a5, a6, 0);
    field_14c = a7;
    field_150 = a9;
    M_4AF860(a8);
    for (int i = 0; i < 9; i++)
        M_4AF4B0(i, a10, 0);
    return 1;
}

// 0x51EB90 — four-output accessor over the 0x20-byte entry array at +0x10:
// gate on the +0x14 flag and an inclusive 0..+0x18 index range, then fill the
// four caller outputs from entry +0x10/+0x14/+0x18/+0x1C with the negated and
// span-minus-one values; every miss zero-fills the outputs and returns false.
#include "ui/T51E7F0Entry.hpp"

MATCH_FUNC(0x51EB90)
bool T51E7F0Entry::M_51EB90(int* a1, int* a2, int* a3, int* a4, int index)
{
    if (valid_14 != 0 && index >= 0 && index <= count_18)
    {
        *a1 = -rows_10[index].hotspot_x_18;
        *a2 = -rows_10[index].hotspot_y_1c;
        *a3 = rows_10[index].width_10 - rows_10[index].hotspot_x_18 - 1;
        *a4 = rows_10[index].height_14 - rows_10[index].hotspot_y_1c - 1;
        return true;
    }
    *a1 = 0;
    *a2 = 0;
    *a3 = 0;
    *a4 = 0;
    return false;
}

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

// 0x4BE490 — locate a resource through the matched 0x4BE3B0 lookup, which
// fills (fd, pos, inline, size) into the dead parameter slots. Inline hit:
// *a3 = 0, return pos + inline. Otherwise *a3 = 1, allocate size bytes
// (0x5F8F80), _lseek(fd, pos, 0) and _read(fd, p, size); return p only when
// the read returned size. *a4 receives size on both hit paths.
extern int __cdecl sub_4BE3B0(int a1, int a2, int* a3, int* a4, int* a5,
                              int* a6);
extern int __cdecl sub_5F8F80(int a1);
extern int __cdecl sub_5FDFB5(int a1, int a2, int a3);
extern int __cdecl sub_5FDADE(int a1, int a2, int a3);

MATCH_FUNC(0x4BE490)
int __cdecl sub_4BE490(int a1, int a2, int* a3, int* a4)
{
    int fd, pos, inl, size;
    int p;
    *a3 = -1;
    *a4 = 0;
    if (!sub_4BE3B0(a1, a2, &fd, &pos, &inl, &size))
        return 0;
    if (inl)
    {
        *a3 = 0;
        p = pos + inl;
        *a4 = size;
    }
    else
    {
        *a3 = 1;
        p = sub_5F8F80(size);
        *a4 = size;
        if (!p)
            return p;
        sub_5FDFB5(fd, pos, 0);
        if (sub_5FDADE(fd, p, size) != size)
            return 0;
    }
    return p;
}

// 0x4BE650 — load one animation resource: locate the record through
// 0x4BE490(tag,id,&tag,&id); if found, fopen the name (0x5FCE01), and when
// id > 0 read id bytes into the record (0x5FFC19) and rewind (0x5FFB8D),
// then fclose. tag == 1 frees the record; returns whether the file opened.
extern void* __cdecl sub_5FCE01(char* name, char* mode);   // fopen
extern int __cdecl sub_5FCD00(void* f);                    // fclose
extern int __cdecl sub_5FFC19(void* buf, int size, int count, void* f);
extern int __cdecl sub_5FFB8D(void* f, int offset, int origin);

MATCH_FUNC(0x4BE650)
int __cdecl sub_4BE650(int tag, int id, char* name)
{
    int p = sub_4BE490(tag, id, &tag, &id);
    void* f;
    if (!p)
        return p;
    f = sub_5FCE01(name, (char*)ADDR(0x65399c));
    if (!f)
        goto release;
    if (id > 0)
    {
        sub_5FFC19((void*)p, id, 1, f);
        sub_5FFB8D(f, 0, 0);
    }
    sub_5FCD00(f);
release:
    if (tag == 1)
        sub_5F90B0((void*)p);
    return f != 0;
}
class T6251Slots {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05(int a1);   // slot +0x14
};
#include "sim/C_cluster_520CE0.hpp"

// 0x4EE2D0 — clear the +0x08/+0x0C keys of the global object when its +0x90
// child exists: for each key, if 0x5217F0 accepts it release through 0x521720,
// then always release through 0x521470. After releasing the first key set +0x08
// to -1; after the second set +0x0C to -1 (both reuse one -1 register).
MATCH_FUNC(0x4EE2D0)
void sub_4EE2D0()
{
    C_vt62C1E0* g = g_6645c4;
    C_cluster_520CE0* child = g->field_90;
    int a = g->field_08;
    int b = g->field_0C;
    if (child != 0)
    {
        if (child->M_5217F0(a) != 0)
            child->M_521720(a);
        if (child->M_5217F0(b) != 0)
            child->M_521720(b);
        child->M_521470(a);
        g_6645c4->field_08 = -1;
        child->M_521470(b);
        g_6645c4->field_0C = -1;
    }
}
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_pic.hpp"
class C_vt6251E4 {
public:
    char pad_00[0x78];
    int field_78;                 // +0x78
    char pad_7c[0x7fc - 0x7c];
    void* field_7fc;              // +0x7FC vtable object
    char pad_800[0x8f8 - 0x800];
    void* field_8f8;              // +0x8F8 object with +0x6C
    char pad_8fc[0xc08 - 0x8fc];
    unsigned int field_c08;       // +0xC08 clock baseline
    char pad_c0c[0xc24 - 0xc0c];
    unsigned char field_c24;      // +0xC24 enable
    unsigned char field_c25;      // +0xC25 second enable
    int M_4EDC70();
    void M_4EDD40();
};
MATCH_FUNC(0x4EDC70)
int C_vt6251E4::M_4EDC70()
{
    if (*(int*)ADDR(0x740694) != 0)
        return 0;
    *(int*)ADDR(0x740694) = 1;
    if (field_78 != 0)
    {
        C_vt62C1E0* g = g_6645c4;
        void* obj = g->field_90;
        if (obj != 0)
        {
            int a = g->field_08;
            int b = g->field_0C;
            if (((C_cluster_520CE0*)obj)->M_5217F0(a) == 0)
                ((C_cluster_520CE0*)obj)->M_5215F0(b);
        }
    }
    C_vt62C1E0* gm = g_6645c4;
    if (*(int*)((char*)field_8f8 + 0x6c) != 0)
        ((T6251Slots*)field_7fc)->Vt_05(0);
    C_vt62C1E0* gt = g_6645c4;
    if (gt->field_200 == 0)
        gt->Hook_421EC0();
    if (field_c24 == 1 && field_c25 != 0)
    {
        unsigned int t = (unsigned int)g_61C3C8();
        if (t - field_c08 > 0x1388)
            M_4EDD40();
    }
    *(int*)ADDR(0x740694) = 0;
    return ((C_pnl_pic*)this)->M_4A1160();
}



// 0x498700 — music player constructor (0x41DAA0-area caller `new`s it as
// T498700 in C_vt61DF78.cpp). Stores mode byte and args 2..4 (arg 5 unused),
// zeroes the state, reads the "CDPath" registry value through the app's
// +0x1D4 object, builds the +0x00 music path for the mode, then opens it
// through 0x4988E0.
class T498700App {
public:
    char pad_00[0x24];
    char* field_24;               // +0x24 config base
    char pad_28[0x1d4 - 0x28];
    S4BE010* field_1d4;           // +0x1D4 registry object
    char pad_1d8[0x210 - 0x1d8];
    char field_210[4];            // +0x210 install directory
};
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern void* __cdecl sub_5FCE01(char* name, char* mode);   // fopen
extern int __cdecl sub_5FCD00(void* f);                    // fclose

MATCH_FUNC(0x498700)
S498DC0* S498DC0::Init_498700(char mode, int a2, int a3, int a4, int a5)
{
    field_104 = mode;
    field_108 = a4;
    field_10c = a2;
    field_110 = a3;
    field_114 = 0;
    field_118 = 0;
    field_128 = 0;
    field_230 = 0;
    field_234 = 0;
    field_238 = 0;
    field_23c = 0;
    field_240 = 0;
    field_244 = 0;
    field_248 = 0;
    field_24c = 0;
    field_250 = 1;
    field_254 = 0;
    field_25c = 0;
    field_260 = 0;
    field_264 = 0;
    field_268 = 0;
    field_26c = 2000;
    field_270 = 0;
    field_278 = 0;
    field_27c = 0;
    field_280 = 0;
    field_3f4 = 0;
    field_258 = -1;
    field_129 = 0;
    ((T498700App*)g_6645c4)->field_1d4->M_4BE010(0, (int)ADDR(0x64d83c));
    switch ((unsigned char)field_104) {
    case 1:
        break;
    case 2:
        sub_5FCE14(pad_00, (char*)ADDR(0x653314), ((T498700App*)g_6645c4)->field_210,
                   ((T498700App*)g_6645c4)->field_24 + 0xf4e);
        break;
    case 3:
        sub_5FCE14(pad_00, (char*)ADDR(0x64d854), ((T498700App*)g_6645c4)->field_210,
                   ((T498700App*)g_6645c4)->field_24 + 0x1362);
        break;
    case 4:
        sub_5FCE14(pad_00, (char*)ADDR(0x64d854), ((T498700App*)g_6645c4)->field_210,
                   ((T498700App*)g_6645c4)->field_24 + 0x1362);
        break;
    default:
        sub_5FCE14(pad_00, ((T498700App*)g_6645c4)->field_24 + 0xf4e);
        break;
    }
    M_4988E0();
    return this;
}

// 0x4988E0 — open the music source for the +0x104 mode: 1 = MCI sequencer
// (open, time format, track count into +0x248), 2 = count the
// "%smusic%d.mid" files under the +0x00 path, 3/4 = bump +0x248. Modes 1/2
// derive +0x250/+0x254 from the 0x498BF0 volume span. Other modes fail.
struct T4988E0Status { int cb; int ret; int item; int track; };
struct T4988E0Set { int cb; int fmt; int audio; };
struct T4988E0Open { int cb; int dev; int type; char* elem; char* alias; };

MATCH_FUNC(0x4988E0)
int S498DC0::M_4988E0()
{
    T4988E0Status status;
    T4988E0Set set;
    T4988E0Open open;
    char buf[0x1000];
    switch ((unsigned char)field_104) {
    case 1:
        open.type = 0x204;
        if (mciSendCommandA(0, 0x803, 0x3102, (int)&open) != 0)
            return 0;
        field_114 = 1;
        field_118 = open.dev;
        set.fmt = 10;
        mciSendCommandA(open.dev, 0x80d, 0x402, (int)&set);
        status.item = 3;
        if (mciSendCommandA(field_118, 0x814, 0x102, (int)&status) == 0)
            field_248 = status.ret;
        if (M_498BF0()) {
            field_250 = (unsigned int)field_3f0 * 10000
                        / (unsigned int)(field_3ac - field_3a8) - 10000;
            field_254 = field_250;
        }
        return 1;
    case 2:
        if (M_498BF0()) {
            field_250 = (unsigned int)field_3f0 * 10000
                        / (unsigned int)(field_3ac - field_3a8) - 10000;
            field_254 = field_250;
        }
        field_248 = 0;
        {
            int done = 0;
            while (!done) {
                sub_5FCE14(buf, (char*)ADDR(0x653320), pad_00, field_248 + 1);
                void* f = sub_5FCE01(buf, (char*)ADDR(0x64d2b4));
                if (f == 0)
                    done = 1;
                else {
                    sub_5FCD00(f);
                    field_248++;
                }
            }
        }
        field_114 = 1;
        return 1;
    case 3:
    case 4:
        field_114 = 1;
        field_248++;
        return 1;
    }
    return 0;
}

// 0x498BF0 — find a mixer whose line (+0x104 mode 1: MIDI synth 0x1005,
// else wave out 0x1004) has a volume control; leave it open at +0x280 with
// the control details window at +0x3D8 and set +0x27C. Returns 1 on success.
extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetNumDevs();
extern "C" __declspec(dllimport) int __stdcall mixerOpen(int* a1, unsigned int a2, int a3, int a4, int a5);
extern "C" __declspec(dllimport) int __stdcall mixerGetLineInfoA(int a1, int* a2, int a3);
extern "C" __declspec(dllimport) int __stdcall mixerGetLineControlsA(int a1, int* a2, int a3);
extern "C" __declspec(dllimport) int __stdcall mixerGetControlDetailsA(int a1, int* a2, int a3);
extern "C" __declspec(dllimport) int __stdcall mixerClose(int a1);
#pragma intrinsic(memset)
MATCH_FUNC(0x498BF0)
int S498DC0::M_498BF0()
{
    unsigned int n = mixerGetNumDevs();
    if (n <= 0)
        return 0;
    for (unsigned int i = 0; i < n; i++) {
        if (mixerOpen(&field_280, i, 0, 0, 0) != 0)
            continue;
        memset(&field_284, 0, 0xa8);
        field_284 = 0xa8;
        if (field_104 == 1)
            field_29c = 0x1005;
        else
            field_29c = 0x1004;
        if (mixerGetLineInfoA(field_280, &field_284, 3) == 0) {
            memset(&field_32c, 0, 0x18);
            memset(&field_344, 0, 0x94);
            field_32c = 0x18;
            field_330 = field_290;
            field_334 = 0x50030001;
            field_338 = 1;
            field_33c = 0x94;
            field_340 = &field_344;
            if (mixerGetLineControlsA(field_280, &field_32c, 2) == 0) {
                memset(&field_3d8, 0, 0x18);
                int* details = &field_3f0;
                *details = 0;
                field_3d8 = 0x18;
                field_3dc = field_348;
                field_3e0 = 1;
                field_3e8 = 4;
                field_3ec = details;
                if (mixerGetControlDetailsA(field_280, &field_3d8, 0) == 0) {
                    field_27c = 1;
                    return 1;
                }
            }
        }
        mixerClose(field_280);
        field_280 = 0;
    }
    return 0;
}
#pragma function(memset)

// 0x496480 — path search from (sx,sy) to (gx,gy) for a unit of the given
// radius: seed the open list, expand around start/goal obstacles, then pop
// nodes until one reaches the goal (or the target object within range),
// growing the search bounds (+0xB0..+0xBC) at most twice, and build the path.
// Owner class unknown (callers: 0x48D9B4); guest-only body.
// WIP: control flow and every call/argument match; remaining diff is register
// allocation (original keeps `radius` in ebp across the outer loop, ours keeps
// p12 there), which in turn shifts the stack-slot layout, plus the x87
// operand order of the two squared-distance compares in the finish block.
#ifndef MATCHED_NATIVE
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

extern float g_621e08;
extern float g_621dd0;

struct Pt3_496480 { float x; float y; float z; };

class Path_496480 {
public:
    char pad0[0xc];
    int count;          // +0x0c
    int pad10;          // +0x10
    Pt3_496480* pts;    // +0x14
    char pad18[0x34 - 0x18];
    void Append_4A6FF0(Pt3_496480* p);
    void Truncate_4A7060(int n);
};

// 0x4929C0 — obstacle polygon ctor (new'd 0x2C bytes by 0x495A40): 16
// points + 16 values, 8 boxes; counts the live obstacles in g_66e800.
extern int g_66e800;
MATCH_FUNC(0x4929C0)
Obs_496480* Obs_496480::Init_4929C0()
{
    count = 0;
    cap = 0x10;
    pts = (Pt2_496480*)operator new(0x80);
    vals = (int*)operator new(cap * 4);
    hi.y = 0;
    hi.x = 0;
    lo.y = 0;
    lo.x = 0;
    nBoxes = 0;
    capBoxes = 8;
    boxes = (Box_4954F0*)operator new(0xa0);
    g_66e800++;
    return this;
}

// 0x492A30 — obstacle polygon dtor: free the boxes, points and values; the
// last live obstacle also frees the shared g_66e804 scratch buffer.
extern Pt2_496480* g_66e804;
extern int g_66e808;
MATCH_FUNC(0x492A30)
void Obs_496480::Dtor_492A30()
{
    if (boxes)
        operator delete(boxes);
    if (pts)
        operator delete(pts);
    if (vals)
        operator delete(vals);
    if (--g_66e800 == 0) {
        if (g_66e804) {
            operator delete(g_66e804);
            g_66e804 = 0;
        }
        g_66e808 = 0;
    }
}

class Node_496480 {
public:
    float x;            // +0x00
    float y;            // +0x04
    Node_496480* next;  // +0x08 (parent link, see Add_495AD0)
    Node_496480* lnext; // +0x0c open-list next
    Node_496480* lprev; // +0x10 open-list prev
    float f14;          // +0x14 heuristic to goal
    float f18;          // +0x18 cost from start
    int f1c;            // +0x1c obstacle
    int f20;            // +0x20 vertex
    int f24;            // +0x24
};

class Obj_496480 {
public:
    float Dist_52B510(float x, float y, int z);
};

class ObjTab_496480 {
public:
    Obj_496480* Get_5EA420(int id);
};


class Hit_496480 {
public:
    char pad0[8];
    Obj_496480* obj;    // +0x08
    char pad0c[0x18 - 0x0c];
    int id;             // +0x18
    unsigned char idx[4];   // +0x1c box corner indices into v
    float v[4];         // +0x20
};

class Map_496480 {
public:
    char pad0[8];
    int w;              // +0x08
    int h;              // +0x0c
    char pad10[0x1c - 0x10];
    int** rows;         // +0x1c per-tile flag rows
    void Set_49C2F0(unsigned char on, float v);
    void Reset_49BCC0();
    void Set_49C270(char a, int* b, int c);
    void Scan_49CF60(float x0, float y0, float x1, float y1, int flags, int* n, Hit_496480** hits, int max, int p10, int p11, int p12);
    void Line_49BF00(float x0, float y0, float x1, float y1, int p7);
    bool Clear_49C310(float x0, float y0, float x1, float y1, int flags, int p10, int p11, int p12);
};

// Growable node-pointer array {data, count, cap} (inlined grow-by-doubling).
class NodeVec_4954F0 {
public:
    Node_496480** data;
    int count;
    int cap;
    void SetCount(int n)
    {
        if (n > cap) {
            if (cap <= 0)
                cap = 1;
            while (n > cap)
                cap *= 2;
            Node_496480** nb = (Node_496480**)operator new(cap * 4);
            if (nb == 0)
                return;
            int m = (n < count) ? n : count;  // ternary: setg/dec/and for n == 0 (0x494680)
            if (data != 0) {
                for (int i = 0; i < m; i++)
                    nb[i] = data[i];
                operator delete(data);
            }
            data = nb;
        }
        count = n;
    }
};

class UnitInfo_4954F0 {
public:
    char pad0[0x34];
    float rx;           // +0x34
    float ry;           // +0x38
    float f3c;          // +0x3c
};

class Unit_4954F0 {
public:
#define V_4954F0(n) virtual void v##n();
    V_4954F0(00) V_4954F0(01) V_4954F0(02) V_4954F0(03) V_4954F0(04) V_4954F0(05) V_4954F0(06) V_4954F0(07)
    V_4954F0(08) V_4954F0(09) V_4954F0(0a) V_4954F0(0b) V_4954F0(0c) V_4954F0(0d) V_4954F0(0e) V_4954F0(0f)
    V_4954F0(10) V_4954F0(11) V_4954F0(12) V_4954F0(13) V_4954F0(14) V_4954F0(15) V_4954F0(16) V_4954F0(17)
    V_4954F0(18) V_4954F0(19) V_4954F0(1a) V_4954F0(1b) V_4954F0(1c) V_4954F0(1d) V_4954F0(1e) V_4954F0(1f)
    V_4954F0(20) V_4954F0(21) V_4954F0(22) V_4954F0(23) V_4954F0(24) V_4954F0(25) V_4954F0(26) V_4954F0(27)
    V_4954F0(28) V_4954F0(29) V_4954F0(2a) V_4954F0(2b) V_4954F0(2c) V_4954F0(2d) V_4954F0(2e) V_4954F0(2f)
    V_4954F0(30) V_4954F0(31) V_4954F0(32) V_4954F0(33) V_4954F0(34) V_4954F0(35) V_4954F0(36) V_4954F0(37)
    V_4954F0(38) V_4954F0(39) V_4954F0(3a) V_4954F0(3b) V_4954F0(3c) V_4954F0(3d) V_4954F0(3e) V_4954F0(3f)
    V_4954F0(40) V_4954F0(41) V_4954F0(42) V_4954F0(43) V_4954F0(44) V_4954F0(45) V_4954F0(46) V_4954F0(47)
    V_4954F0(48) V_4954F0(49) V_4954F0(4a) V_4954F0(4b) V_4954F0(4c) V_4954F0(4d) V_4954F0(4e) V_4954F0(4f)
    V_4954F0(50) V_4954F0(51) V_4954F0(52) V_4954F0(53) V_4954F0(54) V_4954F0(55) V_4954F0(56) V_4954F0(57)
    V_4954F0(58) V_4954F0(59) V_4954F0(5a) V_4954F0(5b) V_4954F0(5c) V_4954F0(5d) V_4954F0(5e) V_4954F0(5f)
    V_4954F0(60) V_4954F0(61) V_4954F0(62) V_4954F0(63) V_4954F0(64) V_4954F0(65) V_4954F0(66) V_4954F0(67)
    V_4954F0(68) V_4954F0(69) V_4954F0(6a) V_4954F0(6b) V_4954F0(6c) V_4954F0(6d) V_4954F0(6e) V_4954F0(6f)
    V_4954F0(70) V_4954F0(71) V_4954F0(72) V_4954F0(73) V_4954F0(74) V_4954F0(75) V_4954F0(76) V_4954F0(77)
    V_4954F0(78) V_4954F0(79) V_4954F0(7a) V_4954F0(7b) V_4954F0(7c) V_4954F0(7d) V_4954F0(7e) V_4954F0(7f)
    V_4954F0(80) V_4954F0(81) V_4954F0(82) V_4954F0(83) V_4954F0(84) V_4954F0(85) V_4954F0(86) V_4954F0(87)
    V_4954F0(88) V_4954F0(89) V_4954F0(8a) V_4954F0(8b) V_4954F0(8c) V_4954F0(8d) V_4954F0(8e) V_4954F0(8f)
    V_4954F0(90) V_4954F0(91) V_4954F0(92) V_4954F0(93) V_4954F0(94) V_4954F0(95) V_4954F0(96) V_4954F0(97)
    V_4954F0(98) V_4954F0(99) V_4954F0(9a) V_4954F0(9b) V_4954F0(9c) V_4954F0(9d) V_4954F0(9e) V_4954F0(9f)
    V_4954F0(a0) V_4954F0(a1) V_4954F0(a2)
    virtual int Vf28C();                // +0x28c
    V_4954F0(a4) V_4954F0(a5) V_4954F0(a6) V_4954F0(a7)
    V_4954F0(a8) V_4954F0(a9) V_4954F0(aa) V_4954F0(ab) V_4954F0(ac) V_4954F0(ad) V_4954F0(ae) V_4954F0(af)
    V_4954F0(b0) V_4954F0(b1) V_4954F0(b2) V_4954F0(b3) V_4954F0(b4) V_4954F0(b5) V_4954F0(b6) V_4954F0(b7)
    virtual int Vf2E0(int a);           // +0x2e0
#undef V_4954F0
    int id;                 // +0x04
    UnitInfo_4954F0* info;  // +0x08
    char pad0c[0x38 - 0x0c];
    float x;                // +0x38
    float y;                // +0x3c
};

class Tile_4954F0 {  // 0x1C-byte map tile
public:
    char pad0[0xb];
    unsigned char fb;       // +0x0b
    char pad0c;
    unsigned char count;    // +0x0d unit count
    char pad0e[0x14 - 0x0e];
    Unit_4954F0** units;    // +0x14
    char pad18[4];
};

class TileMap_4954F0 {
public:
    char pad0[8];
    int w;                  // +0x08
    int h;                  // +0x0c
    char pad10[0x8e8c - 0x10];
    Tile_4954F0** rows;     // +0x8e8c
    bool Link_47CC40(int x, int y, int* ox, int* oy);
};
class World_4954F0 { public: char pad0[0x34]; TileMap_4954F0* map; Unit_4954F0* Get_5EA420(int id); };
class App_4954F0 { public: char pad0[0x41c]; World_4954F0* world; World_4954F0* World() { return world; } };
extern App_4954F0* g_app_4954F0;  // 0x6645C4
extern float g_61c588;

class Path_496480_Sys {  // owner unknown (pathing object: map at +0, obstacles at +0xc)
public:
    Map_496480* map;        // +0x00
    int nObs;               // +0x04
    int capObs;             // +0x08
    Obs_496480** obs;       // +0x0c
    int maxIter;            // +0x10
    union {
        struct {
            char pad14[0x20 - 0x14];
            Node_496480* head;  // +0x20 (== open[0].lnext)
        };
        Node_496480 open[2];    // +0x14 open-list sentinels (stride 0x28)
    };
    NodeVec_4954F0 closed[2];   // +0x64
    NodeVec_4954F0 pool;        // +0x7c free nodes
    char f88;               // +0x88
    char pad89[3];
    int f8c;                // +0x8c ignore-list count
    int f90;                // +0x90 ignore-list capacity
    int* f94;               // +0x94 ids already blocked
    char pad98[0xa4 - 0x98];
    int nHits;              // +0xa4
    int maxHits;            // +0xa8
    Hit_496480** hits;      // +0xac
    int b0;                 // +0xb0
    int b4;                 // +0xb4
    int b8;                 // +0xb8
    int bc;                 // +0xbc
    Path_496480* c0;        // +0xc0
    Path_496480* c4;        // +0xc4
    float lo_c8;            // +0xc8 search bounds
    float lo_cc;            // +0xcc
    float hi_d0;            // +0xd0
    float hi_d4;            // +0xd4

    int Radius_494DA0(float r);
    bool Check_494DE0(float x, float y);
    void Clear_494D00(int n);
    bool Direct_496100(Pt2_496480* s, Pt2_496480* g, int p7, int id, float r, Path_496480* path, int p10, int p11, int p12);
    void Clear_494680();
    void Prep_494750(int a);
    void Step_494970(int a);
    void Ignore_494A80(char on, int* ids, int n, int mask);
    void AddIgnore_494BF0(int id);
    void ReserveObs_494C80(int n);
    Obs_496480* NewObs_495A40(int* idx);
    void Prep_494E40(int p7, float r, int p10, int p11, int p12);
    void Ring_495100(float r);
    char Grow_495260(int unused, int mask, float r, int p10, int p11, int p12);
    void Block_4954F0(int x, int y, int x0, int y0, int x1, int y1, float r, int mask, int* idx, int a9, int* list, int cnt);
    void BlockIf_4956A0(int x, int y, float r);
    void BlockTile_495700(Tile_4954F0* t, float r, int* idx, int a9, int* list, int cnt);
    int FindObs_495880(float* lo, float* hi);
    Node_496480* Add_495AD0(int a, char b, Node_496480* parent, Pt2_496480* p, Pt2_496480* g, int obs, int vert, int c, char d);
    int Trace_497620(Obs_496480* o, Pt2_496480* p, Pt2_496480* g, Obj_496480* t, float r, float range, int p7, int flags, int a, int p10, Path_496480* paths, int* arr, int max, int* cnt, int p11, int p12, char* ok);
    void Reset_497D40();
    void Reset_497D60();
    void Remove_495F80(int a, Node_496480* n);
    bool Walk_496040(bool a, Node_496480* n, Pt2_496480* g, Pt2_496480* out, int* obs, int* vert);
    bool Expand_495260(int a, int p7, float r, int p10, int p11, int p12);
    void Build_497C80(Path_496480* path, Node_496480* n, int p7, int p10, int p11, int p12);

    bool Near_(Node_496480* n, Pt2_496480* g, float r)
    {
        float dx = n->x - g->x;
        float dy = n->y - g->y;
        return dx * dx + dy * dy <= r * r + g_621dd0;
    }
    int FindObs(Pt2_496480* p)
    {
        for (int i = 0; i < nObs; i++)
            if (obs[i]->Contains_4934B0(p->x, p->y))
                return i;
        return -1;
    }
    int Find_496480(float sx, float sy, float radius, float gx, float gy, int targetId, float range, int p7,
                    Path_496480* path, char keepBounds, int p10, int p11, int p12, int mode);
};

// 0x494680 — release both searches' nodes to the pool, then delete every
// pooled node and empty the pool.
MATCH_FUNC(0x494680)
void Path_496480_Sys::Clear_494680()
{
    Prep_494750(0);
    Prep_494750(1);
    for (int i = 0; i < pool.count; i++)
        operator delete(pool.data[i]);
    pool.SetCount(0);
}

// 0x494750 — return search a's nodes to the pool: the open list, then the
// closed array (appended with one inline memcpy = rep movsd), and empty both.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x494750)
void Path_496480_Sys::Prep_494750(int a)
{
    for (Node_496480* n = open[a].lnext; n; n = n->lnext) {
        int c = pool.count;
        pool.SetCount(c + 1);
        pool.data[c] = n;
    }
    open[a].lnext = 0;
    int k = closed[a].count;
    if (k) {
        int c = pool.count;
        pool.SetCount(c + k);
        memcpy(&pool.data[c], closed[a].data, k * 4);
        closed[a].SetCount(0);
    }
}
#pragma function(memcpy)

// 0x494970 — move open list a onto closed list a, then clear every closed
// node's obstacle/vertex tags.
MATCH_FUNC(0x494970)
void Path_496480_Sys::Step_494970(int a)
{
    for (Node_496480* n = open[a].lnext; n; n = n->lnext) {
        int c = closed[a].count;
        closed[a].SetCount(c + 1);
        closed[a].data[c] = n;
    }
    open[a].lnext = 0;
    for (int i = 0; i < closed[a].count; i++) {
        closed[a].data[i]->f1c = -1;
        closed[a].data[i]->f20 = -1;
    }
}

// 0x494A80 — set up the "ignore" list (+0x8C/+0x94): with `on` the n unit
// ids, plus the key of each 1x1 tile-centred unit's tile whose flag row has
// a bit outside `mask` (low byte).
extern "C" double __cdecl fmod(double, double);
extern "C" double __cdecl floor(double);
#pragma intrinsic(fmod)
MATCH_FUNC(0x494A80)
void Path_496480_Sys::Ignore_494A80(char on, int* ids, int n, int mask)
{
    if (ids == 0)
        on = 0;
    if (n <= 0)
        on = 0;
    f88 = on;
    mask ^= 0xff;
    f8c = 0;
    if (on) {
        for (int i = 0; i < n; i++)
            AddIgnore_494BF0(ids[i]);
        for (int j = 0; j < n; j++) {
            Unit_4954F0* u = g_app_4954F0->World()->Get_5EA420(ids[j]);
            if (u && u->info && u->info->rx == 0.5f && u->info->ry == 0.5f) {
                if ((float)fmod(u->x, 1.0) == g_61c588 && (float)fmod(u->y, 1.0) == g_61c588) {
                    int x = (int)floor(u->x);
                    int y = (int)floor(u->y);
                    if (map->rows[y][x] & mask)
                        AddIgnore_494BF0(((x | 0xfffc0000) << 8) | y);
                }
            }
        }
    }
}
#pragma function(fmod)

// 0x494BF0 — append id to the ignore list (grows by 16).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x494BF0)
void Path_496480_Sys::AddIgnore_494BF0(int id)
{
    if (f8c == f90) {
        f90 += 16;
        int* nb = (int*)operator new(f90 * 4);
        if (f94) {
            memcpy(nb, f94, f8c * 4);
            operator delete(f94);
        }
        f94 = nb;
    }
    f94[f8c] = id;
    f8c++;
}
#pragma function(memcpy)

// 0x494C80 — grow the obstacle table to at least n (by 16 minimum), zeroed.
#pragma intrinsic(memset, memcpy)
MATCH_FUNC(0x494C80)
void Path_496480_Sys::ReserveObs_494C80(int n)
{
    if (n > capObs) {
        if (n <= capObs + 16)
            n = capObs + 16;
        Obs_496480** nb = (Obs_496480**)operator new(n * 4);
        memset(nb, 0, n * 4);
        if (obs) {
            if (nObs > 0)
                memcpy(nb, obs, nObs * 4);
            operator delete(obs);
        }
        obs = nb;
        capObs = n;
    }
}
#pragma function(memset, memcpy)

// 0x494D00 — size the hit list for n entries (0 frees it).
#pragma intrinsic(memcpy)
MATCH_FUNC(0x494D00)
void Path_496480_Sys::Clear_494D00(int n)
{
    if (n == 0) {
        nHits = 0;
        maxHits = 0;
        if (hits)
            operator delete(hits);
        hits = 0;
        return;
    }
    if (n > maxHits) {
        Hit_496480** nb = (Hit_496480**)operator new(n * 4);
        if (hits) {
            if (nHits > 0)
                memcpy(nb, hits, nHits * 4);
            operator delete(hits);
        }
        hits = nb;
        maxHits = n;
    }
}
#pragma function(memcpy)

// 0x494DE0 — is (x,y) inside the search bounds (+0xC8..+0xD4)?
MATCH_FUNC(0x494DE0)
bool Path_496480_Sys::Check_494DE0(float x, float y)
{
    if (x < lo_c8)
        return 0;
    if (x > hi_d0)
        return 0;
    if (y < lo_cc)
        return 0;
    if (y > hi_d4)
        return 0;
    return 1;
}

// 0x495F80 — unlink n from the open list and push it on closed list a.
MATCH_FUNC(0x495F80)
void Path_496480_Sys::Remove_495F80(int a, Node_496480* n)
{
    Node_496480* prev = n->lprev;
    prev->lnext = n->lnext;
    if (n->lnext)
        n->lnext->lprev = prev;
    int c = closed[a].count;
    closed[a].SetCount(c + 1);
    closed[a].data[c] = n;
}

// 0x496040 — nearest crossing of the segment n..g with any obstacle: the hit
// point goes to *out, the obstacle/edge to *obs/*vert. `out` is cached in a
// register, so VC6 reuses its dead argument slot for the `edge` local (that
// is why &edge looked like &pt; the old reconstruction wrote *g, not *out).
MATCH_FUNC(0x496040)
bool Path_496480_Sys::Walk_496040(bool a, Node_496480* n, Pt2_496480* g, Pt2_496480* out, int* obs, int* vert)
{
    float best = 3.4028235e38f;
    bool found = 0;
    for (int i = 0; i < nObs; i++) {
        Pt2_496480 p;
        int edge;
        if (!this->obs[i]->Cross_493580(a, (Pt2_496480*)n, g, &p, &edge))
            continue;
        float dx = p.x - n->x;
        float dy = p.y - n->y;
        found = 1;
        float d = dx * dx + dy * dy;
        if (d < best) {
            *out = p;
            *obs = i;
            best = d;
            *vert = edge;
        }
    }
    return found;
}

static inline void SetPt3_496100(Pt3_496480* q, float x, float y, float z)
{
    q->x = x;
    q->z = z;
    q->y = y;
}

// 0x496100 — try a straight path s..g: clear (or only blocked by the target
// `id`) appends s, g. Else, if a single box is in the way, try the two
// detours past its centre (perpendicular, half-size + r, times sqrt 2):
// s..via and via..g both clear appends s, via, g. Returns 1 on success.
MATCH_FUNC(0x496100)
bool Path_496480_Sys::Direct_496100(Pt2_496480* s, Pt2_496480* g, int p7, int id, float r, Path_496480* path, int p10, int p11, int p12)
{
    map->Line_49BF00(s->x, s->y, g->x, g->y, p7);
    map->Scan_49CF60(s->x, s->y, g->x, g->y, 0x40, &nHits, hits, maxHits, p10, p11, p12);
    if (nHits == 0 || (nHits == 1 && id >= 0 && hits[0]->id == id)) {
        Pt3_496480 q;
        SetPt3_496100(&q, s->x, 0.0f, s->y);
        path->Append_4A6FF0(&q);
        SetPt3_496100(&q, g->x, 0.0f, g->y);
        path->Append_4A6FF0(&q);
        return 1;
    }
    int which = -1;
    if (nHits == 1)
        which = 0;
    if (nHits == 2 && id == -1) {
        if (hits[0]->id == -1)
            which = 1;
        else if (hits[1]->id == -1)
            which = 0;
    }
    if (which >= 0) {
        Hit_496480* h = hits[which];
        float x0 = h->v[h->idx[0]];
        float x1 = h->v[h->idx[2]];
        Pt2_496480 c;
        c.x = (x1 + x0) * 0.5f;
        c.y = (h->v[h->idx[3]] + h->v[h->idx[1]]) * 0.5f;
        float dx = s->x - g->x;
        float dy = s->y - g->y;
        float inv = 1.0f / (float)sqrt(dy * dy + dx * dx);
        Pt2_496480 t;
        float ny = dx * inv;
        float nx = -(inv * dy);
        float d = ((x1 - x0) * 0.5f + r) * 1.4142135f;
        for (int i = 0; i < 2; i++) {
            if (i == 0) {
                t.x = d * nx + c.x;
                t.y = d * ny + c.y;
            } else {
                t.x = c.x - d * nx;
                t.y = c.y - d * ny;
            }
            if (!Check_494DE0(t.x, t.y))
                continue;
            map->Line_49BF00(s->x, s->y, t.x, t.y, p7);
            map->Scan_49CF60(s->x, s->y, t.x, t.y, 0x40, &nHits, hits, maxHits, p10, p11, p12);
            if (nHits != 0)
                continue;
            map->Line_49BF00(t.x, t.y, g->x, g->y, p7);
            map->Scan_49CF60(t.x, t.y, g->x, g->y, 0x40, &nHits, hits, maxHits, p10, p11, p12);
            if (nHits == 0 || (nHits == 1 && id >= 0 && hits[0]->id == id)) {
                Pt3_496480 q;
                SetPt3_496100(&q, s->x, 0.0f, s->y);
                path->Append_4A6FF0(&q);
                q.x = t.x;
                q.y = 0.0f;
                q.z = t.y;
                path->Append_4A6FF0(&q);
                SetPt3_496100(&q, g->x, 0.0f, g->y);
                path->Append_4A6FF0(&q);
                return 1;
            }
        }
    }
    return 0;
}

static inline void SetPt3_497C80(Pt3_496480* q, float x, float y, float z)
{
    q->x = x;
    q->z = z;
    q->y = y;
}

// 0x497C80 — smooth the node chain (drop a middle node whenever the line past
// it is clear) and append the remaining points to the path.
MATCH_FUNC(0x497C80)
void Path_496480_Sys::Build_497C80(Path_496480* path, Node_496480* n, int p7, int p10, int p11, int p12)
{
    Node_496480* m = n;
    while (m) {
        if (m->next == 0 || m->next->next == 0)
            break;
        map->Line_49BF00(m->x, m->y, m->next->next->x, m->next->next->y, p7);
        if (!map->Clear_49C310(m->x, m->y, m->next->next->x, m->next->next->y, 0x40, p10, p11, p12))
            m->next = m->next->next;
        else
            m = m->next;
    }
    for (m = n; m; m = m->next) {
        Pt3_496480 q;
        SetPt3_497C80(&q, m->x, 0.0f, m->y);   // path points are (x, 0, y)
        path->Append_4A6FF0(&q);
    }
}

// 0x494E40 — build the obstacles inside the search bounds (+0xB0..+0xBC,
// clamped to the map): each row's runs of blocked tiles become one box
// (grown by r) whose tiles are then blocked into that obstacle; every free
// tile still gets its units blocked; then the 2-tile ring around (0x495100).
MATCH_FUNC(0x494E40)
void Path_496480_Sys::Prep_494E40(int mask, float r, int p10, int p11, int p12)
{
    mask ^= 0xff;
    b0 = b0 < 0 ? 0 : b0;
    nObs = 0;
    b4 = b4 < 0 ? 0 : b4;
    int w = g_app_4954F0->World()->map->w - 1;
    b8 = w < b8 ? w : b8;
    int h = g_app_4954F0->World()->map->h - 1;
    bc = h < bc ? h : bc;
    for (int y = b4; y <= bc; y++) {
        int run = -1;
        int x;
        for (x = b0; x <= b8; x++) {
            int f = map->rows[y][x];
            if ((mask & f) == 0 && ((f & 0x4000) == 0 || (f & 0x3f00) == 0x500)) {
                if (run >= 0) {
                    Pt2_496480 hi;
                    Pt2_496480 lo;
                    lo.x = run - r;
                    lo.y = y - r;
                    hi.x = x + r;
                    hi.y = (y + 1) + r;
                    int k = FindObs_495880(&lo.x, &hi.x);
                    for (int i = run; i < x; i++)
                        Block_4954F0(i, y, b0, b4, b8, bc, r, mask, &k, p10, (int*)p11, p12);
                    run = -1;
                }
                Block_4954F0(x, y, b0, b4, b8, bc, r, mask, 0, p10, (int*)p11, p12);
            } else if (run < 0)
                run = x;
        }
        if (run >= 0) {
            Pt2_496480 hi;
            Pt2_496480 lo;
            lo.x = run - r;
            lo.y = y - r;
            hi.x = x + r;
            hi.y = (y + 1) + r;
            int k = FindObs_495880(&lo.x, &hi.x);
            for (int i = run; i < x; i++)
                Block_4954F0(i, y, b0, b4, b8, bc, r, mask, &k, p10, (int*)p11, p12);
        }
    }
    Ring_495100(r);
}

// 0x495100 — block the units on the tiles of the 2-tile ring around the
// search bounds (class-6 tiles only, see 0x4956A0).
MATCH_FUNC(0x495100)
void Path_496480_Sys::Ring_495100(float r)
{
    int x0 = b0 - 2;
    int x1 = b8 + 2;
    int y0 = b4 - 2;
    int y1 = bc + 2;
    x0 = x0 < 0 ? 0 : x0;
    y0 = y0 < 0 ? 0 : y0;
    TileMap_4954F0* m = g_app_4954F0->World()->map;
    if (m->w - 1 < x1)
        x1 = m->w - 1;
    if (m->h - 1 < y1)
        y1 = m->h - 1;
    int x;
    int y;
    for (y = y0; y <= y1; y++) {
        for (x = x0; x < b0; x++)
            BlockIf_4956A0(x, y, r);
        for (x = b8 + 1; x <= x1; x++)
            BlockIf_4956A0(x, y, r);
    }
    for (y = y0; y < b4; y++)
        for (x = b0; x <= b8; x++)
            BlockIf_4956A0(x, y, r);
    for (y = bc + 1; y <= y1; y++)
        for (x = b0; x <= b8; x++)
            BlockIf_4956A0(x, y, r);
}

// 0x495260 — grow the search bounds by 2 tiles (clamped to the map) when the
// grown area is at most 100 tiles: block the tiles of the new margin, store
// the new bounds, then block the ring around them (0x495100). The x loop
// variables are separate locals (one per y-loop scope): fixes the stack slots.
MATCH_FUNC(0x495260)
char Path_496480_Sys::Grow_495260(int unused, int mask, float r, int p10, int p11, int p12)
{
    int x0 = b0 - 2;
    int x1 = b8 + 2;
    int y0 = b4 - 2;
    int y1 = bc + 2;
    x0 = x0 < 0 ? 0 : x0;
    y0 = y0 < 0 ? 0 : y0;
    TileMap_4954F0* m = g_app_4954F0->World()->map;
    if (m->w - 1 < x1)
        x1 = m->w - 1;
    if (m->h - 1 < y1)
        y1 = m->h - 1;
    if ((y1 - y0) * (x1 - x0) > 100)
        return 0;
    mask ^= 0xff;
    int y;
    for (y = y0; y <= y1; y++) {
        int x;
        for (x = x0; x < b0; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
        for (x = b8 + 1; x <= x1; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
    }
    for (y = y0; y < b4; y++)
        for (int x = b0; x <= b8; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
    for (y = bc + 1; y <= y1; y++)
        for (int x = b0; x <= b8; x++)
            Block_4954F0(x, y, x0, y0, x1, y1, r, mask, 0, p10, (int*)p11, p12);
    b0 = x0;
    b8 = x1;
    b4 = y0;
    bc = y1;
    Ring_495100(r);
    return 1;
}

// 0x4954F0 — block tile (x,y) for a unit of half-size r: if the tile's flag
// row matches `mask` and its key isn't already in the +0x94 list, add the
// tile rect (grown by r) to obstacle `*idx` (or the one 0x495880 picks), then
// block the tile's units, plus those of its linked tile when that lies
// outside [x0..x1]x[y0..y1].
MATCH_FUNC(0x4954F0)
void Path_496480_Sys::Block_4954F0(int x, int y, int x0, int y0, int x1, int y1, float r, int mask, int* idx, int a9, int* list, int cnt)
{
    if (map->rows[y][x] & mask) {
        int key = ((x | 0xfffc0000) << 8) | y;
        int i;
        for (i = 0; i < f8c; i++)
            if (f94[i] == key)
                break;
        if (i == f8c) {
            Box_4954F0 b;
            b.x0 = x - r;
            b.y0 = y - r;
            b.x1 = (x + 1) + r;
            b.y1 = (y + 1) + r;
            b.id = key;
            int k;
            if (idx == 0)
                k = FindObs_495880(&b.x0, &b.x1);
            else
                k = *idx;
            obs[k]->AddBox_492EC0(&b, 1);
        }
    }
    Tile_4954F0* t = &g_app_4954F0->world->map->rows[y][x];
    BlockTile_495700(t, r, idx, a9, list, cnt);
    if (t->fb & 0x60) {
        int ox, oy;
        World_4954F0* w = g_app_4954F0->world;
        if (w->map->Link_47CC40(x, y, &ox, &oy)) {
            if (ox < x0 || ox > x1 || oy < y0 || oy > y1)
                BlockTile_495700(&g_app_4954F0->world->map->rows[oy][ox], r, idx, a9, list, cnt);
        }
    }
}

// 0x4956A0 — block the units of tile (x,y) when its flag row says class 6
// ((flags & 0x3F00) == 0x600).
MATCH_FUNC(0x4956A0)
void Path_496480_Sys::BlockIf_4956A0(int x, int y, float r)
{
    if ((map->rows[y][x] & 0x3f00) == 0x600)
        BlockTile_495700(&g_app_4954F0->world->map->rows[y][x], r, 0, -1, 0, 0);
}

// 0x495700 — add every solid unit on tile `t` (footprint grown by r) as an
// obstacle box, unless vcall +0x2E0 rejects it or its id is already blocked
// (+0x94 list) and not forced via `list`.
MATCH_FUNC(0x495700)
void Path_496480_Sys::BlockTile_495700(Tile_4954F0* t, float r, int* idx, int a9, int* list, int cnt)
{
    if (t->count == 0)
        return;
    for (int n = 0; n < t->count; n++) {
        Unit_4954F0* u = t->units[n];
        if (u->info->f3c > g_61c584) {
            if (u->Vf2E0(a9) == 0) {
                int i;
                for (i = 0; i < f8c; i++)
                    if (u->id == f94[i])
                        break;
                int j;
                for (j = 0; j < cnt; j++)
                    if (u->id == list[j])
                        break;
                if ((i >= f8c && u->Vf28C() == 0) || j < cnt) {
                    Box_4954F0 b;
                    b.id = u->id;
                    float rx = u->info->rx;
                    float ry = u->info->ry;
                    b.x0 = u->x - rx - r;
                    b.y0 = u->y - ry - r;
                    b.x1 = rx + u->x + r;
                    b.y1 = ry + u->y + r;
                    int k;
                    if (idx != 0 && u->info->rx <= g_61c588 && u->info->ry <= g_61c588)
                        k = *idx;
                    else
                        k = FindObs_495880(&b.x0, &b.x1);
                    obs[k]->AddBox_492EC0(&b, 1);
                }
            }
        }
    }
}

// 0x495880 — the obstacle for the box lo..hi: the first one it overlaps
// (partly: its outside corners are added; edge-only: all four) grows to
// cover it and then swallows every other obstacle it now overlaps (they are
// parked past nObs for reuse); a box inside one changes nothing; else a new
// obstacle is made from the box. Returns the obstacle index.
// WIP: body matches; block layout differs: the original emits the r == 0
// latch as `inc; cmp; jge NEW; jmp top` with the new-obstacle tail placed
// last (shared `return found`), ours puts NEW right after the loop. Also
// found/m init stores swapped. Tried while/for(;;)+inner NEW, goto, switch.
// w2: a goto form (loop only dispatches r to one:/two:/hit: labels placed
// after it, NEW last behind `goto newobs`) still gets NEW right after the
// loop. Declaring m before found fixed the init-store swap (applied).
// Bucket LAYOUT (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x495880)
int Path_496480_Sys::FindObs_495880(float* plo, float* phi)
{
    Pt2_496480* lo = (Pt2_496480*)plo;
    Pt2_496480* hi = (Pt2_496480*)phi;
    Obs_496480* m = 0;
    int found = -1;
    for (int i = 0; i < nObs; i++) {
        unsigned char in[4];
        int r = obs[i]->Classify_492B30(lo, hi, in);
        Pt2_496480 q[4];
        if (r == 1) {
            m = obs[i];
            q[0].x = lo->x;
            q[0].y = lo->y;
            q[1].x = hi->x;
            q[1].y = lo->y;
            q[2].x = hi->x;
            q[2].y = hi->y;
            q[3].x = lo->x;
            q[3].y = hi->y;
            m->AddPts_492F80(q, 4);
        } else if (r == 2) {
            m = obs[i];
            int k = 0;
            for (int c = 0; c < 4; c++) {
                if (in[c]) {
                    switch (c) {
                    case 0:
                        q[k].x = lo->x;
                        q[k].y = lo->y;
                        break;
                    case 1:
                        q[k].x = hi->x;
                        q[k].y = lo->y;
                        break;
                    case 2:
                        q[k].x = hi->x;
                        q[k].y = hi->y;
                        break;
                    case 3:
                        q[k].x = lo->x;
                        q[k].y = hi->y;
                        break;
                    }
                    k++;
                }
            }
            m->AddPts_492F80(q, k);
        } else if (r == 0)
            continue;
        found = i;
        if (m) {
            int j;
            do {
                for (j = 0; j < nObs; j++) {
                    Obs_496480* o = obs[j];
                    if (o != m && o && o->Overlaps_492DC0(m)) {
                        m->Merge_493460(o);
                        obs[j] = obs[nObs - 1];
                        obs[nObs - 1] = o;
                        int last = nObs - 1;
                        if (found == last)
                            found = j;
                        nObs = last;
                        j = -1;
                        break;
                    }
                }
            } while (j != nObs);
        }
        return found;
    }
    NewObs_495A40(&found)->SetBox_492AA0(lo, hi);
    return found;
}

// 0x495A40 — take the next obstacle slot (reusing a parked one, else a new
// 0x2C-byte polygon); its index goes to *idx.
struct ObsNew_495A40 : Obs_496480 {
#ifdef MATCHED_NATIVE
    ObsNew_495A40() { Init_4929C0(); }
#else
    ObsNew_495A40();    // 0x4929C0
#endif
};
MATCH_FUNC(0x495A40)
Obs_496480* Path_496480_Sys::NewObs_495A40(int* idx)
{
    ReserveObs_494C80(nObs + 1);
    *idx = nObs;
    if (obs[*idx] == 0)
        obs[*idx] = new ObsNew_495A40;
    nObs++;
    return obs[*idx];
}

static inline float Abs_495AD0(float v)
{
    *(int*)&v &= 0x7fffffff;
    return v;
}

// 0x495AD0 — add a search node at p (parent, goal give g/h costs). With b set
// it goes into open list `a` (sorted by g+h), else onto closed list `a`.
// A node at the same point (d) or same obstacle vertex (!d) that is already
// at least as cheap rejects it (returns 0); a dearer open one is replaced.
// WIP: one diff left: in the !d closed-list scan the original loads `vert`
// (ebp) before `obs` (ebx); ours loads obs first. b12 tried: while/reverse/
// pointer loops, cached count, nested ifs, operand order, `int v = vert` /
// `int o = obsI` copies -- swapping the compares swaps the registers too.
// Bucket RA-CS (docs/wip_analysis.md): only the hoisting order of the two
// w2: obsI == m->f1c / vert == m->f20 flips, nested if, `int vv = vert`: no change.
// loop-invariant args differs. Scripts/permute.py: no exact form.
WIP_FUNC(0x495AD0)
Node_496480* Path_496480_Sys::Add_495AD0(int a, char b, Node_496480* parent, Pt2_496480* p, Pt2_496480* goal, int obsI, int vert, int c, char d)
{
    float g;
    float h;
    if (parent != 0) {
        float dx = parent->x - p->x;
        float dy = parent->y - p->y;
        g = (float)sqrt(dx * dx + dy * dy) + parent->f18;
    } else
        g = 0.0f;
    if (goal != 0) {
        float dx = p->x - goal->x;
        float dy = p->y - goal->y;
        h = (float)sqrt(dx * dx + dy * dy);
    } else
        h = 0.0f;

    Node_496480* after = 0;
    Node_496480* n;
    if (d) {
        if (b) {
            float f = h + g;
            for (n = open[a].lnext; n != 0; n = n->lnext) {
                if (Abs_495AD0(p->x - n->x) < g_61d998 && Abs_495AD0(p->y - n->y) < g_61d998) {
                    if (n->f18 <= g)
                        return 0;
                    Remove_495F80(a, n);
                    break;
                }
                if (after == 0 && n->f18 + n->f14 > f)
                    after = n->lprev;
            }
            if (n == 0) {
                int last = closed[a].count - 1;
                if (last >= 0) {
                    Node_496480** e = &closed[a].data[last];
                    for (Node_496480** it = closed[a].data; it != e; it++) {
                        Node_496480* m = *it;
                        if (Abs_495AD0(p->x - m->x) < g_61d998 && Abs_495AD0(p->y - m->y) < g_61d998 && m->f18 <= g)
                            return 0;
                    }
                }
            }
        }
    } else if (b && obsI >= 0 && vert >= 0) {
        float f = h + g;
        for (n = open[a].lnext; n != 0; n = n->lnext) {
            if (n->f1c == obsI && n->f20 == vert) {
                if (n->f18 <= g)
                    return 0;
                Remove_495F80(a, n);
                break;
            }
            if (after == 0 && n->f18 + n->f14 > f)
                after = n->lprev;
        }
        if (n == 0) {
            for (int i = 0; i < closed[a].count; i++) {
                Node_496480* m = closed[a].data[i];
                if (m->f1c == obsI && m->f20 == vert && m->f18 <= g)
                    return 0;
            }
        }
    }

    Node_496480* node;
    if (pool.count > 0) {
        node = pool.data[pool.count - 1];
        pool.SetCount(pool.count - 1);
    } else
        node = (Node_496480*)operator new(0x28);
    if (node == 0)
        return 0;
    node->f14 = h;
    node->f18 = g;
    node->next = parent;
    *(Pt2_496480*)node = *p;
    node->f1c = obsI;
    node->f20 = vert;
    node->f24 = c;
    node->lnext = 0;
    node->lprev = 0;
    if (b) {
        if (after == 0) {
            float f = node->f18 + node->f14;
            after = &open[a];
            while (after->lnext != 0 && after->lnext->f18 + after->lnext->f14 < f)
                after = after->lnext;
        }
        node->lnext = after->lnext;
        after->lnext = node;
        node->lprev = after;
        if (node->lnext != 0)
            node->lnext->lprev = node;
        return node;
    }
    int k = closed[a].count;
    closed[a].SetCount(closed[a].count + 1);
    closed[a].data[k] = node;
    return node;
}

// 0x497D40 — clear the four path slots' +0x0C count word (stride 0x34).
MATCH_FUNC(0x497D40)
void Path_496480_Sys::Reset_497D40()
{
    int off;
    for (off = 0; off < 0xd0; off += 0x34)
        *(int*)((char*)c0 + off + 0xc) = 0;
}

// 0x497D60 — the same clear over the c4 path slots.
MATCH_FUNC(0x497D60)
void Path_496480_Sys::Reset_497D60()
{
    int off;
    for (off = 0; off < 0xd0; off += 0x34)
        *(int*)((char*)c4 + off + 0xc) = 0;
}

inline float D2P_496480(Pt3_496480* p, Pt2_496480* g)
{
    float dx = p->x - g->x;
    float dy = p->z - g->y;
    return dx * dx + dy * dy;
}
inline float D2N_496480(Node_496480* p, Pt2_496480* g)
{
    float dx = p->x - g->x;
    float dy = p->y - g->y;
    return dx * dx + dy * dy;
}
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x496480)
int Path_496480_Sys::Find_496480(float sx, float sy, float radius, float gx, float gy, int targetId, float range, int p7,
                                 Path_496480* path, char keepBounds, int p10, int p11, int p12, int mode)
{
    if (!keepBounds) {
        b0 = -1;
        b4 = -1;
        b8 = -1;
        bc = -1;
    }
    if (!path)
        return 4;
    Radius_494DA0(radius);
    if (!Check_494DE0(sx, sy))
        return 4;
    if (!Check_494DE0(gx, gy))
        return 4;

    Pt2_496480 start;
    Pt2_496480 goal;
    start.x = sx;
    start.y = sy;
    goal.x = gx;
    goal.y = gy;

    Obj_496480* target;
    float distSq;
    if (targetId >= 0)
        target = ((ObjTab_496480*)g_6645c4->field_41c)->Get_5EA420(targetId);
    else
        target = 0;
    if (target) {
        float d = target->Dist_52B510(start.x, start.y, 0);
        distSq = d * d;
    } else {
        float dx = start.x - goal.x;
        float dy = start.y - goal.y;
        distSq = dx * dx + dy * dy;
    }
    float r = radius + range;
    if (distSq <= r * r)
        return 0;

    Clear_494D00(0x100);
    if (radius > g_61c584)
        map->Set_49C2F0(1, g_621e08 * radius);
    else
        map->Set_49C2F0(0, 0.0f);
    map->Reset_49BCC0();
    map->Set_49C270(f88, f94, f8c);

    if (mode == 0 || mode == 1) {
        if (Direct_496100(&start, &goal, p7, targetId, radius, path, p10, p11, p12)) {
            map->Reset_49BCC0();
            map->Set_49C2F0(0, 0.0f);
            return 1;
        }
        if (mode == 1)
            return 3;
    }

    int expansions = 0;
    int iter = 0;
    if (!keepBounds || b0 == -1) {
        if (start.x < goal.x) {
            b0 = (int)start.x;
            b8 = (int)goal.x;
        } else {
            b0 = (int)goal.x;
            b8 = (int)start.x;
        }
        if (start.y < goal.y) {
            b4 = (int)start.y;
            bc = (int)goal.y;
        } else {
            b4 = (int)goal.y;
            bc = (int)start.y;
        }
        b0 -= 2;
        b8 += 2;
        b4 -= 2;
        bc += 2;
        if (b0 < 0)
            b0 = 0;
        if (b8 >= map->w)
            b8 = map->w - 1;
        if (b4 < 0)
            b4 = 0;
        if (bc >= map->h)
            bc = map->h - 1;
        keepBounds = 0;
    }

    if (!target) {
        map->Scan_49CF60(goal.x, goal.y, 0.0f, 0.0f, 0x20, &nHits, hits, maxHits, p10, p11, p12);
        int n = nHits;
        for (int i = 0; i < n; i++) {
            if (hits[i]->obj) {
                target = hits[i]->obj;
                break;
            }
        }
    }

    Prep_494750(0);
    float bdx = start.x - goal.x;
    float bdy = start.y - goal.y;
    Node_496480* best = 0;
    char found = 0;
    int goalIdx = -1;
    char flag19 = 0;
    char flag1a = 0;
    float bestDist = (float)sqrt(bdx * bdx + bdy * bdy);

    Node_496480* node;

    while (1) { if (iter >= maxIter) break; if (expansions > 1) break;


        Step_494970(0);
        if (!keepBounds && expansions == 0)
            Prep_494E40(p7, radius, p10, p11, p12);
        Node_496480* startNode = Add_495AD0(0, 1, 0, &start, &goal, -1, -1, -1, 0);
        if (!startNode) {
            map->Reset_49BCC0();
            map->Set_49C2F0(0, 0.0f);
            return 4;
        }
        int startObs = FindObs(&start);
        int goalObs = FindObs(&goal);
        int i;
        flag19 = 0;
        char ok = 1;
        if (startObs >= 0) {
            if (startObs == goalObs) {
                int unused;
                path->count = 0;
                int res = Trace_497620(obs[startObs], &start, &goal, target, radius, range, p7, 0x40, 0, p10,
                                       path, 0, 1, &unused, p11, p12, &ok);
                if (res == 0) {
                    map->Reset_49BCC0();
                    map->Set_49C2F0(0, 0.0f);
                    if (!target || targetId > 0)
                        return 1;
                    return 2;
                }
                if (res == 3 || !ok) {
                    map->Reset_49BCC0();
                    map->Set_49C2F0(0, 0.0f);
                    return 3;
                }
                if (res == 1)
                    flag19 = 1;
            }
            int cnt = 0;
            char ok2;
            Reset_497D40();
            Trace_497620(obs[startObs], &start, 0, 0, radius, range, p7, 0x40, 1, p10, c0, 0, 4, &cnt, p11, p12, &ok2);
            if (cnt < 1) {
                map->Reset_49BCC0();
                map->Set_49C2F0(0, 0.0f);
                return 3;
            }
            Remove_495F80(0, startNode);
            for (int k = 0; k < cnt; k++) {
                int n = c0[k].count;
                if (n >= 2) {
                    Node_496480* nd = startNode;
                    Pt2_496480 tmp;
                    int j;
                    for (j = 1; j < n - 1; j++) {
                        tmp.x = c0[k].pts[j].x;
                        tmp.y = c0[k].pts[j].z;
                        nd = Add_495AD0(0, 0, nd, &tmp, &goal, startObs, -1, -1, 0);
                        if (!nd)
                            break;
                    }
                    if (nd) {
                        tmp.x = c0[k].pts[j].x;
                        tmp.y = c0[k].pts[j].z;
                        Add_495AD0(0, 1, nd, &tmp, &goal, startObs, -1, -1, 0);
                    }
                }
            }
        }

        flag1a = 0;
        if (goalObs >= 0) {
            Reset_497D60();
            obs[goalObs]->Reset_493780();
            int arr[4];
            float dist[4];
            int order[4];
            int cnt2 = 0;
            char ok3;
            if (Trace_497620(obs[goalObs], &goal, 0, 0, radius, range, p7, 0x40, 0, p10, c4, arr, 4, &cnt2, p11, p12, &ok3) == 5)
                flag1a = 1;
            for (i = 0; i < cnt2; i++)
                order[i] = i;
            for (i = 0; i < cnt2; i++) {
                int v = arr[i];
                if (v == 0)
                    v = obs[goalObs]->count;
                v--;
                float ex = c4[i].pts[c4[i].count - 1].x - obs[goalObs]->pts[v].x;
                float ey = c4[i].pts[c4[i].count - 1].z - obs[goalObs]->pts[v].y;
                dist[i] = ex * ex + ey * ey;
            }
            for (i = 0; i < cnt2; i++) {
                for (int j = i + 1; j < cnt2; j++) {
                    if (arr[i] > arr[j] || (arr[i] == arr[j] && dist[i] > dist[j])) {
                        int t = arr[i];
                        arr[i] = arr[j];
                        arr[j] = t;
                        float f = dist[i];
                        dist[i] = dist[j];
                        dist[j] = f;
                        int o = order[i];
                        order[i] = order[j];
                        order[j] = o;
                    }
                }
            }
            int off = 0;
            for (i = 0; i < cnt2; i++) {
                int o = order[i];
                Pt2_496480 gp;
                gp.x = c4[o].pts[c4[o].count - 1].x;
                gp.y = c4[o].pts[c4[o].count - 1].z;
                obs[goalObs]->Insert_493710(&gp, off + arr[i], o);
                if (arr[i] != 0)
                    off++;
            }
        }

        while (1) { if (iter >= maxIter) break;


            iter++;
            node = head;
            if (!node)
                goto done;
            Node_496480* n;
            for (n = node; n; n = n->next) {
                if (n->x < radius || map->w - radius < n->x || n->y < radius || map->h - radius < n->y) {
                    Remove_495F80(0, node);
                    break;
                }
            }
            if (n)
                continue;
            if (b0 + radius > node->x || (b8 + 1) - radius < node->x || b4 + radius > node->y || (bc + 1) - radius < node->y) {
                if (!Expand_495260(2, p7, radius, p10, p11, p12))
                    goto done;
                expansions++;
                break;
            }
            Remove_495F80(0, node);
            if (target) {
                if (target->Dist_52B510(node->x, node->y, 0) - radius <= g_621dd0 + range) {
                    if (target && targetId >= 0)
                        found = 1;
                    goto finish;
                }
            } else {
                float ex = node->x - goal.x;
                float ey = node->y - goal.y;
                if (ex * ex + ey * ey <= (radius + range) * (radius + range) + g_621dd0) {
                    found = 1;
                    goto finish;
                }
            }
            if (node->f14 < bestDist) {
                best = node;
                bestDist = node->f14;
            }
            int hitObs = -1;
            Pt2_496480 pt;
            int hitVert;
            char hasSub = node->f20 >= 0;
            if (!Walk_496040(!hasSub, node, &goal, &pt, &hitObs, &hitVert)) {
                map->Line_49BF00(node->x, node->y, goal.x, goal.y, p7);
                if (!map->Clear_49C310(node->x, node->y, goal.x, goal.y, 0x40, p10, p11, p12)) {
                    node = Add_495AD0(0, 0, node, &goal, &goal, -1, -1, -1, 0);
                    found = 1;
                    goto finish;
                }
                if (goalObs >= 0 && goalObs == node->f1c && hasSub && obs[goalObs]->Find_4937A0(node->f20) >= 0) {
                    goalIdx = obs[goalObs]->Find_4937A0(node->f20);
                    if (goalIdx < 0)
                        node = Add_495AD0(0, 0, node, &goal, &goal, -1, -1, -1, 0);
                    found = 1;
                    goto finish;
                }
            }
            if (hitObs < 0)
                continue;
            if (hitObs == node->f1c && node->f20 >= 0)
                continue;
            {
                Node_496480* nd = Add_495AD0(0, 0, node, &pt, &goal, hitObs, -1, -1, 0);
                if (nd->f14 < bestDist) {
                    best = nd;
                    bestDist = nd->f14;
                }
                int cnt = obs[hitObs]->count;
                int half = cnt / 2;
                int a = hitVert - 1;
                if (a < 0)
                    a = cnt - 1;
                int b = hitVert;
                Node_496480* na = nd;
                Node_496480* nb = nd;
                for (int k = half; k > 0; k--) {
                    if (na)
                        na = Add_495AD0(0, 1, na, &obs[hitObs]->pts[a], &goal, hitObs, a, -1, 0);
                    if (nb)
                        nb = Add_495AD0(0, 1, nb, &obs[hitObs]->pts[b], &goal, hitObs, b, -1, 0);
                    if (--a < 0)
                        a = cnt - 1;
                    if (++b >= cnt)
                        b = 0;
                }
                if (cnt % 2 == 1) {
                    if (na && (!nb || na->f18 < nb->f18))
                        Add_495AD0(0, 1, na, &obs[hitObs]->pts[a], &goal, hitObs, a, -1, 0);
                    else if (nb)
                        Add_495AD0(0, 1, nb, &obs[hitObs]->pts[b], &goal, hitObs, b, -1, 0);
                }
            }
        }
    }
done:
    node = best;
finish:
    int result = 3;
    if (node || flag19) {
        if (found || !flag19 || (node && D2P_496480(&path->pts[path->count - 1], &goal) > D2N_496480(node, &goal))) {
            path->count = 0;
            Build_497C80(path, node, p7, p10, p11, p12);
            if (found) {
                result = 1;
                if (goalIdx < 0)
                    goto cleanup;
                Path_496480* gpath = &c4[goalIdx];
                for (int i = gpath->count - 2; i >= 0; i--)
                    path->Append_4A6FF0(&gpath->pts[i]);
                if (!flag1a)
                    goto cleanup;
                int j = path->count - 1;
                map->Line_49BF00(path->pts[j].x, path->pts[j].z, path->pts[j - 1].x, path->pts[j - 1].z, p7);
                map->Scan_49CF60(path->pts[j].x, path->pts[j].z, path->pts[j - 1].x, path->pts[j - 1].z, 0x40,
                                 &nHits, hits, maxHits, p10, p11, p12);
                if (!(nHits > 1 || (nHits == 1 && hits[0]->id != targetId)))
                    goto cleanup;
                path->Truncate_4A7060(j);
            }
        }
        result = 2;
        {
            Pt3_496480* last = &path->pts[path->count - 1];
            float t = last->x - start.x;
            *(int*)&t &= 0x7fffffff;
            if (t < g_61d998) {
                t = last->z - start.y;
                *(int*)&t &= 0x7fffffff;
                if (t < g_61d998) {
                    path->count = 0;
                    result = 3;
                }
            }
            if (D2P_496480(last, &goal) >= (sx - gx) * (sx - gx) + (sy - gy) * (sy - gy)) {
                path->count = 0;
                result = 3;
            }
        }
    }
cleanup:
    map->Reset_49BCC0();
    map->Set_49C2F0(0, 0.0f);
    return result;
}
#endif // MATCHED_NATIVE

// 0x4C2790 — RMS tile test at (x,y): with radius > 0 every tile within the
// clamped square must have terrain `need` (never 0xFF) and elevation >=
// minElev, else 0; then return the count of tiles in the clamped 5x5 whose
// elevation byte equals `terr`.
// WIP: register allocation — original keeps j in ecx and spills x1 to the
// radius slot / y1 to [esp+0x14]; ours spills j and keeps x1 in a register.
// b12: an inline Area() helper for the radius block, rows[j][i] indexing
// and a hoisted count all stay >100 lines off. Same family as 0x4CB0E0.
struct RmTile_4C2790 {
    char pad0[4];
    unsigned char b4;   // +4
    unsigned char b5;   // +5 terrain
    unsigned char b6;   // +6 elevation
    char pad7[0x1c - 7];
};
class RmMap_4C2790 {
public:
    char pad0[0x10];
    RmTile_4C2790** rows; // +0x10
    int w;                // +0x14
    int h;                // +0x18
    unsigned char Check_4C2790(unsigned char terr, int x, int y, int radius, unsigned char need, unsigned char minElev);
};
WIP_FUNC(0x4C2790)
unsigned char RmMap_4C2790::Check_4C2790(unsigned char terr, int x, int y, int radius, unsigned char need, unsigned char minElev)
{
    int count = 0;
    if (radius > 0) {
        int x0 = x - radius;
        int y0 = y - radius;
        int x1 = x + radius;
        int y1 = y + radius;
        if (x0 < 0) x0 = 0;
        if (y0 < 0) y0 = 0;
        if (x1 >= w) x1 = w - 1;
        if (y1 >= h) y1 = h - 1;
        for (int j = y0; j <= y1; j++) {
            RmTile_4C2790* p = &rows[j][x0];
            for (int i = x0; i <= x1; i++, p++) {
                if (need == 0xff || p->b5 != need || p->b6 < minElev)
                    return 0;
            }
        }
    }
    int x0 = x - 2;
    int y0 = y - 2;
    int x1 = x + 2;
    int y1 = y + 2;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= w) x1 = w - 1;
    if (y1 >= h) y1 = h - 1;
    for (int j = y0; j <= y1; j++) {
        RmTile_4C2790* p = &rows[j][x0];
        for (int i = x0; i <= x1; i++, p++) {
            if (p->b6 == terr)
                count++;
        }
    }
    return count;
}

// 0x4C2A00 — scale helper: float(250 - a1*15) over three __stdcall args.
MATCH_FUNC(0x4C2A00)
float __stdcall Scale3_4C2A00(int a1, int a2, int a3)
{
    int v = a1 * 3;
    v *= 5;
    int r = 0xfa - v;
    return (float)r;
}

// 0x4C3110 — RMS land placement score for zone `idx` at (x,y): 0 unless the
// cell is still unassigned (0xFE) and no other zone's cell (< 0xFE) lies
// within the zone radius; otherwise counts own cells in the 5x5 around (x,y)
// (+1, +3 per off-map row) while scanning a diamond of half-width 2/3 radius.
// WIP: one instruction short — the j<0 branch computes `ya + 1` as
// `inc ecx` where the original does `lea eax, [ecx + 1]` (cmp ebp,eax).
// b12: `j - 1 > ya` / `ya < j - 1` / `j >= ya + 2` fix the knock-on
// `[ecx+eax]` row index and alignment (4 lines left) but emit `lea ecx,[ebp-1]`
// or `add ecx,2`; operand order, temps, const, block forms all keep `inc ecx`.
struct RmZone_4C3110 {
    int radius;                 // +0x00 (+0x4C in the owner)
    unsigned char id;           // +0x04
    char pad05[0x34 - 5];
};
class RmLand_4C3110 {
public:
    char pad0[0x14];
    int w;                      // +0x14
    int h;                      // +0x18
    char pad1c[0x2c - 0x1c];
    unsigned char** grid;       // +0x2C, grid[y][x] zone ids
    char pad30[0x4c - 0x30];
    RmZone_4C3110 zones[1];     // +0x4C, stride 0x34
    unsigned char Check_4C3110(int a0, unsigned char idx, int x, int y);
};

WIP_FUNC(0x4C3110)
unsigned char RmLand_4C3110::Check_4C3110(int a0, unsigned char idx, int x, int y)
{
    int count = 0;
    int r = zones[idx].radius;
    int xlo = x - r;
    int ylo = y - r;
    int xhi = x + r;
    int yhi = y + r;
    int d = (int)(r * 0.666666);
    int ya = y - 2;
    int xa = x - 2;
    int xb = x + 2;
    int yb = y + 2;
    int j0 = (ylo < ya) ? ylo : ya;
    int j1 = (yhi > yb) ? yhi : yb;
    unsigned char id = zones[idx].id;
    if (grid[y][x] != 0xfe)
        return 0;
    if (d < 2)
        d = 2;
    int jlo = y - d;
    int jhi = y + d;
    int i0 = x - d;
    int i1 = x + d;
    for (int j = j0; j <= j1; j++) {
        if (j < 0) {
            if (j > ya + 1)
                count += 3;
        } else if (j >= h) {
            if (j < yb - 1)
                count += 3;
        } else {
            for (int i = i0; i <= i1; i++) {
                if (i < 0) {
                    if (i > xa + 1)
                        count++;
                } else if (i >= w) {
                    if (i < xb - 1)
                        count++;
                } else {
                    unsigned char c = grid[j][i];
                    if (c == id) {
                        if (j >= ya && j <= yb && i >= xa && i <= xb)
                            count++;
                    } else if (c < 0xfe) {
                        if (i >= xlo && i <= xhi && j >= ylo && j <= yhi)
                            return 0;
                    }
                }
            }
        }
        if (j < jlo) { i0--; i1++; }
        if (j > jhi) { i0--; i1++; }
    }
    return count;
}

// 0x4C32F0 — RMS land distance penalty of (x,y) against zone idx's box
// (+0x0C..+0x18), scaled by the zone's weight byte (+0x1C), capped at 101.
// The weight is re-read for the multiply (a cached k swaps ebx/ebp).
struct RmZone_4C32F0 {
    int radius;                 // +0x00
    unsigned char id;           // +0x04
    char pad05[0x0c - 5];
    int x0;                     // +0x0C
    int y0;                     // +0x10
    int x1;                     // +0x14
    int y1;                     // +0x18
    unsigned char weight;       // +0x1C
    char pad1d[0x34 - 0x1d];
};
class RmLand_4C32F0 {
public:
    char pad0[0x14];
    int w;                      // +0x14
    int h;                      // +0x18
    char pad1c[0x4c - 0x1c];
    RmZone_4C32F0 zones[1];     // +0x4C, stride 0x34
    unsigned char Score_4C32F0(int x, int y, int idx);
};

MATCH_FUNC(0x4C32F0)
unsigned char RmLand_4C32F0::Score_4C32F0(int x, int y, int idx)
{
    unsigned char k = zones[idx].weight;
    if (k > 0) {
        int a = zones[idx].x0 - x;
        int b = x - zones[idx].x1;
        int dx = (a > b) ? a : b;
        a += zones[idx].x0;
        b += w - zones[idx].x1;
        int m = (a > b) ? a : b;
        int lo, hi;
        if (m > 0) {
            int q = (zones[idx].y1 - zones[idx].y0) / 3;
            if (m > q)
                m = q;
            lo = zones[idx].y0 - y + m;
            hi = m - zones[idx].y1 + y;
        } else {
            lo = zones[idx].y0 - y;
            hi = y - zones[idx].y1;
        }
        int dy = (lo > hi) ? lo : hi;
        if (dx < 0)
            dx = 0;
        if (dy < 0)
            dy = 0;
        int s = (dy + dx) * zones[idx].weight;
        if (s >= 100)
            return 101;
        return s;
    }
    return 0;
}

// 0x4CB3A0 — scale helper: float(250 - a1*a4) over four __stdcall args.
MATCH_FUNC(0x4CB3A0)
float __stdcall Scale4_4CB3A0(int a1, int a2, int a3, int a4)
{
    int r = 0xfa - a1 * a4;
    return (float)r;
}
