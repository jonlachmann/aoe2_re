#include "C_vt61FEAC.hpp"

#ifndef MATCHED_NATIVE
// 0x44EF20 — destructor body: delete the two children, then the screen base
// dtor 0x4B11A0.
class T44EF20Child {
public:
    virtual ~T44EF20Child();
};
class B44EF20_4B11A0 {
public:
    virtual void vslot_00();
    ~B44EF20_4B11A0();            // 0x4B11A0
    char pad_04[0x800 - 4];
};
class C_vt61FEAC_44EF20 : public B44EF20_4B11A0 {
public:
    T44EF20Child* ok_800;
    T44EF20Child* field_804;
    virtual void vslot_00();
    ~C_vt61FEAC_44EF20();
};
MATCH_FUNC(0x44EF20)
C_vt61FEAC_44EF20::~C_vt61FEAC_44EF20()
{
    delete ok_800;
    delete field_804;
}
#endif

// 0x44F170 — mouse handler: a press outside the dialog (slot +0xCC) acts as
// the ok button; otherwise the panel_ez handler 0x4A3370.
MATCH_FUNC(0x44F170)
int C_vt61FEAC::M_44F170(int a1, int x, int y, int a4, int a5)
{
    if (!slot_51(x, y)) {
        slot_49(ok_800, 1, 0, 0);
        return 1;
    }
    return M_4A3370(a1, x, y, a4, a5);
}
