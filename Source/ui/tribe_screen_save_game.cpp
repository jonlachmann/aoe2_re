// tribe_screen_save_game.cpp: TU179 of the original link order (0x504EB0-0x505C60), medium confidence; name: inferred: core vt:0x62615C TRIBE_Screen_Save_Game.
// Classes: vt:0x62615C; "Save Game Screen"
// Assembled by Scripts/tu_move.py from Source/ui/C_TRIBE_Screen_Options.cpp, Source/ui/C_vt62615C.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt62615C.cpp
// TRIBE_Screen_Save_Game — panel_ez screen with vtable 0x62615C (87 slots). Deleting dtor
// 0x5052A0 (slot 0) runs the dtor body 0x5052C0.
#include "Function.hpp"
#include "C_vt62615C.hpp"

extern void __cdecl sub_5F90B0(void* p);

// 0x504EB0 — ctor (vtable 0x62615C, "Save Game Screen"-style picker): screen
// base 0x4B9B30, background "scr2"/0xC384; title (save game / scenario),
// name edit box (default 0x5B42E0's name), file list + scroll bar, save /
// delete / cancel buttons, fill the list, tab ring; mode 2 starts the save.
// Only field_a08(kind) is a mem-initializer: its load then gets an earlier IL
// seq than the zero stores (equal scheduler priority, ties keep IL order).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include <string.h>
#include "ui/C_pnl_btn.hpp"
class B504EB0 {                   // local view kept: real screen-base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    virtual void vslot_00(int a1);
    B504EB0(char* name);          // 0x4B9B30
    ~B504EB0();                   // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int force);
    void SetF8_4A3410(int a, int b);
    int M_4A4570(void* parent, void* out, int text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A4CE0(void* parent, void* out, char* text, int len, int a5, int x, int y,
                 int w, int h, int font, int a11, int a12, int a13);
    int CreateList_4A5230(void* parent, void* out, int x, int y, int w, int h, int font);
    int M_4A3D40(void* parent, void* out, int text, int text2, int x, int y, int w, int h,
                 int a9, int a10, int a11);
    void SetCurrChild_4A1DD0(void* child);
    void M_4A1FF0(void** list, short n);
    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class T504EB0Ctl { public: void SetE8_4A21B0(int id, int a); void Set_4B3160(char* t); };
class C_vt62615C_504EB0 : public B504EB0 {
public:
    virtual void vslot_00(int a1);
    C_vt62615C_504EB0(int kind, char* name, int a3, int mode);
    T504EB0Ctl* field_7e4;        // +0x7E4
    T504EB0Ctl* field_7e8;        // +0x7E8 name edit box
    TListPanel* list_7ec;          // +0x7EC
    T504EB0Ctl* field_7f0;        // +0x7F0
    TButtonPanel* field_7f4;         // +0x7F4
    TButtonPanel* field_7f8;         // +0x7F8
    TButtonPanel* field_7fc;         // +0x7FC
    char name_800[0xa08 - 0x800]; // +0x800
    int field_a08;                // +0xA08
    int field_a0c;                // +0xA0C
    int field_a10;                // +0xA10
    int field_a14;                // +0xA14
    void Fill_5053C0();
    void LogName_505380(char* buf);
    int Notify_5054C0(void* who, int code, int a3, int a4);
};
#endif

class Td5052c0 {
public:
    void Other_5052c0();
};

// 0x5052C0 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).
#include "ui/C_cluster_49F630.hpp"
class B5052C0 {
public:
    virtual void vslot_00(int a1);
    ~B5052C0();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt62615C_5052C0 : public B5052C0 {
public:
    virtual void vslot_00(int a1);
    ~C_vt62615C_5052C0();
    void* f_7e4;                  // +0x7E4
    void* f_7e8;                  // +0x7E8
    void* f_7ec;                  // +0x7EC
    void* f_7f0;                  // +0x7F0
    void* f_7f4;                  // +0x7F4
    void* f_7f8;                  // +0x7F8
    void* f_7fc;                  // +0x7FC
};

// 0x5053C0 — fill the list with the saved game ("<dir>*.gam") or, with
// +0xA08 set, scenario ("<dir>*.scn") names without the extension.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include <string.h>
typedef int (__cdecl *Sprintf2_5053C0)(char* dst, const char* fmt, char* a);
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
struct T5053C0Find {
    unsigned attrib;
    long time_create, time_access, time_write;
    unsigned long size;
    char name[260];
};
extern "C" long __cdecl sub_5FEB15(const char* spec, T5053C0Find* fd);   // _findfirst
extern "C" int __cdecl sub_5FEBDF(long h, T5053C0Find* fd);              // _findnext
extern "C" char* __cdecl sub_5FCB40(char* d, const char* s, unsigned n); // strncpy
#endif

// 0x5054C0 — notify handler (slot +0xC4): the delete confirmation ("Cancel
// Dialog", code 0 deletes the selected file), delete button, list click,
// save (button, edit-box enter, list double click: name.gam/.scn, refuse an
// empty or existing name, save by +0xA08 kind), cancel (back to the game or
// the editor), the OK/yes-no message boxes; else the panel_ez handler.
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"   // g_panel_system_66ea48
class T5054C0Who { public: char* Get_4A2060(); };
class T5054C0Edit { public: void GetTrimmed_4B4400(char* buf, int len); void Set_4B3160(char* t); };
extern "C" int __cdecl sub_5FCC68(const char* name);                   // _unlink
extern void* __cdecl sub_5FCE01(const char* name, const char* mode);   // fopen
extern int __cdecl sub_5FCD00(void* f);                                 // fclose
typedef int (__cdecl *Sprintf2_5054C0)(char* dst, const char* fmt, char* a, char* b);
typedef int (__cdecl *Sprintf1_5054C0)(char* dst, const char* fmt, char* a);
typedef int (__cdecl *SprintfV_5054C0)(char* dst, const char* fmt, ...);
#define WHO5054C0 ((T5054C0Who*)who)
#define EDIT5054C0 ((T5054C0Edit*)name_edit_7e8)
#undef WHO5054C0
#undef EDIT5054C0
#endif

// 0x505AE0 — save the scenario under +0x800 (message box when the world's
// save slot +0xFC fails), then continue by +0xA0C: 1 reopen the editor,
// 2 the "Scenario Editor Open" screen, 3 load the game, else back to the
// editor; finally drop the status and save screens.
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"   // g_panel_system_66ea48
#include "engine-late/C_vt62D238.hpp"
#include "ui/S4CGetBulk.hpp"
class T505AE0Scr {                // local view kept: real ctor (0x51BB40) for the new-expression EH state
public:
    T505AE0Scr();                 // 0x51BB40 (TRIBE_Screen_Edit_Scenario)
    char pad_00[0x800];
};
#endif

#undef WHO5054C0
#undef EDIT5054C0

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

#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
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
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
#include "types/game/C_cluster_421880.h"
#endif

#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_cluster_498F00.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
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
// 0x44C1E0 — menu button handler: save (1, 13 = save and quit; the
// multiplayer save screen outside 0x4217B0 mode), load (2), quit-and-load
// (3), back to the game (8), quit (4), options (5, 0x447E00), achievements
// (7), help (10, 0x446EA0), restart (11), resume (6), resign (12); every
// screen built with new (EH states 0..7).
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_scr_game.hpp"
#endif

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

#include "ui/C_cluster_49F630.hpp"

// 0x1C8-byte scrollbar panel (ctor 0x4B8730) and its 0x1D0-byte siblings
// (ctors 0x4B9D20 / 0x4B9E20) sharing the 0x4B8C30 shape / 0x4B8C70 bevel setters.
#include "ui/T4A57B0Scroll.hpp"   // T4A5480Scroll, T4A57B0Scroll

// 0x1D0-byte scroll panel created by 0x4A57B0 (ctor 0x4B9E20, setup 0x4B9E70):
// T4A57B0Scroll, ui/T4A57B0Scroll.hpp.

// 0x244-byte value control created by 0x4A5920/0x4A5A60 (ctor 0x4B7F20).
#include "ui/T4A5920Ctl.hpp"

#include "gfx/TDrawArea.hpp"   // folded: T503FE0Area, S5AC4Effect, S4B6AAEffect, S461CA0, T45EDE0Sub, S5AC4Draw, S4B69C0Draw, S4B6AADraw

#ifndef MATCHED_NATIVE
#include "globals.hpp"
#include "ui/C_pnl_btn.hpp"

#endif

#ifndef MATCHED_NATIVE
#include "ui/C_cluster_472E50.hpp"
#include "ui/C_vt621F6C_views.hpp"
#define Hk504110(p) ((T504110Hk*)(p))
#endif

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
extern int __cdecl sub_5FD3A5(int* t);                    // time
extern T505380Tm* __cdecl sub_5FD245(int* t);             // localtime
extern int __cdecl sub_5FCE14_5d(char* dst, char* fmt, int a, int b, int c, int d, int e);

#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#undef TRACE_NOP_504970
#undef Lst5049E0

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x504EB0)
C_vt62615C_504EB0::C_vt62615C_504EB0(int kind, char* name, int a3, int mode)
    : B504EB0("Save Game Screen"), field_a08(kind)
{
    void* tab[5];
    char buf[500];
    field_7e4 = 0; field_7e8 = 0; list_7ec = 0; field_7f0 = 0;
    field_7f4 = 0; field_7f8 = 0; field_7fc = 0;
    field_a0c = a3; field_a10 = mode;
    field_a14 = mode == 2;
    if (!name && !kind)
        name = g_game_6645c4->Get_5B42E0();
    int dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "scr2", 0xc384, 1)) {
        field_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x320, 0x258);
    if (!M_4A4570(this, &field_7e4, (field_a08 != 0) + 0x24c3, 0x64, 0x14, 0x258, 0x1e, 1, 1, 0, 0))
        return;
    if (!M_4A4CE0(this, &field_7e8, name,
                  0xf6 - strlen(g_game_6645c4->installDir_210) > 0x50 ? 0x50 : 0xf6 - strlen(g_game_6645c4->installDir_210),
                  5, 0x68, 0x46, 0x258, 0x17, 0xb, 1, field_a08 != 0, 1))
        return;
    field_7e8->SetE8_4A21B0(0x7670, -1);
    if (field_a10) {
        LogName_505380(buf);
        field_7e8->Set_4B3160(buf);
    }
    if (!CreateList_4A5230(this, &list_7ec, 0x68, 0x6b, 0x258, 0x1a4, 0xb))
        return;
    if (!((TEasy_Panel*)this)->M_4A55F0(&field_7f0, list_7ec, 0x14))
        return;
    field_7f0->SetE8_4A21B0(0x7671, -1);
    if (!M_4A3D40(this, &field_7f4, 0xfa1, 0, 0x6c, 0x21a, 0x8c, 0x2c, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &field_7fc, 0x24c9, 0, 0x14a, 0x21a, 0x8c, 0x2c, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &field_7f8, 0xfa2, 0, 0x231, 0x21a, 0x8c, 0x2c, 0, 0, 0))
        return;
    field_7f4->SetHelp_4A21B0(0x7531, -1);
    field_7f8->SetHelp_4A21B0(0x7532, -1);
    TButtonPanel* b = field_7f8;
    b->hotkey_2a8 = 0x1b;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    b = field_7fc;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    b->hotkey_2a8 = 0x2e;
    Fill_5053C0();
    if (*(char*)list_7ec->GetCurLineValueThunk_4BCE80() == 0)
        field_7fc->SetDisabled_4AF980(1);
    SetCurrChild_4A1DD0(field_7e8);
    tab[0] = field_7e8;
    tab[1] = list_7ec;
    tab[2] = field_7f4;
    tab[3] = field_7fc;
    tab[4] = field_7f8;
    M_4A1FF0(tab, 5);
    if (field_a14)
        Notify_5054C0(field_7f4, 1, 0, 0);
}
#endif

MATCH_FUNC(0x5052A0)
TRIBE_Screen_Save_Game* TRIBE_Screen_Save_Game::D_5052A0(int flags)
{
    ((Td5052c0*)this)->Other_5052c0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5052C0)
C_vt62615C_5052C0::~C_vt62615C_5052C0()
{
    g_panel_system_66ea48.DestroyPanel_49F960("Cancel Dialog");
    Destroy_4A2120(&f_7e4);
    Destroy_4A2120(&f_7e8);
    Destroy_4A2120(&f_7ec);
    Destroy_4A2120(&f_7f0);
    Destroy_4A2120(&f_7f4);
    Destroy_4A2120(&f_7f8);
    Destroy_4A2120(&f_7fc);
}
#endif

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
MATCH_FUNC(0x505380)
void TRIBE_Screen_Options::LogName_505380(char* out)
{
    int t;
    sub_5FD3A5(&t);
    T505380Tm* tm = sub_5FD245(&t);
    sub_5FCE14_5d(out, "commandlog - %d.%d.%d - %d.%d", tm->mday, tm->mon, tm->year, tm->hour,
                  tm->min);
}
#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#undef TRACE_NOP_504970
#undef Lst5049E0
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5053C0)
void TRIBE_Screen_Save_Game::Fill_5053C0()
{
    long h;
    char buf[260];
    T5053C0Find fd;
    list_7ec->Clear_4BD5E0();
    list_7ec->bulkAdd_174 = 1;
    if (!is_scenario_a08) {
        ((Sprintf2_5053C0)sub_5FCE14)(buf, "%s*.gam", g_game_6645c4->progInfo_24->dir_b3a);
        h = sub_5FEB15(buf, &fd);
    } else {
        ((Sprintf2_5053C0)sub_5FCE14)(buf, "%s*.scn", g_game_6645c4->progInfo_24->dir_d44);
        h = sub_5FEB15(buf, &fd);
    }
    if (h != -1)
    {
        do
        {
            int len = strlen(fd.name) - 4;
            sub_5FCB40(buf, fd.name, len);
            buf[len] = 0;
            list_7ec->AddLine_4BCF90((int)buf, 0, 0);
        } while (sub_5FEBDF(h, &fd) != -1);
    }
}
#endif

#ifndef MATCHED_NATIVE
#define WHO5054C0 ((T5054C0Who*)who)
#endif
#ifndef MATCHED_NATIVE
#define EDIT5054C0 ((T5054C0Edit*)name_edit_7e8)
#endif
#ifndef MATCHED_NATIVE
// Matched (w9): the "%s.gam"/"%s%s" sprintfs go through a variadic typedef (the
// original flushes the stack after each), the "%s%s" dir is an if/else of two calls,
// and the save button's dispatch has no inner `return 1` after its boxes (the
// YesNoDialog copy keeps them): that decides the cross-jumping of the return blocks.
MATCH_FUNC(0x5054C0)
int TRIBE_Screen_Save_Game::Notify_5054C0(TPanel* who, int code, int a3, int a4)
{
    char buf[260];
    char msg[556];
    if (who)
    {
        if (WHO5054C0->Get_4A2060() && !strcmp(WHO5054C0->Get_4A2060(), "Cancel Dialog"))
        {
            g_panel_system_66ea48.DestroyPanel_49F960("Cancel Dialog");
            if (!code)
            {
                if (!is_scenario_a08)
                {
                    char* dir = g_game_6645c4->progInfo_24->dir_b3a;
                    ((Sprintf2_5054C0)sub_5FCE14)(buf, "%s%s.gam", dir, (char*)list_7ec->GetCurLineValueThunk_4BCE80());
                }
                else
                {
                    char* dir = g_game_6645c4->progInfo_24->dir_d44;
                    ((Sprintf2_5054C0)sub_5FCE14)(buf, "%s%s.scn", dir, (char*)list_7ec->GetCurLineValueThunk_4BCE80());
                }
                sub_5FCC68(buf);
                list_7ec->RemoveLine_4BD310(list_7ec->GetSelection_4BD3E0());
                EDIT5054C0->Set_4B3160((char*)list_7ec->GetCurLineValueThunk_4BCE80());
                if (*(char*)list_7ec->GetCurLineValueThunk_4BCE80() == 0)
                    ((TButtonPanel*)delete_btn_7fc)->SetDisabled_4AF980(1);
            }
            return 1;
        }
        if (who == delete_btn_7fc && code == 1 && *(char*)list_7ec->GetCurLineValueThunk_4BCE80())
        {
            Hook_4A2140(0x24ca, buf, 0x100);
            ((Sprintf1_5054C0)sub_5FCE14)(msg, buf, (char*)list_7ec->GetCurLineValueThunk_4BCE80());
            YesNoBox_4A5EA0(msg, "Cancel Dialog", 0x1c2, 0x64);
        }
        if (who == list_7ec && code == 1)
        {
            EDIT5054C0->Set_4B3160((char*)list_7ec->GetCurLineValueThunk_4BCE80());
            return code;
        }
        if ((who == ok_btn_7f4 && code == 1) || (who == name_edit_7e8 && code == 0) ||
            (who == list_7ec && code == 3))
        {
            char* nm = name_800 + 0x104;
            EDIT5054C0->GetTrimmed_4B4400(nm, 0x104);
            if (strlen(nm) == 0)
            {
                if (!is_scenario_a08)
                {
                    MessageBoxId_4A5CE0(0x24c6, 0, 0x1c2, 0x64, 1);
                    return 1;
                }
                MessageBoxId_4A5CE0(0x24c7, 0, 0x1c2, 0x64, 1);
                return 1;
            }
            if (!is_scenario_a08)
                ((SprintfV_5054C0)sub_5FCE14)(name_800, "%s.gam", nm);
            else
                ((SprintfV_5054C0)sub_5FCE14)(name_800, "%s.scn", nm);
            if (!is_scenario_a08)
                ((SprintfV_5054C0)sub_5FCE14)(buf, "%s%s", g_game_6645c4->progInfo_24->dir_b3a, name_800);
            else
                ((SprintfV_5054C0)sub_5FCE14)(buf, "%s%s", g_game_6645c4->progInfo_24->dir_d44, name_800);
            void* f = sub_5FCE01(buf, "rb");
            if (!f)
            {
                if (!is_scenario_a08)
                {
                    if (!g_game_6645c4->Save_5B5860(name_800, field_a10 != 0))
                        MessageBoxId_4A5CE0(0x962, 0, 0x1c2, 0x64, 1);
                }
                else if (is_scenario_a08 == 1)
                {
                    if (!g_game_6645c4->Save_5B59C0(name_800))
                        MessageBoxId_4A5CE0(0x963, 0, 0x1c2, 0x64, 1);
                }
                else if (is_scenario_a08 == 2)
                {
                    SaveScenario_505AE0();
                    return 1;
                }
            }
            else
            {
                sub_5FCD00(f);
                YesNoBoxId_4A5E50(0x24c8, 0, 0x1c2, 0x64);
            }
            return 1;
        }
        if ((who == cancel_btn_7f8 && code == 1) || (who == name_edit_7e8 && code == 1))
        {
            if (g_game_6645c4->Get9A9_4217B0() == 1 && g_game_6645c4->field_B3C == 0)
                g_game_6645c4->Hook_41F730(0, 0);
            if (is_scenario_a08 == 2)
                g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
            else
                g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Save Game Screen");
            return 1;
        }
        if (WHO5054C0->Get_4A2060() && !strcmp(WHO5054C0->Get_4A2060(), "OKDialog"))
        {
            g_panel_system_66ea48.DestroyPanel_49F960("OKDialog");
            SetCurrChild_4A1DD0(name_edit_7e8);
            return 1;
        }
        if (WHO5054C0->Get_4A2060() && !strcmp(WHO5054C0->Get_4A2060(), "YesNoDialog"))
        {
            if (!code)
            {
                g_panel_system_66ea48.DestroyPanel_49F960("YesNoDialog");
                if (!is_scenario_a08)
                {
                    if (!g_game_6645c4->Save_5B5860(name_800, field_a10 != 0))
                    {
                        MessageBoxId_4A5CE0(0x962, 0, 0x1c2, 0x64, 1);
                        return 1;
                    }
                }
                else if (is_scenario_a08 == 1)
                {
                    if (!g_game_6645c4->Save_5B59C0(name_800))
                    {
                        MessageBoxId_4A5CE0(0x963, 0, 0x1c2, 0x64, 1);
                        return 1;
                    }
                }
                else if (is_scenario_a08 == 2)
                {
                    SaveScenario_505AE0();
                    return 1;
                }
                return 1;
            }
            g_panel_system_66ea48.DestroyPanel_49F960("YesNoDialog");
            SetCurrChild_4A1DD0(name_edit_7e8);
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
#endif
#undef WHO5054C0
#undef EDIT5054C0

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x505AE0)
void TRIBE_Screen_Save_Game::SaveScenario_505AE0()
{
    g_game_6645c4->M_5B44D0(0x450, 0, -1, 0);
    RGE_Game_World* w = g_game_6645c4->world_41C;
    ((S4CGetBulk*)w->obj_6c)->M_4CE380(name_800);
    if (!g_game_6645c4->world_41C->Save_0fc(name_800)) {
        MessageBoxId_4A5CE0(0x963, 0, 0x1c2, 0x64, 1);
        return;
    }
    char* ed = (char*)g_panel_system_66ea48.FindPanel_49F630("Scenario Editor Screen");
    if (ed)
        ed[0x900] = 0;
    int mode = field_a0c;
    if (mode == 1) {
        if (!g_game_6645c4->OpenEditor_5B50D0(1)) {
            g_game_6645c4->M_41F5F0();
            return;
        }
        g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Screen");
    } else if (mode == 2) {
        new T505AE0Scr;
        g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Open", 0);
    } else if (mode == 3) {
        g_game_6645c4->M_5BA080(0, 0);
    } else {
        g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
    }
    g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Save Game Screen");
}
#endif
