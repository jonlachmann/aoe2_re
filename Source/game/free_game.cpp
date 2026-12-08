// free_game — game-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4 (base C_vt61DF78)
extern "C" void* cv_s47_15e8;
extern "C" void* cv_s47_15f8;
extern "C" void* cv_s47_15fc;
extern "C" void* cv_s47_1604;
extern "C" void* cv_s47_1610;
extern "C" void* cv_config_ptr;
extern "C" int cv_ui_425650;
extern "C" int cv_ui_425680;
extern "C" int cv_ui_4256a0;

// 0x43E7D0 — clear 0x200 records of three dwords (stride 12) at 0x667958.
struct S43E7D0 {
public:
    int field_00;                 // +0
    int field_04;                 // +4
    int field_08;                 // +8
};
extern S43E7D0 g_667958[0x200];

void sub_43E7D0();

// 0x43E7C0 — tail-call forwarder to the array clear.
MATCH_FUNC(0x43E7C0)
void sub_43E7C0()
{
    sub_43E7D0();
}

MATCH_FUNC(0x43E7D0)
void sub_43E7D0()
{
    int n = 0x200;
    S43E7D0* p = &g_667958[0];
    do {
        p->field_00 = 0;
        p->field_04 = 0;
        p->field_08 = 0;
        ++p;
    } while (--n);
}

class S43F8B0 {
public:
    S43F8B0* Reset_43F8B0();
};
MATCH_FUNC(0x43F8B0)
S43F8B0* S43F8B0::Reset_43F8B0()
{
    *(int*)((char*)this) = 0;
    *(int*)((char*)this + 4) = 0;
    *(int*)((char*)this + 8) = 0;
    return this;
}

// 0x423A70 (C_cluster_423AC0.cpp) — 0x54C log/timer object ctor, called by 0x425750.
class S423A70 {
public:
    S423A70* Init_423A70();
};




class S43FAB0 {
public:
    S43FAB0* Self_43FAB0();
};
MATCH_FUNC(0x43FAB0)
S43FAB0* S43FAB0::Self_43FAB0()
{
    return this;
}

MATCH_FUNC(0x421FB0)
int C_vt61DF78::Get_421FB0()
{
    return *(short*)((char*)field_24 + 0x8f8);
}

// Family 0x421AD0/0x421AF0: two setters over the byte pair +0x9a9/+0x9aa;
// the first writes +0x9a9 then stores the (arg == 0) result at +0x9aa, the
// second swaps which byte gets what.

MATCH_FUNC(0x421AF0)
void C_vt61DF78::M_421AF0(int v)
{
    field_9AA = (unsigned char)v;
    field_9A9 = (v == 0);
}


MATCH_FUNC(0x421710)
void C_vt61DF78::Set9BF_421710(unsigned char v) { field_9BF = v; }

MATCH_FUNC(0x421720)
void C_vt61DF78::SetB44_421720(int v) { field_B44 = v; }

MATCH_FUNC(0x421730)
int C_vt61DF78::GetB44_421730() { return *(int*)((char*)this + 0xb44); }  // guest offset: reached natively through ADDR

MATCH_FUNC(0x421740)
unsigned char C_vt61DF78::Get9BF_421740() { return field_9BF; }

MATCH_FUNC(0x421770)
int C_vt61DF78::IsZero928_421770() { return field_928 == 0; }

MATCH_FUNC(0x421790)
int C_vt61DF78::Get9D8_421790() { return field_9D8; }

MATCH_FUNC(0x4217D0)
int C_vt61DF78::Get9AB_4217D0() { return field_9AB; }

MATCH_FUNC(0x4217E0)
int C_vt61DF78::Get9AC_4217E0() { return field_9AC; }

MATCH_FUNC(0x4217F0)
int C_vt61DF78::Get9AD_4217F0() { return field_9AD; }

MATCH_FUNC(0x421800)
int C_vt61DF78::Get9AE_421800() { return field_9AE; }

MATCH_FUNC(0x421810)
int C_vt61DF78::Get9B0_421810() { return field_9B0; }

MATCH_FUNC(0x421830)
int C_vt61DF78::Get9B1_421830() { return field_9B1; }

MATCH_FUNC(0x421840)
int C_vt61DF78::Get9B2_421840() { return field_9B2; }

MATCH_FUNC(0x421850)
int C_vt61DF78::Get9B4_421850() { return field_9B4; }

MATCH_FUNC(0x4219D0)
unsigned char C_vt61DF78::GetIndexed9B5_4219D0(int index) { return array_9B5[index]; }

MATCH_FUNC(0x4219E0)
int C_vt61DF78::Get9BE_4219E0() { return field_9BE; }

MATCH_FUNC(0x4219F0)
int C_vt61DF78::Get9B3_4219F0() { return field_9B3; }

MATCH_FUNC(0x421A00)
int C_vt61DF78::GetIndexed9C0_421A00(int index)
{
    if (index >= 9)
        return 1;
    return array_9C0[index];
}

MATCH_FUNC(0x421A20)
unsigned char C_vt61DF78::Get1094_421A20() { return field_1094; }

MATCH_FUNC(0x421A30)
unsigned char C_vt61DF78::Get9AF_421A30() { return field_9AF; }

MATCH_FUNC(0x421B50)
void C_vt61DF78::Set9B0_421B50(unsigned char v) { field_9B0 = v; }

MATCH_FUNC(0x421B60)
void C_vt61DF78::Set9D0_421B60(unsigned char v) { field_9D0 = v; }

MATCH_FUNC(0x421B80)
void C_vt61DF78::Set9B2_421B80(unsigned char v) { field_9B2 = v; }

MATCH_FUNC(0x421B90)
void C_vt61DF78::Set9B3_421B90(int v) { field_9B3 = (unsigned char)v; }

MATCH_FUNC(0x421BA0)
void C_vt61DF78::Clear9B4_421BA0(unsigned char unused) { (void)unused; field_9B4 = 0; }

MATCH_FUNC(0x421BB0)
void C_vt61DF78::SetBit_421BB0(int index, unsigned char v)
{
    array_9B5[index] = (array_9B5[index] & 0xfe) | v;
}

MATCH_FUNC(0x421C50)
void C_vt61DF78::Set1094_421C50(unsigned char v) { field_1094 = v; }


MATCH_FUNC(0x421C00)
void C_vt61DF78::Set_421C00(int index, unsigned char v)
{
    array_9B5[index] = v;
}

MATCH_FUNC(0x421C30)
void C_vt61DF78::Set_421C30(int index, int v)
{
    array_9C0[index] = (unsigned char)v;
}

MATCH_FUNC(0x421C60)
void C_vt61DF78::Set_421C60(unsigned char v)
{
    field_9AF = v;
}

MATCH_FUNC(0x422220)
void C_vt61DF78::Set_422220(int index, int v)
{
    array_9E4[index] = v;
}

MATCH_FUNC(0x422240)
void C_vt61DF78::Clear_422240(int index)
{
    array_A10[index] = -1;
}

// 0x422260 — raise/seed the bound: store v when the slot exceeds it or is
// unset (<0). The range check is the original's always-true `>= 0 || < 9`.
MATCH_FUNC(0x422260)
void C_vt61DF78::SetBound_422260(int index, int v)
{
    if (array_A10[index] > v || array_A10[index] < 0) {
        if (index >= 0 || index < 9)
            array_A10[index] = v;
    }
}

MATCH_FUNC(0x422210)
int C_vt61DF78::Get_422210(int index)
{
    return array_9E4[index];
}

MATCH_FUNC(0x422290)
void C_vt61DF78::GetBounds_422290(int index, int* out)
{
    if (index < 0 || index >= 9)
        *out = 0;
    else
        *out = array_A10[index];
}


MATCH_FUNC(0x421CD0)
void C_vt61DF78::Set9CC_421CD0(int v) { field_9CC = v; }

MATCH_FUNC(0x421CE0)
void C_vt61DF78::Set108C_421CE0(int v) { field_108C = v; }

MATCH_FUNC(0x421D10)
float C_vt61DF78::Get108C_421D10() { return *(float*)&field_108C; }

MATCH_FUNC(0x421D20)
float C_vt61DF78::Get9CC_421D20() { return *(float*)&field_9CC; }

MATCH_FUNC(0x421D50)
unsigned char C_vt61DF78::GetC9_421D50() { return field_9C9; }

MATCH_FUNC(0x421D60)
unsigned char C_vt61DF78::GetCA_421D60() { return field_9CA; }

class S421FSub {
public:
    char pad_00[0x8ec];
    int field_8ec;
    int field_8f0;
    int field_8f4;
    int unused_8f8;
    int field_8fc;
};


MATCH_FUNC(0x421F20)
void C_vt61DF78::M_421F20()
{
    S421FSub* s = (S421FSub*)field_24;
    field_5C = 1;
    slot22_421FC0(s->field_8f4, s->field_8fc);
}

MATCH_FUNC(0x421F40)
void C_vt61DF78::M_421F40()
{
    S421FSub* s = (S421FSub*)field_24;
    field_5C = 0;
    slot22_421FC0(s->field_8ec, s->field_8f0);
}

MATCH_FUNC(0x421F60)
void C_vt61DF78::M_421F60(int a, int b)
{
    ((S421FSub*)field_24)->field_8f4 = a;
    ((S421FSub*)field_24)->field_8fc = b;
    if (field_5C != 0)
        slot22_421FC0(a, b);
}


MATCH_FUNC(0x422330)
void C_vt61DF78::Set_422330(int v) { field_1090 = v; }
#include "game/S422D50.hpp"

#include "game/C_cluster_424BC0.hpp"   // 0x424BC0 error reporter ctor, called by 0x425750

#include "game/T4ED280Global.hpp"

#include "game/C_global_66451C.hpp"   // comm object (was S432Accessors)

#pragma intrinsic(strcpy)

class S43SetImmBulk {
public:
    void Set_43F9B0();
};

MATCH_FUNC(0x43F9B0)
void S43SetImmBulk::Set_43F9B0()
{
    *(int*)((char*)this + 0x0) = 0x0;
}

#include "game/S438120.hpp"
#include "game/Sc439CB0.hpp"

// sub_421860 (VA 0x421860, 0x11 bytes) - member: low bit of the byte at
// 0x9b5 + index.

MATCH_FUNC(0x421860)
int C_vt61DF78::M_421860(int index)
{
    return ((unsigned char*)this)[0x9b5 + index] & 1;
}

MATCH_FUNC(0x421BD0)
void C_vt61DF78::M_421BD0(int index, unsigned char v)
{
    unsigned char* p = (unsigned char*)this + 0x9b5 + index;
    *p = (*p & 1) | (v << 1);
}

// sub_421CC0 (VA 0x421CC0, 0xC bytes) - member: tail-calls the object at +0x1c.
class T465070 {
public:
    void Other_465070();
};

MATCH_FUNC(0x421CC0)
void C_vt61DF78::M_421CC0()
{
    ((T465070*)*(char**)((char*)this + 0x1c))->Other_465070();
}

// sub_421F90 (VA 0x421F90) - member: stores the arg in global 0x65E3C0 and
// as a word at [field_24 + 0x8f8].
extern int g_65E3C0;

MATCH_FUNC(0x421F90)
void C_vt61DF78::M_421F90(int v)
{
    g_65E3C0 = v;
    *(short*)((char*)field_24 + 0x8f8) = v;
}

#include "ui/C_cluster_49F630.hpp"


MATCH_FUNC(0x422420)
void C_vt61DF78::Mark_422420()
{
    field_420 = 1;
    ((C_cluster_49F630*)0x66ea48)->Mark_4A00B0();
}

// sub_422440 (VA 0x422440, 0x15 bytes) - member getter: dword at
// [+0x1b0]->+0x10e0, or -1 when null.

MATCH_FUNC(0x422440)
int C_vt61DF78::M_422440()
{
    char* p = *(char**)((char*)this + 0x1b0);
    if (p == 0)
        return -1;
    return *(int*)(p + 0x10e0);
}

// 0x438EB0 takes its arg through a member-call ABI at the field-owned object.
// 0x421A50 — tail-forward through the pointer at +0x1c.
class T464AF0 {
public:
    int Other_464AF0();
};

MATCH_FUNC(0x421A50)
int C_vt61DF78::M_421A50()
{
    return ((T464AF0*)field_1C)->Other_464AF0();
}

// 0x421CB0 — tail-call through the vtable slot at +0xc8 of the field at +0x41c.
// Slot 0xc8/4 = 50 is the method tail-called by 0x421CB0.
class T421CB0 {
public:
    virtual void Slot_00();
    virtual void Slot_04();
    virtual void Slot_08();
    virtual void Slot_0c();
    virtual void Slot_10();
    virtual void Slot_14();
    virtual void Slot_18();
    virtual void Slot_1c();
    virtual void Slot_20();
    virtual void Slot_24();
    virtual void Slot_28();
    virtual void Slot_2c();
    virtual void Slot_30();
    virtual void Slot_34();
    virtual void Slot_38();
    virtual void Slot_3c();
    virtual void Slot_40();
    virtual void Slot_44();
    virtual void Slot_48();
    virtual void Slot_4c();
    virtual void Slot_50();
    virtual void Slot_54();
    virtual void Slot_58();
    virtual void Slot_5c();
    virtual void Slot_60();
    virtual void Slot_64();
    virtual void Slot_68();
    virtual void Slot_6c();
    virtual void Slot_70();
    virtual void Slot_74();
    virtual void Slot_78();
    virtual void Slot_7c();
    virtual void Slot_80();
    virtual void Slot_84();
    virtual void Slot_88();
    virtual void Slot_8c();
    virtual void Slot_90();
    virtual void Slot_94();
    virtual void Slot_98();
    virtual void Slot_9c();
    virtual void Slot_a0();
    virtual void Slot_a4();
    virtual void Slot_a8();
    virtual void Slot_ac();
    virtual void Slot_b0();
    virtual void Slot_b4();
    virtual void Slot_b8();
    virtual void Slot_bc();
    virtual void Slot_c0();
    virtual void Slot_c4();
    virtual void Slot_c8();
};
MATCH_FUNC(0x421CB0)
void C_vt61DF78::M_421CB0()
{
    ((T421CB0*)field_41c)->Slot_c8();
}

extern void __cdecl sub_5F90B0(void* p);
extern void* __cdecl sub_5F8F60(int a1);

// 0x421C70 — conditional one-argument thiscall on the field at +0x41c.
class Tc5E3100 {
public:
    void Other_5E3100(int a1);
};
MATCH_FUNC(0x421C70)
void C_vt61DF78::M_421C70(int a1)
{
    if (this->field_41c)
        ((Tc5E3100*)this->field_41c)->Other_5E3100(a1);
}

// 0x421C90 — conditional one-argument thiscall on the field at +0x41c.
class Tc5E3120 {
public:
    void Other_5E3120(int a1);
};
MATCH_FUNC(0x421C90)
void C_vt61DF78::M_421C90(int a1)
{
    if (this->field_41c)
        ((Tc5E3120*)this->field_41c)->Other_5E3120(a1);
}

// 0x422180 — compare a trimmed +0x518 string of the basegame object with a1.
extern int (__stdcall *g_61C2D8)(char* a1);
extern void __cdecl sub_5FCB40(char* dst, char* src, int n);
extern int __cdecl sub_5FCC80(char* a1, int a2);
MATCH_FUNC(0x422180)
bool C_vt61DF78::M_422180(int a1)
{
    char buf[0x100];
    sub_5FCB40(buf, (char*)field_24 + 0x518, 0xff);
    buf[0xff] = 0;
    g_61C2D8(buf);
    if (sub_5FCC80(buf, a1))
        return 1;
    return 0;
}

// 0x421EC0 — early-exit cleanup: run the two 0x61C3xx callbacks when the
// +0x204 flag is set, dispatch the 0x66EA48 object's 0x49FFB0 method, mark
// +0x200 active, then forward the 0x61C308(0,0x7F00) result to +0x1F4.
extern int (__stdcall *g_61c324)();
extern int (__stdcall *g_61c320)();
extern int (__stdcall *g_61c308)(int a1, int a2);
extern int (__stdcall *g_61c31c)(int a1);
#include "app/C_vt61DF78.hpp"   // basegame object (base of C_vt62C1E0)

// 0x421E60 — restore the +0x1F4 cursor through 0x41FA40 with the 0x7F02
// cursor id, clear the +0x200 active flag and the 0x66EA48 manager through
// 0x49FFC0, then run the 0x61C3xx callbacks and 0x61C31C when +0x204 is set.
MATCH_FUNC(0x421E60)
void C_vt61DF78::Hook_421E60()
{
    if (field_1f4)
        M_41FA40(g_61c308(0, 0x7f02));
    g_66EA48.Clear_49FFC0();
    int v = field_204;
    field_200 = 0;
    if (v != 0)
    {
        if (g_61c324())
            g_61c320();
        g_61c31c(field_204);
    }
}

MATCH_FUNC(0x421EC0)
void C_vt61DF78::Hook_421EC0()
{
    if (field_204)
    {
        if (g_61c324())
            g_61c320();
    }
    g_66EA48.Set_49FFB0();
    field_200 = 1;
    if (field_1f4)
        M_41FA40(g_61c308(0, 0x7f00));
}


// ---------------------------------------------------------------------------
// Main-menu screen construction (0x425750/0x438120) — reconstructed owner
// bodies. They stay WIP (byte layout is many hundreds of bytes and several
// sub-allocations are still lifted), but they are hand-written C++ and feed
// the byte-exact 0x425650/425680/426A0 setters fresh, populated subobjects.

extern "C" void* cv_s47_15e8;
extern "C" void* cv_s47_15f8;
extern "C" void* cv_s47_15fc;
extern "C" void* cv_s47_1604;
extern "C" void* cv_s47_1610;
extern "C" void* cv_config_ptr;
extern void* __cdecl sub_5F8F60(int a1);
extern void __cdecl sub_4378C0(int a1, ...);
extern int __cdecl sub_437410();

#include "game/C_cluster_437740.hpp"
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)   // Name80's inline ctor (0x425750); reset after it
extern int __cdecl sub_5FCFDC(char* s);
extern unsigned long (__stdcall *g_61c3c8)();
extern void (__stdcall *g_61c404)(void* cs);
struct R16 { int a, b, c, d; void Set(int x, int y, int w, int h) { a = x; b = y; c = w; d = h; } };
class C43E740 { public: char pad[0x10fc]; C43E740(); };
class C437100 { public: char pad[0x990]; C437100(int n); void M_437410(); };
class C426070 { public: char pad[0x38]; C426070(); ~C426070(); };
class C4260C0 { public: char pad[0x18]; C4260C0(); ~C4260C0(); };
class C424BC0 { public: char pad[8]; C424BC0(int hwnd); };
class C433550 { public: char pad[0x190]; C433550(int hwnd, C43E740* p); };
class C438120 { public: char pad[0x1168]; C438120(void* owner); };
class C439CB0 { public: char pad[0x7f4]; C439CB0(void* owner); };
class C423A70 { public: char pad[0x54c]; C423A70(); };
class C440C40 { public: void M_440C40(); };
extern C440C40* g_669558o;
struct Name80 { char s[0x80]; Name80() { strcpy(s, ""); } };
#endif
class S47C4Screen {
public:
#ifdef MATCHED_NATIVE
    int M_425750(int hwnd, int cfg, int obj664524,
                 int b0, int b1, int b2, int b3);
#else
    S47C4Screen* M_425750(int hwnd, unsigned char nplayers, int obj664524, R16 rect);
    void M_430A70();
    void M_42DEC0(unsigned int a1, int a2, char* a3, char* a4);
    void M_42AE00();
    void M_42AE50();
    void Init_42FD60();
    void Init_42FD20();
    void M_42D1D0();
    void Hook_4308C0();
#endif
};

// 0x425750 — main-menu screen constructor (2322 bytes). Faithful body (non-
// MATCHED_NATIVE): clears the record arrays, copies the rect arg to +0x12EC and
// the zeroed +0x1318 rect to +0x12FC/+0x12DC, builds the version number from
// the 0x64E258 string (':' -> '0', atoi 0x5FCFDC -> +0x12A4), per-player seeds
// (note the original indexes +0x1C40 with the stale string index), then `new`s
// 0x43E740/+0x160C, two Name80[n+1] tables (+0x12C8/+0x12CC), 0x437100(0x7D0)/
// +0x15E8, two 0x1F6-element vectors (+0x1DD8 elt 0x38 ctor 0x426070 dtor
// 0x426090; +0x1DDC elt 0x18 ctor 0x4260C0 dtor 0x4260E0), 0x424BC0/+0x1604,
// 0x433550/+0x15F0, 0x438120/+0x15F8, 0x439CB0/+0x15FC, 0x423A70/+0x1610
// (EH states 0..8 => all callees are out-of-line constructors).
// Matching needed: the two 0x4378C0 log calls through fixed-arity function
// pointer typedefs (merged `add esp,0x1c`), and the +0x14AC=0 store written
// after the +0x2004 copy (VC6 then hoists the +0x12D8 load above it).
// The +0x1318 zeroing must be an intrinsic memset (xor ecx + 4 stores).
// MATCHED_NATIVE keeps the previous boot-proof body (7-int signature, cv_s47_*
// bookkeeping) because the faithful one needs ctor symbols the boot lacks.
#ifdef MATCHED_NATIVE
int S47C4Screen::M_425750(int hwnd, int cfg, int obj664524,
                          int b0, int b1, int b2, int b3)
{
    char* self = (char*)this;
    int i;
    for (i = 0; i < 0x83; i++)
        *(int*)(self + 0x1e30 + i * 4) = 0;
    for (i = 0; i < 8; i++)
        *(int*)(self + 0x473c + i * 4) = 1;
    for (i = 0; i < 0x14; i++)
        *(int*)(self + 0x4768 + i * 4) = 0;
    for (i = 0; i < 0x10; i++)
        *(int*)(self + 0x1318 + i * 4) = 0;
    *(int*)(self + 0x1528) = 0;
    *(int*)(self + 0x15e8) = 0;
    *(int*)(self + 0x15ec) = 0;
    *(int*)(self + 0x47b8) = 0;
    *(int*)(self + 0x47bc) = 0;
    *(int*)(self + 0x47c0) = 0;
    *(int*)(self + 0x470c) = 0;
    *(int*)(self + 0x1608) = 0;
    *(int*)(self + 0x26c4) = 0;
    *(int*)(self + 0x1bec) = 0;
    *(int*)(self + 0x20ec) = 0;
    *(int*)(self + 0x1be8) = 0;
    *(int*)(self + 0x1d9c) = 0;
    *(int*)(self + 0x12d4) = 1;
    *(int*)(self + 0x12ec) = b0;
    *(int*)(self + 0x12f0) = b1;
    *(int*)(self + 0x12f4) = b2;
    *(int*)(self + 0x12f8) = b3;
    *(int*)(self + 0x12fc) = 0;
    *(int*)(self + 0x1300) = 0;
    *(int*)(self + 0x1304) = 0;
    *(int*)(self + 0x1308) = 0;
    *(int*)(self + 0x12dc) = 0;
    *(int*)(self + 0x12e0) = 0;
    *(int*)(self + 0x12e4) = 0;
    *(int*)(self + 0x12e8) = 0;
    unsigned char opt = 0;
#ifdef MATCHED_NATIVE
    if (cv_config_ptr != 0)
        opt = ((unsigned char*)cv_config_ptr)[0x878];
#else
    opt = (unsigned char)(cfg & 0xff);
#endif
    *(unsigned short*)(self + 0x12d8) = opt;
    *(int*)(self + 0x130c) = hwnd;
    *(int*)(self + 0x18) = obj664524;
    *(int*)(self + 0x2068) = 0;
    *(int*)(self + 0x14ac) = 0;
    *(int*)(self + 0x475c) = 0;
    *(int*)(self + 0x46ec) = 0;

    void* a = sub_5F8F60(0x7d0);
    void* o7d0 = 0;
    if (a != 0)
        o7d0 = ((C_cluster_437740*)a)->Init_437100(0x7d0);
    *(int*)(self + 0x15e8) = (int)(size_t)o7d0;
#ifdef MATCHED_NATIVE
    cv_s47_15e8 = o7d0;
#endif
    void* b = sub_5F8F60(8);
    void* o8 = 0;
    if (b != 0)
        o8 = ((S424BC0*)b)->Init_424BC0(hwnd);
    *(int*)(self + 0x1604) = (int)(size_t)o8;
#ifdef MATCHED_NATIVE
    cv_s47_1604 = o8;
#endif
    void* c = sub_5F8F60(0x1168);
    void* o1168 = 0;
    if (c != 0)
        o1168 = ((S438120*)c)->Init_438120((int)(size_t)self);
    *(int*)(self + 0x15f8) = (int)(size_t)o1168;
#ifdef MATCHED_NATIVE
    cv_s47_15f8 = o1168;
#endif
    void* d = sub_5F8F60(0x7f4);
    void* o7f4 = 0;
    if (d != 0)
        o7f4 = ((Sc439CB0*)d)->Init_439CB0((int)(size_t)self);
    *(int*)(self + 0x15fc) = (int)(size_t)o7f4;
#ifdef MATCHED_NATIVE
    cv_s47_15fc = o7f4;
#endif
    void* e = sub_5F8F60(0x54c);
    void* o54c = 0;
    if (e != 0)
        o54c = ((S423A70*)e)->Init_423A70();
    *(int*)(self + 0x1610) = (int)(size_t)o54c;
#ifdef MATCHED_NATIVE
    cv_s47_1610 = o54c;
#endif

    *(unsigned char*)(self + 0x1618) = 0;
    *(int*)(self + 0x2100) = 0;
    *(int*)(self + 0x10e0) = 0;
    *(int*)(self + 0x1340) = 0;
    *(int*)(self + 0x1338) = 0;
    *(int*)(self + 0x1334) = 0;
    *(unsigned char*)(self + 0x1dcc) = 0;
    *(int*)(self + 0x1328) = 0;
    *(int*)(self + 0x132c) = 0;
    *(int*)(self + 0x1330) = 0;
    *(int*)(self + 0x1310) = 0;
    *(int*)(self + 0x1d9c) = 0;
    *(int*)(self + 0x10ec) = 0;
    *(int*)(self + 0x10e8) = 0;
    *(int*)(self + 0x1298) = 0;
    *(int*)(self + 0x12a0) = 0;
    *(int*)(self + 0x1288) = 0;
    *(int*)(self + 0x1dd0) = 0;
    *(int*)(self + 0x14ac) = 0;
    *(int*)(self + 0x0c) = 0;
    *(int*)(self + 0x10) = 0;
    *(int*)(self + 0x12d0) = 0;
    *(unsigned short*)(self + 0x2006) = 1;
    *(unsigned short*)(self + 0x2004) = (unsigned short)opt;
    *(int*)(self + 0x200c) = 0;
    *(int*)(self + 0x1e38) = 3;
    *(unsigned char*)(self + 0x1e31) = 0;
    *(int*)(self + 0x1c) = 0;
    *(int*)(self + 0x20) = 0;
    *(unsigned char*)(self + 0x1e70) = 2;
    *(int*)(self + 0x10c8) = 4;
    *(int*)(self + 0x1e3c) = 4;
    *(unsigned char*)(self + 0x1e30) = 0;
    *(int*)(self + 0x20bc) = 0;
    *(int*)(self + 0x20f4) = 0;
    *(int*)(self + 0x10dc) = 0x32;
    *(int*)(self + 0x10e0) = 0;
    *(int*)(self + 0x10e4) = 0;
    *(int*)(self + 0x128c) = 0;
    *(int*)(self + 0x1294) = 0;

    ((C_global_66451C*)self)->M_42AE00();
    // The original 0x42AE50 walks the two row arrays owned by pointers at
    // +0x1DDC/+0x1DD8; those allocations are lifted 0x5FCE66 bodies, so the
    // reconstructed constructor leaves them null and skips the walk rather than
    // dereferencing null in the native host.
    if (*(int*)(self + 0x1ddc) != 0 && *(int*)(self + 0x1dd8) != 0)
        ((C_global_66451C*)self)->M_42AE50();
    for (i = 0; i < 8; i++)
        *(int*)(self + 0x46c0 + i * 4) = 5;
    for (i = 0; i < 9; i++)
        *(int*)(self + 0x13c0 + i * 4) = 0;
    *(int*)(self + 0x34f8) = 0;
    ((C_global_66451C*)self)->Init_42FD60();
    ((C_global_66451C*)self)->Init_42FD20();
    *(int*)(self + 0x8) = 1;
    ((C_global_66451C*)self)->M_42D1D0();
    *(int*)(self + 0x1dd4) = 0;
    *(int*)(self + 0x12a8) = 0;
    *(int*)(self + 0x1ba8) = 0;
    *(int*)(self + 0x1bac) = 0;
    *(int*)(self + 0x26a4) = 0;
    *(int*)(self + 0x1c68) = 0;
    if (*(int*)(self + 0x15e8) != 0)
        sub_437410();
    if (*(int*)(self + 0x15ec) != 0)
        sub_437410();
    *(int*)(self + 0x3524) = 1;
    ((C_global_66451C*)self)->Hook_4308C0();
    *(int*)(self + 0x12b0) = *(int*)(self + 0x12b8);
    *(int*)(self + 0x12bc) = *(int*)(self + 0x12c0);
    *(int*)(self + 0x12b8) = 0;
    *(int*)(self + 0x12b4) = *(int*)(self + 0x12c0);
    *(int*)(self + 0x12c0) = 0;
    *(int*)(self + 0x2010) = 0;
    *(int*)(self + 0x4) = 0;
    *(int*)(self + 0x1650) = 0;
    *(int*)(self + 0x472c) = 0;
    *(int*)(self + 0x4728) = 0;
    return 1;
}
#else
#pragma intrinsic(strcpy, memset)
#define I32(o) (*(int*)((char*)this + (o)))
#define U16(o) (*(unsigned short*)((char*)this + (o)))
#define U8(o) (*(unsigned char*)((char*)this + (o)))
#define A32(o) ((int*)((char*)this + (o)))
MATCH_FUNC(0x425750)
S47C4Screen* S47C4Screen::M_425750(int hwnd, unsigned char nplayers, int obj664524, R16 rect)
{
    char buf[0x20];
    int i;
    I32(0x1528) = 0;
    for (i = 0; i < 0x83; i++)
        A32(0x1e30)[i] = 0;
    I32(0x4764) = 0;
    for (i = 0; i < 8; i++)
        A32(0x473c)[i] = 1;
    I32(0x15e8) = 0;
    I32(0x15ec) = 0;
    for (i = 0; i < 0x14; i++)
        A32(0x4768)[i] = 0;
    I32(0x47b8) = 0;
    I32(0x47bc) = 0;
    I32(0x47c0) = 0;
    I32(0x470c) = 0;
    I32(0x1608) = 0;
    I32(0x26c4) = 0;
    I32(0x1bec) = 0;
    I32(0x20ec) = 0;
    I32(0x1be8) = 0;
    I32(0x1d9c) = 0;
    R16* z = (R16*)((char*)this + 0x1318);
    memset((char*)this + 0x1318, 0, 0x10);
    I32(0x12d4) = 1;
    *(R16*)((char*)this + 0x12ec) = rect;
    *(R16*)((char*)this + 0x12fc) = *z;
    *(R16*)((char*)this + 0x12dc) = *z;
    I32(0x130c) = hwnd;
    I32(0x18) = obj664524;
    U16(0x12d8) = nplayers;
    I32(0x2068) = 0;
    I32(0x14ac) = 0;
    I32(0x475c) = 0;
    I32(0x46ec) = 0;
    // fixed-arity typedefs: the variadic prototype flushes the first call's pop
    typedef void (__cdecl *L3)(int, int, int);
    typedef void (__cdecl *L4)(int, int, int, int);
    ((L3)sub_4378C0)(g_669558, 0x64e29c, 0x64e2d0);
    ((L4)sub_4378C0)(g_669558, 0x64e264, 0x64e2d0, 0x64e280);
    strcpy(buf, (char*)ADDR(0x64e258));
    for (i = 0; buf[i] != 0; i++)
        if (buf[i] == ':')
            buf[i] = '0';
    for (unsigned int j = 1; j <= U16(0x12d8); j++)
    {
        A32(0x157c)[j] = 0x44;
        A32(0x1c18)[j] = 0;
        A32(0x1c40)[i] = 0;
        A32(0x1d70)[j] = 0;
        A32(0x152c)[j] = 0;
        A32(0x1554)[j] = 0;
        A32(0x15a4)[j] = 0;
    }
    I32(0x12a4) = sub_5FCFDC(buf);
    *(C43E740**)((char*)this + 0x160c) = new C43E740;
    *(Name80**)((char*)this + 0x12c8) = new Name80[nplayers + 1];
    *(Name80**)((char*)this + 0x12cc) = new Name80[nplayers + 1];
    *(C437100**)((char*)this + 0x15e8) = new C437100(0x7d0);
    *(C426070**)((char*)this + 0x1dd8) = new C426070[0x1f6];
    *(C4260C0**)((char*)this + 0x1ddc) = new C4260C0[0x1f6];
    M_430A70();
    *(C424BC0**)((char*)this + 0x1604) = new C424BC0(hwnd);
    *(C433550**)((char*)this + 0x15f0) = new C433550(hwnd, *(C43E740**)((char*)this + 0x160c));
    *(C438120**)((char*)this + 0x15f8) = new C438120(this);
    *(C439CB0**)((char*)this + 0x15fc) = new C439CB0(this);
    unsigned long t = g_61c3c8();
    I32(0x34fc) = 0;
    I32(0x4704) = 0;
    I32(0x4708) = 0;
    I32(0x1614) = 0;
    I32(0x3528) = 0;
    I32(0x352c) = 0;
    I32(0x20f0) = 0;
    U16(0x46fc) = 0;
    I32(0x26c4) = 0;
    I32(0x2070) = 0;
    I32(0x206c) = 0;
    I32(0x12b8) = 0;
    I32(0x12bc) = 0;
    I32(0x12c0) = 0;
    I32(0x12c4) = 0;
    I32(0x10f0) = 0;
    I32(0x10f4) = 0;
    I32(0x2064) = 0;
    I32(0x15cc) = 0;
    U8(0x1618) = 0;
    I32(0x2100) = 0;
    I32(0x10e0) = 0;
    I32(0x1340) = 0;
    I32(0x1338) = 0;
    I32(0x1334) = 0;
    U8(0x1dcc) = 0;
    I32(0x1328) = 0;
    I32(0x132c) = 0;
    I32(0x1330) = 0;
    I32(0x1310) = 0;
    I32(0x1d9c) = 0;
    I32(0x10ec) = 0;
    I32(0x10e8) = 0;
    g_669558o->M_440C40();
    I32(0x1e34) = t;
    I32(0x1298) = 0;
    I32(0x12a0) = 0;
    I32(0x1288) = 0;
    I32(0x1dd0) = 0;
    strcpy((char*)this + 0x11fa, (char*)ADDR(0x64db20));
    strcpy((char*)this + 0x10f8, (char*)ADDR(0x64db20));
    strcpy((char*)this + 0x1179, (char*)ADDR(0x64db20));
    I32(0x0c) = 0;
    I32(0x10) = 0;
    I32(0x12d0) = 0;
    U16(0x2006) = 1;
    U16(0x2004) = U16(0x12d8);
    I32(0x14ac) = 0;   // after 2004: lets VC6 hoist the +0x12D8 load above it
    I32(0x200c) = 0;
    I32(0x1e38) = 3;
    U8(0x1e31) = 0;
    I32(0x1c) = 0;
    I32(0x20) = 0;
    U8(0x1e70) = 2;
    I32(0x10c8) = 4;
    I32(0x1e3c) = 4;
    U8(0x1e30) = 0;
    I32(0x20bc) = 0;
    I32(0x20f4) = 0;
    I32(0x10dc) = 0x32;
    I32(0x10e0) = 0;
    I32(0x10e4) = 0;
    I32(0x128c) = 0;
    I32(0x1294) = 0;
    sub_4378C0(g_669558, 0x64e240);
    for (int k = 1; k <= U16(0x12d8); k++)
        M_42DEC0(k, 0, (char*)ADDR(0x64db20), (char*)ADDR(0x64db20));
    U8(0x1e30) = 0;
    I32(0x1e34) = 0;
    for (i = 0; i < 8; i++)
        A32(0x46c0)[i] = 5;
    M_42AE00();
    M_42AE50();
    for (i = 0; i < 9; i++)
        A32(0x13c0)[i] = 0;
    I32(0x34f8) = 0;
    Init_42FD60();
    Init_42FD20();
    I32(0x8) = 1;
    M_42D1D0();
    I32(0x1dd4) = 0;
    I32(0x12a8) = 0;
    for (i = 0; i < 10; i++)
    {
        A32(0x136c)[i] = 0;
        A32(0x2014)[i] = 0xe;
        *(int*)((char*)this + 0x2184 + i * 0x8c) = -1;
        A32(0x34fc)[i] = 0;
        A32(0x1bf0)[i] = -1;
        A32(0x1c40)[i] = 0;
        A32(0x1ab4)[i] = 4;
        A32(0x267c)[i] = 0;
        A32(0x1adc)[i] = 0xc800;
        A32(0x1870)[i] = 0xc800;
    }
    I32(0x1ba8) = 0;
    I32(0x1bac) = 0;
    I32(0x26a4) = 0;
    I32(0x1c68) = 0;
    if (*(C437100**)((char*)this + 0x15e8) != 0)
        (*(C437100**)((char*)this + 0x15e8))->M_437410();
    if (*(C437100**)((char*)this + 0x15ec) != 0)
        (*(C437100**)((char*)this + 0x15ec))->M_437410();
    I32(0x3524) = 1;
    g_61c404((char*)this + 0x1ff0);
    Hook_4308C0();
    I32(0x12b0) = I32(0x12b8);
    I32(0x12bc) = (unsigned)I32(0x12b8) > (unsigned)I32(0x12bc) ? I32(0x12b8) : I32(0x12bc);
    I32(0x12b8) = 0;
    I32(0x12b4) = I32(0x12c0);
    I32(0x12c4) = (unsigned)I32(0x12c0) > (unsigned)I32(0x12c4) ? I32(0x12c0) : I32(0x12c4);
    I32(0x12c0) = 0;
    I32(0x2010) = 0;
    I32(0x4) = 0;
    I32(0x1650) = 0;
    *(C423A70**)((char*)this + 0x1610) = new C423A70;
    I32(0x472c) = 0;
    I32(0x4728) = 0;
    return this;
}
#undef I32
#undef U16
#undef U8
#undef A32
#pragma function(strcpy, memset)
#endif


