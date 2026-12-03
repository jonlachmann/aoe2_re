#include "C_vt61D324.hpp"
#include "C_vt61D320.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td40a2f0 {
public:
    void Other_40a2f0();
};
class Sd40A200 {
public:
    Sd40A200* D_40A200(int flags);
};
MATCH_FUNC(0x40A200)
Sd40A200* Sd40A200::D_40A200(int flags)
{
    ((Td40a2f0*)this)->Other_40a2f0();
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
