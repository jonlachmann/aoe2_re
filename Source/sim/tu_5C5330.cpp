// tu_5C5330.cpp: TU284 of the original link order (0x5C5330-0x5C85D0), medium confidence; name: placeholder.
// Classes: vt:0x62C7CC nv:0x443970
// Assembled by Scripts/tu_move.py from Source/engine-late/C_vt62D080.cpp, Source/gfx/C_cluster_443970.cpp, Source/sim/C_vt62C7CC.cpp, Source/ui/C_TRIBE_Screen_Options.cpp, Source/ui/C_pnl_btn.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/C_cluster_443970.cpp
#include "gfx/C_cluster_443970.hpp"
#include "crt/crt_callees.hpp"

// 0x5C5330 — constructor of the 0x62C7CC main view (a TRIBE_Main_View game view):
// base ctor 0x5DEF00 (EH-protected), vtable 0x62C7CC, then the 0x5C53B0 reset.
#ifndef MATCHED_NATIVE
class C_vt62C7CC_Base {
public:
    C_vt62C7CC_Base();            // 0x5DEF00
    ~C_vt62C7CC_Base();
    virtual void vslot_00();
};
class C_vt62C7CC_Ctor_5C5330 : public C_vt62C7CC_Base {
public:
    C_vt62C7CC_Ctor_5C5330();
};
#endif

// ---- from Source/sim/C_vt62C7CC.cpp
// C_vt62C7CC — main game view (vtable 0x62C7CC, derives the 0x62D080 game
// view): scalar deleting dtor, dtor and slot overrides 0x5C5380..0x5C84F0.
#include "Function.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "C_vt62C7CC.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "ui/C_vt621F6C.hpp"    // panel base Hook_4A1CD0
#include "ui/C_vt622368.hpp"    // player slot view C_vt622368_VT
#include <math.h>

#include "crt/win32_imports.hpp"

class Td5c53a0 {
public:
    void Other_5c53a0();
};

// C_vt62C7CC (main view, derives the 0x62D080 game view) slot overrides: one
// local view. Slots 8 (+0x20 set redraw), 63 (+0xFC), +0x10C world, +0x110 map.
#include "ui/C_vt620E50.hpp"   // folded: G62C7CCType
#include "app/C_vt61CE24.hpp"   // folded: O416D50, T54C060Unit, T548BC0Obj, T628E24Unit, U54CFB0, U5449D0Obj, U406830, T53F670Obj, T546CC0Obj, T6290C4Unit, G62C7CCObj
class G62C7CCMap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void Slot16(int x0, int y0, int x1, int y1, int a5);     // +0x40
    int f4;
    int width_8;                  // +0x08
    int height_c;                 // +0x0C
    char pad10[0x8e8c - 0x10];
    struct G7AB0Tile** rows_8e8c; // +0x8E8C tile rows
    char pad8e90[0x8ece - 0x8e90];
    char f8ece;                   // +0x8ECE
};
class G62C7CCWorld {
public:
#define V4_7CCW(n) virtual void w##n##0(); virtual void w##n##1(); virtual void w##n##2(); virtual void w##n##3();
    V4_7CCW(0) V4_7CCW(1) V4_7CCW(2) V4_7CCW(3) V4_7CCW(4) V4_7CCW(5) V4_7CCW(6) V4_7CCW(7)
    V4_7CCW(8) V4_7CCW(9) V4_7CCW(a) V4_7CCW(b) V4_7CCW(c) V4_7CCW(d)
#undef V4_7CCW
    virtual void w_e0();
    virtual char Cmd_E4(RGE_Action_Object* o);                           // +0xE4
    virtual char Cmd_E8(RGE_Action_Object* o);                           // +0xE8
    virtual bool Path_EC(unsigned char n, float* xs, float* ys);  // +0xEC
    virtual char Cmd_F0(float x, float y);                        // +0xF0
    char pad_04[0x74 - 4];
    class G73C0Type** types_74;   // +0x74
    struct G66F0List* sel_78;     // +0x78 selection list
    char pad_7c[0x9c - 0x7c];
    int id_9c;                    // +0x9C player id
    char pad_a0[0x168 - 0xa0];
    float x_168;                  // +0x168 view position
    float y_16c;                  // +0x16C
    char pad_170[0x1a4 - 0x170];
    RGE_Action_Object* f1a4;                     // +0x1A4 selected object
    RGE_Action_Object* sel_1a8[40];      // +0x1A8
    int f248;                     // +0x248
    int count_24c;                // +0x24C
    void SelectClear_4AD800();
    char Cmd_59F030(float x, float y);
    char Cmd_59F2A0(RGE_Action_Object* o);
    char Cmd_59F400(RGE_Action_Object* o);
    char Cmd_59F490(float x, float y);
    char Cmd_59F500(RGE_Action_Object* o);
    void Add_4AD680(struct G66F0Obj* o, int a2);
    char Place_59ED30(int id, float x, float y, short frame);
    char Wall_59EE50(short id, int x0, int y0, int x1, int y1);
    void SetView_4ACA30(float x, float y, int a3);
};
struct G62C7CCPick { float x; float y; short sx; short sy; void* obj; int f10; };

// 0x5C53A0 — tail-call forwarder to 0x5DEFD0.
extern void sub_5DEFD0();

// 0x5C53E0 — queue a map flare at (x, y): up to nine in +0x924 / +0x94C
// (count +0x974), then the 0x5E2760 notification 0xB92.

// 0x5C5440 — add a waypoint (x, y) to +0x924 / +0x94C, then ask the player
// (slot +0xEC) to accept the path: on failure play sound 3, else post 0xB91.

class G7840Cmd {                  // world +0x68 command issuer
public:
    void SendUnitOrder_58E4A0(void* obj, int id, int a, int b, int c, float x, float y, int d);
    void SendUnload_58E5E0(void** objs, short n, float x, float y, char c, int d);
    void SendFlare_58E700(short player, unsigned char snd, int id, float x, float y);
    void SendGatherPoint_58E7D0(void** objs, short n, int id, float x, float y);
};
// local view kept: C_cluster_524360 declares 0x5247B0's z as int and 0x5247E0
// as a stdcall free function; the main view calls both as thiscall members.
#include "types/sim/C_cluster_5247B0.h"
#include "engine-late/C_vt62D238.hpp"   // folded: G68A0Map
#include "engine-late/C_view.hpp"   // ViewHitOut, g_view_hits_771f08

// 0x5C56B0 — main view command click (callers 0x5C55D0/0x5C5640 pass code 1):
// in game modes 4..7 (and 0x41F660 clear), by the app screen +0x1DC: issue the
// pending command (attack, repair, gather, unload, flare/waypoint, ...) at the
// screen point (x, y) for the selection, with sound 3 when it is refused.
// WIP, structurally complete (ours 4160 B vs 3793, ~630 diff lines). The
// original cross-jumps the per-case "sound 3 / slot +0x10 / return 1" tails into
// three shared copies (0x5C5947, 0x5C59AA, 0x5C64A2); ours keeps more copies
// because scratch-register rotation differs (e.g. 0x6F's tail loads the vptr
// into eax, original edx). 0x64 written with the Pick failure as else-arm (the
// original's shape: it jumps into 0x5C64A6) loses the whole-function ebp zero
// register, so it is an early return here. Frame 0x28 vs 0x20: objs/n should
// share the x/y param homes (they do when declared inside the Pick block, but
// the `special:` tail needs them in scope). Case 0xC exists (inner jump table
// starts at 0xC).
#ifndef MATCHED_NATIVE
extern int g_game_sound_id_740680;
#include "app/C_vt61CE24.hpp"
#include "game/C_global_66451C.hpp"
// WIP: 361 instructions differ (was 371; permute: temp tmp1=pick.x kept for gain (Cmd takes args by value), duplicated merged case 0xc body, paren remove obj->f36 & 1). Left: register/scheduling differences.
// big-WIP 2026-12-17: 361 -> 315. Frame now 0x20 like the original: 0x6F's objs/n
// declared inside the `obj || Pick` block (special: tail moved in with them) so they
// take the x/y param homes. Left: 0x64's Pick-fail block is inline here; the original
// pushes ebp,ebp and jumps into the shared sound-3 tail (0x5C64A6). Writing it as the
// else-arm loses the ebp zero register (536). Removing the tmp1 temp costs 9.
// logic-check 2026-12-16: imms 0/2, calls 116/118 = codegen: 0x28 is frame size (orig 0x20), 0xD is table data past the end; the `0x4222C0(3,..) + app slot +0x10; return 1` error tail is shared in the original (push ebp x2; jmp), inlined once more in ours
// 2026-12-21 (wave 3): the hit level is read once into an int (`int lv = g_view_hits_771f08[i].level`):
// the original's `movsx eax,word ptr [..]; cmp eax,1; je; cmp eax,2` (ours compared the short
// twice, `cmp ax,1`), 225 -> 218.
// 2026-12-21 (wave 5, 218 -> 201): unlisted modes `default: return 0;` and a `return 1` after the
// switch, so a case can `break` to it; 0x65 ending in `break` (greedy return-1/break flip over all 25
// exits: the only gain, 204). The 0x6F type switch keeps an explicit `case 0xc:` with its own copy of
// the default body: the original's byte table starts at 0xC (`add ecx,-0xc`) and its 0xC slot points
// at the default block, i.e. two identical arms merged by cross-jumping (`case 0xc: default:` scores 3
// less but starts the table at 0x2D). The obj-hit position copied into pick through inline X/Y
// accessors (accessor sweep + cross product of the x/y/z sites): 204 -> 131; the selection read of
// the alt2 Find_130 through a world accessor (greedy accessor search): 131 -> 122. Left: the sound-3 tails
// still cross-jump into more copies than the original's three; 0x64's Pick failure as an else arm.
static inline float X_5C56B0(RGE_Action_Object* o) { return o->world_x_38; }
static inline float Y_5C56B0(RGE_Action_Object* o) { return o->world_y_3c; }
#endif

// 0x5C66F0 — slot 41 (double click): on screen 0, pick an own unit or building
// (class 3/4, not type class 0x1B) at (x, y); without ctrl/shift clear the
// player selection, select it plus every selected-list object of the same type
// id (or, for class 3, the same +0x97 class) that is visible (0x5DB240), then
// on app mode 5 notify the parent panel and reset the app screen.
// pick.obj is re-read (no cached local) and the list count/array are cached.
#include "ui/C_vt621200.hpp"   // folded: G66F0Type, G73C0Master, G7AB0Type
struct G66F0Obj { char pad0[4]; int id_4; RGE_Master_Static_Object* type_8; void* owner_c; };
struct G66F0List { int f0; G66F0Obj** items_4; int count_8; };

// 0x5C68A0 — slot 68 (overlay draw): the RGE_View 0x5D5210, then the building
// placement preview: for the type being placed (app +0x424, a building, master
// type 0x50) under the mouse, adjust/test the tile (slots 10/9), set the cursor
// (g_shape_draw_flags_74079c: 5 = blocked, else 9 | facing<<4), centre on its footprint
// (0x47AAE0) and draw each annex (+0x1D0 ids, +0x1D8/+0x1E8 tile offsets) with
// its slot 14. The `float a/b` partial sums stop VC6 factoring w*(dx+dy); the
// second loop indexes t->annex_1d0 directly (Scripts/permute.py), which keeps
// `ann` spilled as in the original.
class G68A0Type {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual unsigned char Slot9(void* player, float x, float y, int a3, int a4,
                                unsigned char a5, int a6, int a7, int a8, int a9, int a10,
                                int a11);                                   // +0x24
    virtual void Slot10(float* x, float* y, void* map, int a4);            // +0x28
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual void Slot14(void* area, int x, int y, int a4, int a5, int a6, int a7,
                        int a8);                                            // +0x38
    unsigned char f4;             // +0x04 master type (0x50 building)
    char pad5[0x18 - 5];
    void* master_18;              // +0x18
    char pad1c[0x6c - 0x1c];
    unsigned char f6c;            // +0x6C
    char pad6d[0x1d0 - 0x6d];
    short annex_1d0[4];           // +0x1D0 annex type ids
    float annex_dx_1d8[4];        // +0x1D8
    float annex_dy_1e8[4];        // +0x1E8
    void Bounds_47AAE0(void* map, float x, float y, short* a, short* b, short* c, short* d,
                       int* e, short* f, short* g, int* h);
};
struct G68A0Player {
    char pad0[0x74];
    G68A0Type** types_74;         // +0x74
    char pad78[0x158 - 0x78];
    int f158;                     // +0x158
};

// 0x5C6BF0 — C_vt62C7CC (main view): draw the wall-placement ghosts for the
// type being placed (app +0x424) along the dragged line (RGE_View rect 0x5D4190,
// else the single snapped tile under the mouse): diagonals tile by tile
// (end frames 2, inner 3/4), otherwise an L of a long run and a short leg
// (frames 2 at the line ends, 0 along x, 1 along y), clipped to +0x24.
#include "types/gfx/C_cluster_460660.h"

// 0x5C73C0 — C_vt62C7CC (main view): place the building being positioned
// (app +0x424 type id, +0x426 frame). Needs 0x6542C0; off screen 7 it is the
// base 0x5E1070(x, y, 1). Picks the tile, snaps it (0x5E2690), lets the type
// object adjust the point (slot 10) and test it (slot 9), resets the app screen
// for `force` or type 0x26D, places through the player (0x59ED30) and, outside
// screen 0, rolls a random frame for multi-frame types. The app +0x424..+0x428
// stores go through an inline setter (the +0x428 byte is read back first).
// The 0x59ED30 arguments go through locals in the original's load order
// (g, pick.y, pick.x, frame); that alone fixed every later register role.
extern "C" int __cdecl rand(void);
class G73C0Type {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual char Slot9(void* player, float x, float y, int a3, int a4, unsigned char a5,
                       int a6, int a7, int a8, int a9, int a10, int a11);  // +0x24
    virtual void Slot10(float* x, float* y, void* map, int a4);        // +0x28
    char pad4[0x10 - 4];
    short id_10;                  // +0x10
    char pad12[0x18 - 0x12];
    RGE_Master_Static_Object* master_18;       // +0x18
    char pad1c[0x6c - 0x1c];
    unsigned char f6c;            // +0x6C
};
static inline void SetPlaceSel_5C73C0(TRIBE_Game* g, short id, unsigned char c, short frame)
{
    g->field_424 = id;
    g->field_428 = c;
    g->field_426 = frame;
}

// 0x5C7570 — C_vt62C7CC (main view): finish a wall/line drag from (x0, y0) to
// (x1, y1) for the type being placed (app +0x424). App mode 7 (editor): draw it
// with 0x5C7740 as one diagonal or as two straight legs (longer axis first);
// other modes: the player places it (0x59EE50), `reset` resets the app screen.
// Then clear the drag outline (0x5D40F0) and redraw.
extern "C" int __cdecl abs(int v);

// 0x5C7A00 — C_vt62C7CC (main view) hit list: the RGE_View hits (0x5D9B00) plus,
// when room is left, the object near (x, y) (0x5C7AB0) at level 4 prio 10.
struct G7AB0Obj {
    int f0;
    int id_4;               // +0x04
    RGE_Master_Static_Object* type_8;      // +0x08
    char padc[0x38 - 0xc];
    float x_38;             // +0x38
    float y_3c;             // +0x3c
};

// 0x5C7AB0 — C_vt62C7CC (main view, a RGE_View): object near screen (x, y).
// Picks the tile under the cursor (Pick mode 0x28); if its terrain is one of
// 7/8/0x1D/0x1E/0x1F, scans the 5x5 tiles around it for an object of type
// 0x32 or 0x165 whose tile footprint covers the picked tile. Note `yy <= h`
// (original off-by-one).
// WIP: only diff is the tile address in the inner loop: original
// `mov eax,[rowp]; mov eax,[eax]; add eax,edx; mov cl,[eax+0xd]`, ours copies
// the offset first (`mov eax,edx; mov ebp,[ecx]; mov cl,[eax+ebp+0xd]; add eax,ebp`).
struct G7AB0Tile {          // 28 bytes
    char pad0[5];
    unsigned char terrain_5;   // +0x05
    char pad6[0xd - 6];
    unsigned char count_d;     // +0x0d
    char pade[0x14 - 0xe];
    G7AB0Obj** objs_14;        // +0x14
    char pad18[0x1c - 0x18];
};

// 0x5C7E60 — C_vt62C7CC (main view): keyboard/edge map scrolling. Reads the
// keyboard, maps hotkey group 2 entries 0..7 (via 0x5C84A0) plus the edge-scroll
// globals to dx/dy, scales the step by elapsed time / world scroll rate and moves
// the view through 0x4ACA30; redraws itself and +0x8b0 when it scrolled.
// WIP: matches byte-for-byte except one instruction's position: the original
// computes elapsed = now - last_8c4 before the `scrolling_8c8` test and copies
// `now` to edi after both field loads; VC6 sinks the subtraction into the else
// unless last_8c4 is volatile, and with volatile it emits `mov edi,eax` before
// the loads (orig: load 8c4, load 8c8, mov edi,eax, sub). Without volatile
// the mov lands right (after both loads) but the sub sinks; local copies of
// both fields, a volatile 8c8, `now -= last` forms: no exact form.
#include "app/ProgInfo.hpp"   // folded: G7E60World
struct G7E60Wnd {
    int f0;
    void* hwnd_4;           // +0x4
};
#include "app/C_vt61DF78.hpp"   // folded: G7E60Game
extern int g_G7E60_7715D8;   // 0x7715D8 edge-scroll active
extern int g_G7E60_7715DC;   // 0x7715DC edge-scroll direction

// 0x5C84A0 — C_vt62C7CC (main view): is hotkey (group, idx) held? Looks the
// key up in the hotkey grid (game +0x10A4, 0x472E50); edge scroll counts as
// held. `if (..) return 1; return 0;` gives the seta (a bare `>` gives sbb/neg).
#include "ui/C_cluster_472E50.hpp"

// ---- from Source/engine-late/C_vt62D080.cpp
// TRIBE_Main_View — main game view (vtable 0x62D080). Moved out of
// free_engine-late.cpp: its edge-scroll body only matches in a TU of its own.
#include "Function.hpp"
#include "engine-late/C_vt62D080.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x5DF040 — main game view (vtable 0x62D080, called from its slot-19 update
// 0x5DF020): mouse edge-scrolling. In game modes 4..7 with edge scroll enabled
// (cfg+0x8C0), our window foreground and no mouse button held, scrolls the world
// view (+0x10C, 0x4ACA30) by an elapsed-time step clamped to cfg+0x8D0 (double
// for vertical), redraws, and returns the scrolling flag (+0x8B8).
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_

#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
#include "ui/C_cluster_49F630.hpp"   // the panel system 0x66EA48
#include "ui/C_vt621F6C.hpp"     // +0x8B0 child panel (slot 8 redraw)
#include "ui/C_vt6213C0.hpp"   // folded: E5E2Map
#include "sim/C_cluster_525610.hpp"   // folded: E5DFAttr10, T48C330Gfx, T48CE80Gfx, T52F850Target, T53ECA0Task
// 0x526430
#include "app/C_vt61DDB0.hpp"   // folded: E5DFAttr18, Spr533A80, T5336C0Sprites
#include "engine-late/C_vt62D238.hpp"   // folded: E5E2Table, T5E10World
#include "engine-late/C_visgrid.hpp"   // folded: E5DFMap88, Map5671F0, S47A080Visible, T436DD0Vis, T544AE0Vis, T5A02F0Vis, ZMap55F200, Zone55D580, Zone55E710

// 0x5DEFD0 — main game view destructor: vtable 0x62D080, drop the marker
// objects (0x5E2850), then the RGE_View base destructor 0x5D2230.

// 0x5DF370 — main game view slot 77 (+0x134): arrow-key scrolling. In game
// modes 4..7 with our window foreground and the +0x78 flag set: on screen 0x12
// each held arrow moves the +0x10C world's +0x1A4 object (slot +0x38) by
// cfg+0x8DC; otherwise the arrows scroll the world (0x4ACA30) by an elapsed-
// time step clamped to cfg+0x8D8 (double for vertical), as 0x5DF040 does for
// the mouse. Redraws this view and +0x8B0 when anything moved.

// Main game view (0x62D080) input/mouse slot overrides. One local view: slots
// 8 (+0x20 set redraw), 63 (+0xFC 0x5E0F30), 64 (+0x100 0x5E0F80), 65 (+0x104).

// Main game view (0x62D080) helpers 0x5E2690..0x5E2850: point clamp to the
// map, the RGE_View +0x36C 0x14-byte table, and the ten +0x8D0 marker objects
// (with their type ids at +0x8F8, next slot +0x920) made through the object
// table's +0x70 manager.

// 0x5DF7F0 — slot 37 (+0x94, button up) base: in game modes 4..7 (no
// 0x41F660 hold), by screen: 18 select the picked unit and warp the cursor to
// its box (slot +0xFC code 4); 1 place for the selected player (its +0x74
// controller, else gaia's); 9/10/19/22 drop the selection (screen 19 resets
// the game screen) then slot +0xFC code 9; 2/3/17 drop it and 21: code 3;
// 24 notify the +0x40 owner (0x19 unit / 0x1A point + 0x5D40F0 box); 15 the
// garrison pick: record the unit (+0x178) and its four +0x1C8 riders (+0x17C)
// at the lowest level, select them (game slot 4 (8, 1)) and code 9; others
// capture the mouse.
#ifndef MATCHED_NATIVE
#include "app/C_vt61DDB0.hpp"
#include "sim/C_cluster_525610.hpp"
#define CTLS_5DF7F0(p) (((T5DF7Ctl **)(p)->kinds_74))
#endif

// 0x5DFF50 — slot 40 (left button down) base: in game modes 4..7. With
// +0x16C set: cancel (slot +0x104; on screen 0x15 re-run the +0x148 box), then
// screen 0 notifies the +0x40 owner (code 0) in multiplayer state 5, screen 8
// clicks (slot +0x11C) and in state 1 drops the five +0x178 units and the
// +0x8CC unit. Otherwise release the capture; with a modifier on screens
// other than 7/0x15 toggle/add the picked unit; then by screen: 4/5 click
// slots, 7/8 click (8 also drops the units), 14/23 pick + level test, 16/17
// owner notifications, 20 the unit's +0x80 action, 0/6 the select click
// (double click on the same point keeps the selection), with marker 0xB92 for
// a shift-click on the map.
// WIP: full size, two local diffs left. (1) case 0/6 (+0x8E0 == 2) select arm:
// the original's `nsel <= 1` jle goes straight to the Unsel call (ecx already
// = player) and reloads pick.obj into eax before `mov ecx, player; push 1;
// push eax`; ours re-enters at the `mov ecx, player` and pushes pick.obj from
// ecx. (2) the foreign-unit arm (0x5E093B) reloads pick.obj into ebx before
// the visibility test, ours reuses ebx (4 bytes short). Tried: nested ifs,
// goto join, a player local, combined/split visibility conditions, a fresh
// mode local; batch 44: goto into the else arm, swapped arms, second names
// for 0x4AD800/0x4AD5A0 in either arm (no change at all). The `goto notify5/state5` pair reproduces the original's jump
// into case 0's multiplayer tail.
// W9 (103, all but ~6 are reloc/branch-offset noise): (1) nested `if (nsel > 1)`
// with a duplicated Unsel+Sel else arm: not cross-jumped (172); (2) an inline
// Vis(this, &pick) helper: no change; b95/visibility folded into one positive
// `if`: 136.
// logic-check 2026-12-17: callee flag was a real logic bug; original calls
// GetKeyState (0x61c2c0) with push 0x12, ours called GetAsyncKeyState
// (0x61c2b8); fixed declaration and both calls (also the matched 0x5E0C90 in
// this TU, whose original also calls GetKeyState). Immediate flags +0xb and
// +0xb080706 are junk decoded from the switch jump table after 0xbb8.

// 0x5E0C90 — slot 45 (right button down) base: in game modes 4..7; with
// +0x16C set cancel (slot +0x104); release the capture; on screen 0x14 run
// the picked object's +0x80 action; otherwise (no 0x41F660 hold, mouse state
// 1/2): with config +0x8E0 == 2 on screen 0 select (slot +0x120, Alt) or,
// with `shift`, move the player view to the picked point and drop marker
// 0xB92; screen 0x15 resets the box; else clear the markers / selection.

// 0x5E1070 — slot 71 (+0x11C): click at (x, y) on the map. Picks the map
// point (0x5E1A50 mode 0x28), clamps it and runs the selected player's
// controller (+0x74[+0x424]) prepare (+0x28) and command (+0x24). Result 0:
// screen 1 places through the player's +0xC8 (game slot 4 when `notify`);
// screen 8 moves the +0x178 unit (and the four +0x17C units by the same
// offset) in state 1, else creates one (+0xA4), applies the type's variant
// and random frame, records the selection; redraws (2 when the unit's level
// is 0). Result 9 on screen 8: the new unit (+0xA4) targets the clicked unit
// (+0x1C4 of a 0x50-class one) and returns 9.
#ifndef MATCHED_NATIVE
#include "ui/C_vt621200.hpp"   // folded: T5E10Type
#define GAME_5E1070 ((T5E10Game*)g_game_6645c4->CurrentPlayer_41F840())
#endif

// 0x5E2370 — player command +0xB4 at the picked map point (mode 0x2A),
// unless the pick hit the 0x32 class; a successful command drops marker
// 0xB91 there. Then game slot 4. (Only with 0x6542C0 and a mouse position.)

#undef CTLS_5DF7F0
#undef GAME_5E1070

// ---- from Source/ui/C_pnl_btn.cpp
#include "ui/C_pnl_btn.hpp"
#include "ui/C_vt621F6C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_47DA00.hpp"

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

#include "sim/C_cluster_520720.hpp"   // the +0x154 sound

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

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C5330)
C_vt62C7CC_Ctor_5C5330::C_vt62C7CC_Ctor_5C5330()
{
    *(int*)this = 0x62c7cc;
    ((C_cluster_443970*)this)->Reset_5C53B0();
}
#endif

MATCH_FUNC(0x5C5380)
C_vt62C7CC* C_vt62C7CC::D_5C5380(int flags)
{
    ((Td5c53a0*)this)->Other_5c53a0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5C53A0)
void __cdecl sub_5C53A0()
{
    sub_5DEFD0();
}

MATCH_FUNC(0x5C53B0)
void C_cluster_443970::Reset_5C53B0()
{
    for (int i = 0; i < 10; i++) {
        arr_924[i] = 0;
        arr_94C[i] = 0;
    }
    field_974 = 0;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C53E0)
void C_vt62C7CC::Flare_5C53E0(float x, float y)
{
    if (count_974 < 9) {
        x_924[count_974] = x;
        y_94c[count_974] = y;
        count_974++;
        Mark_5E2760(0xb92, x, y, 0, 0, 0);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C5440)
void C_vt62C7CC::Waypoint_5C5440(float x, float y)
{
    x_924[count_974] = x;
    y_94c[count_974] = y;
    count_974++;
    ClearMarks_5E2850();
    if (!world_10c->Path_EC((unsigned char)count_974, x_924, y_94c))
        g_game_6645c4->PlaySound_4222C0(3, 0, 0);
    else
        Mark_5E2760(0xb91, x, y, 0, -1, 1);
    g_game_6645c4->slot_004(0, 0);
}
#endif

// 0x5C5500 — clear the view's live markers, then run the game object's
// slot +0x10 (main tick callback) with (0,0).
MATCH_FUNC(0x5C5500)
void TRIBE_Main_View::ClearMarkers_5C5500()
{
    ClearMarks_5E2850();
    g_game_6645c4->slot_004(0, 0);
}

// 0x5C5520 — slot 37: in game modes 4..7 (and 0x41F660 clear), on screen 0x7C
// clear the world selection (redraw) and run slot 63 code 9; then the
// 0x62D080 base 0x5DF7F0.
MATCH_FUNC(0x5C5520)
int C_vt62C7CC::Slot37_5C5520(int a, int b, int c, int d)
{
    int mode = g_game_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (g_game_6645c4->Hook_41F660(0))
        return 0;
    if (g_game_6645c4->game_state_1DC == 0x7c) {
        if (world_10c->f1a4) {
            world_10c->SelectClear_4AD800();
            SetRedraw(1);
        }
        Slot63(9, a, b, c, d);
    }
    return Slot37_5DF7F0(a, b, c, d);
}

// 0x5C55D0 — slot 40: in game modes 4..7, 0x5C56B0 code 1, else the base 0x5DFF50.
MATCH_FUNC(0x5C55D0)
int C_vt62C7CC::Slot40_5C55D0(int a, int b, int c, int d)
{
    int mode = g_game_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (int r = M_5C56B0(1, a, b, c, d))
        return r;
    return Slot40_5DFF50(a, b, c, d);
}

// 0x5C5640 — slot 45: in game modes 4..7, 0x5C56B0 code 1, else the base 0x5E0C90.
MATCH_FUNC(0x5C5640)
int C_vt62C7CC::Slot45_5C5640(int a, int b, int c, int d)
{
    int mode = g_game_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (int r = M_5C56B0(1, a, b, c, d))
        return r;
    return Slot45_5E0C90(a, b, c, d);
}

#ifndef MATCHED_NATIVE
// 2026-12-21 (wave 6, 122 -> 96): no `sel` local in case 0x6f: `world_10c->f1a4` read at the test, the
// type switch and the first Find_130 (greedy unname sweep; the later Finds already read it so).
// wave 7 2026-12-22 (96 -> 85): case 0x6f's `if (!obj) { Hits_114 scan } else if (building) obj = ..`
// (the original lays the hit-scan inline and the building redirect out of line, `jne`). Left: the
// type switch's `case 0xc` shares the default body in the original (one 0x128 block; `case 0xc:
// default:` gives that but rotates the rr picks from case 0x64 on: 99); case 0x64's Pick-fail path
// jumps into the shared PlaySound(3) tail (pickdiff: the original makes one more pick there); goto
// forms of that path: 106..181.
// 2026-12-23 wave 10 (85): the gather-point arm's `pick.x = X_5C56B0(obj)` copies are fld/fstp in ours, two
// integer movs (two rr picks) in the original; direct `obj->world_x_38` reads give the movs but shift the whole
// rr phase (154; E5's accgreedy from there: 111). The `!obj && Pick != 0x33` fail tail jumps into the
// PlaySound(3) block's slot_004 tail in the original; ours keeps it inline (jumps.sh: L1102 merges n=1, the
// copies' registers differ); the guard written first (`if (!obj && Pick(..) != 0x33) {slot_004; return 1;}`)
// is normalised (same bytes).
// 2026-12-23 wave 11 (85 -> 76): Find_130's world argument read plainly (accessor dropped). Copies of case 0x64's
// fail path, status/nested forms of case 0x6f, direct x/y reads: 91 and up. Left: one more rr pick on the 0x64 fail path.
// 2026-12-23 wave 11 (76): joint grid over the whole body (1130 compiles): nothing below 76.
WIP_FUNC(0x5C56B0)
int C_vt62C7CC::M_5C56B0(int code, int x, int y, int c, int d)
{
    int mode = g_game_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (g_game_6645c4->Hook_41F660(0))
        return 0;
    int scr = g_game_6645c4->game_state_1DC;
    G62C7CCPick pick;
    RGE_Action_Object* obj;
    switch (scr) {
    case 7:
        if (g_game_6645c4->field_1E0 != 0x65)
            return 0;
        ((TPanel*)this)->Hook_4A1CD0();
        Click_5C7840(x, y);
        return 1;
    case 0x70:
        ((TPanel*)this)->Hook_4A1CD0();
        Click_5C7840(x, y);
        return 1;
    case 0x64:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) != 0x33) {
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
                g_game_6645c4->slot_004(0, 0);
                return 1;
            }
            Snap_5E2690(&pick);
            for (int i = 0; i < world_10c->count_24c; i++) {
                obj = world_10c->sel_1a8[i];
                if (obj && ((RGE_Master_Combat_Object*)obj->master_08)->type_04 >= 0x46 && obj->AI_52BDA0()) {
                    RGE_Master_Combat_Object* t = ((RGE_Master_Combat_Object*)obj->master_08);
                    float dist = obj->Dist_52B510(pick.x, pick.y, 0);
                    if (dist < t->min_range_158) {
                        g_game_6645c4->slot_017(0xbfb, world_10c->id_9c);
                        break;
                    }
                    if (dist > t->max_range_134 && (float)obj->GetSpeed_48E2D0() == 0.0f) {
                        g_game_6645c4->slot_017(0xbfc, world_10c->id_9c);
                        break;
                    }
                }
            }
            float tmp1 = pick.x;
            if (world_10c->Cmd_59F030(pick.x, pick.y))
                Mark_5E2760(0xb91, tmp1, pick.y, 0, -1, 1);
            else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x66:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            if (!Order_120(x, y, 0, 0x69, 0))
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x65:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            if (!Order_120(x, y, 0, 0x68, 0))
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        break;
    case 0x67:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            if (!Order_120(x, y, 0, 7, 0))
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x6e:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            obj = Find_130(x, y, 0, -1, 0, 0, 0, 0);
            if (obj && world_10c->Cmd_59F500(obj)) {
                int id = obj->id_04;
                if (((RGE_Master_Combat_Object*)obj->master_08)->type_04 == 0x50 && (obj = ((TRIBE_Building_Object*)obj)->host_1c4) != 0)
                    id = obj->id_04;
                Flash_5D3AA0(id, 0x5dc, 2, 2);
            } else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x68:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            obj = Find_130(x, y, 0, 0x6a, 0, 0, 0, 0);
            if (obj && world_10c->Cmd_59F2A0(obj)) {
                int id = obj->id_04;
                if (((RGE_Master_Combat_Object*)obj->master_08)->type_04 == 0x50 && (obj = ((TRIBE_Building_Object*)obj)->host_1c4) != 0)
                    id = obj->id_04;
                Flash_5D3AA0(id, 0x5dc, 2, 2);
            } else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x71:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            obj = Find_130(x, y, 0, 3, 0, 0, 0, 0);
            if (obj) {
                if (((RGE_Master_Combat_Object*)obj->master_08)->type_04 == 0x50 && ((TRIBE_Building_Object*)obj)->host_1c4)
                    obj = ((TRIBE_Building_Object*)obj)->host_1c4;
                if (world_10c->Cmd_59F400(obj))
                    Flash_5D3AA0(obj->id_04, 0x5dc, 2, 2);
                else
                    g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            } else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x69:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                if (world_10c->Cmd_59F490(pick.x, pick.y))
                    Mark_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
                else
                    g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            } else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x82:
    case 0x83:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                void* objs;
                int n;
                if (((C_vt622368_VT*)world_10c)->GetSelected_A8(&objs, &n, -1, -1, -1, -1, scr == 0x83, 0)) {
                    if (scr == 0x83)
                        ((G7840Cmd*)map_108->sim_68)->SendUnload_58E5E0((void**)objs, n, pick.x, pick.y, 1,
                                                  g_game_6645c4->field_1E0);
                    else
                        ((G7840Cmd*)map_108->sim_68)->SendUnload_58E5E0((void**)objs, n, pick.x, pick.y, 0, -1);
                    Mark_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
                } else
                    g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            } else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            if (world_10c->f1a4 && Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                char st = 0;
                switch (scr) {
                case 0x84: st = 3; break;
                case 0x85: st = 4; break;
                case 0x86: st = 5; break;
                case 0x87: st = 6; break;
                }
                ((G7840Cmd*)map_108->sim_68)->SendUnload_58E5E0((void**)&world_10c->f1a4, 1, pick.x, pick.y, st,
                                          g_game_6645c4->field_1E0);
                Mark_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
            } else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
        }
        g_game_6645c4->slot_004(0, 0);
        return 1;
    case 0x6b:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            obj = Find_130(x, y, 0, 0xd, 0, 0, 0, 0);
            if (obj && world_10c->Cmd_E4(obj)) {
                int id = obj->id_04;
                if (((RGE_Master_Combat_Object*)obj->master_08)->type_04 == 0x50 && (obj = ((TRIBE_Building_Object*)obj)->host_1c4) != 0)
                    id = obj->id_04;
                Flash_5D3AA0(id, 0x5dc, 2, 2);
            } else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x6a:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            obj = Find_130(x, y, 0, 2, 1, 0, 0, 0);
            if (obj && world_10c->Cmd_E8(obj)) {
                int id = obj->id_04;
                if (((RGE_Master_Combat_Object*)obj->master_08)->type_04 == 0x50 && (obj = ((TRIBE_Building_Object*)obj)->host_1c4) != 0)
                    id = obj->id_04;
                Flash_5D3AA0(id, 0x5dc, 2, 2);
            } else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x6c:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                if (world_10c->Cmd_F0(pick.x, pick.y))
                    Mark_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
                else
                    g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            } else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    case 0x6d:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            if (d && count_974 < 9) {
                if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                    Snap_5E2690(&pick);
                    Flare_5C53E0(pick.x, pick.y);
                    return 1;
                }
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
                return 1;
            }
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                Waypoint_5C5440(pick.x, pick.y);
                return 1;
            }
            g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            ClearMarkers_5C5500();
        }
        return 1;
    case 0x6f:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            if (world_10c->f1a4) {
                void* t;
                void* alt1 = 0;
                void* alt2 = 0;
                int hit;
                switch (world_10c->f1a4->master_08->id_10) {
                case 0x6d: t = world_10c->types_74[0x53]; break;
                case 0x2d:
                    t = world_10c->types_74[0xd];
                    alt1 = world_10c->types_74[0x15];
                    alt2 = world_10c->types_74[0x11];
                    break;
                case 0x68: t = world_10c->types_74[0x7d]; break;
                case 0x65: t = world_10c->types_74[0x1c0]; break;
                case 0x57: t = world_10c->types_74[4]; break;
                case 0x31: t = world_10c->types_74[0x23]; break;
                case 0x52: t = world_10c->types_74[8]; break;
                case 0x54: t = world_10c->types_74[0x80]; break;
                case 0xc: t = world_10c->types_74[0x4a]; break;
                default: t = world_10c->types_74[0x4a]; break;
                }
                obj = Find_130(x, y, &hit, -1, 0, t, world_10c->f1a4, 1);
                if (!obj && alt1)
                    obj = Find_130(x, y, &hit, -1, 0, alt1, world_10c->f1a4, 1);
                if (!obj && alt2)
                    obj = Find_130(x, y, &hit, -1, 0, alt2, world_10c->f1a4, 1);
                if (!obj) {
                    int cnt = Hits_114(x, y, 10, 0x1e, 0xf, 4, 1);
                    if (cnt > 0) {
                        int selId = world_10c->f1a4->id_04;
                        for (int i = 0; i < cnt; i++) {
                            int id = g_view_hits_771f08[i].id;
                            RGE_Action_Object* o = map_108->GetObject_5EA420(id);
                            if (o && ((RGE_Master_Combat_Object*)o->master_08)->type_04 == 0x50 && ((TRIBE_Building_Object*)o)->host_1c4)
                                id = ((TRIBE_Building_Object*)o)->host_1c4->id_04;
                            if (id == selId) {
                                int lv = g_view_hits_771f08[i].level;
                                if (lv == 1 || lv == 2)
                                    obj = world_10c->f1a4;
                                break;
                            }
                        }
                    }
                } else if (((RGE_Master_Combat_Object*)obj->master_08)->type_04 == 0x50 && ((TRIBE_Building_Object*)obj)->host_1c4)
                    obj = ((TRIBE_Building_Object*)obj)->host_1c4;
                if (obj || Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                    void* objs;
                    int n;
                    Snap_5E2690(&pick);
                    if (((C_vt622368_VT*)world_10c)->GetSelected_A8(&objs, &n, 3, -1, -1, -1, 0, 0)) {
                        if (obj) {
                            if (!hit || (float)obj->GetSpeed_48E2D0() <= 0.0f)
                                goto special;
                            pick.x = X_5C56B0(obj);
                            pick.y = Y_5C56B0(obj);
                        }
                        ((G7840Cmd*)map_108->sim_68)->SendGatherPoint_58E7D0((void**)objs, n, -1, pick.x, pick.y);
                        Mark_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
                        if (g_game_sound_id_740680) {
                            ((C_cluster_5247B0*)map_108->obj_70)->Move_5247B0(g_game_sound_id_740680, pick.x, pick.y, -1.0f);
                            ((C_cluster_5247B0*)map_108->obj_70)->M_5247E0(g_game_sound_id_740680, 1);
                        }
                    common:
                        g_game_6645c4->PlaySound_4222C0(0x1a, 0, 0);
                        SetRedraw(1);
                    } else
                        g_game_6645c4->PlaySound_4222C0(3, 0, 0);
                    g_game_6645c4->slot_004(0, 0);
                    return 1;
                special:
                    if (g_game_6645c4->field_1E0 == 1 && obj->selected_36 & 1) {
                        ((G7840Cmd*)map_108->sim_68)->SendGatherPoint_58E7D0((void**)objs, n, -1, -1.0f, -1.0f);
                        if (g_game_sound_id_740680)
                            ((C_cluster_5247B0*)map_108->obj_70)->M_5247E0(g_game_sound_id_740680, 0);
                    } else {
                        ((G7840Cmd*)map_108->sim_68)->SendGatherPoint_58E7D0((void**)objs, n, obj->id_04, obj->world_x_38, obj->world_y_3c);
                        Flash_5D3AA0(obj->id_04, 0x5dc, 2, 2);
                        if (g_game_sound_id_740680) {
                            ((C_cluster_5247B0*)map_108->obj_70)->Move_5247B0(g_game_sound_id_740680, obj->world_x_38, obj->world_y_3c,
                                                           obj->world_z_40);
                            ((C_cluster_5247B0*)map_108->obj_70)->M_5247E0(g_game_sound_id_740680, 1);
                        }
                    }
                    goto common;
                }
                g_game_6645c4->slot_004(0, 0);
                return 1;
            }
        }
        return 1;
    case 0x88:
        ((TPanel*)this)->Hook_4A1CD0();
        if (mode_f0 == 1 || mode_f0 == 2) {
            ClearMarks_5E2850();
            if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Snap_5E2690(&pick);
                ((G7840Cmd*)map_108->sim_68)->SendFlare_58E700((short)world_10c->id_9c,
                                          (unsigned char)g_comm_handler_664520->GetMe_42D470(), -1, pick.x, pick.y);
                Mark_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
            } else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            g_game_6645c4->slot_004(0, 0);
        }
        return 1;
    default:
        return 0;
    }
    return 1;
}
#endif

MATCH_FUNC(0x5C66F0)
int C_vt62C7CC::Slot41_5C66F0(int x, int y, int ctrl, int shift)
{
    G62C7CCPick pick;
    if (g_game_6645c4->game_state_1DC == 0 && Pick_5E1A50(0x29, 1, x, y, &pick, 0, 1) == 0x34) {
        unsigned char k = ((G66F0Obj*)pick.obj)->type_8->interaction_mode_95;
        if ((k == 4 || k == 3) && ((G66F0Obj*)pick.obj)->owner_c == world_10c
            && ((G66F0Obj*)pick.obj)->type_8->cls_16 != 0x1b) {
            if (!ctrl && !shift)
                world_10c->SelectClear_4AD800();
            world_10c->Add_4AD680((G66F0Obj*)pick.obj, 0);
            RGE_Master_Static_Object* t = ((G66F0Obj*)pick.obj)->type_8;
            unsigned char cls = t->interface_kind_97;
            short id = t->id_10;
            if (cls != 3)
                cls = 0xff;
            G66F0List* l = world_10c->sel_78;
            G66F0Obj** p = l->items_4;
            int n = l->count_8;
            for (int i = 0; i < n; i++) {
                G66F0Obj* e = p[i];
                if (e->type_8->id_10 == id || e->type_8->interface_kind_97 == cls) {
                    if (Visible_5DB240(e->id_4, 0))
                        world_10c->Add_4AD680(e, 0);
                }
            }
            world_10c->Add_4AD680((G66F0Obj*)pick.obj, 0);
            if (g_game_6645c4->field_1E0 == 5) {
                if (parent_40) {
                    parent_40->Notify_C4(this, 0, 0, 0);
                    SetRedraw(1);
                }
                g_game_6645c4->slot_004(0, 5);
            }
            return 1;
        }
    }
    return 0;
}

#pragma function(strcpy)
#pragma function(strlen)
MATCH_FUNC(0x5C6880)
int TButtonPanel::RightDblClick_5C6880(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return 0;
}

#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)
MATCH_FUNC(0x5C6890)
int TRIBE_Screen_Options::Nop_5C6890(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    return 0;
}

MATCH_FUNC(0x5C68A0)
void C_vt62C7CC::Draw_5C68A0()
{
    Preview_5D5210();
    short sel = g_game_6645c4->field_424;
    if (sel == -1)
        return;
    G68A0Type* t = ((G68A0Player*)g_game_6645c4->CurrentPlayer_41F840())->types_74[sel];
    if (!t || t->f4 != 0x50)
        return;
    short* ann = t->annex_1d0;
    int i;
    for (i = 0; i < 4; i++)
        if (ann[i] != -1)
            break;
    TMousePt41F780 pt;
    g_game_6645c4->M_41F7F0(&pt);
    if (pt.x < left_90 || pt.x > right_98 || pt.y < top_94 || pt.y > bottom_9c)
        return;
    G62C7CCPick pick;
    if (Pick_5D5BD0(0x28, 0, pt.x - left_90, pt.y - top_94, &pick, 0) != 0x33)
        return;
    t->Slot10(&pick.x, &pick.y, map_108, 1);
    int sx, sy;
    if (!Screen_5D6000((int)pick.x, (int)pick.y, &sx, &sy, 1))
        return;
    short b10, b12, b14, b16, b18, b1a;
    int b2c, b30;
    t->Bounds_47AAE0(map_108, pick.x, pick.y, &b10, &b1a, &b18, &b12, &b2c, &b16, &b14, &b30);
    short ok = t->Slot9(g_game_6645c4->CurrentPlayer_41F840(), pick.x, pick.y, 0, 1, t->f6c, 0, 1, 1, 1, 0, 0);
    g_shape_draw_flags_74079c = 1;
    if (!ok)
        g_shape_draw_flags_74079c = 5;
    else {
        unsigned int v = (map_108->world_time_10 >> 7) & 7;
        if (v < 4)
            v += 0x24;
        else
            v = 0x2c - v;
        g_shape_draw_flags_74079c = (v << 4) | 9;
    }
    sx += (b10 - (short)b2c) / 2 + b2c;
    sy += (b12 - (short)b30) / 2 + b30;
    for (i = 0; i < 4; i++) {
        if (t->annex_1d0[i] == -1)
            continue;
        G68A0Type* at = ((G68A0Player*)g_game_6645c4->CurrentPlayer_41F840())->types_74[t->annex_1d0[i]];
        if (!at || !at->master_18)
            continue;
        int w = tile_w_118;
        float a = w * t->annex_dy_1e8[i];
        int x = (int)(a + w * t->annex_dx_1d8[i] + (short)sx);
        int h = tile_h_11a;
        float b = -h * t->annex_dx_1d8[i];
        int y = (int)(b + h * t->annex_dy_1e8[i] + (short)sy);
        g_shape_draw_key_7407a0 = (short)y;
        at->Slot14(area_20, x, y, ((G68A0Player*)g_game_6645c4->CurrentPlayer_41F840())->f158, 0, 0, 0, 0);
    }
    g_shape_draw_flags_74079c = 0;
}

// 0x5C6BD0 — C_vt62C7CC (main view) draw: the main-game-view draw 0x5E0FC0,
// then the RGE_View overlay pass 0x5D5AB0 in game screen 0x7C.
MATCH_FUNC(0x5C6BD0)
void C_vt62C7CC::Draw_5C6BD0()
{
    Draw_5E0FC0();
    if (g_game_6645c4->game_state_1DC == 0x7c)
        Sub_5D5AB0();
}

MATCH_FUNC(0x5C6BF0)
void C_vt62C7CC::Wall_5C6BF0()
{
    short sel = g_game_6645c4->field_424;
    if (sel == -1)
        return;
    G68A0Type* t = ((G68A0Player*)world_10c)->types_74[sel];
    if (!t)
        return;
    area_20->SetClipRect_460660((int*)((char*)this + 0x24));
    int x1, x0, y1, y0;
    TMousePt41F780 pt;
    if (!GetRect_5D4190(&x0, &y0, &x1, &y1, 0)) {
        g_game_6645c4->M_41F7F0(&pt);
        if (!Slot51(pt.x, pt.y))
            return;
        G62C7CCPick pick;
        if (Pick_5E1A50(0x28, 0, pt.x - left_90, pt.y - top_94, &pick, 0, 1) != 0x33)
            return;
        Snap_5E2690(&pick);
        x0 = (int)pick.x;
        y0 = (int)pick.y;
        x1 = x0;
        y1 = y0;
    }
    int vcol = -1;
    int vlo = 0;
    int vhi = 0;
    int hrow = -1;
    int hhi = 0;
    int hlo = 0;
    int i, j;
    if (y0 == y1 && x0 == x1) {
        Ghost_5C7220(x0, y0, t, 2);
        area_20->SetClipRect_460660(0);
        return;
    }
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    if (dy == dx) {
        if (x1 < x0) {
            if (y1 < y0) {
                Ghost_5C7220(x1, y1, t, 2);
                for (i = x1 + 1, j = y1 + 1; i < x0; i++, j++)
                    Ghost_5C7220(i, j, t, 3);
                Ghost_5C7220(x0, y0, t, 2);
            } else {
                Ghost_5C7220(x0, y0, t, 2);
                for (i = x0 - 1, j = y0 + 1; i > x1; i--, j++)
                    Ghost_5C7220(i, j, t, 4);
                Ghost_5C7220(x1, y1, t, 2);
            }
        } else {
            if (y1 < y0) {
                Ghost_5C7220(x1, y1, t, 2);
                for (i = x1 - 1, j = y1 + 1; i > x0; i--, j++)
                    Ghost_5C7220(i, j, t, 4);
                Ghost_5C7220(x0, y0, t, 2);
            } else {
                Ghost_5C7220(x0, y0, t, 2);
                for (i = x0 + 1, j = y0 + 1; i < x1; i++, j++)
                    Ghost_5C7220(i, j, t, 3);
                Ghost_5C7220(x1, y1, t, 2);
            }
        }
        area_20->SetClipRect_460660(0);
        return;
    }
    if (dy >= dx) {
        vcol = x0;
        if (y1 > y0) {
            vlo = y0;
            vhi = y1;
        } else {
            vlo = y1;
            vhi = y0;
        }
        if (x0 < x1) {
            hrow = y1;
            hhi = x1;
            hlo = x0 + 1;
        } else if (x0 > x1) {
            hhi = x0 - 1;
            hrow = y1;
            hlo = x1;
        }
        if (hrow != -1 && hhi >= x0) {
            for (i = hhi; i >= hlo; i--)
                Ghost_5C7220(i, hrow, t, (i == x0 || i == x1) ? 2 : 0);
            for (j = vlo; j <= vhi; j++)
                Ghost_5C7220(vcol, j, t, (j == y0 || j == y1) ? 2 : 1);
        } else {
            for (j = vlo; j <= vhi; j++)
                Ghost_5C7220(vcol, j, t, (j == y0 || j == y1) ? 2 : 1);
            if (hrow != -1)
                for (i = hhi; i >= hlo; i--)
                    Ghost_5C7220(i, hrow, t, (i == x0 || i == x1) ? 2 : 0);
        }
    } else {
        hrow = y0;
        if (x1 > x0) {
            hhi = x1;
            hlo = x0;
        } else {
            hhi = x0;
            hlo = x1;
        }
        if (y0 < y1) {
            vcol = x1;
            vlo = y0 + 1;
            vhi = y1;
        } else if (y0 > y1) {
            vcol = x1;
            vlo = y1;
            vhi = y0 - 1;
        }
        if (vcol != -1 && vlo <= y0) {
            for (j = vlo; j <= vhi; j++)
                Ghost_5C7220(vcol, j, t, (j == y0 || j == y1) ? 2 : 1);
            for (i = hhi; i >= hlo; i--)
                Ghost_5C7220(i, hrow, t, (i == x0 || i == x1) ? 2 : 0);
        } else {
            for (i = hhi; i >= hlo; i--)
                Ghost_5C7220(i, hrow, t, (i == x0 || i == x1) ? 2 : 0);
            if (vcol != -1)
                for (j = vlo; j <= vhi; j++)
                    Ghost_5C7220(vcol, j, t, (j == y0 || j == y1) ? 2 : 1);
        }
    }
    area_20->SetClipRect_460660(0);
}

// 0x5C7220 — draw the placement ghost of type `t` on tile (tx, ty): cursor
// 0x74079C = 5 (blocked) or the facing cursor, then the type's slot 14 draw
// centred on its footprint with frame+1.
MATCH_FUNC(0x5C7220)
int C_vt62C7CC::Ghost_5C7220(int tx, int ty, G68A0Type* t, int frame)
{
    int sx, sy;
    float x, y;
    short b10, b12, b14, b16, b18, b1a;
    int b2c, b30;
    if (Screen_5D6000(tx, ty, &sx, &sy, 0)) {
        x = tx + 0.5f;
        y = ty + 0.5f;
        t->Bounds_47AAE0(map_108, x, y, &b10, &b1a, &b18, &b12, &b2c, &b16, &b14, &b30);
        if (!t->Slot9(world_10c, x, y, 0, 1, t->f6c, 0, 1, 1, 1, 0, 0))
            g_shape_draw_flags_74079c = 5;
        else {
            unsigned int v = (map_108->world_time_10 >> 7) & 7;
            if (v < 4)
                v += 0x24;
            else
                v = 0x2c - v;
            g_shape_draw_flags_74079c = (v << 4) | 9;
        }
        if (t->master_18) {
            sx += (b10 - (short)b2c) / 2 + b2c;
            sy += (b12 - (short)b30) / 2 + b30;
            g_shape_draw_key_7407a0 = (short)sy;
            t->Slot14(area_20, sx, sy, ((G68A0Player*)g_game_6645c4->CurrentPlayer_41F840())->f158, frame + 1, 0, 0, 0);
        }
    }
    g_shape_draw_flags_74079c = 0;
    return 1;
}

MATCH_FUNC(0x5C73C0)
char C_vt62C7CC::Place_5C73C0(int x, int y, int force)
{
    if (g_commands_enabled_6542c0) {
        if (g_game_6645c4->game_state_1DC != 7)
            return Click_5E1070(x, y, 1);
        G62C7CCPick pick;
        if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
            Snap_5E2690(&pick);
            int id = g_game_6645c4->field_424;
            if (id != -1) {
                G73C0Type* o = world_10c->types_74[id];
                if (o) {
                    o->Slot10(&pick.x, &pick.y, map_108, 0);
                    if (!o->Slot9(world_10c, pick.x, pick.y, 0, 1, o->f6c, 0, 1, 1, 1, 0, 0)) {
                        if (force || id == 0x26d)
                            g_game_6645c4->slot_004(0, 0);
                        TRIBE_Game* g = g_game_6645c4;
                        float py = pick.y;
                        float px = pick.x;
                        short fr = g->field_426;
                        if (world_10c->Place_59ED30(id, px, py, fr)) {
                            if (g_game_6645c4->game_state_1DC) {
                                short frame = 0;
                                if (o->master_18->fly_mode_70 & 4) {
                                    frame = (short)(rand() * o->master_18->border_terrain_b_5E / 32767);
                                    if (frame >= o->master_18->border_terrain_b_5E)
                                        frame = o->master_18->border_terrain_b_5E - 1;
                                }
                                SetPlaceSel_5C73C0(g_game_6645c4, (short)id, g_game_6645c4->field_428, frame);
                            }
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

MATCH_FUNC(0x5C7570)
int C_vt62C7CC::Wall_5C7570(int x0, int y0, int x1, int y1, int reset)
{
    int result = 0;
    if (!g_commands_enabled_6542c0)
        return 0;
    short id = g_game_6645c4->field_424;
    if (g_game_6645c4->gameMode_1D8 == 7) {
        if (id != -1) {
            void* type = world_10c->types_74[id];
            if (type) {
                int dx = abs(x1 - x0);
                int dy = abs(y1 - y0);
                if (dy == dx) {
                    Line_5C7740(world_10c, type, x0, y0, x1, y1);
                } else if (dy >= dx) {
                    Line_5C7740(world_10c, type, x0, y0, x0, y1);
                    if (x0 < x1)
                        Line_5C7740(world_10c, type, x0 + 1, y1, x1, y1);
                    else if (x0 > x1)
                        Line_5C7740(world_10c, type, x0 - 1, y1, x1, y1);
                } else {
                    Line_5C7740(world_10c, type, x0, y0, x1, y0);
                    if (y0 < y1)
                        Line_5C7740(world_10c, type, x1, y0 + 1, x1, y1);
                    else if (y0 > y1)
                        Line_5C7740(world_10c, type, x1, y0 - 1, x1, y1);
                }
                result = 1;
            }
        }
    } else {
        if (id != -1 && world_10c->types_74[id]) {
            if (world_10c->Wall_59EE50(id, x0, y0, x1, y1))
                result = 1;
        }
        if (reset)
            g_game_6645c4->slot_004(0, 0);
    }
    Outline_5D40F0(-1, -1, -1, -1);
    SetRedraw(1);
    return result;
}

// 0x5C7740 — place `type` on every tile of the straight/diagonal line
// (x0, y0)..(x1, y1) where the type's slot 9 test fails (player slot +0xA4).
MATCH_FUNC(0x5C7740)
void C_vt62C7CC::Line_5C7740(G62C7CCWorld* p, void* type, int x0, int y0, int x1, int y1)
{
    G73C0Type* t = (G73C0Type*)type;
    int dx, dy;
    if (x0 == x1)
        dx = 0;
    else
        dx = (x1 > x0) ? 1 : -1;
    if (y0 == y1)
        dy = 0;
    else
        dy = (y1 > y0) ? 1 : -1;
    int x = x0;
    int y = y0;
    for (;;) {
        float fx = x + 0.5f;
        float fy = y + 0.5f;
        if (!t->Slot9(p, fx, fy, 0, 1, t->f6c, 0, 1, 1, 1, 0, 0))
            ((C_vt622368_VT*)p)->Build_A4(t->id_10, fx, fy, 0, 1);
        if (x == x1 && y == y1)
            break;
        x += dx;
        y += dy;
    }
}

// 0x5C7840 — click with a building selected for placement: pick the tile,
// and if the type can't be placed there post 0xB91 and order the selection
// to the picked object (0x33, else 0x6D) via 0x58E4A0 mode 2.
// The +0x1A4 test has its own exit: both its arms then start with the
// g_game_6645c4 load, which VC6 hoists above the test (as the original does).
MATCH_FUNC(0x5C7840)
int C_vt62C7CC::Click_5C7840(int x, int y)
{
    ClearMarks_5E2850();
    if (!g_commands_enabled_6542c0) {
        g_game_6645c4->slot_004(0, 0);
        return 0;
    }
    G73C0Type* o;
    int id;
    if (!world_10c->f1a4) {
        g_game_6645c4->slot_004(0, 0);
        return 0;
    }
    if ((id = g_game_6645c4->field_424) != -1 && (o = world_10c->types_74[id])) {
        G62C7CCPick pick;
        if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
            Snap_5E2690(&pick);
            o->Slot10(&pick.x, &pick.y, map_108, 0);
            if (!o->Slot9(world_10c, pick.x, pick.y, 0, 1, o->f6c, 0, 1, 1, 1, (int)world_10c->f1a4, 0)) {
                Mark_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
                void* obj;
                int oid;
                if (((C_vt622368_VT*)world_10c)->GetSelected_A8(&obj, &oid, -1, 0x33, -1, -1, 0, 0)
                    || ((C_vt622368_VT*)world_10c)->GetSelected_A8(&obj, &oid, -1, -1, 0x6d, -1, 0, 0))
                    ((G7840Cmd*)map_108->sim_68)->SendUnitOrder_58E4A0(obj, oid, 2, 0, 0, pick.x, pick.y, -1);
                g_game_6645c4->slot_004(0, 0);
                return 1;
            }
        }
    }
    g_game_6645c4->slot_004(0, 0);
    return 0;
}

MATCH_FUNC(0x5C7A00)
int C_vt62C7CC::Hits_5C7A00(int x, int y, int lo, int hi, int slop, int max_level,
                                  int need_id)
{
    int n = Hits_5D9B00(x, y, lo, hi, slop, max_level, need_id);
    if (n < 64) {
        G7AB0Obj* o = FindNear_5C7AB0(x, y);
        if (o) {
            g_view_hits_771f08[n].id = o->id_4;
            g_view_hits_771f08[n].level = 4;
            g_view_hits_771f08[n].prio = 10;
            g_view_hits_771f08[n].s8 = 0;
            g_view_hits_771f08[n].sa = 0;
            n++;
        }
    }
    return n;
}

// 0x5C7A80 — C_vt62C7CC (main view): forwards all eight args to the RGE_View 0x5E1F30.
MATCH_FUNC(0x5C7A80)
int C_vt62C7CC::Thunk_5C7A80(int a, int b, int c, int d, int e, int f, int g, int h)
{
    return Find_5E1F30(a, b, c, d, e, f, g, h);
}

// height/rows re-read map_110 and the type id is re-read per compare (no
// cached `map`/`id` uses there): register weights then match (Scripts/permute.py).
MATCH_FUNC(0x5C7AB0)
G7AB0Obj* C_vt62C7CC::FindNear_5C7AB0(int x, int y)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    G62C7CCPick pick;
    if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 0) != 0x33)
        return 0;
    int tx = (int)pick.x;
    int ty = (int)pick.y;
    if (tx < 0)
        return 0;
    G62C7CCMap* map = map_110;
    int w = map->width_8;
    if (tx >= w || ty < 0)
        return 0;
    int h = map_110->height_c;
    if (ty >= h)
        return 0;
    G7AB0Tile** rows = map_110->rows_8e8c;
    unsigned char t = rows[ty][tx].terrain_5;
    if (t != 7 && t != 8 && t != 0x1d && t != 0x1e && t != 0x1f)
        return 0;
    for (int yy = ty - 2; yy <= ty + 2; yy++) {
        for (int xx = tx - 2; xx <= tx + 2; xx++) {
            if (xx < 0 || xx >= w || yy < 0 || yy > h)
                continue;
            G7AB0Tile* tile = &rows[yy][xx];
            int n = tile->count_d;
            for (int i = 0; i < n; i++) {
                G7AB0Obj* o = tile->objs_14[i];
                if (o->type_8->id_10 == 0x32 || o->type_8->id_10 == 0x165) {
                    int ox = (int)o->x_38;
                    int oy = (int)o->y_3c;
                    if (tx >= ox - 2 && tx <= ox + 1 && ty >= oy - 2 && ty <= oy + 1)
                        return o;
                }
            }
        }
    }
    return 0;
#endif
}

// 0x5C7C90 — slot 61 (can select object?): always when the map's +0x8ECE flag
// is clear or the object type is 0x2D/0x54, else the base 0x5EA410.
MATCH_FUNC(0x5C7C90)
int C_vt62C7CC::Slot61_5C7C90(RGE_Action_Object* o)
{
    if (!map_110->f8ece)
        return 1;
    if (o) {
        short id = o->master_08->id_10;
        if (id == 0x2d || id == 0x54)
            return 1;
    }
    return Base_5EA410(o);
}

// 0x5C7CE0 — slot 62: cursor/action class for an object under mode m (1..3).
// Types 0x32/0x165 give 2; else by the type's +0x95 class (0x4F/0xEA..0xEC
// count as 3), the object's +0x48 state and the type's +0x97 byte. Switch
// cases in body order (4, 3, 2); case 2 falls into the default `r = 1`.
MATCH_FUNC(0x5C7CE0)
int C_vt62C7CC::Slot62_5C7CE0(RGE_Action_Object* o, int m)
{
    RGE_Master_Combat_Object* t = ((RGE_Master_Combat_Object*)o->master_08);
    short id = t->id_10;
    if (id == 0x32 || id == 0x165)
        return 2;
    unsigned char cls = t->interaction_mode_95;
    if (id == 0x4f || id == 0xea || id == 0xeb || id == 0xec)
        cls = 3;
    int r = 0;
    switch (cls) {
    case 4:
        if (m == 1 || m == 2)
            r = 5;
        else if (m == 3) {
            if (t->interface_kind_97 != 7)
                r = 4;
        } else if (t->interface_kind_97 != 7)
            r = 3;
        break;
    case 3:
        if (!o->object_state_48) {
            if (m == 1 || m == 2)
                r = 2;
            else if (m == 3)
                r = 1;
        } else {
            if (m == 1 || m == 2)
                r = 2;
            else if (m == 3 && id == 0xc7)
                r = 1;
        }
        break;
    case 2:
        if (o->object_state_48 > 2) {
            if (m == 1)
                r = 4;
            else if (m == 2)
                r = 3;
            else if (m == 3)
                r = 2;
            break;
        }
        if (m == 1 || m == 2) {
            r = 2;
            break;
        }
        if (m != 3)
            break;
    default:
        r = 1;
        break;
    }
    return r;
}

// 0x5C7E30 — C_vt62C7CC (main view): forwards five args to the RGE_View 0x5E1470.
MATCH_FUNC(0x5C7E30)
int C_vt62C7CC::Thunk_5C7E30(int a, int b, int c, int d, int e)
{
    return Order_5E1470(a, b, c, d, e);
}

// 0x5C7E60 — keyboard/edge scroll of the main view. `elapsed` is read twice
// (in f and in t's quotient): with one use VC6 sinks `now - last` into the
// else arm; two uses keep it before the branch as in the original.
// Edge-scroll direction 3 really sets dy = -1 (jump table: cases 2 and 3 share).
MATCH_FUNC(0x5C7E60)
int C_vt62C7CC::KeyScroll_5C7E60()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    if (g_game_6645c4->Hook_41F660(0) == 1)
        goto fail;
    {
        int st = g_game_6645c4->gameMode_1D8;
        if (st != 4 && st != 6 && st != 7 && st != 5)
            goto fail;
    }
    if (GetForegroundWindow() != area_20->Wnd_4 || !active_78)
        goto fail;
    {
        unsigned char keys[256];
        GetKeyboardState(keys);
        short dx = 0;
        short dy = 0;
        int result = 0;
        ProgInfo* world = g_game_6645c4->progInfo_24;
        if (world_10c) {
            if (Key_5C84A0(2, 0, keys))
                dx = -1;
            else if (Key_5C84A0(2, 1, keys))
                dx = 1;
            if (Key_5C84A0(2, 2, keys))
                dy = -1;
            else if (Key_5C84A0(2, 3, keys))
                dy = 1;
            if (Key_5C84A0(2, 4, keys))
                dx = -1;
            else if (Key_5C84A0(2, 5, keys))
                dx = 1;
            if (Key_5C84A0(2, 6, keys))
                dy = -1;
            else if (Key_5C84A0(2, 7, keys))
                dy = 1;
            if (g_G7E60_7715D8) {
                switch (g_G7E60_7715DC) {
                case 0:
                    dx = -1;
                    break;
                case 1:
                    dx = 1;
                    break;
                case 2:
                case 3:
                    dy = -1;
                    break;
                }
            }
            if (dx != 0 || dy != 0) {
                unsigned long now = timeGetTime();
                unsigned long elapsed = now - last_8c4;
                float step;
                if (!scrolling_8c8) {
                    step = 1.0f;
                    scrolling_8c8 = 1;
                } else {
                    float f = (float)elapsed / (float)world->stepDiv_8d4;
                    float t = (float)(int)((float)elapsed / (float)world->stepDiv_8d4);
                    step = t + ((f - t) < 0.5f ? 0.0f : 0.5f);
                }
                if (step > world->maxStep_8d8)
                    step = world->maxStep_8d8;
                if (step > 0.0f) {
                    float step2 = step + step;
                    if (step2 > world->maxStep_8d8)
                        step2 = world->maxStep_8d8;
                    if (dx == -1)
                        world_10c->SetView_4ACA30(world_10c->x_168 - step, world_10c->y_16c - step, 0);
                    else if (dx == 1)
                        world_10c->SetView_4ACA30(world_10c->x_168 + step, world_10c->y_16c + step, 0);
                    if (dy == -1)
                        world_10c->SetView_4ACA30(world_10c->x_168 + step2, world_10c->y_16c - step2, 0);
                    else if (dy == 1)
                        world_10c->SetView_4ACA30(world_10c->x_168 - step2, world_10c->y_16c + step2, 0);
                    last_8c4 = now;
                    result = 1;
                }
            }
        }
        if (dx == 0 && dy == 0)
            scrolling_8c8 = 0;
        if (result) {
            SetRedraw(1);
            if (child_8b0)
                child_8b0->SetRedraw(1);
        }
        return result;
    }
fail:
    scrolling_8c8 = 0;
    return 0;
#endif
}

// 0x5C81F0 — scroll the view one step in direction `dir` (0..3: -x, +x,
// -y, +y), same timing/step rules as the key scroll 0x5C7E60.
// Same two-use `elapsed` shape as 0x5C7E60.
MATCH_FUNC(0x5C81F0)
int C_vt62C7CC::Scroll_5C81F0(int dir)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    if (g_game_6645c4->Hook_41F660(0))
        goto fail;
    {
        int st = g_game_6645c4->gameMode_1D8;
        if (st != 4 && st != 6 && st != 7 && st != 5)
            goto fail;
    }
    if (GetForegroundWindow() != area_20->Wnd_4 || !active_78)
        goto fail;
    {
        ProgInfo* world = g_game_6645c4->progInfo_24;
        int result = 0;
        short dx = 0;
        short dy = 0;
        if (world_10c) {
            switch (dir) {
            case 0:
                dx = -1;
                break;
            case 1:
                dx = 1;
                break;
            case 2:
                dy = -1;
                break;
            case 3:
                dy = 1;
                break;
            }
            if (dx != 0 || dy != 0) {
                unsigned long now = timeGetTime();
                unsigned long elapsed = now - last_8c4;
                float step;
                if (!scrolling_8c8) {
                    step = 1.0f;
                    scrolling_8c8 = 1;
                } else {
                    float f = (float)elapsed / (float)world->stepDiv_8d4;
                    float t = (float)(int)((float)elapsed / (float)world->stepDiv_8d4);
                    step = t + ((f - t) < 0.5f ? 0.0f : 0.5f);
                }
                if (step > world->maxStep_8d8)
                    step = world->maxStep_8d8;
                if (step > 0.0f) {
                    float step2 = step + step;
                    if (step2 > world->maxStep_8d8)
                        step2 = world->maxStep_8d8;
                    if (dx == -1)
                        world_10c->SetView_4ACA30(world_10c->x_168 - step, world_10c->y_16c - step, 0);
                    else if (dx == 1)
                        world_10c->SetView_4ACA30(world_10c->x_168 + step, world_10c->y_16c + step, 0);
                    if (dy == -1)
                        world_10c->SetView_4ACA30(world_10c->x_168 + step2, world_10c->y_16c - step2, 0);
                    else if (dy == 1)
                        world_10c->SetView_4ACA30(world_10c->x_168 - step2, world_10c->y_16c + step2, 0);
                    last_8c4 = now;
                    result = 1;
                }
            }
        }
        if (dx == 0 && dy == 0)
            scrolling_8c8 = 0;
        if (result) {
            SetRedraw(1);
            if (child_8b0)
                child_8b0->SetRedraw(1);
        }
        return result;
    }
fail:
    scrolling_8c8 = 0;
    return 0;
#endif
}

MATCH_FUNC(0x5C84A0)
bool C_vt62C7CC::Key_5C84A0(int group, int idx, unsigned char* keys)
{
    unsigned char f8, f9, fa;
    int key = ((C_cluster_472E50*)g_game_6645c4->hotkeys_10A4)->GetKey_472E50(group, idx, &f8, &f9, &fa);
    if (g_G7E60_7715D8)
        return 1;
    if (keys[key] > 1)
        return 1;
    return 0;
}

// 0x5C84F0 — slot 66 (drag): the base 0x5DAFC0, then pick the tiles under
// (c, d) and (a, b); on screen 0x7C with e set, map slot 16 draws from the
// last drag tile (+0x308/+0x30C) to the new one, which is then stored.
MATCH_FUNC(0x5C84F0)
int C_vt62C7CC::Slot66_5C84F0(int a, int b, int c, int d, int e)
{
    if (!EditDrag_5DAFC0(a, b, c, d, e))
        return 0;
    G62C7CCPick pick;
    if (Pick_5D5BD0(0x28, 0, c, d, &pick, 0) != 0x33)
        return 0;
    int x1 = (int)pick.x;
    int y1 = (int)pick.y;
    Pick_5D5BD0(0x28, 0, a, b, &pick, 0);
    if (g_game_6645c4->game_state_1DC == 0x7c && e)
        map_110->Slot16(f308, f30c, x1, y1, g_game_6645c4->field_1E0);
    f308 = x1;
    f30c = y1;
    return 1;
}
