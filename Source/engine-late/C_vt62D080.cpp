// C_vt62D080 — main game view (vtable 0x62D080). Moved out of
// free_engine-late.cpp: its edge-scroll body only matches in a TU of its own.
#include "Function.hpp"
#include "C_vt62D080.hpp"
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// 0x5DF040 — main game view (vtable 0x62D080, called from its slot-19 update
// 0x5DF020): mouse edge-scrolling. In game modes 4..7 with edge scroll enabled
// (cfg+0x8C0), our window foreground and no mouse button held, scrolls the world
// view (+0x10C, 0x4ACA30) by an elapsed-time step clamped to cfg+0x8D0 (double
// for vertical), redraws, and returns the scrolling flag (+0x8B8).
struct tagRECT_ { long left, top, right, bottom; };
struct tagPOINT_ { long x, y; };
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) void* __stdcall GetForegroundWindow(void);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(void* h, tagRECT_* r);
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(tagPOINT_* p);
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int k);
#endif

struct E5DF_Cfg {
    char pad_00[0x8c0];
    int scroll_on;                // +0x8C0
    char pad_8c4[4];
    int border;                   // +0x8C8
    char pad_8cc[4];
    float max_step;               // +0x8D0
    unsigned step_div;            // +0x8D4
};
#include "ui/C_cluster_49F630.hpp"   // the panel system 0x66EA48
struct E5DF_Area { char pad_00[4]; void* hwnd; };
class E5DF_World {
public:
    char pad_00[0x168];
    float x;                      // +0x168
    float y;                      // +0x16C
    void Scroll_4ACA30(float x, float y, int a3);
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
class E5DF_View : public E5DF_Panel {
public:
    char pad_04[0x20 - 4];
    E5DF_Area* area;              // +0x20
    char pad_24[0x10c - 0x24];
    E5DF_World* world;            // +0x10C
    char pad_110[0x8b0 - 0x110];
    E5DF_Panel* f8b0;             // +0x8B0
    unsigned long last_8b4;       // +0x8B4
    int scrolling_8b8;            // +0x8B8
    char pad_8bc[0x8c8 - 0x8bc];
    int f8c8;                     // +0x8C8
    int EdgeScroll_5DF040();
    int Base_4A1160();
    int Update_5DF020();
};

// The dead `(elapsed = 0, 1)` in the scrolling-flag test keeps `elapsed = now -
// last` (loads +0x8B4, then +0x8B8) ahead of the branch as in the original;
// without it VC6 forwards the single-use temp into the else arm (+8 bytes).
// TU-state sensitive: it matches with no functions before it in the TU (in
// free_engine-late.cpp it did not), so keep this body first here.
MATCH_FUNC(0x5DF040)
int E5DF_View::EdgeScroll_5DF040()
{
#ifndef MATCHED_NATIVE
    int mode = g_6645c4->field_1D8;
    if ((mode == 4 || mode == 6 || mode == 7 || mode == 5)
        && !g_6645c4->Hook_41F660(0)
        && ((E5DF_Cfg*)g_6645c4->field_24)->scroll_on
        && GetForegroundWindow() == this->area->hwnd
        && !((C_cluster_49F630*)0x66ea48)->Get_47DA00()
        && (!((C_cluster_49F630*)0x66ea48)->Get_48F970() || ((C_cluster_49F630*)0x66ea48)->Get_48F970() == (int)this)
        && !this->f8c8) {
        tagRECT_ r;
        tagPOINT_ pt;
        GetWindowRect(this->area->hwnd, &r);
        GetCursorPos(&pt);
        short dx = 0;
        short dy = 0;
        E5DF_Cfg* cfg = (E5DF_Cfg*)g_6645c4->field_24;
        if (GetAsyncKeyState(1) >= 0 && GetAsyncKeyState(2) >= 0) {
            if (pt.x < r.left + cfg->border)
                dx = -1;
            else if (pt.x > r.right - cfg->border)
                dx = 1;
            if (pt.y < r.top + cfg->border)
                dy = -1;
            else if (pt.y > r.bottom - cfg->border)
                dy = 1;
            if (dx || dy) {
                unsigned long now = timeGetTime();
                unsigned long elapsed = now - this->last_8b4;
                float step;
                if (!this->scrolling_8b8 && (elapsed = 0, 1)) {
                    step = 1.0f;
                    this->scrolling_8b8 = 1;
                } else {
                    step = (float)elapsed / (float)cfg->step_div;
                    float whole = (float)(int)step;
                    step = whole + ((step - whole < 0.5f) ? 0.0f : 0.5f);
                }
                if (step > cfg->max_step)
                    step = cfg->max_step;
                if (step > 0.0f) {
                    float step2 = step + step;
                    if (step2 > cfg->max_step)
                        step2 = cfg->max_step;
                    if (dx == -1)
                        this->world->Scroll_4ACA30(this->world->x - step, this->world->y - step, 0);
                    else if (dx == 1)
                        this->world->Scroll_4ACA30(step + this->world->x, step + this->world->y, 0);
                    if (dy == -1)
                        this->world->Scroll_4ACA30(step2 + this->world->x, this->world->y - step2, 0);
                    else if (dy == 1)
                        this->world->Scroll_4ACA30(this->world->x - step2, step2 + this->world->y, 0);
                    this->SetRedraw(1);
                    if (this->f8b0)
                        this->f8b0->SetRedraw(1);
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

// 0x5DF020 — main game view slot 19 (update): edge scroll, slot 77, then the
// panel-base update 0x4A1160. Placed after 0x5DF040 on purpose: 0x5DF040 only
// matches as the first function in this TU.
MATCH_FUNC(0x5DF020)
int E5DF_View::Update_5DF020()
{
    EdgeScroll_5DF040();
    Slot77();
    return Base_4A1160();
}


// 0x5DEF00 — main game view constructor body: C_view init 0x5D1F50, vtable
// 0x62D080, +0xC4 = 10, clear the edge-scroll state (+0x8BC/+0x8C0 = -1, ten
// +0x8D0 slots 0 / +0x8F8 slots -1), and reallocate the C_view +0x36C table
// as 0x29 entries of 0x14 bytes. Placed after 0x5DF040 on purpose (see above).
extern void __cdecl free_5F90B0(void* p);
extern void* __cdecl calloc_5F8FF0(int n, int size);
MATCH_FUNC(0x5DEF00)
C_vt62D080* C_vt62D080::Init_5DEF00()
{
    Init_5D1F50();
    vtbl_00 = 0x62d080;
    field_c4 = 10;
    field_8b0 = 0;
    field_8b4 = 0;
    field_8b8 = 0;
    field_8bc = -1;
    field_8c0 = -1;
    field_8c4 = 0;
    field_8c8 = 0;
    field_8cc = 0;
    for (int i = 0; i < 10; i++) {
        field_8d0[i] = 0;
        field_8f8[i] = -1;
    }
    field_920 = 0;
    table_n_374 = 0x29;
    if (table_36c)
        free_5F90B0(table_36c);
    table_36c = calloc_5F8FF0(table_n_374, 0x14);
    return this;
}

// 0x5DEFB0 — scalar deleting destructor: dtor body 0x5DEFD0, then free.
MATCH_FUNC(0x5DEFB0)
C_vt62D080* C_vt62D080::Delete_5DEFB0(int flags)
{
    Dtor_5DEFD0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x5DEFD0 — main game view destructor: vtable 0x62D080, drop the marker
// objects (0x5E2850), then the C_view base destructor 0x5D2230.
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
MATCH_FUNC(0x5DEFD0)
S5DEF00_5DEFD0::~S5DEF00_5DEFD0()
{
    ClearMarks_5E2850();
}
#endif

// Main game view (0x62D080) input/mouse slot overrides. One local view: slots
// 8 (+0x20 set redraw), 63 (+0xFC 0x5E0F30), 64 (+0x100 0x5E0F80), 65 (+0x104).
class E5DF_VWorld {
public:
    char pad_00[0x1a4];
    int f1a4;                     // +0x1A4
    void M_4AD800();
};
class E5DF_SView {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void SetRedraw(int a);                               // +0x20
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
    virtual void v61(); virtual void v62();
    virtual int Slot63(int code, int a, int b, int c, int d);    // +0xFC
    virtual int Slot64(int a, int b);                             // +0x100
    virtual void Slot65();                                        // +0x104
    char pad_04[0xc8 - 4];
    int fc8;                      // +0xC8
    int fcc;                      // +0xCC
    char pad_d0[0x10c - 0xd0];
    E5DF_VWorld* world;           // +0x10C
    char pad_110[0x16c - 0x110];
    unsigned char f16c;           // +0x16C
    char pad_16d[0x8b0 - 0x16d];
    E5DF_SView* f8b0;             // +0x8B0
    int Base_4A19E0(int a, int b, int c, int d, int e);
    int CaptureMouse_4A1C70();
    void Hook_4A1CD0();
    int Base_5DA620(int a, int b, int c, int d, int e);
    int Base_5DA7F0(int a, int b);
    int Slot30_5DF750(int a, int b, int c, int d, int e);
    int Slot36_5DF7A0(int a, int b, int c, int d);
    int Slot39_5DFE40(int a, int b, int c, int d);
    int Slot42_5E0B60(int a, int b, int c, int d);
    int Slot44_5E0C10(int a, int b, int c, int d);
    int Slot63_5E0F30(int a, int b, int c, int d, int e);
    int Slot64_5E0F80(int a, int b);
    void M_5D40F0(int a, int b, int c, int d);
    int Slot75_5E25D0(int a, int b, int c, int d, int e);
};

// 0x5DF750 — slot 30 (mouse up): the panel-base 0x4A19E0, timed into the app
// stat slot 13 (0x41C800).
MATCH_FUNC(0x5DF750)
int E5DF_SView::Slot30_5DF750(int a, int b, int c, int d, int e)
{
#ifndef MATCHED_NATIVE
    unsigned long t0 = timeGetTime();
    int r = Base_4A19E0(a, b, c, d, e);
    g_6645c4->Add_41C800(0xd, timeGetTime() - t0);
    return r;
#else
    return 0;
#endif
}

// 0x5DF7A0 — slot 36: in game modes 4..7, redraw on screens 1 and 7..8.
MATCH_FUNC(0x5DF7A0)
int E5DF_SView::Slot36_5DF7A0(int a, int b, int c, int d)
{
    int mode = g_6645c4->field_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    int s = g_6645c4->field_1DC;
    if (s == 1 || (s > 6 && s <= 8))
        SetRedraw(1);
    return 1;
}

// 0x5DFE40 — slot 39 (button down): in game modes 4..7; while 0x41F660 holds,
// cancel (+0x16C set: slot 65, else release capture); with +0x16C set forward
// to slot 64; else by screen: 0 = release + slot 63 (code 2, +0xC8/+0xCC) +
// slot 64, 1/7/8 = redraw.
// TU-state sensitive: alone in a scratch TU VC6 emits the screen switch ahead
// of the `+0x16C -> slot 64` arm; here (after the other view bodies) it matches.
MATCH_FUNC(0x5DFE40)
int E5DF_SView::Slot39_5DFE40(int a, int b, int c, int d)
{
    int mode = g_6645c4->field_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (g_6645c4->Hook_41F660(0)) {
        if (f16c)
            Slot65();
        else
            Hook_4A1CD0();
        return 0;
    }
    if (f16c) {
        Slot64(a, b);
        return 1;
    }
    switch (g_6645c4->field_1DC) {
    case 0:
        Hook_4A1CD0();
        Slot63(2, fc8, fcc, c, d);
        Slot64(a, b);
        return 1;
    case 1:
    case 7:
    case 8:
        SetRedraw(1);
        break;
    }
    return 1;
}

// 0x5E0B60 — slot 42: unless 0x41F660 holds, in game modes 4..7: on screen
// 0x13 clear the world selection (0x4AD800, redraw), reset the app screen
// (slot 4 (0x13, 1)) and run slot 63 code 9; other screens capture the mouse.
// The `!= 0x13` if/else (not an early return) gives the original's registers.
MATCH_FUNC(0x5E0B60)
int E5DF_SView::Slot42_5E0B60(int a, int b, int c, int d)
{
    if (!g_6645c4->Hook_41F660(0)) {
        int mode = g_6645c4->field_1D8;
        if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
            if (g_6645c4->field_1DC != 0x13)
                CaptureMouse_4A1C70();
            else {
                if (world->f1a4) {
                    world->M_4AD800();
                    SetRedraw(1);
                }
                g_6645c4->slot_004(0x13, 1);
                Slot63(9, a, b, c, d);
            }
            return 1;
        }
    }
    return 0;
}

// 0x5E0C10 — slot 44: like 0x5DFE40 without the screen switch.
MATCH_FUNC(0x5E0C10)
int E5DF_SView::Slot44_5E0C10(int a, int b, int c, int d)
{
    int mode = g_6645c4->field_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (g_6645c4->Hook_41F660(0)) {
        if (f16c)
            Slot65();
        else
            Hook_4A1CD0();
        return 0;
    }
    if (f16c) {
        Slot64(a, b);
        return 1;
    }
    return 0;
}

// 0x5E0F30 — slot 63: the C_view 0x5DA620; on success redraw the +0x8B0 child.
MATCH_FUNC(0x5E0F30)
int E5DF_SView::Slot63_5E0F30(int a, int b, int c, int d, int e)
{
    if (Base_5DA620(a, b, c, d, e)) {
        if (f8b0)
            f8b0->SetRedraw(1);
        return 1;
    }
    return 0;
}

// 0x5E0F80 — slot 64: the C_view 0x5DA7F0; on success redraw the +0x8B0 child.
MATCH_FUNC(0x5E0F80)
int E5DF_SView::Slot64_5E0F80(int a, int b)
{
    if (Base_5DA7F0(a, b)) {
        if (f8b0)
            f8b0->SetRedraw(1);
        return 1;
    }
    return 0;
}

// 0x5E0FC0 — main game view draw (slot +0x30): view::draw (0x5D46C0) when a
// game and world are attached, else clear to the background colour; records
// frame/draw timings in app stats 6 and 12.
struct E5E0_Rect { int left, top, right, bottom; };
class E5E0_Area {
public:
    void Fill_460180(E5E0_Rect* r, int color);
};
class E5E0_View {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void BeginDraw_28(int a);
    virtual void EndDraw_2c();
    char pad_04[0x20 - 4];
    E5E0_Area* area;              // +0x20
    E5E0_Rect rect;               // +0x24
    char pad_34[0xf3 - 0x34];
    unsigned char bg_color;       // +0xF3
    char pad_f4[0x108 - 0xf4];
    void* game;                   // +0x108
    void* world;                  // +0x10C
    void Draw_5D46C0();
    void Draw_5E0FC0();
};
MATCH_FUNC(0x5E0FC0)
void E5E0_View::Draw_5E0FC0()
{
#ifndef MATCHED_NATIVE
    unsigned long t0 = timeGetTime();
    int s0 = g_6645c4->M_41C8C0(11);
    if (this->game && this->world)
        Draw_5D46C0();
    else {
        BeginDraw_28(0);
        this->area->Fill_460180(&this->rect, this->bg_color);
        EndDraw_2c();
    }
    int d = g_6645c4->M_41C8C0(11) - s0;
    g_6645c4->Add_41C800(6, timeGetTime() - d - t0);
    g_6645c4->Inc_41C850();
    g_6645c4->Add_41C800(12, d);
#endif
}

// 0x5E25D0 — slot 75: reset the 0x5D40F0 selection box and redraw.
MATCH_FUNC(0x5E25D0)
int E5DF_SView::Slot75_5E25D0(int a, int b, int c, int d, int e)
{
    M_5D40F0(-1, -1, -1, -1);
    SetRedraw(1);
    return 0;
}

// Main game view (0x62D080) helpers 0x5E2690..0x5E2850: point clamp to the
// map, the C_view +0x36C 0x14-byte table, and the ten +0x8D0 marker objects
// (with their type ids at +0x8F8, next slot +0x920) made through the object
// table's +0x70 manager.
struct E5E2Map {
    char pad_00[8];
    int width_8;                  // +0x08
    int height_c;                 // +0x0C
    char pad_10[0x8ecd - 0x10];
    unsigned char b8ecd;          // +0x8ECD (0x5DFF50: skip the visibility test)
};
struct E5E2Type {
    char pad_00[0x72];
    short id_72;                  // +0x72
};
struct E5E2Kind {
    char pad_00[4];
    unsigned char kind_4;         // +0x04
    char pad_05[0x95 - 5];
    unsigned char b95;            // +0x95 (0x5DFF50)
    int Name_40A430();            // 0x40A430
    int Value_47ADA0();           // 0x47ADA0
};
class E5E2Player;
struct E5DFAttr10 { char M_526430(); };   // 0x526430
struct E5DFAttr18 { char M_41ABD0(); };   // 0x41ABD0
struct E5E2Obj {
    char pad_00[4];
    int id_4;                     // +0x04
    E5E2Kind* kind_8;             // +0x08
    E5E2Player* owner_c;          // +0x0C
    E5DFAttr10* attr_10;          // +0x10
    char pad_14[4];
    E5DFAttr18* attr_18;          // +0x18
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
struct E5E2Table {
    char pad_00[0x70];
    E5E2Mgr* mgr_70;              // +0x70
};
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
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void Goto_dc(float x, float y, float z);             // +0xDC
    char pad_04[0x88 - 4];
    struct E5DFMap88* map_88;     // +0x88
    char pad_8c[0x1a4 - 0x8c];
    int sel_1a4;                  // +0x1A4 selection
    char pad_1a8[0x24c - 0x1a8];
    int nsel_24c;                 // +0x24C
    void Unsel_4AD800();
    void Sel_4AD5A0(E5E2Obj* o, int a);
    void Add_4AD680(E5E2Obj* o, int a);
    void Toggle_4AD860(E5E2Obj* o);
    unsigned char Level_4ADD10();
};
struct E5DFMap88 { char Vis_5DDB50(int x, int y); };   // 0x5DDB50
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
// The view's own vtable (slots +0x20 redraw, +0x130 object at a point).
class E5E2VT {
public:
#define E5E2V(n) virtual void w##n##a(); virtual void w##n##b(); virtual void w##n##c(); \
    virtual void w##n##d();
    E5E2V(0) E5E2V(1)
    virtual void Redraw_20(int on);                                   // +0x20
    virtual void w9(); virtual void w10(); virtual void w11();
    E5E2V(3) E5E2V(4) E5E2V(5) E5E2V(6) E5E2V(7) E5E2V(8) E5E2V(9) E5E2V(10)
    E5E2V(11) E5E2V(12) E5E2V(13) E5E2V(14) E5E2V(15)
    virtual void w16a();
    virtual void Cancel_104();                                        // +0x104
    virtual void w16c(); virtual void w16d();
    virtual void w17a(); virtual void w17b(); virtual void w17c();
    virtual char Click_11c(int x, int y, int a3);                    // +0x11C
    virtual int Select_120(int x, int y, int a3, int a4, int alt);    // +0x120
    virtual void Click_124(int x, int y);                             // +0x124
    virtual void Click_128(int x, int y, int a3);                     // +0x128
    virtual void Box_12c(int a, int b, int c, int d, int e);          // +0x12C
#undef E5E2V
    virtual E5E2Obj* Find_130(int x, int y, int* out, int a4, int a5, int a6, int a7,
                              int a8);                                // +0x130
};
class E5E2_View {
public:
    char pad_00[0x40];
    E5DFOwner40* owner_40;        // +0x40
    char pad_44[0xf0 - 0x44];
    unsigned char mouse_f0;       // +0xF0 panel mouse state
    char pad_f1[0x108 - 0xf1];
    E5E2Table* table_108;         // +0x108
    E5E2Player* player_10c;       // +0x10C
    E5E2Map* map_110;             // +0x110
    char pad_114[0x148 - 0x114];
    int box_148[4];               // +0x148..+0x154
    char pad_158[0x16c - 0x158];
    unsigned char f16c;           // +0x16C
    char pad_16d[0x178 - 0x16d];
    E5E2Obj* f178;                // +0x178
    E5E2Obj* f17c[4];             // +0x17C
    char pad_18c[0x36c - 0x18c];
    E5E2Entry* table_36c;         // +0x36C
    char pad_370[4];
    int table_n_374;              // +0x374
    char pad_378[0x8bc - 0x378];
    int last_x_8bc;               // +0x8BC last select click
    int last_y_8c0;               // +0x8C0
    char pad_8c4[0x8cc - 0x8c4];
    E5E2Obj* f8cc;                // +0x8CC
    E5E2Obj* marks_8d0[10];       // +0x8D0
    int mark_ids_8f8[10];         // +0x8F8
    int mark_next_920;            // +0x920
    void Clamp_5E2690(float* p);
    void Sub_5E2710(int v);
    void Mark_5E2760(int id, int a2, int a3, char flags, int a5, int clear);
    void ClearMarks_5E2850();
    void M_5C5500();
    char Pick_5E1A50(unsigned char mode, unsigned char level, int x, int y, E5E2Pick* out,
                     E5E2Obj* sel, int any);
    void Mark_5E2760(int id, float x, float y, char flags, int a5, int clear);
    int Cmd_5E2370(int x, int y);
    int Cmd_5E2450(int x, int y, int a3);
    char Tip_5E25F0(char** text, int* value, int x, int y);
    char* Text_4A2180(int id);
    char Tip_4A21D0(char** text, int* value, int x, int y);
    void Flash_5D3AA0(int id, int ms, int kind, int clear);
    void Hook_4A1CD0();
    void M_5D40F0(int a, int b, int c, int d);
    int Slot45_5E0C90(int x, int y, int ctrl, int shift);
    int Slot40_5DFF50(int x, int y, int c, int d);
};

// 0x5C5500 — clear the view's live markers, then run the game object's
// slot +0x10 (main tick callback) with (0,0).
MATCH_FUNC(0x5C5500)
void E5E2_View::M_5C5500()
{
    ClearMarks_5E2850();
    g_6645c4->slot_004(0, 0);
}

// 0x5E2690 — clamp a map point into [0, size - 1].
MATCH_FUNC(0x5E2690)
void E5E2_View::Clamp_5E2690(float* p)
{
    if (p[0] < 0.0f)
        p[0] = 0.0f;
    else if (map_110->width_8 <= p[0])
        p[0] = map_110->width_8 - 1.0f;
    if (p[1] < 0.0f)
        p[1] = 0.0f;
    else if (map_110->height_c <= p[1])
        p[1] = map_110->height_c - 1.0f;
}

// 0x5E2710 — every type-1 +0x36C entry with +0x10 == v: +0x08 -= +0x0C.
MATCH_FUNC(0x5E2710)
void E5E2_View::Sub_5E2710(int v)
{
    for (int i = 0; i < table_n_374; i++) {
        E5E2Entry* e = &table_36c[i];
        if (e->type_0 == 1 && e->f10 == v)
            e->f8 -= e->fc;
    }
}

// 0x5E2760 — make a marker object (0x524690, flags 0x22, 0x23 for id 0xB92,
// or-ed with `flags`) in the next of ten slots; with `clear` drop every
// marker first, else drop the old one in the reused slot.
// WIP: one diff: the final `+0x920++` reload/inc/store uses eax, the original
// ecx (tried ++x, x += 1, x = x + 1, index post-inc, result local, an inline
// drop helper, ?: for the flags, Scripts/permute.py --loose).
WIP_FUNC(0x5E2760)
void E5E2_View::Mark_5E2760(int id, int a2, int a3, char flags, int a5, int clear)
{
    if (clear)
        ClearMarks_5E2850();
    if (mark_next_920 == 10)
        mark_next_920 = 0;
    if (!clear) {
        int k = mark_next_920;
        E5E2Obj* o = marks_8d0[k];
        if (o && (o->flags_40 & 4) == 4 && o->type_28 && o->type_28->id_72 == mark_ids_8f8[k]) {
            table_108->mgr_70->Remove_5246F0(o);
            marks_8d0[k] = 0;
        }
    }
    Sub_5E2710(2);
    char f = 0x22;
    if (id == 0xb92)
        f = 0x23;
    if (flags)
        f |= flags;
    marks_8d0[mark_next_920] = table_108->mgr_70->Make_524690(id, a2, a3, 0, 0, f, a5);
    mark_ids_8f8[mark_next_920] = id;
    mark_next_920++;
}

// 0x5E2850 — drop every live marker object and reset the slot index.
MATCH_FUNC(0x5E2850)
void E5E2_View::ClearMarks_5E2850()
{
    for (int i = 0; i < 10; i++) {
        E5E2Obj* o = marks_8d0[i];
        if (o && (o->flags_40 & 4) == 4 && o->type_28 && o->type_28->id_72 == mark_ids_8f8[i]) {
            table_108->mgr_70->Remove_5246F0(o);
            marks_8d0[i] = 0;
        }
    }
    mark_next_920 = 0;
}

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
#ifndef MATCHED_NATIVE
extern int g_6542c0;
WIP_FUNC(0x5DFF50)
int E5E2_View::Slot40_5DFF50(int x, int y, int c, int d)
{
    E5E2Pick pick;
    {
        int mode = g_6645c4->field_1D8;
        if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
            return 0;
    }
    int screen = g_6645c4->field_1DC;
    if (f16c) {
        ((E5E2VT*)this)->Cancel_104();
        if (g_6645c4->field_1DC == 0x15)
            ((E5E2VT*)this)->Box_12c(box_148[0], box_148[1], box_148[2], box_148[3],
                                     c == 0 && d == 0);
        if (screen != 0) {
            if (screen != 8)
                return 1;
            ((E5E2VT*)this)->Click_11c(x, y, 1);
            if (g_6645c4->field_1E0 == 1) {
                f178->b48 = 2;
                f178 = 0;
                for (int i = 0; i < 4; i++) {
                    if (f17c[i]) {
                        f17c[i]->b48 = 2;
                        f17c[i] = 0;
                    }
                }
                g_6645c4->slot_004(0xf, 0);
                if (f8cc) {
                    g_6645c4->slot_005(f8cc->w9c);
                    f8cc = 0;
                    return 1;
                }
            }
            return 1;
        }
        if (g_6645c4->field_1E0 == 5) {
            if (owner_40) {
                owner_40->Notify_c4(this, 0, 0, 0);
                ((E5E2VT*)this)->Redraw_20(1);
            }
            g_6645c4->slot_004(0, 5);
            return 1;
        }
        return 1;
    }
    Hook_4A1CD0();
    if (g_6645c4->Hook_41F660(0))
        return 0;
    int alt = GetAsyncKeyState(0x12) < 0;
    if ((d || c) && screen != 7 && screen != 0x15) {
        if (Pick_5E1A50(0x29, 2, x, y, &pick, 0, 0) == 0x34) {
            if ((pick.obj->b36 & 1) && !(pick.obj->b36 & 8)) {
                if (!c && !d) {
                    player_10c->Unsel_4AD800();
                    player_10c->Add_4AD680(pick.obj, d);
                } else
                    player_10c->Toggle_4AD860(pick.obj);
            } else {
                E5E2Obj* sel = (E5E2Obj*)player_10c->sel_1a4;
                if (sel && (sel->owner_c != player_10c ||
                            player_10c->Level_4ADD10() != pick.obj->kind_8->b95))
                    player_10c->Unsel_4AD800();
                if (!c && !d)
                    player_10c->Sel_4AD5A0(pick.obj, 1);
                else
                    player_10c->Add_4AD680(pick.obj, 1);
            }
            ((E5E2VT*)this)->Redraw_20(1);
        }
        if (c || d || *(short*)(g_6645c4->field_24 + 0x8e0) == 2) {
            if (g_6645c4->field_1E0 != 5)
                return 1;
            if (!owner_40)
                goto state5;
            goto notify5;
        }
    }
    switch (screen) {
    case 4:
        ((E5E2VT*)this)->Click_124(x, y);
        return 1;
    case 5:
        ((E5E2VT*)this)->Click_128(x, y, 0);
        return 1;
    case 7:
        ((E5E2VT*)this)->Click_11c(x, y, c == 0 && d == 0);
        return 1;
    case 8:
        Pick_5E1A50(0x29, 1, x, y, &pick, 0, 0);
        if (((E5E2VT*)this)->Click_11c(x, y, 1) == 9) {
            player_10c->Unsel_4AD800();
            player_10c->Add_4AD680(pick.obj, 0);
        }
        if (g_6645c4->field_1E0 == 1) {
            f178->b48 = 2;
            f178 = 0;
            for (int i = 0; i < 4; i++) {
                if (f17c[i]) {
                    f17c[i]->b48 = 2;
                    f17c[i] = 0;
                }
            }
            g_6645c4->slot_004(0xf, 0);
            if (f8cc) {
                g_6645c4->slot_005(f8cc->w9c);
                f8cc = 0;
                return 1;
            }
        }
        return 1;
    case 14: {
        if (Pick_5E1A50(0x29, 0, x, y, &pick, (E5E2Obj*)player_10c->sel_1a4, 1) != 0x34)
            return 1;
        unsigned char lvl;
        if (pick.obj->attr_18)
            lvl = pick.obj->attr_18->M_41ABD0();
        else if (pick.obj->attr_10)
            lvl = pick.obj->attr_10->M_526430();
        else
            lvl = 0x14;
        if (g_6645c4->field_1D8 == 7) {
            if (pick.obj->kind_8->kind_4 == 0x50) {
                E5E2Obj** pp = pick.obj->sub_1c8;
                for (int k = 0; k < 4; k++) {
                    E5E2Obj* o = pp[k];
                    if (o) {
                        if (o->attr_18) {
                            if (lvl >= (unsigned char)o->attr_18->M_41ABD0())
                                lvl = o->attr_18->M_41ABD0();
                        } else if (o->attr_10) {
                            if (lvl >= (unsigned char)o->attr_10->M_526430())
                                lvl = o->attr_10->M_526430();
                        } else if (lvl >= 0x14)
                            lvl = 0x14;
                        ((E5E0Obj*)o)->Delete_00(1);
                    }
                }
            }
            if (pick.obj)
                ((E5E0Obj*)pick.obj)->Delete_00(1);
        } else
            ((E5E0Obj*)pick.obj)->V_70();
        if (!lvl)
            ((E5E2VT*)this)->Redraw_20(2);
        return 1;
    }
    case 23: {
        if (Pick_5E1A50(0x29, 0, x, y, &pick, (E5E2Obj*)player_10c->sel_1a4, 1) != 0x34)
            return 1;
        unsigned char lvl;
        if (pick.obj->attr_18)
            lvl = pick.obj->attr_18->M_41ABD0();
        else if (pick.obj->attr_10)
            lvl = pick.obj->attr_10->M_526430();
        else
            lvl = 0x14;
        ((E5E0Obj*)pick.obj)->V_74();
        ((E5E0Obj*)pick.obj)->V_64(3);
        if (!lvl)
            ((E5E2VT*)this)->Redraw_20(2);
        return 1;
    }
    case 17:
        if (owner_40) {
            owner_40->Notify_c4(this, 0x11, 0, 0);
            ((E5E2VT*)this)->Redraw_20(1);
            return 1;
        }
        return 1;
    case 16:
        if (Pick_5E1A50(0x29, 1, x, y, &pick, (E5E2Obj*)player_10c->sel_1a4, 1) != 0x34)
            return 1;
        if (owner_40) {
            owner_40->Notify_c4(this, 0x10, pick.obj, 0);
            player_10c->Add_4AD680(pick.obj, 1);
            ((E5E2VT*)this)->Redraw_20(1);
        }
        g_6645c4->slot_004(0, 0);
        return 1;
    case 20:
        if (Pick_5E1A50(0x29, 0, x, y, &pick, 0, 1) != 0x34)
            return 1;
        if ((E5E2Obj*)player_10c->sel_1a4 != pick.obj) {
            player_10c->Unsel_4AD800();
            player_10c->Add_4AD680(pick.obj, 1);
        }
        ((E5E0Obj*)pick.obj)->Act_80(1);
        return 1;
    case 0:
    case 6: {
        if (screen == 6)
            g_6645c4->slot_004(0, 0);
        char r;
        if (*(short*)(g_6645c4->field_24 + 0x8e0) == 2) {
            if (x == last_x_8bc && y == last_y_8c0)
                r = Pick_5E1A50(0x29, 2, x, y, &pick, (E5E2Obj*)player_10c->sel_1a4, 0);
            else
                r = Pick_5E1A50(0x29, 2, x, y, &pick, 0, 0);
            last_x_8bc = -1;
            last_y_8c0 = -1;
            if (r == 0x34) {
                if ((pick.obj->b36 & 1) && !(pick.obj->b36 & 8) && player_10c->nsel_24c > 1) {
                    player_10c->Unsel_4AD800();
                    player_10c->Add_4AD680(pick.obj, 1);
                } else {
                    player_10c->Unsel_4AD800();
                    player_10c->Sel_4AD5A0(pick.obj, 1);
                }
                ((E5E2VT*)this)->Redraw_20(1);
                last_x_8bc = x;
                last_y_8c0 = y;
            } else {
                player_10c->Unsel_4AD800();
                ((E5E2VT*)this)->Redraw_20(1);
            }
            if (g_6645c4->field_1E0 == 5) {
                if (owner_40) {
                notify5:
                    owner_40->Notify_c4(this, 0, 0, 0);
                    ((E5E2VT*)this)->Redraw_20(1);
                }
            state5:
                g_6645c4->slot_004(0, 5);
                return 1;
            }
            return 1;
        }
        if (x == last_x_8bc && y == last_y_8c0)
            r = Pick_5E1A50(0x2a, 1, x, y, &pick, (E5E2Obj*)player_10c->sel_1a4, 1);
        else
            r = Pick_5E1A50(0x2a, 1, x, y, &pick, 0, 1);
        if (r == 0x34 && x == last_x_8bc && y == last_y_8c0 &&
            pick.obj != (E5E2Obj*)player_10c->sel_1a4) {
            player_10c->Unsel_4AD800();
            ((E5E2VT*)this)->Redraw_20(1);
        }
        last_x_8bc = -1;
        last_y_8c0 = -1;
        if (r == 0x34) {
            int mode = g_6645c4->field_1D8;
            if (mode != 5 && player_10c->nsel_24c > 0 && mode != 7) {
                if (((E5E2VT*)this)->Select_120(x, y, 0, -1, alt))
                    return 1;
            }
            if ((pick.obj->b36 & 1) && !(pick.obj->b36 & 8)) {
                if (player_10c->nsel_24c <= 1)
                    return 1;
                player_10c->Unsel_4AD800();
                player_10c->Add_4AD680(pick.obj, 1);
                ((E5E2VT*)this)->Redraw_20(1);
                last_y_8c0 = y;
                last_x_8bc = x;
                return 1;
            }
            if (pick.obj->owner_c != player_10c && player_10c->nsel_24c) {
                mode = g_6645c4->field_1D8;
                if (mode != 5 && mode != 7) {
                    if (((E5E2VT*)this)->Select_120(x, y, 1, -1, alt))
                        return 1;
                }
                if (pick.obj->kind_8->b95 < 2)
                    return 1;
                if (!map_110->b8ecd &&
                    player_10c->map_88->Vis_5DDB50((int)pick.obj->x_38, (int)pick.obj->y_3c) != 0xf)
                    return 1;
                player_10c->Unsel_4AD800();
                player_10c->Sel_4AD5A0(pick.obj, 1);
                ((E5E2VT*)this)->Redraw_20(1);
                last_y_8c0 = y;
                last_x_8bc = x;
                return 1;
            }
            if (pick.obj->kind_8->b95 < 2)
                return 1;
            if (!map_110->b8ecd &&
                player_10c->map_88->Vis_5DDB50((int)pick.obj->x_38, (int)pick.obj->y_3c) != 0xf)
                return 1;
            player_10c->Unsel_4AD800();
            player_10c->Sel_4AD5A0(pick.obj, 1);
            ((E5E2VT*)this)->Redraw_20(1);
            last_y_8c0 = y;
            last_x_8bc = x;
            return 1;
        }
        if (r == 0x33) {
            int mode = g_6645c4->field_1D8;
            if (mode == 5 || mode == 7)
                return 1;
            if (!d) {
                ((E5E2VT*)this)->Select_120(x, y, 1, -1, 0);
                return 1;
            }
            short m0[2];
            short m1;
            if (player_10c->Mouse_a8(&m0[0], &m1, -1, -1, -1, -1, 0, 0) && g_6542c0) {
                Clamp_5E2690(&pick.x);
                player_10c->Goto_dc(pick.x, pick.y, 1.0f);
                Mark_5E2760(0xb92, pick.x, pick.y, 0, 0, 0);
            }
        }
        return 1;
    }
    case 15:
    case 24:
        return 1;
    }
    return 1;
}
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
MATCH_FUNC(0x5E0C90)
int E5E2_View::Slot45_5E0C90(int x, int y, int ctrl, int shift)
{
#ifndef MATCHED_NATIVE
    E5E2Pick pick;
    {
        int mode = g_6645c4->field_1D8;
        if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
            return 0;
    }
    int screen = g_6645c4->field_1DC;
    if (f16c) {
        ((E5E2VT*)this)->Cancel_104();
        return 1;
    }
    Hook_4A1CD0();
    if (screen == 0x14) {
        if (Pick_5E1A50(0x29, 2, x, y, &pick, (E5E2Obj*)player_10c->sel_1a4, 1) == 0x34)
            ((E5E0Obj*)pick.obj)->Act_80(-1);
        return 1;
    }
    if (g_6645c4->Hook_41F660(0))
        return 0;
    int alt = GetAsyncKeyState(0x12) < 0;
    if (mouse_f0 != 1 && mouse_f0 != 2)
        return 0;
    if (*(short*)(g_6645c4->field_24 + 0x8e0) == 2) {
        int mode = g_6645c4->field_1D8;
        if (mode == 5 || mode == 7)
            return 1;
        screen = g_6645c4->field_1DC;
        if (screen == 0) {
            if (!shift) {
                ((E5E2VT*)this)->Select_120(x, y, 1, -1, alt);
                return 1;
            }
            short m0[2];
            short m1;
            if (player_10c->Mouse_a8(&m0[0], &m1, -1, -1, -1, -1, 0, 0) && g_6542c0 &&
                Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
                Clamp_5E2690(&pick.x);
                player_10c->Goto_dc(pick.x, pick.y, 1.0f);
                Mark_5E2760(0xb92, pick.x, pick.y, 0, 0, 0);
            }
            return 1;
        }
        if (screen == 0x15) {
            M_5D40F0(-1, -1, -1, -1);
            ((E5E2VT*)this)->Redraw_20(1);
        }
        g_6645c4->slot_004(0, 0);
        return 1;
    }
    if (g_6645c4->field_1D8 == 7)
        return 1;
    ClearMarks_5E2850();
    if (g_6645c4->field_1DC) {
        g_6645c4->slot_004(0, 0);
        return 1;
    }
    player_10c->Unsel_4AD800();
    ((E5E2VT*)this)->Redraw_20(1);
    return 1;
#else
    return 0;
#endif
}

// 0x5E2370 — player command +0xB4 at the picked map point (mode 0x2A),
// unless the pick hit the 0x32 class; a successful command drops marker
// 0xB91 there. Then game slot 4. (Only with 0x6542C0 and a mouse position.)
#ifndef MATCHED_NATIVE
extern int g_6542c0;
MATCH_FUNC(0x5E2370)
int E5E2_View::Cmd_5E2370(int x, int y)
{
    ClearMarks_5E2850();
    short mx[2];
    short my[2];
    E5E2Pick pick;
    if (g_6542c0 && player_10c->Mouse_a8(&my[0], &mx[1], -1, -1, -1, -1, 0, 0)) {
        int r = 0;
        if (Pick_5E1A50(0x2a, 1, x, y, &pick, 0, 1) != 0x32) {
            Clamp_5E2690(&pick.x);
            r = player_10c->Cmd_b4(pick.obj, pick.x, pick.y);
            if (r)
                Mark_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
        }
        g_6645c4->slot_004(0, 0);
        return r;
    }
    return 0;
}

// 0x5E2450 — player command +0xB8 on the object under the point (view slot
// +0x130; flashes it, or its +0x1C4 owner for kind 0x50), else at the picked
// map point when the pick hits class 0x33 (marker 0xB91, view redraw). Then
// game slot 4.
MATCH_FUNC(0x5E2450)
int E5E2_View::Cmd_5E2450(int x, int y, int a3)
{
    ClearMarks_5E2850();
    short mx[2];
    short my[2];
    int out;
    E5E2Pick pick;
    if (g_6542c0 && player_10c->Mouse_a8(&my[0], &mx[1], -1, -1, -1, -1, 0, 0)) {
        E5E2Obj* o = ((E5E2VT*)this)->Find_130(x, y, &out, -1, 0, 0, 0, a3);
        if (o) {
            int r = player_10c->Cmd_b8(o, o->x_38, o->y_3c);
            if (r) {
                int id = o->id_4;
                if (o->kind_8->kind_4 == 0x50 && o->ref_1c4)
                    id = o->ref_1c4->id_4;
                Flash_5D3AA0(id, 0x5dc, 2, 2);
            }
            g_6645c4->slot_004(0, 0);
            return r;
        }
        if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) == 0x33) {
            Clamp_5E2690(&pick.x);
            int r = player_10c->Cmd_b8(0, pick.x, pick.y);
            if (r)
                Mark_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
            ((E5E2VT*)this)->Redraw_20(1);
            g_6645c4->slot_004(0, 0);
            return r;
        }
        g_6645c4->slot_004(0, 0);
    }
    return 0;
}

// 0x5E25F0 — tooltip: an object picked in mode 0x29 (class 0x34) gives its
// kind's name string (copied to *text) and value; otherwise the base 0x4A21D0.
extern "C" char* __cdecl strcpy(char*, const char*);
#pragma intrinsic(strcpy)
MATCH_FUNC(0x5E25F0)
char E5E2_View::Tip_5E25F0(char** text, int* value, int x, int y)
{
    E5E2Pick pick;
    if (Pick_5E1A50(0x29, 2, x, y, &pick, 0, 1) == 0x34) {
        strcpy(*text, Text_4A2180(pick.obj->kind_8->Name_40A430()));
        *value = pick.obj->kind_8->Value_47ADA0();
        return 1;
    }
    return Tip_4A21D0(text, value, x, y);
}
#endif
