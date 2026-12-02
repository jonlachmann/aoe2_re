#include "C_vt61DE70.hpp"
#include "C_vt61DEB8.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td41ada0 {
public:
    void Other_41ada0();
};
class Sd41AD00 {
public:
    Sd41AD00* D_41AD00(int flags);
};
MATCH_FUNC(0x41AD00)
Sd41AD00* Sd41AD00::D_41AD00(int flags)
{
    ((Td41ada0*)this)->Other_41ada0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x41ADA0)
void C_vt61DE70::Init_41ADA0()
{
    *(int*)((char*)this) = 0x61de70;
    *(int*)((char*)this + 4) = 0;
}

MATCH_FUNC(0x41ADB0)
void C_vt61DE70::M_41ADB0(int a, int b)
{
    int* f = (int*)this;
    f[0x0c / 4] = a;
    f[0x10 / 4] = b;
}

MATCH_FUNC(0x41AE50)
void C_vt61DE70::Draw_41AE50(short facing, int x, int y, int a4, int a5,
                             int a6, int a7, C_vt61DEB8_View* view)
{
    if (field_16) {
        if (view && view->own_0c->id_9c == view->own_0c->plr_8c->id_94 && field_04)
            ((C_vt61DEB8_Drawer*)field_04)->Draw_525D20(facing, (short)field_14,
                field_0C + x, field_10 + y, a4, a5, a6, a7, 0);
    } else if (field_04)
        ((C_vt61DEB8_Drawer*)field_04)->Draw_525D20(facing, (short)field_14,
            field_0C + x, field_10 + y, a4, a5, a6, a7, 0);
}

MATCH_FUNC(0x41AF50)
void C_vt61DE70::Set_41AF50(unsigned short v)
{
    *(unsigned short*)((char*)this + 0x14) = v;
}

MATCH_FUNC(0x41AF60)
void C_vt61DE70::Shadow_41AF60(short facing, C_vt61DEB8_View* view)
{
    if (field_04)
        ((C_vt61DEB8_Drawer*)field_04)->Shadow_525880(0, 1, facing, view, 0, 0);
}

MATCH_FUNC(0x41AF90)
bool C_vt61DE70::M_41AF90(int unused)
{
    (void)unused;
    return true;
}

MATCH_FUNC(0x41B5F0)
unsigned short C_vt61DE70::Get_41B5F0()
{
    return *(unsigned short*)((char*)this + 0x14);
}
