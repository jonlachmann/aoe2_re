#include "vtable.h"
#include "ptrint.h"
#include "C_vt61F71C.hpp"
#include "crt/crt_callees.hpp"

class Td44c7f0 {
public:
    void Other_44c7f0();
};

// 0x44C790 — constructor: screen base 0x4B0F30(name), clear +0x800..+0x810,
// then the 0x61F71C vtable word.
class B44C790_4B0F30 {
public:
    B44C790_4B0F30(char* name);   // 0x4B0F30
    ~B44C790_4B0F30();            // 0x4B11A0
    PTRINT field_00;               // vtable, stored by the constructor
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
#include "ui/tdialog_panel_fields.inc"
};
class C_vt61F71C_44C790 : public B44C790_4B0F30 {
public:
#include "ui/dialog_name_list_fields.inc"
    C_vt61F71C_44C790(char* name);
};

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
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
#include "ui/tdialog_panel_fields.inc"
};
class C_vt61F71C_44C7F0 : public B44C7F0_4B11A0 {
public:
#include "ui/dialog_name_list_fields.inc"
    virtual void vslot_00();
    ~C_vt61F71C_44C7F0();
};

// 0x44C870 — setup: the dialog frame (0x4B0FA0), the parent's colours and
// font, the message text (+0x804) above the button row, then 1..3 buttons
// (mode +0x800: 0 ok, 1-3 two buttons, 4 three) spread evenly across the
// width, their captions, Esc on the last, the tab ring and focus.
#include "ui/S4AGetBulk.hpp"
#include "globals.hpp"


MATCH_FUNC(0x44C790)
C_vt61F71C_44C790::C_vt61F71C_44C790(char* name)
    : B44C790_4B0F30(name)
{
    button_set_800 = 0;
    text_804 = 0;
    SET_VTABLE(this, 61F71C);
    for (int i = 0; i < 3; i++)
        buttons_808[i] = 0;
}

MATCH_FUNC(0x44C7D0)
C_vt61F71C* C_vt61F71C::D_44C7D0(int flags)
{
    ((Td44c7f0*)this)->Other_44c7f0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x44C7F0)
C_vt61F71C_44C7F0::~C_vt61F71C_44C7F0()
{
    DTOR_VTABLE(this, 61F71C);
    VDELETE((T44C7F0Child*)text_804);
    for (int i = 0; i < 3; i++)
        VDELETE((T44C7F0Child*)buttons_808[i]);
}

MATCH_FUNC(0x44C870)
int C_vt61F71C::Setup_44C870(TPanel* parent, char* pic, int pal, int w, int h, char mode,
                             PTRINT text, int bw, int bh, int font)
{
    for (int k = 0; k < 3; k++)
        buttons_808[k] = 0;
    if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, w, h, pic, pal, 1))
        return 0;
    int c1, c2;
    ((TEasy_Panel*)parent_40)->Get_4A3CF0(&c1, &c2);
    Set_4A39C0(c1, c2);
    SetInt_4A39E0(((S4AGetBulk*)parent_40)->Get_4A3D10());
    button_set_800 = mode;
    if (!slot_74((PTRINT)this, (PTRINT)&text_804, text, 3, 3, width_14 - 3, height_18 - bh - 6, 0xb,
                 font, font, 1))
        return 0;
    int n;
    switch (button_set_800) {
    case 0:
        n = 1;
        break;
    case 4:
        n = 3;
        break;
    case 1:
    case 2:
    case 3:
        n = 2;
        break;
    default:
        return 0;
    }
    int gap;
    int rest = width_14 - n * bw;
    if (rest <= 0)
        gap = 0;
    else
        gap = rest / (n + 1);
    int y = height_18 - bh - 7;
    int x = gap;
    for (int i = 0; i < n; i++) {
        if (!CreateButton_108((PTRINT)this, (PTRINT)&buttons_808[i], (PTRINT)g_str_empty_662BE0, (PTRINT)g_str_empty_662BE0, x, y, bw, bh,
                     0, 0, 0))
            return 0;
        x += gap + bw;
    }
    TButtonPanel* esc;
    switch (button_set_800) {
    case 0:
        buttons_808[0]->SetTextId_4AF720(0, 0xfa1);
        break;
    case 1:
        buttons_808[0]->SetTextId_4AF720(0, 0xfa1);
        buttons_808[1]->SetTextId_4AF720(0, 0xfa2);
        esc = buttons_808[1];
        esc->hotkey_2a8 = 0x1b;
        esc->hotkeyShift_2ac = 0;
        esc->hotkeyCtrl_2b0 = 0;
        esc->hotkeyAlt_2b4 = 0;
        break;
    case 2:
        buttons_808[0]->SetTextId_4AF720(0, 0xfa3);
        buttons_808[1]->SetTextId_4AF720(0, 0xfa4);
        esc = buttons_808[1];
        esc->hotkey_2a8 = 0x1b;
        esc->hotkeyShift_2ac = 0;
        esc->hotkeyCtrl_2b0 = 0;
        esc->hotkeyAlt_2b4 = 0;
        break;
    case 4:
        buttons_808[0]->SetTextId_4AF720(0, 0xfa3);
        buttons_808[1]->SetTextId_4AF720(0, 0xfa4);
        buttons_808[2]->SetTextId_4AF720(0, 0xfa2);
        esc = buttons_808[2];
        esc->hotkey_2a8 = 0x1b;
        esc->hotkeyShift_2ac = 0;
        esc->hotkeyCtrl_2b0 = 0;
        esc->hotkeyAlt_2b4 = 0;
        break;
    case 3:
        buttons_808[0]->SetTextId_4AF720(0, 0xfa5);
        buttons_808[1]->SetTextId_4AF720(0, 0xfa7);
        esc = buttons_808[1];
        esc->hotkey_2a8 = 0x1b;
        esc->hotkeyShift_2ac = 0;
        esc->hotkeyCtrl_2b0 = 0;
        esc->hotkeyAlt_2b4 = 0;
        break;
    }
    SetTabRing_4A1FF0((TPanel**)buttons_808, n);
    SetCurrChild_4A1DD0(buttons_808[0]);
    return 1;
}

// 0x44CB40 — child notify: a button click (code 1) reports its index to
// the parent; everything else goes to the panel_ez handler 0x4A6360.
MATCH_FUNC(0x44CB40)
int C_vt61F71C::Notify_44CB40(void* who, int code, int a3, int a4)
{
    if (parent_40 && code == 1) {
        if (who == buttons_808[0]) {
            parent_40->Notify_C4(this, 0, 0, 0);
            return 1;
        }
        if (who == buttons_808[1]) {
            parent_40->Notify_C4(this, 1, 0, 0);
            return 1;
        }
        if (who == buttons_808[2]) {
            parent_40->Notify_C4(this, 2, 0, 0);
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
