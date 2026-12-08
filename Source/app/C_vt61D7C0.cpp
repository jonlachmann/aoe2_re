#include "C_vt61D7C0.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td411c00 {
public:
    void Other_411c00();
};
class Sd411BB0 {
public:
    Sd411BB0* D_411BB0(int flags);
};
MATCH_FUNC(0x411B70)
C_vt61D7C0* C_vt61D7C0::Init_411B70(int a1, int a2)
{
    this->Init_411450((char*)0x64d480, 0x3f2, a2, a1);
    this->field_f0 = 0;
    this->vtbl_00 = (void*)0x61d7c0;
    return this;
}

MATCH_FUNC(0x411BB0)
Sd411BB0* Sd411BB0::D_411BB0(int flags)
{
    ((Td411c00*)this)->Other_411c00();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x411BD0 — second Trade AI init: player in the first argument, the
// base's unused fourth argument passed as 0 (second argument unused).
MATCH_FUNC(0x411BD0)
C_vt61D7C0* C_vt61D7C0::Init_411BD0(int player, int unused)
{
    this->Init_411450((char*)0x64d480, 0x3f2, player, 0);
    this->field_f0 = 0;
    this->vtbl_00 = (void*)0x61d7c0;
    return this;
}

// 0x411C00 — derived teardown: install the Trade AI vtable, clear +0xF0,
// tail into the base teardown 0x4114F0.
MATCH_FUNC(0x411C00)
void C_vt61D7C0::Dtor_411C00()
{
    vtbl_00 = (void*)0x61d7c0;
    field_f0 = 0;
    Dtor_4114F0();
}

MATCH_FUNC(0x411C20)
int C_vt61D7C0::M_411C20(int unused)
{
    (void)unused;
    return 1;
}

MATCH_FUNC(0x411C30)
int __cdecl C_vt61D7C0::Classify_411C30(int id, int kind)
{
    switch (kind)
    {
    case 3: case 27: case 39: case 49: case 51: case 52: case 54:
        return 0;
    case 6: case 12: case 24: case 35: case 45: case 47: case 50: case 56: case 57:
        return 1;
    case 28: case 46:
        return 2;
    case 0: case 23: case 26: case 36: case 44:
        if (id == 7 || id == 6)
            return 4;
        return 3;
    case 13: case 55:
        if (id == 0x23 || id == 0x1a6 || id == 0x224)
            return 5;
        return 6;
    case 4: case 19: case 58: case 59:
        return 7;
    case 17: case 18: case 43:
        return 8;
    case 22: case 53:
        return 9;
    case 20:
        return 10;
    case 2: case 21:
        return 11;
    default:
        return -1;
    }
}
