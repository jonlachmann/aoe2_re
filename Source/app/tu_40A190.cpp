// tu_40A190.cpp: TU016 of the original link order (0x40A190-0x40A480), low confidence; name: placeholder.
// Classes: vt:0x61D324
// Assembled by Scripts/tu_move.py from Source/app/C_vt61D324.cpp, Source/app/C_vt61D328.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61D324.cpp
#include "C_vt61D324.hpp"
#include "C_vt61D320.hpp"

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// ---- from Source/app/C_vt61D328.cpp
#include "C_vt61D328.hpp"
#include "globals.hpp"   // structure pass 2: named guest data

class Td40aaa0 {
public:
    void Other_40aaa0();
};
#ifndef MATCHED_NATIVE
// 0x40A480 — "Build AI" module constructor (vtable 0x61D328, id 0x3E9): AI
// module base 0x411450, an empty build list (sentinel node at +0xF0, ctor
// 0x40A190) and four names ("" and three "None").
#include <string.h>
#include "matched_mem.h"
class T_40A480 : public B40A480 {
public:
    N40A480 list_f0;              // +0xF0
    int pad_1a0;                  // +0x1A0
    int field_1a4;                // +0x1A4
    char name_1a8[0x101];         // +0x1A8
    char name_2a9[0x101];         // +0x2A9
    char name_3aa[0x101];         // +0x3AA
    char name_4ab[0x101];         // +0x4AB
    int field_5ac;                // +0x5AC
    int field_5b0;                // +0x5B0
    int field_5b4;                // +0x5B4
    int field_5b8;                // +0x5B8
    int field_5bc;                // +0x5BC

    T_40A480(int a1, int a2);
};
#endif

// 0x40A5E0 — "Build AI" module load ctor (a1, fd): AI module base 0x411450,
// empty build list, then read the next id, the four names, +0x5AC, the
// entry count (from 11.02; else the next id) and each entry: name and 22
// fields, a byte, and +0xB0 (from 10.87). Only entries whose Get_40A330 value
// is 0 are rebuilt (new 0x40A220 node + setters) and linked at the tail.
#ifndef MATCHED_NATIVE
extern float g_6611fc;
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
class N40A5E0 {
public:
    N40A5E0(int kind, int type, int id, int a4, int a5, int a6, char* name, float w, float h,
            float z, int a11, int a12, int a13, int a14);   // 0x40A220
    void SetInt_40A3B0(int v);
    void SetInt_40A3A0(int v);
    void SetInt_40A3C0(int v);
    void SetInt_40A180(int v);
    void SetInt_5BFB20(int v);
    void SetX_40A150(float v);
    void SetY_40A160(float v);
    void SetZ_40A170(float v);
    void SetInt_40A420(int v);
    void SetInt_40A440(int v);
    void SetInt_40A450(int v);
    void SetByte_40A470(unsigned char v);
    char pad_00[0x6c];
    N40A5E0* next_6c;             // +0x6C
    N40A5E0* prev_70;             // +0x70
    char pad_74[0xb0 - 0x74];
    int field_b0;                 // +0xB0
};
#endif

// 0x40AAA0 — "Build AI" module destructor: vtable 0x61D328, delete the build
// list nodes (0x40B440), then the members: the +0x5B0 block (inline free),
// the +0xF0 sentinel (0x40A2F0) and the AI module base (0x4114F0).
#ifndef MATCHED_NATIVE
class B40AAA0 {
public:
    virtual void v0();
    ~B40AAA0();                   // 0x4114F0
    char pad_04[0xf0 - 4];
};
class N40AAA0 {
public:
    ~N40AAA0();                   // 0x40A2F0
    char pad_00[0xb0];
};
struct A40AAA0 {
    void* p_00;
    int a_04;
    int b_08;
    int c_0c;
    ~A40AAA0()
    {
        if (p_00) {
            sub_5F90B0(p_00);
            p_00 = 0;
        }
        a_04 = 0;
        b_08 = 0;
        c_0c = 0;
    }
};
class T_40AAA0 : public B40AAA0 {
public:
    virtual void v0();
    N40AAA0 list_f0;              // +0xF0
    char pad_1a0[0x5b0 - 0x1a0];
    A40AAA0 block_5b0;            // +0x5B0
    ~T_40AAA0();
};
#endif

// 0x40AB40 — save: next id, the four names, +0x5AC, then the build list
// (count, and per entry its name and every field through its getters).
#ifndef MATCHED_NATIVE
#include "C_vt61D324.hpp"
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
class N40AB40 : public C_vt61D324 {
public:
    int Get_48F970();
    int Get_47D9F0();
    int GetX_47DA00();
    int Get_47ADA0();
    int Get_40A390();
};
#endif

// 0x40B060 — log the plan name and every build-list entry (two formats by
// its +0x84 flag).
#ifndef MATCHED_NATIVE
#include "C_vt61D324.hpp"
class N40B060 : public C_vt61D324 {
public:
    int Get_48F970();
    int Get_47D9F0();
    int GetX_47DA00();
    int Get_47ADA0();
};
extern "C" void __cdecl Log_40B060(BuildAIModule* m, char* fmt, ...);   // 0x411630
typedef void (__cdecl* FnLog3_40B060)(BuildAIModule* m, char* fmt, char* a);
typedef void (__cdecl* FnLog15_40B060)(BuildAIModule* m, char* fmt, int a1, char* a2, int a3,
                                       int a4, int a5, int a6, int a7, int a8, int a9,
                                       int a10, int a11, int a12, int a13);
#endif

// 0x40B1A0 — append a build-list entry (new 0x40A220 node, id = +0x1A4++):
// kind 6 gets the fixed name and a 3x3 footprint, otherwise the object
// type's name and twice its radii; reset its counters and link it at the
// tail of the +0xF0 list.
#ifndef MATCHED_NATIVE
class T40B1A0Type {
public:
    char pad_00[8];
    char* name_08;                // +0x08
    char pad_0c[0x34 - 0xc];
    float radius_x_34;            // +0x34
    float radius_y_38;            // +0x38
};
class T40B1A0Owner {
public:
    char pad_00[0x74];
    T40B1A0Type** types_74;       // +0x74
};
class N40B1A0 {
public:
    N40B1A0(int kind, int type, int id, int a4, int a5, int a6, char* name, float w, float h,
            float z, int a11, int a12, int a13, int a14);   // 0x40A220
    void SetInt_40A3B0(int v);
    void SetInt_40A3A0(int v);
    void SetInt_40A3C0(int v);
    void SetInt_40A180(int v);
    void SetInt_5BFB20(int v);
    void SetX_40A150(float v);
    void SetY_40A160(float v);
    void SetZ_40A170(float v);
    void SetInt_40A420(int v);
    void SetInt_40A440(int v);
    void SetInt_40A450(int v);
    void SetByte_40A470(unsigned char v);
    char pad_00[0x6c];
    N40B1A0* next_6c;             // +0x6C
    N40B1A0* prev_70;             // +0x70
    char pad_74[0xb0 - 0x74];
    int field_b0;                 // +0xB0
};
extern "C" char* __cdecl sub_5FCB40(char* dst, const char* src, int n);   // strncpy
#endif

// Build list (+0xF0 sentinel node; next +0x15C, prev +0x160) helpers.
#ifndef MATCHED_NATIVE
class N40B3B0 {
public:
    virtual void Delete(int flags);             // +0x00
    char pad_04[0x6c - 4];
    N40B3B0* next_6c;             // +0x6C
    N40B3B0* prev_70;             // +0x70
    char pad_74[0xb0 - 0x74];
    int Id_47DA00();
    int Get_48F970();
    int Get_40A310();
    int Get_40A320();
    int Get_40A330();
};

#endif


// 0x40A190 — default constructor: base 0x409F50, zero the counters, -1 the
// ids, vtable 0x61D324.
MATCH_FUNC(0x40A190)
C_vt61D324* C_vt61D324::Init_40A190()
{
    Init_409F50();
    field_6c = 0;
    field_70 = 0;
    field_78 = 0;
    field_7c = 0;
    field_80 = 0;
    field_84 = 0;
    field_88 = 0;
    field_9c = 0;
    field_a0 = 0;
    field_a8 = 0;
    field_74 = -1;
    field_ac = 0;
    field_8c = -1;
    field_90 = -1;
    field_a4 = -1;
    vtbl_00 = (void*)0x61d324;
    field_94 = -1;
    field_98 = -1;
    return this;
}

MATCH_FUNC(0x40A200)
C_vt61D324* C_vt61D324::D_40A200(int flags)
{
    Init_40A2F0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x40A220)
C_vt61D324* C_vt61D324::Init_40A220(int a1, int a2, int a3, int a4, int a5, int a6, char* name,
                                    float a8, float a9, float a10, int a11, int a12, int a13, int a14)
{
    this->Init_409FD0(a2, -1, a3, name, -1.0f, -1.0f, -1.0f, a8, a9, a10);
    this->field_6c = 0;
    this->field_74 = a1;
    this->field_78 = a4;
    this->field_7c = a5;
    this->field_70 = 0;
    this->field_8c = a6;
    this->field_90 = a11;
    this->field_80 = 0;
    this->field_84 = 0;
    this->field_9c = a14;
    this->field_88 = 0;
    this->field_a0 = 0;
    this->field_a4 = -1;
    this->field_a8 = 0;
    this->field_ac = 0;
    this->field_94 = a12;
    this->vtbl_00 = (void*)0x61d324;
    this->field_98 = a13;
    return this;
}

MATCH_FUNC(0x40A2F0)
void C_vt61D324::Init_40A2F0()
{
    *(int*)((char*)this) = 0x61d324;
    this->field_6c = 0;
    this->field_70 = 0;
    SetVt_40A0C0();
}

// 0x40A310..0x40A470 — field accessors: +0x74, +0x80..+0x90, the +0x94/+0x98
// pair, +0xA0..+0xAC and the +0x88 / +0xA0 counters (getters 0x40A320..
// 0x40A460 merged in from the former app/S40GetBulk.cpp).
MATCH_FUNC(0x40A310)
int C_vt61D324::Get_40A310()
{
    return this->field_74;
}

MATCH_FUNC(0x40A320)
int C_vt61D324::Get_40A320()
{
    return this->field_80;
}

MATCH_FUNC(0x40A330)
int C_vt61D324::Get_40A330()
{
    return this->field_84;
}

MATCH_FUNC(0x40A340)
int C_vt61D324::Get_40A340()
{
    return this->field_88;
}

MATCH_FUNC(0x40A350)
int C_vt61D324::Get_40A350()
{
    return this->field_8c;
}

MATCH_FUNC(0x40A360)
int C_vt61D324::Get_40A360()
{
    return this->field_90;
}

MATCH_FUNC(0x40A370)
int C_vt61D324::Get_40A370(int a1)
{
    if (a1 < 1 || a1 > 2)
        return -1;
    return (&this->field_90)[a1];
}

MATCH_FUNC(0x40A390)
int BuildAIModule::Get_40A390()
{
    return this->field_9C;
}

MATCH_FUNC(0x40A3A0)
void C_vt61D324::SetInt_40A3A0(int v)
{
    this->field_80 = v;
}

MATCH_FUNC(0x40A3B0)
void C_vt61D324::SetInt_40A3B0(int v)
{
    this->field_84 = v;
}

MATCH_FUNC(0x40A3C0)
void C_vt61D324::SetInt_40A3C0(int v)
{
    this->field_88 = v;
}

MATCH_FUNC(0x40A3D0)
void C_vt61D324::Inc_40A3D0()
{
    ++field_88;
}

// 0x40A3E0 — decrement +0x88 and return the new value; the stored field
// clamps to 0 while the returned value can be negative.
MATCH_FUNC(0x40A3E0)
int C_vt61D324::Countdown_40A3E0()
{
    int v = --field_88;
    if (field_88 < 0) field_88 = 0;
    return v;
}

MATCH_FUNC(0x40A400)
int C_vt61D324::Get_40A400()
{
    return this->field_a0;
}

MATCH_FUNC(0x40A410)
void C_vt61D324::Inc_40A410()
{
    ++field_a0;
}

MATCH_FUNC(0x40A420)
void C_vt61D324::SetInt_40A420(int v)
{
    this->field_a0 = v;
}

MATCH_FUNC(0x40A430)
int C_vt61D324::Get_40A430()
{
    return this->field_a4;
}

MATCH_FUNC(0x40A440)
void C_vt61D324::SetInt_40A440(int v)
{
    this->field_a4 = v;
}

MATCH_FUNC(0x40A450)
void C_vt61D324::SetInt_40A450(int v)
{
    this->field_a8 = v;
}

MATCH_FUNC(0x40A460)
unsigned char C_vt61D324::Get_40A460()
{
    return this->field_ac;
}

MATCH_FUNC(0x40A470)
void C_vt61D324::SetByte_40A470(unsigned char v)
{
    this->field_ac = v;
}
