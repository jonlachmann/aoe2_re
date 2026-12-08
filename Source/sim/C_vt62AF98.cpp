#include "C_vt62AF98.hpp"
#include "sim/C_vt62B5A0.hpp"


// 0x595A90 — construct via helper then install vtable 0x62AF98.
extern char g_vt_62AF98;
class Tc462500 {
public:
    void Other_462500(int a1);
};
class Sc595A90 {
public:
    Sc595A90* Init_595A90(int a1);
};
MATCH_FUNC(0x595A90)
Sc595A90* Sc595A90::Init_595A90(int a1)
{
    ((Tc462500*)this)->Other_462500(a1);
    *(void**)this = &g_vt_62AF98;
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// The tech table's effect applier (body 0x4629C0 in gfx/C_vt62094C.cpp).
class T62094CTechTreeView {
public:
    void Apply_4629C0(short id, C_vt62B5A0* p);
};

class Td595ad0 {
public:
    void Other_595ad0();
};
class Sd595AB0 {
public:
    Sd595AB0* D_595AB0(int flags);
};
MATCH_FUNC(0x595AB0)
Sd595AB0* Sd595AB0::D_595AB0(int flags)
{
    ((Td595ad0*)this)->Other_595ad0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x595AD0)
void C_vt62AF98::M_595AD0()
{
    ((T462850*)this)->Init_462850();
}

// 0x595AE0 — apply every type-0x66 effect (non -1 ftol value) of tech id
// through the player's tech toggle, then run Apply_4629C0 for that tech.
MATCH_FUNC(0x595AE0)
void C_vt62AF98::M_595AE0(short id, C_vt62B5A0* p)
{
    if (id >= count_08 || id < 0)
        return;
    T595AE0Tech* t = &techs_04[id];
    if (!t)
        return;
    for (int i = 0; i < t->effect_count_24; i++)
    {
        T595AE0Effect* e = &t->effects_28[i];
        if (e->type_00 == 0x66)
        {
            int v = (int)e->v_08;
            if (v != -1)
                p->Tech_59FAD0(v, 0);
        }
    }
    ((T62094CTechTreeView*)this)->Apply_4629C0(id, p);
}
