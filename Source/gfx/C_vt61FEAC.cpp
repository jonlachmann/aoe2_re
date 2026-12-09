#include "C_vt61FEAC.hpp"

extern void __cdecl sub_5F90B0(void* p);

#ifndef MATCHED_NATIVE
// 0x44EE00 — constructor: screen base 0x4B0F30("Send Quick Message
// Dialog"), mode a2 at +0x808, then the dialog frame (0x4B0FA0, 540x35),
// the label (0x4A4570, string 0x2668 / 0x266D by mode) and the message edit
// box (0x4A4CE0), focused (0x4A1DD0).
// WIP: one register rotation in the label call (orig label id in eax, slot
// address in ecx; ours ecx/edx); &&-chain, early returns, ternary forms same.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
class S44EE00Area { public: int Get_460650(); int M_4A3D20(int v); int M_4A3D30(int v); };
extern int g_66BDAC;
class B44EE00_4B0F30 {
public:
    B44EE00_4B0F30(char* name);   // 0x4B0F30
    ~B44EE00_4B0F30();            // 0x4B11A0
    int Setup_4B0FA0(int a1, S44EE00Area* area, int w, int h, int a5);
    int AddLabel_4A4570(void* owner, void* slot, int str, int x, int y, int w, int h,
                        int a8, int a9, int a10, int a11);
    int AddEdit_4A4CE0(void* owner, void* slot, void* font, int a4, int a5, int x, int y,
                       int w, int h, int a10, int a11, int a12, int a13);
    void Focus_4A1DD0(void* p);
    char pad_00[0x800];
};
class C_vt61FEAC_44EE00 : public B44EE00_4B0F30 {
public:
    void* edit_800;
    void* label_804;
    int mode_808;
    C_vt61FEAC_44EE00(S44EE00Area* area, int mode);
};
WIP_FUNC(0x44EE00)
C_vt61FEAC_44EE00::C_vt61FEAC_44EE00(S44EE00Area* area, int mode)
    : B44EE00_4B0F30("Send Quick Message Dialog"), mode_808(mode)
{
    *(int*)this = 0x61feac;
    if (!Setup_4B0FA0(area->Get_460650(), area, 0x21c, 0x23, area->M_4A3D20(area->M_4A3D30(1))))
        return;
    if (!AddLabel_4A4570(this, &label_804, mode_808 ? 0x266d : 0x2668, 5, 5, 0x78, 0x19, 4, 1, 1, 0))
        return;
    if (!AddEdit_4A4CE0(this, &edit_800, (void*)0x662be0, 0x41, 0, 0x82, 5, 0x195, 0x19, 0xb, 1,
                        g_66BDAC, 1))
        return;
    Focus_4A1DD0(edit_800);
}
#endif

class Td44ef20 {
public:
    void Other_44ef20();
};
MATCH_FUNC(0x44EF00)
C_vt61FEAC* C_vt61FEAC::D_44EF00(int flags)
{
    ((Td44ef20*)this)->Other_44ef20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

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
