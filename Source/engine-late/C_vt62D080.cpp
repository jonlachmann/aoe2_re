// TRIBE_Main_View — main game view (vtable 0x62D080). Moved out of
// free_engine-late.cpp: its edge-scroll body only matches in a TU of its own.
#include "Function.hpp"
#include "engine-late/C_view.hpp"   // ViewHitOut, g_771f08
#include "crt/crt_callees.hpp"
#include "C_vt62D080.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x5DF040 — main game view (vtable 0x62D080, called from its slot-19 update
// 0x5DF020): mouse edge-scrolling. In game modes 4..7 with edge scroll enabled
// (cfg+0x8C0), our window foreground and no mouse button held, scrolls the world
// view (+0x10C, 0x4ACA30) by an elapsed-time step clamped to cfg+0x8D0 (double
// for vertical), redraws, and returns the scrolling flag (+0x8B8).
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
struct tagPOINT_ { long x, y; };

#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
#include "ui/C_cluster_49F630.hpp"   // the panel system 0x66EA48
struct T5DF7Draw { char pad_00[0x3d]; unsigned char b3d; };
struct E5DF_Area {
    T5DF7Draw* draw_0;            // +0x00
    void* hwnd_4;                 // +0x04
    void Fill_460180(TRect* r, int color);
};
#include "ui/C_vt621F6C.hpp"     // +0x8B0 child panel (slot 8 redraw)
#include "ui/C_vt6213C0.hpp"   // folded: E5E2Map
struct E5E2Type {
    char pad_00[0x72];
    short id_72;                  // +0x72
};
struct E5E1Tasks;
struct E5E2Kind {
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0x10 - 5];
    short w10;                    // +0x10 (0x5E1470: 0x59E910 key)
    char pad_12[0x16 - 0x12];
    short id_16;                  // +0x16 (0x5E1F30: 0xF)
    char pad_18[0x30 - 0x18];
    unsigned char b30;            // +0x30 (0x5E1470)
    char pad_31[0x95 - 0x31];
    unsigned char b95;            // +0x95 (0x5DFF50)
    char pad_96[0xf8 - 0x96];
    E5E1Tasks* tasks_f8;          // +0xF8 (0x5E1F30)
    char pad_fc[0x10c - 0xfc];
    unsigned char b10c;           // +0x10C (0x5E1F30)
    char pad_10d[0x134 - 0x10d];
    float f134;                   // +0x134 (0x5E1470: max range)
    char pad_138[0x158 - 0x138];
    float f158;                   // +0x158 (0x5E1470: min range)
    char pad_15c[0x200 - 0x15c];
    unsigned char b200;           // +0x200 (0x5E1470)
    int Name_40A430();            // 0x40A430
    int Value_47ADA0();           // 0x47ADA0
};
class E5E2Player;
#include "sim/C_cluster_525610.hpp"   // folded: E5DFAttr10, T48C330Gfx, T48CE80Gfx, T52F850Target, T53ECA0Task
// 0x526430
#include "app/C_vt61DDB0.hpp"   // folded: E5DFAttr18, Spr533A80, T5336C0Sprites
#include "crt/win32_imports.hpp"
// 0x41ABD0
struct E5E2Obj {
    char pad_00[4];
    int id_4;                     // +0x04
    E5E2Kind* kind_8;             // +0x08
    E5E2Player* owner_c;          // +0x0C
    RGE_Sprite* attr_10;          // +0x10
    char pad_14[4];
    RGE_Active_Sprite_List* attr_18;          // +0x18
    char pad_1c[0x28 - 0x1c];
    E5E2Type* type_28;            // +0x28
    char pad_2c[0x36 - 0x2c];
    unsigned char b36;            // +0x36
    char pad_37;
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    unsigned char flags_40;       // +0x40
    char pad_41[0x48 - 0x41];
    unsigned char b48;            // +0x48
    char pad_49[0x9c - 0x49];
    short w9c;                    // +0x9C
    char pad_9e[0x1c4 - 0x9e];
    E5E2Obj* ref_1c4;             // +0x1C4
    E5E2Obj* sub_1c8[4];          // +0x1C8
};
class E5E2Mgr {
public:
    void Remove_5246F0(E5E2Obj* o);
    E5E2Obj* Make_524690(int id, int a2, int a3, int a4, int a5, char flags, int a7);
};
#include "engine-late/C_vt62D238.hpp"   // folded: E5E2Table, T5E10World
struct E5E2Entry {                // 0x14 bytes
    int type_0;                   // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    int fc;                       // +0x0C
    int f10;                      // +0x10
};
struct E5E2Pick {                 // 0x14 bytes (0x5E1A50)
    float x;                      // +0x00
    float y;                      // +0x04
    short sx;                     // +0x08
    short sy;                     // +0x0A
    E5E2Obj* obj;                 // +0x0C
    int f10;                      // +0x10
};
class E5E2Player {
public:
#define E5E2V(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); \
    virtual void v##n##d(); virtual void v##n##e(); virtual void v##n##f();
    E5E2V(0) E5E2V(1) E5E2V(2) E5E2V(3) E5E2V(4) E5E2V(5) E5E2V(6)
#undef E5E2V
    virtual char Mouse_a8(short* a, short* b, int c, int d, int e, int f, int g, int h); // +0xA8
    virtual void v43();
    virtual void v44();
    virtual unsigned char Cmd_b4(E5E2Obj* o, float x, float y);  // +0xB4
    virtual unsigned char Cmd_b8(E5E2Obj* o, float x, float y);  // +0xB8
    virtual unsigned char Cmd_bc(E5E2Obj* o, float x, float y);  // +0xBC
    virtual void v48(); virtual void v49();
    virtual char Place_c8(int pl, float x, float y, int a4);     // +0xC8
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void Goto_dc(float x, float y, float z);             // +0xDC
    char pad_04[0x70 - 4];
    int nkinds_70;                // +0x70 (0x5E1F30)
    E5E2Kind** kinds_74;          // +0x74
    char pad_78[0x88 - 0x78];
    class VisGrid* map_88;     // +0x88
    char pad_8c[0x9c - 0x8c];
    int id_9c;                    // +0x9C (0x5E1470)
    char pad_a0[0x168 - 0xa0];
    float x_168;                  // +0x168 view centre
    float y_16c;                  // +0x16C
    char pad_170[0x1a4 - 0x170];
    E5E2Obj* sel_1a4;                  // +0x1A4 selection
    E5E2Obj* sels_1a8[(0x24c - 0x1a8) / 4];   // +0x1A8 (0x5E1470)
    int nsel_24c;                 // +0x24C
    void Scroll_4ACA30(float x, float y, int a3);
    void Unsel_4AD800();
    void Sel_4AD5A0(E5E2Obj* o, int a);
    void Add_4AD680(E5E2Obj* o, int a);
    void Toggle_4AD860(E5E2Obj* o);
    unsigned char Level_4ADD10();
    void List_59E910(void** buf, short* n, short key);   // 0x59E910
    unsigned char Cmd_59F400(E5E2Obj* o);              // 0x59F400
};
#include "engine-late/C_visgrid.hpp"   // folded: E5DFMap88, Map5671F0, S47A080Visible, T436DD0Vis, T544AE0Vis, T5A02F0Vis, ZMap55F200, Zone55D580, Zone55E710
// 0x5DDB50
// The picked object's vtable slot +0x80 (0x5E0C90).
class E5E0Obj {
public:
#define E5E2V(n) virtual void u##n##a(); virtual void u##n##b(); virtual void u##n##c(); \
    virtual void u##n##d();
    virtual void Delete_00(int flags);                                // +0x00
    virtual void u0b(); virtual void u0c(); virtual void u0d();
    E5E2V(1) E5E2V(2) E5E2V(3) E5E2V(4) E5E2V(5)
    virtual void u6a();
    virtual void V_64(int a);                                         // +0x64
    virtual void u6c(); virtual void u6d();
    virtual void V_70();                                              // +0x70
    virtual void V_74();                                              // +0x74
    virtual void u7c(); virtual void u7d();
#undef E5E2V
    virtual void Act_80(int a);                                       // +0x80
};
// The view's +0x40 owner panel (slot +0xC4 notify).
class E5DFOwner40 {
public:
#define E5E2V(n) virtual void o##n##a(); virtual void o##n##b(); virtual void o##n##c(); \
    virtual void o##n##d();
    E5E2V(0) E5E2V(1) E5E2V(2) E5E2V(3) E5E2V(4) E5E2V(5) E5E2V(6) E5E2V(7) E5E2V(8)
    E5E2V(9) E5E2V(10) E5E2V(11)
#undef E5E2V
    virtual void oc0();
    virtual void Notify_c4(void* from, int code, E5E2Obj* o, int a4);  // +0xC4
};
class E5DF_Panel {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void SetRedraw(int a);
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
    virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
    virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76();
    virtual void Slot77();                                       // +0x134
};

// The dead `(elapsed = 0, 1)` in the scrolling-flag test keeps `elapsed = now -
// last` (loads +0x8B4, then +0x8B8) ahead of the branch as in the original;
// without it VC6 forwards the single-use temp into the else arm (+8 bytes).
// TU-state sensitive: it matches with no functions before it in the TU (in
// free_engine-late.cpp it did not), so keep this body first here.
MATCH_FUNC(0x5DF040)
int TRIBE_Main_View::EdgeScroll_5DF040()
{
#ifndef MATCHED_NATIVE
    int mode = g_game_6645c4->gameMode_1D8;
    if ((mode == 4 || mode == 6 || mode == 7 || mode == 5)
        && !g_game_6645c4->Hook_41F660(0)
        && g_game_6645c4->progInfo_24->scroll_8c0
        && GetForegroundWindow() == this->area_20->hwnd_4
        && !((TPanelSystem*)0x66ea48)->GetFocusPanel_47DA00()
        && (!((TPanelSystem*)0x66ea48)->GetCapturePanel_48F970() || ((TPanelSystem*)0x66ea48)->GetCapturePanel_48F970() == (int)this)
        && !this->f8c8) {
        TRect r;
        tagPOINT_ pt;
        GetWindowRect(this->area_20->hwnd_4, &r);
        GetCursorPos(&pt);
        short dx = 0;
        short dy = 0;
        ProgInfo* cfg = g_game_6645c4->progInfo_24;
        if (GetAsyncKeyState(1) >= 0 && GetAsyncKeyState(2) >= 0) {
            if (pt.x < r.left + cfg->border_8c8)
                dx = -1;
            else if (pt.x > r.right - cfg->border_8c8)
                dx = 1;
            if (pt.y < r.top + cfg->border_8c8)
                dy = -1;
            else if (pt.y > r.bottom - cfg->border_8c8)
                dy = 1;
            if (dx || dy) {
                unsigned long now = timeGetTime();
                unsigned long elapsed = now - this->last_8b4;
                float step;
                if (!this->scrolling_8b8 && (elapsed = 0, 1)) {
                    step = 1.0f;
                    this->scrolling_8b8 = 1;
                } else {
                    step = (float)elapsed / (float)cfg->stepDiv_8d4;
                    float whole = (float)(int)step;
                    step = whole + ((step - whole < 0.5f) ? 0.0f : 0.5f);
                }
                if (step > cfg->maxStep_8d0)
                    step = cfg->maxStep_8d0;
                if (step > 0.0f) {
                    float step2 = step + step;
                    if (step2 > cfg->maxStep_8d0)
                        step2 = cfg->maxStep_8d0;
                    if (dx == -1)
                        this->player_10c->Scroll_4ACA30(this->player_10c->x_168 - step, this->player_10c->y_16c - step, 0);
                    else if (dx == 1)
                        this->player_10c->Scroll_4ACA30(step + this->player_10c->x_168, step + this->player_10c->y_16c, 0);
                    if (dy == -1)
                        this->player_10c->Scroll_4ACA30(step2 + this->player_10c->x_168, this->player_10c->y_16c - step2, 0);
                    else if (dy == 1)
                        this->player_10c->Scroll_4ACA30(this->player_10c->x_168 - step2, step2 + this->player_10c->y_16c, 0);
                    this->Redraw_20(1);
                    if (this->child_8b0)
                        this->child_8b0->SetRedraw_20(1);
                    this->last_8b4 = now;
                }
            }
        }
        if (!dx && !dy)
            this->scrolling_8b8 = 0;
        return this->scrolling_8b8;
    }
    this->scrolling_8b8 = 0;
    return 0;
#else
    return 0;
#endif
}

// 0x5DEFD0 — main game view destructor: vtable 0x62D080, drop the marker
// objects (0x5E2850), then the RGE_View base destructor 0x5D2230.
#ifndef MATCHED_NATIVE
class V5DEFD0_Base {
public:
    virtual void v0();
    ~V5DEFD0_Base();
};
class S5DEF00_5DEFD0 : public V5DEFD0_Base {
public:
    virtual void v0();
    ~S5DEF00_5DEFD0();
    void ClearMarks_5E2850();
};
#endif

// 0x5DF370 — main game view slot 77 (+0x134): arrow-key scrolling. In game
// modes 4..7 with our window foreground and the +0x78 flag set: on screen 0x12
// each held arrow moves the +0x10C world's +0x1A4 object (slot +0x38) by
// cfg+0x8DC; otherwise the arrows scroll the world (0x4ACA30) by an elapsed-
// time step clamped to cfg+0x8D8 (double for vertical), as 0x5DF040 does for
// the mouse. Redraws this view and +0x8B0 when anything moved.
#ifndef MATCHED_NATIVE
class E5DF_KObj {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual float Move(float x, float y, int a3);                // +0x38
    char pad_04[0x38 - 4];
    float x;                      // +0x38
    float y;                      // +0x3C
};
class E5DF_KWorld {
public:
    char pad_00[0x168];
    float x;                      // +0x168
    float y;                      // +0x16C
    char pad_170[0x1a4 - 0x170];
    E5DF_KObj* obj_1a4;           // +0x1A4
    void Scroll_4ACA30(float x, float y, int a3);
};
class E5DF_KView : public E5DF_Panel {
public:
    char pad_04[0x20 - 4];
    E5DF_Area* area;              // +0x20
    char pad_24[0x78 - 0x24];
    int f78;                      // +0x78
    char pad_7c[0x10c - 0x7c];
    E5DF_KWorld* world;           // +0x10C
    char pad_110[0x8b0 - 0x110];
    E5DF_Panel* f8b0;             // +0x8B0
    char pad_8b4[0x8c4 - 0x8b4];
    unsigned long last_8c4;       // +0x8C4
    int scrolling_8c8;            // +0x8C8
    int KeyScroll_5DF370();
};
#endif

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
struct T5DF7Kind { char pad_00[0x10]; short w10; char pad_12[4]; short w16; };
struct T5DF7Owner { char pad_00[0x9c]; short w9c; };
struct T5DF7Sel {
    char pad_00[0x424];
    short a_424;
    short b_426;
    unsigned char c_428;
    void Set(short a, short b, unsigned char c) { a_424 = a; c_428 = c; b_426 = b; }
};
#include "app/C_vt61DDB0.hpp"
#include "sim/C_cluster_525610.hpp"
class T5DF7Unit {
public:
    void Box_52AD70(short* x0, short* y0, short* x1, short* y1);
};
class T5DF7Ctl {
public:
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7();
    virtual void c8(); virtual void c9();
    virtual void Prep_28(float* x, float* y, void* table, int flag);  // +0x28
};
struct tagPOINT_5DF7 { long x, y; };
static inline unsigned char Level_5DF7F0(E5E2Obj* u)
{
    if (u->attr_18)
        return u->attr_18->Min_41ABD0();
    if (u->attr_10)
        return u->attr_10->MinType_526430();
    return 0x14;
}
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
#ifndef MATCHED_NATIVE
extern int g_6542c0;
#endif

// 0x5E0C90 — slot 45 (right button down) base: in game modes 4..7; with
// +0x16C set cancel (slot +0x104); release the capture; on screen 0x14 run
// the picked object's +0x80 action; otherwise (no 0x41F660 hold, mouse state
// 1/2): with config +0x8E0 == 2 on screen 0 select (slot +0x120, Alt) or,
// with `shift`, move the player view to the picked point and drop marker
// 0xB92; screen 0x15 resets the box; else clear the markers / selection.
#ifndef MATCHED_NATIVE
extern int g_6542c0;
#endif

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
class T5E10Attr18 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void Set_1c(void* a, short v);                       // +0x1C
    unsigned char Min_41ABD0();
};
class T5E10Unit {
public:
#define T5E10V(n) virtual void u##n##a(); virtual void u##n##b(); virtual void u##n##c(); \
    virtual void u##n##d();
    T5E10V(0) T5E10V(1) T5E10V(2)
    virtual void u3a(); virtual void u3b();
    virtual float Move_38(float x, float y, float a3);              // +0x38
    virtual void u3d();
    T5E10V(4) T5E10V(5) T5E10V(6) T5E10V(7) T5E10V(8) T5E10V(9) T5E10V(10) T5E10V(11)
    T5E10V(12) T5E10V(13)
#undef T5E10V
    virtual void Target_e0(T5E10Unit* t, int a2);                 // +0xE0
    char pad_04[4];
    E5E2Kind* kind_8;             // +0x08
    char pad_0c[4];
    RGE_Sprite* attr_10;          // +0x10
    char pad_14[4];
    T5E10Attr18* attr_18;         // +0x18
    char pad_1c[0x38 - 0x1c];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0x1c4 - 0x40];
    T5E10Unit* ref_1c4;           // +0x1C4
    char pad_1c8[0x21c - 0x1c8];
    unsigned char b21c;           // +0x21C
    void SetFacing_52C200(char v);
};
class T5E10Ctl {
public:
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7();
    virtual void c8(); 
    virtual unsigned char Cmd_24(void* player, float x, float y, int* id, char sel, char b6c,
                                 int a7, int a8, int a9, int a10, int a11, int a12);  // +0x24
    virtual void Prep_28(float* x, float* y, void* table, int flag);                  // +0x28
    char pad_04[0x18 - 4];
    RGE_Master_Static_Object* type_18;           // +0x18
    char pad_1c[0x6c - 0x1c];
    char b6c;                     // +0x6C
};
class T5E10Game {
public:
#define T5E10V(n) virtual void g##n##a(); virtual void g##n##b(); virtual void g##n##c(); \
    virtual void g##n##d();
    T5E10V(0) T5E10V(1) T5E10V(2) T5E10V(3) T5E10V(4) T5E10V(5) T5E10V(6) T5E10V(7) T5E10V(8)
    T5E10V(9)
    virtual void g10x();
    virtual T5E10Unit* Make_a4(int pl, float x, float y, int a4, int a5);        // +0xA4
    virtual void g10b(); virtual void g10c(); virtual void g10d();
    T5E10V(11)
    virtual void g12x();
    virtual char Place_c8(int pl, float x, float y, int a4);                      // +0xC8
#undef T5E10V
    char pad_04[0x74 - 4];
    T5E10Ctl** ctls_74;           // +0x74
};
struct T5E10Sel {
    char pad_00[0x424];
    short a_424;
    short b_426;
    unsigned char c_428;
    void Set(short a, short b, unsigned char c) { a_424 = a; c_428 = c; b_426 = b; }
};
// Inline world getter: loads the id into edx ahead of the world (orig order).
static inline RGE_Game_World* W_5E1070() { return g_game_6645c4->world_41C; }
static inline unsigned char Level_5E1070(T5E10Unit* u)
{
    if (u->attr_18)
        return u->attr_18->Min_41ABD0();
    if (u->attr_10)
        return u->attr_10->MinType_526430();
    return 0x14;
}
#define GAME_5E1070 ((T5E10Game*)g_game_6645c4->CurrentPlayer_41F840())
#endif

// 0x5E1470 — order at (x, y) (base of the main view thunk 0x5C7E30): with
// 0x6542C0 and a selection, the object under the point (slot +0x130, or the
// last clicked one 0x65E578 within 20 px / 300 ms) gets the order: through
// the selection's range checks (min +0x158 -> message 0xBFB, a ranged unit's
// target past +0x134 with zero slot +0x118 -> the 0x59E910 / 0x5C56B0 path,
// else 0xBFC), then 0x59F400 (slot +0x130 confirm) or player slot +0xBC, and
// the object (or its +0x1C4 owner) flashes. Without an object and `a3`: the
// all-0x95==3 selection path, else a move order (+0xB4, marker 0xB91).
// WIP (1520 vs 1498 B, flow and frame match): (1) the original keeps x/y in
// ebx/edi from the first slot +0x130 call through the 0x65E578 retry (and
// reloads them for the move pick); ours reads the arg slots (px/py copies are
// propagated away); (2) block layout: the original puts the 0xBFB block before
// the 0xBFC block, which owns the shared slot +0x44 call; ours the reverse
// (tried goto labels in both orders, if/else, break; the kept copy follows
// the layout). Then a few branch offsets.
// W9 (153): ralog: x/y are param ranges with prio -96 (live across the whole
// selection loop), so they never get registers; the orig's ebx/edi pieces only
// cover Find_130..retry and the !o tail (reload at 0x5E189F). Not attempted further.
class E5E1Unit {
public:
#define E5E1V(n) virtual void z##n##a(); virtual void z##n##b(); virtual void z##n##c(); \
    virtual void z##n##d();
    E5E1V(0) E5E1V(1) E5E1V(2) E5E1V(3) E5E1V(4) E5E1V(5) E5E1V(6) E5E1V(7) E5E1V(8)
    E5E1V(9) E5E1V(10) E5E1V(11) E5E1V(12)
    virtual void z13a();
    virtual char Ok_d4();                                       // +0xD4
    virtual void z13c(); virtual void z13d();
    E5E1V(14) E5E1V(15) E5E1V(16)
    virtual void z17a(); virtual void z17b();
    virtual float Range_118();                                  // +0x118
#undef E5E1V
    int M_52BDA0();                                             // 0x52BDA0
    float Dist_52B460(E5E2Obj* t);                              // 0x52B460
};
#ifndef MATCHED_NATIVE
extern "C" int __cdecl abs(int v);
extern int g_6542c0;
extern int g_65e578;              // last clicked object id
extern int g_772240;              // last click x
extern int g_772244;              // last click y
extern unsigned long g_77223c;    // last click time
#endif

// 0x5E1F30 — base of slot +0x130: the object under (x, y) that the actor (or
// the selection's masters, or `kind`) can act on with action `act` (-1 = any).
// Hits from slot +0x114 are copied with kind-0xF hits first; each live hit is
// scored (slot +0xF8) by every master's +0xF8 task list (0x04 find, 0x08 ok),
// falling back to the player's like masters; `score_only` skips the tasks.
// Returns the best-scoring object; *out = its task's ok flag.
// Shape notes: the hits are copied as 20-byte blocks (the original copies 5
// dwords per 12-byte entry), score/flag clearing is one plain loop (VC6 makes
// it two rep stosd), and the like-master scan is a while(1) on the shared `i`.
struct E5E1Hit20 { int d[5]; };
struct E5E1Task { char pad_00[6]; short act_6; };
struct E5E1Tasks {
    virtual void v00();
    virtual E5E1Task* Find_04(E5E2Obj* actor, E5E2Kind* kind, E5E2Obj* target, int a4, int a5,
                              int a6, short act, int a8);                // +0x04
    virtual int Ok_08(E5E1Task* t);                                     // +0x08
};

// 0x5E2370 — player command +0xB4 at the picked map point (mode 0x2A),
// unless the pick hit the 0x32 class; a successful command drops marker
// 0xB91 there. Then game slot 4. (Only with 0x6542C0 and a mouse position.)
#ifndef MATCHED_NATIVE
extern int g_6542c0;

// 0x5E25F0 — tooltip: an object picked in mode 0x29 (class 0x34) gives its
// kind's name string (copied to *text) and value; otherwise the base 0x4A21D0.
extern "C" char* __cdecl strcpy(char*, const char*);
#endif
