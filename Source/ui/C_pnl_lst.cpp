#include "C_pnl_lst.hpp"
#include "ui/C_pnl_txt.hpp"
#include "C_cluster_4BAE20.hpp"
#include "C_cluster_4AF360.hpp"
#include "ui/C_cluster_49F630.hpp"

extern "C" int __stdcall sub_4BCF50(int v);
extern int (__stdcall *g_61C3C8)();

// C_vt622744 — the 0x622744 panel object whose rows are rewritten by the
// 0x4F4Dxx loader. It shares the row geometry offsets with C_pnl_lst but keeps
// a different +0x100/+0x168 layout (pointer and dword).
#include "ui/C_pnl_txt.hpp"
#include "ui/C_cluster_4B8B20.hpp"
#include "ui/S4BD5A0.hpp"
#include "ui/S4BD5E0.hpp"
// C_vt622744 authoritative class lives in ui/C_vt6258F8.hpp now: its row
// bodies here use the class's fields and matched method signatures.
#include "ui/C_vt6258F8.hpp"
#include "ui/C_pnl_scbr.hpp"

// 0x4B1310 — C_vt622744 destructor (vtable 0x622744): release the +0xFC/+0x100/
// +0x104/+0xF8 child objects through the member-shaped 4A2120 (passed the field's
// address), then the automatic panel-base dtor 4A03B0. The helper name carries
// the address suffix; the shadow base gives the automatic vptr store + EH frame.
class SdBaseB1310 {
public:
    virtual void Vt_00();
    ~SdBaseB1310();
    char pad_04[0xf8 - 4];
};
class C_vt622744_4B1310 : public SdBaseB1310 {
public:
    void* f8;                     // +0xF8
    void* fc;                     // +0xFC
    void* f100;                   // +0x100
    void* f104;                   // +0x104
    ~C_vt622744_4B1310();
    void Destroy_4A2120_4A2120(void* p);
};

// 0x4B1230 — C_vt622744 constructor body: run the panel-base init 0x4A0270,
// install the 0x622744 vtable, zero the child pointers/geometry/colour block,
// set the +0xF2 mode byte to 6, +0x144 = 1, +0x158 = white, +0x168 = 2.
MATCH_FUNC(0x4B1230)
C_vt622744* C_vt622744::Ctor_4B1230()
{
    ((C_vt621F6C*)this)->Hook_4A0270();
    *(int*)this = 0x622744;
    text_f8 = 0;
    button_fc = 0;
    list_100 = 0;
    scrollbar_104 = 0;
    drop_state_108 = 0;
    row_base_10c = 0;
    opens_up_134 = 0;
    field_140 = 0;
    highlight_148 = 0;
    scheme_14c = 0;
    scheme_colors_150[0] = 0;
    scheme_colors_150[1] = 0;
    scheme_colors_150[2] = 0;
    scheme_colors_150[3] = 0;
    scheme_colors_150[4] = 0;
    scheme_colors_150[5] = 0;
    field_15c = 0;
    field_160 = 0;
    field_164 = 0;
    field_16c = 0;
    panel_type_f2 = 6;
    field_144 = 1;
    field_158 = 0xffffff;
    field_168 = 2;
    return this;
}

// 0x4B1390 children: text panel (0x1A8, ctor 0x4B9F70), button (0x2D8, ctor
// 0x4B2C00(owner)), list panel (0x1CC, ctor 0x4B5950), scroll bar (0x1C8,
// ctor 0x4B8730).
class T4B1390Txt {
public:
    T4B1390Txt();
    int Setup_4BA310(int a1, void* a2, int a3, int a4, int a5, int a6, int a7,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     unsigned char a14, int a15, int a16);
    void SetAlign_4BB9E0(int a1, int a2);
    char pad_00[0x1a8];
};
class T4B1390Btn {
public:
    T4B1390Btn(void* owner);
    int Setup_4AF2E0(int a1, void* a2, int a3, int a4, int a5, int a6, int a7,
                     int a8, int a9, int a10);
    char pad_00[0x2d8];
};
class T4B1390Lst {
public:
    T4B1390Lst();
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05(int a1);
    int Setup_4BA390(int a1, void* a2, int a3, int a4, int a5, int a6, int a7,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     unsigned char a14, int a15, int* a16, int a17);
    void SetInt_4B5A00(int a1);
    void M_4BCE70(int a1);
    void SetScrollbar_4BA530(void* a1, int a2);
    char pad_04[0x1cc - 4];
};
class T4B1390Scb {
public:
    T4B1390Scb();
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05(int a1);
    int Setup_4B88B0(void* a1, void* a2, int a3, int a4, int a5, int a6,
                     char* a7, char* a8, char* a9, char* a10, int a11, int a12,
                     void* a13, int a14, int a15);
    char pad_04[0x1c8 - 4];
};
extern char g_662be0[];

extern void __cdecl sub_5F90B0(void* p);
class Td4b1310 {
public:
    void Other_4b1310();
};
MATCH_FUNC(0x4B12F0)
C_vt622744* C_vt622744::D_4B12F0(int flags)
{
    ((Td4b1310*)this)->Other_4b1310();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4B1310)
C_vt622744_4B1310::~C_vt622744_4B1310()
{
    Destroy_4A2120_4A2120(&fc);
    Destroy_4A2120_4A2120(&f100);
    Destroy_4A2120_4A2120(&f104);
    Destroy_4A2120_4A2120(&f8);
}

// 0x4B1390 — set up the list box: record the geometry (+0x10C row, +0x110..
// +0x130, +0x138, +0x13C), run the panel setup 0x4A0460, then create and set
// up the text panel (+0xF8), the button (+0xFC), the list (+0x100) and the
// scroll bar (+0x104), link the scroll bar to the list and lay them out with
// 0x4B1E60(1). Returns 1, 0 when any allocation/setup fails.
MATCH_FUNC(0x4B1390)
int C_vt622744::Setup_4B1390(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                         unsigned char a9, int a10, int a11, int a12, int a13, int a14,
                         short a15, int a16, int a17, int a18, int a19, int a20,
                         int* a21, int a22, int a23, int a24, int a25, int a26, int a27,
                         int a28, int a29)
{
    row_base_10c = a15;
    text_w_110 = a12 - a16 - 1;
    text_h_114 = a13;
    btn_w_118 = a16;
    btn_h_11c = a17;
    list_w_120 = a19;
    list_h_124 = a20;
    scroll_w_128 = a23;
    field_12c = a28;
    field_130 = a29;
    row_h_138 = a5;
    *(int*)&field_13c = a9;
    ((C_vt621F6C*)this)->Setup_4A0460(a1, a2, a10, a11, a12, a13, 0);
    T4B1390Txt* txt = new T4B1390Txt;
    text_f8 = txt;
    if (txt == 0)
        return 0;
    if (!txt->Setup_4BA310(a1, this, 0, 0, text_w_110, text_h_114, a3, a4, a5, 0,
                           a6, a7, a8, a9, a14, a21[row_base_10c]))
        return 0;
    ((T4B1390Txt*)text_f8)->SetAlign_4BB9E0(0, 1);
    T4B1390Btn* btn = new T4B1390Btn(this);
    button_fc = btn;
    if (btn == 0)
        return 0;
    if (!btn->Setup_4AF2E0(a1, this, 0, 0, btn_w_118, btn_h_11c, 6, 0, 1, 0))
        return 0;
    T4B1390Lst* lst = new T4B1390Lst;
    list_100 = lst;
    if (lst == 0)
        return 0;
    if (!lst->Setup_4BA390(a1, this, 0, 0, list_w_120, list_h_124, a3, a4, a5, 0,
                           a6, a7, a8, a9, a14, a21, a22))
        return 0;
    ((T4B1390Lst*)list_100)->SetInt_4B5A00(1);
    ((T4B1390Lst*)list_100)->slot_05(0);
    ((T4B1390Lst*)list_100)->M_4BCE70(row_base_10c);
    T4B1390Scb* scb = new T4B1390Scb;
    scrollbar_104 = scb;
    if (scb == 0)
        return 0;
    if (!scb->Setup_4B88B0(render_area_20, this, 0, 0, scroll_w_128, list_h_124, g_662be0,
                           g_662be0, g_662be0, g_662be0, field_12c, field_130,
                           list_100, (short)a22, 0))
        return 0;
    ((T4B1390Lst*)list_100)->SetScrollbar_4BA530(scrollbar_104, 0);
    ((T4B1390Scb*)scrollbar_104)->slot_05(0);
    SetDropState_4B1E60(1);
    return 1;
}

// 0x4B1700 — tail-call forwarder to 0x4A0A50.
extern void sub_4A0A50();
MATCH_FUNC(0x4B1700)
void __cdecl sub_4B1700()
{
    sub_4A0A50();
}

// 0x4B1710 — redraw the drop-down's children while it is attached, visible and
// active: show the scroll bar only when the list has more rows (0x4BCE40) than
// fit (0x4BCE50), force a full redraw on all four children, then draw the text
// panel (slot +0x30), the button (0x4AFAA0), the list (slot +0x30) and the
// scroll bar (0x4B9470).
MATCH_FUNC(0x4B1710)
void C_vt622744::Redraw_4B1710()
{
    if (render_area_20 && visible_70 && active_6c)
    {
        int fit = ((C_pnl_txt*)list_100)->GetVisibleLines_4BCE50();
        if (((C_pnl_txt*)list_100)->GetLineCount_4BCE40() > fit)
            ((C_vt621F6C*)scrollbar_104)->SetActive_14(1);
        else
            ((C_vt621F6C*)scrollbar_104)->SetActive_14(0);
        ((C_vt621F6C*)text_f8)->need_redraw_38 = 1;
        ((C_vt621F6C*)button_fc)->need_redraw_38 = 1;
        ((C_vt621F6C*)list_100)->need_redraw_38 = 1;
        ((C_vt621F6C*)scrollbar_104)->need_redraw_38 = 1;
        ((C_vt621F6C*)text_f8)->Draw_30();
        ((C_pnl_btn*)button_fc)->DrawSelf_4AFAA0();
        ((C_vt621F6C*)list_100)->Draw_30();
        ((C_pnl_scbr*)scrollbar_104)->Draw_4B9470();
    }
}

// 0x4B17C0 — mouse-down override: make this the parent's current child; while
// the list is dropped open (+0x108 == 2) a click outside the list and scroll bar
// closes it (0x4B1E60(1)) and re-selects the current row. Otherwise the base
// 0x4A16C0 handles it.
MATCH_FUNC(0x4B17C0)
int C_vt622744::MouseDown_4B17C0(int button, int x, int y, int ctrl, int shift)
{
    if (tab_stop_74 && parent_40)
        ((C_vt621F6C*)parent_40)->SetCurrChild_4A1DD0((C_vt621F6C*)this);
    if (drop_state_108 == 2)
    {
        int in_list = ((C_vt621F6C*)list_100)->Contains_CC(x, y);
        int in_scb;
        if (scrollbar_104)
            in_scb = ((C_vt621F6C*)scrollbar_104)->Contains_CC(x, y);
        else
            in_scb = 0;
        if (!in_list && !in_scb)
        {
            SetDropState_4B1E60(1);
            SelectByValue_4B2810(row_base_10c);
            return 1;
        }
    }
    return ((C_vt621F6C*)this)->MouseDown_4A16C0(button, x, y, ctrl, shift);
}

// 0x4B1870 — mouse-move override: forwards to the base 0x4A1830.
MATCH_FUNC(0x4B1870)
int C_vt622744::MouseMove_4B1870(int x, int y, int ctrl, int shift)
{
    return ((C_vt621F6C*)this)->MouseMove_4A1830(x, y, ctrl, shift);
}

// 0x4B1890 — slot +0x58 key: with the focus flag (+0x78) up/down opens the
// closed list and Escape closes the open one; otherwise the base key handler
// 0x4A1500, and an open list that lost the focus copies the selected row into
// the text panel, closes and notifies the parent (slot +0xC4).
MATCH_FUNC(0x4B1890)
int C_vt622744::Key_4B1890(unsigned key, int a5, int alt, int ctrl, int shift)
{
    if (have_focus_78 && (key == 0x28 || key == 0x26) && drop_state_108 == 1) {
        SetDropState_4B1E60(2);
        return 1;
    }
    if (have_focus_78 && key == 0x1b && drop_state_108 == 2) {
        SetDropState_4B1E60(1);
        return 1;
    }
    int r = Key_4A1500(key, a5, alt, ctrl, shift);
    if (drop_state_108 == 2 && have_focus_78 == 0) {
        ((C_pnl_lst*)text_f8)->SetTextLines_FC(((C_pnl_lst*)list_100)->GetCurLineValue_4BD490(), 0);
        SetDropState_4B1E60(1);
        if (parent_40)
            parent_40->Notify_C4(this, 0, 0, 0);
    }
    return r;
}

// 0x4B1970 — slot +0xC4 child notify: code 2 from the drop button opens the
// closed list; code 3 (or 2 with id2 == 1) from the list selects row id1,
// copies its text, closes and notifies the parent. Always ends in 0x4A1BE0.
MATCH_FUNC(0x4B1970)
int C_vt622744::Notify_4B1970(C_vt621F6C* who, int code, int id1, int id2)
{
    if (who == button_fc) {
        if (code == 2 && drop_state_108 == 1)
            SetDropState_4B1E60(2);
    } else if (who == list_100) {
        if (code == 3 || (code == 2 && id2 == 1)) {
            row_base_10c = (short)id1;
            ((C_pnl_lst*)text_f8)->SetTextLines_FC(
                (int)((C_pnl_lst*)list_100)->GetLineText_11C(row_base_10c), 0);
            SetDropState_4B1E60(1);
            if (parent_40)
                parent_40->Notify_C4(this, 0, 0, 0);
        }
    }
    return Forward_4A1BE0(who, code, id1, id2);
}

// 0x4B1A20 — slot 3 (resize): run the base 0x4A0630, then re-lay the list
// part: mode 1 (+0x108) keeps the button column (+0x118) on the right and
// re-runs 0x4B1E60(0)/(1); mode 2 puts the list below the text row and
// re-runs 0x4B1E60(1)/(2).
MATCH_FUNC(0x4B1A20)
void C_vt622744::Resize_4B1A20(int a1, int a2, int a3, int a4)
{
    ((C_vt621F6C*)this)->SetPosSize_4A0630(a1, a2, a3, a4);
    if (drop_state_108 == 1)
    {
        text_w_110 = width_14 - btn_w_118 - 1;
        text_h_114 = height_18;
        SetDropState_4B1E60(0);
        SetDropState_4B1E60(1);
    }
    else if (drop_state_108 == 2)
    {
        list_w_120 = width_14;
        list_h_124 = height_18 - text_h_114 - 1;
        SetDropState_4B1E60(1);
        SetDropState_4B1E60(2);
    }
}

MATCH_FUNC(0x4B1AE0)
void C_vt622744::M_4B1AE0(int v)
{
    field_168 = v;
    if (text_f8 != 0)
    {
        if (highlight_148 == 0)
            ((S4BBA00*)text_f8)->M_4BBA40(v);
    }
}

MATCH_FUNC(0x4B1AB0)
void C_vt622744::SetTextColors_4B1AB0(int a1, int a2)
{
    field_158 = a1;
    field_15c = a2;
    if (text_f8 != 0)
        ((S4BBA00*)text_f8)->SetTextColors_4BBA80(a1, a2);
}

MATCH_FUNC(0x4B1E00)
void C_vt622744::M_4B1E00(int a1, int a2, int a3, int a4, int a5, int a6)
{
    if (button_fc != 0)
    {
        if (a1 != 0)
            ((C_cluster_4AF360*)button_fc)->SetShape_4AF4D0(0, a1, a2);
        else
            ((C_cluster_4AF360*)button_fc)->SetShape_4AF4D0(0, 0, -1);
    }
    if (scrollbar_104 != 0)
        ((S4B8C30*)scrollbar_104)->SetFrames_4B8C30(a1, a3, a4, a5, a6);
}

MATCH_FUNC(0x4B1B10)
void C_vt622744::M_4B1B10(int v)
{
    field_140 = v;
    if (text_f8 != 0)
    {
        int saved = drop_state_108;
        drop_state_108 = 0;
        SetDropState_4B1E60(saved);
    }
}

MATCH_FUNC(0x4B1B40)
void C_vt622744::M_4B1B40(int v)
{
    field_144 = v;
    if (text_f8 != 0)
    {
        ((C_pnl_lst*)text_f8)->SetFrame_4BBBD0(v, field_13c);
        ((C_vt621F6C*)this)->SetRedraw_20(1);
    }
}

// 0x4B1B80 — set the colour scheme: store the mode (+0x14C) and the six
// colour bytes (+0x150..+0x155), then for each child (+0xF8 text, +0x100 list,
// +0x104 scroll bar, +0xFC button) map the mode to the child's own scheme id
// in +0x14C and forward it with the six colours.
class T4B1B80Pnl {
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
    virtual void slot_61();
    virtual void slot_62();
    virtual void slot_63();
    virtual void slot_64();
    virtual void slot_65();
    virtual void slot_66();
    virtual void SetColors_67(int mode, unsigned char c0, unsigned char c1,
                              unsigned char c2, unsigned char c3, unsigned char c4,
                              unsigned char c5);   // +0x10C
};
class T4B1B80Scb {
public:
    void SetColors_4B8C70(int mode, unsigned char c0, unsigned char c1, unsigned char c2,
                          unsigned char c3, unsigned char c4, unsigned char c5);
};
class T4B1B80Btn {
public:
    void SetColors_4AF930(int mode, unsigned char c0, unsigned char c1, unsigned char c2,
                          unsigned char c3, unsigned char c4, unsigned char c5);
};
MATCH_FUNC(0x4B1B80)
void C_vt622744::SetColorScheme_4B1B80(int mode, int a2, int a3, int a4,
                          int a5, int a6, int a7)
{
    scheme_14c = mode;
    scheme_colors_150[0] = a2;
    scheme_colors_150[1] = a3;
    scheme_colors_150[2] = a4;
    scheme_colors_150[3] = a5;
    scheme_colors_150[4] = a6;
    scheme_colors_150[5] = a7;
    if (text_f8 != 0)
    {
        switch (mode)
        {
        case 1: scheme_14c = 1; break;
        case 2: scheme_14c = 5; break;
        case 3: scheme_14c = 6; break;
        case 4: scheme_14c = 7; break;
        default: scheme_14c = 0; break;
        }
        ((T4B1B80Pnl*)text_f8)->SetColors_67(scheme_14c, a2, a3, a4, a5, a6, a7);
    }
    if (list_100 != 0)
    {
        switch (mode)
        {
        case 1: scheme_14c = 1; break;
        case 2: scheme_14c = 2; break;
        case 3: scheme_14c = 3; break;
        case 4: scheme_14c = 4; break;
        default: scheme_14c = 0; break;
        }
        ((T4B1B80Pnl*)list_100)->SetColors_67(scheme_14c, a2, a3, a4, a5, a6, a7);
    }
    if (scrollbar_104 != 0)
    {
        switch (mode)
        {
        case 1: scheme_14c = 1; break;
        case 2: scheme_14c = 2; break;
        case 3: scheme_14c = 3; break;
        case 4: scheme_14c = 4; break;
        default: scheme_14c = 0; break;
        }
        ((T4B1B80Scb*)scrollbar_104)->SetColors_4B8C70(scheme_14c, a2, a3, a4, a5, a6, a7);
    }
    if (button_fc != 0)
    {
        switch (mode)
        {
        case 1: scheme_14c = 1; break;
        case 2: scheme_14c = 2; break;
        case 3: scheme_14c = 3; break;
        case 4: scheme_14c = 4; break;
        default: scheme_14c = 0; break;
        }
        ((T4B1B80Btn*)button_fc)->SetColors_4AF930(scheme_14c, a2, a3, a4, a5, a6, a7);
    }
}

// 0x4B1E60 helpers: the child/parent panel view (slot +0x14 show, +0x18 tab
// links, +0x1C set rect, +0x20 redraw, +0xC4 notify; the 0x47DA00/0x49F620/
// 0x5C07A0/0x5C05A0 x/y/w/h getters; the pnl_lst row-count getters
// 0x4BCE40/0x4BCE50 and its +0x198 border / +0x19C row gap).
class T4B1E60Pnl {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05(int a1);
    virtual void slot_06(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, void* a10, void* a11, void* a12, void* a13);
    virtual void slot_07(int x, int y, int w, int h);
    virtual void slot_08(int a1);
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
    virtual void slot_49(void* from, int a2, int a3, int a4);
    int GetX_47DA00();
    int GetY_49F620();
    int GetW_5C07A0();
    int GetH_5C05A0();
    int M_4BCE40();
    int GetVisibleLines_4BCE50();
    void SetCurrChild_4A1DD0(void* child);
    void M_4A1E50(int a1, int a2);
    char pad_04[0x40 - 4];
    T4B1E60Pnl* field_40;         // +0x40
    char pad_44[0x6c - 0x44];
    int field_6c;                 // +0x6C
    char pad_70[0x198 - 0x70];
    int field_198;                // +0x198
    int field_19c;                // +0x19C
};
struct T4B1E60Area {
    char pad_00[0x18];
    int field_18;
    int field_1c;
};

// 0x4B1E60 — set the drop-down state (+0x108): 1 = closed (text + button
// only), 2 = open (list and scroll bar shown below, or above when the list
// would leave the screen). Re-links the tab order of the children, resizes
// the panel and updates the focus/notification state.
// WIP (2192 vs 2190 bytes, 14 diff lines, everything else identical): (1) the
// closed-state width f110+f118+1 loads +0x118 before +0x110 (original: +0x110
// into eax first); operand order, temporaries, unsigned, cw++ and statement
// order around field_f5 = 1 don't move it; (2) in the "fits below" branch
// (room >= over) VC6 puts h in ebp and the 0x4BCE50 result in edi, the
// original the other way round (tried a separate h, reusing vis/over for
// the compare, hoisted declarations; `CE50() < CE40()` swaps the registers
// but flips the compare to cmp ebp,eax/jge).
// w2: all operand orders / splits of cw, reusing h for h2, a fresh local for
// the CE50 result, dead `h = h2`, a separate c40 local: all byte-identical.
// Bucket SCHED (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W5-05: (2) fixed: `CE40() > +CE50()` (unary plus makes VC6 evaluate the right
// call first into a temp: ebp, cmp eax,ebp/jle). Left: only (1). Arm-order tests
// show the cw operand order follows which of +0x110/+0x118 the IL meets first
// (our first slot_06 arm reads +0x118 first, as does the original's); all cw
// spellings, inline Sum helper, w1/w2 locals, dead `(void)field_110`: no change.
// W10: it is the commutative-add key rule: opdump5 shows the add's operands as
// CSE address temps, +0x118 id 0x52E (hash 0x8007) before +0x110 id 0x53C
// (0x0007). A named `int* pw = &text_w_110` (0..7 pads) is copy-propagated
// back into the temp (12 lines). Needs the +0x110 temp id = 3 mod 4. SymPad
// scan 0..65: flat.
WIP_FUNC(0x4B1E60)
void C_vt622744::SetDropState_4B1E60(int v)
{
    if (v == drop_state_108)
        return;
    T4B1E60Pnl* parent = (T4B1E60Pnl*)parent_40;
    int px;
    int py;
    int pw;
    int ph;
    if (parent != 0)
    {
        px = parent->GetX_47DA00();
        py = ((T4B1E60Pnl*)parent_40)->GetY_49F620();
        pw = ((T4B1E60Pnl*)parent_40)->GetW_5C07A0();
        ph = ((T4B1E60Pnl*)parent_40)->GetH_5C05A0();
    }
    else
    {
        px = 0;
        py = 0;
        pw = ((T4B1E60Area*)render_area_20)->field_18;
        ph = ((T4B1E60Area*)render_area_20)->field_1c;
    }
    int old = drop_state_108;
    drop_state_108 = 0;
    if (v == 1)
    {
        if (old == 2 && parent_40 != 0 && ((T4B1E60Pnl*)parent_40)->field_40 != 0)
        {
            if (clip_rect_24[0] < px || clip_rect_24[1] < py || clip_rect_24[2] > pw + px - 1 ||
                clip_rect_24[3] > ph + py - 1)
                ((T4B1E60Pnl*)parent_40)->field_40->slot_08(2);
        }
        ((T4B1E60Pnl*)list_100)->slot_05(0);
        ((T4B1E60Pnl*)scrollbar_104)->slot_05(0);
        if (field_140 == 1)
        {
            ((T4B1E60Pnl*)button_fc)->slot_06(7, 0, 0, 1, 0, btn_w_118, btn_w_118,
                                             btn_h_11c, btn_h_11c, 0, 0, 0, 0);
            ((T4B1E60Pnl*)text_f8)->slot_06(7, 1, 0, 0, 0, text_w_110, text_w_110,
                                             text_h_114, text_h_114, button_fc, 0, 0, 0);
        }
        else
        {
            ((T4B1E60Pnl*)text_f8)->slot_06(7, 0, 0, 1, 0, text_w_110, text_w_110,
                                             text_h_114, text_h_114, 0, 0, 0, 0);
            ((T4B1E60Pnl*)button_fc)->slot_06(7, 1, 0, 0, 0, btn_w_118, btn_w_118,
                                             btn_h_11c, btn_h_11c, text_f8, 0, 0, 0);
        }
        clip_to_parent_f5 = 1;
        int cw = text_w_110 + 1 + btn_w_118;
        int ch = text_h_114;
        if (opens_up_134 != 0)
        {
            ((T4B1E60Pnl*)this)->slot_07(x_0c - px, y_10 + height_18 - ch - py,
                                         cw, ch);
            opens_up_134 = 0;
        }
        else
        {
            ((T4B1E60Pnl*)this)->slot_07(x_0c - px, y_10 - py, cw, ch);
        }
        if (parent_40 != 0)
            ((T4B1E60Pnl*)parent_40)->slot_08(1);
        else
            ((T4B1E60Pnl*)this)->slot_08(1);
        ((T4B1E60Pnl*)this)->SetCurrChild_4A1DD0(text_f8);
        if (old == 2)
        {
            if (g_66EA48.FocusChild_49F910() == 0)
                g_66EA48.SetFocusPanel_49F850(0);
            if (parent_40 != 0)
                ((T4B1E60Pnl*)parent_40)->slot_49(this, 2, 0, 0);
            ((T4B1E60Pnl*)this)->M_4A1E50(2, 0);
        }
    }
    else if (v == 2)
    {
        ((T4B1E60Pnl*)list_100)->slot_05(1);
        int gap = ((T4B1E60Pnl*)list_100)->field_19c;
        if (gap == 0)
        {
            int brd = ((T4B1E60Pnl*)list_100)->field_198;
            list_h_124 = ((T4B1E60Pnl*)list_100)->M_4BCE40() * (row_h_138 + 2) + brd * 2;
        }
        else
        {
            int brd = ((T4B1E60Pnl*)list_100)->field_198;
            list_h_124 = ((T4B1E60Pnl*)list_100)->M_4BCE40() * (row_h_138 + gap * 2 + 1) + brd * 2;
        }
        ((T4B1E60Pnl*)list_100)->slot_07(0, 0, list_w_120, list_h_124);
        int vis = ((T4B1E60Pnl*)list_100)->GetVisibleLines_4BCE50();
        if (((T4B1E60Pnl*)list_100)->M_4BCE40() > vis)
            ((T4B1E60Pnl*)scrollbar_104)->slot_05(1);
        else
            ((T4B1E60Pnl*)scrollbar_104)->slot_05(0);
        if (field_140 == 1)
        {
            ((T4B1E60Pnl*)button_fc)->slot_06(7, 0, 0, 1, 0, btn_w_118, btn_w_118,
                                             btn_h_11c, btn_h_11c, 0, 0, 0, 0);
            ((T4B1E60Pnl*)text_f8)->slot_06(7, 1, 0, 0, 0, text_w_110, text_w_110,
                                             text_h_114, text_h_114, button_fc, 0, 0, 0);
        }
        else
        {
            ((T4B1E60Pnl*)text_f8)->slot_06(7, 0, 0, 1, 0, text_w_110, text_w_110,
                                             text_h_114, text_h_114, 0, 0, 0, 0);
            ((T4B1E60Pnl*)button_fc)->slot_06(7, 1, 0, 0, 0, btn_w_118, btn_w_118,
                                             btn_h_11c, btn_h_11c, text_f8, 0, 0, 0);
        }
        ((T4B1E60Pnl*)scrollbar_104)->slot_06(10, 1, 1, 0, 0, scroll_w_128, scroll_w_128, 0, 0,
                                          0, text_f8, 0, 0);
        ((T4B1E60Pnl*)list_100)->slot_06(8, 0, 1, 1, 0, 0, 0, 0, 0, 0, text_f8,
                                          scrollbar_104, 0);
        int h = list_h_124 + text_h_114 + 1;
        clip_to_parent_f5 = 0;
        int w = list_w_120;
        ((T4B1E60Pnl*)this)->slot_07(x_0c - px, y_10 - py, w, h);
        if (((T4B1E60Pnl*)list_100)->GetH_5C05A0() + ((T4B1E60Pnl*)list_100)->GetY_49F620() >
            ((T4B1E60Area*)render_area_20)->field_1c - 4)
        {
            int over = ((T4B1E60Pnl*)list_100)->GetH_5C05A0() +
                       ((T4B1E60Pnl*)list_100)->GetY_49F620() -
                       ((T4B1E60Area*)render_area_20)->field_1c + 4;
            int room = ((T4B1E60Pnl*)list_100)->GetH_5C05A0() - y_10 + 4;
            if (room < over)
            {
                if (room > 0)
                {
                    list_h_124 -= room;
                    ((T4B1E60Pnl*)list_100)->slot_07(0, 0, list_w_120, list_h_124);
                    int gap = ((T4B1E60Pnl*)list_100)->field_19c;
                    if (gap == 0)
                    {
                        int brd = ((T4B1E60Pnl*)list_100)->field_198;
                        list_h_124 = ((T4B1E60Pnl*)list_100)->GetVisibleLines_4BCE50() * (row_h_138 + 2) + brd * 2;
                    }
                    else
                    {
                        int brd = ((T4B1E60Pnl*)list_100)->field_198;
                        list_h_124 = ((T4B1E60Pnl*)list_100)->GetVisibleLines_4BCE50() * (row_h_138 + gap * 2 + 1) + brd * 2;
                    }
                    h = list_h_124 + text_h_114 + 1;
                    if (((T4B1E60Pnl*)scrollbar_104)->field_6c == 0)
                    {
                        ((T4B1E60Pnl*)list_100)->slot_07(0, 0, list_w_120, list_h_124);
                        int vis2 = ((T4B1E60Pnl*)list_100)->GetVisibleLines_4BCE50();
                        if (((T4B1E60Pnl*)list_100)->M_4BCE40() > vis2)
                            ((T4B1E60Pnl*)scrollbar_104)->slot_05(1);
                    }
                }
                if (field_140 == 1)
                {
                    ((T4B1E60Pnl*)button_fc)->slot_06(8, 0, 0, 1, 0, btn_w_118, btn_w_118,
                                                     btn_h_11c, btn_h_11c, 0, 0, 0, 0);
                    ((T4B1E60Pnl*)text_f8)->slot_06(8, 1, 0, 0, 0, text_w_110, text_w_110,
                                                     text_h_114, text_h_114, button_fc, 0, 0, 0);
                }
                else
                {
                    ((T4B1E60Pnl*)text_f8)->slot_06(8, 0, 0, 1, 0, text_w_110, text_w_110,
                                                     text_h_114, text_h_114, 0, 0, 0, 0);
                    ((T4B1E60Pnl*)button_fc)->slot_06(8, 1, 0, 0, 0, btn_w_118, btn_w_118,
                                                     btn_h_11c, btn_h_11c, text_f8, 0, 0, 0);
                }
                ((T4B1E60Pnl*)scrollbar_104)->slot_06(9, 1, 1, 0, 0, scroll_w_128, scroll_w_128, 0, 0,
                                                  0, 0, 0, text_f8);
                ((T4B1E60Pnl*)list_100)->slot_06(7, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0,
                                                  scrollbar_104, text_f8);
                ((T4B1E60Pnl*)this)->slot_07(x_0c - px, y_10 + text_h_114 - h - py, w, h);
                opens_up_134 = 1;
            }
            else
            {
                list_h_124 -= over;
                ((T4B1E60Pnl*)list_100)->slot_07(0, 0, list_w_120, list_h_124);
                int gap = ((T4B1E60Pnl*)list_100)->field_19c;
                if (gap == 0)
                {
                    int brd = ((T4B1E60Pnl*)list_100)->field_198;
                    list_h_124 = ((T4B1E60Pnl*)list_100)->GetVisibleLines_4BCE50() * (row_h_138 + 2) + brd * 2;
                }
                else
                {
                    int brd = ((T4B1E60Pnl*)list_100)->field_198;
                    list_h_124 = ((T4B1E60Pnl*)list_100)->GetVisibleLines_4BCE50() * (row_h_138 + gap * 2 + 1) + brd * 2;
                }
                int h2 = list_h_124 + text_h_114 + 1;
                if (((T4B1E60Pnl*)scrollbar_104)->field_6c == 0)
                {
                    ((T4B1E60Pnl*)list_100)->slot_07(0, 0, list_w_120, list_h_124);
                    if (((T4B1E60Pnl*)list_100)->M_4BCE40() > +((T4B1E60Pnl*)list_100)->GetVisibleLines_4BCE50())
                        ((T4B1E60Pnl*)scrollbar_104)->slot_05(1);
                    ((T4B1E60Pnl*)list_100)->slot_06(8, 0, 1, 1, 0, 0, 0, 0, 0, 0, text_f8,
                                                      scrollbar_104, 0);
                }
                ((T4B1E60Pnl*)this)->slot_07(x_0c - px, y_10 - py, w, h2);
            }
        }
        ((T4B1E60Pnl*)this)->slot_08(1);
        ((T4B1E60Pnl*)this)->M_4A1E50(1, 0);
        ((T4B1E60Pnl*)this)->SetCurrChild_4A1DD0(list_100);
        g_66EA48.SetFocusPanel_49F850((int)this);
        if (parent_40 != 0)
            ((T4B1E60Pnl*)parent_40)->slot_49(this, 1, 0, 0);
    }
    drop_state_108 = v;
}

MATCH_FUNC(0x4B2910)
int C_vt622744::AddText_4B2910(char* a1, int a2)
{
    if (list_100 != 0)
        ((C_cluster_4BAE20*)list_100)->AddLine_4BCF90((int)a1, a2, 0);
    else
        return 0;
}

// 0x4B2940 — forward the pair to the +0x100 owner's 0x4BCFE0 row-capture path,
// or 0 when no owner is attached.
MATCH_FUNC(0x4B2940)
int C_vt622744::AddString_4B2940(int a1, int a2)
{
    if (list_100 != 0)
        return ((C_cluster_4BAE20*)list_100)->AppendLineId_4BCFE0(a1, a2);
    return 0;
}

// S4BCE40: ui/C_pnl_lst.hpp
// 0x4B26F0 / 0x4B29F0 / 0x4B2A50 — zero-argument forwarders through the
// +0x100 child pointer, zero when the child is absent.
MATCH_FUNC(0x4B26F0)
int C_vt622744::M_4B26F0()
{
    if (this->list_100)
        return ((S4BCE40*)this->list_100)->GetLineCount_4BCE40();
    return 0;
}

// 0x4B2710 — return the +0x100 owner's 0x4BCE60 row word, or 0 when no owner.
MATCH_FUNC(0x4B2710)
int C_vt622744::M_4B2710()
{
    if (list_100 != 0)
        return ((C_pnl_lst*)list_100)->GetCurLine_4BCE60();
    return 0;
}

// 0x4B2740 — choose the +0x100 row owner's row (via 0x4B6840), store its
// 0x4BD3E0 signed row word at +0x10C, then when the +0xF8 node chain exists
// dispatch owner slot +0x11C with that row and pass the result + 0 to the
// chain's slot +0xFC.
MATCH_FUNC(0x4B2740)
void C_vt622744::M_4B2740(int a1)
{
    if (list_100 != 0)
    {
        ((C_pnl_lst*)list_100)->HasValue_4B6840(a1);
        short v = (short)((C_pnl_lst*)list_100)->GetSelection_4BD3E0();
        row_base_10c = v;
        if (text_f8 != 0)
            ((C_pnl_lst*)text_f8)->SetTextLines_FC(
                (int)((C_pnl_lst*)list_100)->GetLineText_11C(v), 0);
    }
}

// 0x4B27A0 — the list's 0x4BCE80 value, or 0 when there is no list.
MATCH_FUNC(0x4B27A0)
int C_vt622744::M_4B27A0()
{
    if (list_100 != 0)
        return ((C_pnl_txt*)list_100)->GetCurLineValueThunk_4BCE80();
    return 0;
}

// 0x4B2860 — pass the capture arg to the +0x100 owner's 0x4BCED0 path, then
// when the +0xF8 chain exists dispatch owner 0x4BD490 and pass the result + 0
// to the chain's slot +0xFC.
MATCH_FUNC(0x4B2860)
void C_vt622744::SelectByText_4B2860(char* a1)
{
    if (list_100 != 0)
    {
        ((C_pnl_lst*)list_100)->SelectByText_4BCED0((int)a1);
        if (text_f8 != 0)
            ((C_pnl_lst*)text_f8)->SetTextLines_FC(
                ((C_pnl_lst*)list_100)->GetCurLineValue_4BD490(), 0);
    }
}

// 0x4B2970 — dispatch the three args (plus a 0) to the +0x100 owner's
// 0x4BD000 path, or 0 when no owner.
MATCH_FUNC(0x4B2970)
int C_vt622744::M_4B2970(int a1, int a2, int a3)
{
    if (list_100 != 0)
        return ((C_pnl_lst*)list_100)->InsertLineText_4BD000(a1, a2, a3, 0);
    return 0;
}

// 0x4B29A0 — dispatch the three args (plus a 0) to the +0x100 owner's
// 0x4BD260 path, or 0 when no owner.
MATCH_FUNC(0x4B29A0)
int C_vt622744::M_4B29A0(int a1, int a2, int a3)
{
    if (list_100 != 0)
        return ((C_pnl_lst*)list_100)->InsertLineId_4BD260(a1, a2, a3, 0);
    return 0;
}

// 0x4B2A70 — call the +0x100 row owner's slot +0x11C with a1, or 0.
MATCH_FUNC(0x4B2A70)
int C_vt622744::M_4B2A70(int a1)
{
    if (list_100 != 0)
        return (int)((C_pnl_lst*)list_100)->GetLineText_11C(a1);
    return 0;
}

// 0x4B27C0 — slot +0xD4 (tab links) override: run the base 0x4A2040 link
// update, then clear the +0xF8 child's links. The catalog's 0x4B27DF entry is
// this function's tail (the child call after the null test).
MATCH_FUNC(0x4B27C0)
void C_vt622744::SetTabLinks_4B27C0(C_vt621F6C* prev, C_vt621F6C* next)
{
    ((C_vt621F6C*)this)->SetTabLinks_4A2040((int)prev, (int)next);
    if (text_f8 != 0)
        ((C_vt621F6C*)text_f8)->SetTabLinks_D4(0, 0);
}

class S4B27F0Node {
public:
    char pad_00[0x174];
    int field_174;
};


MATCH_FUNC(0x4B27F0)
void C_vt622744::M_4B27F0(int v)
{
    if (list_100 != 0)
        ((S4B27F0Node*)list_100)->field_174 = v;
}

// 0x4B2810 — store the row base word at +0x10C, then when the +0x100 owner is
// present reset its +0x104 word via 0x4BCEB0 and, if the +0xF8 node chain
// exists, dispatch owner slot +0x11C with the row: its returned pointer goes to
// the chain object's +0xFC slot together with 0.
MATCH_FUNC(0x4B2810)
void C_vt622744::SelectByValue_4B2810(int v)
{
    *(short*)((char*)this + 0x10c) = (short)v;
    if (list_100 != 0)
    {
        ((C_pnl_lst*)list_100)->SetCurLine_4BCEB0((short)v);
        if (text_f8 != 0)
            ((C_pnl_lst*)text_f8)->SetTextLines_FC(
                (int)((C_pnl_lst*)list_100)->GetLineText_11C(v), 0);
    }
}

class Tc4BD5B0 {
public:
    int GetLineValue_4BD5B0(int a1);
};
MATCH_FUNC(0x4B2AB0)
int C_vt622744::M_4B2AB0(int a1)
{
    if (this->list_100)
        return ((Tc4BD5B0*)this->list_100)->GetLineValue_4BD5B0(a1);
    return 0;
}

// 0x4B2AD0 — clear through the +0x100 owner's slot +0x120, then re-seat the row
// base with 0x4B2810(0).
MATCH_FUNC(0x4B2AD0)
void C_vt622744::Clear_4B2AD0()
{
    if (list_100 != 0)
        ((S4BD5E0*)list_100)->Clear_4BD5E0();
    SelectByValue_4B2810(0);
}

// 0x4B2AF0 — switch the drop-down's highlight mode (+0x148): when on, hide the
// button and give the text panel the +0x155 bevel colour, mode 1, the +0x160/
// +0x164 colours, the +0x16C value and the full text+button width; when off,
// show the button and restore the +0x14C mode, +0x158/+0x15C colours, +0x168
// value and the text width.
MATCH_FUNC(0x4B2AF0)
void C_vt622744::SetHighlight_4B2AF0(int v)
{
    if (v == (int)highlight_148)
        return;
    highlight_148 = (void*)v;
    if (v)
    {
        ((C_vt621F6C*)button_fc)->SetActive_14(0);
        ((C_pnl_txt*)text_f8)->SetFrame_4BBBD0(1, scheme_colors_150[5]);
        ((C_pnl_txt*)text_f8)->slot_68(1);
        ((C_pnl_txt*)text_f8)->SetTextColors_4BBA80(field_160, field_164);
        ((C_pnl_txt*)text_f8)->M_4BBA40(field_16c);
        ((C_pnl_txt*)text_f8)->slot_07(0, 0, text_w_110 + btn_w_118 + 1, text_h_114);
    }
    else
    {
        ((C_vt621F6C*)button_fc)->SetActive_14(1);
        ((C_pnl_txt*)text_f8)->slot_68(scheme_14c);
        ((C_pnl_txt*)text_f8)->SetTextColors_4BBA80(field_158, field_15c);
        ((C_pnl_txt*)text_f8)->M_4BBA40(field_168);
        ((C_pnl_txt*)text_f8)->slot_07(0, 0, text_w_110, text_h_114);
    }
}

MATCH_FUNC(0x4B2A90)
int C_vt622744::M_4B2A90()
{
    return list_100 ? ((S4BD5A0*)list_100)->GetSelectedValue_4BD5A0() : 0;
}

// 0x4B29D0 — one-argument call on the field at +0x100, zero when null.
class Tc4BD310 {
public:
    int RemoveLine_4BD310(int a1);
};
MATCH_FUNC(0x4B29D0)
int C_vt622744::M_4B29D0(int a1)
{
    if (this->list_100)
        return ((Tc4BD310*)this->list_100)->RemoveLine_4BD310(a1);
    return 0;
}

MATCH_FUNC(0x4B29F0)
int C_vt622744::M_4B29F0()
{
    if (this->list_100)
        return ((C_pnl_lst*)this->list_100)->GetSelection_4BD3E0();
    return 0;
}

#include "ui/S4BD400.hpp"   // S4BD400 / Tc4BD400
MATCH_FUNC(0x4B2A10)
int C_vt622744::M_4B2A10(int a1)
{
    if (this->list_100)
        return ((Tc4BD400*)this->list_100)->Other_4BD400(a1);
    return 0;
}

class Tc4BD430 {
public:
    int FindText_4BD430(int a1);
};
MATCH_FUNC(0x4B2A30)
int C_vt622744::M_4B2A30(int a1)
{
    if (this->list_100)
        return ((Tc4BD430*)this->list_100)->FindText_4BD430(a1);
    return 0;
}

MATCH_FUNC(0x4B2A50)
char* C_vt622744::GetSelectedText_4B2A50()
{
    return list_100 ? (char*)((C_pnl_lst*)list_100)->GetCurLineValue_4BD490() : 0;
}

// 0x4B6330 — draw (slot +0x30): background (0x4BC360), the visible rows
// (slot +0x114, highlighted when focused/held/+0x1C8 and the row is the
// selection), then a two-pixel separator (colour +0x1C4) under every empty
// row when +0x1C0 is set, the border (0x4BC560) and the selection frame.
extern void (__stdcall *cv_61c06c)(int a1, int a2);
extern int (__stdcall *cv_61C038)(void* a1, int a2);
extern void (__stdcall *cv_61C074)(int a1, int a2);
MATCH_FUNC(0x4B6330)
void C_pnl_lst::Draw_4B6330()
{
    int i = 0;
    need_redraw_38 = 0;
    if (render_area_20 == 0 || visible_70 == 0 || active_6c == 0)
        return;
    ((C_pnl_txt*)this)->DrawBackground_4BC360();
    slot_10(i);
    int dc = render_area_20->GetDC_45FE50(0x653724);
    if (dc != 0)
    {
        cv_61c06c(dc, clip_rgn_8c);
        int saved = cv_61C038((void*)dc, font_108);
        cv_61C074(dc, 1);
        short bx = topLine_100;
        while (bx <= bottomLine_102)
        {
            if ((have_focus_78 != 0 || mouse_captured_68 != 0 || alwaysHighlight_1c8 != 0)
                && topLine_100 + (short)i == curLine_104)
                DrawRow_114(dc, i, bx, 1);
            else
                DrawRow_114(dc, i, bx, 0);
            bx++;
            i++;
        }
        cv_61C038((void*)dc, saved);
        cv_61c06c(dc, 0);
        render_area_20->ReleaseDC_45FEA0(0x653724);
    }
    if (field_1c0 != 0)
    {
        int locked = 0;
        short row = topLine_100;
        short n = 0;
        for (; row <= bottomLine_102; row++, n++)
        {
            if (*GetLineText_11C(row) != 0)
                continue;
            if (!locked)
            {
                if (!render_area_20->Lock_45FD90(0x653724, 1))
                    goto done;
                locked = 1;
            }
            int h = *(int*)&field_158;
            if (field_19c > 0)
                h += field_19c * 2 - 1;
            int x = x_0c + 4;
            int y = n * h + borderWidth_198 + h / 2 + y_10 + field_19c - 4;
            int len = width_14 - 8;
            render_area_20->HLine_461370(x, y, len, separatorColor_1c4);
            y++;
            render_area_20->HLine_461370(x, y, len, separatorColor_1c4);
        }
        if (locked)
            render_area_20->Unlock_45FE10(0x653724);
    }
done:
    ((C_pnl_txt*)this)->DrawBorder_4BC560();
    DrawHighlightBar_4B6560();
    slot_11();
}

// 0x4B6560 — pnl_lst::draw_highlight: when enabled (+0x1BC) and the current
// row (+0x104) is visible (+0x100..+0x102), measure its rect through 0x4BCBC0
// on a DC, then lock the draw area and frame the row (inset by +0x198
// horizontally, grown by +0x19C vertically) in the +0x188 style with the
// +0x18C..+0x191 colours, the pnl_txt border styles inverted (sunken).
// Matched with the body inside `if (enabled && visible) { ... Unlock; }` and
// every case `break`ing to the one Unlock: the per-case Unlock + pops in the
// original are dupB copies of that 20-byte exit block, so ebp/edi are saved
// only inside the if (late push).
MATCH_FUNC(0x4B6560)
void C_pnl_lst::DrawHighlightBar_4B6560()
{
    int rect[4];
    if (drawHighlight_1bc && curLine_104 >= topLine_100 && curLine_104 <= bottomLine_102)
    {
        int dc = render_area_20->GetDC_45FE50(0x653734);
        if (dc)
        {
            MeasureRow_4BCBC0(dc, curLine_104 - topLine_100, curLine_104, rect, 0, 0);
            render_area_20->ReleaseDC_45FEA0(0x653734);
            if (render_area_20->Lock_45FD90(0x653734, 1))
            {
                int x0 = x_0c + borderWidth_198;
                int x1 = width_14 - borderWidth_198 + x_0c - 1;
                int y0 = rect[1] - field_19c;
                int y1 = field_19c + rect[3];
                switch (bevelType_188)
                {
                case 0:
                case 1:
                    render_area_20->FrameRect_461130(x0, y0, x1, y1, 0xff);
                    break;
                case 5:
                    render_area_20->Bevel2_461590(x0, y0, x1, y1, bevelColor5_191, bevelColor0_18c);
                    break;
                case 6:
                    render_area_20->Bevel3_461640(x0, y0, x1, y1, bevelColor5_191, bevelColor4_190, bevelColor1_18d, bevelColor0_18c);
                    break;
                case 7:
                    render_area_20->Bevel6_461760(x0, y0, x1, y1, bevelColor5_191, bevelColor4_190, bevelColor3_18f, bevelColor2_18e,
                                            bevelColor1_18d, bevelColor0_18c);
                    break;
                case 2:
                    render_area_20->Bevel2_461590(x0, y0, x1, y1, bevelColor0_18c, bevelColor5_191);
                    break;
                case 3:
                    render_area_20->Bevel3_461640(x0, y0, x1, y1, bevelColor0_18c, bevelColor1_18d, bevelColor4_190, bevelColor5_191);
                    break;
                case 4:
                    render_area_20->Bevel6_461760(x0, y0, x1, y1, bevelColor0_18c, bevelColor1_18d, bevelColor2_18e, bevelColor3_18f,
                                            bevelColor4_190, bevelColor5_191);
                    break;
                }
            }
        }
        render_area_20->Unlock_45FE10(0x653734);
    }
}

// S4BSetBulk: ui/C_pnl_lst.hpp

MATCH_FUNC(0x4B67D0)
void S4BSetBulk::SetInt_4B67D0(int v)
{
    *(int*)((char*)this + 0x1bc) = v;
}

// S4BGetBulk: ui/C_pnl_lst.hpp

MATCH_FUNC(0x4B67E0)
int S4BGetBulk::Get_4B67E0()
{
    return *(int*)((char*)this + 0x1bc);
}

// 0x4B67F0 — focus (slot +0xD0): base focus, then tell the parent (code 1)
// the selected row when focused.
MATCH_FUNC(0x4B67F0)
void C_pnl_lst::Focus_4B67F0(int on)
{
    Focus_4A1E20(on);
    if (have_focus_78 != 0 && parent_40 != 0 && curLine_104 > -1 && curLine_104 < lineCount_fc)
        parent_40->Notify_C4(this, 1, curLine_104, 0);
}

MATCH_FUNC(0x4B6840)
int C_pnl_lst::HasValue_4B6840(int v)
{
    return sub_4BCF50(v) >= 0;
}

MATCH_FUNC(0x4BCE40)
int S4BCE40::GetLineCount_4BCE40()
{
    return *(short*)((char*)this + 0xfc);
}

// S4BCE50: ui/C_pnl_lst.hpp

MATCH_FUNC(0x4BCE50)
int S4BCE50::GetVisibleLines_4BCE50()
{
    return *(short*)((char*)this + 0xfe);
}

// 0x4BCE60 — sign-extended read of the +0x104 row word.
MATCH_FUNC(0x4BCE60)
int C_pnl_lst::GetCurLine_4BCE60()
{
    return curLine_104;
}

// S4BCE90: ui/C_pnl_lst.hpp
MATCH_FUNC(0x4BCE90)
void S4BCE90::Set_4BCE90(unsigned short v)
{
    *(unsigned short*)((char*)this + 0x102) = v;
}

// S4BCEA0: ui/C_pnl_lst.hpp
MATCH_FUNC(0x4BCEA0)
void S4BCEA0::Set_4BCEA0(unsigned short v)
{
    *(unsigned short*)((char*)this + 0x100) = v;
}

MATCH_FUNC(0x4BCEB0)
void C_pnl_lst::SetCurLine_4BCEB0(short v)
{
    curLine_104 = v;
    UpdateScroll_4BBD30(1);
}

// 0x4BCED0 — select the first line whose text (node +0x00) equals a1 (inline
// strcmp; the +0x104 selection stays when none does), then refresh (0x4BBD30).
extern "C" int __cdecl strcmp(const char* a, const char* b);
#pragma intrinsic(strcmp)
MATCH_FUNC(0x4BCED0)
void C_pnl_lst::SelectByText_4BCED0(int a1)
{
    int sel = curLine_104;
    int i = 0;
    for (int n = lines_f8; n; n = *(int*)(n + 0x24), i++)
    {
        if (strcmp(*(char**)n, (char*)a1) == 0)
        {
            sel = i;
            break;
        }
    }
    curLine_104 = (short)sel;
    UpdateScroll_4BBD30(1);
}
#pragma function(strcmp)

// 0x4BCE70 — stdcall forwarder to 0x4BCEB0.
extern int __stdcall sub_4BCEB0(__int16 a1);
MATCH_FUNC(0x4BCE70)
int __stdcall sub_4BCE70(__int16 a1)
{
    return sub_4BCEB0(a1);
}

// 0x4BCE80 — alternate entry thunk: tail-jump to the 0x4BD490 slot dispatcher.
MATCH_FUNC(0x4BCE80)
int C_pnl_lst::GetCurLineValueThunk_4BCE80()
{
    return GetCurLineValue_4BD490();
}

// 0x4BD3E0 — -1 when the +0xFC row word is 0, else the signed +0x104 word.
MATCH_FUNC(0x4BD3E0)
int C_pnl_lst::GetSelection_4BD3E0()
{
    if (lineCount_fc == 0)
        return -1;
    return curLine_104;
}

// 0x4BD490 — dispatch the +0x104 row word through virtual slot +0x11C.
MATCH_FUNC(0x4BD490)
int C_pnl_lst::GetCurLineValue_4BD490()
{
    return (int)GetLineText_11C(curLine_104);
}

// 0x4BAE20 — panel-list slot +0xF4: drive slot +0x120, then either re-add the
// +0x662BE0 registration when +0x150 is clear or re-add each element of an
// incoming array for the short count.
MATCH_FUNC(0x4BAE20)
void C_pnl_lst::SetTextArray_4BAE20(int* a1, short a2)
{
    ClearLines_120();
    if (a2 == 0)
    {
        if (field_150 != 0)
            AddLine_4BCF90(0x662be0, 0, 0);
        return;
    }
    if (a2 <= 0)
        return;
    while (a2 > 0)
    {
        AddLine_4BCF90(*a1, 0, 0);
        a1++;
        a2--;
    }
}

class Td4b59f0 {
public:
    void Other_4b59f0();
};
MATCH_FUNC(0x4B59D0)
C_pnl_lst* C_pnl_lst::D_4B59D0(int flags)
{
    ((Td4b59f0*)this)->Other_4b59f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4B59F0 — install the vtable at 0x622B50 and forward to 0x4BA100.
class T4BA100 {
public:
    void Other_4BA100();
};
MATCH_FUNC(0x4B59F0)
void C_pnl_lst::Destroy_4B59F0()
{
    *(void**)this = (void*)0x622B50;
    ((T4BA100*)this)->Other_4BA100();
}

MATCH_FUNC(0x4B5A00)
void S4BSetBulk::SetInt_4B5A00(int v)
{
    *(int*)((char*)this + 0x1a8) = v;
}

// 0x4B5A10 — set the +0x19C display mode from the seven-case argument, forward
// all seven arguments to 0x4BBC20, then activate +0x198 once with 0x4BBD30.
MATCH_FUNC(0x4B5A10)
void C_pnl_lst::SetBevel_4B5A10(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    switch (a1)
    {
    case 1:
    case 2:
    case 5:
        field_19c = 1;
        break;
    case 3:
    case 6:
        field_19c = 2;
        break;
    case 4:
    case 7:
        field_19c = 3;
        break;
    default:
        field_19c = 1;
        break;
    }
    SetBevel_4BBC20(a1, a2, a3, a4, a5, a6, a7);
    if (borderWidth_198 == 0)
    {
        borderWidth_198 = 1;
        UpdateScroll_4BBD30(1);
    }
}

// 0x4B3760 — seven-argument display configuration: store +0x154 and the six
// +0x158..+0x15D bytes, map the first argument to +0x160 (1/2/5 -> 1,
// 3/6 -> 2, 4/7 -> 3, otherwise 0 — the 0x4B3808 table groups a1-1 values
// 0/1/4 -> 1, 2/5 -> 2 and 3/6 -> 3), propagate the four +0x0C..+0x18 values
// through slot +0x0C, then notify through slot +0x20 with 1.
MATCH_FUNC(0x4B3760)
void C_pnl_lst::SetDisplay_4B3760(int a1, unsigned char a2, unsigned char a3, unsigned char a4,
                         unsigned char a5, unsigned char a6, unsigned char a7)
{
    field_154 = a1;
    field_158 = a2;
    field_159 = a3;
    field_15a = a4;
    field_15b = a5;
    field_15c = a6;
    field_15d = a7;
    switch (a1 - 1)
    {
    case 0:
    case 1:
    case 4:
        displayMode_160 = 1;
        break;
    case 2:
    case 5:
        displayMode_160 = 2;
        break;
    case 3:
    case 6:
        displayMode_160 = 3;
        break;
    default:
        displayMode_160 = 0;
        break;
    }
    SetPosSize_0C(x_0c, y_10, width_14, height_18);
    SetRedraw_20(1);
}

// 0x4B5AB0 — tick gate: run the 0x4A1160 update, return 0 when both +0x1B4/
// +0x1B8 are clear or the unsigned elapsed time since +0x1AC is still below
// the +0x1B0 interval; on expiry record the current tick, then when +0x1B4 is
// set re-sync +0x104 from the +0x100 word and dispatch the 3-arg slot 3 call,
// otherwise re-sync from the +0x102 word and dispatch slot 2.
MATCH_FUNC(0x4B5AB0)
int C_pnl_lst::Tick_4B5AB0()
{
    M_4A1160();
    if (autoScrollUp_1b4 == 0 && autoScrollDown_1b8 == 0)
        return 0;
    unsigned int now = (unsigned int)g_61C3C8();
    if ((now - (unsigned int)lastTick_1ac) < (unsigned int)tickInterval_1b0)
        return 0;
    lastTick_1ac = (int)now;
    if (autoScrollUp_1b4 != 0)
    {
        short v = topLine_100;
        if (curLine_104 != v)
            MoveSelection_4B60B0(1, v, 1);
        MoveSelection_4B60B0(3, 0, 1);
    }
    else
    {
        short v = bottomLine_102;
        if (curLine_104 != v)
            MoveSelection_4B60B0(1, v, 1);
        MoveSelection_4B60B0(2, 0, 1);
    }
    return 0;
}

// 0x4B5690 — flush the +0x1C0 subobject through 0x4BA5C0, clamp both captured
// +0x100/+0x104 shorts against +0xFC-1, store the clamped +0x104, dispatch the
// short-argument 0x4BBF20 setter with the original +0x100 word, then notify
// slot +0x20 with 1.
MATCH_FUNC(0x4B5690)
void C_pnl_lst::ResyncLines_4B5690()
{
    short old100 = topLine_100;
    short old104 = curLine_104;
    SetTextLines_4BA5C0(field_1c0, 0);
    short lim = lineCount_fc;
    if (old104 >= lim)
        old104 = lim - 1;
    curLine_104 = old104;
    if (old100 >= lim)
        topLine_100 = lim - 1;
    Scroll_4BBF20(1, old100, 1);
    SetRedraw_20(1);
}

// 0x4BA310 — sixteen-argument sibling of 0x4BA390: fill a four-int temporary
// with a7 and forward to 0x4BA190.
MATCH_FUNC(0x4BA310)
void C_pnl_lst::SetupColor16_4BA310(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, int a10, int a11, int a12, int a13,
                         int a14, int a15, int a16)
{
    int tmp[4];
    for (int i = 0; i < 4; i++)
        tmp[i] = a7;
    Setup16_4BA190(a1, a2, a3, a4, a5, a6, tmp, a8, a9, a10, a11, a12, a13,
             a14, a15, a16);
}

// 0x4BA390 — fill a four-int temporary with the seventh argument (a loop:
// the unrolled stores schedule differently), then forward to the thiscall
// 0x4BA250 with the temporary in place of a7 and a8..a17 unchanged.
MATCH_FUNC(0x4BA390)
void C_pnl_lst::SetupColor17_4BA390(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, int a10, int a11, int a12, int a13,
                         int a14, int a15, int a16, int a17)
{
    int tmp[4];
    for (int i = 0; i < 4; i++)
        tmp[i] = a7;
    Setup17_4BA250(a1, a2, a3, a4, a5, a6, tmp, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17);
}

// 0x4BBF20 — switch on the low byte of the first argument to adjust the
// +0x100 word (adding/assigning the second short for 0/1, stepping it for 2/3,
// applying the +0xFE-derived deltas for 4/5, zeroing for 6 and clamping to
// +0xFC-1 for 7), then re-sync through 0x4BBD30(a3) and notify slot +0x20.
// The body is followed by the VC6 `lea ecx,[ecx]` (8D 49 00) jump-table
// alignment pad and the 8-entry table at 0x4BBFBC, as in the original.
MATCH_FUNC(0x4BBF20)
void C_pnl_lst::Scroll_4BBF20(int a1, short a2, int a3)
{
    switch (a1 & 0xff)
    {
    case 0:
        topLine_100 += a2;
        break;
    case 1:
        topLine_100 = a2;
        break;
    case 2:
        topLine_100++;
        break;
    case 3:
        topLine_100--;
        break;
    case 4:
        topLine_100 += visibleLines_fe - 1;
        break;
    case 5:
        topLine_100 += 1 - visibleLines_fe;
        break;
    case 6:
        topLine_100 = 0;
        break;
    case 7:
        topLine_100 = lineCount_fc - 1;
        break;
    }
    UpdateScroll_4BBD30(a3);
    SetRedraw_20(1);
}

// 0x4BBFE0 — slot +0x58 key: Down/Up/PgDn/PgUp scroll through 0x4BBF20(2..5)
// and are passed to the parent's key slot (+0xBC) when it accepts them
// (+0x74); Home/End (6/7) only scroll; other keys are not handled.
MATCH_FUNC(0x4BBFE0)
int C_pnl_lst::Key_4BBFE0(unsigned key, int a5, int alt, int ctrl, int shift)
{
    switch (key) {
    case 0x28:
        Scroll_4BBF20(2, 0, 1);
        break;
    case 0x26:
        Scroll_4BBF20(3, 0, 1);
        break;
    case 0x22:
        Scroll_4BBF20(4, 0, 1);
        break;
    case 0x21:
        Scroll_4BBF20(5, 0, 1);
        break;
    case 0x24:
        Scroll_4BBF20(6, 0, 1);
        return 1;
    case 0x23:
        Scroll_4BBF20(7, 0, 1);
        return 1;
    default:
        return 0;
    }
    if (parent_40 && tab_stop_74)
        parent_40->OwnKey_BC(key, a5, alt, ctrl, shift);
    return 1;
}

// 0x4BBBD0 — store the +0x16C value, derive the +0x188 bevel flag, store the
// +0x170 byte and ask the +0x20 slot to redraw.
MATCH_FUNC(0x4BBBD0)
void C_pnl_lst::SetFrame_4BBBD0(int a1, unsigned char a2)
{
    field_16c = a1;
    if (a1)
        bevelType_188 = 1;
    else
        bevelType_188 = 0;
    frameColor_170 = a2;
    SetRedraw_20(1);
}


MATCH_FUNC(0x4B6860)
void C_pnl_lst::SetSeparator_4B6860(int a, unsigned char b)
{
    field_1c0 = a;
    separatorColor_1c4 = b;
}

MATCH_FUNC(0x4B6880)
void S4BSetBulk::SetInt_4B6880(int v)
{
    *(int*)((char*)this + 0x1c8) = v;
}

// 0x4BA190 — the sixteen-argument sibling of 0x4BA250: same 0x4A0460 seed and
// field stores, then the +0xFC slot with (a16,0) instead of the +0xF4 slot,
// zero arguments for 0x4BB9E0, and 0x4BBAE0(a10,-1).
MATCH_FUNC(0x4BA190)
int C_pnl_lst::Setup16_4BA190(int a1, int a2, int a3, int a4, int a5, int a6, int* a7,
                        int a8, int a9, int a10, int a11, int a12, int a13,
                        int a14, int a15, int a16)
{
    Setup_4A0460(a1, a2, a3, a4, a5, a6, 0);
    bgMode_164 = a11;
    fillColor_168 = (unsigned char)a12;
    field_16c = a13;
    frameColor_170 = (unsigned char)a14;
    field_150 = (short)a15;
    if (a13 != 0)
        bevelType_188 = 1;
    SetTextLines_FC(a16, 0);
    SetFont_4BB990(a7, a8, a9);
    SetAlign_4BB9E0(0, 0);
    SetBackgroundShape_4BBAE0(a10, -1);
    return 1;
}

// 0x4BA250 — seventeen-argument sibling: the +0x4A0460 seed/store block, the
// +0xF4 slot with (a16,a17), 0x4BB990(a7,a8,a9), 0x4BB9E0(3,1) and
// 0x4BBAE0(a10,-1); returns 1 (the caller 0x4BA390 ignores it).
MATCH_FUNC(0x4BA250)
int C_pnl_lst::Setup17_4BA250(int a1, int a2, int a3, int a4, int a5, int a6,
                          int* a7, int a8, int a9, int a10, int a11, int a12,
                          int a13, int a14, int a15, int a16, int a17)
{
    Setup_4A0460(a1, a2, a3, a4, a5, a6, 0);
    bgMode_164 = a11;
    fillColor_168 = (unsigned char)a12;
    field_16c = a13;
    frameColor_170 = (unsigned char)a14;
    field_150 = (short)a15;
    if (a13 != 0)
        bevelType_188 = 1;
    SetTextArray_F4(a16, a17);
    SetFont_4BB990(a7, a8, a9);
    SetAlign_4BB9E0(3, 1);
    SetBackgroundShape_4BBAE0(a10, -1);
    return 1;
}

// 0x51E7F0's 0x1C entry object: the ctor (0x51E7F0) takes (char*, int), the
// accessor (matched 0x51EB90) fills four outputs from the +0x10 entry array at
// index 0, and the destructor (matched 0x51EAE0) releases the +0x0C/+0x08
// buffers.
#include "ui/T51E7F0Entry.hpp"

extern void __cdecl sub_5F90B0(void* p);

#include "ui/C_cluster_4B8B20.hpp"
class T4BBDSlot {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual int Vt_05(int a1);   // slot +0x14
};
extern void* __cdecl sub_5F8F60(unsigned int a1);

// 0x4BBAE0 — rebuild the +0x15C entry object. Release the current pointer
// (0x51EAE0 then 0x5F90B0) and zero +0x15C/+0x160/+0x162 when present. Then,
// when a2 is not -1 or a1 is a non-empty string, allocate a 0x1C entry via
// 0x5F8F60, construct it (0x51E7F0(a1,a2)), store it at +0x15C, and fill the
// entry's index-0 rectangle through the matched 0x51EB90 accessor into a
// rect local; +0x160 becomes (l - t + 1) and +0x162 (r - b + 1), the
// accessor writing (t, b, l, r). The four outputs are one 16-byte local
// (struct/array): four separate ints shrink the frame to 0xC and park one of
// them in the dead a2 arg slot, where the original keeps the new'd temp.
// (A batched run once "matched" with separate ints in order c,d,b,a: VC6's cl
// carries state across TUs in one invocation, so re-check single TUs.)
struct R4BBAE0 { int l, t, r, b; };
// NOTE: +0x15C is written here as a pointer while 0x4B3760 writes a byte at the
// same offset; the two proofs conflict and +0x15C is accessed by raw offset.
MATCH_FUNC(0x4BBAE0)
void C_pnl_lst::SetBackgroundShape_4BBAE0(int a1, int a2)
{
    T51E7F0Entry* old = *(T51E7F0Entry**)((char*)this + 0x15c);
    if (old != 0)
    {
        old->Dtor_51EAE0();
        sub_5F90B0(old);
        *(void**)((char*)this + 0x15c) = 0;
        *(short*)((char*)this + 0x160) = 0;
        *(short*)((char*)this + 0x162) = 0;
    }
    if (a2 != -1 || (a1 != 0 && *(char*)a1 != 0))
    {
        R4BBAE0 rc;
        T51E7F0Entry* entry = new T51E7F0Entry((char*)a1, a2);
        *(void**)((char*)this + 0x15c) = entry;
        entry->FrameRect_51EB90(&rc.t, &rc.b, &rc.l, &rc.r, 0);
        *(short*)((char*)this + 0x160) = (short)(rc.l - rc.t + 1);
        *(short*)((char*)this + 0x162) = (short)(rc.r - rc.b + 1);
    }
}

// 0x4BBD30 — recompute the +0xFE row height and the +0x100/+0x102/+0x104
// visible window from +0x11C, then update the list child at +0x148. The divisor
// is (+0x11C + 2), enlarged by 2*(+0x19C) - 1 when the +0x19C mode is set; when
// +0x11C is zero the height is forced to 1. The height divides
// (+0x18 - 2*+0x198). Clamp height to >=1; clamp +0x100 to <= +0xFC-1, then to
// <= +0xFC - height, then >=0. Set +0x102 = +0x100 + height - 1, clamp to
// [0, +0xFC-1]; clamp +0x104 to [0, +0xFC-1]. With a +0x148 child and v nonzero,
// run 0x4B8C10(child, v6-v7+1, v10). When +0x14C is set: if +0xFC <= +0xFE and
// +0x184 is already set, run 0x4A0630(this,+0xC,+0x10,+0x17C,+0x18) and clear
// +0x184, then when +0x6C is set dispatch child slot +0x14 with 0. If +0xFC >
// +0xFE and +0x184 is clear, run 0x4A0630(this,+0xC,+0x10,+0x17C-+0x180,+0x18),
// set +0x184, and when +0x6C is set dispatch child slot +0x14 with 1. Every exit
// stores +0x14 into +0x154 and returns it. Matching needs: the +0x19C split as
// two full divisions (if/else, not a pre-adjusted divisor), the +0xFC > +0xFE
// branch first, and +0x148 re-read at every use (no cached child local).
MATCH_FUNC(0x4BBD30)
int C_pnl_lst::UpdateScroll_4BBD30(int v)
{
#define S16(o) (*(short*)((char*)this + o))
#define I32(o) (*(int*)((char*)this + o))
    int v3 = I32(0x11c);
    int v4 = v3 + 2;
    I32(0x158) = v4;
    if (v3 == 0)
        S16(0xfe) = 1;
    else
    {
        int v5 = I32(0x19c);
        if (v5 == 0)
            S16(0xfe) = (short)((I32(0x18) - 2 * I32(0x198)) / v4);
        else
            S16(0xfe) = (short)((I32(0x18) - 2 * I32(0x198)) / (v4 + 2 * v5 - 1));
    }
    if (S16(0xfe) < 1)
        S16(0xfe) = 1;
    short v6 = S16(0xfc);
    if (S16(0x100) >= v6)
        S16(0x100) = v6 - 1;
    short v7 = S16(0xfe);
    if (v6 - S16(0x100) < v7)
        S16(0x100) = v6 - v7;
    if (S16(0x100) < 0)
        S16(0x100) = 0;
    short v10 = S16(0x100);
    S16(0x102) = v10 + v7 - 1;
    if (S16(0x102) < 0)
        S16(0x102) = 0;
    if (S16(0x102) >= v6)
        S16(0x102) = v6 - 1;
    if (S16(0x104) < 0)
        S16(0x104) = 0;
    if (S16(0x104) >= v6)
        S16(0x104) = v6 - 1;
    if (I32(0x148))
    {
        if (v != 0)
            ((C_cluster_4B8B20*)I32(0x148))->SetRange_4B8C10(v6 - v7 + 1, v10);
        if (I32(0x14c))
        {
            if (S16(0xfc) > S16(0xfe))
            {
                if (!I32(0x184))
                {
                    SetPosSize_4A0630(I32(0xc), I32(0x10), I32(0x17c) - I32(0x180), I32(0x18));
                    I32(0x184) = 1;
                    if (I32(0x6c))
                        ((T4BBDSlot*)I32(0x148))->Vt_05(1);
                }
            }
            else if (I32(0x184))
            {
                SetPosSize_4A0630(I32(0xc), I32(0x10), I32(0x17c), I32(0x18));
                I32(0x184) = 0;
                if (I32(0x6c))
                    ((T4BBDSlot*)I32(0x148))->Vt_05(0);
            }
        }
    }
    I32(0x154) = I32(0x14);
    return I32(0x154);
}
#undef S16
#undef I32

// 0x4B5BA0 — key/grid hit forwarding. When the +0x1A8 gate is zero return 0.
// Otherwise dispatch slot +0xCC (slot_051) with the first two stack arguments
// and return its zero unchanged on failure. On success compute the row through
// 0x4B5DD0(a2,a3) and, when the result is within the +0x100..+0x102 visible
// window, forward the same arguments to 0x4B5E30(a2,a3). Always return 1 on
// that path. The signature keeps its original four stack arguments so the tail
// is `ret 0x10`; the final two are unused.
MATCH_FUNC(0x4B5BA0)
int C_pnl_lst::M_4B5BA0(int a2, int a3, int a4, int a5)
{
    if (timerGate_1a8 == 0)
        return 0;
    int result = Contains_CC(a2, a3);
    if (result == 0)
        return result;
    __int16 v7 = RowAt_4B5DD0(a2, a3);
    if (v7 >= topLine_100 && v7 <= bottomLine_102)
        SelectRowAt_4B5E30(a2, a3);
    return 1;
}

// 0x4B5C10 — clear the object's transient state through the method at 0x4A1C70,
// then forward the first two of its four stack arguments to the row helper
// 0x4B5E30(a2,a3) and return 1. The two trailing arguments are unused but kept
// so the tail remains `ret 0x10`.
MATCH_FUNC(0x4B5C10)
int C_pnl_lst::LeftDown_4B5C10(int a2, int a3, int a4, int a5)
{
    CaptureMouse_4A1C70();
    SelectRowAt_4B5E30(a2, a3);
    return 1;
}

// 0x4B5B60 — classify the high word of the second stack argument: a negative
// halfword forwards mode 2 to 0x4BBF20(2,0,1), a positive halfword forwards
// mode 3, and a zero halfword returns 0. Both nonzero paths return 1. The method
// keeps its three stack arguments (ret 0xC) and leaves ecx as this for the
// nested thiscall.
MATCH_FUNC(0x4B5B60)
int C_pnl_lst::Wheel_4B5B60(int a1, int a2, int a3)
{
    __int16 hi = (__int16)((unsigned)a2 >> 16);
    if (hi < 0)
    {
        Scroll_4BBF20(2, 0, 1);
        return 1;
    }
    if (hi > 0)
    {
        Scroll_4BBF20(3, 0, 1);
        return 1;
    }
    return 0;
}

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
// 0x4B5C40 — mouse move while held: inside the list select the row under the
// point; above/below it arm the auto-scroll one-shot (+0x1B4 up / +0x1B8
// down) with the tick base backdated by +0x1B0.
MATCH_FUNC(0x4B5C40)
int C_pnl_lst::MouseMove_4B5C40(int x, int y, int ctrl, int shift)
{
    if (y >= y_10 && y < height_18 + y_10)
    {
        autoScrollUp_1b4 = 0;
        autoScrollDown_1b8 = 0;
        SelectRowAt_4B5E30(x, y);
        return 1;
    }
    if (y < y_10)
    {
        autoScrollDown_1b8 = 0;
        if (autoScrollUp_1b4 == 0)
        {
            autoScrollUp_1b4 = 1;
            lastTick_1ac = timeGetTime() - tickInterval_1b0;
        }
        return 1;
    }
    if (y > height_18 + y_10 - 1)
    {
        autoScrollUp_1b4 = 0;
        if (autoScrollDown_1b8 == 0)
        {
            autoScrollDown_1b8 = 1;
            lastTick_1ac = timeGetTime() - tickInterval_1b0;
        }
        return 1;
    }
    autoScrollUp_1b4 = 0;
    autoScrollDown_1b8 = 0;
    return 1;
}

// 0x4B5D10 — mouse up: release capture, stop auto-scroll, notify the parent
// (code 2) with the selected row.
MATCH_FUNC(0x4B5D10)
int C_pnl_lst::MouseUp_4B5D10(int x, int y, int ctrl, int shift)
{
    Hook_4A1CD0();
    autoScrollUp_1b4 = 0;
    autoScrollDown_1b8 = 0;
    if (parent_40 != 0 && curLine_104 > -1 && curLine_104 < lineCount_fc)
        parent_40->Notify_C4(this, 2, curLine_104, 1);
    return 1;
}

// 0x4B5D60 — double click: select the row under the point; when it was
// already selected, notify the parent (code 3).
MATCH_FUNC(0x4B5D60)
int C_pnl_lst::DblClick_4B5D60(int x, int y, int ctrl, int shift)
{
    short row = RowAt_4B5DD0(x, y);
    if (row == -1)
        return 0;
    SelectRowAt_4B5E30(x, y);
    if (curLine_104 == row && parent_40 != 0 && curLine_104 > -1 && curLine_104 < lineCount_fc)
        parent_40->Notify_C4(this, 3, curLine_104, 0);
    return 1;
}

// 0x4B5DD0 — compute the visible row from the third stack argument. The stride
// at +0x158 is enlarged by 2*(+0x19C)-1 when the +0x19C mode is set; the
// quotient of (a3 - +0x198 - +0x10 - +0x19C) by that stride is added to the
// +0x100 short row base. The +0x11C slot (slot_071) is then dispatched with the
// row and its returned pointer's first byte tested: nonzero returns the row,
// otherwise -1. Eight stack bytes are released (`ret 8`).
MATCH_FUNC(0x4B5DD0)
__int16 C_pnl_lst::RowAt_4B5DD0(int a2, int a3)
{
    int v3 = *(int*)((char*)this + 0x19c);
    int v4;
    if (v3 == 0)
        v4 = *(int*)((char*)this + 0x158);
    else
        v4 = *(int*)((char*)this + 0x158) + 2 * v3 - 1;
    int v5 = *(short*)((char*)this + 0x100)
        + (a3 - *(int*)((char*)this + 0x198) - *(int*)((char*)this + 0x10) - v3) / v4;
    if (*(unsigned char*)GetLineText_11C(v5) == 0)
        return -1;
    return (__int16)v5;
}

// 0x4B5E30 — re-run the row helper 0x4B5DD0(a2,a3) and, when the result is not
// -1, forward 0x4B60B0(1, result, 1) and return its value; on the -1 path return
// the row result unchanged. Releases eight stack bytes (`ret 8`).
MATCH_FUNC(0x4B5E30)
__int16 C_pnl_lst::SelectRowAt_4B5E30(int a2, int a3)
{
    __int16 result = RowAt_4B5DD0(a2, a3);
    if (result != -1)
        result = MoveSelection_4B60B0(1, result, 1);
    return result;
}

// 0x4B5E60 — key handler: arrows/Page/Home/End move the selection through
// 0x4B60B0 (notify code 2 on change); Enter notifies code 3.
MATCH_FUNC(0x4B5E60)
int C_pnl_lst::Key_4B5E60(unsigned key, int a2, int alt, int ctrl, int shift)
{
    short old = curLine_104;
    switch (key)
    {
    case 0x28:
        MoveSelection_4B60B0(2, 0, 1);
        break;
    case 0x26:
        MoveSelection_4B60B0(3, 0, 1);
        break;
    case 0x22:
        MoveSelection_4B60B0(4, 0, 1);
        break;
    case 0x21:
        MoveSelection_4B60B0(5, 0, 1);
        break;
    case 0x24:
        MoveSelection_4B60B0(6, 0, 1);
        break;
    case 0x23:
        MoveSelection_4B60B0(7, 0, 1);
        break;
    case 0xD:
        if (parent_40 != 0 && old > -1 && old < lineCount_fc)
            parent_40->Notify_C4(this, 3, old, 0);
        return 1;
    default:
        return 0;
    }
    if (curLine_104 != old)
        parent_40->Notify_C4(this, 2, curLine_104, 2);
    return 1;
}

// 0x4B5F60 — char (slot +0x5C): type-ahead. Find the next line after the
// selection (else the first one before it) whose text starts with the
// character (case-insensitive), scroll it into view unless visible or the
// caret line already starts with it, and select it.
extern "C" int __cdecl toupper(int c);
MATCH_FUNC(0x4B5F60)
int C_pnl_lst::Char_4B5F60(int ch, int count)
{
    int up = toupper(ch);
    int i = 0;
    int n;
    for (n = lines_f8; n; n = *(int*)(n + 0x24), i++)
    {
        if (i > curLine_104 && toupper(**(char**)n) == up)
        {
            if (i < topLine_100 || i > bottomLine_102)
            {
                char* p = (char*)GetCurLineValue_4BD490();
                if (p == 0 || toupper(*p) != up)
                    Scroll_4BBF20(1, i, 1);
            }
            MoveSelection_4B60B0(1, i, 1);
            return 1;
        }
    }
    if (curLine_104 <= 0)
        return 0;
    i = 0;
    for (n = lines_f8; n; )
    {
        if (toupper(**(char**)n) == up)
        {
            if (i < topLine_100 || i > bottomLine_102)
            {
                char* p = (char*)GetCurLineValue_4BD490();
                if (p == 0 || toupper(*p) != up)
                    Scroll_4BBF20(1, i, 1);
            }
            MoveSelection_4B60B0(1, i, 1);
            return 1;
        }
        i++;
        if (i >= curLine_104)
            return 0;
        n = *(int*)(n + 0x24);
    }
    return 0;
}

// 0x4B6090 — four-argument forwarder to the row/scroll dispatcher 4BC0B0.
MATCH_FUNC(0x4B6090)
int C_pnl_lst::Notify_4B6090(int a1, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    return Notify_4BC0B0(a1, a2, a3, a4);
#endif
}

// The +0x40 owner/notify target of a list: slot +0xC4 takes (list, 1, row, 0).
class T4B60B0Owner {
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
    virtual void Vt_48();
    virtual __int16 Vt_49(C_pnl_lst* from, int a2, int row, int a4);  // +0xC4
};

// 0x4B60B0 — move the selected row (+0x104) by the low byte of a1: 1 = set to
// a2 (clamped to 0..+0xFC-1, scrolling the +0x100/+0x102 window into view),
// 2/3 = next/previous row, 4/5 = page down/up, 6/7 = home/end. The scroll
// itself goes through 0x4BBF20 with the same codes; then slot +0x20(1) and,
// when the row changed and is valid, the +0x40 owner's slot +0xC4, whose eax is
// returned on that path; otherwise the new row (`ret 0xc`). Matched with the
// 4/5 store duplicated in both arms and +0x40 read in the condition, not hoisted.
#define Owner40() (*(T4B60B0Owner**)((char*)this + 0x40))
MATCH_FUNC(0x4B60B0)
__int16 C_pnl_lst::MoveSelection_4B60B0(int a1, short a2, int a3)
{
    short old = curLine_104;
    switch (a1 & 0xff)
    {
    case 1:
        curLine_104 = a2;
        if (a2 < 0)
            curLine_104 = 0;
        else if (a2 > lineCount_fc - 1)
            curLine_104 = lineCount_fc - 1;
        if (curLine_104 < topLine_100)
            Scroll_4BBF20(1, curLine_104, a3);
        else if (curLine_104 > bottomLine_102)
            Scroll_4BBF20(0, curLine_104 - bottomLine_102, a3);
        break;
    case 2:
        if (curLine_104 < topLine_100 || curLine_104 > bottomLine_102)
            curLine_104 = bottomLine_102;
        if (curLine_104 < bottomLine_102)
            curLine_104++;
        else if (curLine_104 < lineCount_fc - 1) {
            curLine_104++;
            Scroll_4BBF20(2, 0, a3);
        }
        break;
    case 3:
        if (curLine_104 < topLine_100 || curLine_104 > bottomLine_102)
            curLine_104 = topLine_100;
        if (curLine_104 > topLine_100)
            curLine_104--;
        else if (curLine_104 > 0) {
            curLine_104--;
            Scroll_4BBF20(3, 0, a3);
        }
        break;
    case 4:
        if (curLine_104 < topLine_100 || curLine_104 > bottomLine_102)
            curLine_104 = bottomLine_102;
        if (curLine_104 == bottomLine_102) {
            Scroll_4BBF20(4, 0, a3);
            curLine_104 = bottomLine_102;
        } else
            curLine_104 = bottomLine_102;
        break;
    case 5:
        if (curLine_104 < topLine_100 || curLine_104 > bottomLine_102)
            curLine_104 = topLine_100;
        if (curLine_104 == topLine_100) {
            Scroll_4BBF20(5, 0, a3);
            curLine_104 = topLine_100;
        } else
            curLine_104 = topLine_100;
        break;
    case 6:
        Scroll_4BBF20(6, 0, a3);
        curLine_104 = topLine_100;
        break;
    case 7:
        Scroll_4BBF20(7, 0, a3);
        curLine_104 = bottomLine_102;
        break;
    }
    SetRedraw_20(1);
    short cur = curLine_104;
    if (cur != old && Owner40() && cur > -1 && cur < lineCount_fc)
        return Owner40()->Vt_49(this, 1, cur, 0);
    return cur;
}
#undef Owner40

// 0x4A1D50 — inclusive rectangle containment test. The third stack argument is
// the rect/box pointer holding left/right at +0/+8 and top/bottom at +4/+0xC.
// Returns 1 when x is between the first pair and y between the second; each
// comparison short-circuits to 0 on failure. Three stack arguments keep the
// tail `ret 0xC`.
MATCH_FUNC(0x4A1D50)
int __stdcall sub_4A1D50(int a1, int a2, int* a3)
{
    return a1 >= a3[0] && a1 <= a3[2] && a2 >= a3[1] && a2 <= a3[3];
}

// 0x4A1D80 — clamp (*x, *y) strictly inside the panel rect (+0x24..+0x30);
// 1 when either moved.
MATCH_FUNC(0x4A1D80)
int C_vt621F6C::Clamp_4A1D80(int* x, int* y)
{
    int r = 0;
    int v;
    if (*x < (v = clip_rect_24[0] + 1) || *x > (v = clip_rect_24[2] - 1)) {
        *x = v;
        r = 1;
    }
    if (*y < (v = clip_rect_24[1] + 1)) {
        *y = v;
        return 1;
    }
    if (*y > (v = clip_rect_24[3] - 1)) {
        *y = v;
        r = 1;
    }
    return r;
}

class S4BD7C0 {
public:
    int field_0;
    int field_4;
    int field_8;
    S4BD7C0* Init_4BD7C0(int a, int b, int c);
};

#include "ui/Tc4BD7A0.hpp"

MATCH_FUNC(0x4BD7A0)
void Tc4BD7A0::Other_4BD7A0(int v)
{
    field_1a4 = v;
    SetRedraw_20(1);
}

MATCH_FUNC(0x4BD7C0)
S4BD7C0* S4BD7C0::Init_4BD7C0(int a, int b, int c)
{
    field_0 = a;
    field_4 = b;
    field_8 = c;
    return this;
}

// 0x4D6A50 — text setter: run 0x4BA5C0 with the incoming string and a zero
// index, then clear the +0x1B0 interval, +0x1AC stamp and +0x1A8 gate in that
// descending order and return 0x4BA5C0's result. One stack argument (`ret 4`).
MATCH_FUNC(0x4D6A50)
int C_pnl_lst::SetTextResetTimer_4D6A50(int a1)
{
    int result = SetTextLines_4BA5C0(a1, 0);
    tickInterval_1b0 = 0;
    lastTick_1ac = 0;
    timerGate_1a8 = 0;
    return result;
}

// 0x4BCF50 — find the +0xF8 node whose dword key at +8 equals a2. Each miss
// advances through the +0x24 next link and increments the running index; a null
// link returns -1. A hit stores the index into the +0x104 word via 0x4BCEB0 and
// returns the index. One stack argument (`ret 4`). The natural node walk
// (`for (n = head; n; n = n->next, i++) if (hit) ...`) matches; the earlier
// guard-loop + post-test shape hoisted a2 into edi.
MATCH_FUNC(0x4BCF50)
int C_pnl_lst::FindValueIndex_4BCF50(int a2)
{
    int i = 0;
    for (int n = lines_f8; n; n = *(int*)(n + 0x24), i++)
    {
        if (*(int*)(n + 8) == a2)
        {
            SetCurLine_4BCEB0((short)i);
            return i;
        }
    }
    return -1;
}

// One 0x28-byte line node of the +0xF8 chain.
struct TLstNode {
    char* text_00;                // +0x00 owned text
    char* text_04;                // +0x04 owned second text
    int value_08;                 // +0x08
    int field_0c;                 // +0x0C
    unsigned char colored_10;     // +0x10 own colours set
    char pad_11[3];
    int color_14;                 // +0x14..+0x20 colours
    int color_18;
    int color_1c;
    int color_20;
    TLstNode* next_24;            // +0x24
};

// 0x4BCFB0 — append a line: slot +0x118 at index +0xFC (the line count).
MATCH_FUNC(0x4BCFB0)
int C_pnl_lst::AppendLine_4BCFB0(int text, int a2, int a3)
{
    return InsertLine_118(lineCount_fc, text, a2, a3, 0);
}

// 0x4BD2B0 — replace line index: insert the new line there (slot +0x118, with
// the +0x174 bulk flag cleared for the call) and remove the old one now at
// index + 1; the flag is restored either way.
MATCH_FUNC(0x4BD2B0)
int C_pnl_lst::ReplaceLine_4BD2B0(int index, int text, int a3, int a4)
{
    int saved = bulkAdd_174;
    bulkAdd_174 = 0;
    if (InsertLine_118(index, text, a3, a4, 0) == 0)
    {
        bulkAdd_174 = saved;
        return 0;
    }
    RemoveLine_4BD310(index + 1);
    bulkAdd_174 = saved;
    return 1;
}

// 0x4BD310 — unlink and free line index (both texts and the node), shrink
// the +0xFC count, clamp the +0x104 selection, refresh and redraw.
MATCH_FUNC(0x4BD310)
int C_pnl_lst::RemoveLine_4BD310(int index)
{
    TLstNode* n;
    if (index < 0 || index > lineCount_fc - 1)
        return 0;
    if (index == 0)
    {
        n = (TLstNode*)lines_f8;
        lines_f8 = (int)n->next_24;
    }
    else
    {
        TLstNode* p = (TLstNode*)lines_f8;
        int i = 0;
        while (1)
        {
            if (i == index - 1)
                break;
            i++;
            p = p->next_24;
        }
        n = p->next_24;
        p->next_24 = n->next_24;
    }
    if (n == 0)
        return 0;
    if (n->text_00)
        sub_5F90B0(n->text_00);
    if (n->text_04)
        sub_5F90B0(n->text_04);
    sub_5F90B0(n);
    lineCount_fc--;
    if (lineCount_fc == 0)
        curLine_104 = lineCount_fc;
    else if (curLine_104 >= lineCount_fc)
        curLine_104 = lineCount_fc - 1;
    UpdateScroll_4BBD30(1);
    SetRedraw_20(1);
    return 1;
}

// sub_4BD400 (VA 0x4BD400) - member: index of the +0xf8 list node whose +8
// dword equals the arg (following +0x24), or -1.

MATCH_FUNC(0x4BD400)
int S4BD400::FindValue_4BD400(int v)
{
    char* n = list_f8;
    int i = 0;
    while (n != 0) {
        if (*(int*)(n + 8) == v)
            return i;
        n = *(char**)(n + 0x24);
        i++;
    }
    return -1;
}

// 0x4BD430 — index of the first line whose text equals text, or -1.
#pragma intrinsic(strcmp)
MATCH_FUNC(0x4BD430)
int C_pnl_lst::FindText_4BD430(char* text)
{
    int i = 0;
    for (TLstNode* n = (TLstNode*)lines_f8; n; n = n->next_24, i++)
    {
        if (strcmp(n->text_00, text) == 0)
            return i;
    }
    return -1;
}
#pragma function(strcmp)

// 0x4BD710 — give line row its own four colours (+0x10 flag), then redraw.
MATCH_FUNC(0x4BD710)
void C_pnl_lst::SetLineColors_4BD710(int row, int a1, int a2, int a3, int a4)
{
    TLstNode* n = (TLstNode*)lines_f8;
    int i = 0;
    for (; n; n = n->next_24, i++)
    {
        if (i == row)
            break;
    }
    if (n)
    {
        n->colored_10 = 1;
        n->color_14 = a1;
        n->color_18 = a2;
        n->color_1c = a3;
        n->color_20 = a4;
        SetRedraw_20(1);
    }
}
