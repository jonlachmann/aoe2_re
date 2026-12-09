// C_vt61F900 — vtable class 0x61F900: a panel_ez game screen (base dtor
// 0x4B11A0); children at +0x80C and +0x818..+0x820.
#include "Function.hpp"
#include "gfx/C_vt61F900.hpp"

extern void __cdecl sub_5F90B0(void* p);
class Td44cf00 {
public:
    void Other_44cf00();
};
MATCH_FUNC(0x44CEE0)
C_vt61F900* C_vt61F900::D_44CEE0(int flags)
{
    ((Td44cf00*)this)->Other_44cf00();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x44CF00 — destructor body: delete (and clear) the children, clear
// +0x808, then the screen base dtor 0x4B11A0. +0x80C is released twice, as
// in the original.
class T44CF00Child {
public:
    virtual ~T44CF00Child();
};
class B44CF00_4B11A0 {
public:
    virtual void vslot_00();
    ~B44CF00_4B11A0();            // 0x4B11A0
    char pad_04[0x808 - 4];
};
class C_vt61F900_44CF00 : public B44CF00_4B11A0 {
public:
    int field_808;
    T44CF00Child* field_80c;
    int field_810, field_814;
    T44CF00Child* field_818;
    T44CF00Child* field_81c;
    T44CF00Child* field_820;
    virtual void vslot_00();
    ~C_vt61F900_44CF00();
};
MATCH_FUNC(0x44CF00)
C_vt61F900_44CF00::~C_vt61F900_44CF00()
{
    if (field_80c) {
        delete field_80c;
        field_80c = 0;
    }
    if (field_820) {
        delete field_820;
        field_820 = 0;
    }
    if (field_80c) {
        delete field_80c;
        field_80c = 0;
    }
    if (field_818) {
        delete field_818;
        field_818 = 0;
    }
    if (field_81c) {
        delete field_81c;
        field_81c = 0;
    }
    field_808 = 0;
}
#endif
