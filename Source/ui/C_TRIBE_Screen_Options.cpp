#include "globals.hpp"   // structure pass 2: named guest data
#include "gfx/C_vt6203EC.hpp"
#include "gfx/C_vt61FB64.hpp"
#include "gfx/C_vt61F900.hpp"
#include "gfx/C_vt61F5B8.hpp"
#include "gfx/C_vt61EEA0.hpp"
#include "gfx/C_vt61EAD8.hpp"
#include "gfx/C_TribeTechHelpScreen.hpp"
#include "gfx/C_vt61FEAC.hpp"
#include "gfx/C_vt61FD48.hpp"
#include "gfx/C_vt61F71C.hpp"
#include "gfx/C_vt61F268.hpp"
#include "gfx/C_vt61F084.hpp"
#include "C_TRIBE_Screen_Options.hpp"
#include "matched_mem.h"
#include "ui/C_pnl_lst.hpp"
#include "game/C_global_6645C4.hpp"
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

extern void __cdecl Free_5F90B0(void* p);
extern void* __cdecl sub_5F8F80(int size);

extern void (__stdcall *g_61C06C)(void* a1, int a2);
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);

extern void __cdecl sub_5F90B0(void* p);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td447530 {
public:
    void Other_447530();
};

class Td448960 {
public:
    void Other_448960();
};



class Td44c170 {
public:
    void Other_44c170();
};







class Td45c8b0 {
public:
    void Other_45c8b0();
};
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern char g_662be0[];
// 0x503350 — options screen default constructor ("Options", "scr6"): the
// title, the 0x3EA back button, four numbered tab buttons (+0x800..+0x80C)
// and the hotkey info text (+0x7F0), the hotkey group list (+0x81C, with
// scroll bar) and key list (+0x828, with scroll bar) with their labels, the
// "waiting for key" note (+0x830, hidden); help ids, hotkeys loaded
// (0x5047A0), tab ring. Address-suffixed EH ctor view over the screen base
// (0x4B9B30 / 0x4B9B50), like 0x500940.
class T503350Ctl {
public:
    int SetTextId_4AF720(short state, int stringId);
    void SetTextColors_4BBA80(int color, int shadow);
    void M_4BBA40(int v);
    void M_4BBA00(int v);
    void M_4BD680(int v);
};
class B503350 {                   // local view kept: real screen-base ctor/dtor for the EH frame
public:
    virtual void vslot_00(int a1);
    B503350(char* name);          // 0x4B9B30
    ~B503350();                   // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void SetF8_4A3410(int a, int b);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    int M_4A4570(void* parent, TPanel** out, int id, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A3D40(void* parent, TPanel** out, int id, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    int M_4A3DE0(void* parent, TPanel** out, char* text, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    int M_4A4830(void* parent, TPanel** out, char* text, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    int CreateList_4A5230(void* parent, TPanel** out, int x, int y, int w, int h, int font);
    int M_4A55F0(TPanel** out, TPanel* list, int w);
    void SetInt_4A6500(TPanel* p);
    void M_4A6520(TPanel* child, int id, int a3);
    void SetCurrChild_4A1DD0(TPanel* p);
    void M_4A1FF0(TPanel** list, short n);
    char pad_04[0x14 - 4];
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    char pad_1c[0xdc - 0x1c];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x330 - 0xe0];
    int field_330;                // +0x330
    int field_334;                // +0x334
    char pad_338[0x7e4 - 0x338];
};
class C_TRIBE_Screen_Options_503350 : public B503350 {
public:
    virtual void vslot_00(int a1);
    C_TRIBE_Screen_Options_503350();
    void Reload_5047A0();
    int mode_7e4;                 // +0x7E4
    unsigned char waiting_7e8;    // +0x7E8
    char pad_7e9[3];
    TPanel* title_7ec;        // +0x7EC
    TPanel* info_7f0;         // +0x7F0
    TPanel* field_7f4;        // +0x7F4
    TPanel* field_7f8;        // +0x7F8
    TPanel* btn_7fc[5];       // +0x7FC back + 4 tabs
    TPanel* field_810;        // +0x810
    TPanel* field_814;        // +0x814
    TPanel* group_lbl_818;    // +0x818
    TPanel* group_list_81c;   // +0x81C
    TPanel* group_bar_820;    // +0x820
    TPanel* key_lbl_824;      // +0x824
    TPanel* key_list_828;     // +0x828
    TPanel* key_bar_82c;      // +0x82C
    TPanel* note_830;         // +0x830
    unsigned char field_834;      // +0x834 rebinding (byte: 0x504720)
    char pad_835[3];
    int group_838;                // +0x838
    void* hotkeys_83c;            // +0x83C
    int caret_840;                // +0x840
    unsigned last_844;            // +0x844
    unsigned interval_848;        // +0x848
};
extern "C" __declspec(dllimport) unsigned int __stdcall GetCaretBlinkTime();
#define CTL503350(p) ((T503350Ctl*)(p))
// Placed first in the TU on purpose: VC6 gives the own-epilogue shape (the 0x4B9B60 failure
// `field_dc = 1; return;` keeps an inline `mov eax,esi; pop...; ret` copy instead of jumping to
// the shared epilogue) only to the first function compiled in a TU, and the original options
// screen TU starts with this ctor. The tab ring passes 6 entries of a 7-slot array with
// [4] = +0x80C and [6] unset (as the original).
MATCH_FUNC(0x503350)
C_TRIBE_Screen_Options_503350::C_TRIBE_Screen_Options_503350() : B503350("Options")
{
    TPanel* ring[7];
    for (int k = 0; k < 5; k++)
        btn_7fc[k] = 0;
    field_814 = 0;
    mode_7e4 = 0;
    key_list_828 = 0;
    key_bar_82c = 0;
    hotkeys_83c = g_game_6645c4->hotkeys_10A4;
    waiting_7e8 = 0;
    title_7ec = 0;
    field_7f4 = 0;
    group_lbl_818 = 0;
    group_list_81c = 0;
    group_bar_820 = 0;
    key_lbl_824 = 0;
    info_7f0 = 0;
    field_7f8 = 0;
    note_830 = 0;
    group_838 = 0;
    caret_840 = 0;
    last_844 = 0;
    interval_848 = GetCaretBlinkTime();
    int dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "scr6", 0xc3a4, 1)) {
        field_dc = 1;
        return;
    }
    SetF8_4A3410(field_14, field_18);
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    if (!M_4A4570(this, &title_7ec, 0x2454, 0x2d, 0xf, 0x2c6, 0x1e, 1, 1, 0, 0))
        return;
    if (!M_4A3D40(this, &btn_7fc[0], 0x3ea, 0, 0x30b, 0, 0x11, 0x11, -1, -1, 0))
        return;
    int i = 1;
    for (int y = 0x91; y < 0x145; i++, y += 0x2d) {
        if (!M_4A3DE0(this, &btn_7fc[i], g_662be0, 0, 0xa, y, 0xc8, 0x28, 0, 0, i))
            return;
    }
    M_4A4830(this, &info_7f0, g_662be0, 0x188, 0x203, 0x189, 0x5e, 0xb, 0, 0, 1);
    SetInt_4A6500(info_7f0);
    CTL503350(info_7f0)->SetTextColors_4BBA80(field_330, field_334);
    CTL503350(info_7f0)->M_4BBA40(2);
    CTL503350(btn_7fc[3])->SetTextId_4AF720(0, 0x2457);
    btn_7fc[3]->slot_07(0x182, 0x194, 0x168, 0x25);
    CTL503350(btn_7fc[1])->SetTextId_4AF720(0, 0x4d03);
    btn_7fc[1]->slot_07(0x182, 0x1ba, 0x168, 0x25);
    CTL503350(btn_7fc[4])->SetTextId_4AF720(0, 0x4d04);
    btn_7fc[4]->slot_07(0x5f, 0x170, 0x104, 0x25);
    CTL503350(btn_7fc[2])->SetTextId_4AF720(0, 0x4d05);
    btn_7fc[2]->slot_07(0x7f, 0x21e, 0xbf, 0x25);
    TButtonPanel* back = (TButtonPanel*)btn_7fc[2];
    back->hotkey_2a8 = 0x1b;
    back->hotkeyShift_2ac = 0;
    back->hotkeyCtrl_2b0 = 0;
    back->hotkeyAlt_2b4 = 0;
    if (!M_4A4570(this, &group_lbl_818, 0x2455, 0x5f, 0x48, 0xcd, 0x17, 0, 0, 0, 0))
        return;
    if (!CreateList_4A5230(this, &group_list_81c, 0x5f, 0x5f, 0x104, 0x109, 0xa))
        return;
    if (!M_4A55F0(&group_bar_820, group_list_81c, 0x14))
        return;
    if (!M_4A4570(this, &note_830, 0x4d15, 0x186, 0x2d, 0x152, 0x20, 0, 0, 0, 0))
        return;
    note_830->SetActive_14(0);
    CTL503350(note_830)->SetTextColors_4BBA80(0xff, 0);
    if (!M_4A4570(this, &key_lbl_824, 0x2454, 0x182, 0x48, 0xc8, 0x17, 0, 0, 0, 0))
        return;
    if (!CreateList_4A5230(this, &key_list_828, 0x182, 0x5f, 0x168, 0x131, 0xa))
        return;
    if (!M_4A55F0(&key_bar_82c, key_list_828, 0x14))
        return;
    CTL503350(key_list_828)->M_4BD680(0xf0);
    *(int*)((char*)key_list_828 + 0x174) = 1;
    CTL503350(key_list_828)->M_4BBA00(2);
    M_4A6520(btn_7fc[1], 0x79e0, -1);
    M_4A6520(btn_7fc[3], 0x79e1, -1);
    M_4A6520(btn_7fc[4], 0x79e3, -1);
    M_4A6520(btn_7fc[2], 0x79e4, -1);
    M_4A6520(group_list_81c, 0x79e5, -1);
    M_4A6520(key_list_828, 0x79e6, -1);
    Reload_5047A0();
    ring[0] = group_list_81c;
    ring[1] = key_list_828;
    ring[2] = btn_7fc[3];
    ring[3] = btn_7fc[1];
    ring[4] = btn_7fc[4];
    ring[5] = btn_7fc[2];
    M_4A1FF0(ring, 6);
    SetCurrChild_4A1DD0(group_list_81c);
}


// 0x446EA0 — TRIBE_Dialog_About constructor ("About Dialog"): a 580x502 frame with
// the parent's picture, two background text panels (+0x824/+0x828), the title,
// the version line, the product-id block (registry "PID", circle picture
// +0x834 when the 0x2424 string is empty), the copyright text, the logos
// picture (+0x838) and the Credits / OK buttons (Esc on OK) in a tab ring.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
#include <stdio.h>
#include <string.h>
#include "ui/S4AGetBulk.hpp"
#include "ui/T4A5920Ctl.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern char g_662be0[];
extern int g_64d4b0;
extern int g_64d4b4;
extern unsigned char g_64d4ac;
extern void* g_66451c;
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
class T446EA0Panel {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Vt_16(); virtual void Vt_17(); virtual void Vt_18(); virtual void Vt_19();
    virtual void Vt_20(); virtual void Vt_21(); virtual void Vt_22(); virtual void Vt_23();
    virtual void Vt_24(); virtual void Vt_25(); virtual void Vt_26(); virtual void Vt_27();
    virtual void Vt_28(); virtual void Vt_29(); virtual void Vt_30(); virtual void Vt_31();
    virtual void Vt_32(); virtual void Vt_33(); virtual void Vt_34(); virtual void Vt_35();
    virtual void Vt_36(); virtual void Vt_37(); virtual void Vt_38(); virtual void Vt_39();
    virtual void Vt_40(); virtual void Vt_41(); virtual void Vt_42(); virtual void Vt_43();
    virtual void Vt_44(); virtual void Vt_45(); virtual void Vt_46(); virtual void Vt_47();
    virtual void Vt_48(); virtual void Vt_49(); virtual void Vt_50(); virtual void Vt_51();
    virtual void Vt_52(); virtual void Vt_53(); virtual void Vt_54(); virtual void Vt_55();
    virtual void Vt_56(); virtual void Vt_57(); virtual void Vt_58(); virtual void Vt_59();
    virtual void Vt_60(); virtual void Vt_61(); virtual void Vt_62(); virtual void Vt_63();
    virtual void Vt_64(); virtual void Vt_65(); virtual void Vt_66();
    virtual void SetBevel_10C(int a1, int c0, int c1, int c2, int c3, int c4, int c5);  // +0x10C
    void SetBackground_4BBAC0(int a, unsigned char b);
    int GetTextRect_4BD6A0(TRect* r);
    char pad_04[0x2a8 - 4];
    int hotkey_2a8;               // +0x2A8 (button hotkey: key, shift, ctrl, alt)
    int hotkeyShift_2ac;
    int hotkeyCtrl_2b0;
    int hotkeyAlt_2b4;
};
class T446EA0Pic {
public:
    T446EA0Pic();                 // 0x4B7F20
    int Setup_4B8040(void* area, void* parent, int x, int y, int w, int h, char* name,
                     int id, int a9, int a10);
    void M_4B81A0(int a1, int a2);
    int GetX_47DA00();
    int GetWidth_5C07A0();
    char pad_00[0x244];
};
#include "types/game/C_cluster_421880.h"
class T446EA0Reg { public: char* M_4BE010(int a1, char* name); };
class B446EA0_4B0F30 {
public:
    B446EA0_4B0F30(char* name);   // 0x4B0F30
    ~B446EA0_4B0F30();            // 0x4B11A0
    char pad_00[0x0c];
    int x_0c;                     // +0x0C
    char pad_10[0x20 - 0x10];
    void* area_20;                // +0x20 draw area
    char pad_24[0x328 - 0x24];
    unsigned char colors_328[6];  // +0x328 text colours
    char pad_32e[0x800 - 0x32e];
};
class C_vt61EAD8_446EA0 : public B446EA0_4B0F30 {
public:
    T446EA0Panel* title_800;      // +0x800
    T446EA0Panel* version_804;    // +0x804
    T446EA0Panel* pidLabel_808;   // +0x808
    T446EA0Panel* pidText_80c;    // +0x80C
    T446EA0Panel* label_810;      // +0x810
    T446EA0Panel* text_814;       // +0x814
    T446EA0Panel* label_818;      // +0x818
    T446EA0Panel* pid_81c;        // +0x81C
    T446EA0Panel* copyright_820;  // +0x820
    T446EA0Panel* back_824;       // +0x824
    T446EA0Panel* back_828;       // +0x828
    T446EA0Panel* credits_82c;    // +0x82C
    T446EA0Panel* ok_830;         // +0x830
    T446EA0Pic* circle_834;       // +0x834
    T446EA0Pic* logos_838;        // +0x838
    C_vt61EAD8_446EA0(TPanel* parent);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    int Text_4A4830(void* parent, T446EA0Panel** out, char* text, int x, int y, int w, int h,
                    int font, int a9, int a10, int a11);
    int Label_4A4570(void* parent, T446EA0Panel** out, int id, int x, int y, int w, int h,
                     int font, int a9, int a10, int a11);
    int Pic_4A5920(void* parent, T446EA0Pic** out, char* name, int id, int x, int y, int w,
                   int h, int a9, int a10, int a11, int a12, int a13);
    int Add_4A3D40(void* parent, T446EA0Panel** out, int text, int text2, int x, int y, int w,
                   int h, int a9, int a10, int id);
    char* GetString_4A2180(int id);
    void GetString_4A2140(int id, char* buf, int len);
    void Link_4A1FF0(T446EA0Panel** list, short n);
    void SetCurrChild_4A1DD0(T446EA0Panel* child);
};
MATCH_FUNC(0x446EA0)
C_vt61EAD8_446EA0::C_vt61EAD8_446EA0(TPanel* parent) : B446EA0_4B0F30("About Dialog")
{
    T446EA0Panel* list[2];
    TRect rect;
    char text[0x200];
    char line[0x1000];
    *(int*)this = 0x61ead8;
    title_800 = 0;
    version_804 = 0;
    pidLabel_808 = 0;
    pidText_80c = 0;
    label_810 = 0;
    text_814 = 0;
    label_818 = 0;
    pid_81c = 0;
    copyright_820 = 0;
    credits_82c = 0;
    ok_830 = 0;
    circle_834 = 0;
    logos_838 = 0;
    back_824 = 0;
    back_828 = 0;
    if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, 0x244, 0x1f6,
                      ((S4AGetBulk*)parent)->Get_4A3D20(), ((S4AGetBulk*)parent)->Get_4A3D30(), 1))
        return;
    Text_4A4830(this, &back_824, g_662be0, 10, 10, 0x230, 0x1ae, 4, 0, 0, 0);
    back_824->SetBevel_10C(3, colors_328[0], colors_328[1], colors_328[2], colors_328[3],
                           colors_328[4], colors_328[5]);
    Text_4A4830(this, &back_828, g_662be0, 0xc, 0xc, 0x22c, 0x1aa, 4, 0, 0, 0);
    back_828->SetBackground_4BBAC0(1, 0);
    Label_4A4570(this, &title_800, 0x2419, 0x14, 0x14, 0x21c, 0x32, 4, 0, 0, 0);
    sprintf(line, GetString_4A2180(0x241a), g_game_6645c4->M_4218A0(g_64d4ac));
    Text_4A4830(this, &version_804, line, 0x14, 0x46, 0x21c, 0x14, 0xb, 0, 0, 0);
    Pic_4A5920(this, &logos_838, "2logos.slp", 0xcf14, 0x15f, 0xc, 0xd9, 0x57, 0, -1, 0, 2, 0);
    GetString_4A2140(0x2424, text, 0x200);
    if (text[0] == 0) {
        Label_4A4570(this, &pidLabel_808, 0x241b, 0x14, 0x5f, 0x21c, 0x14, 10, 0, 0, 0);
        if (pidLabel_808 && pidLabel_808->GetTextRect_4BD6A0(&rect)) {
            circle_834 = new T446EA0Pic();
            if (circle_834) {
                circle_834->Setup_4B8040(area_20, this, rect.right - x_0c + 6, 0x61, 0xc, 0xc,
                                         "circlep", 0xc4e0, 0, 1);
                circle_834->M_4B81A0(2, 0);
                sprintf(line, GetString_4A2180(0x241c), g_64d4b0);
                Text_4A4830(this, &pidText_80c, line,
                            circle_834->GetX_47DA00() - x_0c + circle_834->GetWidth_5C07A0(),
                            0x5f, 0x21c, 0x14, 10, 0, 0, 0);
            }
        }
    } else {
        strcpy(text, GetString_4A2180(0x241b));
        strcat(text, GetString_4A2180(0x2424));
        strcat(text, " ");
        strcat(text, GetString_4A2180(0x241c));
        Text_4A4830(this, &pidLabel_808, text, 0x14, 0x5f, 0x21c, 0x14, 10, 0, 0, 0);
    }
    Label_4A4570(this, &label_810, 0x241d, 0x14, 0x73, 0x21c, 0x14, 10, 0, 0, 0);
    sprintf(line, GetString_4A2180(0x2423), g_64d4b4);
    Text_4A4830(this, &text_814, line, 0x14, 0x87, 0x21c, 0x64, 10, 0, 0, 1);
    Label_4A4570(this, &label_818, 0x241e, 0x14, 0xf0, 0x5f, 0x14, 10, 0, 0, 0);
    if (label_818 && label_818->GetTextRect_4BD6A0(&rect)) {
        char* pid = ((T446EA0Reg*)g_66451c)->M_4BE010(0, "PID");
        if (!pid)
            pid = "00000-000-0000000-00000";
        sprintf(line, "%s", pid);
        Text_4A4830(this, &pid_81c, line, rect.right - x_0c + 4, 0xf0, 0xc8, 0x14, 0xb, 0, 0, 0);
    }
    GetString_4A2140(0x241f, line, 0x1000);
    Text_4A4830(this, &copyright_820, line, 0x14, 0x109, 0x21c, 0xdc, 10, 0, 0, 1);
    Add_4A3D40(this, &credits_82c, 0x2420, 0, 0x5a, 0x1cc, 0xaa, 0x1e, 0, 0, 0);
    Add_4A3D40(this, &ok_830, 0x2421, 0, 0x140, 0x1cc, 0xaa, 0x1e, 0, 0, 0);
    T446EA0Panel* ok = ok_830;
    ok->hotkey_2a8 = 0x1b;
    ok->hotkeyShift_2ac = 0;
    ok->hotkeyCtrl_2b0 = 0;
    ok->hotkeyAlt_2b4 = 0;
    list[0] = credits_82c;
    list[1] = ok_830;
    Link_4A1FF0(list, 2);
    SetCurrChild_4A1DD0(credits_82c);
}
#endif
MATCH_FUNC(0x447510)
TRIBE_Dialog_About* TRIBE_Dialog_About::D_447510(int flags)
{
    ((Td447530*)this)->Other_447530();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#ifndef MATCHED_NATIVE
// 0x447530 — TRIBE_Dialog_About destructor body: drop the fifteen child panels
// (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B447530_4B11A0 {
public:
    virtual void vslot_00();
    ~B447530_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x800 - 4];
};
class C_vt61EAD8_447530 : public B447530_4B11A0 {
public:
    void* f_800[15];              // +0x800..+0x838 child panels
    virtual void vslot_00();
    ~C_vt61EAD8_447530();
};
MATCH_FUNC(0x447530)
C_vt61EAD8_447530::~C_vt61EAD8_447530()
{
    Destroy_4A2120(&f_800[0]);
    Destroy_4A2120(&f_800[1]);
    Destroy_4A2120(&f_800[2]);
    Destroy_4A2120(&f_800[3]);
    Destroy_4A2120(&f_800[4]);
    Destroy_4A2120(&f_800[5]);
    Destroy_4A2120(&f_800[6]);
    Destroy_4A2120(&f_800[7]);
    Destroy_4A2120(&f_800[8]);
    Destroy_4A2120(&f_800[11]);
    Destroy_4A2120(&f_800[12]);
    Destroy_4A2120(&f_800[13]);
    Destroy_4A2120(&f_800[14]);
    Destroy_4A2120(&f_800[9]);
    Destroy_4A2120(&f_800[10]);
}
#endif

#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_cluster_498F00.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
class T447650Credits { public: T447650Credits(); char pad_00[0xc28]; };   // 0x4D6120
// 0x447650 — slot +0xC4 (button pressed): close back to the game screen, or
// open the credits screen; anything else goes to the panel_ez handler.
MATCH_FUNC(0x447650)
int TRIBE_Dialog_About::Notify_447650(TPanel* who, int code, int a3, int a4)
{
    if (code == 1) {
        if (who == ok_830) {
            if (g_panel_system_66ea48.FindPanel_49F630("Game Screen")) {
                if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                    g_game_6645c4->Hook_41F730(0, 0);
                g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
                SetActive_14(0);
            }
            g_panel_system_66ea48.DestroyPanel_49F960("About Dialog");
            return 1;
        }
        if (who == credits_82c) {
            g_game_6645c4->Hook_421E60();
            if (g_game_6645c4->music_84)
                ((C_cluster_498F00*)g_game_6645c4->music_84)->Pause_499510();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
            g_game_6645c4->M_421F40();
            new T447650Credits;
            g_panel_system_66ea48.SetCurrentPanel_49F770("Credits Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("About Dialog");
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
#endif
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_pnl_scbr.hpp"
#include "ui/C_vt621F6C_views.hpp"
#include "gfx/C_cluster_45DF20.hpp"
// 0x447E00 — TRIBE_Dialog_Config constructor ("Config Dialog", dlg_gam): the 724x506 frame,
// title, game speed radio group (+0x818), sound / music / scroll-speed sliders
// (+0x84C, +0x85C, +0x86C), mouse-button radio group (+0x834), screen-size radio
// group (+0x884, modes the display lacks disabled), hotkey group (+0x8A0), the
// +0x8AC check box and the OK / Cancel / Help buttons with a tab ring.
// WIP: 2880/2880 B, one instruction out of order: the mouse-button loop preheader
// sets its induction variables as i, &mouse_834[i], y (xor ebp; lea ebx; mov edi,0x73),
// ours as i, y, ptr. Tried inline/pre-computed y, pointer locals, do/while, y-driven
// loops, block-scoped counters and permute.py (6x60): no change. Batch 48
// (sched.sh window 55, IL order): `0x73 + i * 0x23` / `0x23 * i` in either or
// both calls, `&text_824[1 + i]`, `text_824 + i + 1` / `mouse_834 + i`,
// `&(text_824 + 1)[i]`, `&mouse_834[i + 0]`: the IL order stays i, y, ptr.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
class B447E00_4B0F30 {
public:
    B447E00_4B0F30(char* name);   // 0x4B0F30
    ~B447E00_4B0F30();            // 0x4B11A0
    char pad_00[0x20];
    TDrawArea* field_20;        // +0x20 draw area
    char pad_24[0x800 - 0x24];
};
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
struct S447E00Snd {
    char pad_00[0x254];
    int volume_254;               // +0x254
};
class C_vt61EEA0_447E00 : public B447E00_4B0F30 {
public:
    int field_800;                // +0x800
    void* title_804;              // +0x804
    void* text_808[4];            // +0x808 game speed label + 3 captions
    TButtonPanel* speed_818[3];      // +0x818
    void* text_824[4];            // +0x824 mouse label + 3 captions
    TButtonPanel* mouse_834[3];      // +0x834
    void* text_840[3];            // +0x840 sound label, low/high
    TScrollBarPanel* sound_84c;        // +0x84C
    void* text_850[3];            // +0x850 music label, low/high
    TScrollBarPanel* music_85c;        // +0x85C
    void* text_860[3];            // +0x860 scroll label, low/high
    TScrollBarPanel* scroll_86c;       // +0x86C
    void* text_870[5];            // +0x870 screen size label + 3 captions
    TButtonPanel* size_884[4];       // +0x884
    void* text_894[3];            // +0x894 hotkey label + 2 captions
    TButtonPanel* hotkey_8a0[2];     // +0x8A0
    void* text_8a8;               // +0x8A8
    TButtonPanel* check_8ac;         // +0x8AC
    void* field_8b0[4];           // +0x8B0
    void* field_8c0[3];           // +0x8C0
    TButtonPanel* ok_8cc;            // +0x8CC
    TButtonPanel* cancel_8d0;        // +0x8D0
    TButtonPanel* help_8d4;          // +0x8D4
    int sound_8d8;                // +0x8D8
    int music_8dc;                // +0x8DC
    float speed_8e0;              // +0x8E0
    int scroll_8e4;               // +0x8E4
    int sound_8e8;                // +0x8E8
    int music_8ec;                // +0x8EC
    C_vt61EEA0_447E00(int a1, TPanel* parent);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    void M_4A0890(int x, int y, int w, int h);
    int Label_4A4570(void* parent, void** out, int text, int x, int y, int w, int h, int a8,
                     int a9, int a10, int a11);
    int Button_4A4270(void* parent, TButtonPanel** out, int x, int y, int w, int h, int a7, int a8);
    int Check_4A4010(void* parent, TButtonPanel** out, int x, int y, int w, int h, int a7, int a8);
    int Scroll_4A5640(void* parent, TScrollBarPanel** out, int a3, int a4, int a5, int x, int y,
                      int w, int h);
    int Add_4A3D40(void* parent, TButtonPanel** out, int text, int text2, int x, int y, int w,
                   int h, int a9, int a10, int id);
    void SetCurrChild_4A1DD0(TButtonPanel* child);
    void Link_4A1FF0(TButtonPanel** list, short n);
    void SetInt_4A38F0(int v);
};
// Remaining: 2 instructions differ (mov edi,0x73 order vs lea ebx); tried y
// locals, constant locals, parens, reordered expressions; park.
// W12: as the first function of the TU (the lever that matched 0x503350): still 2.
// 2026-12-21 wave 4: the pair is scheduler window order (xor ebp / mov edi,0x73 / lea ebx all p 4.0, IL order);
// &text_824 / mouse_834 / y spellings, self->, an m/t pointer local, != loop test: all 2.
WIP_FUNC(0x447E00)
C_vt61EEA0_447E00::C_vt61EEA0_447E00(int a1, TPanel* parent)
    : B447E00_4B0F30("Config Dialog"), field_800(a1)
{
    int i;
    *(int*)this = 0x61eea0;
    title_804 = 0;
    for (i = 0; i < 4; i++)
        text_808[i] = 0;
    for (i = 0; i < 3; i++)
        speed_818[i] = 0;
    for (i = 0; i < 4; i++)
        text_824[i] = 0;
    for (i = 0; i < 3; i++)
        mouse_834[i] = 0;
    for (i = 0; i < 3; i++)
        text_840[i] = 0;
    sound_84c = 0;
    for (i = 0; i < 3; i++)
        text_850[i] = 0;
    music_85c = 0;
    for (i = 0; i < 3; i++)
        text_860[i] = 0;
    scroll_86c = 0;
    for (i = 0; i < 5; i++)
        text_870[i] = 0;
    for (i = 0; i < 4; i++)
        size_884[i] = 0;
    for (i = 0; i < 3; i++)
        text_894[i] = 0;
    for (i = 0; i < 2; i++)
        hotkey_8a0[i] = 0;
    text_8a8 = 0;
    check_8ac = 0;
    for (i = 0; i < 4; i++)
        field_8b0[i] = 0;
    for (i = 0; i < 3; i++)
        field_8c0[i] = 0;
    ok_8cc = 0;
    cancel_8d0 = 0;
    help_8d4 = 0;
    if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, 0x2d4, 0x1fa, "dlg_gam", 0xc362, 1))
        return;
    if (!Label_4A4570(this, &title_804, 0x24d7, 0x99, 0x21, 0x18b, 0x24, 1, 1, 1, 0))
        return;
    M_4A0890(parent->GetWidth_5C07A0() / 2 - 0x15e, parent->GetHeight_5C05A0() / 2 - 0xfa, 0x2d4, 0x1fa);
    if (!Label_4A4570(this, &text_808[0], 0x24df, 0x46, 0x50, 0x6e, 0x1e, 0xb, 0, 1, 0))
        return;
    int text;
    int y;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            text = 0x24d8;
            break;
        case 1:
            text = 0x24d9;
            break;
        case 2:
            text = 0x24da;
            break;
        default:
            text = 0x24d8;
            break;
        }
        y = i * 0x23 + 0x73;
        if (!Label_4A4570(this, &text_808[i + 1], text, 0x69, y, 0x6e, 0x1e, 0xb, 0, 1, 0))
            return;
        if (!Button_4A4270(this, &speed_818[i], 0x46, y, 0x1e, 0x1e, 0, 0))
            return;
    }
    for (i = 0; i < 3; i++)
        speed_818[i]->SetRadioGroup_4AF400(speed_818, 3);
    if (g_game_6645c4->gameMode_1D8 == 5 || g_game_6645c4->GetC9_421D50()) {
        for (i = 0; i < 3; i++)
            speed_818[i]->SetDisabled_4AF980(1);
    }
    speed_8e0 = g_game_6645c4->world_41C->game_speed_24;
    if (speed_8e0 == 2.0f)
        speed_818[2]->SelectRadio_4AF870();
    else if (speed_8e0 == 1.5f)
        speed_818[1]->SelectRadio_4AF870();
    else if (speed_8e0 == 1.0f)
        speed_818[0]->SelectRadio_4AF870();
    if (!Label_4A4570(this, &text_840[0], 0x24db, 0xd7, 0x4b, 0x6e, 0x28, 0xb, 0, 1, 1))
        return;
    if (!Label_4A4570(this, &text_840[1], 0x24dc, 0xf0, 0x73, 0x6e, 0x14, 0xb, 0, 1, 0))
        return;
    if (!Label_4A4570(this, &text_840[2], 0x24dd, 0xf0, 0xc3, 0x6e, 0x14, 0xb, 0, 1, 0))
        return;
    if (!Scroll_4A5640(this, &sound_84c, 0x64, 0xa, 0x14, 0xdc, 0x73, 0x14, 0x64))
        return;
    int dflt = 0x63;
    if (g_game_6645c4->music_84)
        sound_8d8 = ((S447E00Snd*)g_game_6645c4->music_84)->volume_254 / -100;
    else
        sound_8d8 = dflt;
    sound_84c->SetPos_4B8B20(sound_8d8);
    sound_8e8 = sound_8d8;
    if (!Label_4A4570(this, &text_850[0], 0x24de, 0x13b, 0x4b, 0x6e, 0x28, 0xb, 0, 1, 1))
        return;
    if (!Label_4A4570(this, &text_850[1], 0x24dc, 0x154, 0x73, 0x6e, 0x14, 0xb, 0, 1, 0))
        return;
    if (!Label_4A4570(this, &text_850[2], 0x24dd, 0x154, 0xc3, 0x6e, 0x14, 0xb, 0, 1, 0))
        return;
    if (!Scroll_4A5640(this, &music_85c, 0x64, 0xa, 0x14, 0x140, 0x73, 0x14, 0x64))
        return;
    if (g_game_6645c4->soundSystem_80)
        music_8dc = ((TPanel*)g_game_6645c4->soundSystem_80)->Get_4A2060() / -100;
    else
        music_8dc = dflt;
    music_85c->SetPos_4B8B20(music_8dc);
    music_8ec = music_8dc;
    if (!Label_4A4570(this, &text_860[0], 0x24f0, 0x19f, 0x4b, 0x6e, 0x28, 0xb, 0, 1, 1))
        return;
    if (!Label_4A4570(this, &text_860[1], 0x24f1, 0x1b8, 0x73, 0x6e, 0x14, 0xb, 0, 1, 0))
        return;
    if (!Label_4A4570(this, &text_860[2], 0x24f2, 0x1b8, 0xc3, 0x6e, 0x14, 0xb, 0, 1, 0))
        return;
    if (!Scroll_4A5640(this, &scroll_86c, 0x64, 0xa, 0x14, 0x1a4, 0x73, 0x14, 0x64))
        return;
    scroll_8e4 = g_game_6645c4->progInfo_24->scroll_8cc;
    scroll_86c->SetPos_4B8B20(scroll_8e4 - 10);
    if (!Label_4A4570(this, &text_824[0], 0x253d, 0x203, 0x4b, 0x6e, 0x28, 0xb, 0, 1, 1))
        return;
    for (i = 0; i < 3; i++) {
        if (!Label_4A4570(this, &text_824[i + 1], i + 0x253a, 0x22b, i * 0x23 + 0x73, 0x64, 0x1e, 0xb, 0, 1, 0))
            return;
        if (!Button_4A4270(this, &mouse_834[i], 0x208, i * 0x23 + 0x73, 0x1e, 0x1e, 0, 0))
            return;
    }
    for (i = 0; i < 3; i++)
        mouse_834[i]->SetRadioGroup_4AF400(mouse_834, 3);
    switch (g_game_6645c4->Get_421FB0()) {
    case 1:
        mouse_834[2]->SelectRadio_4AF870();
        break;
    case 2:
        mouse_834[1]->SelectRadio_4AF870();
        break;
    case 3:
        mouse_834[0]->SelectRadio_4AF870();
        break;
    default:
        mouse_834[0]->SelectRadio_4AF870();
        break;
    }
    if (!Label_4A4570(this, &text_870[0], 0x24e0, 0x46, 0xdc, 0xc8, 0x1e, 0xb, 0, 1, 0))
        return;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            text = 0x24e8;
            break;
        case 1:
            text = 0x24e9;
            break;
        case 2:
            text = 0x24ee;
            break;
        }
        y = i * 0x23 + 0xff;
        if (!Label_4A4570(this, &text_870[i + 1], text, 0x69, y, 0x64, 0x1e, 0xb, 0, 1, 0))
            return;
        if (!Button_4A4270(this, &size_884[i], 0x46, y, 0x1e, 0x1e, 0, 0))
            return;
    }
    for (i = 0; i < 3; i++)
        size_884[i]->SetRadioGroup_4AF400(size_884, 3);
    switch (g_game_6645c4->progInfo_24->width_8f4) {
    case 0x320:
        size_884[0]->SelectRadio_4AF870();
        break;
    case 0x400:
        size_884[1]->SelectRadio_4AF870();
        break;
    case 0x500:
        size_884[2]->SelectRadio_4AF870();
        break;
    }
    if (!((TDrawSystem*)field_20->DrawSystem_0)->HasMode_45E2C0(0x320, 0, 8))
        size_884[0]->SetDisabled_4AF980(1);
    if (!((TDrawSystem*)field_20->DrawSystem_0)->HasMode_45E2C0(0x400, 0, 8))
        size_884[1]->SetDisabled_4AF980(1);
    if (!((TDrawSystem*)field_20->DrawSystem_0)->HasMode_45E2C0(0x500, 0, 8))
        size_884[2]->SetDisabled_4AF980(1);
    if (!Label_4A4570(this, &text_894[0], 0x24ea, 0xdc, 0xdc, 0xd2, 0x1e, 0xb, 0, 1, 0))
        return;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            if (!Label_4A4570(this, &text_894[1], 0x24eb, 0xff, 0xff, 0x78, 0x1e, 0xb, 0, 1, 0))
                return;
        } else {
            if (!Label_4A4570(this, &text_894[i + 1], 0x24ec, 0xff, i * 0x23 + 0xff, 0x78, 0x1e,
                              0xb, 0, 1, 0))
                return;
        }
        if (!Button_4A4270(this, &hotkey_8a0[i], 0xdc, i * 0x23 + 0xff, 0x1e, 0x1e, 0, 0))
            return;
    }
    for (i = 0; i < 2; i++)
        hotkey_8a0[i]->SetRadioGroup_4AF400(hotkey_8a0, 2);
    if (g_game_6645c4->progInfo_24->mode_8e0 == 2)
        hotkey_8a0[0]->SelectRadio_4AF870();
    else
        hotkey_8a0[1]->SelectRadio_4AF870();
    if (!Check_4A4010(this, &check_8ac, 0x168, 0xe4, 0x1c, 0x1c, 0, 0))
        return;
    if (!Label_4A4570(this, &text_8a8, 0x24ed, 0x186, 0xe4, 0xd2, 0x1c, 0xb, 0, 1, 1))
        return;
    if (g_game_6645c4->field_1C90)
        check_8ac->SetState_F4(1);
    if (!Add_4A3D40(this, &ok_8cc, 0xfa1, 0, 0xaa, 0x186, 0xaa, 0x1e, 0, 0, 0))
        return;
    if (!Add_4A3D40(this, &cancel_8d0, 0xfa2, 0, 0x168, 0x186, 0xaa, 0x1e, 0, 0, 0))
        return;
    if (!Add_4A3D40(this, &help_8d4, 0x4d02, 0, 0x168, 0x120, 0xd2, 0x1e, 0, 0, 0))
        return;
    TButtonPanel* c = cancel_8d0;
    c->hotkey_2a8 = 0x1b;
    c->hotkeyShift_2ac = 0;
    c->hotkeyCtrl_2b0 = 0;
    c->hotkeyAlt_2b4 = 0;
    SetCurrChild_4A1DD0(ok_8cc);
    TButtonPanel* list[10];
    list[0] = ok_8cc;
    list[1] = cancel_8d0;
    list[2] = help_8d4;
    Link_4A1FF0(list, 3);
    SetInt_4A38F0(0);
}
#endif
MATCH_FUNC(0x448940)
TRIBE_Dialog_Config* TRIBE_Dialog_Config::D_448940(int flags)
{
    ((Td448960*)this)->Other_448960();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#ifndef MATCHED_NATIVE
// 0x448960 — TRIBE_Dialog_Config destructor body: drop every child panel group
// (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B448960_4B11A0 {
public:
    virtual void vslot_00();
    ~B448960_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x804 - 4];
};
class C_vt61EEA0_448960 : public B448960_4B11A0 {
public:
    void* f_804;
    void* a_808[4];
    void* a_818[3];
    void* a_824[4];
    void* a_834[3];
    void* a_840[3];
    void* f_84c;
    void* a_850[3];
    void* f_85c;
    void* a_860[3];
    void* f_86c;
    void* a_870[5];
    void* a_884[4];
    void* a_894[3];
    void* a_8a0[2];
    void* f_8a8;
    void* f_8ac;
    void* a_8b0[4];
    void* a_8c0[3];
    void* f_8cc;
    void* f_8d0;
    void* f_8d4;
    virtual void vslot_00();
    ~C_vt61EEA0_448960();
};
MATCH_FUNC(0x448960)
C_vt61EEA0_448960::~C_vt61EEA0_448960()
{
    int i;
    Destroy_4A2120(&f_804);
    for (i = 0; i < 4; i++)
        Destroy_4A2120(&a_808[i]);
    for (i = 0; i < 3; i++)
        Destroy_4A2120(&a_818[i]);
    for (i = 0; i < 4; i++)
        Destroy_4A2120(&a_824[i]);
    for (i = 0; i < 3; i++)
        Destroy_4A2120(&a_834[i]);
    for (i = 0; i < 3; i++)
        Destroy_4A2120(&a_840[i]);
    Destroy_4A2120(&f_84c);
    for (i = 0; i < 3; i++)
        Destroy_4A2120(&a_850[i]);
    Destroy_4A2120(&f_85c);
    for (i = 0; i < 3; i++)
        Destroy_4A2120(&a_860[i]);
    Destroy_4A2120(&f_86c);
    for (i = 0; i < 5; i++)
        Destroy_4A2120(&a_870[i]);
    for (i = 0; i < 4; i++)
        Destroy_4A2120(&a_884[i]);
    for (i = 0; i < 3; i++)
        Destroy_4A2120(&a_894[i]);
    for (i = 0; i < 2; i++)
        Destroy_4A2120(&a_8a0[i]);
    Destroy_4A2120(&f_8a8);
    Destroy_4A2120(&f_8ac);
    for (i = 0; i < 4; i++)
        Destroy_4A2120(&a_8b0[i]);
    for (i = 0; i < 3; i++)
        Destroy_4A2120(&a_8c0[i]);
    Destroy_4A2120(&f_8cc);
    Destroy_4A2120(&f_8d0);
    Destroy_4A2120(&f_8d4);
}
#endif
#ifndef MATCHED_NATIVE
// 0x448B70 — Config Dialog notify (slot +0xC4): OK applies hotkeys, the
// check box, game speed, mouse buttons, volumes and the screen size, then
// returns to the game screen (or the main menu); the sliders apply volume
// and scroll speed live; Cancel restores the values saved on open; Help
// opens the options (hotkey) screen. The radio-button checks are six
// separate `return 1` ifs: one || condition makes a single return block
// with six jumps, which cross-jumping merges into Help's return instead of
// the music slider's.
#include "ui/S498DC0.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_cluster_4BDE90.hpp"
#include "sim/C_cluster_5200F0.hpp"
#include "sim/C_vt62AAE0.hpp"
#include "ui/C_vt6213C0.hpp"
#include <stdio.h>
extern int g_6542c0;
extern unsigned char g_6645d8;
extern void* g_66451c;
MATCH_FUNC(0x448B70)
int TRIBE_Dialog_Config::Notify_448B70(TPanel* who, int code, int a3, int a4)
{
    if (who) {
        if (who == ok_8cc && code == 1) {
            if (field_800 == 0) {
                if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                    g_game_6645c4->Hook_41F730(0, 0);
                if (hotkey_8a0[0]->GetState_4AF9F0())
                    g_game_6645c4->progInfo_24->mode_8e0 = 2;
                else
                    g_game_6645c4->progInfo_24->mode_8e0 = 1;
                g_game_6645c4->slot86_4378C0();
                if (check_8ac->GetState_4AF9F0())
                    g_game_6645c4->field_1C90 = 1;
                else
                    g_game_6645c4->field_1C90 = 0;
                if (g_game_6645c4->gameMode_1D8 != 5) {
                    float speed = 0;
                    if (speed_818[0]->GetState_4AF9F0())
                        speed = 1.0f;
                    else if (speed_818[1]->GetState_4AF9F0())
                        speed = 1.5f;
                    else if (speed_818[2]->GetState_4AF9F0())
                        speed = 2.0f;
                    if (g_6542c0 && speed != 0.0f && speed != speed_8e0) {
                        if (g_game_6645c4->Get9AA_4217C0()) {
                            char buf[256];
                            sprintf(buf, GetString_4A2180(0xbf3),
                                    g_comm_handler_664520->PlayerName_42DB70(g_comm_handler_664520->GetMe_42D470()));
                            g_comm_handler_664520->ChatToAll_42A6A0(buf);
                        }
                        ((TRIBE_Command*)g_game_6645c4->world_41C->sim_68)->SendSpeed_58DF50(*(int*)&speed);
                        if (g_game_6645c4->Get9A9_4217B0())
                            g_game_6645c4->Set108C_421CE0(speed);
                    }
                }
                if (mouse_834[0]->GetState_4AF9F0())
                    g_game_6645c4->M_421F90(3);
                else if (mouse_834[1]->GetState_4AF9F0())
                    g_game_6645c4->M_421F90(2);
                else if (mouse_834[2]->GetState_4AF9F0())
                    g_game_6645c4->M_421F90(1);
                if (g_game_6645c4->world_41C->map_34)
                    g_game_6645c4->world_41C->map_34->Flush_482F10();
                if (g_game_6645c4->slot_011())
                    ((TPanel*)g_game_6645c4->slot_011())->SetRedraw_20(2);
                if (sound_8e8 != sound_8d8) {
                    ProgInfo* cfg = g_game_6645c4->progInfo_24;
                    if (sound_8e8 >= 0x63) {
                        if (cfg->sound_8a4) {
                            cfg->sound_8a4 = 0;
                            g_game_6645c4->ShutdownMusic_064();
                        }
                    } else if (!cfg->sound_8a4) {
                        cfg->sound_8a4 = 1;
                        ((S4BDF50*)g_66451c)->WriteInt_4BDF50(1, (int)"Music Volume", sound_8e8 * 100);
                        g_game_6645c4->SetupMusic_41E2D0();
                        TMusic_System* snd = (TMusic_System*)g_game_6645c4->music_84;
                        if (snd) {
                            if (snd->mode_104 == 1)
                                snd->PlayRange_499020(2, snd->track_count_248, 1, 0, 0);
                            else if (snd->mode_104 == 2)
                                snd->PlayRange_499020(1, snd->track_count_248, 1, 0, 0);
                        }
                    }
                    if (g_game_6645c4->soundSystem_80)
                        ((S520410*)g_game_6645c4->soundSystem_80)->M_520410(music_8ec * -100, 1);
                }
                int w;
                int h;
                if (size_884[0]->GetState_4AF9F0()) {
                    w = 0x320;
                    h = 0x258;
                } else if (size_884[1]->GetState_4AF9F0()) {
                    w = 0x400;
                    h = 0x300;
                } else if (size_884[2]->GetState_4AF9F0()) {
                    w = 0x500;
                    h = 0x400;
                } else {
                    w = 0x320;
                    h = 0x258;
                }
                g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
                SetActive_14(0);
                Teardown_4A2C70();
                if (!g_6645d8) {
                    if (w != 0x640 && !g_game_6645c4->M_422180((int)"FORCE800"))
                        g_game_6645c4->M_421F60(w, h);
                    else {
                        ProgInfo* cfg = g_game_6645c4->progInfo_24;
                        cfg->width_8f4 = w;
                        cfg->height_8fc = h;
                    }
                }
            } else
                g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Config Dialog");
            return 1;
        }
        if (who == speed_818[0] && code == 1)
            return 1;
        if (who == speed_818[1] && code == 1)
            return 1;
        if (who == speed_818[2] && code == 1)
            return 1;
        if (who == size_884[0])
            return 1;
        if (who == size_884[1])
            return 1;
        if (who == size_884[2])
            return 1;
        if (who == sound_84c && code == 4) {
            sound_8e8 = a3;
            if (g_game_6645c4->music_84) {
                ((TMusic_System*)g_game_6645c4->music_84)->SetVolume_498E00(a3 * -100, 1);
                if (g_game_6645c4->soundSystem_80)
                    ((S520410*)g_game_6645c4->soundSystem_80)->M_520410(music_8ec * -100, 1);
            }
            return 1;
        }
        if (who == music_85c && code == 4) {
            music_8ec = a3;
            if (g_game_6645c4->soundSystem_80)
                ((S520410*)g_game_6645c4->soundSystem_80)->M_520410(a3 * -100, 1);
            return 1;
        }
        if (who == scroll_86c && code == 4) {
            ProgInfo* cfg = g_game_6645c4->progInfo_24;
            cfg->scroll_8cc = a3 + 10;
            cfg->stepDiv_8d4 = a3 + 10;
        } else if (who == cancel_8d0 && code == 1) {
            if (g_game_6645c4->music_84)
                ((TMusic_System*)g_game_6645c4->music_84)->SetVolume_498E00(sound_8d8 * -100, 1);
            if (g_game_6645c4->soundSystem_80)
                ((S520410*)g_game_6645c4->soundSystem_80)->M_520410(music_8dc * -100, 1);
            ProgInfo* cfg = g_game_6645c4->progInfo_24;
            cfg->scroll_8cc = scroll_8e4;
            cfg->stepDiv_8d4 = scroll_8e4;
            if (field_800 == 0) {
                if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                    g_game_6645c4->Hook_41F730(0, 0);
                g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
                SetActive_14(0);
            } else
                g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Config Dialog");
            return 1;
        } else if (who == help_8d4 && code == 1) {
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Config Dialog");
            new TRIBE_Screen_Options(1);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Options", 0);
            return 1;
        }
    }
    return Forward_4A1BE0(who, code, a3, a4);
}
#endif
#ifndef MATCHED_NATIVE
// 0x44BD30 — TRIBE_Dialog_Menu constructor ("Menu Dialog", dlg_men.sin): pick the
// optional rows from the game state (multiplayer / scenario / host flags),
// centre the 316x326 frame, then one 220x30 button per row from y (0x18,
// shrunk per hidden row), Esc on the last one, focus the first, tab ring,
// 0x4A38F0(0).
// WIP: register choice only: the original keeps all four flags on the stack and 0 in
// ebx (cmp byte [..], bl; push ebx); ours puts the mp flag in ebx and pushes immediate 0.
// Tried struct/array flags, init orders, if/else for the ternary, short n.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
#include "sim/C_vt62C1E0.hpp"
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"
#include "engine-late/C_vt62D238.hpp"
class B44BD30_4B0F30 {
public:
    B44BD30_4B0F30(char* name);   // 0x4B0F30
    ~B44BD30_4B0F30();            // 0x4B11A0
    char pad_00[0x800];
};
class C_vt61F5B8_44BD30 : public B44BD30_4B0F30 {
public:
    TButtonPanel* f_800[11];
    C_vt61F5B8_44BD30(TPanel* parent);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    void M_4A0890(int x, int y, int w, int h);
    int Add_4A3D40(void* parent, TButtonPanel** out, int text, int text2, int x, int y, int w,
                   int h, int a9, int a10, int id);
    void SetCurrChild_4A1DD0(TButtonPanel* child);
    void Link_4A1FF0(TButtonPanel** list, short n);
    void SetInt_4A38F0(int v);
};
// WIP: 36 instructions differ (was 83; permute: moved M_4A0890 call after y computation / n declaration swap). Left: remaining register/scheduling differences.
// blk-near 2026-12-18: 3 tries + guided_search (no improvement), best blk 36 (baseline), no drop.
// Tried move M_4A0890 before y init/computation (69), declare y before call assign after (83), move call after y=0x18 before Get9AA (85); guided_search 36 -> 36.
// 2026-12-21: the binary calls M_4A0890 (pushes 0x146/0x13c first) BEFORE the y computation
// (`mov ebp,0x18; call Get9AA` follows it); ours computes y first. Moving the y block after
// M_4A0890 gives the original's code but mp (prio -15) then beats #0 (-16) for ebx (blk 69).
// raforce: that moved version with `_mp$=-20` is a MATCH (whatif.sh). `y = 0x3b; if (mp) y = 0x29;`
// gets the allocation right (blk 9) but branches instead of the neg/sbb/and/add select; every
// select form (ternary, if/else, !mp, inline helper) keeps mp at -15. Tried named Setup/M args,
// memset, an `ok` local: no. Needs mp -2 (or #0 +2) with the ternary kept.
// 2026-12-21 wave 3: MATCH. M_4A0890 before y (binary order) plus the current player named
// (`T41F840Player* p = CurrentPlayer(); if (!p->field_a2)`) in any two of the mp/save/quit
// tests: each named player adds a range to a block where mp is only live through and #0 is
// referenced (c0, no saving), so mp drops by 1 per site (-15 -> -17) while #0 stays at -16.
MATCH_FUNC(0x44BD30)
C_vt61F5B8_44BD30::C_vt61F5B8_44BD30(TPanel* parent)
    : B44BD30_4B0F30("Menu Dialog")
{
    *(int*)this = 0x61f5b8;
    int mp = 0;
    int scen = 0;
    int save = 0;
    int quit = 1;
    if (g_game_6645c4->Get9AA_4217C0()) {
        T41F840Player* p1 = g_game_6645c4->CurrentPlayer_41F840();
        if (!p1->field_a2)
            mp = 1;
    }
    if (g_game_6645c4->Get9AA_4217C0()
        && (g_game_6645c4->world_41C->game_state_29 || g_game_6645c4->CurrentPlayer_41F840()->field_a2
            || g_comm_handler_664520->cmdLog_1610->playing_4 > 0))
        scen = 1;
    if (g_game_6645c4->Get9AA_4217C0()) {
        T41F840Player* p3 = g_game_6645c4->CurrentPlayer_41F840();
        if (!p3->field_a2)
            save = 1;
    }
    if (g_game_6645c4->Get9AA_4217C0()) {
        T41F840Player* p4 = g_game_6645c4->CurrentPlayer_41F840();
        if (p4->field_a2)
            quit = 0;
    }
    for (int i = 0; i < 11; i++)
        f_800[i] = 0;
    if (!Setup_4B0FA0(parent->GetRenderArea_460650(), parent, 0x13c, 0x146, "dlg_men.sin", 0xc35f, 1))
        return;
    M_4A0890(parent->GetWidth_5C07A0() / 2 - 0x8c, parent->GetHeight_5C05A0() / 2 - 0xa3, 0x13c, 0x146);
    int n = 0;
    int y = 0x18;
    if (g_game_6645c4->Get9AA_4217C0()) {
        y = mp ? 0x29 : 0x3b;
        if (!save)
            y += 0x11;
    }
    if (scen)
        y -= 0x11;
    if (save)
        y -= 0x11;
    if (!Add_4A3D40(this, &f_800[n++], 0x2439, 0, 0x26, y, 0xdc, 0x1e, 0, 0, 4))
        return;
    y += 0x2d;
    if (mp) {
        if (!Add_4A3D40(this, &f_800[n++], 0x2440, 0, 0x26, y, 0xdc, 0x1e, 0, 0, 0xc))
            return;
        y += 0x23;
    }
    if (scen) {
        if (!Add_4A3D40(this, &f_800[n++], 0x2437, 0, 0x26, y, 0xdc, 0x1e, 0, 0, 7))
            return;
        y += 0x23;
    }
    if (quit) {
        if (!Add_4A3D40(this, &f_800[n++], 0x2438, 0, 0x26, y, 0xdc, 0x1e, 0, 0, 1))
            return;
        y += 0x23;
    }
    if (save) {
        if (!Add_4A3D40(this, &f_800[n++], 0x2448, 0x2438, 0x26, y, 0xdc, 0x1e, 0, 0, 0xd))
            return;
        y += 0x23;
    }
    if (g_game_6645c4->Get9A9_4217B0()) {
        if (!Add_4A3D40(this, &f_800[n++], 0x243c, 0, 0x26, y, 0xdc, 0x1e, 0, 0, 3))
            return;
        y += 0x23;
        if (!Add_4A3D40(this, &f_800[n++], 0x243f, 0, 0x26, y, 0xdc, 0x1e, 0, 0, 0xb))
            return;
        y += 0x23;
    }
    if (!Add_4A3D40(this, &f_800[n++], 0x243a, 0, 0x26, y, 0xdc, 0x1e, 0, 0, 5))
        return;
    y += 0x23;
    if (!Add_4A3D40(this, &f_800[n++], 0x23f9, 0, 0x26, y, 0xdc, 0x1e, 0, 0, 0xa))
        return;
    y += 0x2d;
    if (!Add_4A3D40(this, &f_800[n++], 0x243b, 0, 0x26, y, 0xdc, 0x1e, 0, 0, 6))
        return;
    TButtonPanel* last = f_800[n - 1];
    last->hotkey_2a8 = 0x1b;
    last->hotkeyShift_2ac = 0;
    last->hotkeyCtrl_2b0 = 0;
    last->hotkeyAlt_2b4 = 0;
    SetCurrChild_4A1DD0(f_800[0]);
    Link_4A1FF0(f_800, n);
    SetInt_4A38F0(0);
}
#endif
MATCH_FUNC(0x44C150)
TRIBE_Dialog_Menu* TRIBE_Dialog_Menu::D_44C150(int flags)
{
    ((Td44c170*)this)->Other_44c170();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#ifndef MATCHED_NATIVE
// 0x44C170 — TRIBE_Dialog_Menu destructor body: drop the eleven child panels at
// +0x800 (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B44C170_4B11A0 {
public:
    virtual void vslot_00();
    ~B44C170_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x800 - 4];
};
class C_vt61F5B8_44C170 : public B44C170_4B11A0 {
public:
    void* f_800[11];
    virtual void vslot_00();
    ~C_vt61F5B8_44C170();
};
MATCH_FUNC(0x44C170)
C_vt61F5B8_44C170::~C_vt61F5B8_44C170()
{
    for (int i = 0; i < 11; i++)
        Destroy_4A2120(&f_800[i]);
}
#endif

#ifndef MATCHED_NATIVE
// 0x44C1E0 — menu button handler: save (1, 13 = save and quit; the
// multiplayer save screen outside 0x4217B0 mode), load (2), quit-and-load
// (3), back to the game (8), quit (4), options (5, 0x447E00), achievements
// (7), help (10, 0x446EA0), restart (11), resume (6), resign (12); every
// screen built with new (EH states 0..7).
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_scr_game.hpp"
extern int g_74067C;
class T44C1E0Load { public: T44C1E0Load(int a1, int a2, int a3, int a4); char pad_00[0xa18]; };  // 0x504EB0
class T44C1E0Opts { public: T44C1E0Opts(int a1, TPanel* parent); char pad_00[0x8f0]; };     // 0x447E00
class T44C1E0Ach { public: T44C1E0Ach(char* title, int a2); char pad_00[0xc9c]; };              // 0x4CFC10
class T44C1E0Help { public: T44C1E0Help(TPanel* parent); char pad_00[0x83c]; };             // 0x446EA0
class T44C1E0MpSave { public: T44C1E0MpSave(char* name, int quit); char pad_00[0xa10]; };       // 0x4FFE70
MATCH_FUNC(0x44C1E0)
int TRIBE_Dialog_Menu::Notify_44C1E0(TPanel* who, int code, int id, int id2)
{
    if (who && code == 1) {
        if (id == 1 || id == 0xd) {
            if (g_game_6645c4->Get9A9_4217B0()) {
                new T44C1E0Load(0, 0, 0, 0);
                g_panel_system_66ea48.SetCurrentPanel_49F770("Save Game Screen", 0);
                g_panel_system_66ea48.DestroyPanel_49F960("Menu Dialog");
            } else {
                char name[260];
                strcpy(name, g_comm_handler_664520->text_26cc);
                int len = strlen(name);
                name[len - 4] = 0;
                T44C1E0MpSave* s;
                if (g_comm_handler_664520->validSave_26c8)
                    s = new T44C1E0MpSave(name, id == 0xd);
                else
                    s = new T44C1E0MpSave(0, id == 0xd);
                if (s) {
                    g_panel_system_66ea48.SetCurrentPanel_49F770("Multiplayer Save Game Screen", 0);
                    g_panel_system_66ea48.DestroyPanel_49F960("Menu Dialog");
                }
            }
            return 1;
        }
        if (id == 2) {
            new T44C1E0Load(1, 0, 0, 0);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Save Game Screen", 0);
            return 1;
        }
        if (id == 3) {
            TPanel* p = parent_40;
            g_panel_system_66ea48.DestroyPanel_49F960("Menu Dialog");
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            ((TEasy_Panel*)p)->YesNoBoxId_4A5E50(0xc1c, "QuitAndLoadDialog", 0x1c2, 0x64);
            return 1;
        }
        if (id == 8) {
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Menu Dialog");
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            return 1;
        }
        if (id == 4) {
            g_74067C = 1;
            TPanel* p = parent_40;
            g_panel_system_66ea48.DestroyPanel_49F960("Menu Dialog");
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            ((TEasy_Panel*)p)->YesNoBoxId_4A5E50(0xc1d, "QuitGameDialog", 0x1c2, 0x64);
            return 1;
        }
        if (id == 5) {
            TPanel* p = parent_40;
            g_panel_system_66ea48.DestroyPanel_49F960("Menu Dialog");
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            new T44C1E0Opts(0, p);
            return 1;
        }
        if (id == 7) {
            g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
            g_game_6645c4->M_421F40();
            if (!g_game_6645c4->world_41C->slot_0d8())
                new T44C1E0Ach(GetString_4A2180(0x269e), 0);
            else
                new T44C1E0Ach(GetString_4A2180(0x269e), 1);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Achievements Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Menu Dialog");
            return 1;
        }
        if (id == 0xa) {
            TPanel* p = parent_40;
            g_panel_system_66ea48.DestroyPanel_49F960("Menu Dialog");
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            new T44C1E0Help(p);
            return 1;
        }
        if (id == 0xb) {
            TPanel* p = parent_40;
            g_panel_system_66ea48.DestroyPanel_49F960("Menu Dialog");
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            if (((TRIBE_Screen_Game*)p)->HelpActive_4E85F0()) {
                ((TEasy_Panel*)p)->YesNoBoxId_4A5E50(0x2f44, "RestartReplayDlg", 0x1c2, 0x64);
                return 1;
            }
            ((TEasy_Panel*)p)->YesNoBoxId_4A5E50(0xc1e, "RestartDialog", 0x1c2, 0x64);
            return 1;
        }
        if (id == 6) {
            if (g_game_6645c4->Get9A9_4217B0() == 1 && !g_game_6645c4->field_B3C)
                g_game_6645c4->Hook_41F730(0, 0);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Menu Dialog");
            return 1;
        }
        if (id == 0xc) {
            TPanel* p = parent_40;
            g_panel_system_66ea48.DestroyPanel_49F960("Menu Dialog");
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            ((TEasy_Panel*)p)->YesNoBoxId_4A5E50(0xc1f, "ResignDialog", 0x1c2, 0x64);
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, id, id2);
}
#endif

MATCH_FUNC(0x45BDA0)
TRIBE_Dialog_Vote* TRIBE_Dialog_Vote::D_45BDA0(int flags)
{
    ((Td45c8b0*)this)->Other_45c8b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4A0890)
void TPanel::M_4A0890(int a1, int a2, int a3, int a4)
{
    SetPositioning_18(0, a1, a2, 0, 0, a3, a3, a4, a4, 0, 0, 0, 0);
}

MATCH_FUNC(0x4A07A0)
void TPanel::SetActive_4A07A0(int v)
{
    if (active_6c == v)
        return;
    active_6c = v;
    if (v != 0) {
        SetRedraw_20(1);
        return;
    }
    this->Hook_4A1CD0();
    if (parent_40)
        parent_40->SetRedraw_20(1);
}

MATCH_FUNC(0x4A0C60)
void TPanel::M_4A0C60()
{
    TDrawArea* sub = render_area_20;
    need_redraw_38 = 0;
    if (sub->DC_38)
        g_61C06C(sub->DC_38, 0);
    render_area_20->SetClipRect_460660(0);
    need_restore_f7 = 0;
}

MATCH_FUNC(0x407C00)
int TRIBE_Screen_Options::Nop_407C00(int a, int b)
{
    (void)a; (void)b;
    return 0;
}

MATCH_FUNC(0x407C10)
int TRIBE_Screen_Options::Nop_407C10(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return 0;
}

MATCH_FUNC(0x4237A0)
void TRIBE_Screen_Options::Nop_4237A0()
{
}

MATCH_FUNC(0x4364F0)
int TRIBE_Screen_Options::Nop_4364F0(int a, int b)
{
    (void)a; (void)b;
    return 0;
}

MATCH_FUNC(0x4474F0)
int TRIBE_Screen_Options::GetDesignH_4474F0()
{
    return design_h_FC;
}

MATCH_FUNC(0x447500)
int TRIBE_Screen_Options::GetDesignW_447500()
{
    return design_w_F8;
}

// 0x4A0B10 — slot +0x38: draw offset by (dx, dy) into the given rect: shift
// +0x0C/+0x10, swap the +0x24 rect for *rect around the draw slot (+0x30),
// then restore both.
MATCH_FUNC(0x4A0B10)
void TPanel::M_4A0B10(int dx, int dy, int* rect)
{
    x_0c += dx;
    y_10 += dy;
    TRect saved = *(TRect*)clip_rect_24;
    *(TRect*)clip_rect_24 = *(TRect*)rect;
    Draw_30();
    *(TRect*)clip_rect_24 = saved;
    x_0c -= dx;
    y_10 -= dy;
}

MATCH_FUNC(0x4A0BB0)
void TPanel::M_4A0BB0(int* rect)
{
    draw_rect2_f6 = 1;
    DrawBackground_34(rect);
    draw_rect2_f6 = 0;
}

// 0x4A0BE0 — slot +0x40: the +0x38 offset draw with +0xF6 set.
MATCH_FUNC(0x4A0BE0)
void TPanel::M_4A0BE0(int dx, int dy, int* rect)
{
    draw_rect2_f6 = 1;
    DrawOffset_38(dx, dy, rect);
    draw_rect2_f6 = 0;
}

class T4A0C90Surface {
public:
    void Present_45EF10(int* rect);
};
extern "C" __declspec(dllimport) int __stdcall ValidateRect(void* hwnd, int* rect);

// 0x4A0C90 — slot +0x44: for an active visible panel with a draw area,
// present the +0x24 rect (0x45EF10 on the area's surface) and validate it
// in the area's window.
MATCH_FUNC(0x4A0C90)
void TPanel::Present_4A0C90()
{
#ifndef MATCHED_NATIVE
    if (render_area_20 && visible_70 && active_6c) {
        ((T4A0C90Surface*)render_area_20->DrawSystem_0)->Present_45EF10(clip_rect_24);
        ValidateRect(render_area_20->Wnd_4, clip_rect_24);
    }
#endif
}

// 0x4A1500 — slot +0x58 (key): inactive panels ignore it; offer it to the
// children (tail back), then slot +0xBC; an unhandled plain Tab moves the
// parent's current child to the +0x60 (shift) / +0x64 tab neighbour.
// WIP: register roles only (orig: this in ebp, alt/ctrl in edi/ebx, a4 read
// from the stack until after the child loop; ours keeps a4 in ebp and this
// spilled). Same family as 0x4A15B0. Tried a post-loop a4 copy.
// 2026-12-17 prio hits: this is split after pass 0 (piece 52 vs ctrl 50 in pass 1); 6 source forms (t both
// arms, parent local, one r, inverted tab test, node local): no move.
// 2026-12-21 wave 3: prio log: this 45 (the child-loop call block, N=9 bw=2, costs it -18 as
// live-through) under a5 48 / a4 46; prioscan `_this$=50` is a MATCH. A parent local, if/else t,
// an inverted early return, a callee local, while loop: no priority moves (all fold).
WIP_FUNC(0x4A1500)
int TPanel::Key_4A1500(unsigned a4, int a5, int alt, int ctrl, int shift)
{
    if (!have_focus_78)
        return 0;
    for (T4A2280Node* n = last_child_5c; n; n = n->field_4) {
        int r = n->field_0->Key_58(a4, a5, alt, ctrl, shift);
        if (r)
            return r;
    }
    int r = OwnKey_BC(a4, a5, alt, ctrl, shift);
    if (r)
        return r;
    if (!alt && !ctrl && a4 == 9 && tab_stop_74 && parent_40) {
        TPanel* t = (TPanel*)(shift ? tab_prev_60 : tab_next_64);
        if (t) {
            parent_40->SetCurrChild_4A1DD0(t);
            return 1;
        }
    }
    return 0;
}

// 0x4A15B0 — slot +0x5C (char): inactive (+0x78 clear) panels ignore it;
// offer it to the children from the +0x5C tail back, else to slot +0xC0.
// WIP: only the a4/a5 registers swap (original edi=a4, ebx=a5); for/while,
// cached child, local copies in both orders and permute.py did not flip it.
// W7: ralog: a5 and a4 tie on prio (26); a5 is loaded first at loop entry so it
// gets the higher tie and edi. int/unsigned param types, while loop, hoisted
// node, a 1..20 symbol pad: no change.
// W12: raforce `_a4$=27` gives the original registers (edi=a4, ebx=a5) but the loads stay a5-first
// (IL order of the right-to-left pushes); the original references a4 first.
WIP_FUNC(0x4A15B0)
int TPanel::Char_4A15B0(unsigned a4, int a5)
{
    if (!have_focus_78)
        return 0;
    for (T4A2280Node* n = last_child_5c; n; n = n->field_4) {
        int r = n->field_0->Char_5C(a4, a5);
        if (r)
            return r;
    }
    return OwnChar_C0(a4, a5);
}

// 0x4A1600 — slot +0x88: inactive panels ignore it; offer it to the children
// (tail back), else to slot +0x8C.
MATCH_FUNC(0x4A1600)
int TPanel::M_4A1600(unsigned msg, unsigned w, int l)
{
    if (!have_focus_78)
        return 0;
    for (T4A2280Node* n = last_child_5c; n; n = n->field_4) {
        int r = n->field_0->slot_34(msg, w, l);
        if (r)
            return r;
    }
    return slot_35(msg, w, l);
}

// 0x4A1660 — slot +0x80: same shape with child slot +0x80 / own +0x84.
MATCH_FUNC(0x4A1660)
int TPanel::M_4A1660(unsigned msg, unsigned w, int l)
{
    if (!have_focus_78)
        return 0;
    for (T4A2280Node* n = last_child_5c; n; n = n->field_4) {
        int r = n->field_0->Wheel_80(msg, w, l);
        if (r)
            return r;
    }
    return slot_33(msg, w, l);
}

MATCH_FUNC(0x4A2040)
void TPanel::SetTabLinks_4A2040(int a, int b)
{
    tab_prev_60 = a;
    tab_next_64 = b;
    tab_stop_74 = 1;
}

MATCH_FUNC(0x4A22F0)
void TPanel::Get_4A22F0(int* out)
{
    out[0] = rect_l_90;
    out[1] = rect_t_94;
    out[2] = rect_r_98;
    out[3] = rect_b_9c;
}

// 0x4A2320 — slot +0xF0: point query default: outside (slot +0xCC) gives 0;
// inside clears *a3/*a4, sets *a6 = -1, empties a7 and returns 1.
MATCH_FUNC(0x4A2320)
int TPanel::M_4A2320(int x, int y, int* a3, int* a4, int a5, int* a6,
                         char* a7, int a8)
{
    if (!Contains_CC(x, y))
        return 0;
    *a3 = 0;
    *a4 = 0;
    *a6 = -1;
    if (a7)
        *a7 = 0;
    return 1;
}

// 0x4A2F90 — panel_ez::draw_background(alt). Open the draw cycle (slot +0x28),
// then either draw the +0x480 shape (alt set and a shape present: at the
// panel origin, centred or tiled per +0x31C, after an optional +0x469 fill
// when +0x38 is 2) or the +0x20C/+0x208 picture (fill with +0x469/+0x468
// first when there is no picture or +0x38 is 2; blit at origin/centred/tiled
// and remap through +0x460 when alt is set). A +0x320/+0x324 panel gets the
// six-colour bevel at +0x328. Closes with slot +0x2C. w/h/x/y are shared
// function-scope locals: per-branch locals give a different frame layout.
MATCH_FUNC(0x4A2F90)
void TEasy_Panel::DrawBackground_4A2F90(int alt)
{
    TShape* pic;
    int w;
    int h;
    int x;
    int y;

    BeginDraw_28(0);
    if (alt && bg_shape_480)
    {
        if (need_redraw_38 == 2 && draw_fill_320)
            render_area_20->Fill_460180(clip_rect_24, fill_color_alt_469);
        w = bg_shape_480->field_18;
        h = bg_shape_480->field_1c;
        switch (bg_mode_31C)
        {
        case 0:
            bg_shape_480->Blt_460880(render_area_20, x_0c, y_10, 0, 0);
            break;
        case 1:
            bg_shape_480->Blt_460880(render_area_20, (short)(x_0c + (width_14 / 2 - w / 2)),
                                (short)(y_10 + (height_18 / 2 - h / 2)), 0, 0);
            break;
        case 2:
            for (y = 0; y <= height_18; y += h)
                for (x = 0; x <= width_14; x += w)
                    bg_shape_480->Blt_460880(render_area_20, x_0c + x, y_10 + y, 0, 0);
            break;
        }
    }
    else
    {
        if (alt && bg_pic_alt_20C)
            pic = bg_pic_alt_20C;
        else
            pic = bg_pic_208;
        if (need_redraw_38 == 2 || !pic)
        {
            if (draw_fill_320)
            {
                if (alt)
                    render_area_20->Fill_460180(clip_rect_24, fill_color_alt_469);
                else
                    render_area_20->Fill_460180(clip_rect_24, fill_color_468);
            }
        }
        if (pic && render_area_20->Lock_45FD90("panel_ez::draw_background", 1))
        {
            int x0, y0, x1, y1;
            pic->FrameRect_51EB90(&x0, &y0, &x1, &y1, 0);
            w = x1 - x0 + 1;
            h = y1 - y0 + 1;
            switch (bg_mode_31C)
            {
            case 1:
                x = (short)(x_0c + (width_14 / 2 - w / 2));
                y = (short)(y_10 + (height_18 / 2 - h / 2));
                pic->Draw_51EFF0(render_area_20, x, y, 0, 0);
                if (alt && bg_remap_460)
                {
                    render_area_20->Set_461B40(bg_remap_460);
                    render_area_20->RemapRect_461B50(x, y, x + w - 1, y + h - 1);
                }
                break;
            case 2:
                for (y = 0; y <= height_18; y += h)
                    for (x = 0; x <= width_14; x += w)
                        pic->Draw_51EFF0(render_area_20, x_0c + x, y_10 + y, 0, 0);
                if (alt && bg_remap_460)
                {
                    render_area_20->Set_461B40(bg_remap_460);
                    render_area_20->RemapRect_461B50(x_0c, y_10,
                                               x_0c + width_14 - 1,
                                               y_10 + height_18 - 1);
                }
                break;
            default:
                pic->Draw_51EFF0(render_area_20, x_0c, y_10, 0, 0);
                if (alt && bg_remap_460)
                {
                    render_area_20->Set_461B40(bg_remap_460);
                    render_area_20->RemapRect_461B50(x_0c, y_10,
                                               x_0c + w - 1, y_10 + h - 1);
                }
                break;
            }
            render_area_20->Unlock_45FE10("panel_ez::draw_background");
        }
    }
    if (draw_fill_320 && draw_bevel_324
        && render_area_20->Lock_45FD90("panel_ez::draw_background2", 1))
    {
        render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1,
                                y_10 + height_18 - 1, bevel_colors_328[0],
                                bevel_colors_328[1], bevel_colors_328[2], bevel_colors_328[3],
                                bevel_colors_328[4], bevel_colors_328[5]);
        render_area_20->Unlock_45FE10("panel_ez::draw_background2");
    }
    EndDraw_2C();
}

MATCH_FUNC(0x4A3410)
void TEasy_Panel::SetDesignSize_4A3410(int a, int b)
{
    design_w_F8 = a;
    design_h_FC = b;
}

MATCH_FUNC(0x5C6890)
int TRIBE_Screen_Options::Nop_5C6890(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    return 0;
}

MATCH_FUNC(0x4A0780)
void TPanel::M_4A0780(unsigned char v)
{
    color_f3 = v;
    if (active_6c)
        SetRedraw_20(2);
}

// 0x4A0920 (slot +0x24) — walk the +0x58 chain and dispatch slot +0x20 on
// every node object (other than item/skip) with a higher +0xE0 priority whose
// rect overlaps item's rect, testing q-in-r first, then r-in-q.
MATCH_FUNC(0x4A0920)
void TPanel::RedrawOverlaps_4A0920(TPanel* item, TPanel* skip, int arg)
{
    TRect r = *(TRect*)&item->clip_rect_24;
    for (T4A2280Node* n = first_child_58; n; n = n->field_8) {
        TPanel* o = n->field_0;
        if (o == item || o == skip || o->z_order_e0 <= item->z_order_e0)
            continue;
        TRect q = *(TRect*)&o->clip_rect_24;
        if (((q.left >= r.left && q.left <= r.right)
             || (q.right >= r.left && q.right <= r.right)
             || (r.left > q.left && q.right > r.right))
            && ((q.top >= r.top && q.top <= r.bottom)
                || (q.bottom >= r.top && q.bottom <= r.bottom)
                || (q.top < r.top && q.bottom > r.bottom))) {
            o->SetRedraw_20(arg);
            continue;
        }
        if (((r.left >= q.left && r.left <= q.right)
             || (r.right >= q.left && r.right <= q.right)
             || (r.left < q.left && r.right > q.right))
            && ((r.top >= q.top && r.top <= q.bottom)
                || (r.bottom >= q.top && r.bottom <= q.bottom)
                || (r.top < q.top && r.bottom > q.bottom)))
            o->SetRedraw_20(arg);
    }
}

// 0x4A21D0 — slot +0xDC: help text at (x, y). An active panel containing
// the point asks its children (tail first, slot +0xDC); otherwise its own
// +0xE8 string (0x4A2180) is copied to *text and +0xEC stored to *id.
MATCH_FUNC(0x4A21D0)
unsigned char TPanel::HelpAt_4A21D0(char** text, int* id, int x, int y)
{
    if (active_6c && Contains_CC(x, y)) {
        for (T4A2280Node* n = last_child_5c; n; n = n->field_4) {
            if (n->field_0->HelpAt_DC(text, id, x, y))
                return 1;
        }
        if (help_string_e8 >= 0) {
            strcpy(*text, GetString_4A2180(help_string_e8));
            *id = help_page_ec;
            return 1;
        }
    }
    return 0;
}

MATCH_FUNC(0x4A2280)
void TPanel::M_4A2280()
{
    T4A2280Node* n = first_child_58;
    while (n)
    {
        n->field_0->slot_56();
        n = n->field_8;
    }
}

// 0x4A22A0 — slot +0xE4: 1 when every child (head chain) answers slot +0xE4.
MATCH_FUNC(0x4A22A0)
int TPanel::AllOk_4A22A0()
{
    int ok = 1;
    for (T4A2280Node* n = first_child_58; n; n = n->field_8) {
        if (!n->field_0->AllOk_E4())
            ok = 0;
    }
    return ok;
}

MATCH_FUNC(0x4A22D0)
void TPanel::M_4A22D0()
{
    T4A2280Node* n = first_child_58;
    while (n)
    {
        n->field_0->slot_59();
        n = n->field_8;
    }
}

// 0x4A0AB0 — swap the four +0x24 dwords with an incoming four-dword object,
// notify slot +0x30, then restore the original quad.
MATCH_FUNC(0x4A0AB0)
void TPanel::DrawRect_4A0AB0(int* a1)
{
    struct Quad { int a, b, c, d; };
    Quad* q = (Quad*)clip_rect_24;
    Quad old = *q;
    *q = *(Quad*)a1;
    Draw_30();
    *q = old;
}

// 0x4A4830 — fill a four-int local block with a8 (a loop: explicit stores
// sink below the pushes) and dispatch it with a1..a7, a9..a11 and the trailing
// -1/0 to the +0x11C slot.
MATCH_FUNC(0x4A4830)
void TEasy_Panel::M_4A4830(int a1, int a2, int a3, int a4, int a5,
                                      int a6, int a7, int a8, int a9, int a10,
                                      int a11)
{
    int block[4];
    for (int i = 0; i < 4; i++)
        block[i] = a8;
    slot_71(a1, a2, a3, a4, a5, a6, a7, block, a9, a10, a11, -1, 0);
}

// 0x4A07E0 — thirteen-argument display configuration: store the +0x34,
// +0xA0..+0xBC and +0x44..+0x50 fields in argument order, then
// dispatch slot +0x50 with the +0x20 subobject's +0x18/+0x1C pair (or two
// zeros), and notify slot +0x20 with 2 when +0x6C is set.
MATCH_FUNC(0x4A07E0)
void TPanel::SetPositioning_4A07E0(int a1, int a2, int a3, int a4, int a5,
                                     int a6, int a7, int a8, int a9, int a10,
                                     int a11, int a12, int a13)
{
    position_mode_34 = a1;
    field_a0 = a2;
    field_a4 = a3;
    field_a8 = a4;
    field_ac = a5;
    field_b0 = a6;
    field_b4 = a7;
    field_b8 = a8;
    field_bc = a9;
    left_border_44 = a10;
    top_border_48 = a11;
    right_border_4c = a12;
    bottom_border_50 = a13;
    if (render_area_20 != 0)
        Resize_50(render_area_20->Width, render_area_20->Height);
    else
        Resize_50(0, 0);
    if (active_6c != 0)
        SetRedraw_20(2);
}

// 0x4A0630 — rectangle configuration: store the +0x0C/+0x10/+0x14/+0x18
// corners and the +0x90..+0x9C/+0x24..+0x30 copy, clamp against the +0x40
// object's +0x24..+0x30 edges when its +0xF5 byte is set, clamp to the +0x20
// subobject's +0x18/+0x1C bounds and to zero, release the +0x8C handle, then
// allocate it through 0x61C088 while setting +0x70, and notify slot +0x20.
MATCH_FUNC(0x4A0630)
void TPanel::SetPosSize_4A0630(int a1, int a2, int a3, int a4)
{
    x_0c = a1;
    y_10 = a2;
    width_14 = a3;
    height_18 = a4;
    int right = a1 + a3 - 1;
    int bottom = a2 + a4 - 1;
    rect_l_90 = a1;
    rect_t_94 = a2;
    rect_r_98 = right;
    rect_b_9c = bottom;
    clip_rect_24[0] = a1;
    clip_rect_24[1] = a2;
    clip_rect_24[2] = right;
    clip_rect_24[3] = bottom;
    TPanel* t = parent_40;
    if (t != 0 && clip_to_parent_f5 != 0)
    {
        if (a1 < t->clip_rect_24[0])
            clip_rect_24[0] = t->clip_rect_24[0];
        if (a2 < t->clip_rect_24[1])
            clip_rect_24[1] = t->clip_rect_24[1];
        if (right > t->clip_rect_24[2])
            clip_rect_24[2] = t->clip_rect_24[2];
        if (bottom > t->clip_rect_24[3])
            clip_rect_24[3] = t->clip_rect_24[3];
    }
    if (clip_rect_24[0] < 0)
        clip_rect_24[0] = 0;
    if (clip_rect_24[1] < 0)
        clip_rect_24[1] = 0;
    if (render_area_20 != 0 && clip_rect_24[2] >= render_area_20->Width)
        clip_rect_24[2] = render_area_20->Width - 1;
    if (render_area_20 != 0 && clip_rect_24[3] >= render_area_20->Height)
        clip_rect_24[3] = render_area_20->Height - 1;
    if (clip_rgn_8c != 0)
    {
        g_61C098((void*)clip_rgn_8c);
        clip_rgn_8c = 0;
    }
    if (clip_rect_24[2] >= clip_rect_24[0] && clip_rect_24[3] >= clip_rect_24[1])
    {
        visible_70 = 1;
        clip_rgn_8c = g_61C088(clip_rect_24[0], clip_rect_24[1], clip_rect_24[2],
                            clip_rect_24[3]);
    }
    else
    {
        visible_70 = 0;
    }
    if (active_6c != 0)
        SetRedraw_20(2);
}

// 0x4A2070 — replace the +0x1C name buffer: empty/NULL input frees the buffer
// and clears the pointer; otherwise reuse the buffer when it already fits,
// or free and allocate strlen(input) bytes, then inline-strcpy the text in.
MATCH_FUNC(0x4A2070)
void TPanel::SetName_4A2070(char* a1)
{
    if (a1 != 0 && strlen(a1) != 0)
    {
        if (name_1c == 0 || strlen(name_1c) < strlen(a1))
        {
            if (name_1c != 0)
                Free_5F90B0(name_1c);
            name_1c = (char*)(int)sub_5F8F80((int)strlen(a1) + 1);
        }
        strcpy(name_1c, a1);
    }
    else if (name_1c != 0)
    {
        Free_5F90B0(name_1c);
        name_1c = 0;
    }
}
#pragma function(strlen)
#pragma function(strcpy)

// 0x4A4570 — format the third argument into a 0x200-byte local buffer through
// 0x4A2140 (which returns 1 on success), then dispatch slot +0x128 with the
// eleven arguments, substituting the buffer for the fourth position.
MATCH_FUNC(0x4A4570)
void TEasy_Panel::M_4A4570(int a1, int a2, int a3, int a4, int a5,
                                      int a6, int a7, int a8, int a9, int a10,
                                      int a11)
{
    char buf[0x200];
    Hook_4A2140(a3, buf, 0x200);
    slot_74(a1, a2, (int)buf, a4, a5, a6, a7, a8, a9, a10, a11);
}

// 0x4A3D40 — format the third and fourth arguments into two 0x78-byte local
// buffers through 0x4A2140, then dispatch slot +0x108 (slot 66) with both
// buffers following the first two arguments.
MATCH_FUNC(0x4A3D40)
void TEasy_Panel::M_4A3D40(int a1, int a2, int a3, int a4, int a5,
                                      int a6, int a7, int a8, int a9, int a10,
                                      int a11)
{
    char buf1[0x78];
    char buf2[0x78];
    Hook_4A2140(a3, buf1, 0x78);
    Hook_4A2140(a4, buf2, 0x78);
    slot_66(a1, a2, (int)buf1, (int)buf2, a5, a6, a7, a8, a9, a10, a11);
}

// Global app object at 0x6645C4 as used by 0x4A3DE0: font lookup and the
// text colour table.
struct T4A3DE0Color {
    int c0;
    int c1;
    int c2;
};
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x4A3DE0 — panel_ez::create_button. Scale the design-space rectangle by the
// panel size over the +0xF8/+0xFC design size, allocate a 0x2D4-byte button
// (ctor 0x4AF0E0) into *out, init it with (+0x20, parent, rect, 3, font, 1,
// id) where font comes from the app's font table when a10 >= 0, set its
// sound/font id, its text with colour-table entry a9 (default 10), an
// optional second text, the +0x328 bevel colours when +0x320 is set and the
// +0x330..+0x344 colour pairs. On failure set +0xDC and return 0. The two
// Color_41F6A0 call sites are cross-jumped (push a9 / push 10).
MATCH_FUNC(0x4A3DE0)
int TEasy_Panel::CreateButton_4A3DE0(int parent, T4A3DE0Button** out,
                                                int text, int text2, int x,
                                                int y, int w, int h, int style,
                                                int font, int id)
{
    int fontObj = 0;
    int sx = x * width_14 / design_w_F8;
    int sy = y * height_18 / design_h_FC;
    int sw = w * width_14 / design_w_F8;
    int sh = h * height_18 / design_h_FC;
    *out = new T4A3DE0Button();
    if (*out == 0 || (*out)->field_dc != 0)
    {
        error_dc = 1;
        return 0;
    }
    if (font >= 0)
        fontObj = g_game_6645c4->Sound_41F6E0(font);
    if (!(*out)->M_4AF2E0(render_area_20, parent, sx, sy, sw, sh, 3, fontObj, 1, id))
    {
        error_dc = 1;
        return 0;
    }
    (*out)->M_4B0EA0(font);
    T4A3DE0Color* c;
    if (style >= 0)
        c = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(style);
    else
        c = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
    (*out)->Setup_4AF3A0(text, c->c0, c->c1, c->c2, -1, -1);
    if (text2)
        (*out)->SetText_4AF510_4AF510(1, text2);
    if (draw_fill_320)
        (*out)->SetBevel_4AF930(4, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                         bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    for (int i = 0; i < 9; i++)
    {
        (*out)->SetTextColors_4AF800(i, btn_color0_330, btn_color0b_334);
        (*out)->SetHiTextColors_4AF830(i, btn_color1_338, btn_color1b_33C);
    }
    (*out)->SetTextColors_4AF800(1, btn_color2_340, btn_color2b_344);
    (*out)->SetHiTextColors_4AF830(1, btn_color1_338, btn_color1b_33C);
    return 1;
}

// 0x4A0460 — seven-argument init: store the +0x40 subobject pointer, conditionally
// seed the +0xA0..+0xBC block only when +0x34 is clear, set +0x20 and dispatch
// slot +0x50 with the +0x20 subobject's (field_18, field_1C) pair (or zeros),
// notify slot +0x04 with a7, clear +0x68, and lazily allocate the +0x54
// 0xC-byte node through 0x5F8FF0(1,0xC); on success set node->this/0/0 and run
// the +0x40 object's 0x4A0530(node,0,0) when +0x40 is set. Returns 1, or 0 when
// the node allocation fails.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
MATCH_FUNC(0x4A0460)
int TPanel::Setup_4A0460(int a1, int a2, int a3, int a4, int a5,
                                     int a6, int a7)
{
    parent_40 = (TPanel*)a2;
    render_area_20 = (TDrawArea*)a1;
    if (position_mode_34 == 0)
    {
        field_a0 = a3;
        field_a4 = a4;
        field_b0 = a5;
        field_b4 = a5;
        field_a8 = 0;
        field_ac = 0;
        field_b8 = a6;
        field_bc = a6;
    }
    TDrawArea* p20 = (TDrawArea*)a1;
    if (p20 != 0)
        Resize_50(p20->Width, p20->Height);
    else
        Resize_50(0, 0);
    slot_04(*(unsigned char*)&a7);
    T4A2280Node* existing = node_54;
    mouse_captured_68 = 0;
    if (existing == 0)
    {
        T4A2280Node* n = (T4A2280Node*)sub_5F8FF0(1, 0xc);
        node_54 = n;
        if (n == 0)
            return 0;
        n->field_0 = this;
        node_54->field_4 = 0;
        node_54->field_8 = 0;
        if (parent_40 != 0)
            parent_40->Insert_4A0530(node_54, 0, 0);
    }
    return 1;
}
#include "ui/C_cluster_49F630.hpp"
// 0x48F970 (return +0x04) is COMDAT-folded; not a RGE_Action_Object view here.
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int vk);
// 0x4A1C10 is called as a thiscall member here (ecx = this, unused by it).
struct TSplit { int Split_4A1C10(int flags, int packed, int* pt, int* ctrl, int* shift); };

// 0x4A1C10 — split a packed short pair into the two caller-provided outputs:
// the low word goes to a3[0] and the high word to a3[1], each corrected by
// -0x10000 when above 0xEA60; the first argument's bit 4 goes to a5 and bit 8
// to a4 (both masks stored in that order). Five stack arguments (`ret 0x14`).
MATCH_FUNC(0x4A1C10)
int __stdcall sub_4A1C10(int a1, unsigned int a2, int* a3, int* a4, int* a5)
{
    int lo = (unsigned short)a2;
    int hi = (unsigned short)(a2 >> 16);
    *a3 = lo;
    a3[1] = hi;
    if (lo > 0xea60)
        *a3 = lo - 0x10000;
    if (hi > 0xea60)
        a3[1] = hi - 0x10000;
    *a4 = a1 & 8;
    *a5 = a1 & 4;
    return a1 & 4;
}

// 0x4A0CD0 (slot +0x48) — shared screen input dispatcher. It returns 0 when
// the +0x6C field is clear. Keyboard/char messages (<= 0x104) route to the
// focused input target's +0x58/+0x5C slots, with modifier bits from
// GetKeyState(18/17/16). Mouse messages (0x200..0x20D) split the packed
// coordinates through 0x4A1C10 and dispatch the matching +0x70..+0x88 target
// slot, including wheel cases 0x20A..0x20C. Every other message walks the
// +0x5C node chain, calling each node object's slot +0x48 and stopping on the
// first non-zero result; when the chain ends it falls back to the owner's
// +0x60/+0x64/+0x68/+0x6C slots for non-mouse input. An unhandled mouse
// message (0x20D) falls through into the keyboard case; failed guards break
// to the shared trailing `return 0`.
MATCH_FUNC(0x4A0CD0)
int TPanel::M_4A0CD0(int a2, unsigned a3, unsigned a4, int a5)
{
    if (active_6c == 0)
        return 0;
    unsigned msg = a3;
    int ctrl;
    int shift;
    TPanel* t;
    switch (msg)
    {
    case 0x200: case 0x201: case 0x202: case 0x203: case 0x204:
    case 0x205: case 0x206: case 0x207: case 0x208: case 0x209:
    case 0x20a: case 0x20b: case 0x20c: case 0x20d:
    {
        if (a2 != ((int)render_area_20->Wnd_4)
            || g_panel_system_66ea48.Get_49FFA0() == 0)
            break;
        int pt[2];
        ((TSplit*)this)->Split_4A1C10(a4, a5, pt, &ctrl, &shift);
        if (g_panel_system_66ea48.GetCapturePanel_48F970() != 0)
            t = (TPanel*)g_panel_system_66ea48.GetCapturePanel_48F970();
        else if (g_panel_system_66ea48.Get_47D9F0() != 0)
            t = (TPanel*)g_panel_system_66ea48.Get_47D9F0();
        else if (g_panel_system_66ea48.GetFocusPanel_47DA00() != 0)
            t = (TPanel*)g_panel_system_66ea48.GetFocusPanel_47DA00();
        else
            t = this;
        switch (msg)
        {
        case 0x200: return t->MouseMove_74(pt[0], pt[1], ctrl, shift);
        case 0x201: return t->MouseDown_70(1, pt[0], pt[1], ctrl, shift);
        case 0x202: return t->MouseUp_78(1, pt[0], pt[1], ctrl, shift);
        case 0x203: return t->DblClick_7C(1, pt[0], pt[1], ctrl, shift);
        case 0x204: return t->MouseDown_70(2, pt[0], pt[1], ctrl, shift);
        case 0x205: return t->MouseUp_78(2, pt[0], pt[1], ctrl, shift);
        case 0x206: return t->DblClick_7C(2, pt[0], pt[1], ctrl, shift);
        case 0x20a: return t->Wheel_80(msg, a4, a5);
        case 0x207: return t->MouseDown_70(3, pt[0], pt[1], ctrl, shift);
        case 0x208: return t->MouseUp_78(3, pt[0], pt[1], ctrl, shift);
        case 0x209: return t->DblClick_7C(3, pt[0], pt[1], ctrl, shift);
        case 0x20b: return t->slot_34(msg, a4, a5);
        case 0x20c: return t->slot_34(msg, a4, a5);
        }
    }
    case 0x100: case 0x102: case 0x104:
    {
        if (a2 != ((int)render_area_20->Wnd_4)
            || g_panel_system_66ea48.Get_49FFA0() == 0)
            break;
        if (g_panel_system_66ea48.Get_47D9F0() != 0)
            t = (TPanel*)g_panel_system_66ea48.Get_47D9F0();
        else if (g_panel_system_66ea48.GetFocusPanel_47DA00() != 0)
            t = (TPanel*)g_panel_system_66ea48.GetFocusPanel_47DA00();
        else
            t = this;
        if (msg != 0x100 && msg != 0x104)
            return t->Char_5C(a4, a5);
        int alt = GetKeyState(0x12) < 0;
        ctrl = GetKeyState(0x11) < 0;
        shift = GetKeyState(0x10) < 0;
        return t->Key_58(a4, a5, alt, ctrl, shift);
    }
    default:
    {
        for (T4A2280Node* n = last_child_5c; n; n = n->field_4)
        {
            int r = n->field_0->M_4A0CD0(a2, msg, a4, a5);
            if (r)
                return r;
        }
        switch (msg)
        {
        case 0x111: return Command_60(a4, a5);
        case 0x113: return Timer_68(a4, a5);
        case 0x114: case 0x115:
            return slot_27(a4 & 0xffff, a4 >> 16);
        case 0x400: return User_64(a4, a5);
        }
    }
    }
    return 0;
}

// ---- 0x4A4010 / 0x4A4270 / 0x4A4600 / 0x4A5230: scaled child-panel creators.
// Each scales the (x, y, w, h) design rectangle by +0x14/+0xF8 and
// +0x18/+0xFC, news the child panel into *out and configures it from the
// screen's colour/font fields (+0x320..+0x350, +0x45C). Any failure sets the
// +0xDC error flag and returns 0.
extern char g_64DB20[];           // "" (0x64DB20)
extern char g_653680[];           // 0x653680

// 0x1A8-byte text panel (ctor 0x4B9F70).
class T4A4600Txt {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual void slot_37();
    virtual void slot_38();
    virtual void slot_39();
    virtual void slot_40();
    virtual void slot_41();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void slot_46();
    virtual void slot_47();
    virtual void slot_48();
    virtual void slot_49();
    virtual void slot_50();
    virtual void slot_51();
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();
    virtual void slot_58();
    virtual void slot_59();
    virtual void slot_60();
    virtual void SetText_61(int a1, int a2);                  // +0xF4
    virtual void slot_62();
    virtual void SetText_63(int a1, int a2);                  // +0xFC
    virtual void SetText_64(int a1, int a2, int a3, int a4);  // +0x100
    virtual void slot_65();
    virtual void SetText_66(int a1, int a2, int a3);          // +0x108
    virtual void SetColors_67(int a1, int a2, int a3, int a4, int a5,
                              int a6, int a7);                // +0x10C
    T4A4600Txt();
    int Setup_4BA190(void* a1, int a2, int x, int y, int w, int h, int* fonts,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     int a14, int a15, int a16);
    void SetAlign_4BB9E0(int a1, int a2);
    void M_4BBA20(int a1);
    void SetTextColors_4BBA80(int a1, int a2);
    void M_4BBA40(int a1);
    void M_4BBAA0(int a1, int a2);
    void Scroll_4BBF20(int a1, int a2, int a3);
    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x1a8 - 0xe0];
};

// 0x1CC-byte list panel (ctor 0x4B5950).
class T4A5230Lst : public T4A4600Txt {
public:
    T4A5230Lst();
    int Setup_4BA390(void* a1, int a2, int x, int y, int w, int h, int a7,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     int a14, int a15, char** a16, int a17);
    short MoveSelection_4B60B0(int a1, short a2, int a3);
    char pad_1a8[0x1cc - 0x1a8];
};


// 0x4A4010 — create a style-6 button panel: font a7 (0 when negative) for
// 0x4AF2E0, then font slot, state 2, the 0x41F6A0(0) colour triple, the
// shape/colour setup and the +0x330..+0x33C pairs for both states.
MATCH_FUNC(0x4A4010)
int TEasy_Panel::CreateShapeButton_4A4010(int a1, T4A3DE0Button** out, int x, int y,
                                     int w, int h, int font, int a8)
{
    int fnt = 0;
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A3DE0Button();
    if (*out == 0 || (*out)->field_dc != 0)
    {
        error_dc = 1;
        return 0;
    }
    if (font >= 0)
        fnt = g_game_6645c4->Sound_41F6E0(font);
    if ((*out)->M_4AF2E0(render_area_20, a1, sx, sy, sw, sh, 6, fnt, 1, a8))
    {
        (*out)->M_4B0EA0(font);
        (*out)->SetMultiState_4AF490(2);
        T4A3DE0Color* f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(0);
        (*out)->Setup_4AF3A0((int)g_64DB20, f->c0, f->c1, f->c2, -1, -1);
        (*out)->SetText_4AF510_4AF510(1, (int)g_653680);
        (*out)->SetInt_5AED50(3);
        if (btn_shape_45C)
        {
            (*out)->SetInt_5AED50(6);
            (*out)->SetShape_4AF4D0(0, (int)btn_shape_45C, 0);
            (*out)->SetShape_4AF4D0(1, (int)btn_shape_45C, 2);
        }
        if (draw_fill_320)
            (*out)->SetBevel_4AF930(4, bevel_colors_328[0], bevel_colors_328[1],
                             bevel_colors_328[2], bevel_colors_328[3],
                             bevel_colors_328[4], bevel_colors_328[5]);
        (*out)->SetTextColors_4AF800(0, btn_color0_330, btn_color0b_334);
        (*out)->SetHiTextColors_4AF830(0, btn_color1_338, btn_color1b_33C);
        (*out)->SetTextColors_4AF800(1, btn_color0_330, btn_color0b_334);
        (*out)->SetHiTextColors_4AF830(1, btn_color1_338, btn_color1b_33C);
        return 1;
    }
    error_dc = 1;
    return 0;
}

// 0x4A4270 — style-2 sibling of 0x4A4010: with a +0x45C shape it uses
// shape frames 4/6, otherwise the 0x41F6A0(0) colour triple and 0x653680.
MATCH_FUNC(0x4A4270)
int TEasy_Panel::CreateShapeButton_4A4270(int a1, T4A3DE0Button** out, int x, int y,
                                     int w, int h, int font, int a8)
{
    int fnt = 0;
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A3DE0Button();
    if (*out == 0 || (*out)->field_dc != 0)
    {
        error_dc = 1;
        return 0;
    }
    if (font >= 0)
        fnt = g_game_6645c4->Sound_41F6E0(font);
    if ((*out)->M_4AF2E0(render_area_20, a1, sx, sy, sw, sh, 2, fnt, 1, a8))
    {
        (*out)->M_4B0EA0(font);
        if (btn_shape_45C)
        {
            (*out)->SetInt_5AED50(6);
            (*out)->SetShape_4AF4D0(0, (int)btn_shape_45C, 4);
            (*out)->SetShape_4AF4D0(1, (int)btn_shape_45C, 6);
        }
        else
        {
            (*out)->SetInt_5AED50(3);
            T4A3DE0Color* f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(0);
            (*out)->Setup_4AF3A0((int)g_64DB20, f->c0, f->c1, f->c2, -1, -1);
            (*out)->SetText_4AF510_4AF510(1, (int)g_653680);
        }
        if (draw_fill_320)
            (*out)->SetBevel_4AF930(4, bevel_colors_328[0], bevel_colors_328[1],
                             bevel_colors_328[2], bevel_colors_328[3],
                             bevel_colors_328[4], bevel_colors_328[5]);
        (*out)->SetTextColors_4AF800(0, btn_color0_330, btn_color0b_334);
        (*out)->SetHiTextColors_4AF830(0, btn_color1_338, btn_color1b_33C);
        (*out)->SetTextColors_4AF800(1, btn_color0_330, btn_color0b_334);
        (*out)->SetHiTextColors_4AF830(1, btn_color1_338, btn_color1b_33C);
        return 1;
    }
    error_dc = 1;
    return 0;
}

// 0x4A4600 — create a text panel: resolve the four a8[] font slots through
// 0x41F6A0 (10 when negative) into a local font table, tracking the largest
// +4/+8 metrics, set it up through 0x4BA190, pick the 0x4BB9E0 alignment from
// a9/a10, set a11, then the text (slot +0xFC with id a3, or +0x108 with
// a12/a13), and the +0x348/+0x350/+0x338 colours.
MATCH_FUNC(0x4A4600)
int TEasy_Panel::CreateText_4A4600(int a1, T4A4600Txt** out, int a3, int x,
                                     int y, int w, int h, int* a8, int a9,
                                     int a10, int a11, int a12, int a13)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    int fonts[4];
    *out = new T4A4600Txt;
    if (*out != 0 && (*out)->field_dc == 0)
    {
        int m4 = 0;
        int m8 = 0;
        for (int i = 0; i < 4; i++)
        {
            T4A3DE0Color* f;
            if (a8[i] >= 0)
                f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(a8[i]);
            else
                f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
            if (f)
            {
                fonts[i] = f->c0;
                if (m4 <= f->c1)
                    m4 = f->c1;
                if (m8 <= f->c2)
                    m8 = f->c2;
            }
            else
                fonts[i] = 0;
        }
        if ((*out)->Setup_4BA190(render_area_20, a1, sx, sy, sw, sh, fonts, m4, m8,
                                 0, 0, 0, 0, 0, 0, 0))
        {
            if (a9)
            {
                if (a10)
                    (*out)->SetAlign_4BB9E0(0, 0);
                else
                    (*out)->SetAlign_4BB9E0(3, 0);
            }
            else if (a10)
                (*out)->SetAlign_4BB9E0(0, 1);
            else
                (*out)->SetAlign_4BB9E0(3, 1);
            (*out)->M_4BBA20(a11);
            if (a12 < 0)
                (*out)->SetText_63(a3, 0);
            else
                (*out)->SetText_66(a3, a12, a13);
            (*out)->SetTextColors_4BBA80(text_color_348, text_color2_34C);
            (*out)->M_4BBA40(text_style_350);
            (*out)->M_4BBAA0(btn_color1_338, btn_color1b_33C);
            return 1;
        }
    }
    error_dc = 1;
    return 0;
}

// 0x4A44D0 — slot +0x114: create a text panel from string id `id`: load
// it into a 0x200 buffer (0x4A2140) and forward to slot +0x11C (0x4A4600).
MATCH_FUNC(0x4A44D0)
int TEasy_Panel::M_4A44D0(int a1, void* out, int id, int a4, int a5, int a6,
                         int a7, int* a8, int a9, int a10, int a11, int a12,
                         int a13)
{
#ifndef MATCHED_NATIVE
    char buf[0x200];
    Hook_4A2140(id, buf, 0x200);
    return slot_71(a1, (int)out, (int)buf, a4, a5, a6, a7, a8, a9, a10, a11,
                   a12, a13);
#else
    return 0;
#endif
}

// 0x4A4890 — slot +0x118: like 0x4A4600 (text panel, four fonts from a9
// with the largest +4/+8 metrics) but the text comes from the a3/a4 pair:
// slot +0xF4(a3, a4) when a12 < 0, else +0x100(a3, a4, a12, a13); then
// 0x4BBF20(6, 0, 1), the a10/a11 alignment and the +0x348/+0x350/+0x338
// colours.
MATCH_FUNC(0x4A4890)
int TEasy_Panel::M_4A4890(int a1, T4A4600Txt** out, int a3, int a4, int x,
                         int y, int w, int h, int* a9, int a10, int a11,
                         int a12, int a13)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    int fonts[4];
    *out = new T4A4600Txt;
    if (*out != 0 && (*out)->field_dc == 0)
    {
        int m4 = 0;
        int m8 = 0;
        for (int i = 0; i < 4; i++)
        {
            T4A3DE0Color* f;
            if (a9[i] >= 0)
                f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(a9[i]);
            else
                f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
            if (f)
            {
                fonts[i] = f->c0;
                if (m4 <= f->c1)
                    m4 = f->c1;
                if (m8 <= f->c2)
                    m8 = f->c2;
            }
            else
                fonts[i] = 0;
        }
        if ((*out)->Setup_4BA190(render_area_20, a1, sx, sy, sw, sh, fonts, m4, m8,
                                 0, 0, 0, 0, 0, 0, 0))
        {
            if (a12 < 0)
                (*out)->SetText_61(a3, a4);
            else
                (*out)->SetText_64(a3, a4, a12, a13);
            (*out)->Scroll_4BBF20(6, 0, 1);
            if (a10)
            {
                if (a11)
                    (*out)->SetAlign_4BB9E0(0, 0);
                else
                    (*out)->SetAlign_4BB9E0(3, 0);
            }
            else if (a11)
                (*out)->SetAlign_4BB9E0(0, 1);
            else
                (*out)->SetAlign_4BB9E0(3, 1);
            (*out)->SetTextColors_4BBA80(text_color_348, text_color2_34C);
            (*out)->M_4BBA40(text_style_350);
            (*out)->M_4BBAA0(btn_color1_338, btn_color1b_33C);
            return 1;
        }
    }
    error_dc = 1;
    return 0;
}

// 0x4A4AC0 — slot +0x124: 0x4A4890 with one font (a9) for all four slots
// and the trailing -1/0 text pair.
MATCH_FUNC(0x4A4AC0)
int TEasy_Panel::M_4A4AC0(int a1, void* out, int a3, int a4, int x, int y,
                         int w, int h, int font, int a10, int a11)
{
    int block[4];
    for (int i = 0; i < 4; i++)
        block[i] = font;
    return slot_70(a1, out, a3, a4, x, y, w, h, block, a10, a11, -1, 0);
}

// 0x1D8-byte text-derived panel created by 0x4A4B20 (ctor 0x4B4570).
class T4A4B20Txt : public T4A4600Txt {
public:
    T4A4B20Txt();
    int Setup_4B46C0(void* a1, int a2, int x, int y, int w, int h, int f0,
                     int f1, int f2, int a10, int a11, int a12, int a13,
                     int a14, int a15, int a16, int a17, int a18, int a19);
    char pad_1a8[0x1d8 - 0x1a8];
};

// 0x4A4B20 — slot +0x12C: create the 0x1D8-byte panel with a scaled rect,
// the font (10 when negative) triple, set it up through 0x4B46C0 with
// a3/a4/a5, then the +0x328 bevel colours and +0x330..+0x33C pairs.
MATCH_FUNC(0x4A4B20)
int TEasy_Panel::M_4A4B20(int a1, T4A4B20Txt** out, int a3, int a4, int a5,
                         int x, int y, int w, int h, int font)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A4B20Txt;
    if (*out != 0 && (*out)->field_dc == 0)
    {
        T4A3DE0Color* f;
        if (font >= 0)
            f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
        else
            f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
        if ((*out)->Setup_4B46C0(render_area_20, a1, sx, sy, sw, sh, f->c0, f->c1,
                                 f->c2, 0, 0, 0, 1, 0xff, 0xff, a4, 0, a3,
                                 a5))
        {
            if (draw_fill_320)
                (*out)->SetColors_67(3, bevel_colors_328[0], bevel_colors_328[1],
                                     bevel_colors_328[2], bevel_colors_328[3],
                                     bevel_colors_328[4], bevel_colors_328[5]);
            (*out)->SetTextColors_4BBA80(btn_color0_330, btn_color0b_334);
            (*out)->M_4BBAA0(btn_color1_338, btn_color1b_33C);
            return 1;
        }
    }
    error_dc = 1;
    return 0;
}

// 0x4A5230 — create a list panel with one empty entry: allocate a one-slot
// string table (failure sets +0xDC) holding a 0x14-byte "" string, then,
// unless +0xDC is already set, new the list panel, set it up through 0x4BA390
// with the a7 font metrics and select entry 0 via 0x4B60B0. The temporary
// table is freed either way; colours from +0x320/+0x328 and +0x330..+0x33C.
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4A5230)
int TEasy_Panel::CreateList_4A5230(int a1, T4A5230Lst** out, int x, int y,
                                     int w, int h, int font)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    if (font >= 0)
        (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
    else
        (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
    char** list = (char**)sub_5F8FF0(1, 4);
    if (list == 0)
    {
        error_dc = 1;
        return 0;
    }
    *list = (char*)sub_5F8FF0(0x14, 1);
    if (*list == 0)
        return 0;
    strcpy(*list, g_64DB20);
    if (error_dc == 0)
    {
        *out = new T4A5230Lst;
        if (*out != 0 && (*out)->field_dc == 0)
        {
            T4A3DE0Color* f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
            if ((*out)->Setup_4BA390(render_area_20, a1, sx, sy, sw, sh, f->c0,
                                     f->c1, f->c2, 0, 0, 0, 1, 0xff, 0, list, 1))
                (*out)->MoveSelection_4B60B0(1, 0, 1);
            else
                error_dc = 1;
        }
        else
            error_dc = 1;
    }
    if (*list)
    {
        Free_5F90B0(*list);
        *list = 0;
    }
    Free_5F90B0(list);
    if (draw_fill_320)
        (*out)->SetColors_67(3, bevel_colors_328[0], bevel_colors_328[1],
                             bevel_colors_328[2], bevel_colors_328[3],
                             bevel_colors_328[4], bevel_colors_328[5]);
    (*out)->SetTextColors_4BBA80(btn_color0_330, btn_color0b_334);
    (*out)->M_4BBAA0(btn_color1_338, btn_color1b_33C);
    return 1;
}
#pragma function(strcpy)

// 0x4A11F0 — lay the panel out inside its parent (+0x40, or a w x h area):
// +0x34 == 0 places it at +0xA0/+0xA4 with size +0xB0/+0xB8; otherwise it
// is anchored between the visible +0x44..+0x50 sibling edges with the
// +0xA0..+0xAC insets, clamped to the +0xB0/+0xB4 width and +0xB8/+0xBC
// height limits (which edge moves depends on +0x34), and centred for mode 2.
// Then set the rect (slot +0x08) and tell every child (two passes) through
// its +0x50 slot; a non-zero answer is returned at once.
MATCH_FUNC(0x4A11F0)
int TPanel::Resize_4A11F0(int w, int h)
{
    int pl, pt, pr, pb;
    int x0, y0, x1, y1;
    TPanel* p = parent_40;
    if (p)
    {
        pr = p->rect_r_98;
        pl = p->rect_l_90;
        pt = p->rect_t_94;
        pb = p->rect_b_9c;
        w = pr - pl + 1;
        h = pb - pt + 1;
    }
    else
    {
        pl = 0;
        pt = 0;
        pr = w - 1;
        pb = h - 1;
    }
    if (position_mode_34 == 0)
    {
        x0 = field_a0 + pl;
        y0 = field_a4 + pt;
        x1 = field_b0 + x0 - 1;
        y1 = field_b8 + y0 - 1;
    }
    else
    {
        TPanel* q;
        q = (TPanel*)left_border_44;
        if (q && q->active_6c)
            x0 = q->rect_r_98 + field_a0 + 1;
        else
            x0 = field_a0 + pl;
        q = (TPanel*)top_border_48;
        if (q && q->active_6c)
            y0 = q->rect_b_9c + field_a4 + 1;
        else
            y0 = field_a4 + pt;
        q = (TPanel*)right_border_4c;
        if (q && q->active_6c)
            x1 = q->rect_l_90 - field_a8 - 1;
        else
            x1 = pr - field_a8;
        q = (TPanel*)bottom_border_50;
        if (q && q->active_6c)
            y1 = q->rect_t_94 - field_ac - 1;
        else
            y1 = pb - field_ac;
        int cw = x1 - x0 + 1;
        int ch = y1 - y0 + 1;
        if (field_b0 && cw < field_b0)
            x1 = x0 + field_b0 - 1;
        else if (field_b4 && cw > field_b4)
        {
            if (position_mode_34 == 3 || position_mode_34 == 7 || position_mode_34 == 8)
                x1 = x0 + field_b4 - 1;
            else
                x0 = x1 - field_b4 + 1;
        }
        if (field_b8 && ch < field_b8)
            y1 = y0 + field_b8 - 1;
        else if (field_bc && ch > field_bc)
        {
            if (position_mode_34 == 4 || position_mode_34 == 7 || position_mode_34 == 9)
                y1 = y0 + field_bc - 1;
            else
                y0 = y1 - field_bc + 1;
        }
        if (position_mode_34 == 2)
        {
            cw = x1 - x0 + 1;
            ch = y1 - y0 + 1;
            if (cw == w)
                x0 = 0;
            else
                x0 = w / 2 - cw / 2;
            x1 = cw + x0 - 1;
            if (ch == h)
                y0 = 0;
            else
                y0 = h / 2 - ch / 2;
            y1 = ch + y0 - 1;
        }
    }
    TRect r;
    r.left = x0;
    r.top = y0;
    r.right = x1;
    r.bottom = y1;
    slot02_4A0750(r);
    for (int i = 0; i < 2; i++)
    {
        for (T4A2280Node* n = first_child_58; n; n = n->field_8)
        {
            int res = n->field_0->Resize_50(w, h);
            if (res)
                return res;
        }
    }
    return 0;
}

// 0x4A1EA0 — re-order a child in the +0x58 chain by its +0xE0 priority.
// mode 0: place at pos (shifting >= pos up when pos is taken), 1: above the
// highest, 2: below the lowest. Then unlink its node and re-insert it before
// the first node with a higher priority (or after the +0x5C tail), with
// +0x3C held at 0 meanwhile.
MATCH_FUNC(0x4A1EA0)
void TPanel::SetChildOrder_4A1EA0(TPanel* child,
                                                  unsigned char mode, short pos)
{
    T4A2280Node* n;
    short v;
    switch (mode)
    {
    case 2:
        v = 0;
        for (n = first_child_58; n; n = n->field_8)
            if (n->field_0 != child && n->field_0->z_order_e0 < v)
                v = (short)n->field_0->z_order_e0;
        child->z_order_e0 = v - 1;
        break;
    case 1:
        v = 0;
        for (n = first_child_58; n; n = n->field_8)
            if (n->field_0 != child && n->field_0->z_order_e0 > v)
                v = (short)n->field_0->z_order_e0;
        child->z_order_e0 = v + 1;
        break;
    case 0:
        for (n = first_child_58; n; n = n->field_8)
            if (n->field_0->z_order_e0 == pos)
            {
                for (n = first_child_58; n; n = n->field_8)
                    if (n->field_0->z_order_e0 >= pos)
                        n->field_0->z_order_e0++;
                break;
            }
        child->z_order_e0 = pos;
        break;
    }
    TPanel* saved = curr_child_3c;
    curr_child_3c = 0;
    for (n = first_child_58; n; n = n->field_8)
        if (n->field_0 == child)
        {
            Unlink_4A05D0(n);
            if (n)
            {
                T4A2280Node* m;
                for (m = first_child_58; m; m = m->field_8)
                    if (m->field_0->z_order_e0 > child->z_order_e0)
                    {
                        Insert_4A0530(n, m, 0);
                        curr_child_3c = saved;
                        return;
                    }
                Insert_4A0530(n, last_child_5c, 1);
            }
            break;
        }
    curr_child_3c = saved;
}

// 0x1C-byte shape entry (ctor 0x51E7F0, dtor 0x51EAE0); +0x14 = loaded.
class T4A3A50Shape {
public:
    char pad_00[0x14];
    unsigned char field_14;       // +0x14 loaded flag
    char pad_15[0x1c - 0x15];
    T4A3A50Shape(char* name, int id);
    ~T4A3A50Shape();
};
extern int __cdecl sub_5FF460(char* a1, char* a2);
extern char* __cdecl sub_5FEE50(char* a1, int a2);
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

// 0x4A3A50 — load the +0x45C button shape (sibling of 0x4A3430/0x4A35A0 for
// +0x208/+0x20C, but void): release the old one, build "%s.shp"/"%s" from a
// non-empty name other than 0x653520 ("none"), else use the default name when
// id != -1; drop the shape again when it did not load.
MATCH_FUNC(0x4A3A50)
void TEasy_Panel::LoadButtonShape_4A3A50(char* name, int id)
{
    char buf[260];
    T4A3A50Shape* old = btn_shape_45C;
    if (old != 0)
    {
        old->~T4A3A50Shape();
        Free_5F90B0(old);
        btn_shape_45C = 0;
    }
    if (name != 0 && *name != 0 && sub_5FF460(name, g_str_none_653520) != 0)
    {
        if (sub_5FEE50(name, '.') == 0)
            sub_5FCE14(buf, "%s.shp", name);
        else
            sub_5FCE14(buf, "%s", name);
        btn_shape_45C = (T4A3A50Shape*)(int)new T4A3A50Shape(buf, id);
    }
    else if (id != -1)
    {
        btn_shape_45C = (T4A3A50Shape*)(int)new T4A3A50Shape(g_str_empty_662BE0, id);
    }
    if (btn_shape_45C != 0 && btn_shape_45C->field_14 == 0)
    {
        delete btn_shape_45C;
        btn_shape_45C = 0;
    }
}

// 0x174-byte edit panel (ctor 0x4B2D50).
class T4A4CE0Edit {
public:
    T4A4CE0Edit();
    int Setup_4B2F60(void* a1, int a2, int x, int y, int w, int h, int font,
                     int a8, int a9, int a10, int a11);
    void SetDisplay_4B3760(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void M_4B3740(int a1, int a2);
    void M_408050(int a1, int a2);
    void M_409CB0(int a1, int a2, unsigned char a3);
    void M_4B3830(int a1, int a2, int a3);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x174 - 0xe0];
};

// 0x4A4CE0 — create an edit panel: scale x/y/w (h is a line count), new the
// 0x174-byte panel, set it up through 0x4B2F60 with font a10 (10 when
// negative), the +0x328 bevel / +0x330/+0x338 colours, +0x478/+0x47C/+0x468,
// then 0x4B3830(a11, a12, a13) when string 100 starts with '1', else zeros.
MATCH_FUNC(0x4A4CE0)
int TEasy_Panel::CreateEdit_4A4CE0(int a1, T4A4CE0Edit** out, int a3,
                                     int a4, int a5, int x, int y, int w,
                                     int h, int font, int a11, int a12,
                                     int a13)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    *out = new T4A4CE0Edit;
    if (*out != 0 && (*out)->field_dc == 0)
    {
        T4A3DE0Color* f;
        if (font >= 0)
            f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
        else
            f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
        if ((*out)->Setup_4B2F60(render_area_20, a1, sx, sy, sw, h, f->c0, a4, a3,
                                 a5, a5 != 7))
        {
            if (draw_fill_320)
                (*out)->SetDisplay_4B3760(3, bevel_colors_328[0], bevel_colors_328[1],
                                 bevel_colors_328[2], bevel_colors_328[3],
                                 bevel_colors_328[4], bevel_colors_328[5]);
            (*out)->M_4B3740(btn_color0_330, btn_color0b_334);
            (*out)->M_408050(btn_color1_338, btn_color1b_33C);
            (*out)->M_409CB0(edit_color_478, edit_color2_47C, fill_color_468);
            char* s = GetString_4A2180(100);
            if (s && *s == '1')
                (*out)->M_4B3830(a11, a12, a13);
            else
                (*out)->M_4B3830(0, 0, 0);
            return 1;
        }
    }
    error_dc = 1;
    return 0;
}

// 0x170-byte drop-down list panel (vtable 0x622744, ctor 0x4B1230); its +0xF8
// text and +0x100 list children are text panels.
class T4A4ED0Drop {
public:
    T4A4ED0Drop();
    int Setup_4B1390(void* a1, int a2, int a3, int a4, int a5, int a6, int a7,
                     int a8, int a9, int x, int y, int w, int h, int a14,
                     int a15, int a16, int a17, int a18, int a19, int a20,
                     char** a21, int a22, int a23, int a24, int a25, int a26,
                     int a27, int a28, int a29);
    void M_4B1E00(int a1, int a2, int a3, int a4, int a5, int a6);
    void SetColorScheme_4B1B80(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void SetTextColors_4B1AB0(int a1, int a2);
    void Clear_4B2AD0();
    void M_4A1E50(int a1, int a2);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0xf8 - 0xe0];
    T4A4600Txt* field_f8;         // +0xF8 text child
    char pad_fc[0x100 - 0xfc];
    T4A4600Txt* field_100;        // +0x100 list child
    char pad_104[0x170 - 0x104];
};

// 0x4A4ED0 — panel_ez slot +0x134: create a drop-down list. Scale x/y/w/h and
// the a3/a4 list extents plus an 18-unit item height, build a one-entry " "
// string table (as 0x4A5230), new the 0x170-byte panel and set it up through
// 0x4B1390 with the font a9, then apply the +0x45C shape, +0x328 bevel and
// +0x330..+0x33C colours to it and its two children, clear and activate it.
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4A4ED0)
int TEasy_Panel::CreateDropDown_4A4ED0(int a1, T4A4ED0Drop** out, int a3, int a4, int x,
                         int y, int w, int h, int font)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    int ih = width_14 * 18 / design_w_F8;
    int lw = width_14 * a3 / design_w_F8;
    int lh = height_18 * a4 / design_h_FC;
    if (font >= 0)
        (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
    else
        (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
    char** list = (char**)sub_5F8FF0(1, 4);
    if (list == 0)
    {
        error_dc = 1;
        return 0;
    }
    *list = (char*)sub_5F8FF0(0x14, 1);
    if (*list == 0)
        return 0;
    strcpy(*list, g_64DB20);
    if (error_dc == 0)
    {
        *out = new T4A4ED0Drop;
        if (*out != 0 && (*out)->field_dc == 0)
        {
            T4A3DE0Color* f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
            if ((*out)->Setup_4B1390(render_area_20, a1, f->c0, f->c1, f->c2, 0, 0,
                                     1, 0xff, sx, sy, sw, sh, 0, 0, ih, sh, 0,
                                     lw, lh, list, 1, ih, 0, 0, 0, 0, ih, ih))
            {
                if (btn_shape_45C)
                    (*out)->M_4B1E00((int)btn_shape_45C, 0xe, -1, 8, 10, 12);
                if (draw_fill_320)
                    (*out)->SetColorScheme_4B1B80(3, bevel_colors_328[0], bevel_colors_328[1],
                                     bevel_colors_328[2], bevel_colors_328[3],
                                     bevel_colors_328[4], bevel_colors_328[5]);
                (*out)->SetTextColors_4B1AB0(btn_color0_330, btn_color0b_334);
                (*out)->field_f8->M_4BBAA0(btn_color1_338, btn_color1b_33C);
                T4A4600Txt* l = (*out)->field_100;
                l->SetTextColors_4BBA80(btn_color0_330, btn_color0b_334);
                l->M_4BBAA0(btn_color1_338, btn_color1b_33C);
                (*out)->field_f8->SetColors_67(3, bevel_colors_328[0], bevel_colors_328[1],
                                               bevel_colors_328[2], bevel_colors_328[3],
                                               bevel_colors_328[4], bevel_colors_328[5]);
                (*out)->Clear_4B2AD0();
                (*out)->M_4A1E50(1, 0);
            }
            else
                error_dc = 1;
        }
        else
            error_dc = 1;
    }
    if (*list)
    {
        Free_5F90B0(*list);
        *list = 0;
    }
    Free_5F90B0(list);
    return error_dc == 0;
}
#pragma function(strcpy)

// 0x1C8-byte scrollbar panel (ctor 0x4B8730) and its 0x1D0-byte siblings
// (ctors 0x4B9D20 / 0x4B9E20) sharing the 0x4B8C30 shape / 0x4B8C70 bevel setters.
#include "ui/T4A57B0Scroll.hpp"   // T4A5480Scroll, T4A57B0Scroll
class T4A5640Scroll : public T4A5480Scroll {
public:
    T4A5640Scroll();
    int Setup_4B9D80(void* a1, int a2, int x, int y, int w, int h, int a7,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     int a14);
    char pad_1c8[0x1d0 - 0x1c8];
};
// Panel the 0x4A5480 scrollbar is attached to (0x4BA530).
class T4A5480Owner {
public:
    void SetScrollbar_4BA530(T4A5480Scroll* bar, int a2);
};

// 0x4A5480 — create a scrollbar (fixed width w, scaled x/y/h) for the
// owner panel a3, attach it to the owner, then apply the +0x45C shape and the
// +0x328 bevel colours. No +0xDC on failure.
MATCH_FUNC(0x4A5480)
int TEasy_Panel::CreateScrollbar_4A5480(int a1, T4A5480Scroll** out,
                                     T4A5480Owner* owner, int a4, int x,
                                     int y, int w, int h)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A5480Scroll;
    if (*out == 0 || (*out)->error_dc != 0)
        return 0;
    if (!(*out)->Setup_4B88B0(render_area_20, a1, sx, sy, w, sh, 0, 0, 0, 0, w, w,
                              owner, a4, 0))
        return 0;
    if (owner)
        owner->SetScrollbar_4BA530(*out, 0);
    if (btn_shape_45C)
        (*out)->SetFrames_4B8C30((int)btn_shape_45C, -1, 8, 10, 12);
    if (draw_fill_320)
        (*out)->SetBevel_4B8C70(3, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                         bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    return 1;
}

// 0x4A5640 — create the 0x1D0-byte scroll panel with a scaled rectangle,
// set it up through 0x4B9D80(a3, a4, a5, 1, 0), then the +0x45C shape and
// +0x328 bevel colours.
MATCH_FUNC(0x4A5640)
int TEasy_Panel::CreateScrollbar_4A5640(int a1, T4A5640Scroll** out, int a3,
                                     int a4, int a5, int x, int y, int w,
                                     int h)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A5640Scroll;
    if (*out == 0 || (*out)->error_dc != 0)
        return 0;
    if (!(*out)->Setup_4B9D80(render_area_20, a1, sx, sy, sw, sh, 0, 0, 0, a3, a4,
                              a5, 1, 0))
        return 0;
    if (btn_shape_45C)
        (*out)->SetFrames_4B8C30((int)btn_shape_45C, -1, 8, 10, 12);
    if (draw_fill_320)
        (*out)->SetBevel_4B8C70(3, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                         bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    return 1;
}

// 0x1D0-byte scroll panel created by 0x4A57B0 (ctor 0x4B9E20, setup 0x4B9E70):
// T4A57B0Scroll, ui/T4A57B0Scroll.hpp.

// 0x4A57B0 — slot +0x148: 0x4A5640 for the 0x4B9E20 scroll panel.
MATCH_FUNC(0x4A57B0)
int TEasy_Panel::CreateScrollbar_4A57B0(int a1, T4A57B0Scroll** out, int a3, int a4,
                         int a5, int x, int y, int w, int h)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A57B0Scroll;
    if (*out == 0 || (*out)->error_dc != 0)
        return 0;
    if (!(*out)->Setup_4B9E70(render_area_20, a1, sx, sy, sw, sh, 0, 0, 0, a3, a4,
                              a5, 1, 0))
        return 0;
    if (btn_shape_45C)
        (*out)->SetFrames_4B8C30((int)btn_shape_45C, -1, 8, 10, 12);
    if (draw_fill_320)
        (*out)->SetBevel_4B8C70(3, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                         bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    return 1;
}

// 0x244-byte value control created by 0x4A5920/0x4A5A60 (ctor 0x4B7F20).
#include "ui/T4A5920Ctl.hpp"

// 0x4A5920 — slot +0x150: create the 0x244-byte control (setup a3/a4),
// range a9..a10 step a11 (0x4B84A0) or a single value a9 (0x4B8440), the
// +0x208 picture and the a12/a13 pair (0x4B81A0).
MATCH_FUNC(0x4A5920)
int TEasy_Panel::M_4A5920(int a1, T4A5920Ctl** out, int a3, int a4, int x,
                         int y, int w, int h, int a9, int a10, int a11,
                         int a12, int a13)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A5920Ctl;
    if (*out == 0 || (*out)->error_dc != 0)
        return 0;
    if (!(*out)->Setup_4B8040(render_area_20, a1, sx, sy, sw, sh, a3, a4, 0, 1))
        return 0;
    if (a10 > a9)
        (*out)->M_4B84A0(a9, a10, a11);
    else
        (*out)->SetFrame_4B8440(a9);
    (*out)->M_4B84F0(bg_pic_208);
    (*out)->M_4B81A0(a12, a13);
    return 1;
}

// 0x4A5A60 — slot +0x14C: 0x4A5920 with setup (0, -1) and the a3 value
// set through 0x4B8160(a3, -1).
MATCH_FUNC(0x4A5A60)
int TEasy_Panel::M_4A5A60(int a1, T4A5920Ctl** out, int a3, int x, int y,
                         int w, int h, int a8, int a9, int a10, int a11,
                         int a12)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A5920Ctl;
    if (*out == 0 || (*out)->error_dc != 0)
        return 0;
    if (!(*out)->Setup_4B8040(render_area_20, a1, sx, sy, sw, sh, 0, -1, 0, 1))
        return 0;
    (*out)->M_4B8160(a3, -1);
    if (a9 > a8)
        (*out)->M_4B84A0(a8, a9, a10);
    else
        (*out)->SetFrame_4B8440(a8);
    (*out)->M_4B84F0(bg_pic_208);
    (*out)->M_4B81A0(a11, a12);
    return 1;
}

// 0x4A5BB0 — slot +0x158: place a child at a rect given in the +0xF8/+0xFC
// design resolution, scaled to this panel's size (+0x14/+0x18).
MATCH_FUNC(0x4A5BB0)
void TEasy_Panel::Place_4A5BB0(TPanel* child, int x, int y, int w, int h)
{
    child->slot_07(x * width_14 / design_w_F8, y * height_18 / design_h_FC,
                   w * width_14 / design_w_F8, h * height_18 / design_h_FC);
}

#ifndef MATCHED_NATIVE
// 0x4A5CE0..0x4A6160 — the message-box family: look the message up by
// string id (0x4A2140, 0x200 bytes) or take it as text, create the named
// dialog screen (0x814 bytes, ctor 0x44C790; default names "OKDialog",
// "YesNoDialog", "YesNoCancelDialog") and set it up (0x44C870) with this
// screen's button shape (+0x354/+0x458), the a3/a4 size, the button set
// (0 = OK, 2 = yes/no, 4 = yes/no/cancel) and the message.
class T4A5D40Dlg {
public:
    T4A5D40Dlg(char* name);       // 0x44C790
    int Setup_44C870(TEasy_Panel* parent, char* shape, int shapeId, int a4, int a5,
                     int buttons, char* text, int w, int h, int a10);
    char pad_00[0x814];
};
class T4A6160Dlg {
public:
    T4A6160Dlg(TEasy_Panel* parent, int a1, char* name, int a3, int a4, int a5); // 0x44B400
    char pad_00[0x914];
};
MATCH_FUNC(0x4A5CE0)
void TEasy_Panel::MessageBoxId_4A5CE0(int text, int a2, int a3, int a4, int a5)
{
    char buf[0x200];
    Hook_4A2140(text, buf, 0x200);
    MessageBox_4A5D40(buf, a2, a3, a4, a5);
}

#pragma intrinsic(strcpy)
MATCH_FUNC(0x4A5D40)
void TEasy_Panel::MessageBox_4A5D40(char* text, int a2, int a3, int a4, int a5)
{
    char name[0x100];
    if (a2 && *(char*)a2)
        strcpy(name, (char*)a2);
    else
        strcpy(name, "OKDialog");
    if (g_panel_system_66ea48.FindPanel_49F630(name))
        g_panel_system_66ea48.DestroyPanel_49F960(name);
    T4A5D40Dlg* d = new T4A5D40Dlg(name);
    d->Setup_44C870(this, name_354, btn_shape_id_458, a3, a4, 0, text, 0x78, 0x1e, a5);
}
#pragma function(strcpy)

MATCH_FUNC(0x4A5E50)
int TEasy_Panel::YesNoBoxId_4A5E50(int text, char* name, int w, int h)
{
    char buf[0x200];
    Hook_4A2140(text, buf, 0x200);
    return YesNoBox_4A5EA0(buf, name, w, h);
}

MATCH_FUNC(0x4A5EA0)
int TEasy_Panel::YesNoBox_4A5EA0(char* text, char* name, int w, int h)
{
    T4A5D40Dlg* d;
    if (name && *name)
        d = new T4A5D40Dlg(name);
    else
        d = new T4A5D40Dlg("YesNoDialog");
    return d->Setup_44C870(this, name_354, btn_shape_id_458, w, h, 2, text, 0x78, 0x1e, 1);
}

MATCH_FUNC(0x4A5F70)
int TEasy_Panel::M_4A5F70(char* text, int a2, char* name, int w, int h)
{
    T4A5D40Dlg* d;
    if (name && *name)
        d = new T4A5D40Dlg(name);
    else
        d = new T4A5D40Dlg("YesNoDialog");
    return d->Setup_44C870(this, name_354, btn_shape_id_458, w, h, 2, text, 0x78, 0x1e, 1);
}

MATCH_FUNC(0x4A6040)
int TEasy_Panel::YesNoCancelId_4A6040(int text, char* name, int w, int h)
{
    char buf[0x200];
    Hook_4A2140(text, buf, 0x200);
    return YesNoCancel_4A6090(buf, name, w, h);
}

MATCH_FUNC(0x4A6090)
int TEasy_Panel::YesNoCancel_4A6090(char* text, char* name, int w, int h)
{
    T4A5D40Dlg* d;
    if (name && *name)
        d = new T4A5D40Dlg(name);
    else
        d = new T4A5D40Dlg("YesNoCancelDialog");
    return d->Setup_44C870(this, name_354, btn_shape_id_458, w, h, 4, text, 0x78, 0x1e, 1);
}

MATCH_FUNC(0x4A6160)
void TEasy_Panel::M_4A6160(int a1, char* a2, int a3, int a4, int a5)
{
    if (a2 && *a2)
        new T4A6160Dlg(this, a1, a2, a3, a4, a5);
}

// 0x4A61E0 / 0x4A6240 — busy cursor on/off: flag +0x470, load the wait
// (IDC_WAIT) or arrow cursor into the game, cursor set 6/0, and save/restore
// the mouse pointer's +0x144 setting in +0x488.
class T4A61E0Ptr {
public:
    int GetHotRect_48A860();
    void SetInt_48A850(int v);
};
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(void* inst, const char* name);
MATCH_FUNC(0x4A61E0)
void TEasy_Panel::BusyOn_4A61E0()
{
    *((unsigned char*)this + 0x470) = 1;
    g_game_6645c4->SetCursor_41FA40((int)LoadCursorA(0, (const char*)0x7f8b));
    g_game_6645c4->M_41FAA0(6);
    *(int*)((char*)this + 0x488) = g_game_6645c4->mousePtr_1E8->GetHotRect_48A860();
    ((T4A61E0Ptr*)g_game_6645c4->mousePtr_1E8)->SetInt_48A850(0);
}

MATCH_FUNC(0x4A6240)
void TEasy_Panel::BusyOff_4A6240()
{
    *((unsigned char*)this + 0x470) = 0;
    g_game_6645c4->SetCursor_41FA40((int)LoadCursorA(0, (const char*)0x7f00));
    g_game_6645c4->M_41FAA0(0);
    ((T4A61E0Ptr*)g_game_6645c4->mousePtr_1E8)->SetInt_48A850(*(int*)((char*)this + 0x488));
}
#endif  // MATCHED_NATIVE

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) void* __stdcall SetCapture(void* hwnd);
extern "C" int __cdecl abs(int v);
#pragma intrinsic(abs)

// 0x4A16C0 — mouse-down (button, x, y, ctrl, shift). Inactive (+0x6C/+0x88)
// panels reject. Without capture (+0x68) the point must hit the panel (slot
// +0xCC); the +0x5C child chain gets slot +0x70 first, then, with +0x80 set,
// the press is latched (+0xF1 button, +0xC8..+0xD4 args, +0xD8 time, +0xF0=1)
// and the parent focuses this panel on a left press when +0x74 is set.
// Finally the left/right handlers (+0x94/+0xA8) run.
MATCH_FUNC(0x4A16C0)
int TPanel::MouseDown_4A16C0(int button, int x, int y,
                                             int ctrl, int shift)
{
    int res = 0;
    if (!active_6c)
        return 0;
    if (!field_88)
        return 0;
    if (!mouse_captured_68)
    {
        if (!Contains_CC(x, y))
            return 0;
        for (T4A2280Node* n = last_child_5c; n; n = n->field_4)
        {
            res = n->field_0->MouseDown_70(button, x, y, ctrl, shift);
            if (res)
                return res;
        }
        if (!handle_mouse_80)
            return 0;
        down_button_f1 = button;
        down_x_c8 = x;
        down_y_cc = y;
        down_ctrl_d0 = ctrl;
        down_shift_d4 = shift;
        down_time_d8 = timeGetTime();
        mouse_action_f0 = 1;
        if (tab_stop_74 && parent_40 && down_button_f1 == 1)
            parent_40->SetCurrChild_4A1DD0(this);
    }
    if (!handle_mouse_80)
        return 0;
    if (down_button_f1 == 1)
        res = slot_37(x, y, ctrl, shift);
    else if (down_button_f1 == 2)
        res = slot_42(x, y, ctrl, shift);
    return res;
}

// 0x4A1830 — mouse-move (x, y, ctrl, shift). Without capture: hit test,
// child chain slot +0x74, then own +0x90. With capture: a latched press
// (+0xF0 1/2) that stays within +0xC4 (left) or 40 px (other) is ignored;
// otherwise state 3 (drag) and the left/right/other drag slot +0x9C/+0xB0/+0x90.
MATCH_FUNC(0x4A1830)
int TPanel::MouseMove_4A1830(int x, int y, int ctrl, int shift)
{
    if (!active_6c)
        return 0;
    if (!field_88)
        return 0;
    if (!mouse_captured_68)
    {
        if (!Contains_CC(x, y))
            return 0;
        for (T4A2280Node* n = last_child_5c; n; n = n->field_4)
        {
            int res = n->field_0->MouseMove_74(x, y, ctrl, shift);
            if (res)
                return res;
        }
        if (!handle_mouse_80)
            return 0;
        return slot_36(x, y, ctrl, shift);
    }
    if (!handle_mouse_80)
        return 0;
    if (mouse_action_f0 == 1 || mouse_action_f0 == 2)
    {
        if (down_button_f1 == 1)
        {
            if (abs(x - down_x_c8) <= move_tolerance_c4 && abs(y - down_y_cc) <= move_tolerance_c4)
                return 1;
        }
        else if (abs(x - down_x_c8) <= 0x28 && abs(y - down_y_cc) <= 0x28)
            return 1;
    }
    mouse_action_f0 = 3;
    if (down_button_f1 == 1)
        slot_39(x, y, ctrl, shift);
    else if (down_button_f1 == 2)
        slot_44(x, y, ctrl, shift);
    else
        slot_36(x, y, ctrl, shift);
    return 1;
}

// 0x4A19E0 — mouse-up (button, x, y, ctrl, shift). Without capture: hit test
// and the child chain slot +0x78. With capture: the left/other release slot
// (+0xA0/+0xB4); a zero result clears the latch when the same button rose.
MATCH_FUNC(0x4A19E0)
int TPanel::MouseUp_4A19E0(int button, int x, int y,
                                           int ctrl, int shift)
{
    if (!active_6c)
        return 0;
    if (!field_88)
        return 0;
    if (!mouse_captured_68)
    {
        if (!Contains_CC(x, y))
            return 0;
        for (T4A2280Node* n = last_child_5c; n; n = n->field_4)
        {
            int res = n->field_0->MouseUp_78(button, x, y, ctrl, shift);
            if (res)
                return res;
        }
        return 0;
    }
    if (!handle_mouse_80)
        return 0;
    int res;
    if (down_button_f1 == 1)
        res = slot_40(x, y, ctrl, shift);
    else
        res = slot_45(x, y, ctrl, shift);
    if (res)
        return 0;
    if ((unsigned char)button == down_button_f1)
    {
        down_button_f1 = 0;
        mouse_action_f0 = 0;
    }
    return 1;
}

// 0x4A1BE0 — forward four arguments to the +0x40 parent's slot +0xC4.
MATCH_FUNC(0x4A1BE0)
int TPanel::Forward_4A1BE0(TPanel* who, int code, int id1, int id2)
{
    if (parent_40)
        return parent_40->Notify_C4(who, code, id1, id2);
    return 0;
}

// 0x4A1C70 — capture the mouse: fail when another panel holds the 0x66EA48
// capture, succeed at once when this one does; else SetCapture on the draw
// area's window, register with 0x66EA48 and set +0x68.
MATCH_FUNC(0x4A1C70)
int TPanel::CaptureMouse_4A1C70()
{
    if (g_panel_system_66ea48.GetCapturePanel_48F970()
        && g_panel_system_66ea48.GetCapturePanel_48F970() != (int)this)
        return 0;
    if (g_panel_system_66ea48.GetCapturePanel_48F970() == (int)this)
        return 1;
    SetCapture(render_area_20->Wnd_4);
    g_panel_system_66ea48.SetCapturePanel_5BE8D0((int)this);
    mouse_captured_68 = 1;
    return 1;
}

// 0x4A1D10 — active (+0x6C) and the point lies inside the +0x24 rect.
MATCH_FUNC(0x4A1D10)
int TPanel::Contains_4A1D10(int x, int y)
{
    if (active_6c && x >= clip_rect_24[0] && x <= clip_rect_24[2]
        && y >= clip_rect_24[1] && y <= clip_rect_24[3])
        return 1;
    return 0;
}

// 0x4A1DD0 — set the focused child (+0x3C): the old one loses focus and the
// new one gains it through slot +0xD0 while +0x78 is set.
MATCH_FUNC(0x4A1DD0)
void TPanel::SetCurrChild_4A1DD0(TPanel* child)
{
    if (child == curr_child_3c)
        return;
    if (curr_child_3c && have_focus_78)
        curr_child_3c->SetFocus_D0(0);
    curr_child_3c = child;
    if (child && have_focus_78)
        child->SetFocus_D0(1);
}

// 0x4A1FF0 — link a ring of n panels: each gets (previous, next) through
// slot +0xD4, wrapping at both ends. `this` is unused (`ret 8`).
MATCH_FUNC(0x4A1FF0)
void __stdcall sub_4A1FF0(TPanel** list, short n)
{
    for (int i = 0; i < n; i++)
    {
        TPanel* prev = i == 0 ? list[n - 1] : list[i - 1];
        TPanel* next = i == n - 1 ? list[0] : list[i + 1];
        list[i]->SetTabLinks_D4(prev, next);
    }
}


extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) int __stdcall SelectObject(int dc, int obj);

// Text child at +0x828 of the options screen (pnl_txt layout: +0x100/+0x104
// shorts, +0x108 font; 0x4BCBC0 measures the text into a rect).
class T503FE0Txt {
public:
    virtual void Delete_00(int flags);
    char pad_04[0x100 - 4];
    short field_100;              // +0x100
    short pad_102;
    short field_104;              // +0x104
    short pad_106;
    int field_108;                // +0x108 font
    int GetFont() { return field_108; }
    void MeasureRow_4BCBC0(int dc, short a2, short a3, int* rect, int a5, int a6);
};
#include "gfx/TDrawArea.hpp"   // folded: T503FE0Area, S5AC4Effect, S4B6AAEffect, S461CA0, T45EDE0Sub, S5AC4Draw, S4B69C0Draw, S4B6AADraw


#ifndef MATCHED_NATIVE
#include "globals.hpp"
#include "ui/C_pnl_btn.hpp"

// 0x5038A0 — options screen constructor with a mode (+0x7E4; 1 returns to
// the "Game Screen"): as 0x503350, but the panel is set up centred on the
// 800x600 screen (0x4A23E0) and made the focus panel (0x4A1E50, 0x49F850);
// the cancel-side tab (+0x804) uses text 0x4D06.
struct T5038A0Dd {                // DirectDraw object (g->+0x6C)
    char pad_00[0x18];
    int w_18;                     // +0x18 screen width
    int h_1c;                     // +0x1C screen height
};
class C_TRIBE_Screen_Options_5038A0 : public B503350 {
public:
    virtual void vslot_00(int a1);
    C_TRIBE_Screen_Options_5038A0(int mode);
    void Reload_5047A0();
    int mode_7e4;                 // +0x7E4
    unsigned char waiting_7e8;    // +0x7E8
    char pad_7e9[3];
    TPanel* title_7ec;        // +0x7EC
    TPanel* info_7f0;         // +0x7F0
    TPanel* field_7f4;        // +0x7F4
    TPanel* field_7f8;        // +0x7F8
    TPanel* btn_7fc[5];       // +0x7FC back + 4 tabs
    TPanel* field_810;        // +0x810
    TPanel* field_814;        // +0x814
    TPanel* group_lbl_818;    // +0x818
    TPanel* group_list_81c;   // +0x81C
    TPanel* group_bar_820;    // +0x820
    TPanel* key_lbl_824;      // +0x824
    TPanel* key_list_828;     // +0x828
    TPanel* key_bar_82c;      // +0x82C
    TPanel* note_830;         // +0x830
    unsigned char field_834;      // +0x834 rebinding (byte: 0x504720)
    char pad_835[3];
    int group_838;                // +0x838
    void* hotkeys_83c;            // +0x83C
    int caret_840;                // +0x840
    unsigned last_844;            // +0x844
    unsigned interval_848;        // +0x848

    int M_4A23E0(T5038A0Dd* dd, int a2, char* name, int id, int a5, int x, int y,
                 int w, int h, int a10);
    void M_4A1E50(int a1, short a2);
};
MATCH_FUNC(0x5038A0)
C_TRIBE_Screen_Options_5038A0::C_TRIBE_Screen_Options_5038A0(int mode) : B503350("Options")
{
    TPanel* ring[7];
    for (int k = 0; k < 5; k++)
        btn_7fc[k] = 0;
    field_814 = 0;
    mode_7e4 = mode;
    key_list_828 = 0;
    key_bar_82c = 0;
    hotkeys_83c = g_game_6645c4->hotkeys_10A4;
    waiting_7e8 = 0;
    title_7ec = 0;
    field_7f4 = 0;
    group_lbl_818 = 0;
    group_list_81c = 0;
    group_bar_820 = 0;
    key_lbl_824 = 0;
    info_7f0 = 0;
    field_7f8 = 0;
    group_838 = 0;
    note_830 = 0;
    caret_840 = 0;
    last_844 = 0;
    interval_848 = GetCaretBlinkTime();
    T5038A0Dd* dd = (T5038A0Dd*)g_game_6645c4->drawArea_6C;
    if (!M_4A23E0(dd, 0, "scr6", 0xc3a4, 0, dd->w_18 / 2 - 400, dd->h_1c / 2 - 300, 800, 600, 0)) {
        field_dc = 1;
        return;
    }
    M_4A1E50(1, 0);
    g_panel_system_66ea48.SetFocusPanel_49F850((int)this);
    SetF8_4A3410(field_14, field_18);
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    if (!M_4A4570(this, &title_7ec, 0x2454, 0x2d, 0xf, 0x2c6, 0x1e, 1, 1, 0, 0))
        return;
    if (!M_4A3D40(this, &btn_7fc[0], 0x3ea, 0, 0x30b, 0, 0x11, 0x11, -1, -1, 0))
        return;
    int i = 1;
    for (int y = 0x91; y < 0x145; i++, y += 0x2d) {
        if (!M_4A3DE0(this, &btn_7fc[i], g_662be0, 0, 0xa, y, 0xc8, 0x28, 0, 0, i))
            return;
    }
    M_4A4830(this, &info_7f0, g_662be0, 0x188, 0x203, 0x189, 0x5e, 0xb, 0, 0, 1);
    SetInt_4A6500(info_7f0);
    CTL503350(info_7f0)->SetTextColors_4BBA80(field_330, field_334);
    CTL503350(info_7f0)->M_4BBA40(2);
    CTL503350(btn_7fc[3])->SetTextId_4AF720(0, 0x2457);
    btn_7fc[3]->slot_07(0x182, 0x194, 0x168, 0x25);
    CTL503350(btn_7fc[1])->SetTextId_4AF720(0, 0x4d03);
    btn_7fc[1]->slot_07(0x182, 0x1ba, 0x168, 0x25);
    CTL503350(btn_7fc[4])->SetTextId_4AF720(0, 0x4d04);
    btn_7fc[4]->slot_07(0x5f, 0x170, 0x104, 0x25);
    CTL503350(btn_7fc[2])->SetTextId_4AF720(0, 0x4d06);
    btn_7fc[2]->slot_07(0x6b, 0x21e, 0xe7, 0x25);
    TButtonPanel* back = (TButtonPanel*)btn_7fc[2];
    back->hotkey_2a8 = 0x1b;
    back->hotkeyShift_2ac = 0;
    back->hotkeyCtrl_2b0 = 0;
    back->hotkeyAlt_2b4 = 0;
    if (!M_4A4570(this, &group_lbl_818, 0x2455, 0x5f, 0x48, 0xcd, 0x17, 0, 0, 0, 0))
        return;
    if (!CreateList_4A5230(this, &group_list_81c, 0x5f, 0x5f, 0x104, 0x109, 0xa))
        return;
    if (!M_4A55F0(&group_bar_820, group_list_81c, 0x14))
        return;
    if (!M_4A4570(this, &note_830, 0x4d15, 0x186, 0x2d, 0x152, 0x20, 0, 0, 0, 0))
        return;
    note_830->SetActive_14(0);
    CTL503350(note_830)->SetTextColors_4BBA80(0xff, 0);
    if (!M_4A4570(this, &key_lbl_824, 0x2454, 0x182, 0x48, 0xc8, 0x17, 0, 0, 0, 0))
        return;
    if (!CreateList_4A5230(this, &key_list_828, 0x182, 0x5f, 0x168, 0x131, 0xa))
        return;
    if (!M_4A55F0(&key_bar_82c, key_list_828, 0x14))
        return;
    CTL503350(key_list_828)->M_4BD680(0xf0);
    *(int*)((char*)key_list_828 + 0x174) = 1;
    CTL503350(key_list_828)->M_4BBA00(2);
    M_4A6520(btn_7fc[1], 0x79e0, -1);
    M_4A6520(btn_7fc[3], 0x79e1, -1);
    M_4A6520(btn_7fc[4], 0x79e3, -1);
    M_4A6520(btn_7fc[2], 0x79e4, -1);
    M_4A6520(group_list_81c, 0x79e5, -1);
    M_4A6520(key_list_828, 0x79e6, -1);
    Reload_5047A0();
    ring[0] = group_list_81c;
    ring[1] = key_list_828;
    ring[2] = btn_7fc[3];
    ring[3] = btn_7fc[1];
    ring[4] = btn_7fc[4];
    ring[5] = btn_7fc[2];
    M_4A1FF0(ring, 6);
    SetCurrChild_4A1DD0(group_list_81c);
}
#endif


// 0x503E00 — options screen destructor: drop the 0x5047D0 hook, refresh the
// "Game Screen" panel (0x4DA260), release the child panels (0x4A2120 on
// +0x7EC/+0x7F4/+0x7FC[5]/+0x814), delete +0x828/+0x82C and the cleared
// +0x818..+0x824/+0x7F0 objects, then the screen base dtor 0x4B9B50.
// Written as an address-suffixed dtor view over a local vptr-carrying screen
// base (like 0x4ED7C0) so the vtable and EH-state stores are compiler-emitted.
class T503E00Obj {
public:
    virtual ~T503E00Obj();
};
class T503E00Game {
public:
    void RefreshHelp_4DA260();
};
class B503E00 {
public:
    virtual void vslot_00(int a1);
    ~B503E00();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    void M_5047D0();
    char pad_04[0x7ec - 4];
};
class C_TRIBE_Screen_Options_503E00 : public B503E00 {
public:
    virtual void vslot_00(int a1);
    ~C_TRIBE_Screen_Options_503E00();
    T503E00Obj* field_7ec;        // +0x7EC
    T503E00Obj* field_7f0;        // +0x7F0
    T503E00Obj* field_7f4;        // +0x7F4
    char pad_7f8[0x7fc - 0x7f8];
    T503E00Obj* field_7fc[5];     // +0x7FC
    char pad_810[0x814 - 0x810];
    T503E00Obj* field_814;        // +0x814
    T503E00Obj* field_818;        // +0x818
    T503E00Obj* field_81c;        // +0x81C
    T503E00Obj* field_820;        // +0x820
    T503E00Obj* field_824;        // +0x824
    T503E00Obj* field_828;        // +0x828
    T503E00Obj* field_82c;        // +0x82C
};
class Td503e00 {
public:
    void Other_503e00();
};
MATCH_FUNC(0x503880)
TRIBE_Screen_Options* TRIBE_Screen_Options::D_503880(int flags)
{
    ((Td503e00*)this)->Other_503e00();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x503E00)
C_TRIBE_Screen_Options_503E00::~C_TRIBE_Screen_Options_503E00()
{
    M_5047D0();
    T503E00Game* game = (T503E00Game*)g_panel_system_66ea48.FindPanel_49F630("Game Screen");
    if (game)
        game->RefreshHelp_4DA260();
    Destroy_4A2120(&field_7ec);
    Destroy_4A2120(&field_7f4);
    for (int i = 0; i < 5; i++)
        Destroy_4A2120(&field_7fc[i]);
    Destroy_4A2120(&field_814);
    delete field_828;
    delete field_82c;
    if (field_818)
    {
        delete field_818;
        field_818 = 0;
    }
    if (field_81c)
    {
        delete field_81c;
        field_81c = 0;
    }
    if (field_820)
    {
        delete field_820;
        field_820 = 0;
    }
    if (field_824)
    {
        delete field_824;
        field_824 = 0;
    }
    if (field_7f0)
    {
        delete field_7f0;
        field_7f0 = 0;
    }
}
#endif

// 0x503F40 — slot +0x4C (tick): re-activate the game object when its +0x200
// flag is clear, blink the caret (+0x840 toggled every +0x848 ms, redraw
// through slot +0x20) or hide it when blinking is off, then the base tick.
MATCH_FUNC(0x503F40)
int TRIBE_Screen_Options::Tick_503F40()
{
    if (g_game_6645c4->field_200 == 0)
        g_game_6645c4->Hook_421EC0();
    if (waitingForKey_7e8)
    {
        if (timeGetTime() - lastBlink_844 >= blinkInterval_848)
        {
            caretOn_840 = caretOn_840 == 0;
            SetRedraw_20(1);
            lastBlink_844 = timeGetTime();
        }
    }
    else if (caretOn_840)
    {
        caretOn_840 = 0;
        SetRedraw_20(1);
    }
    return M_4A1160();
}

// 0x503FE0 — slot +0x30 (draw): the base draw, then for a visible active
// screen with blinking on and the caret shown: measure the +0x828 text
// (0x4BCBC0 with its font selected) and draw a two-line 14-pixel caret under
// its right end.
MATCH_FUNC(0x503FE0)
void TRIBE_Screen_Options::Draw_503FE0()
{
    int rect[4];
    Draw_4B9B90();
    if (render_area_20 && visible_70 && active_6c && waitingForKey_7e8 == 1 && caretOn_840)
    {
        BeginDraw_28(0);
        int dc = render_area_20->GetDC_45FE50(0x6553b0);
        if (dc)
        {
            int old = SelectObject(dc, ((T503FE0Txt*)keyList_828)->GetFont());
            keyList_828->MeasureRow_4BCBC0(dc, keyList_828->curLine_104 - keyList_828->topLine_100,
                                keyList_828->curLine_104, rect, 0, 1);
            SelectObject(dc, old);
            render_area_20->ReleaseDC_45FEA0(0x6553b0);
            if (render_area_20->Lock_45FD90(0x6553b0, 1))
            {
                int x = rect[2] - 6;
                int y = rect[3] - 1;
                render_area_20->HLine_461370(x, y, 14, caretOn_840 ? 0xff : 0);
                y++;
                render_area_20->HLine_461370(x, y, 14, caretOn_840 ? 0xff : 0);
                render_area_20->Unlock_45FE10(0x6553b0);
            }
        }
        EndDraw_2C();
    }
}

#ifndef MATCHED_NATIVE
#include "ui/C_cluster_472E50.hpp"
#include "ui/C_vt621F6C_views.hpp"
// 0x504110 — slot +0xC4 (child notify): a click on the key list starts
// waiting for a key, a group-list pick refills the key list, "YesNoDialog"
// yes (0) restores all default hotkeys; the screen's buttons (type 3, code 1)
// by id: 0 quit (0x41F5F0), 1 reset the selected key to its default (clearing
// the line that already uses it), 2 back to the Game Screen (re-opening the
// Config Dialog) or the Main Menu, 3 wait for a key, 4 ask to reset all.
// Id 1 writes the default key back with the OLD ctrl/alt/shift flags (as
// the original does). Case bodies are in original body-address order.
class T504110Hk {                 // 0x472EF0 with byte flags (pushed as dwords)
public:
    void SetHotkey_472EF0(int row, int col, int key, unsigned char ctrl,
                          unsigned char alt, unsigned char shift, int id);
};
#define Hk504110(p) ((T504110Hk*)(p))
MATCH_FUNC(0x504110)
int TRIBE_Screen_Options::Notify_504110(TPanel* who, int code, int id1, int id2)
{
    int row;
    unsigned char ctrl, alt, shift;
    if (reactivatePanel_830)
        reactivatePanel_830->SetActive_14(0);
    if (code == 3) {
        if (who == keyList_828) {
            waitingForKey_7e8 = 1;
            SetRedraw_20(1);
            return M_4A6360((class T4A6360Panel*)who, code, id1, id2);
        }
    } else if (code == 2 && who == groupList_81c) {
        group_838 = groupList_81c->GetSelection_4BD3E0();
        FillKeys_504560(group_838);
        return M_4A6360((class T4A6360Panel*)who, code, id1, id2);
    }
    if (who->Get_4A2060() && !strcmp((char*)who->Get_4A2060(), "YesNoDialog")) {
        if (code == 0) {
            hotkeys_83c->SetDefaultHotkeys_539C80();
            FillKeys_504560(group_838);
            SetRedraw_20(2);
        }
        return M_4A6360((class T4A6360Panel*)who, code, id1, id2);
    }
    if (who && who->panel_type_f2 == 3 && code == 1) {
        switch (id1) {
        case 0:
            g_game_6645c4->M_41F5F0();
            return 1;
        case 2:
            g_game_6645c4->Hook_421E60();
            if (mode_7e4 == 1) {
                g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
                g_panel_system_66ea48.DestroyPanel_49F960("Options");
                new T44C1E0Opts(0, g_panel_system_66ea48.FindPanel_49F630("Game Screen"));
                return 1;
            }
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Options");
            return 1;
        case 4:
            SetRedraw_20(2);
            Set_4A39C0(0, 0xffffff);
            M_4A5F70(GetString_4A2180(0x4d16), 0, 0, 0x1c2, 0x64);
            return 1;
        case 1: {
            int sel = keyList_828->GetSelection_4BD3E0();
            int v = keyList_828->GetSelectedValue_4BD5A0();
            row = v >> 16;
            int col = v & 0xff;
            int key = ((C_cluster_472E50*)hotkeys_83c)->GetKey_472E50(row, col, &ctrl, &alt, &shift);
            unsigned char octrl = ctrl;
            int orow = row;
            unsigned char oalt = alt;
            unsigned char oshift = shift;
            hotkeys_83c->SetDefaultHotkey_53BD10(orow, col);
            int nk = ((C_cluster_472E50*)hotkeys_83c)->GetKey_472E50(row, col, &ctrl, &alt, &shift);
            Hk504110(hotkeys_83c)->SetHotkey_472EF0(orow, col, key, octrl, oalt, oshift, -1);
            int r = hotkeys_83c->ClearKey_53B9E0(&row, nk, alt, ctrl, shift);
            if (r != -1) {
                int nv = (r & 0xff) | (row << 16);
                int line = keyList_828->FindValue_4BD400(nv);
                hotkeys_83c->SetHotkey_472EF0(row, r, 0, 0, 0, 0, -1);
                if (line != -1)
                    keyList_828->ReplaceLine_4BD2B0(
                        line, (int)keyList_828->GetLineText_11C(line), (int)"???", nv);
                if (reactivatePanel_830)
                    reactivatePanel_830->SetActive_14(1);
            }
            Hk504110(hotkeys_83c)->SetHotkey_472EF0(orow, col, nk, octrl, oalt, oshift, -1);
            FillKeys_504560(group_838);
            keyList_828->SetCurLine_4BCEB0(sel);
            SetRedraw_20(1);
            return 1;
        }
        case 3:
            waitingForKey_7e8 = 1;
            SetRedraw_20(1);
            return 1;
        }
    }
    return M_4A6360((class T4A6360Panel*)who, code, id1, id2);
}
#endif

// 0x504560 — fill the selected-line list (+0x828) with the hotkeys of a
// group: one line per named entry, value (group << 16) + index, text the key
// name (with the ctrl/alt/shift bits cleared) or "???" when unbound; keep the
// selection.
class T504560Hk {
public:
    int Count_4731E0(int group);
    int Key_472E50(int row, int col, unsigned char* a, unsigned char* b,
                   unsigned char* c);
};
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#pragma intrinsic(strcpy)
MATCH_FUNC(0x504560)
void TRIBE_Screen_Options::FillKeys_504560(int group)
{
    char buf[256] = "";
    char name[256];
    unsigned char a, b, c;
    int sel = Lst504560(keyList_828)->GetSelection_4BD3E0();
    Lst504560(keyList_828)->Clear_4BD5E0();
    int n = Hk504560(hotkeys_83c)->Count_4731E0(group);
    for (int i = 0; i < n; i++) {
        hotkeys_83c->Name_473010(group, i, name);
        if (name[0]) {
            int v = (group << 16) + i;
            int key = Hk504560(hotkeys_83c)->Key_472E50(group, i, &a, &b, &c);
            if (!key && !a && !b && !c)
                sub_5FCE14(buf, "???");
            else {
                if (a)
                    key &= 0xbfffffff;
                if (b)
                    key &= 0xdfffffff;
                if (c)
                    key &= 0xefffffff;
                strcpy(buf, g_game_6645c4->Name_5BCAD0(key, a, b, c));
            }
            int line = Lst504560(keyList_828)->FindValue_4BD400(v);
            if (line < 0)
                Lst504560(keyList_828)->AppendLine_4BCFB0((int)name, (int)buf, v);
            else
                Lst504560(keyList_828)->ReplaceLine_4BD2B0(line, (int)name, (int)buf, v);
        }
    }
    Lst504560(keyList_828)->SetCurLine_4BCEB0(sel);
}
#pragma function(strcpy)

// 0x504720 — refill the hotkey list from the hotkey table's group names.
MATCH_FUNC(0x504720)
void TRIBE_Screen_Options::FillGroups_504720()
{
    char buf[256];
    keyList_828->Clear_4BD5E0();
    int n = hotkeys_83c->Rows_47D9F0();
    groupList_81c->Clear_4BD5E0();
    for (int i = 0; i < n; i++) {
        hotkeys_83c->Name_473140(i, buf);
        groupList_81c->AppendLine_4BCFB0((int)buf, (int)"", i);
    }
    field_834 = 0;
}

// 0x5047A0 — reload the player's hotkeys, refill the list and reselect the
// current group.
MATCH_FUNC(0x5047A0)
void TRIBE_Screen_Options::Reload_5047A0()
{
    hotkeys_83c->LoadPlayer_472B20(0, 0);
    FillGroups_504720();
    FillKeys_504560(group_838);
}

// 0x5047D0 — two-argument thiscall on the pointer field at +0x83c.
class T472CC0 {
public:
    void Save_472CC0(int a1, int a2);
};
MATCH_FUNC(0x5047D0)
void TRIBE_Screen_Options::M_5047D0()
{
    (*(T472CC0 **)&this->hotkeys_83c)->Save_472CC0(0, 0);
}

// 0x5047E0 — slot +0x7C (double click): the panel-base handler.
MATCH_FUNC(0x5047E0)
int TRIBE_Screen_Options::DblClick_5047E0(int button, int x, int y,
                                            int ctrl, int shift)
{
    return TPanel::DblClick_7C(button, x, y, ctrl, shift);
}

// 0x504810 — slot +0x70 (mouse down): while waiting for a key (+0x7E8) a
// middle click (3) is bound as hotkey 0xFD; stop waiting, redraw, base handler.
MATCH_FUNC(0x504810)
int TRIBE_Screen_Options::MouseDown_504810(int button, int x, int y,
                                             int ctrl, int shift)
{
    if (waitingForKey_7e8 && (char)button == 3)
        Bind_5049E0(0xfd, 0, 0, ctrl, shift);
    waitingForKey_7e8 = 0;
    SetRedraw_20(1);
    return M_4A3370(button, x, y, ctrl, shift);
}

// 0x504870 — slot +0x88: inactive -> 0; waiting for a key -> slot +0x8C,
// else the panel-base handler.
MATCH_FUNC(0x504870)
int TRIBE_Screen_Options::Msg_504870(unsigned msg, unsigned w, int l)
{
    if (!have_focus_78)
        return 0;
    if (!waitingForKey_7e8)
        return M_4A1600(msg, w, l);
    return slot_35(msg, w, l);
}

// 0x5048C0 — slot +0x8C: while waiting for a key, mouse buttons 4/5
// (0x20/0x40) bind as hotkeys 0xFC/0xFB.
MATCH_FUNC(0x5048C0)
int TRIBE_Screen_Options::Msg_5048C0(unsigned msg, unsigned w, int l)
{
    if (waitingForKey_7e8)
    {
        if ((short)w == 0x20)
        {
            Bind_5049E0(0xfc, 0, 0, 0, 0);
            return 1;
        }
        if ((short)w == 0x40)
        {
            Bind_5049E0(0xfb, 0, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}

// 0x504920 — slot +0x80: inactive -> 0; waiting for a key -> slot +0x84,
// else the panel-base handler.
MATCH_FUNC(0x504920)
int TRIBE_Screen_Options::Msg_504920(unsigned msg, unsigned w, int l)
{
    if (!have_focus_78)
        return 0;
    if (!waitingForKey_7e8)
        return M_4A1660(msg, w, l);
    return slot_33(msg, w, l);
}

#ifdef MATCHED_NATIVE
#define TRACE_NOP_504970
#else
#define TRACE_NOP_504970 __asm nop
#endif
// 0x504970 — slot +0x84 (wheel): while waiting for a key, wheel up/down bind
// as hotkeys 0xFF/0xFE with the MK_CONTROL/MK_SHIFT bits of the wparam.
MATCH_FUNC(0x504970)
int TRIBE_Screen_Options::Wheel_504970(unsigned msg, unsigned w, int l)
{
    if (waitingForKey_7e8)
    {
        short delta = (short)(w >> 16);
        if (delta > 0)
        {
            Bind_5049E0(0xff, 0, 0, (short)w & 8, (short)w & 4);
            return 1;
        }
        if (delta < 0)
        {
            Bind_5049E0(0xfe, 0, 0, (short)w & 8, (short)w & 4);
            return 1;
        }
        TRACE_NOP_504970
    }
    return 0;
}

// 0x5049E0 — bind the key to the selected hotkey line: clear the hotkey
// that already uses it (and blank its line), store it, rewrite the selected
// line with the key name, stop waiting and redraw.
// WIP: 45 diff lines. Original keeps `col` (sel & 0xFF) memory-only (computed
// in eax) with spill slots line=+4, col=+8; ours computes col via edi and
// swaps the two slots. Tried hit[3]/hit[2] arrays, sel reuse as line,
// in-place row/col, declaration order, permute.py; w6: separate v/row/col
// locals (45 lines). w6 also fixed `#ifndef MATCHED_NATIVE#pragma intrinsic`
// on one line (the strcpy pragma was swallowed; strcpy is now inline).
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
#define Lst5049E0(p) ((TListPanel*)(p))
// W12: ralog: col's late split piece (prio 71) takes edi; the original reloads col into eax at the
// SetHotkey call (no register piece). raforce on `_col$` (5/30/-50) leaves the diff unchanged.
// blk-near 2026-12-18: 1 try + cached guided_search (no improvement), best blk 21 (baseline), no drop.
// Tried sel local with col = sel & 0xff and row = sel >> 16 instead of masking/shifting row -> 22; guided_search 21 -> 21.
// 2026-12-21 wave 5: `sel` local, row = sel >> 16 before col = sel & 0xff, then hrow = row: MATCH.
MATCH_FUNC(0x5049E0)
void TRIBE_Screen_Options::Bind_5049E0(int key, int a2, int a3, int ctrl,
                                         int shift)
{
    char buf[256] = "";
    if (waitingForKey_7e8)
    {
        int hrow;
        int line;
        int sel = keyList_828->GetSelectedValue_4BD5A0();
        int row = sel >> 16;
        int col = sel & 0xff;
        hrow = row;
        int r = hotkeys_83c->ClearKey_53B9E0(&hrow, key, a3, ctrl, shift);
        if (r != -1)
        {
            int v = (r & 0xff) | (hrow << 16);
            line = Lst5049E0(keyList_828)->FindValue_4BD400(v);
            hotkeys_83c->SetHotkey_472EF0(hrow, r, 0, 0, 0, 0, -1);
            if (line != -1)
                Lst5049E0(keyList_828)->ReplaceLine_4BD2B0(
                    line, (int)Lst5049E0(keyList_828)->GetLineText_11C(line),
                    (int)"???", v);
            if (reactivatePanel_830)
                reactivatePanel_830->SetActive_14(1);
        }
        hotkeys_83c->SetHotkey_472EF0(row, col, key, ctrl, a3, shift, -1);
        g_game_6645c4->Hook_421E60();
        strcpy(buf, g_game_6645c4->Name_5BCAD0(key, ctrl, a3, shift));
        Lst5049E0(keyList_828)->ReplaceLine_4BD2B0(Lst5049E0(keyList_828)->GetSelection_4BD3E0(),
                                       Lst5049E0(keyList_828)->GetCurLineValue_4BD490(),
                                       (int)buf,
                                       Lst5049E0(keyList_828)->GetSelectedValue_4BD5A0());
        waitingForKey_7e8 = 0;
        SetRedraw_20(1);
    }
}
#pragma function(strcpy)
#endif

// 0x504BB0 — slot +0x58 (key): Enter starts waiting for a key; while
// waiting, Esc, an unnamed key, F10 and 0..9 cancel, Ctrl/Alt/Shift pass to
// the base handler, any other key is bound to the selected hotkey line (as
// 0x5049E0 does) and returns -1.
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
MATCH_FUNC(0x504BB0)
int TRIBE_Screen_Options::Key_504BB0(int key, int a5, int alt, int ctrl, int shift)
{
    char buf[256] = "";
    if (key == 0xd && !waitingForKey_7e8) {
        waitingForKey_7e8 = 1;
        SetRedraw_20(1);
        return 1;
    }
    if (key == 0x1b && waitingForKey_7e8) {
        g_game_6645c4->PlaySound_4222C0(3, 0, 0);
        waitingForKey_7e8 = 0;
        SetRedraw_20(1);
        return 1;
    }
    if (waitingForKey_7e8) {
        if (key == 0x11 || key == 0x12 || key == 0x10)
            return Key_4A1500(key, a5, alt, ctrl, shift);
        strcpy(buf, g_game_6645c4->Name_5BCAD0(key, ctrl, alt, shift));
        if (!buf[0] || key == 0x79 || (key >= 0x31 && key <= 0x39) || key == 0x30) {
            g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            waitingForKey_7e8 = 0;
            SetRedraw_20(1);
            return 1;
        }
        int hrow;
        int line;
        int sel = keyList_828->GetSelectedValue_4BD5A0();
        hrow = sel >> 16;
        int row = hrow;
        int col = sel & 0xff;
        int r = hotkeys_83c->ClearKey_53B9E0(&hrow, key, alt, ctrl, shift);
        if (r != -1) {
            int v = (r & 0xff) | (hrow << 16);
            line = keyList_828->FindValue_4BD400(v);
            hotkeys_83c->SetHotkey_472EF0(hrow, r, 0, 0, 0, 0, -1);
            if (line != -1)
                keyList_828->ReplaceLine_4BD2B0(line, (int)keyList_828->GetLineText_11C(line), (int)"???", v);
            if (reactivatePanel_830) {
                reactivatePanel_830->SetActive_14(1);
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            }
        }
        hotkeys_83c->SetHotkey_472EF0(row, col, key, ctrl, alt, shift, -1);
        g_game_6645c4->Hook_421E60();
        keyList_828->ReplaceLine_4BD2B0(keyList_828->GetSelection_4BD3E0(), keyList_828->GetCurLineValue_4BD490(),
                                          (int)buf, keyList_828->GetSelectedValue_4BD5A0());
        waitingForKey_7e8 = 0;
        SetRedraw_20(1);
        return -1;
    }
    return Key_4A1500(key, a5, alt, ctrl, shift);
}
#pragma function(strcpy)
#endif

// 0x505380 — "commandlog - <day>.<month>.<year> - <hour>.<min>" for now.
struct T505380Tm {
    int sec, min, hour, mday, mon, year;
};
extern int __cdecl sub_5FD3A5(int* t);                    // time
extern T505380Tm* __cdecl sub_5FD245(int* t);             // localtime
extern int __cdecl sub_5FCE14_5d(char* dst, char* fmt, int a, int b, int c, int d, int e);
MATCH_FUNC(0x505380)
void TRIBE_Screen_Options::LogName_505380(char* out)
{
    int t;
    sub_5FD3A5(&t);
    T505380Tm* tm = sub_5FD245(&t);
    sub_5FCE14_5d(out, "commandlog - %d.%d.%d - %d.%d", tm->mday, tm->mon, tm->year, tm->hour,
                  tm->min);
}
