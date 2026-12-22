// tribe_dialog_config.cpp: TU067 of the original link order (0x447E00-0x449290), medium confidence; name: inferred: core vt:0x61EEA0 TRIBE_Dialog_Config.
// Classes: vt:0x61EEA0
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

extern void __cdecl sub_5F90B0(void* p);

class Td448960 {
public:
    void Other_448960();
};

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
extern void* g_66451c;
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x448940)
TRIBE_Dialog_Config* TRIBE_Dialog_Config::D_448940(int flags)
{
    ((Td448960*)this)->Other_448960();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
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
#undef CTL503350
