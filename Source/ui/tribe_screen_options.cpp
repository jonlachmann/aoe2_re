// tribe_screen_options.cpp: TU178 of the original link order (0x503350-0x504EB0), medium confidence; name: inferred: 16 of 19 functions are TRIBE_Screen_Options.
// Classes: vt:0x625F80; TRIBE_Screen_Options (the hotkey screen)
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

extern void (__stdcall *g_61C06C)(void* a1, int a2);
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);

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
class T44C1E0Load { public: T44C1E0Load(int a1, int a2, int a3, int a4); char pad_00[0xa18]; };  // 0x504EB0
class T44C1E0Opts { public: T44C1E0Opts(int a1, TPanel* parent); char pad_00[0x8f0]; };     // 0x447E00
class T44C1E0Ach { public: T44C1E0Ach(char* title, int a2); char pad_00[0xc9c]; };              // 0x4CFC10
class T44C1E0Help { public: T44C1E0Help(TPanel* parent); char pad_00[0x83c]; };             // 0x446EA0
class T44C1E0MpSave { public: T44C1E0MpSave(char* name, int quit); char pad_00[0xa10]; };       // 0x4FFE70
#endif

class T4A0C90Surface {
public:
    void Present_45EF10(int* rect);
};

// Global app object at 0x6645C4 as used by 0x4A3DE0: font lookup and the
// text colour table.
struct T4A3DE0Color {
    int c0;
    int c1;
    int c2;
};
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

#include "ui/C_cluster_49F630.hpp"
// 0x4A1C10 is called as a thiscall member here (ecx = this, unused by it).
struct TSplit { int Split_4A1C10(int flags, int packed, int* pt, int* ctrl, int* shift); };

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

// 0x1D8-byte text-derived panel created by 0x4A4B20 (ctor 0x4B4570).
class T4A4B20Txt : public T4A4600Txt {
public:
    T4A4B20Txt();
    int Setup_4B46C0(void* a1, int a2, int x, int y, int w, int h, int f0,
                     int f1, int f2, int a10, int a11, int a12, int a13,
                     int a14, int a15, int a16, int a17, int a18, int a19);
    char pad_1a8[0x1d8 - 0x1a8];
};

// 0x1C-byte shape entry (ctor 0x51E7F0, dtor 0x51EAE0); +0x14 = loaded.
class T4A3A50Shape {
public:
    char pad_00[0x14];
    unsigned char field_14;       // +0x14 loaded flag
    char pad_15[0x1c - 0x15];
    T4A3A50Shape(char* name, int id);
    ~T4A3A50Shape();
};
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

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

// 0x1D0-byte scroll panel created by 0x4A57B0 (ctor 0x4B9E20, setup 0x4B9E70):
// T4A57B0Scroll, ui/T4A57B0Scroll.hpp.

// 0x244-byte value control created by 0x4A5920/0x4A5A60 (ctor 0x4B7F20).
#include "ui/T4A5920Ctl.hpp"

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

// 0x4A61E0 / 0x4A6240 — busy cursor on/off: flag +0x470, load the wait
// (IDC_WAIT) or arrow cursor into the game, cursor set 6/0, and save/restore
// the mouse pointer's +0x144 setting in +0x488.
class T4A61E0Ptr {
public:
    int GetHotRect_48A860();
    void SetInt_48A850(int v);
};

#endif  // MATCHED_NATIVE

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

// 0x5047D0 — two-argument thiscall on the pointer field at +0x83c.
class T472CC0 {
public:
    void Save_472CC0(int a1, int a2);
};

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
#define Lst5049E0(p) ((TListPanel*)(p))
#endif

// 0x504BB0 — slot +0x58 (key): Enter starts waiting for a key; while
// waiting, Esc, an unnamed key, F10 and 0..9 cancel, Ctrl/Alt/Shift pass to
// the base handler, any other key is bound to the selected hotkey line (as
// 0x5049E0 does) and returns -1.

// 0x505380 — "commandlog - <day>.<month>.<year> - <hour>.<min>" for now.
struct T505380Tm {
    int sec, min, hour, mday, mon, year;
};

#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#undef TRACE_NOP_504970
#undef Lst5049E0

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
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
#endif
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
MATCH_FUNC(0x503880)
TRIBE_Screen_Options* TRIBE_Screen_Options::D_503880(int flags)
{
    ((Td503e00*)this)->Other_503e00();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
#ifndef MATCHED_NATIVE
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
#undef CTL503350
#undef Hk504110
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#pragma function(strcpy)
#pragma function(strlen)
// 0x5047A0 — reload the player's hotkeys, refill the list and reselect the
// current group.
MATCH_FUNC(0x5047A0)
void TRIBE_Screen_Options::Reload_5047A0()
{
    hotkeys_83c->LoadPlayer_472B20(0, 0);
    FillGroups_504720();
    FillKeys_504560(group_838);
}
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#pragma function(strcpy)
#pragma function(strlen)
MATCH_FUNC(0x5047D0)
void TRIBE_Screen_Options::M_5047D0()
{
    (*(T472CC0 **)&this->hotkeys_83c)->Save_472CC0(0, 0);
}
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#pragma function(strcpy)
#pragma function(strlen)
// 0x5047E0 — slot +0x7C (double click): the panel-base handler.
MATCH_FUNC(0x5047E0)
int TRIBE_Screen_Options::DblClick_5047E0(int button, int x, int y,
                                            int ctrl, int shift)
{
    return TPanel::DblClick_7C(button, x, y, ctrl, shift);
}
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#ifdef MATCHED_NATIVE
#define TRACE_NOP_504970
#endif
#ifndef MATCHED_NATIVE
#define TRACE_NOP_504970 __asm nop
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#undef TRACE_NOP_504970
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#ifdef MATCHED_NATIVE
#define TRACE_NOP_504970
#endif
#ifndef MATCHED_NATIVE
#define TRACE_NOP_504970 __asm nop
#endif
#ifndef MATCHED_NATIVE
#define Lst5049E0(p) ((TListPanel*)(p))
#endif
#pragma function(strlen)
#ifndef MATCHED_NATIVE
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
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#undef TRACE_NOP_504970
#undef Lst5049E0
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define Hk504110(p) ((T504110Hk*)(p))
#endif
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))
#ifdef MATCHED_NATIVE
#define TRACE_NOP_504970
#endif
#ifndef MATCHED_NATIVE
#define TRACE_NOP_504970 __asm nop
#endif
#ifndef MATCHED_NATIVE
#define Lst5049E0(p) ((TListPanel*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#undef TRACE_NOP_504970
#undef Lst5049E0
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)
