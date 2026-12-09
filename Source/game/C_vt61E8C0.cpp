// C_vt61E8C0 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_vt61E8C0.hpp"
#include "matched_mem.h"
#include "game/T440B30.hpp"

// 0x43E740 — base-constructor call, own 0x61E8C0 vtable, then zero the nine
// +0x10D4..+0x10F8 state slots.
class T440A90 {
public:
    void Other_440A90();
};

MATCH_FUNC(0x43E740)
C_vt61E8C0* C_vt61E8C0::M_43E740()
{
    ((T440A90*)this)->Other_440A90();
    *(void**)this = (void*)0x61E8C0;
    field_10d4 = 0;
    field_10d8 = 0;
    field_10dc = 0;
    field_10e0 = 0;
    field_10e4 = 0;
    field_10e8 = 0;
    field_10ec = 0;
    field_10f4 = 0;
    field_10f8 = 0;
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td43e7b0 {
public:
    void Other_43e7b0();
};
MATCH_FUNC(0x43E790)
C_vt61E8C0* C_vt61E8C0::D_43E790(int flags)
{
    ((Td43e7b0*)this)->Other_43e7b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x43E7B0)
void C_vt61E8C0::M_43E7B0()
{
    *(void**)this = (void*)0x61E8C0;
    ((T440B30*)this)->Other_440B30();
}
