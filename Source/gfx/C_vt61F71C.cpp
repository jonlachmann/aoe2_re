#include "C_vt61F71C.hpp"

extern void __cdecl sub_5F90B0(void* p);
class Td44c7f0 {
public:
    void Other_44c7f0();
};
MATCH_FUNC(0x44C7D0)
C_vt61F71C* C_vt61F71C::D_44C7D0(int flags)
{
    ((Td44c7f0*)this)->Other_44c7f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x44C790 — constructor: screen base 0x4B0F30(name), clear +0x800..+0x810,
// then the 0x61F71C vtable word.
class B44C790_4B0F30 {
public:
    B44C790_4B0F30(char* name);   // 0x4B0F30
    ~B44C790_4B0F30();            // 0x4B11A0
    char pad_00[0x800];
};
class C_vt61F71C_44C790 : public B44C790_4B0F30 {
public:
    char field_800;
    int field_804;
    int buttons_808[3];
    C_vt61F71C_44C790(char* name);
};
MATCH_FUNC(0x44C790)
C_vt61F71C_44C790::C_vt61F71C_44C790(char* name)
    : B44C790_4B0F30(name)
{
    field_800 = 0;
    field_804 = 0;
    *(int*)this = 0x61f71c;
    for (int i = 0; i < 3; i++)
        buttons_808[i] = 0;
}

// 0x44C7F0 — destructor body: delete the +0x804 child and the three
// buttons, then the screen base dtor 0x4B11A0.
class T44C7F0Child {
public:
    virtual ~T44C7F0Child();
};
class B44C7F0_4B11A0 {
public:
    virtual void vslot_00();
    ~B44C7F0_4B11A0();            // 0x4B11A0
    char pad_04[0x804 - 4];
};
class C_vt61F71C_44C7F0 : public B44C7F0_4B11A0 {
public:
    T44C7F0Child* field_804;
    T44C7F0Child* buttons_808[3];
    virtual void vslot_00();
    ~C_vt61F71C_44C7F0();
};
MATCH_FUNC(0x44C7F0)
C_vt61F71C_44C7F0::~C_vt61F71C_44C7F0()
{
    delete field_804;
    for (int i = 0; i < 3; i++)
        delete buttons_808[i];
}
#endif

// 0x44CB40 — child notify: a button click (code 1) reports its index to
// the parent; everything else goes to the panel_ez handler 0x4A6360.
MATCH_FUNC(0x44CB40)
int C_vt61F71C::M_44CB40(void* who, int code, int a3, int a4)
{
    if (field_40 && code == 1) {
        if (who == buttons_808[0]) {
            field_40->slot_49((C_vt621F6C*)this, 0, 0, 0);
            return 1;
        }
        if (who == buttons_808[1]) {
            field_40->slot_49((C_vt621F6C*)this, 1, 0, 0);
            return 1;
        }
        if (who == buttons_808[2]) {
            field_40->slot_49((C_vt621F6C*)this, 2, 0, 0);
            return 1;
        }
    }
    return M_4A6360(who, code, a3, a4);
}
