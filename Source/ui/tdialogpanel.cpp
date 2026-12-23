// TDialogPanel — the 0x6225E0-vtable panel_ez screen base (89 slots): ctor
// 0x4B0F30 runs the panel_ez ctor 0x4A2370, dtor body 0x4B11A0 runs the
// panel_ez dtor 0x4A2C00; the game screens at 0x44xxxx call 0x4B0F30/0x4B11A0
// as their base ctor/dtor; deleting dtor 0x4B0F80.
// Own fields from +0x7E4 (the panel_ez part ends below it):
//   +0x7E4, +0x7E8 (panel focused before this screen), +0x7EC (0x5C07A0
//   object), +0x7F0/+0x7F4/+0x7F8 (default 11), +0x7FC.
// Guest-only: the ctor/dtor carry the guest layout (vptr shadow bases).
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt6225E0.hpp"
#include "ui/C_vt621F6C.hpp"
#include "ui/C_cluster_49F630.hpp"

#ifndef MATCHED_NATIVE
// 0x4B0F30 — constructor: panel_ez ctor (0x4A2370) with the name argument,
// zero +0x7E4/+0x7E8/+0x7EC/+0x7FC, +0x7F0..+0x7F8 = 11, then install the
// 0x6225E0 vtable word. The class name carries the address for the ctor symbol.
class C_vt6225E0_4B0F30 : public C_vt622060_4A2370 {
public:
    char pad_f8[0x7e4 - 0xf8];
    int field_7e4;                // +0x7E4
    int prev_focus_7e8;                // +0x7E8
    int owner_7ec;                // +0x7EC
    int field_7f0;                // +0x7F0
    int field_7f4;                // +0x7F4
    int field_7f8;                // +0x7F8
    int field_7fc;                // +0x7FC
    C_vt6225E0_4B0F30(char* a1);
};

MATCH_FUNC(0x4B0F30)
C_vt6225E0_4B0F30::C_vt6225E0_4B0F30(char* a1)
    : C_vt622060_4A2370(a1)
{
    field_7e4 = 0;
    prev_focus_7e8 = 0;
    owner_7ec = 0;
    field_7f0 = 11;
    field_7f4 = 11;
    field_7f8 = 11;
    field_7fc = 0;
    this->field_00 = 0x6225E0;
}

// 0x4B11A0 — destructor body: reinstall the 0x6225E0 vtable, clear the panel
// system's current panel when it has none (0x49F910/0x49F850), give the
// parent (+0x40) a full redraw and hand its focus back to the +0x7E8 panel,
// then the panel_ez dtor 0x4A2C00 (shadow base B4B11A0) finishes.
class B4B11A0 {
public:
    virtual void vslot_00(int a1);
    ~B4B11A0();                   // 0x4A2C00
    char pad_04[0x40 - 4];
    TPanel* field_40;         // +0x40 parent panel
    char pad_44[0x7e4 - 0x44];
};
class C_vt6225E0_4B11A0 : public B4B11A0 {
public:
    int field_7e4;                // +0x7E4
    TPanel* prev_focus_7e8;        // +0x7E8 panel to refocus on close
    virtual void vslot_00(int a1);
    ~C_vt6225E0_4B11A0();
};

#endif

class Td4b11a0 {
public:
    void Other_4b11a0();
};
MATCH_FUNC(0x4B0F80)
TDialogPanel* TDialogPanel::D_4B0F80(int flags)
{
    ((Td4b11a0*)this)->Other_4b11a0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x4B0FA0 — slot +0x160: close an open drop-down (kind 6) of the panel
// system, then set up the screen as a w x h box centred on `owner` (or on the
// draw area) with picture pic/picId; take the parent's focus (remembered in
// +0x7E8) and become the system's +0x0C panel. A failed setup flags +0xDC.
#include "ui/C_vt6258F8.hpp"   // TDropDownPanel drop-down
MATCH_FUNC(0x4B0FA0)
int TDialogPanel::Setup_4B0FA0(TDrawArea* area, TPanel* owner, int w, int h,
                             char* pic, int picId, int a7)
{
    TDropDownPanel* drop = (TDropDownPanel*)g_panel_system_66ea48.GetFocusPanel_47DA00();
    if (drop && drop->panel_type_f2 == 6)
        drop->SetDropState_4B1E60(1);
    owner_7ec = owner;
    int ow, oh;
    if (owner) {
        ow = owner->GetWidth_5C07A0();
        oh = owner->GetHeight_5C05A0();
        owner->GetX_47DA00();
        owner->GetY_49F620();
    } else {
        ow = area->Width;
        oh = area->Height;
    }
    if (!M_4A23E0((PTRINT)area, (PTRINT)owner, pic, picId, 0, ow / 2 - w / 2,
                  oh / 2 - h / 2, w, h, a7)) {
        error_dc = 1;
        return 0;
    }
    SetInt_4A3900(1);
    if (parent_40) {
        prev_focus_7e8 = parent_40->curr_child_3c;
        parent_40->SetCurrChild_4A1DD0(this);
    }
    ((S4A1E50*)this)->M_4A1E50(1, 0);
    g_panel_system_66ea48.SetFocusPanel_49F850((PTRINT)this);
    return 1;
}

// 0x4B10C0 — slot +0x15C: the same centred setup without a picture, then
// slot +0x10 with a5 before the focus hand-over.
MATCH_FUNC(0x4B10C0)
int TDialogPanel::Setup_4B10C0(TDrawArea* area, TPanel* owner, int w, int h,
                             int a5, int a6)
{
    owner_7ec = owner;
    int ow, oh;
    if (owner) {
        ow = owner->GetWidth_5C07A0();
        oh = owner->GetHeight_5C05A0();
    } else {
        ow = area->Width;
        oh = area->Height;
    }
    if (!M_4A23E0((PTRINT)area, (PTRINT)owner, 0, -1, 0, ow / 2 - w / 2,
                  oh / 2 - h / 2, w, h, a6)) {
        error_dc = 1;
        return 0;
    }
    SetColor_10(*(unsigned char*)&a5);
    ((S4A1E50*)this)->M_4A1E50(1, 0);
    g_panel_system_66ea48.SetFocusPanel_49F850((PTRINT)this);
    if (parent_40) {
        prev_focus_7e8 = parent_40->curr_child_3c;
        parent_40->SetCurrChild_4A1DD0(this);
    }
    return 1;
}

#ifndef MATCHED_NATIVE

MATCH_FUNC(0x4B11A0)
C_vt6225E0_4B11A0::~C_vt6225E0_4B11A0()
{
    if (!g_panel_system_66ea48.FocusChild_49F910())
        g_panel_system_66ea48.SetFocusPanel_49F850(0);
    if (field_40)
    {
        field_40->SetRedraw_20(2);
        field_40->SetCurrChild_4A1DD0(prev_focus_7e8);
    }
}
#endif

// 0x4B1220 — thiscall forwarder to 0x4A5C10.
#include "ui/C_vt621F6C.hpp"
MATCH_FUNC(0x4B1220)
void* TDialogPanel::M_4B1220(int a2)
{
    return ((T4A5C10*)this)->Other_4A5C10(a2);
}

