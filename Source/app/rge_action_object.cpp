// rge_action_object.cpp: TU011 of the original link order (0x407AA0-0x408ED0), medium confidence; name: inferred: core vt:0x61CE24 RGE_Action_Object.
// Classes: vt:0x61CE24; type-40 action object (RGE_Action_Object in Genie naming; not in the binary)
// Assembled by Scripts/tu_move.py from Source/app/C_vt61CE24.cpp, Source/ui/C_TRIBE_Screen_Options.cpp, Source/ui/C_TribePopUpHelp.cpp, Source/ui/C_pnl_inp.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61CE24.cpp
#include "sim/C_vt62983C.hpp"
#include "C_vt61D4E8.hpp"
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt629B74.hpp"
#include "app/C_vt61D4A0.hpp"
#include "app/C_vt61D460.hpp"
#include "app/C_vt61D384.hpp"
#include "sim/C_vt627D4C.hpp"
#include "C_vt61D704.hpp"
#include "C_vt61D6C8.hpp"
#include "C_vt61CE24.hpp"
#include "globals.hpp"

extern float g_61c598;
extern float g_61c5a8;
extern float g_61c584;
extern void __stdcall sub_48CB50(int a1);
extern void __stdcall sub_48C860(void* a1);
extern void __cdecl sub_4BEBD0(void* a1, void* a2, int a3);

#include "app/S40GetBulk.hpp"
#include "app/S40SetBulk.hpp"

#include "app/S410840.hpp"

// 0x4107F0 / 0x411980 / 0x4119E0 — AI module ctors: base 0x411450 with the
// module's name string and id (0x3ED / 0x3F0 / 0x3F1), then the derived vtable.
#include "app/C_vt61D604.hpp"
#include "matched_mem.h"
// (ctors declared in app/C_vt61D4E8.hpp, C_vt61D6C8.hpp, C_vt61D704.hpp)

// 0x4119D0 — install the vtable at 0x61D6C8 and forward to 0x4114F0.

// 0x411A30 — install the vtable at 0x61D704 and forward to 0x4114F0.

// 0x4089C0 — boolean test on the helper result through the pointer at +0x130.
#include "app/T4060A0.hpp"

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

#include "app/C_vt61D604.hpp"

#include "app/C_vt61D6C8.hpp"

#include "app/C_vt61D704.hpp"

// 0x408830 — conditional call on the object referenced at +0x130.
class T405F00 {
public:
    void Prepend_405F00(int a1);     // unresolved callee at 0x405F00
};

// 0x408880 — conditional call on the object referenced at +0x130.
class T405F50 {
public:
    void Append_405F50(int a1);     // unresolved callee at 0x405F50
};

#ifndef MATCHED_NATIVE
// 0x407D50 — unit load ctor: base 0x48C0B0(fd, a2, 0), then the unit's own
// saved fields (0x407ED0) when a3 is set.
#include "app/T_407D50.hpp"
#endif

#ifndef MATCHED_NATIVE
// 0x407DC0 — unit destructor body: delete the +0x130 action list, then the
// base 0x48C1F0. Real C++ dtor (EH state 0), named by class suffix.
class L407DC0 {
public:
    virtual ~L407DC0();
};
class B407DC0 {
public:
    ~B407DC0();                   // 0x48C1F0
    virtual void V0();
};
class T_407DC0 : public B407DC0 {
public:
    ~T_407DC0();
    char pad_04[0x130 - 4];
    L407DC0* list_130;            // +0x130
};
#endif

void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_6611fc;

// 0x408770 — vtable +0x30C: look up object type id in the unit's owner list
// (field_08 +0x474400); if the +0x130 list doesn't hold its class yet, add it
// and hand the new entry to slot +0x318.
class T408770Type {
public:
    char pad_00[6];
    short field_06;               // +0x06
};
class T408770Types {
public:
    T408770Type* Find_474400(short id);
};
class T408770List {
public:
    virtual void s00(); virtual void s04();
    virtual void* Add_08(T408770Type* t, int a, float b, float c, float d); // +0x08
    int Find_4060B0(int a1);
};

// 0x4087D0 — vtable +0x310: as 0x408770 but by type id (0x474430) and the
// id itself as the class key.
#include "ui/C_vt621200.hpp"   // folded: T48D580Type, T48CB20Proto, T48F990Master, T4087D0Types

// 0x408A00 — vtable +0x164: is the unit idle? With a resolved target (+0x78)
// its +0x33C must be -1; else the current action's state (+0x0C) is one of
// 0/1/2/3/13/14, or it is a targetless type 107 action at time -1.
struct T408A00Unit {
    char pad_00[0x33c];
    int field_33c;
};
#include "engine-late/C_vt62D238.hpp"   // folded: T408A00World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T4926B0World
// 0x408A90 — vtable +0xD8: forward to slot +0x4C of the +0x130 list's current
// entry, zero when there is none.
class T408A90Entry {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12();
    virtual RGE_Static_Object* V4C();    // +0x4C (the action's target: RGE_Action::Target_409E20)
};
class T408A90List {
public:
    T408A90Entry* CurrentAction_406170();
};

// 0x408B90 — vtable +0x150: the current entry's +0x0C byte when the +0x130
// list has one, else 0.
struct T408B90Entry {
    char pad_00[0xc];
    unsigned char byte_0c;        // +0x0C
};

#ifndef MATCHED_NATIVE
// Actions queued by 0x408200 (both 0x44 bytes): 0x407460 move to an object,
// 0x4073F0 move to a point.
class N61CE24MoveObj {
public:
    N61CE24MoveObj(RGE_Action_Object* unit, RGE_Action_Object* target, int a3, int a4);
    char pad_00[0x44];
};
class N61CE24MovePt {
public:
    N61CE24MovePt(RGE_Action_Object* unit, float x, float y, float z, int a5, int a6);
    char pad_00[0x44];
};
#endif

// 0x408370 — vtable +0x308: order this unit at a target unit / point. Ask the
// unit type's task maker (+0xF8 slot +0x04) for a task; when it has none (or
// only type 7), try the owner's other unit types of the same class (+0x16,
// +0x04, +0x10C) and switch to the first giving a different task. Then
// retarget the current action, queue a new one for the task, or fall back to
// a plain move (0x408200) when the type has a range (+0xC4).
struct T408370Task { char pad_00[6]; short type_06; };
class T408370Master;
class T408370Maker {
public:
    virtual void s00();
    virtual T408370Task* Make_04(RGE_Action_Object* u, T408370Master* m, void* target,
                                 float x, float y, float z, int a6, int zero);
};
class T408370Master {
public:
    char pad_00[4];
    char b_04;                    // +0x04
    char pad_05[0x16 - 5];
    short id_16;                  // +0x16 class
    char pad_18[0xc4 - 0x18];
    float range_c4;               // +0xC4
    char pad_c8[0xf8 - 0xc8];
    T408370Maker* maker_f8;       // +0xF8
    char pad_fc[0x10c - 0xfc];
    char b_10c;                   // +0x10C
};
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100

struct T4080A0Diplo {
    char pad_00[0x70];
    float f70;                    // +0x70
};
struct T4080A0Task {
    char pad_00[6];
    short type_06;                // +0x06
    char pad_08[0x24 - 8];
    float f24;                    // +0x24
};

#ifndef MATCHED_NATIVE
// 0x407AA0 — unit constructor: base 0x48BF30(a1..a5, 0), vtable 0x61CE24,
// and with a6 != 0 the 0x407E80 setup (a1..a5). Real C++ ctor (EH state 0).
class B407AA0 {
public:
    B407AA0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x48BF30
    ~B407AA0();
    virtual void V0();
};
class T_407AA0 : public B407AA0 {
public:
    T_407AA0(int a1, int a2, int a3, int a4, int a5, int a6);
    int M_407E80(int a1, int a2, int a3, int a4, int a5);
};
#endif

// 0x48C330 — vtable +0x300: init (0x492210 reset, base init 0x41A210), then
// a random facing angle field_B8 for multi-facing graphics, wrapped to [0, 2pi].
// Matched with Scripts/permute (inlined temporary n; re-read
#include "sim/C_cluster_525610.hpp"   // folded: E5DFAttr10, T48C330Gfx, T48CE80Gfx, T52F850Target, T53ECA0Task

#define UNIT ((T48CF00Unit*)master_08)
#define OWNER ((T48CF00Owner*)owner_0c)

#undef UNIT
#undef OWNER

// 0x48D550 — after the update: mark this unit in the obstruction map
// (g_object_manager_66db74, matched as stdcall sub_49BCA0 in ui/C_cluster_49B030.cpp) with 0x10 while
// it is moving (+0x28C), else 0. Two call sites, as in the original.

#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
#include "ui/C_vt6213C0.hpp"   // folded: T48D4MapDims, T48E120Map, T4926B0Map

#include "ui/C_vt622368.hpp"   // folded: T48D8D0Owner

#endif

// 0x48E120 — vtable +0x1DC: first tile on the line whose terrain is a4 or a5
// and (a6 == 1) is standable -> out, 1; else 0.
#include "ui/C_vt6213C0.hpp"   // folded: T48D4MapDims, T48E120Map, T4926B0Map

// 0x48E6A0 / 0x48E710 — vtable +0x204/+0x200: distance from vec_E4 (or the
// given point) along the current path's point list (by id when not cached).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
#endif
#include "ui/C_cluster_4A6990.hpp"
// 0x48E5C0 — vtable +0x1FC: copy the current path's point list into a new
// list; *out gets the last path node's +0x18 value.

// 0x48EAE0 — vtable +0x304: build the movement path. Create (or reset) the
// path object at +0x108 and take a point list from the world pool. A pending
// computed path at +0x10C (state 2) is copied over (prefixed with the unit's
// position when it is far enough from the first point); otherwise the
// waypoints at +0xD8 are used, ending at (x, y, z) when a8 == -1.
// a6 / a7 == 1 set the list flags 0x6219A8 / 0x6219AC, else clear them.
// Remaining diff: x87 CSE of d.z in both 2D-distance tests (original loads z
// once and reuses it: fld z; ... fld st(1); fmul st(2) / fld st(0); fmulp),
// plus edx/ecx swaps in the second GetAt call and the flag updates. Tried: a
// float dz local, field = g | field forms, volatile flags.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
#endif

#ifndef MATCHED_NATIVE
// 0x48F990 — follow the movement path (+0x108, a chain of C_cluster_4A6990
// segments over world point lists); reached through the slot +0x2A4 jmp at
// 0x48F980. Count down the wait time (+0x28), measure the target (+0x24, a
// class-0x27 target also through its two 0x2E4 sub-objects) or the path end,
// advance the step index past reached or off-map points, pop finished
// segments (+0x08 link kind 1..3), re-plan a blocked leg (state 2: quadtree
// 0x483F00, fine obstruction path 0x4A7720, tile search 0x4A83B0) into a new
// segment chained in front, then steer toward the current point: scan for
// blockers (lower-id units get a 0.5 wait, blockers go to the 0x66DBC0 list),
// turn and pick the speed. 0 = moving, 1 = stopped/failed, 2 = arrived.
// Original quirks kept: the re-plan step after the 2nd quadtree search clears
// the new list and smooths it (the 0x483F00 result list is unused), the
// second bounds test reads collision z (+0x3C), and the failure path computes
// two distances it never uses.
// WIP (7184 vs 7189 bytes, ~1150 diff lines): logic, callees and block layout
// match; the rest is register allocation and the frame layout that follows
// from it. The original keeps `planned` in ebx through the whole state-2
// block (target, np, both quadtree pointers and the second FindPath result
// live in their stack homes); ours spills planned (its main web, prio 76 in
// ralog, loses ebx to the np split piece, quad, res and target pieces), and in
// the first target loop the original gives i ebx and splits target, ours the
// reverse. Frame 0x334 vs 0x344: our legDist vector d shares fwd's slot and
// one dword slot fewer. Small open items: the original rematerialises n-1
// (`lea ecx,[ebx-1]` ... `dec ebx`) at the two last-point distances where we
// CSE it; the l2 > l0 compare loads `fld st0; fld [cse]; fxch` (ours
// `fld [cse]; fld st1`); the original reloads +0x108 before the link-kind test
// and the state for the state-2 test. Tried: function/loop-scope locals,
// declaration orders, switch vs if-chain, a shared loop counter, permute.py
// (12 rounds, no gain), per-function pragmas.
#include "engine-late/T5E5CF0Map.hpp"
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "types/gfx/C_cluster_46BE70.h"
#define P48 ((C_cluster_4A6990*)path_108)
#define OW48 ((RGE_Game_World*)owner_0c->world_8c)
#define CLS48(o) (((RGE_Master_Static_Object*)(o)->master_08)->cls_16)
#undef P48
#undef OW48
#undef CLS48
#endif

#include "sim/C_vt627844.hpp"

#include "app/C_vt61DDB0.hpp"   // folded: E5DFAttr18, Spr533A80, T5336C0Sprites

#include "sim/C_vt627094.hpp"

// sub_52AE00 (VA 0x52AE00) - member: when both +0x10 and +0x18 are set, calls
// virtual slot 4 of the +0x18 object with field_10 and returns its short; else 0.

// 0x53CBC0 — constructor of the 0x627D4C object: base 0x526890(a1..a5, 0),
// vtable 0x627D4C; a6 != 0 also runs the base init 0x526E10(a1..a5).

#undef UNIT
#undef OWNER
#undef P48
#undef OW48
#undef CLS48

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
#include "ui/C_TRIBE_Screen_Options.hpp"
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

#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#undef TRACE_NOP_504970
#undef Lst5049E0

// ---- from Source/ui/C_TribePopUpHelp.cpp
#include "ui/C_TribePopUpHelp.hpp"
#include "matched_mem.h"
#include "ui/C_pnl_txt.hpp"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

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

// ---- from Source/ui/C_pnl_inp.cpp
#include "ui/C_pnl_inp.hpp"

#include "ui/T51E7F0Entry.hpp"

#include "ui/S5C07A0.hpp"

#include "ui/C_pnl_inp_views.hpp"   // T4BD6A0Registry / TPnlInpParent49F620

// 0x4B4630 — pnl_inp destructor: reinstall the 0x622A28 vtable, free both text
// buffers (+0x1C4/+0x1C8), clear the current-buffer pointer, re-enable the
// mouse (+0x80 = 1), then the pnl_txt dtor 0x4BA100 (shadow base B4B4630).

#include "sim/C_cluster_520720.hpp"
#include "ui/C_pnl_txt.hpp"

#include "types/sim/T59C600Tech.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "ui/C_pnl_txt.hpp"

// Callee owners reached from the +0x40 subobject (duplicated as minimal class
// declarations so the mangled symbols resolve to the matched bodies).
#include "ui/C_cluster_47DA00.hpp"
// 0x49F620 is a linker-folded "return [this+0x10]" body: here it reads the
// parent panel's +0x10 (y) word, not the 0x66EA48 panel system that owns the
// name (TPanelSystem::GetCurrentPanel_49F620). View TPnlInpParent49F620 in
// ui/C_pnl_inp_views.hpp; host/matched_pe_aliases.cpp forwards it to the matched body.

#include "ui/C_cluster_4BAE20.hpp"

#define I32(o) (*(int*)((char*)this + o))

// Guest-only for now: the bodies need lifted-only callees (0x4BA6E0, 0x4BCBC0)
// and CRT entries the native link lacks; natively Hook_4BA810 stays the weak
// stub it was, and nothing native calls DrawRow_4BC750.

#undef I32

#undef I32

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x407AA0)
T_407AA0::T_407AA0(int a1, int a2, int a3, int a4, int a5, int a6)
    : B407AA0(a1, a2, a3, a4, a5, 0)
{
    if (a6)
        M_407E80(a1, a2, a3, a4, a5);
}
#endif

MATCH_FUNC(0x407B30)
bool RGE_Action_Object::M_407B30()
{
    return false;
}

MATCH_FUNC(0x407B40)
int RGE_Action_Object::M_407B40()
{
    return 0;
}

MATCH_FUNC(0x407B50)
void RGE_Action_Object::M_407B50(void* a1)
{
    int x = (int)this->world_y_alias_3c;
    int y = (int)this->world_x_38;
    ((VisGrid*)*(void**)((char*)a1 + 0x88))->Get_5DDB50(y, x);
}

MATCH_FUNC(0x407B80)
int RGE_Action_Object::M_407B80(int unused)
{
    (void)unused;
    return 0;
}

MATCH_FUNC(0x407B90)
float RGE_Action_Object::Get_407B90(int unused)
{
    (void)unused;
    return g_61c598;
}

MATCH_FUNC(0x407BA0)
int RGE_Action_Object::M_407BA0()
{
    return -1;
}

MATCH_FUNC(0x407BB0)
float RGE_Action_Object::Get_407BB0()
{
    return g_61c5a8;
}

MATCH_FUNC(0x407BC0)
bool RGE_Action_Object::M_407BC0(int unused)
{
    (void)unused;
    return false;
}

MATCH_FUNC(0x407BD0)
bool RGE_Action_Object::M_407BD0(int unused)
{
    (void)unused;
    return true;
}

MATCH_FUNC(0x407BE0)
bool RGE_Action_Object::M_407BE0()
{
    return true;
}

MATCH_FUNC(0x407BF0)
void RGE_Action_Object::M_407BF0(int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x407C00)
int TRIBE_Screen_Options::Nop_407C00(int a, int b)
{
    (void)a; (void)b;
    return 0;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x407C10)
int TRIBE_Screen_Options::Nop_407C10(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return 0;
}
#undef CTL503350

MATCH_FUNC(0x407C20)
int TribePopUpHelp::Nop_407C20(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    return 0;
}

MATCH_FUNC(0x407C30)
int RGE_Action_Object::M_407C30(float a, float b, float c, float d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    return 0;
}

MATCH_FUNC(0x407C40)
int TribePopUpHelp::Nop_407C40(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    return 0;
}

MATCH_FUNC(0x407C50)
void RGE_Action_Object::M_407C50(int unused)
{
    (void)unused;
}

MATCH_FUNC(0x407C60)
int RGE_Action_Object::M_407C60(int unused)
{
    (void)unused;
    return -1;
}

MATCH_FUNC(0x407C70)
float RGE_Action_Object::Get_407C70()
{
    return field_A4;
}

MATCH_FUNC(0x407C80)
float RGE_Action_Object::Angle_407C80()
{
    return angle_B8;
}

MATCH_FUNC(0x407C90)
void RGE_Action_Object::ResetWaypoints_407C90()
{
    waypointCount_DC = 0;
}

MATCH_FUNC(0x407CA0)
int RGE_Action_Object::WaypointCount_407CA0()
{
    return waypointCount_DC;
}

MATCH_FUNC(0x407CB0)
S407CB0Vec3 RGE_Action_Object::Position_407CB0()
{
    return position_E4;
}

MATCH_FUNC(0x407CE0)
int RGE_Action_Object::GetPath_407CE0()
{
    return (int)path_108;
}

MATCH_FUNC(0x407CF0)
int RGE_Action_Object::MoveTime_407CF0()
{
    return moveTime_114;
}

MATCH_FUNC(0x407D00)
S407CB0Vec3 RGE_Action_Object::Forward_407D00()
{
    return forward_F0;
}

MATCH_FUNC(0x407D30)
RGE_Action_Object* RGE_Action_Object::D_407D30(int flags)
{
    Dtor_407DC0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x407D50)
T_407D50::T_407D50(int fd, int a2, int a3) : B407D50(fd, a2, 0)
{
    if (a3)
        Load_407ED0(fd, a2);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x407DC0)
T_407DC0::~T_407DC0()
{
    if (list_130) {
        delete list_130;
        list_130 = 0;
    }
}
#endif

MATCH_FUNC(0x407E30)
void RGE_Action_Object::Destroy_407E30()
{
    if (this->actions_130 != 0)
        this->actions_130->Clear_4058C0();
    this->RGE_Static_Object::Destroy_526CA0();
}

MATCH_FUNC(0x407E50)
void RGE_Action_Object::Reinit_407E50(int a1, int a2, int a3, int a4, int a5)
{
    this->Init_48C240(a1, a2, a3, a4, a5);
    this->byte_12c = 0;
}

MATCH_FUNC(0x407E80)
int RGE_Action_Object::Init_407E80(int a1, int a2, int a3, int a4, int a5)
{
    RGE_Action_Object::Init_48C330(a1, a2, a3, a4, a5);
    this->byte_4e = 0x28;
    this->byte_12c = 0;
    this->actions_130 = (T4058C0Target*)this->Make_407F50();
    this->orders_134 = 0;
    return 1;
}

// 0x407ED0 — vtable +0x22C: load from a saved game: base 0x48C430, the +0x12C
// byte, the +0x134 byte (data version >= 6.5), then a fresh action list.
MATCH_FUNC(0x407ED0)
int RGE_Action_Object::Load_407ED0(int fd, int a2)
{
    Load_48C430(fd, a2);
    byte_4e = 0x28;
    sub_4BE980(fd, &byte_12c, 1);
    if (g_6611fc >= 6.5f)
        sub_4BE980(fd, &orders_134, 1);
    else
        orders_134 = 0;
    actions_130 = (T4058C0Target*)Make_407F50();
    actions_130->Load_4057F0(fd);
    return 1;
}

// 0x407F50 — vtable +0x32C: build the unit's action list.
MATCH_FUNC(0x407F50)
void* RGE_Action_Object::Make_407F50()
{
    return new T4058C0Target(this);
}

MATCH_FUNC(0x407FB0)
void RGE_Action_Object::Relink_407FB0()
{
    this->Relink_529AF0();
    this->actions_130->Clear_405860();
}

MATCH_FUNC(0x407FD0)
void RGE_Action_Object::Save_407FD0(void* a1)
{
    sub_48C860(a1);
    sub_4BEBD0(a1, &this->byte_12c, 1);
    sub_4BEBD0(a1, &this->orders_134, 1);
    this->actions_130->Method_405880(a1);
}

MATCH_FUNC(0x408010)
void RGE_Action_Object::SetType_408010(RGE_Master_Static_Object* a1)
{
    sub_48CB50((int)a1);
    this->actions_130->Clear_4058C0();
}

MATCH_FUNC(0x408030)
void RGE_Action_Object::Kill_408030()
{
    this->actions_130->Clear_4058C0();
    this->Kill_52A990();
}

MATCH_FUNC(0x408050)
void TInputPanel::M_408050(int a, int b)
{
    (void)a; (void)b;
}

MATCH_FUNC(0x408060)
void RGE_Action_Object::OrderTask_408060(void* a1, float a2, float a3, float a4)
{
    if (a1 != this)
    {
        Order_408370(a1, a2, a3, a4, 0, -1);
        this->orders_134++;
    }
}

// 0x4080A0 — vtable +0xA4: task type this unit would get for a target/point
// (trying the owner's other unit types of the same class), and its range.
MATCH_FUNC(0x4080A0)
int RGE_Action_Object::TaskType_4080A0(void* a1, float a2, float a3, float a4, float* a5)
{
    *a5 = 0;
    if (a1 != this) {
        T4080A0Task* task = (T4080A0Task*)((T408370Master*)master_08)->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, -1, 0);
        if (!task && ((T408370Master*)master_08)->b_10c) {
            for (int i = 0; i < owner_0c->obj_count; i++) {
                T408370Master* o = ((T408370Master**)owner_0c->masters_74)[i];
                if (o && o->id_16 == master_08->cls_16 && o->b_04 == master_08->type
                    && o->b_10c == ((T408370Master*)master_08)->b_10c) {
                    task = (T4080A0Task*)o->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, -1, 0);
                    if (task)
                        break;
                }
            }
        }
        if (task) {
            if (task->type_06 == 0x68) {
                short c = ((RGE_Action_Object*)a1)->master_08->cls_16;
                if ((c == 3 || c == 0x34) && ((T4080A0Diplo*)owner_0c->attrs)->f70 <= g_61c598) {
                    *a5 = 1.0f;
                    return task->type_06;
                }
                *a5 = F_474800();
                return task->type_06;
            }
            *a5 = task->f24;
            return task->type_06;
        }
    }
    return -1;
}

// 0x408200 — vtable +0xA8: order a move to a target unit or a point. Returns
// 1 when the action list already holds it; else queues a new move action,
// notifies the unit AI and bumps the order counter.
MATCH_FUNC(0x408200)
char RGE_Action_Object::MoveTo_408200(RGE_Action_Object* target, float x, float y, float z)
{
#ifndef MATCHED_NATIVE
    if (target != this) {
        if (actions_130->Find_406110(target, x, y, z))
            return 1;
        void* a;
        if (target)
            a = new N61CE24MoveObj(this, target, 0, 0);
        else
            a = new N61CE24MovePt(this, x, y, z, 0, 0);
        if (unit_ai_6c) {
            unit_ai_6c->SetA_412BE0(0x2c6);
            unit_ai_6c->SetB_412BF0(0x262);
            if (target)
                unit_ai_6c->Set_416DA0(target->id_04, target->master_08->cls_16, x, y, z);
            else
                unit_ai_6c->Set_416DA0(-1, -1, x, y, z);
        }
        if (a)
            SetAction_408850(a);
        orders_134++;
    }
#endif
    return 0;
}

// 0x408330 — vtable +0xAC: 0x408060 with mode 1.
MATCH_FUNC(0x408330)
void RGE_Action_Object::OrderTaskMode1_408330(void* a1, float a2, float a3, float a4)
{
    if (a1 != this)
    {
        Order_408370(a1, a2, a3, a4, 1, -1);
        this->orders_134++;
    }
}

MATCH_FUNC(0x408370)
void RGE_Action_Object::Order_408370(void* a1, float a2, float a3, float a4, int a5, int a6)
{
    RGE_Action_Object* target = (RGE_Action_Object*)a1;
    if (target == this)
        return;
    T408370Task* task = ((T408370Master*)master_08)->maker_f8->Make_04(this, (T408370Master*)master_08, target, a2, a3, a4, a6, 0);
    if (!task || task->type_06 == 7) {
        T408370Task* first = task;
        if (((T408370Master*)master_08)->b_10c) {
            for (int i = 0; i < owner_0c->obj_count; i++) {
                T408370Master* o = ((T408370Master**)owner_0c->masters_74)[i];
                if (o && o->id_16 == master_08->cls_16 && o->b_04 == master_08->type
                    && o->b_10c == ((T408370Master*)master_08)->b_10c) {
                    task = o->maker_f8->Make_04(this, (T408370Master*)master_08, target, a2, a3, a4, a6, 0);
                    if (task && (!first || first->type_06 != task->type_06)) {
                        SetType_408010((RGE_Master_Static_Object*)o);
                        break;
                    }
                }
            }
        }
        if (!task)
            task = first;
    }
    if (!task && (short)a6 != -1)
        return;
    void* cur = actions_130->CurrentTask_4061B0();
    int done = 0;
    if (cur && task == cur) {
        if (actions_130->Can_406140(target, a2, a3, a4)) {
            NotifyAI_408C40(actions_130->Cur_406170()->GetType_18(), target, a2, a3, a4);
            done = 1;
        }
    }
    if (actions_130->State_4060A0() == 1
        && actions_130->Cur_406170()->Target_4C() == target
        && actions_130->Cur_406170()->GetType_18() == 9
        && actions_130->Cur_406170()->Retarget_34(target, a2, a3, a4)) {
        NotifyAI_408C40(actions_130->Cur_406170()->GetType_18(), target, a2, a3, a4);
        return;
    }
    if (done)
        return;
    if (task) {
        T61CE24Action* a = actions_130->Add_08(task, target, a2, a3, a4);
        if (a) {
            NotifyAI_408C40(a->GetType_18(), target, a2, a3, a4);
            SetAction_408850(a);
            return;
        }
    }
    if (((T408370Master*)master_08)->range_c4 > g_61c584) {
        NotifyAI_408C40(1, target, a2, a3, a4);
        MoveTo_408200(target, a2, a3, a4);
    }
}

MATCH_FUNC(0x408650)
void RGE_Action_Object::M_408650(int unused)
{
    (void)unused;
}

MATCH_FUNC(0x408660)
void RGE_Action_Object::Wrap_408660()
{
    ((S408660Target*)master_08)->Vat_30(owner_int_0c);
}

MATCH_FUNC(0x408670)
void RGE_Action_Object::Wrap_408670()
{
    ((S408660Target*)master_08)->Vat_34(owner_int_0c);
}

// 0x408680 — vtable +0xC8: the unit type (this one or another of the owner's
// types of the same class) that has a task for the target/point.
MATCH_FUNC(0x408680)
void* RGE_Action_Object::TaskMaster_408680(void* a1, float a2, float a3, float a4)
{
    if (a1 != this && ((T408370Master*)master_08)->b_10c) {
        if (((T408370Master*)master_08)->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, -1, 0))
            return master_08;
        if (((T408370Master*)master_08)->b_10c) {
            for (int i = 0; i < owner_0c->obj_count; i++) {
                T408370Master* o = ((T408370Master**)owner_0c->masters_74)[i];
                if (o && o->id_16 == master_08->cls_16 && o->b_04 == master_08->type
                    && o->b_10c == ((T408370Master*)master_08)->b_10c) {
                    if (o->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, -1, 0))
                        return o;
                }
            }
        }
    }
    return master_08;
}

MATCH_FUNC(0x408770)
void RGE_Action_Object::Attach_408770(short id)
{
    T408770Type* t = ((T408770Types*)master_08)->Find_474400(id);
    if (t && !actions_130->Find_4060B0(t->field_06)) {
        void* e = ((T408770List*)actions_130)->Add_08(t, 0, -1.0f, -1.0f, -1.0f);
        if (e)
            SetAction_408850(e);
    }
}

MATCH_FUNC(0x4087D0)
void RGE_Action_Object::AttachById_4087D0(int a1)
{
    void* t = ((RGE_Master_Action_Object*)master_08)->FindAct_474430(a1);
    if (t && !actions_130->Find_4060B0(a1)) {
        T61CE24Action* e = actions_130->Add_08(t, 0, -1.0f, -1.0f, -1.0f);
        if (e)
            SetAction_408850(e);
    }
}

MATCH_FUNC(0x408830)
void RGE_Action_Object::M_408830(int a1)
{
    if (a1 != 0)
        ((T405F00*)this->actions_130)->Prepend_405F00(a1);
}

// 0x408850 — vtable +0x318: clear the +0x130 list, then add a1 when non-null.
MATCH_FUNC(0x408850)
void RGE_Action_Object::SetAction_408850(void* a1)
{
    actions_130->Clear_4058C0();
    if (a1)
        ((T405F00*)actions_130)->Prepend_405F00((int)a1);
}

MATCH_FUNC(0x408880)
void RGE_Action_Object::M_408880(int a1)
{
    if (a1 != 0)
        ((T405F50*)this->actions_130)->Append_405F50(a1);
}

// 0x4088A0 — vtable +0xB0: clear the +0x130 action list unless 0x4060F0 says
// it is busy.
MATCH_FUNC(0x4088A0)
void RGE_Action_Object::StopActions_4088A0()
{
    if (!actions_130->IsBusy_4060F0())
        actions_130->Clear_4058C0();
}

// 0x4088C0 — update override: base update 0x48D490, then drive the attached
// action list at +0x130 by state (+0x48), then 0x48D550.
MATCH_FUNC(0x4088C0)
unsigned char RGE_Action_Object::Update_4088C0()
{
    unsigned char r = Update_48D490();
    if (state_48 > 2) {
        if (actions_130->head_08)
            actions_130->Clear_4058C0();
    } else if (!actions_130->head_08) {
        if (state_48 == 2) {
            short id = *(short*)((char*)master_08 + 0xfc);
            if (id != -1)
                Attach_408770(id);
        }
    } else if (inside_obj_20) {
        actions_130->Vt_0C();
    } else {
        unsigned char s = actions_130->State_10();
        if (s == 3 || s == 1)
            actions_130->PopFront_405FD0();
    }
    Post_48D550();
    return r;
}

// 0x408960 — vtable +0x4C: clear the actions, base 0x52A460, reset slot +0x318.
MATCH_FUNC(0x408960)
void RGE_Action_Object::ChangeOwner_408960(RGE_Player* a1)
{
    StopActions_4088A0();
    ChangeOwner_52A460(a1);
    SetAction_408850(0);
}

// 0x408990 — vtable +0x60: update the action list (slot +0x18), then 0x48E8F0.
MATCH_FUNC(0x408990)
void RGE_Action_Object::Retype_408990(int a1)
{
    actions_130->Update_18(a1);
    Change_48E8F0(a1);
}

MATCH_FUNC(0x4089C0)
bool RGE_Action_Object::HasAction_4089C0()
{
    return this->actions_130->State_4060A0() ? true : false;
}

// 0x4089E0 — vtable +0x1E4: the current action's type, -1 when none.
MATCH_FUNC(0x4089E0)
int RGE_Action_Object::ActionType_4089E0()
{
    T61CE24Action* e = actions_130->Cur_406170();
    if (!e)
        return -1;
    return e->type_04;
}

MATCH_FUNC(0x408A00)
bool RGE_Action_Object::IsIdle_408A00()
{
    if (group_id_78 != -1) {
        T408A00Unit* u = ((T408A00Unit*)owner_0c->world_8c->FindEffect_5EB0F0(group_id_78));
        if (u)
            return u->field_33c == -1 ? true : false;
    }
    T61CE24Action* e = actions_130->Cur_406170();
    if (e) {
        int s = e->byte_0c;
        if (s == 0 || s == 1 || s == 2 || s == 13 || s == 3 || s == 14)
            return 1;
        if (e->type_04 == 0x6b && !e->Target_4C() && e->Time_409DE0() == g_61c5a8)
            return 1;
        return 0;
    }
    return 1;
}

MATCH_FUNC(0x408A90)
RGE_Static_Object* RGE_Action_Object::ActionTarget_408A90()
{
    T408A90Entry* e = ((T408A90List*)actions_130)->CurrentAction_406170();
    if (e)
        return e->V4C();
    return 0;
}

// 0x408AB0 — vtable +0x320: make a task for the target/point, switching to
// another of the owner's unit types of the same class when this one has none.
MATCH_FUNC(0x408AB0)
void* RGE_Action_Object::MakeTask_408AB0(void* a1, float a2, float a3, float a4, int a5)
{
    T408370Task* task = ((T408370Master*)master_08)->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, a5, 0);
    if (!task && ((T408370Master*)master_08)->b_10c) {
        for (int i = 0; i < owner_0c->obj_count; i++) {
            T408370Master* o = ((T408370Master**)owner_0c->masters_74)[i];
            if (o && o->id_16 == master_08->cls_16 && o->b_04 == master_08->type
                && o->b_10c == ((T408370Master*)master_08)->b_10c) {
                task = o->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, -1, 0);
                if (task) {
                    SetType_408010((RGE_Master_Static_Object*)o);
                    break;
                }
            }
        }
    }
    return task;
}

MATCH_FUNC(0x408B90)
unsigned char RGE_Action_Object::ActionState_408B90()
{
    if (actions_130->State_4060A0() == 1)
        return ((T408B90Entry*)((T408A90List*)actions_130)->CurrentAction_406170())->byte_0c;
    return 0;
}

MATCH_FUNC(0x408BC0)
float RGE_Action_Object::Get_408BC0()
{
    return *(float*)((char*)master_08 + 0x100);
}

// 0x408BD0 — vtable +0x20C: current action's state + type, 0 when none.
MATCH_FUNC(0x408BD0)
int RGE_Action_Object::ActionKey_408BD0()
{
    int r = 0;
    if (actions_130) {
        T61CE24Action* e = actions_130->Cur_406170();
        if (e)
            r = e->byte_0c + e->type_04;
    }
    return r;
}

// 0x408C00 — vtable +0x244: current action's type, -1 when no list/action.
MATCH_FUNC(0x408C00)
int RGE_Action_Object::CurActionType_408C00()
{
    if (!actions_130)
        return -1;
    T61CE24Action* e = actions_130->Cur_406170();
    if (!e)
        return -1;
    return e->type_04;
}

MATCH_FUNC(0x408C20)
int RGE_Action_Object::HasActionType_408C20(int a1)
{
    if (this->actions_130)
        return this->actions_130->Find_4060B0(a1);
    return 0;
}

// 0x408C40 — vtable +0x324: tell the unit AI (+0x6C) about an order of the
// given kind (pair of AI codes per kind), toward a target unit or a point.
MATCH_FUNC(0x408C40)
void RGE_Action_Object::NotifyAI_408C40(int kind, RGE_Action_Object* target, float x, float y, float z)
{
    if (!unit_ai_6c)
        return;
    int a = -1;
    int b = -1;
    switch (kind) {
    case 9: b = 0x258; a = 0x2bc; break;
    case 101: b = 0x25a; a = 0x2be; break;
    case 3: b = 0x269; a = 0x2cd; break;
    case 4: b = 0x25d; a = 0x2c1; break;
    case 5: b = 0x261; a = 0x2c5; break;
    case 1: b = 0x262; a = 0x2c6; break;
    case 110: b = 0x265; a = 0x2c9; break;
    case 12: b = 0x266; a = 0x2ca; break;
    case 111: b = 0x267; a = 0x2cb; break;
    case 104: b = 0x25c; a = 0x2c0; break;
    case 105: b = 0x25b; a = 0x2bf; break;
    case 106: b = 0x26a; a = 0x2ce; break;
    }
    unit_ai_6c->SetA_412BE0(a);
    unit_ai_6c->SetB_412BF0(b);
    if (target) {
        unit_ai_6c->Set_416DA0(target->id_04, target->master_08->cls_16, x, y, z);
        unit_ai_6c->Notify_4199C0(a, b, Position_407CB0(), target->id_04, target->Position_407CB0());
    } else {
        unit_ai_6c->Set_416DA0(-1, -1, x, y, z);
        Vector3 p;
        p.x = x;
        p.y = z;              // sic: the original passes (x, z, y)
        p.z = y;
        unit_ai_6c->Notify_4199C0(a, b, Position_407CB0(), -1, p);
    }
    unit_ai_6c->Flush_416ED0();
}
