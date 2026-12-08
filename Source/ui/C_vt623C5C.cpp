// C_vt623C5C — bodies; the class lives in the authoritative C_vt623C5C.hpp.
#include "C_vt623C5C.hpp"
#include "sim/C_vt62C1E0.hpp"     // g_6645c4 and its inherited M_41F840

// The player object returned by g_6645c4->M_41F840 is C_vt61E8A0; only this
// member is needed here (the full class lives in game/C_vt61E8A0.cpp).
class T4AD800Player {
public:
    void ClearSel_4AD800();
};

extern void __cdecl sub_5F90B0(void* p);
class Td4ccaf0 {
public:
    void Other_4ccaf0();
};
class Sd4CCAD0 {
public:
    Sd4CCAD0* D_4CCAD0(int flags);
};
MATCH_FUNC(0x4CCAD0)
Sd4CCAD0* Sd4CCAD0::D_4CCAD0(int flags)
{
    ((Td4ccaf0*)this)->Other_4ccaf0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4CD0F0 — message dispatch: a1==1/18 clears the current player selection,
// a1==2/3 pass -1,-1,-1,-1 to the +0xFC view (the byte-index switch table maps
// 3 to the same view arm); then a2 selects one of the six +0x104..+0x118
// controls (2/3 share the selection-clear tail, others return). The first
// switch needs four non-empty arms to make VC6 pick a jump table; separate
// 1/18 and 2/3 arms collapse to the same two targets.
MATCH_FUNC(0x4CD0F0)
void C_vt623C5C::M_4CD0F0(int a1, int a2)
{
    switch (a1)
    {
    case 1:
        ((T4AD800Player*)g_6645c4->M_41F840())->ClearSel_4AD800();
        break;
    case 18:
        ((T4AD800Player*)g_6645c4->M_41F840())->ClearSel_4AD800();
        break;
    case 2:
        view_fc->M_5D40F0(-1, -1, -1, -1);
        break;
    case 3:
        view_fc->M_5D40F0(-1, -1, -1, -1);
        break;
    default:
        break;
    }
    switch (a2)
    {
    case 1:
        obj_108->M_4AF870();
        return;
    case 18:
        obj_110->M_4AF870();
        return;
    case 14:
        obj_10c->M_4AF870();
        return;
    case 20:
        obj_114->M_4AF870();
        return;
    case 2:
        obj_114->M_4AF870();
        break;
    case 3:
        obj_118->M_4AF870();
        break;
    default:
        obj_104->M_4AF870();
        return;
    }
    ((T4AD800Player*)g_6645c4->M_41F840())->ClearSel_4AD800();
}
