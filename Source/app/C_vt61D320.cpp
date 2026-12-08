#include "C_vt61D320.hpp"
#include <string.h>

// 0x409F50 — default constructor: ids -1, point/ints zero, empty name.
extern char g_662be0[];
MATCH_FUNC(0x409F50)
C_vt61D320* C_vt61D320::Init_409F50()
{
    this->field_04 = -1;
    this->field_08 = -1;
    this->field_0c = -1;
    this->field_50 = 0;
    this->field_54 = 0;
    this->field_58 = 0;
    this->field_5c = 0;
    this->field_60 = 0;
    this->field_64 = 0;
    this->field_68 = 0;
    this->vtbl_00 = (void*)0x61d320;
    strcpy(this->name_10, g_662be0);
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td40a0c0 {
public:
    void Other_40a0c0();
};
class Sd409FB0 {
public:
    Sd409FB0* D_409FB0(int flags);
};
MATCH_FUNC(0x409FB0)
Sd409FB0* Sd409FB0::D_409FB0(int flags)
{
    ((Td40a0c0*)this)->Other_40a0c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

extern "C" void __cdecl sub_5FCB40(char* dst, char* src, int n);   // strncpy
MATCH_FUNC(0x409FD0)
C_vt61D320* C_vt61D320::Init_409FD0(int a1, int a2, int a3, char* name, float x, float y,
                                    float z, int a8, int a9, int a10)
{
    this->field_04 = a1;
    this->field_08 = a2;
    this->field_0c = a3;
    this->field_50 = x;
    this->field_54 = y;
    this->field_58 = z;
    this->field_5c = a8;
    this->field_60 = a9;
    this->field_64 = a10;
    this->field_68 = 0;
    this->vtbl_00 = (void*)0x61d320;
    sub_5FCB40(this->name_10, name, 0x3f);
    return this;
}

MATCH_FUNC(0x40A0C0)
void C_vt61D320::SetVt_40A0C0()
{
    *(int*)((char*)this + 0x0) = 0x61d320;
}
