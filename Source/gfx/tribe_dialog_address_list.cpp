#include "vtable.h"
#include "ptrint.h"
#include "C_vt61ECBC.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48
#include "ui/C_pnl_edit.hpp"
#include "ui/C_pnl_lst.hpp"

extern int g_str_address_list_dialog_652304;


// Scalar deleting destructor wrappers.

// 0x4477D0 — constructor of the "Address List Dialog": screen base 0x4B0F30,
// the 0x195x0x117 frame on `parent`, three captions, OK/cancel (Esc), the
// list with its scroll bar and the address edit box; 2x10 255-byte buffers,
// then the list gets "name - addr" lines from the registry values
// RecentGameName%d / RecentGameAddr%d (9..0) and the edit box entry 9's
// address when present. Tab ring edit/OK/cancel.
#include "ui/S4AGetBulk.hpp"
#include "ui/C_cluster_4BDE90.hpp"
#include "ui/C_pnl_btn.hpp"
class TRegistry;
#include "globals.hpp"
extern char g_str_recentgamename_d_6522f0[];
extern char g_str_recentgameaddr_d_6522dc[];
extern char g_str_fmt_s_dash_s_6522d4[];
typedef int(__cdecl* Fn4477D0Sprintf1)(char* dst, char* fmt, int a);
typedef int(__cdecl* Fn4477D0Sprintf2)(char* dst, char* fmt, char* a, char* b);
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
class B4477D0_4B0F30 {
public:
    B4477D0_4B0F30(char* name);   // 0x4B0F30
    ~B4477D0_4B0F30();            // 0x4B11A0
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    int Text_4A4570(void* parent, void* out, PTRINT text, int x, int y, int w, int h, int a8,
                    int a9, int a10, int a11);
    int Button_4A3D40(void* parent, void* out, int text, int text2, PTRINT x, int y, int w, int h,
                      int a9, int a10, int a11);
    int CreateList_4A5230(void* parent, void* out, int x, int y, int w, int h, int font);
    int M_4A55F0(void* out, void* list, int w);
    int CreateEdit_4A4CE0(void* parent, void* out, char* a3, int a4, int a5, int x, int y, int w,
                          int h, int font, int a11, int a12, int a13);
    void SetTabRing_4A1FF0(TPanel** list, short n);
    void SetCurrChild_4A1DD0(TPanel* child);
    PTRINT field_00;              // +0x00 vtable word
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
#include "ui/tdialog_panel_fields.inc"
};
class C_vt61ECBC_4477D0 : public B4477D0_4B0F30 {
public:
    void* f_800;
    TEditPanel* edit_804;
    void* f_808;
    void* f_80c;
    void* f_810;
    TListPanel* list_814;
    TButtonPanel* ok_818;
    TButtonPanel* cancel_81c;
    TPanel* target_820;
    unsigned char have_824[10];
    char pad_82e[2];
    char* buf_830[10];
    char* buf_858[10];
    C_vt61ECBC_4477D0(TPanel* parent);
};
MATCH_FUNC(0x4477D0)
C_vt61ECBC_4477D0::C_vt61ECBC_4477D0(TPanel* parent)
    : B4477D0_4B0F30((char*)&g_str_address_list_dialog_652304)
{
    SET_VTABLE(this, 61ECBC);
    f_808 = 0;
    f_80c = 0;
    f_810 = 0;
    ok_818 = 0;
    cancel_81c = 0;
    list_814 = 0;
    edit_804 = 0;
    if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, 0x195, 0x117,
                      ((S4AGetBulk*)parent)->Get_4A3D20(), ((S4AGetBulk*)parent)->Get_4A3D30(), 1))
        return;
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    target_820 = parent;
    int i;
    for (i = 0; i < 10; i++) {
        buf_830[i] = (char*)new_5F8F60(0xff);
        buf_858[i] = (char*)new_5F8F60(0xff);
    }
    if (!Text_4A4570(this, &f_808, 0x2671, 5, 5, 0x186, 0x1e, 1, 1, 0, 0))
        return;
    if (!Text_4A4570(this, &f_80c, 0x2672, 5, 0x28, 0xc8, 0x19, 0xb, 0, 0, 0))
        return;
    if (!Text_4A4570(this, &f_810, 0x2673, 5, 0xb6, 0x186, 0x19, 0xb, 0, 0, 0))
        return;
    if (!Button_4A3D40(this, &ok_818, 0xfa1, 0, 0x35, 0xeb, 0x90, 0x1e, 0, 0, 0))
        return;
    if (!Button_4A3D40(this, &cancel_81c, 0xfa2, 0, 0xcf, 0xeb, 0x90, 0x1e, 0, 0, 0))
        return;
    TButtonPanel* esc = cancel_81c;
    esc->hotkey_2a8 = 0x1b;
    esc->hotkeyShift_2ac = 0;
    esc->hotkeyCtrl_2b0 = 0;
    esc->hotkeyAlt_2b4 = 0;
    if (!CreateList_4A5230(this, &list_814, 0xa, 0x3c, 0x181, 0x73, 0xa))
        return;
    if (!M_4A55F0(&f_800, list_814, 0x14))
        return;
    list_814->Clear_4BD5E0();
    if (!CreateEdit_4A4CE0(this, &edit_804, g_str_empty_662BE0, 0xfe, 0, 0xa, 0xc8, 0x181, 0x19, 0xb, 1, 0, 1))
        return;
    char key[500];
    char** p = &buf_830[9];
    for (i = 9; i >= 0; i--, p--) {
        have_824[i] = 0;
        ((Fn4477D0Sprintf1)sub_5FCE14)(key, g_str_recentgamename_d_6522f0, i);
        if (!g_registry_66451C->ReadString_4BE010(1, key))
            continue;
        strcpy(*p, (char*)g_registry_66451C->ReadString_4BE010(1, key));
        ((Fn4477D0Sprintf1)sub_5FCE14)(key, g_str_recentgameaddr_d_6522dc, i);
        if (!g_registry_66451C->ReadString_4BE010(1, key))
            continue;
        strcpy(p[10], (char*)g_registry_66451C->ReadString_4BE010(1, key));
        ((Fn4477D0Sprintf2)sub_5FCE14)(key, g_str_fmt_s_dash_s_6522d4, p[0], p[10]);
        list_814->AddLine_4BCF90((PTRINT)key, i, 0);
        have_824[i] = 1;
    }
    if (have_824[9])
        edit_804->SetText_4B3160(buf_858[9]);
    TPanel* ring[3];
    ring[0] = edit_804;
    ring[1] = ok_818;
    ring[2] = cancel_81c;
    SetTabRing_4A1FF0(ring, 3);
    SetCurrChild_4A1DD0(edit_804);
}

class Td447c10 {
public:
    void Other_447c10();
};
MATCH_FUNC(0x447BE0)
TRIBE_Dialog_Address_List* TRIBE_Dialog_Address_List::D_447BE0(int flags)
{
    ((Td447c10*)this)->Other_447c10();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x447C00)
void TRIBE_Dialog_Address_List::M_447C00()
{
    g_panel_system_66ea48.DestroyPanel_49F960((const char*)&g_str_address_list_dialog_652304);
}

// 0x447C10 — destructor body: free the 2x10 text buffers, drop the eight
// child panels (0x4A2120), clear +0x820, then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B447C10_4B11A0 {
public:
    virtual void vslot_00();
    ~B447C10_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
#include "ui/tpanel_fields.inc"
#include "ui/teasy_panel_fields.inc"
#include "ui/tdialog_panel_fields.inc"
};
class C_vt61ECBC_447C10 : public B447C10_4B11A0 {
public:
    void* f_800;
    void* edit_804;
    void* f_808;
    void* f_80c;
    void* f_810;
    void* list_814;
    void* ok_button_818;
    void* cancel_button_81c;
    void* target_820;
    char pad_824[0x830 - 0x824];
    char* buf_830[10];
    char* buf_858[10];
    virtual void vslot_00();
    ~C_vt61ECBC_447C10();
};
MATCH_FUNC(0x447C10)
C_vt61ECBC_447C10::~C_vt61ECBC_447C10()
{
    for (int i = 0; i < 10; i++) {
        if (buf_830[i])
            free_5F90B0(buf_830[i]);
        if (buf_858[i])
            free_5F90B0(buf_858[i]);
    }
    Destroy_4A2120(&f_808);
    Destroy_4A2120(&f_80c);
    Destroy_4A2120(&f_810);
    Destroy_4A2120(&ok_button_818);
    Destroy_4A2120(&cancel_button_81c);
    Destroy_4A2120(&list_814);
    Destroy_4A2120(&f_800);
    Destroy_4A2120(&edit_804);
    target_820 = 0;
}

// 0x447D10 — input: edit box enter (0) accepts, OK/cancel/edit click (1)
// close; picking a list line (1) copies its text into the edit box, double
// click (3) or OK accepts. Unknown sources go to the panel base 0x4A1BE0.
// local view kept: 0x4A1BE0 lives on the panel base header shared by most TUs.
class S447D10Base { public: int Forward_4A1BE0(PTRINT src, PTRINT code, int a3, PTRINT a4); };
MATCH_FUNC(0x447D10)
int TRIBE_Dialog_Address_List::Handle_447D10(PTRINT src, int code, int a3, int a4)
{
    if (src != 0) {
        if (src == (PTRINT)edit_804) {
            if (code == 0) {
                Accept_447DD0();
                return 1;
            }
            if (code == 1) {
                M_447C00();
                return 1;
            }
        } else if (src == (PTRINT)cancel_button_81c) {
            if (code == 1) {
                M_447C00();
                return 1;
            }
        } else if (src == (PTRINT)list_814) {
            if (code == 1) {
                edit_804->SetText_4B3160(buf_858[list_814->GetSelectedValue_4BD5A0()]);
                return 1;
            }
            if (code == 3) {
                Accept_447DD0();
                return 1;
            }
        } else if (src == (PTRINT)ok_button_818) {
            if (code == 1) {
                Accept_447DD0();
                return 1;
            }
        }
    } else
        return ((S447D10Base*)this)->Forward_4A1BE0(0, code, a3, a4);
    return 1;
}

// 0x447DD0 — hand the edit box text to the +0x820 receiver, then close.
class S447DD0Target { public: void JoinNamed_4F1280(char* text); };
MATCH_FUNC(0x447DD0)
void TRIBE_Dialog_Address_List::Accept_447DD0()
{
    if (target_820)
        ((S447DD0Target*)target_820)->JoinNamed_4F1280(edit_804->GetText_4B32E0());
    M_447C00();
}
