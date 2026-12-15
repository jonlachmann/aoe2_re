#include "C_vt61D324.hpp"
#include "C_vt61D320.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);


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
                                    int a8, int a9, int a10, int a11, int a12, int a13, int a14)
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
    *(void**)((char*)this + 0x6c) = 0;
    *(void**)((char*)this + 0x70) = 0;
    ((C_vt61D320*)this)->SetVt_40A0C0();
}

// 0x40A310..0x40A470 — field accessors: +0x74, +0x80..+0x90, the +0x94/+0x98
// pair, +0xA0..+0xAC and the +0x88 / +0xA0 counters (getters 0x40A320..
// 0x40A460 merged in from the former app/S40GetBulk.cpp).
MATCH_FUNC(0x40A310)
int C_vt61D324::Get_40A310()
{
    return *(int*)((char*)this + 0x74);
}

MATCH_FUNC(0x40A320)
int C_vt61D324::Get_40A320()
{
    return *(int*)((char*)this + 0x80);
}

MATCH_FUNC(0x40A330)
int C_vt61D324::Get_40A330()
{
    return *(int*)((char*)this + 0x84);
}

MATCH_FUNC(0x40A340)
int C_vt61D324::Get_40A340()
{
    return *(int*)((char*)this + 0x88);
}

MATCH_FUNC(0x40A350)
int C_vt61D324::Get_40A350()
{
    return *(int*)((char*)this + 0x8c);
}

MATCH_FUNC(0x40A360)
int C_vt61D324::Get_40A360()
{
    return *(int*)((char*)this + 0x90);
}

MATCH_FUNC(0x40A370)
int C_vt61D324::Get_40A370(int a1)
{
    if (a1 < 1 || a1 > 2)
        return -1;
    return (&this->field_90)[a1];
}

MATCH_FUNC(0x40A3A0)
void C_vt61D324::SetInt_40A3A0(int v)
{
    *(int*)((char*)this + 0x80) = v;
}

MATCH_FUNC(0x40A3B0)
void C_vt61D324::SetInt_40A3B0(int v)
{
    *(int*)((char*)this + 0x84) = v;
}

MATCH_FUNC(0x40A3C0)
void C_vt61D324::SetInt_40A3C0(int v)
{
    *(int*)((char*)this + 0x88) = v;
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
    return *(int*)((char*)this + 0xa0);
}

MATCH_FUNC(0x40A410)
void C_vt61D324::Inc_40A410()
{
    ++field_a0;
}

MATCH_FUNC(0x40A420)
void C_vt61D324::SetInt_40A420(int v)
{
    *(int*)((char*)this + 0xa0) = v;
}

MATCH_FUNC(0x40A430)
int C_vt61D324::Get_40A430()
{
    return *(int*)((char*)this + 0xa4);
}

MATCH_FUNC(0x40A440)
void C_vt61D324::SetInt_40A440(int v)
{
    *(int*)((char*)this + 0xa4) = v;
}

MATCH_FUNC(0x40A450)
void C_vt61D324::SetInt_40A450(int v)
{
    *(int*)((char*)this + 0xa8) = v;
}

MATCH_FUNC(0x40A460)
unsigned char C_vt61D324::Get_40A460()
{
    return *(unsigned char*)((char*)this + 0xac);
}

MATCH_FUNC(0x40A470)
void C_vt61D324::SetByte_40A470(unsigned char v)
{
    *(unsigned char*)((char*)this + 0xac) = v;
}
