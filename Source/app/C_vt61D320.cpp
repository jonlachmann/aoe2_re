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

// 0x40A040 — copy constructor.
MATCH_FUNC(0x40A040)
C_vt61D320* C_vt61D320::Copy_40A040(C_vt61D320* src)
{
    this->field_04 = src->field_04;
    this->field_08 = src->field_08;
    this->field_0c = src->field_0c;
    this->field_50 = src->field_50;
    this->field_54 = src->field_54;
    this->field_58 = src->field_58;
    this->field_5c = src->field_5c;
    this->field_60 = src->field_60;
    this->field_64 = src->field_64;
    this->field_68 = src->field_68;
    this->vtbl_00 = (void*)0x61d320;
    strcpy(this->name_10, src->name_10);
    return this;
}

MATCH_FUNC(0x40A0C0)
void C_vt61D320::SetVt_40A0C0()
{
    *(int*)((char*)this + 0x0) = 0x61d320;
}

// 0x40A0D0..0x40A180 — accessors: the +0x10 name, the +0x50..+0x64 floats
// (read as floats, the +0x50/+0x54/+0x58 setters store ints) and +0x68.
MATCH_FUNC(0x40A0D0)
char* C_vt61D320::Name_40A0D0()
{
    return (char*)this + 0x10;
}

MATCH_FUNC(0x40A0E0)
float C_vt61D320::Get_40A0E0()
{
    return *(float*)((char*)this + 0x50);
}

MATCH_FUNC(0x40A0F0)
float C_vt61D320::Get_40A0F0()
{
    return *(float*)((char*)this + 0x54);
}

MATCH_FUNC(0x40A100)
float C_vt61D320::Get_40A100()
{
    return *(float*)((char*)this + 0x58);
}

MATCH_FUNC(0x40A110)
float C_vt61D320::Get_40A110()
{
    return *(float*)((char*)this + 0x5c);
}

MATCH_FUNC(0x40A120)
float C_vt61D320::Get_40A120()
{
    return *(float*)((char*)this + 0x60);
}

MATCH_FUNC(0x40A130)
float C_vt61D320::Get_40A130()
{
    return *(float*)((char*)this + 0x64);
}

MATCH_FUNC(0x40A140)
int C_vt61D320::Get_40A140()
{
    return *(int*)((char*)this + 0x68);
}

MATCH_FUNC(0x40A150)
void C_vt61D320::SetInt_40A150(int v)
{
    *(int*)((char*)this + 0x50) = v;
}

MATCH_FUNC(0x40A160)
void C_vt61D320::SetInt_40A160(int v)
{
    *(int*)((char*)this + 0x54) = v;
}

MATCH_FUNC(0x40A170)
void C_vt61D320::SetInt_40A170(int v)
{
    *(int*)((char*)this + 0x58) = v;
}

MATCH_FUNC(0x40A180)
void C_vt61D320::SetInt_40A180(int v)
{
    *(int*)((char*)this + 0x68) = v;
}
