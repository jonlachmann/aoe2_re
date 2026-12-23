// TRIBE_Screen_History — panel_ez screen with vtable 0x624E2C (87 slots). Deleting dtor
// 0x4EA710 (slot 0) runs the dtor body 0x4EA780.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt624E2C.hpp"


// 0x4EA260 — constructor ("History Screen", vtable 0x624E2C, "scr_hist"):
// the topic list (+0x7E4) with its scroll bar, two "hist_pic" pictures, the
// back button, the text box (+0x7F0) with its scroll bar and fonts, the
// hidden +0x804 control, the btn_hist.slp scroll-bar buttons, then focus the
// text and show the first topic (0x4EA870). Written as the ctor of an
// address-suffixed view over a local screen base, like 0x4E8620.
// WIP: 1200 vs 1187 bytes, register roles only after the topic loop: the
// original re-materialises the zero in ebp (pushing literal 0 for the +0x7F0
// text-box call) and keeps &f_800/&f_7f0 then the shape in ebx/ebp; ours
// swaps them (zero in ebx, the address temps in ebp). Tried: dd local (fixed
// the first miss), loop forms, caching f_804, permute.py --climb 6.
// W11: the orig pushes literal 0,0 for the +0x7F0 M_4A4830 call while the
// hotkey stores use the ebp zero; char a9/a10 params: no change.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_txt.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_cluster_4B8B20.hpp"
#include "ui/C_cluster_4BAE20.hpp"
extern char g_vt_624E2C;
#include "globals.hpp"
class TScr4EA260 {               // local view kept: real screen base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    TScr4EA260(char* name);
    ~TScr4EA260();
    int M_4A23E0(PTRINT a1, PTRINT a2, char* a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    int M_4A4830(void* parent, void* out, char* text, int a4, int a5, int a6, int a7, int a8,
                 int a9, int a10, int a11);
    int CreateList_4A5230(void* parent, void* out, int x, int y, int w, int h, int font);
    void ApplyTextColors_4A66A0(void* pnl);
    int M_4A3D40(void* parent, void* out, int a3, int a4, PTRINT a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    char* GetString_4A2180(int id);
    void SetCurrChild_4A1DD0(TPanel* child);
    char pad_00[0x20];
    int render_area_20;                 // +0x20 draw area
    char pad_24[0xdc - 0x24];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x328 - 0xe0];
    unsigned char bevel_328[6];   // +0x328 bevel colours
    char pad_32e[0x7e4 - 0x32e];
};
class T4EA260Pic {               // local view kept: pnl_pic ctor 0x4B7F20 for the new-expression EH state (0x244 bytes)
public:
    T4EA260Pic();
    int M_4B8040(PTRINT area, void* parent, int x, int y, int w, int h, char* name, int id, int a9,
                 int a10);
    char pad_00[0x244];
};
class C_vt624E2C_4EA260 : public TScr4EA260 {
public:
    C_vt624E2C_4EA260();
    void Init_4EA730();
    int Notify_4EA870(TPanel* who, int code, int id1, int id2);
    TListPanel* topic_list_7e4;             // +0x7E4 topic list
    TPanel* panel_7e8;            // +0x7E8 list scroll bar
    TPanel* text_7ec;            // +0x7EC title
    TListPanel* text_7f0;             // +0x7F0 text box
    TPanel* panel_7f4;            // +0x7F4 text scroll bar
    T4EA260Pic* picture_7f8;            // +0x7F8 picture
    T4EA260Pic* picture_7fc;            // +0x7FC picture
    TButtonPanel* panel_800;             // +0x800 back button
    TPanel* panel_804;            // +0x804
};
// 2026-12-17 prio hits: the L135 temp (42, ebx) must rise over the L125 temp (48, ebp) that holds the
// zero constant's role; guided_search --prio (72 compiles, competitor sites too): no move.
// wave 3 2026-12-21 (blk 36 -> 6): the three font values are named call results (`f0..f2`, all
// three needed: one or two give 42/52). Left: the f1/f2 loads take eax (copy hint) where the original
// makes rr picks (ecx, edx) and stores f1 before reloading g_game_6645c4.
// wave 4 2026-12-21: each of f0..f2 as named int / direct store / `int* p` / inline `*(int*)Font()`
// accessor (4^3 cross product): best 6, unchanged.
// 2026-12-22 wave 8 (6 -> MATCH): the font table through an inline `Font_4EA260(int id)` helper. Its
// parameter is one more named range per call in the font block (as the f0..f2 locals were), which lifts
// the &panel_804 address temp over the &text_7f0 one (prioscan's 42 -> 48: ebp/ebx roles), while the
// loads themselves stay round-robin temps (eax, ecx, edx like the original; named f0..f2 took eax by
// copy hint). A `TRIBE_Game* g = g_game_6645c4;` per call does the same; an inline Game() getter does not.
static inline int* Font_4EA260(int id)
{
    return (int*)g_game_6645c4->Font_41F6A0(id);
}
MATCH_FUNC(0x4EA260)
C_vt624E2C_4EA260::C_vt624E2C_4EA260() : TScr4EA260("History Screen")
{
    int fonts[4];
    int i;
    *(void**)this = &g_vt_624E2C;
    Init_4EA730();
    PTRINT dd = g_game_6645c4->drawArea_6C;
    if (!M_4A23E0(dd, 0, "scr_hist", 0xc38e, 1, 0, 0, 0, 0, 1)) {
        error_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    if (!M_4A4830(this, &text_7ec, g_str_empty_662BE0, 0x13c, 0x26, 0x1a9, 0x18, 0x18, 1, 0, 0))
        return;
    if (!CreateList_4A5230(this, &topic_list_7e4, 0xe, 0x18, 0xd8, 0x169, 0x1b))
        return;
    if (!((TEasy_Panel*)this)->M_4A55F0(&panel_7e8, topic_list_7e4, 0x14))
        return;
    ApplyTextColors_4A66A0(topic_list_7e4);
    ((TTextPanel*)topic_list_7e4)->SetBevel_10C(0, bevel_328[0], bevel_328[1], bevel_328[2], bevel_328[3],
                                 bevel_328[4], bevel_328[5]);
    ((S4BSetBulk*)topic_list_7e4)->SetInt_4B67D0(0);
    ((TTextPanel*)topic_list_7e4)->M_4BBAA0(0, 0x15cad7);
    ((S4BBA00*)topic_list_7e4)->M_4BBA60(3);
    topic_list_7e4->SetSeparator_4B6860(1, 0);
    ((S4BSetBulk*)topic_list_7e4)->SetInt_4B6880(1);
    topic_list_7e4->Clear_4BD5E0();
    int n = atoi_5FD067(GetString_4A2180(0x4f56));
    for (i = 0; i < n; i++)
        ((C_cluster_4BAE20*)topic_list_7e4)->AppendLineId_4BCFE0(i + 0x4f57, i);
    picture_7f8 = new T4EA260Pic();
    if (!picture_7f8)
        return;
    if (!picture_7f8->M_4B8040(render_area_20, this, 0x151, 0x4a, 0x17f, 0xb9, "hist_pic", 0xc3f2, 0, 1))
        return;
    picture_7fc = new T4EA260Pic();
    if (!picture_7fc)
        return;
    if (!picture_7fc->M_4B8040(render_area_20, this, 0xe, 0x197, 0xd8, 0xa1, "hist_pic", 0xc3f2, 0, 1))
        return;
    if (!M_4A3D40(this, &panel_800, 0x4f4c, 0, 0x1b0, 0x214, 0xbe, 0x25, 0, 0, 0))
        return;
    TButtonPanel* b = panel_800;
    b->hotkey_2a8 = 0x1b;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    if (!M_4A4830(this, &text_7f0, g_str_empty_662BE0, 0x13f, 0x11c, 0x1a4, 0xec, 0x1a, 0, 0, 1))
        return;
    if (!((TEasy_Panel*)this)->M_4A55F0(&panel_7f4, text_7f0, 0x14))
        return;
    fonts[0] = *Font_4EA260(0x1a);
    fonts[1] = *Font_4EA260(0x21);
    fonts[2] = *Font_4EA260(0x22);
    int* e = Font_4EA260(0x23);
    fonts[3] = e[0];
    text_7f0->SetFont_4BB990(fonts, e[1], e[2]);
    if (!M_4A3D40(this, &panel_804, 0x3ea, 0, 0, 0, 0, 0, -1, -1, 0))
        return;
    panel_804->SetPositioning_18(9, 4, 4, 4, 4, 0x11, 0x11, 0x11, 0x11, 0, 0, 0, 0);
    TShape* shape = new TShape("btn_hist.slp", 0xc5b5);
    if (shape) {
        ((C_cluster_4B8B20*)panel_7e8)->SetBevel_4B8C70(0, 0, 0, 0, 0, 0, 0);
        ((S4B8C30*)panel_7e8)->SetFrames_4B8C30((PTRINT)shape, 0, 1, 3, 6);
        ((C_cluster_4B8B20*)panel_7f4)->SetBevel_4B8C70(0, 0, 0, 0, 0, 0, 0);
        ((S4B8C30*)panel_7f4)->SetFrames_4B8C30((PTRINT)shape, 5, 1, 3, 6);
    }
    SetCurrChild_4A1DD0(text_7f0);
    Notify_4EA870(topic_list_7e4, 2, 0, 0);
}
#endif

class Td4ea780 {
public:
    void Other_4ea780();
};
MATCH_FUNC(0x4EA710)
TRIBE_Screen_History* TRIBE_Screen_History::D_4EA710(int flags)
{
    ((Td4ea780*)this)->Other_4ea780();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x4EA730 — reset the child panel pointers; no selection (-1).
MATCH_FUNC(0x4EA730)
void TRIBE_Screen_History::Init_4EA730()
{
    sel_808 = -1;
    text_7ec = 0;
    topic_list_7e4 = 0;
    panel_7e8 = 0;
    text_7f0 = 0;
    panel_7f4 = 0;
    picture_7f8 = 0;
    picture_7fc = 0;
    panel_800 = 0;
    panel_804 = 0;
    shape_80c = 0;
}


// 0x4EA780 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).
#include "ui/T51E7F0Entry.hpp"
class B4EA780 {
public:
    virtual void vslot_00(int a1);
    ~B4EA780();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt624E2C_4EA780 : public B4EA780 {
public:
    virtual void vslot_00(int a1);
    ~C_vt624E2C_4EA780();
    void* topic_list_7e4;                  // +0x7E4
    void* panel_7e8;                  // +0x7E8
    void* text_7ec;                  // +0x7EC
    void* text_7f0;                  // +0x7F0
    void* panel_7f4;                  // +0x7F4
    void* picture_7f8;                  // +0x7F8
    void* picture_7fc;                  // +0x7FC
    void* panel_800;                  // +0x800
    void* panel_804;                  // +0x804
    char pad_808[0x80c - 0x808];
    TShape* shape_80c;          // +0x80C
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4EA780)
C_vt624E2C_4EA780::~C_vt624E2C_4EA780()
{
    Destroy_4A2120(&text_7ec);
    Destroy_4A2120(&topic_list_7e4);
    Destroy_4A2120(&panel_7e8);
    Destroy_4A2120(&text_7f0);
    Destroy_4A2120(&panel_7f4);
    Destroy_4A2120(&picture_7f8);
    Destroy_4A2120(&picture_7fc);
    Destroy_4A2120(&panel_800);
    Destroy_4A2120(&panel_804);
    if (shape_80c)
    {
        delete shape_80c;
        shape_80c = 0;
    }
}
#endif

// 0x4EA870 — slot +0xC4 child notify of the "History Screen": a new list
// selection shows its title, two pictures and the history\<name> text file;
// the back button returns to the main menu, quit leaves through 0x41F5F0.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_txt.hpp"
#include "ui/C_pnl_pic.hpp"
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);    // sprintf
class T4EA870Menu {               // local view kept: real ctor (0x4EB4B0) for the new-expression EH state
public:
    T4EA870Menu();
    char pad_00[0xd2c];
};
MATCH_FUNC(0x4EA870)
int TRIBE_Screen_History::Notify_4EA870(TPanel* who, int code, int id1, int id2)
{
    char path[0x104];
    if (who == topic_list_7e4 && code == 2)
    {
        g_game_6645c4->Hook_421E60();
        int sel = ((TListPanel*)topic_list_7e4)->GetSelectedValue_4BD5A0();
        if (sel == sel_808)
            return 1;
        if (sel == -1)
        {
            text_7ec->SetActive_14(0);
            picture_7f8->SetActive_14(0);
            picture_7fc->SetActive_14(0);
            text_7f0->SetActive_14(0);
            return 1;
        }
        ((TTextPanel*)text_7ec)->SetTextLines_FC((char*)((TListPanel*)topic_list_7e4)->GetCurLineValue_4BD490(), 0);
        ((TPicturePanel*)picture_7f8)->SetFrame_4B8440(sel);
        int first = atoi_5FD067(GetString_4A2180(0x4f56)) - 1;
        ((TPicturePanel*)picture_7fc)->SetFrame_4B8440(first + sel);
        char* text = 0;
        sub_5FCE14(path, "history\\%s", GetString_4A2180(sel + 0x4fbb));
        void* f = fopen_5FCE01(path, "rb");
        if (f)
        {
            if (fseek_5FFB8D(f, 0, 2) == 0)
            {
                int size = ftell_5FFE0B(f);
                fseek_5FFB8D(f, 0, 0);
                text = (char*)malloc_5F8F80(size + 1);
                if (text)
                {
                    fread_5FFD23(text, 1, size, f);
                    text[size] = 0;
                }
            }
            fclose_5FCD00(f);
        }
        ((TTextPanel*)text_7f0)->SetMarkupText_108(text, 0, 0);
        text_7ec->SetActive_14(1);
        picture_7f8->SetActive_14(1);
        picture_7fc->SetActive_14(1);
        text_7f0->SetActive_14(1);
        SetRedraw_20(1);
        sel_808 = sel;
        return 1;
    }
    if (who == panel_800 && code == 1)
    {
        g_game_6645c4->Hook_421E60();
        new T4EA870Menu();
        g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("History Screen");
        return 1;
    }
    if (who == panel_804 && code == 1)
    {
        g_game_6645c4->M_41F5F0();
        return 1;
    }
    return M_4A6360((class T4A6360Panel*)who, code, id1, id2);
}
#endif
