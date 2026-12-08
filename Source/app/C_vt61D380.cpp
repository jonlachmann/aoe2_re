#include "C_vt61D380.hpp"
#include "C_vt61D320.hpp"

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

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td40b5e0 {
public:
    void Other_40b5e0();
};
class Sd40B520 {
public:
    Sd40B520* D_40B520(int flags);
};
MATCH_FUNC(0x40B520)
Sd40B520* Sd40B520::D_40B520(int flags)
{
    ((Td40b5e0*)this)->Other_40b5e0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x40B540)
C_vt61D380* C_vt61D380::Init_40B540(float x, float y, float z, int a4, int a5, int a6, int a7, char* name)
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

// 0x40B5A0 — copy constructor: base copy 0x40A040, unlinked, +0x74..+0x7C
// copied, vtable 0x61D380.
class T40B5A0 { public: void Copy_40A040(C_vt61D380* src); };
MATCH_FUNC(0x40B5A0)
C_vt61D380* C_vt61D380::Copy_40B5A0(C_vt61D380* src)
{
    ((T40B5A0*)this)->Copy_40A040(src);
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
    *(void**)((char*)this + 0x6c) = 0;
    *(void**)((char*)this + 0x70) = 0;
    ((C_vt61D320*)this)->SetVt_40A0C0();
}

// 0x40B630..0x40B6A0 — accessors of the +0x74/+0x78/+0x7C fields (+0x7C is a
// counter, 0x40B680 decrements it clamped at 0).
MATCH_FUNC(0x40B630)
int C_vt61D380::Get_40B630()
{
    return *(int*)((char*)this + 0x78);
}

MATCH_FUNC(0x40B640)
int C_vt61D380::Get_40B640()
{
    return *(int*)((char*)this + 0x7c);
}

MATCH_FUNC(0x40B650)
void C_vt61D380::SetInt_40B650(int v)
{
    *(int*)((char*)this + 0x74) = v;
}

MATCH_FUNC(0x40B660)
void C_vt61D380::SetInt_40B660(int v)
{
    *(int*)((char*)this + 0x78) = v;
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
    *(int*)((char*)this + 0x7c) = v;
}
