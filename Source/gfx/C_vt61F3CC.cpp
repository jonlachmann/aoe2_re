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
MATCH_FUNC(0x44B9F0)
C_vt61F3CC* C_vt61F3CC::D_44B9F0(int flags)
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

// 0x44BAB0 — setup: the dialog frame (0x4B0FA0), an optional title text
// (+0x800), the list (+0x804, font 11) with its scroll bar (+0x808), the
// list colours, the preselected entry (also kept in +0x814), then the ok
// (+0x80C) and cancel (+0x810, Esc) buttons; focus the list.
MATCH_FUNC(0x44BAB0)
int C_vt61F3CC::Setup_44BAB0(C_vt621F6C* parent, char* pic, int pal, int w, int h, int tx, int ty,
                             int tw, int th, char* title, int lx, int ly, int lw, int lh, int ca,
                             int cb, short sel, int okx, int cancelx, int by, int bw, int bh)
{
    if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, w, h, pic, pal, 1))
        return 0;
    if (title && *title) {
        if (!slot_74((int)this, (int)&field_800, (int)title, tx, ty, tw, th, 4, 1, 1, 1))
            return 0;
    }
    if (!MakeList_138(this, &list_804, lx, ly, lw, lh, 0xb))
        return 0;
    if (!MakeScrollBar_140(&field_808, list_804, 0x14))
        return 0;
    if (ca)
        list_804->SetTextArray_F4(ca, cb);
    picked_814 = sel;
    list_804->MoveSelection_4B60B0(1, sel, 1);
    if (!slot_65(this, &ok_80c, 0xfa1, 0, okx, by, bw, bh, 0, 0, 0))
        return 0;
    if (!slot_65(this, &cancel_810, 0xfa2, 0, cancelx, by, bw, bh, 0, 0, 0))
        return 0;
    C_pnl_btn* cancel = cancel_810;
    cancel->hotkey_2a8 = 0x1b;
    cancel->hotkeyShift_2ac = 0;
    cancel->hotkeyCtrl_2b0 = 0;
    cancel->hotkeyAlt_2b4 = 0;
    SetCurrChild_4A1DD0(list_804);
    return 1;
}

// 0x44BC70 — child notify: ok (+0x80C, code 1) or a list pick (+0x804, code
// 3) stores the entry and reports 1 to the parent, cancel (+0x810, code 1)
// reports 2; everything else goes to the panel_ez handler 0x4A6360.
MATCH_FUNC(0x44BC70)
int C_vt61F3CC::Notify_44BC70(void* who, int code, int a3, int a4)
{
    if (who) {
        if (who == ok_80c) {
            if (code == 1) {
                picked_814 = list_804->GetCurLine_4BCE60();
                picked_data_818 = list_804->GetCurLineValueThunk_4BCE80();
                if (parent_40)
                    parent_40->Notify_C4((C_vt621F6C*)this, 1, 0, 0);
                return 1;
            }
        } else if (who == cancel_810) {
            if (code == 1) {
                if (parent_40)
                    parent_40->Notify_C4((C_vt621F6C*)this, 2, 0, 0);
                return 1;
            }
        } else if (who == list_804 && code == 3) {
            picked_814 = list_804->GetCurLine_4BCE60();
            picked_data_818 = list_804->GetCurLineValueThunk_4BCE80();
            if (parent_40)
                parent_40->Notify_C4((C_vt621F6C*)this, 1, 0, 0);
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
