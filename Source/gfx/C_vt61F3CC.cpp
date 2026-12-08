#include "C_vt61F3CC.hpp"

#ifndef MATCHED_NATIVE
// 0x44B980 — constructor: screen base 0x4B0F30(name), +0x814 = 0xFFFF, the
// child pointers and +0x818 cleared, then the 0x61F3CC vtable word.
class B44B980_4B0F30 {
public:
    B44B980_4B0F30(char* name);   // 0x4B0F30
    ~B44B980_4B0F30();            // 0x4B11A0
    char pad_00[0x800];
};
class C_vt61F3CC_44B980 : public B44B980_4B0F30 {
public:
    int field_800, field_804, field_808, field_80c, field_810;
    unsigned short field_814;
    int field_818;
    C_vt61F3CC_44B980(char* name);
};
MATCH_FUNC(0x44B980)
C_vt61F3CC_44B980::C_vt61F3CC_44B980(char* name)
    : B44B980_4B0F30(name)
{
    field_814 = 0xffff;
    field_800 = 0;
    field_804 = 0;
    field_808 = 0;
    field_80c = 0;
    field_810 = 0;
    field_818 = 0;
    *(int*)this = 0x61f3cc;
}
#endif

MATCH_FUNC(0x44B9D0)
unsigned short C_vt61F3CC::Get_44B9D0()
{
    return *(unsigned short*)((char*)this + 0x814);
}

MATCH_FUNC(0x44B9E0)
int C_vt61F3CC::Get_44B9E0()
{
    return *(int*)((char*)this + 0x818);
}

extern void __cdecl sub_5F90B0(void* p);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td44ba10 {
public:
    void Other_44ba10();
};
class Sd44B9F0 {
public:
    Sd44B9F0* D_44B9F0(int flags);
};
MATCH_FUNC(0x44B9F0)
Sd44B9F0* Sd44B9F0::D_44B9F0(int flags)
{
    ((Td44ba10*)this)->Other_44ba10();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x44BA10 — destructor body: delete the five child panels, then the screen
// base dtor 0x4B11A0.
class T44BA10Child {
public:
    virtual ~T44BA10Child();
};
class B44BA10_4B11A0 {
public:
    virtual void vslot_00();
    ~B44BA10_4B11A0();            // 0x4B11A0
    char pad_04[0x800 - 4];
};
class C_vt61F3CC_44BA10 : public B44BA10_4B11A0 {
public:
    T44BA10Child* field_800;
    T44BA10Child* field_804;
    T44BA10Child* field_808;
    T44BA10Child* field_80c;
    T44BA10Child* field_810;
    virtual void vslot_00();
    ~C_vt61F3CC_44BA10();
};
MATCH_FUNC(0x44BA10)
C_vt61F3CC_44BA10::~C_vt61F3CC_44BA10()
{
    delete field_800;
    delete field_804;
    delete field_808;
    delete field_80c;
    delete field_810;
}
#endif

// 0x44BC70 — child notify: ok (+0x80C, code 1) or a list pick (+0x804, code
// 3) stores the entry and reports 1 to the parent, cancel (+0x810, code 1)
// reports 2; everything else goes to the panel_ez handler 0x4A6360.
MATCH_FUNC(0x44BC70)
int C_vt61F3CC::M_44BC70(void* who, int code, int a3, int a4)
{
    if (who) {
        if (who == field_80c) {
            if (code == 1) {
                field_814 = field_804->M_4BCE60();
                field_818 = field_804->M_4BCE80();
                if (field_40)
                    field_40->slot_49((C_vt621F6C*)this, 1, 0, 0);
                return 1;
            }
        } else if (who == field_810) {
            if (code == 1) {
                if (field_40)
                    field_40->slot_49((C_vt621F6C*)this, 2, 0, 0);
                return 1;
            }
        } else if (who == field_804 && code == 3) {
            field_814 = field_804->M_4BCE60();
            field_818 = field_804->M_4BCE80();
            if (field_40)
                field_40->slot_49((C_vt621F6C*)this, 1, 0, 0);
            return 1;
        }
    }
    return M_4A6360(who, code, a3, a4);
}
