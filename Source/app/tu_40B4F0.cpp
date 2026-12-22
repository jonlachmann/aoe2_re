// tu_40B4F0.cpp: TU018 of the original link order (0x40B4F0-0x40B6B0), low confidence; name: placeholder.
// Classes: vt:0x61D380
// Assembled by Scripts/tu_move.py from Source/app/C_vt61D380.cpp, Source/app/obj_misc.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61D380.cpp
#include "C_vt61D380.hpp"
#include "C_vt61D320.hpp"

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// 0x40B5A0 — copy constructor: base copy 0x40A040, unlinked, +0x74..+0x7C
// copied, vtable 0x61D380.
#include "types/app/C_cluster_40A040.h"

// ---- from Source/app/obj_misc.cpp
// Small game-object leaves, owner class not yet identified (fields provisional).
#include "Function.hpp"
struct Obj {
    char pad_00[0x50];
    float x;          // 0x50
    float y;          // 0x54
    char pad_58[0x88 - 0x58];
    int countdown;    // 0x88
};


// 0x40B4F0 — default constructor: base 0x409F50, vtable 0x61D380, links zero.
MATCH_FUNC(0x40B4F0)
C_vt61D380* C_vt61D380::Init_40B4F0()
{
    this->Init_409F50();
    this->vtbl_00 = (void*)0x61d380;
    this->next_6c = 0;
    this->prev_70 = 0;
    this->field_74 = 0;
    this->field_78 = 0;
    this->field_7c = 0;
    return this;
}

MATCH_FUNC(0x40B520)
C_vt61D380* C_vt61D380::D_40B520(int flags)
{
    Init_40B5E0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x40B540)
C_vt61D380* C_vt61D380::Init_40B540(float x, float y, float z, float a4, float a5, float a6, int a7, char* name)
{
    this->Init_409FD0(a7, -1, -1, name, x, y, z, a4, a5, a6);
    this->vtbl_00 = (void*)0x61d380;
    this->next_6c = 0;
    this->prev_70 = 0;
    this->field_74 = 0;
    this->field_78 = 0;
    this->field_7c = 0;
    return this;
}

MATCH_FUNC(0x40B5A0)
C_vt61D380* C_vt61D380::Copy_40B5A0(C_vt61D380* src)
{
    this->Copy_40A040(src);
    this->next_6c = 0;
    this->prev_70 = 0;
    this->field_74 = src->field_74;
    this->field_78 = src->field_78;
    this->field_7c = src->field_7c;
    this->vtbl_00 = (void*)0x61d380;
    return this;
}

MATCH_FUNC(0x40B5E0)
void C_vt61D380::Init_40B5E0()
{
    *(int*)((char*)this) = 0x61d380;
    this->next_6c = 0;
    this->prev_70 = 0;
    SetVt_40A0C0();
}

// 0x40A3E0 (countdown on +0x88) is C_vt61D324::Countdown_40A3E0 in app/C_vt61D324.cpp.
// x87 equality: an unordered compare (NaN) counts as equal, as in the original.
MATCH_FUNC(0x40B600)
int SamePos_40B600(const Obj* a, const Obj* b)
{
    return a->x == b->x && a->y == b->y;
}

// 0x40B630..0x40B6A0 — accessors of the +0x74/+0x78/+0x7C fields (+0x7C is a
// counter, 0x40B680 decrements it clamped at 0).
MATCH_FUNC(0x40B630)
int C_vt61D380::Get_40B630()
{
    return this->field_78;
}

MATCH_FUNC(0x40B640)
int C_vt61D380::Get_40B640()
{
    return this->field_7c;
}

MATCH_FUNC(0x40B650)
void C_vt61D380::SetInt_40B650(int v)
{
    this->field_74 = v;
}

MATCH_FUNC(0x40B660)
void C_vt61D380::SetInt_40B660(int v)
{
    this->field_78 = v;
}

MATCH_FUNC(0x40B670)
void C_vt61D380::Inc_40B670()
{
    ++field_7c;
}

MATCH_FUNC(0x40B680)
void C_vt61D380::M_40B680()
{
    int* f = (int*)this;
    if (--f[0x7c / 4] < 0)
        f[0x7c / 4] = 0;
}

MATCH_FUNC(0x40B6A0)
void C_vt61D380::SetInt_40B6A0(int v)
{
    this->field_7c = v;
}
