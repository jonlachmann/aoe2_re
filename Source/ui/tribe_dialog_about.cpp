// tribe_dialog_about.cpp: TU065 of the original link order (0x446EA0-0x4477D0), low confidence; name: inferred: core vt:0x61EAD8 TRIBE_Dialog_About.
// Classes: vt:0x61EAD8
// Assembled by Scripts/tu_move.py from Source/ui/C_TRIBE_Screen_Options.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_TRIBE_Screen_Options.cpp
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

extern void (__stdcall *g_61C06C)(void* a1, int a2);
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);

extern void __cdecl sub_5F90B0(void* p);

class Td447530 {
public:
    void Other_447530();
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
#define CTL503350(p) ((T503350Ctl*)(p))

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
#endif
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
#endif

#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_cluster_498F00.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
class T447650Credits { public: T447650Credits(); char pad_00[0xc28]; };   // 0x4D6120
#endif
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_pnl_scbr.hpp"
#include "ui/C_vt621F6C_views.hpp"
#include "gfx/C_cluster_45DF20.hpp"
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
#endif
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
#ifndef MATCHED_NATIVE
C_vt61EEA0_448960::~C_vt61EEA0_448960();   // moved to Source/ui/tribe_dialog_config.cpp
#endif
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
#endif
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
#ifndef MATCHED_NATIVE
C_vt61F5B8_44C170::~C_vt61F5B8_44C170();   // moved to Source/ui/tribe_dialog_menu.cpp
#endif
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
#endif

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

#include "ui/C_cluster_49F630.hpp"

// ---- 0x4A4010 / 0x4A4270 / 0x4A4600 / 0x4A5230: scaled child-panel creators.
// Each scales the (x, y, w, h) design rectangle by +0x14/+0xF8 and
// +0x18/+0xFC, news the child panel into *out and configures it from the
// screen's colour/font fields (+0x320..+0x350, +0x45C). Any failure sets the
// +0xDC error flag and returns 0.
extern char g_64DB20[];           // "" (0x64DB20)
extern char g_653680[];           // 0x653680

// 0x1C8-byte scrollbar panel (ctor 0x4B8730) and its 0x1D0-byte siblings
// (ctors 0x4B9D20 / 0x4B9E20) sharing the 0x4B8C30 shape / 0x4B8C70 bevel setters.
#include "ui/T4A57B0Scroll.hpp"   // T4A5480Scroll, T4A57B0Scroll

// 0x1D0-byte scroll panel created by 0x4A57B0 (ctor 0x4B9E20, setup 0x4B9E70):
// T4A57B0Scroll, ui/T4A57B0Scroll.hpp.

// 0x244-byte value control created by 0x4A5920/0x4A5A60 (ctor 0x4B7F20).
#include "ui/T4A5920Ctl.hpp"

#pragma intrinsic(abs)

#include "gfx/TDrawArea.hpp"   // folded: T503FE0Area, S5AC4Effect, S4B6AAEffect, S461CA0, T45EDE0Sub, S5AC4Draw, S4B69C0Draw, S4B6AADraw

#ifndef MATCHED_NATIVE
#include "globals.hpp"
#include "ui/C_pnl_btn.hpp"

#endif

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

#ifdef MATCHED_NATIVE
#define TRACE_NOP_504970
#else
#define TRACE_NOP_504970 __asm nop
#endif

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
#endif

// 0x504BB0 — slot +0x58 (key): Enter starts waiting for a key; while
// waiting, Esc, an unnamed key, F10 and 0..9 cancel, Ctrl/Alt/Shift pass to
// the base handler, any other key is bound to the selected hotkey line (as
// 0x5049E0 does) and returns -1.

#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#undef TRACE_NOP_504970
#undef Lst5049E0
#pragma intrinsic(abs)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x4474F0)
int TRIBE_Screen_Options::GetDesignH_4474F0()
{
    return design_h_FC;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x447500)
int TRIBE_Screen_Options::GetDesignW_447500()
{
    return design_w_F8;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x447510)
TRIBE_Dialog_About* TRIBE_Dialog_About::D_447510(int flags)
{
    ((Td447530*)this)->Other_447530();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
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
#undef CTL503350
