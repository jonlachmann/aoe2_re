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

MATCH_FUNC(0x40B5E0)
void C_vt61D380::Init_40B5E0()
{
    *(int*)((char*)this) = 0x61d380;
    *(void**)((char*)this + 0x6c) = 0;
    *(void**)((char*)this + 0x70) = 0;
    ((C_vt61D320*)this)->SetVt_40A0C0();
}
