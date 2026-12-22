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

#ifndef MATCHED_NATIVE
// 0x40A480 — "Build AI" module constructor (vtable 0x61D328, id 0x3E9): AI
// module base 0x411450, an empty build list (sentinel node at +0xF0, ctor
// 0x40A190) and four names ("" and three "None").
#include <string.h>
#include "matched_mem.h"
#endif

// 0x40A5E0 — "Build AI" module load ctor (a1, fd): AI module base 0x411450,
// empty build list, then read the next id, the four names, +0x5AC, the
// entry count (from 11.02; else the next id) and each entry: name and 22
// fields, a byte, and +0xB0 (from 10.87). Only entries whose Get_40A330 value
// is 0 are rebuilt (new 0x40A220 node + setters) and linked at the tail.
#ifndef MATCHED_NATIVE
extern float g_6611fc;
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
#endif

// 0x40AAA0 — "Build AI" module destructor: vtable 0x61D328, delete the build
// list nodes (0x40B440), then the members: the +0x5B0 block (inline free),
// the +0xF0 sentinel (0x40A2F0) and the AI module base (0x4114F0).

// 0x40AB40 — save: next id, the four names, +0x5AC, then the build list
// (count, and per entry its name and every field through its getters).
#ifndef MATCHED_NATIVE
#include "C_vt61D324.hpp"
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write
#endif

// 0x40B060 — log the plan name and every build-list entry (two formats by
// its +0x84 flag).
#ifndef MATCHED_NATIVE
#include "C_vt61D324.hpp"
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
extern "C" char* __cdecl sub_5FCB40(char* dst, const char* src, int n);   // strncpy
#endif

// Build list (+0xF0 sentinel node; next +0x15C, prev +0x160) helpers.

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
