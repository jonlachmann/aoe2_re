// tribe_dialog_menu.cpp: TU071 of the original link order (0x44BD30-0x44C790), medium confidence; name: inferred: core vt:0x61F5B8 TRIBE_Dialog_Menu.
// Classes: vt:0x61F5B8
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

class Td44c170 {
public:
    void Other_44c170();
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x44C150)
TRIBE_Dialog_Menu* TRIBE_Dialog_Menu::D_44C150(int flags)
{
    ((Td44c170*)this)->Other_44c170();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x44C170)
C_vt61F5B8_44C170::~C_vt61F5B8_44C170()
{
    for (int i = 0; i < 11; i++)
        Destroy_4A2120(&f_800[i]);
}
#endif
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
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
#undef CTL503350
