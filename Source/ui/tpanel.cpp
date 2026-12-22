// tpanel.cpp: TU121 of the original link order (0x4A00E0-0x4A2370), medium confidence; name: inferred: core vt:0x621F6C TPanel.
// Classes: vt:0x621F6C nv:0x4A2140; TPanel
// Assembled by Scripts/tu_move.py from Source/ui/C_TRIBE_Screen_Options.cpp, Source/ui/C_TribePopUpHelp.cpp, Source/ui/C_cluster_4A2140.cpp, Source/ui/C_pnl_btn.cpp, Source/ui/C_pnl_lst.cpp, Source/ui/C_pnl_pic.cpp, Source/ui/C_vt621F6C.cpp, Source/ui/free_ui.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt621F6C.cpp
#include "C_vt621F6C.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include "C_cluster_49F630.hpp"
#include "C_cluster_4A3BB0.hpp"
#include "ui/S4AGetBulk.hpp"
#include "ui/S4ASetBulk.hpp"

// 0x4A0250 — panel base deleting dtor: dtor 0x4A03B0, free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td4a03b0 {
public:
    void Other_4a03b0();
};

// 0x4A03B0 — panel base destructor body. Reinstall the 0x621F6C vtable word,
// release mouse capture (0x4A1CD0), drop the panel from the panel system
// (unlink its named node when registered, then clear the slots naming it),
// unlink and free its node in the parent chain, delete the clip region, ask
// the parent for a full redraw and free the name. No members with dtors, so
// no EH frame; the raw vtable store keeps the native layout (see 0x4A2C00).
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* h);
class C_vt621F6C_4A03B0 {
public:
    int field_00;
    ~C_vt621F6C_4A03B0();
};

// 0x4A05D0 — detach a doubly-linked node: fix the +0x58/+0x5C head/tail when
// it is either end, relink its neighbours, clear the +0x3C owner slot when it
// matches, then zero the node's own links.
#include "ui/C_vt621F6C.hpp"   // folded: T4A05D0Node, T4A1440Node

// 0x4A08C0 — mode store at +0x38 with guarded 0x61C30C/0x61C278 replays only
// when the +0x20 subtree and the +0x6C/+0x70 pair are all present.
extern int (__stdcall *g_61c30c)(int a1);
extern void (__stdcall *g_61c278)(int a1, int a2, int a3);
#include "ui/C_vt621F6C.hpp"

// 0x4A1CD0 — if the +0x68 registration is set, detach it from the manager at
// 0x66EA48 only when that manager reports this exact object, then clear it.
extern void (*g_pfn_61c320)();
#include "ui/C_TRIBE_Screen_Options.hpp"

// 0x4A1E50 — when the +0x40 subobject exists, forward through its 0x4A1EA0
// method; otherwise map the masked a1 selector to the +0xE0 value.
class T4A1EA0 {
public:
    void SetChildOrder_4A1EA0(void* a1, int a2, short a3);
};
// S4A1E50: ui/C_vt621F6C.hpp

// 0x4A2060 — panel name pointer (+0x1C).
#include "ui/C_vt621F6C_views.hpp"   // S4A2060 / T4A5C10Panels

// S4A2100: ui/C_vt621F6C.hpp

// Minimal owners of the callees reached at the end of the ctor. Both bodies are
// already matched elsewhere (0x4A2070, 0x49F650); only the mangled symbols are
// needed here so the relocatable calls resolve.
#include "ui/C_vt622060.hpp"
#include "C_cluster_49F630.hpp"

#include "ui/T45F5C0Entry.hpp"

extern int (__stdcall *cv_61C05C)(void* a1, int a2, int a3, void* a4);

// 0x4A2C00 — release the 0x622060 object: reinstall the derived vtable word,
// run the 0x4A2C70 teardown (which frees the +0x480/+0x478/+0x208.. owned
// blocks) and let the base destructor at 0x4A03B0 finish. Carries the dtor
// address in the class name so the VC6 destructor symbol is byte-comparable.
// The vtable store must be compiler-emitted (before the EH state = 0 store),
// so under VC6 the dtor uses a local vptr-carrying base (B4A2C00, dtor =
// 0x4A03B0) with the guest layout; natively the raw-store form is kept.
#ifndef MATCHED_NATIVE
class B4A2C00 {
public:
    virtual void vslot_00(int a1);
    ~B4A2C00();                    // 0x4A03B0
    char pad_04[0x58 - 4];
    void* first_child_58;       // +0x58 child chain head (TPanel)
};
class C_vt622060_4A2C00 : public B4A2C00 {
public:
    virtual void vslot_00(int a1);
    ~C_vt622060_4A2C00();
};
#else
class C_vt622060_4A2C00 : public C_vt621F6C_4A00E0 {
public:
    ~C_vt622060_4A2C00();
};
#endif

#include "gfx/TDrawArea.hpp"

typedef int (__cdecl *Sprintf3_4A2D50)(char* dst, const char* fmt, int a1);

// 0x4A2F30 — thiscall forwarder to 0x4A0C10.
#include "ui/S4A0C10.hpp"   // T4A0C10

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))

// 0x4A3710 — record the two selector bytes and publish a counter from the
// 0x61C040 allocator after notifying slot +0x10.
extern int (__stdcall *g_61C040)(int a1);

// 0x4A39F0 — set the +0x354 name from a1 (strcpy intrinsic) and the +0x458
// value from a2; a null name clears the first byte only.
#pragma intrinsic(strcpy)

// T4A5C10: ui/C_vt621F6C.hpp

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
// Helpers for 0x4A5C10; the palette/mixer subobjects are reached through the
// object at +0x20 and the g_game_6645c4 app fields at +0x1E8/+0x34.
#include "ui/C_TribePopUpHelp.hpp"
#include "gfx/C_cluster_45F5C0.hpp"
// The panel system 0x66EA48 (ui/C_cluster_49F630.hpp) as 0x4A5C10 calls it:
// 0x49FE60/0x49FE90 are void there, but 0x4A5C10 returns whatever they leave
// in EAX, so this TU uses the int-returning view T4A5C10Panels
// (ui/C_vt621F6C_views.hpp; native forwarding aliases in host/matched_pe_aliases.cpp).

// Callees of 0x4A6290: the 0x6645C4 app (cursor set 0x41FA40, 0x41FAA0) and
// its +0x1E8 object (0x48A850 stores the +0x488 cursor id).
#include "app/C_vt61DF78.hpp"   // basegame object (0x6645C4)

// pnl_txt setter view (bodies 0x4BBA00..0x4BBAC0 in ui/C_pnl_txt.cpp), kept
// here for 0x4A66F0.
#include "ui/C_pnl_txt.hpp"

// 0x4A6730 — slot +0x154: create the 0x27C-byte TRIBE screen (TRIBE_Panel_Timeline)
// on `parent`'s draw area with four colour records from the game object
// (index 13 when negative), then enter it through 0x5B0530. A failed
// allocation/setup flags this panel's +0xDC.
#include "sim/C_vt62C064.hpp"
#include "gfx/C_cluster_45DF20.hpp"

#undef RGB_4A23E0
#pragma intrinsic(strcpy)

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

extern void __cdecl Free_5F90B0(void* p);
extern void* __cdecl sub_5F8F80(int size);

extern void (__stdcall *g_61C06C)(void* a1, int a2);
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);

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

class T4A0C90Surface {
public:
    void Present_45EF10(int* rect);
};
extern "C" __declspec(dllimport) int __stdcall ValidateRect(void* hwnd, int* rect);

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x4A0460 — seven-argument init: store the +0x40 subobject pointer, conditionally
// seed the +0xA0..+0xBC block only when +0x34 is clear, set +0x20 and dispatch
// slot +0x50 with the +0x20 subobject's (field_18, field_1C) pair (or zeros),
// notify slot +0x04 with a7, clear +0x68, and lazily allocate the +0x54
// 0xC-byte node through 0x5F8FF0(1,0xC); on success set node->this/0/0 and run
// the +0x40 object's 0x4A0530(node,0,0) when +0x40 is set. Returns 1, or 0 when
// the node allocation fails.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
#include "ui/C_cluster_49F630.hpp"
// 0x48F970 (return +0x04) is COMDAT-folded; not a RGE_Action_Object view here.
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int vk);
// 0x4A1C10 is called as a thiscall member here (ecx = this, unused by it).
struct TSplit { int Split_4A1C10(int flags, int packed, int* pt, int* ctrl, int* shift); };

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

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) void* __stdcall SetCapture(void* hwnd);
extern "C" int __cdecl abs(int v);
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

// ---- from Source/ui/C_pnl_btn.cpp
#include "C_pnl_btn.hpp"
#include "C_vt621F6C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_47DA00.hpp"

extern void (__stdcall *g_61C2F4)(int a1, int a2, int a3, int a4);
extern short (__stdcall *g_61C2C0)(int a1);
#include "ui/T4A03B0.hpp"

#include "types/ui/C_cluster_4B2C20.h"

#include "ui/C_vt622838.hpp"

// 0x4AF2E0 — ten-argument initialiser: dispatch the seven-argument base setup
// 0x4A0460, store the +0x150/+0x14C pair from a9/a7, run 0x4AF860 with a8, and
// fill nine entries through 0x4AF4B0 with a10 and zero.
#include "ui/C_pnl_btn_views.hpp"   // S4AF4B0 / S4AF3E0 / S4AF3A0 / S4AF2E0 / S4AF7D0

// sub_4AF7D0 (VA 0x4AF7D0) - member: stores three args at +0x1f4/+0x1f44/+0x1f48 then calls
// virtual slot 0x20 with 1.

// Callees of pnl_btn::draw. The draw-area methods are matched in
// Source/gfx/draw_area.cpp (Lock/Unlock/FrameRect/HLine/VLine) and
// Source/ui/C_pnl_txt.cpp (GetDC/ReleaseDC); the bevel colours are pushed as
// bytes, so the colour parameters here are unsigned char.

extern void (__stdcall *cv_61c06c)(int a1, int a2);
extern int (__stdcall *cv_61C038)(void* a1, int a2);
extern void (__stdcall *cv_61C074)(int a1, int a2);
extern void (__stdcall *cv_61C07C)(int a1, int a2);
extern void (__stdcall *cv_61C078)(int hdc, int x, int y, char* text, int len);
extern void (__stdcall *cv_61C080)(int hdc, char* text, int len, int* size);

#include <string.h>

// 0x4AF760 — build two 0x100-byte strings through 0x4A2140 for a2/a3, then hand
// them with a1 to 0x4AF620.
#include "types/ui/C_cluster_4A2140.h"

// 0x4AFAC0 — pnl_btn::draw (slot 12). Clear +0x38 and return when the +0x20
// draw area, +0x70/+0x6C gates are clear or mode +0x14C is 1. Otherwise draw
// the background (mode 5: fill +0x24 with +0xF3; else ask the parent), run
// slot 10, blit the per-state shape (modes 2,4,6,7,8,9,10), draw the one/two
// text lines with optional shadow (modes 3,4,5,10), then the bevel (modes
// 3,4,5,6,9,10; sunken when exactly one of +0x1A0/+0x204 is set) and slot 11.
// WIP (2208/2209 bytes, ~280 diff lines, all register allocation): the split
// early-out (two `field_38 = 0` exits) is what makes VC6 keep 0 in ebp.
// Remaining: (1) the original keeps that zero in ebp through the line-1 text
// null checks; ours hands ebp to cx, so cx is held in a register instead of being
// reloaded from [esp+0x1C]. (2) For line 2 the original keeps x/y in edi/ebp and
// text in [esp+0x10]; ours puts text2 in ebp, which also changes how the colour
// arms tail-merge. (3) The not-sunken case-1 VLine/HLine load f14/f18 before
// f0c/f10 (operand order). Batch 12: `cx = f1ec; if (cx == -1) cx = f14/2`
// instead of the ternaries is worse (292 vs 282 diff lines).
// logic-check 2026-12-16: imm -1 = codegen, fixed: the original inlines strlen (`or ecx,-1; repne scasb`); the `#pragma function(strlen)` after 0x4AF620 made ours call _strlen. Local `#pragma intrinsic(strlen)`: 254 -> 103
#pragma intrinsic(strlen)

#include "sim/C_cluster_520720.hpp"   // the +0x154 sound

#pragma intrinsic(strlen)

// ---- from Source/ui/C_TribePopUpHelp.cpp
#include "C_TribePopUpHelp.hpp"
#include "matched_mem.h"
#include "ui/C_pnl_txt.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int (__stdcall *g_61C2A0)(int a1);

// 0x4A0C10 — release the +0x20 subtree's +0x38 buffer through its +0x8C size,
// append the +0x24 node, then optionally replay it with the +0xF3 byte.
extern void (__stdcall *g_61c06c)(int a1, int a2);
class T4A0C20 {
public:
    void SetClipRect_460660(void* a1);
    void Fill_460180(void* a1, int a2);
};
#include "ui/S4A0C10.hpp"   // S4A0C10 / T4A0C10

// 0x45A670 — setup: panel base setup (0x4A0460), no border, then new the
// text panel inside a (28, 13) margin (8 px on the right, 13 at the bottom;
// the full size when too small) with fonts 10/0x11/0x12/0x13.
#ifndef MATCHED_NATIVE
#include "gfx/S45SetBulk.hpp"
#endif

// 0x45A820 — panel_ez-style creator: new a popup (0x19C, ctor 0x45A510) into
// *out, read string 0x65 (atoi, result unused), take the font record (font,
// else 10) and its line height (GetTextMetrics: height + external leading,
// at least 1), set it up (0x45A670) with the font, the icon geometry
// (64x64, 36x36, 14, 3) and a8..a11. Failure sets this +0xDC and returns 0.
// Note: the original calls it with ecx = the (still empty) out slot.
// The first branch's `ext + h` add: C2 orders a commutative add by symbol id
// (larger first); a named h defined before ext makes ext the first operand
// (`add eax,edx` into ext), which also lines up every later scratch register.

// 0x45AB50 — slot +0x1C: lay out the panel, then place the text panel
// inside the border (x = border + 25, y = border + 10, or 0 when too small).
// WIP: register roles only (orig border in eax, y base in ebx kept for the
// final lea; ours edx/eax). ralog: yb (prio 46) is coloured before y (prio 28)
// and takes eax; the original needs y first (edx) so yb lands in ebx. Tried
// 9 local/expression forms and permute.py --climb 10: no change.
// W5-02: h-(b+10)*2 / 2*(..) / -yb-yb CSE forms, th local, h -= yb*2, a lim
// local, compare on yb: same 22-line miss (orig `lea esi,[ebx+ebx]` keeps yb).
// W8-7: y-first copy, `h-b-10 < y`, compare on yb: 19..20.
// W9-9: inline helpers (y as copied param, clamp in helper, whole body in
// helper), ternary arg: 19..59, never better. Recommend park.
// Parked 2026-12-16: 19 diff, yb(prio46)->eax before y(prio28) need y first; 9 local/expr forms + permute climb 10 tried.

// 0x45ABD0 — lay out up to four help icons (rows of 64 px cells) above the
// text, store them as hot spots, then place the text panel; no icons ->
// plain slot +0x1C layout.

// 0x45AFE0 — TribePopUpHelp::draw (slot +0x30): the panel base draw, then
// for each hot spot holding a tree item: its "technode" frame (state and
// colour steps like 0x459090) and its icon (picture +0x150/+0x154/+0x158 by
// kind 1/3/4, offset +0x170/+0x174) when it fits inside the border, then
// (DC pass) its two label lines in white, and finally the border (0x45B330).
// Matched (W9-9): every colour case written out (raises step's ref count so
// its frame slot sorts first, which also fixed the 0/1 constant registers),
// and a `DrawSpot& sp` reference in the DC loop (moves the y-address temp id
// so ty sorts before sp.y in both text-y sums).
#ifndef MATCHED_NATIVE
#include <string.h>
#endif

// 0x45B520 — forward a1 to the +0x188 panel's 0x4BD7A0 (list-panel view).
#include "ui/Tc4BD7A0.hpp"

// ---- from Source/ui/C_pnl_pic.cpp
#include "C_pnl_pic.hpp"

extern int (__stdcall *g_61C3C8)();   // timeGetTime

#include "ui/T4A5920Ctl.hpp"

// 0x4B83D0 — release the owned +0x210/+0x214 objects when the +0x208 gate is
// set, then clear all three.
#include "ui/C_cluster_4A9AE0.hpp"   // the 0x24-byte bitmap object at +0x210
#include "ui/S4A9F20.hpp"

// 0x4A9F30 — blit the whole bitmap to dst at (x, y) through the software
// blitters: 0x445AC0 when the +0x0C detail record exists, else 0x445850.
#include "gfx/TDrawArea.hpp"

// 0x4B7FF0 — pnl_pic destructor: reinstall the 0x622D6C vtable, release the
// owned picture objects (0x4B83D0) and let the panel-base destructor 0x4A03B0
// finish. Like 0x4A2C00 the vtable store must be compiler-emitted (before the
// EH state = 0 store), so under VC6 the dtor uses a local vptr-carrying base
// (B4B7FF0, dtor = 0x4A03B0); natively the raw-store form is kept.
#ifndef MATCHED_NATIVE
class B4B7FF0 {
public:
    virtual void vslot_00(int a1);
    ~B4B7FF0();                    // 0x4A03B0
};
class C_pnl_pic_4B7FF0 : public B4B7FF0 {
public:
    virtual void vslot_00(int a1);
    ~C_pnl_pic_4B7FF0();
};
#else
#include "ui/T4A03B0.hpp"
class C_pnl_pic_4B7FF0 {
public:
    ~C_pnl_pic_4B7FF0();
};
#endif

// ---- from Source/ui/C_pnl_lst.cpp
#include "C_pnl_lst.hpp"
#include "ui/C_pnl_txt.hpp"
#include "C_cluster_4BAE20.hpp"
#include "C_cluster_4AF360.hpp"
#include "ui/C_cluster_49F630.hpp"

// TDropDownPanel — the 0x622744 panel object whose rows are rewritten by the
// 0x4F4Dxx loader. It shares the row geometry offsets with TListPanel but keeps
// a different +0x100/+0x168 layout (pointer and dword).
#include "ui/C_pnl_txt.hpp"
#include "ui/C_cluster_4B8B20.hpp"
#include "ui/S4BD5A0.hpp"
#include "ui/S4BD5E0.hpp"
// TDropDownPanel authoritative class lives in ui/C_vt6258F8.hpp now: its row
// bodies here use the class's fields and matched method signatures.
#include "ui/C_vt6258F8.hpp"
#include "ui/C_pnl_scbr.hpp"

extern char g_662be0[];

#include "ui/C_cluster_4BD5A0.hpp"

#include "ui/S4BD400.hpp"   // S4BD400 / Tc4BD400

// S4BSetBulk: ui/C_pnl_lst.hpp

// S4BGetBulk: ui/C_pnl_lst.hpp

// S4BCE50: ui/C_pnl_lst.hpp

#include "ui/C_pnl_lst.hpp"

// 0x51E7F0's 0x1C entry object: the ctor (0x51E7F0) takes (char*, int), the
// accessor (matched 0x51EB90) fills four outputs from the +0x10 entry array at
// index 0, and the destructor (matched 0x51EAE0) releases the +0x0C/+0x08
// buffers.
#include "ui/T51E7F0Entry.hpp"

#include "ui/C_cluster_4B8B20.hpp"

#undef S16
#undef I32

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
    virtual __int16 Vt_49(TListPanel* from, int a2, int row, int a4);  // +0xC4
};

// 0x4B60B0 — move the selected row (+0x104) by the low byte of a1: 1 = set to
// a2 (clamped to 0..+0xFC-1, scrolling the +0x100/+0x102 window into view),
// 2/3 = next/previous row, 4/5 = page down/up, 6/7 = home/end. The scroll
// itself goes through 0x4BBF20 with the same codes; then slot +0x20(1) and,
// when the row changed and is valid, the +0x40 owner's slot +0xC4, whose eax is
// returned on that path; otherwise the new row (`ret 0xc`). Matched with the
// 4/5 store duplicated in both arms and +0x40 read in the condition, not hoisted.
#define Owner40() (((T4B60B0Owner *)this->parent_40))
#undef Owner40

#include "ui/Tc4BD7A0.hpp"

// sub_4BD400 (VA 0x4BD400) - member: index of the +0xf8 list node whose +8
// dword equals the arg (following +0x24), or -1.

#undef Owner40

// ---- from Source/ui/free_ui.cpp
// free_ui — ui-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "ui/C_vt622060.hpp"   // panel base TPanel + panel_ez TEasy_Panel
#include "ui/C_pnl_lst.hpp"
#include "ui/S4ACB60.hpp"      // authoritative player owner-link view (4ACB60)
#include "ui/S497D80.hpp"      // authoritative 0xC helper record (497D80/497D90)
#include "ui/Obs_496480.hpp"   // authoritative obstacle-polygon class

// 0x4927D0 — fill the 24-float 0x653290 view/screen scale table from the
// three 0x621DDC scale floats (x, y, z), some entries negated. Called once by
// the matched 0x4927C0 forwarder. Each entry reads the source directly (no
// locals) so VC6 interleaves the integer copies with the fchs/fst chain.
extern float g_621ddc[3];   // view scale x, y, z
extern float g_653290[24];  // derived scale table

// 0x49F240 — obstruction manager (RGE_Object_Manager): clear +0x68 counter
// [index] (gfx/C_vt620A64.cpp calls it on g_object_manager_66db74).
#include "ui/C_cluster_49B030.hpp"

// Batch 20: verified leaf helpers written manually as class methods.
// Direct translations of Source/autopilot/auto_*.c with `self[N]` replaced by
// declared fields at the same byte offsets; arithmetic order preserved.

// 0x4A9630 — line-length helper: sort the two coordinate pairs, derive the
// smaller and larger leg, then table[smaller & 0xff] + (larger-small)*16.
// The original is an inline-asm block (it saves ebx/ecx/edx itself and swaps
// with xchg); the native build keeps the C equivalent.
extern int g_66f64c[];

// 0x4A9F20 — round a byte field up to a multiple of four.
#include "ui/S4A9F20.hpp"

#include "ui/S488310.hpp"

#include "ui/C_cluster_49F630.hpp"

#include "ui/S4ACC84.hpp"
#include "ui/C_pnl_btn.hpp"

#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4 (was carried by the RMS section)
#endif

// Tail-jump forwarders (address order), unclassed ui-region starts.

#include "ui/T49AD80List.hpp"

// 0x49AEB0 — 0x49AC80 over this list's entries (unit pointers).
#include "ui/C_cluster_49A240.hpp"   // TCollectMaster

// 0x48F980 (tail-call forwarder to 0x48F990) is RGE_Action_Object::Follow_48F980
// in app/C_vt61CE24.cpp.

// 0x497D90 — call the helper on the nonzero field at +0.
// 0x4B27DF is not a function: the catalog entry is the `if (f8) f8->V53(0,0)`
// tail of the matched 0x4B27C0 (C_pnl_lst.cpp), so it has no entry here.

#include "ui/S498DC0.hpp"

// 0x4A2120 — destroy the object a slot pointer holds: call its vtable slot 0
// with the delete flag, then clear the slot. Used on every +0x800-series
// child pointer in the view/screen objects.
class T4A2120Obj {
public:
    virtual void Vt_00(int a1);
};

// 0x49F730 / 0x49F960 (TPanelSystem) live in ui/C_cluster_49F630.cpp.

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x473BF0 — tear down the singleton at 0x66DB6C: when it is present, hand it
// to the stdcall destructor through the import slot at 0x61C168 and clear the
// global so a second call is a no-op.
extern void (__stdcall *g_61c168)(void* a1);
extern int g_66db6c;

#include "sim/C_cluster_520CE0.hpp"

#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_pic.hpp"

// 0x4D6D40 / 0x4D6E50 — the incremental form of the timed palette fade
// 0x422FF0: 0x4D6D40 latches the arguments in globals and snapshots the start
// palette, 0x4D6E50 blends one frame (returns 1 once it clamped to 100 / 0).
#include "game/PalEntry422FF0.hpp"
#ifndef MATCHED_NATIVE
class S4D6D40Area {
public:
    void CopyPalette_461C70(PaletteEntry* dest);
    void SetPalette_461CA0(PaletteEntry* pal);
};
extern PaletteEntry g_740260[256];  // start palette
extern PaletteEntry g_73fe60[256];  // blended palette
extern char g_740660;                 // fade in
extern int g_740664;                  // target colour
extern float g_73fe58;                // duration (s)
extern int g_73fe4c;                  // kept entry 1
extern int g_73fe48;                  // kept entry 2
extern S4D6D40Area* g_740668;         // draw area
extern int g_73fe5c;                  // start time
extern float g_73fe54;                // duration squared
extern int g_73fe50;                  // percent

#endif

// ---- from Source/ui/C_cluster_4A2140.cpp
// C_cluster_4A2140 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"

extern "C" int __stdcall Hook_4A2140(int a1, void* a2, int a3);   // unresolved callee at 0x4A2140
extern int g_664510;
extern "C" int __stdcall Hook_473AE0(int a1, int a2, char* a3, int a4);   // unresolved callee at 0x473AE0

// 0x4A00E0 — one-argument constructor of the 0x621F6C base object. Same
// zero-init sequence and defaults as the default ctor, but also clears +0x84,
// installs the vtable at +0, calls M_4A2070(a1) on this object, sets
// +0xE8/+0xEC = -1 and +0xF7 = 0, then, when the +0x1C name pointer is
// non-empty, inserts this object into the 0x66EA48 list through 0x49F650.
MATCH_FUNC(0x4A00E0)
C_vt621F6C_4A00E0::C_vt621F6C_4A00E0(char* a1)
{
    prev_panel_04 = 0;
    prev_modal_08 = 0;
    x_0c = 0;
    y_10 = 0;
    width_14 = 0;
    height_18 = 0;
    name_1c = 0;
    render_area_20 = 0;
    position_mode_34 = 0;
    need_redraw_38 = 2;
    curr_child_3c = 0;
    parent_40 = 0;
    left_border_44 = 0;
    top_border_48 = 0;
    right_border_4c = 0;
    bottom_border_50 = 0;
    node_54 = 0;
    first_child_58 = 0;
    last_child_5c = 0;
    tab_prev_60 = 0;
    tab_next_64 = 0;
    mouse_captured_68 = 0;
    active_6c = 1;
    visible_70 = 0;
    tab_stop_74 = 0;
    have_focus_78 = 0;
    overlap_children_7c = 1;
    handle_mouse_80 = 1;
    just_drawn_84 = 0;
    field_88 = 1;
    clip_rgn_8c = 0;
    field_a0 = 0;
    field_a4 = 0;
    field_a8 = 0;
    field_ac = 0;
    field_b0 = 0;
    field_b4 = 0;
    field_b8 = 0;
    field_bc = 0;
    hold_interval_c0 = 0xfa;
    move_tolerance_c4 = 0;
    down_x_c8 = 0;
    down_y_cc = 0;
    down_ctrl_d0 = 0;
    down_shift_d4 = 0;
    down_time_d8 = 0;
    error_dc = 0;
    z_order_e0 = 0;
    field_e4 = 0;
    mouse_action_f0 = 0;
    down_button_f1 = 0;
    panel_type_f2 = 0;
    color_f3 = 0;
    fill_bg_f4 = 0;
    clip_to_parent_f5 = 0;
    draw_rect2_f6 = 0;
    field_00 = 0x621f6c;
    rect_l_90 = 0;
    rect_t_94 = 0;
    rect_r_98 = 0;
    rect_b_9c = 0;
    ((TPanel*)this)->SetName_4A2070(a1);
    help_string_e8 = -1;
    help_page_ec = -1;
    need_restore_f7 = 0;
    if (name_1c != 0 && *(char*)name_1c != 0)
        ((TPanelSystem*)0x66ea48)->AddPanel_49F650((T49F650Key*)this, 0, 0);
}

MATCH_FUNC(0x4A0250)
TPanel* TPanel::D_4A0250(int flags)
{
    ((Td4a03b0*)this)->Other_4a03b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4A0270 — default constructor of the 0x621F6C base object. Zero every
// scalar in the binary store order, set +0x38 = 2, +0x6C/+0x7C/+0x80/+0x88 = 1,
// +0xC0 = 0xFA, install the vtable word 0x621F6C at +0, then set
// +0xE8/+0xEC = -1 and return this. The +0x90..+0x9C block and the +0xF0..+0xF6
// bytes are stored out of numeric order (as observed).
MATCH_FUNC(0x4A0270)
C_vt621F6C_4A0270::C_vt621F6C_4A0270()
{
    prev_panel_04 = 0;
    prev_modal_08 = 0;
    x_0c = 0;
    y_10 = 0;
    width_14 = 0;
    height_18 = 0;
    name_1c = 0;
    render_area_20 = 0;
    position_mode_34 = 0;
    need_redraw_38 = 2;
    curr_child_3c = 0;
    parent_40 = 0;
    left_border_44 = 0;
    top_border_48 = 0;
    right_border_4c = 0;
    bottom_border_50 = 0;
    node_54 = 0;
    first_child_58 = 0;
    last_child_5c = 0;
    tab_prev_60 = 0;
    tab_next_64 = 0;
    mouse_captured_68 = 0;
    active_6c = 1;
    visible_70 = 0;
    tab_stop_74 = 0;
    have_focus_78 = 0;
    overlap_children_7c = 1;
    handle_mouse_80 = 1;
    field_88 = 1;
    clip_rgn_8c = 0;
    field_a0 = 0;
    field_a4 = 0;
    field_a8 = 0;
    field_ac = 0;
    field_b0 = 0;
    field_b4 = 0;
    field_b8 = 0;
    field_bc = 0;
    move_tolerance_c4 = 0;
    down_x_c8 = 0;
    down_y_cc = 0;
    down_ctrl_d0 = 0;
    down_shift_d4 = 0;
    down_time_d8 = 0;
    error_dc = 0;
    z_order_e0 = 0;
    field_e4 = 0;
    mouse_action_f0 = 0;
    down_button_f1 = 0;
    panel_type_f2 = 0;
    color_f3 = 0;
    fill_bg_f4 = 0;
    clip_to_parent_f5 = 0;
    draw_rect2_f6 = 0;
    rect_l_90 = 0;
    rect_t_94 = 0;
    rect_r_98 = 0;
    rect_b_9c = 0;
    hold_interval_c0 = 0xfa;
    field_00 = 0x621f6c;
    help_string_e8 = -1;
    help_page_ec = -1;
}

MATCH_FUNC(0x4A03B0)
C_vt621F6C_4A03B0::~C_vt621F6C_4A03B0()
{
    TPanel* p = (TPanel*)this;
    field_00 = 0x621f6c;
    p->Hook_4A1CD0();
    if (p->name_1c != 0 && g_panel_system_66ea48.HasPanel_49F9C0((T49F650Key*)p) != 0)
        g_panel_system_66ea48.UnlinkPanel_49F6E0((const char*)p->Get_4A2060());
    g_panel_system_66ea48.ForgetPanel_49F730((int)p);
    if (p->node_54 != 0) {
        if (p->parent_40 != 0) {
            p->parent_40->Unlink_4A05D0(p->node_54);
            p->parent_40 = 0;
        }
        sub_5F90B0(p->node_54);
        p->node_54 = 0;
    }
    p->first_child_58 = 0;
    if (p->clip_rgn_8c != 0) {
        DeleteObject((void*)p->clip_rgn_8c);
        p->clip_rgn_8c = 0;
    }
    if (p->parent_40 != 0)
        p->parent_40->SetRedraw_20(2);
    if (p->name_1c != 0)
        sub_5F90B0(p->name_1c);
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

// 0x4A0530 — link a node: append at the +0x5C tail when no anchor, otherwise
// insert after/before the anchor by the mode, then fix head/tail when the new
// node is either end.
MATCH_FUNC(0x4A0530)
void TPanel::M_4A0530(T4A2280Node* a1, T4A2280Node* a2, int a3)
{
    if (a2 == 0)
    {
        if ((first_child_58) == 0)
        {
            a1->field_4 = 0;
            a1->field_8 = 0;
        }
        else
        {
            T4A2280Node* node = (first_child_58);
            while (node->field_8)
                node = node->field_8;
            node->field_8 = a1;
            a1->field_4 = node;
            a1->field_8 = 0;
        }
    }
    else if (a3 != 0)
    {
        a1->field_4 = a2;
        a1->field_8 = a2->field_8;
        a2->field_8 = a1;
        if (a1->field_8)
            a1->field_8->field_4 = a1;
    }
    else
    {
        a1->field_4 = a2->field_4;
        a1->field_8 = a2;
        a2->field_4 = a1;
        if (a1->field_4)
            a1->field_4->field_8 = a1;
    }
    if (a1->field_4 == 0)
        (first_child_58) = a1;
    if (a1->field_8 == 0)
        (last_child_5c) = a1;
}

MATCH_FUNC(0x4A05D0)
void TPanel::M_4A05D0(T4A2280Node* node)
{
    if (node == (first_child_58))
        (first_child_58) = node->field_8;
    if (node == (last_child_5c))
        (last_child_5c) = node->field_4;
    if (node->field_4)
        node->field_4->field_8 = node->field_8;
    if (node->field_8)
        node->field_8->field_4 = node->field_4;
    node->field_4 = 0;
    node->field_8 = 0;
    if (curr_child_3c == node->field_0)
        curr_child_3c = 0;
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

MATCH_FUNC(0x4A0750)
void TPanel::slot02_4A0750(TRect r)
{
    this->SetPosSize_0C(r.left, r.top, r.right - r.left + 1, r.bottom - r.top + 1);
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x4A0780)
void TPanel::M_4A0780(unsigned char v)
{
    color_f3 = v;
    if (active_6c)
        SetRedraw_20(2);
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x4A0890)
void TPanel::M_4A0890(int a1, int a2, int a3, int a4)
{
    SetPositioning_18(0, a1, a2, 0, 0, a3, a3, a4, a4, 0, 0, 0, 0);
}
#undef CTL503350

MATCH_FUNC(0x4A08C0)
void TPanel::Hook_4A08C0(int a1)
{
    if (a1 == 1 && need_redraw_38 == 2)
        return;
    need_redraw_38 = a1;
    if (a1 == 0)
        return;
    if (render_area_20 == 0)
        return;
    if (visible_70 == 0)
        return;
    if (active_6c == 0)
        return;
    int* p = (int*)render_area_20;
    if (g_61c30c(*(int*)((char*)p + 4)) == 0)
        return;
    g_61c278(((int)render_area_20->Wnd_4), (int)((char*)this + 0x24), 0);
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

// 0x4A0A50 — panel base slot 12 (draw): clear the redraw state, then, when the
// panel has a draw area and is visible and active, erase its rect: through
// the parent's background slot (+0x3C with +0xF6 set, else +0x34) unless
// +0xF4 is set or there is no parent, else by filling it with colour +0xF3.
MATCH_FUNC(0x4A0A50)
void TPanel::Draw_4A0A50()
{
    need_redraw_38 = 0;
    if (render_area_20 == 0 || visible_70 == 0 || active_6c == 0)
        return;
    if (fill_bg_f4 == 0 && parent_40 != 0) {
        if (draw_rect2_f6 != 0)
            parent_40->DrawBackground_3C(clip_rect_24);
        else
            parent_40->DrawBackground_34(clip_rect_24);
        return;
    }
    render_area_20->Fill_460180(clip_rect_24, color_f3);
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x4A0BB0)
void TPanel::M_4A0BB0(int* rect)
{
    draw_rect2_f6 = 1;
    DrawBackground_34(rect);
    draw_rect2_f6 = 0;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A0BE0 — slot +0x40: the +0x38 offset draw with +0xF6 set.
MATCH_FUNC(0x4A0BE0)
void TPanel::M_4A0BE0(int dx, int dy, int* rect)
{
    draw_rect2_f6 = 1;
    DrawOffset_38(dx, dy, rect);
    draw_rect2_f6 = 0;
}
#undef CTL503350

MATCH_FUNC(0x4A0C10)
void S4A0C10::M_4A0C10(int a1)
{
    int* p = (int*)field_20;
    int v = *(int*)((char*)p + 0x38);
    if (v)
        g_61c06c(v, field_8c);
    ((T4A0C20*)field_20)->SetClipRect_460660(node_24);
    if (a1)
        ((T4A0C20*)field_20)->Fill_460180(node_24, field_f3);
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

// 0x4A1160 — advance the +0xF0 state machine when the +0x6C subobject and
// one-shot state are present, dispatching by the +0xF1 mode, then scan the
// +0x5C chain for the first object whose slot +0x4C reports success.
MATCH_FUNC(0x4A1160)
int TPanel::M_4A1160()
{
    if (active_6c != 0 && mouse_action_f0 == 1)
    {
        int t = g_61C3C8();
        if ((t - down_time_d8) >= hold_interval_c0)
        {
            mouse_action_f0 = 2;
            if (down_button_f1 == 1)
                slot_38(down_x_c8, down_y_cc, down_ctrl_d0, down_shift_d4);
            else
                slot_43(down_x_c8, down_y_cc, down_ctrl_d0, down_shift_d4);
        }
    }
    for (T4A2280Node* n = last_child_5c; n; n = n->field_4)
    {
        int r = n->field_0->slot_19();
        if (r != 0)
            return r;
    }
    return 0;
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

// 0x4A1440 — reject when any of the +0x20/+0x70/+0x6C gates, the 0x6645C4 +0x30
// gate or the +0x20 object's +0x04 word is missing; then when +0x38 is set,
// walk the +0x58 chain dispatching slot +0x20, invoke the +0x40 object's
// +0x24 three-argument slot when its +0x7C gate is set, call own slot +0x30,
// clear +0x38 and mark +0x84 = 1; finally walk the chain again dispatching
// slot +0x54 and clear +0x84. Returns 0.
MATCH_FUNC(0x4A1440)
int TribePopUpHelp::M_4A1440()
{
    if (render_area_20 == 0 || visible_70 == 0 || active_6c == 0)
        return 0;
    if (*(int*)(((char*)ADDR(g_game_6645c4)) + 0x30) == 0)
        return 0;
    if (g_61C2A0(((T4A1440Field20*)render_area_20)->field_4) != 0)
        return 0;
    if (need_redraw_38 != 0)
    {
        for (T4A2280Node* n = first_child_58; n; n = n->field_8)
            n->field_0->SetRedraw_20(need_redraw_38);
        if (((int)parent_40) != 0 && parent_40->overlap_children_7c != 0)
            parent_40->RedrawOverlaps_24((TPanel*)((int)this), (TPanel*)((int)this), need_redraw_38);
        this->Draw_30();
        need_redraw_38 = 0;
        just_drawn_84 = 1;
    }
    for (T4A2280Node* n = first_child_58; n; n = n->field_8)
        n->field_0->slot_21();
    just_drawn_84 = 0;
    return 0;
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

// 0x4A1AF0 — slot +0x7C double click: active panels without capture test the
// point and offer it to the children (tail first); then, when mouse input is
// enabled, button 1/2 go to slots +0xA4/+0xB8 and anything unhandled falls
// back to the +0x70 mouse-down slot.
MATCH_FUNC(0x4A1AF0)
int TPanel::DblClick_4A1AF0(char button, int x, int y, int ctrl, int shift)
{
    if (active_6c == 0)
        return 0;
    if (field_88 == 0)
        return 0;
    if (mouse_captured_68 == 0) {
        if (Contains_CC(x, y) == 0)
            return 0;
        for (T4A2280Node* n = last_child_5c; n != 0; n = n->field_4) {
            int r = n->field_0->DblClick_7C(button, x, y, ctrl, shift);
            if (r != 0)
                return r;
        }
    }
    if (handle_mouse_80 == 0)
        return 0;
    int r = 0;
    if (button == 1)
        r = LeftDblClick_A4(x, y, ctrl, shift);
    else if (button == 2)
        r = RightDblClick_B8(x, y, ctrl, shift);
    if (r != 0)
        return r;
    return MouseDown_70(button, x, y, ctrl, shift);
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
// 0x4A1BE0 — forward four arguments to the +0x40 parent's slot +0xC4.
MATCH_FUNC(0x4A1BE0)
int TPanel::Forward_4A1BE0(TPanel* who, int code, int id1, int id2)
{
    if (parent_40)
        return parent_40->Notify_C4(who, code, id1, id2);
    return 0;
}
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

MATCH_FUNC(0x4A1CD0)
void TPanel::Hook_4A1CD0()
{
    if (mouse_captured_68 != 0)
    {
        if (((TPanelSystem*)0x66ea48)->GetCapturePanel_48F970() == (int)this)
        {
            ((TPanelSystem*)0x66ea48)->SetCapturePanel_5BE8D0(0);
            g_pfn_61c320();
        }
        mouse_captured_68 = 0;
    }
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
// 0x4A1D10 — active (+0x6C) and the point lies inside the +0x24 rect.
MATCH_FUNC(0x4A1D10)
int TPanel::Contains_4A1D10(int x, int y)
{
    if (active_6c && x >= clip_rect_24[0] && x <= clip_rect_24[2]
        && y >= clip_rect_24[1] && y <= clip_rect_24[3])
        return 1;
    return 0;
}
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(strcmp)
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
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4A1D80 — clamp (*x, *y) strictly inside the panel rect (+0x24..+0x30);
// 1 when either moved.
MATCH_FUNC(0x4A1D80)
int TPanel::Clamp_4A1D80(int* x, int* y)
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
#pragma intrinsic(strcmp)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

MATCH_FUNC(0x4A1E20)
void TribePopUpHelp::SetFocus_4A1E20(int v)
{
    if (v == have_focus_78)
        return;
    have_focus_78 = v;
    SetRedraw_20(1);
    if (curr_child_3c) {
        T4A1E20Sub* sub = ((T4A1E20Sub*)curr_child_3c);
        sub->Vat_d0(have_focus_78);
    }
}

MATCH_FUNC(0x4A1E50)
void S4A1E50::M_4A1E50(int a1, short a2)
{
    if (parent_40)
    {
        ((T4A1EA0*)parent_40)->SetChildOrder_4A1EA0(this, a1, a2);
        return;
    }
    int sel = a1 & 0xff;
    switch (sel)
    {
    case 0:
        z_order_e0 = a2;
        break;
    case 1:
        z_order_e0 = 0;
        break;
    case 2:
        z_order_e0 = 0;
        break;
    }
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#pragma function(strlen)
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x4A2040)
void TPanel::SetTabLinks_4A2040(int a, int b)
{
    tab_prev_60 = a;
    tab_next_64 = b;
    tab_stop_74 = 1;
}
#undef CTL503350

MATCH_FUNC(0x4A2060)
int TPanel::Get_4A2060()
{
    return ((int)this->name_1c);
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#pragma function(memcpy)
#pragma function(strlen)
MATCH_FUNC(0x4A2120)
void __stdcall Destroy_4A2120_4A2120(void** slot)
{
    if (*slot != 0)
    {
        ((T4A2120Obj*)*slot)->Vt_00(1);
        *slot = 0;
    }
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strlen)

MATCH_FUNC(0x4A2140)
int __stdcall sub_4A2140(int a1, char* buf, int a3)
{
    if (a1 != 0) {
        int r = Hook_473AE0(g_664510, a1, buf, a3);
        if (r != 0)
            return 1;
    }
    buf[0] = 0;
    return 0;
}

MATCH_FUNC(0x4A2180)
int __stdcall sub_4A2180(int a1)
{
    Hook_4A2140(a1, (int*)0x66e848, 0x200);
    return 0x66e848;
}

MATCH_FUNC(0x4A21A0)
int S4AGetBulk::Get_4A21A0()
{
    return *(int*)((char*)this + 0xe8);
}

MATCH_FUNC(0x4A21B0)
void S4A2100::SetE8_4A21B0(int a, int b)
{
    help_string_e8 = a;
    help_page_ec = b;
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x4A22F0)
void TPanel::Get_4A22F0(int* out)
{
    out[0] = rect_l_90;
    out[1] = rect_t_94;
    out[2] = rect_r_98;
    out[3] = rect_b_9c;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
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
#undef CTL503350
