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
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int k);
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
struct T5DF7Draw { char pad_00[0x3d]; unsigned char b3d; };
struct E5DF_Area {
    T5DF7Draw* draw_0;            // +0x00
    void* hwnd_4;                 // +0x04
    void Fill_460180(E5E0_Rect* r, int color);
};
#include "ui/C_vt621F6C.hpp"     // +0x8B0 child panel (slot 8 redraw)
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
struct E5DFAttr10 { char MinType_526430(); };   // 0x526430
struct E5DFAttr18 { char Min_41ABD0(); };   // 0x41ABD0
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
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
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
    struct E5DFMap88* map_88;     // +0x88
    char pad_8c[0x9c - 0x8c];
    int id_9c;                    // +0x9C (0x5E1470)
    char pad_a0[0x168 - 0xa0];
    float x_168;                  // +0x168 view centre
    float y_16c;                  // +0x16C
    char pad_170[0x1a4 - 0x170];
    int sel_1a4;                  // +0x1A4 selection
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
int C_vt62D080::EdgeScroll_5DF040()
{
#ifndef MATCHED_NATIVE
    int mode = g_6645c4->gameMode_1D8;
    if ((mode == 4 || mode == 6 || mode == 7 || mode == 5)
        && !g_6645c4->Hook_41F660(0)
        && ((E5DF_Cfg*)g_6645c4->field_24)->scroll_on
        && GetForegroundWindow() == this->area_20->hwnd_4
        && !((C_cluster_49F630*)0x66ea48)->GetFocusPanel_47DA00()
        && (!((C_cluster_49F630*)0x66ea48)->GetCapturePanel_48F970() || ((C_cluster_49F630*)0x66ea48)->GetCapturePanel_48F970() == (int)this)
        && !this->f8c8) {
        tagRECT_ r;
        tagPOINT_ pt;
        GetWindowRect(this->area_20->hwnd_4, &r);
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

// 0x5DF020 — main game view slot 19 (update): edge scroll, slot 77, then the
// panel-base update 0x4A1160. Placed after 0x5DF040 on purpose: 0x5DF040 only
// matches as the first function in this TU.
MATCH_FUNC(0x5DF020)
int C_vt62D080::Update_5DF020()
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
    *(int*)this = 0x62d080;   // vptr
    field_c4 = 10;
    child_8b0 = 0;
    last_8b4 = 0;
    scrolling_8b8 = 0;
    last_x_8bc = -1;
    last_y_8c0 = -1;
    field_8c4 = 0;
    f8c8 = 0;
    f8cc = 0;
    for (int i = 0; i < 10; i++) {
        marks_8d0[i] = 0;
        mark_ids_8f8[i] = -1;
    }
    mark_next_920 = 0;
    table_n_374 = 0x29;
    if (table_36c)
        free_5F90B0(table_36c);
    table_36c = (E5E2Entry*)calloc_5F8FF0(table_n_374, 0x14);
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

// 0x5DF370 — main game view slot 77 (+0x134): arrow-key scrolling. In game
// modes 4..7 with our window foreground and the +0x78 flag set: on screen 0x12
// each held arrow moves the +0x10C world's +0x1A4 object (slot +0x38) by
// cfg+0x8DC; otherwise the arrows scroll the world (0x4ACA30) by an elapsed-
// time step clamped to cfg+0x8D8 (double for vertical), as 0x5DF040 does for
// the mouse. Redraws this view and +0x8B0 when anything moved.
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall GetKeyboardState(unsigned char* keys);
struct E5DF_KCfg {
    char pad_00[0x8d4];
    unsigned step_div;            // +0x8D4
    float max_step;               // +0x8D8
    float obj_step;               // +0x8DC
};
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
// WIP (full size). TU-state sensitive like 0x5DF040: here VC6 sinks `elapsed =
// now - last` into the else arm (the `(elapsed = 0, 1)` trick does not hold it);
// as the first function of a TU it stays ahead as in the orig. Left then: the
// orig calls the first +0x1A4 Move through `o` (esi; condition temp in eax), ours
// through the CSE'd condition temp (ecx); and the orig loads +0x8B0 into ebp
// (`mov ecx,ebp` before the call), ours into ecx. Tried: o in the condition /
// o->Move first (coalesces into esi), o at function/block scope, a reassigned
// view local or inline helper for the +0x8B0 redraw, SP3, permute --climb 6.
// W7-9: SymPad scan (0..63 enumerators right above it): constant 61 lines, so
// not the C1 symbol counter; the TU dependence comes from earlier bodies.
// W9 (56): plain `if (!scrolling_8c8)` and a cached `scr` flag local: no change.
WIP_FUNC(0x5DF370)
int E5DF_KView::KeyScroll_5DF370()
{
    int moved = 0;
    int mode;
    if (!g_6645c4->Hook_41F660(0)
        && ((mode = g_6645c4->gameMode_1D8) == 4 || mode == 6 || mode == 7 || mode == 5)
        && GetForegroundWindow() == this->area->hwnd_4
        && this->f78) {
    {
        unsigned char keys[256];
        GetKeyboardState(keys);
        short dx = 0;
        short dy = 0;
        E5DF_KCfg* cfg = (E5DF_KCfg*)g_6645c4->field_24;
        if (g_6645c4->field_1DC == 0x12 && this->world && this->world->obj_1a4) {
            E5DF_KObj* o = this->world->obj_1a4;
            if (keys[0x26] > 1) {
                this->world->obj_1a4->Move(o->x + cfg->obj_step, o->y - cfg->obj_step, 0);
                moved = 1;
            }
            if (keys[0x28] > 1) {
                this->world->obj_1a4->Move(o->x - cfg->obj_step, o->y + cfg->obj_step, 0);
                moved = 1;
            }
            if (keys[0x25] > 1) {
                this->world->obj_1a4->Move(o->x - cfg->obj_step, o->y - cfg->obj_step, 0);
                moved = 1;
            }
            if (keys[0x27] > 1) {
                this->world->obj_1a4->Move(o->x + cfg->obj_step, o->y + cfg->obj_step, 0);
                moved = 1;
            }
        } else if (this->world) {
            if (keys[0x25] > 1)
                dx = -1;
            else if (keys[0x27] > 1)
                dx = 1;
            if (keys[0x26] > 1)
                dy = -1;
            else if (keys[0x28] > 1)
                dy = 1;
            if (dx || dy) {
                unsigned long now = timeGetTime();
                unsigned long elapsed = now - this->last_8c4;
                float step;
                if (!this->scrolling_8c8 && (elapsed = 0, 1)) {
                    step = 1.0f;
                    this->scrolling_8c8 = 1;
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
                    this->last_8c4 = now;
                    moved = 1;
                }
            }
        }
        if (!dx && !dy)
            this->scrolling_8c8 = 0;
    }
    if (moved) {
        this->SetRedraw(1);
        E5DF_Panel* p = this->f8b0;
        if (p)
            p->SetRedraw(1);
    }
    return moved;
    }
    this->scrolling_8c8 = moved;
    return 0;
}
#endif

// Main game view (0x62D080) input/mouse slot overrides. One local view: slots
// 8 (+0x20 set redraw), 63 (+0xFC 0x5E0F30), 64 (+0x100 0x5E0F80), 65 (+0x104).

// 0x5DF750 — slot 30 (mouse up): the panel-base 0x4A19E0, timed into the app
// stat slot 13 (0x41C800).
MATCH_FUNC(0x5DF750)
int C_vt62D080::Slot30_5DF750(int a, int b, int c, int d, int e)
{
#ifndef MATCHED_NATIVE
    unsigned long t0 = timeGetTime();
    int r = MouseUp_4A19E0(a, b, c, d, e);
    g_6645c4->Add_41C800(0xd, timeGetTime() - t0);
    return r;
#else
    return 0;
#endif
}

// 0x5DF7A0 — slot 36: in game modes 4..7, redraw on screens 1 and 7..8.
MATCH_FUNC(0x5DF7A0)
int C_vt62D080::Slot36_5DF7A0(int a, int b, int c, int d)
{
    int mode = g_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    int s = g_6645c4->field_1DC;
    if (s == 1 || (s > 6 && s <= 8))
        Redraw_20(1);
    return 1;
}

// 0x5DFE40 — slot 39 (button down): in game modes 4..7; while 0x41F660 holds,
// cancel (+0x16C set: slot 65, else release capture); with +0x16C set forward
// to slot 64; else by screen: 0 = release + slot 63 (code 2, +0xC8/+0xCC) +
// slot 64, 1/7/8 = redraw.
// TU-state sensitive: alone in a scratch TU VC6 emits the screen switch ahead
// of the `+0x16C -> slot 64` arm; here (after the other view bodies) it matches.
MATCH_FUNC(0x5DFE40)
int C_vt62D080::Slot39_5DFE40(int a, int b, int c, int d)
{
    int mode = g_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (g_6645c4->Hook_41F660(0)) {
        if (drag_16c)
            Cancel_104();
        else
            Hook_4A1CD0();
        return 0;
    }
    if (drag_16c) {
        Slot64(a, b);
        return 1;
    }
    switch (g_6645c4->field_1DC) {
    case 0:
        Hook_4A1CD0();
        Slot63(2, mouse_x_c8, mouse_y_cc, c, d);
        Slot64(a, b);
        return 1;
    case 1:
    case 7:
    case 8:
        Redraw_20(1);
        break;
    }
    return 1;
}

// 0x5E0B60 — slot 42: unless 0x41F660 holds, in game modes 4..7: on screen
// 0x13 clear the world selection (0x4AD800, redraw), reset the app screen
// (slot 4 (0x13, 1)) and run slot 63 code 9; other screens capture the mouse.
// The `!= 0x13` if/else (not an early return) gives the original's registers.
MATCH_FUNC(0x5E0B60)
int C_vt62D080::Slot42_5E0B60(int a, int b, int c, int d)
{
    if (!g_6645c4->Hook_41F660(0)) {
        int mode = g_6645c4->gameMode_1D8;
        if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
            if (g_6645c4->field_1DC != 0x13)
                CaptureMouse_4A1C70();
            else {
                if (player_10c->sel_1a4) {
                    player_10c->Unsel_4AD800();
                    Redraw_20(1);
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
int C_vt62D080::Slot44_5E0C10(int a, int b, int c, int d)
{
    int mode = g_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    if (g_6645c4->Hook_41F660(0)) {
        if (drag_16c)
            Cancel_104();
        else
            Hook_4A1CD0();
        return 0;
    }
    if (drag_16c) {
        Slot64(a, b);
        return 1;
    }
    return 0;
}

// 0x5E0F30 — slot 63: the C_view 0x5DA620; on success redraw the +0x8B0 child.
MATCH_FUNC(0x5E0F30)
int C_vt62D080::Slot63_5E0F30(int a, int b, int c, int d, int e)
{
    if (Base_5DA620(a, b, c, d, e)) {
        if (child_8b0)
            child_8b0->SetRedraw_20(1);
        return 1;
    }
    return 0;
}

// 0x5E0F80 — slot 64: the C_view 0x5DA7F0; on success redraw the +0x8B0 child.
MATCH_FUNC(0x5E0F80)
int C_vt62D080::Slot64_5E0F80(int a, int b)
{
    if (Base_5DA7F0(a, b)) {
        if (child_8b0)
            child_8b0->SetRedraw_20(1);
        return 1;
    }
    return 0;
}

// 0x5E0FC0 — main game view draw (slot +0x30): view::draw (0x5D46C0) when a
// game and world are attached, else clear to the background colour; records
// frame/draw timings in app stats 6 and 12.
MATCH_FUNC(0x5E0FC0)
void C_vt62D080::Draw_5E0FC0()
{
#ifndef MATCHED_NATIVE
    unsigned long t0 = timeGetTime();
    int s0 = g_6645c4->M_41C8C0(11);
    if (this->table_108 && this->player_10c)
        Draw_5D46C0();
    else {
        BeginDraw_28(0);
        this->area_20->Fill_460180(&this->rect_24, this->bg_color);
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
int C_vt62D080::Slot75_5E25D0(int a, int b, int c, int d, int e)
{
    SetRect_5D40F0(-1, -1, -1, -1);
    Redraw_20(1);
    return 0;
}

// Main game view (0x62D080) helpers 0x5E2690..0x5E2850: point clamp to the
// map, the C_view +0x36C 0x14-byte table, and the ten +0x8D0 marker objects
// (with their type ids at +0x8F8, next slot +0x920) made through the object
// table's +0x70 manager.

// 0x5C5500 — clear the view's live markers, then run the game object's
// slot +0x10 (main tick callback) with (0,0).
MATCH_FUNC(0x5C5500)
void C_vt62D080::ClearMarkers_5C5500()
{
    ClearMarks_5E2850();
    g_6645c4->slot_004(0, 0);
}

// 0x5E2690 — clamp a map point into [0, size - 1].
MATCH_FUNC(0x5E2690)
void C_vt62D080::Clamp_5E2690(float* p)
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
void C_vt62D080::Sub_5E2710(int v)
{
    for (int i = 0; i < table_n_374; i++) {
        E5E2Entry* e = &table_36c[i];
        if (e->type_0 == 1 && e->f10 == v)
            e->f8 -= e->fc;
    }
}

// 0x5E2760 — make a marker object (0x524690, flags 0x22, 0x23 for id 0xB92,
// or-ed with `flags`) in the next of ten slots; with `clear` drop every
// marker first, else drop the old one in the reused slot. Returns the new
// marker (eax stays live to the ret, which puts the final inc in ecx).
MATCH_FUNC(0x5E2760)
E5E2Obj* C_vt62D080::Mark_5E2760(int id, int a2, int a3, char flags, int a5, int clear)
{
    if (clear)
        ClearMarks_5E2850();
    if (mark_next_920 == 10)
        mark_next_920 = 0;
    if (!clear) {
        int k = mark_next_920;
        E5E2Obj* o = marks_8d0[k];
        if (o && (o->flags_40 & 4) == 4 && o->type_28 && o->type_28->id_72 == mark_ids_8f8[k]) {
            ((E5E2Mgr*)table_108->obj_70)->Remove_5246F0(o);
            marks_8d0[k] = 0;
        }
    }
    Sub_5E2710(2);
    char f = 0x22;
    if (id == 0xb92)
        f = 0x23;
    if (flags)
        f |= flags;
    E5E2Obj* r = ((E5E2Mgr*)table_108->obj_70)->Make_524690(id, a2, a3, 0, 0, f, a5);
    marks_8d0[mark_next_920] = r;
    mark_ids_8f8[mark_next_920] = id;
    mark_next_920++;
    return r;
}

// 0x5E2850 — drop every live marker object and reset the slot index.
MATCH_FUNC(0x5E2850)
void C_vt62D080::ClearMarks_5E2850()
{
    for (int i = 0; i < 10; i++) {
        E5E2Obj* o = marks_8d0[i];
        if (o && (o->flags_40 & 4) == 4 && o->type_28 && o->type_28->id_72 == mark_ids_8f8[i]) {
            ((E5E2Mgr*)table_108->obj_70)->Remove_5246F0(o);
            marks_8d0[i] = 0;
        }
    }
    mark_next_920 = 0;
}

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
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(void* h, tagPOINT_5DF7* p);
extern "C" __declspec(dllimport) int __stdcall ScreenToClient(void* h, tagPOINT_5DF7* p);
static inline unsigned char Level_5DF7F0(E5E2Obj* u)
{
    if (u->attr_18)
        return ((C_vt61DDB0*)u->attr_18)->Min_41ABD0();
    if (u->attr_10)
        return ((C_cluster_525610*)u->attr_10)->MinType_526430();
    return 0x14;
}
#define CTLS_5DF7F0(p) (*(T5DF7Ctl***)((char*)(p) + 0x74))
// WIP (full size, 3 local diffs): (1) case 15's Pick argument loads rotate
// (orig player in edx / pick in ecx, ours ecx / eax); (2) the `out` (+0x17C)
// spill store lands at its definition, the orig stores it in the 0x50 arm
// (defining it there instead makes SP5 cross-jump case 9's code-9 tail into
// case 15's); (3) the rider base is `mov ebp,[f178]; add ebp,0x1C8`, orig
// `mov eax,[f178]; lea ebp,[eax+0x1C8]`. Tried: &sub[0], index loop, an f178
// local, ?: / macro min (the explicit per-arm `if (lv >= L) lv = L` matches).
// W9 (56): ralog -l: (1) is the round-robin cursor, case 15 needs one more pick
// before L920 (ours player=ecx, orig edx). Case 24 Redraw copied into both arms
// (not cross-jumped, +2 picks) and an explicit `slot_004; return 1` copy in
// case 24 (not merged): both worse.
WIP_FUNC(0x5DF7F0)
int C_vt62D080::Slot37_5DF7F0(int a, int b, int c, int d)
{
    short x0, y0, x1, y1;
    tagPOINT_5DF7 pt;
    E5E2Pick pick;
    int mode;
    if (!g_6645c4->Hook_41F660(0)
        && ((mode = g_6645c4->gameMode_1D8) == 4 || mode == 6 || mode == 7 || mode == 5)) {
    int screen = g_6645c4->field_1DC;
    switch (screen) {
    case 18:
        if (Pick_5E1A50(0x29, 0, a, b, &pick, (E5E2Obj*)player_10c->sel_1a4, 1) == 0x34) {
            player_10c->Unsel_4AD800();
            player_10c->Add_4AD680(pick.obj, 1);
            Redraw_20(1);
            if (pick.obj->attr_10) {
                ((T5DF7Unit*)pick.obj)->Box_52AD70(&x0, &y0, &x1, &y1);
                pt.x = pick.sx - x0;
                pt.y = pick.sy - y0;
                if (area_20->draw_0->b3d == 1)
                    ClientToScreen(area_20->hwnd_4, &pt);
                if (area_20->draw_0->b3d == 1)
                    ScreenToClient(area_20->hwnd_4, &pt);
                Slot63(4, pt.x, pt.y, c, d);
            }
        }
        return 1;
    case 1:
        if (Pick_5E1A50(0x28, 0, a, b, &pick, 0, 1) == 0x33) {
            Clamp_5E2690(&pick.x);
            int pl = g_6645c4->field_424;
            if (pl != -1) {
                T5DF7Ctl* ctl = CTLS_5DF7F0(player_10c)[pl];
                if (ctl) {
                    ctl->Prep_28(&pick.x, &pick.y, table_108, 0);
                    player_10c->Place_c8(pl, pick.x, pick.y, 0);
                    return 1;
                }
                ctl = CTLS_5DF7F0(((E5E2Player**)table_108->players_4c)[0])[pl];
                if (ctl) {
                    ctl->Prep_28(&pick.x, &pick.y, table_108, 0);
                    ((E5E2Player**)table_108->players_4c)[0]->Place_c8(pl, pick.x, pick.y, 0);
                }
            }
        }
        return 1;
    case 9:
    case 10:
    case 19:
    case 22:
        if (player_10c->sel_1a4) {
            player_10c->Unsel_4AD800();
            Redraw_20(1);
        }
        if (screen == 0x13)
            g_6645c4->slot_004(screen, 0);
        Slot63(9, a, b, c, d);
        return 1;
    case 2:
    case 3:
    case 17:
        if (player_10c->sel_1a4) {
            player_10c->Unsel_4AD800();
            Redraw_20(1);
        }
    case 21:
        Slot63(3, a, b, c, d);
        return 1;
    case 24: {
        char r = Pick_5E1A50(0x2a, 1, a, b, &pick, 0, 1);
        if (owner_40) {
            if (r == 0x34) {
                owner_40->Notify_c4(this, 0x19, pick.obj, (int)pick.obj);
                player_10c->Add_4AD680(pick.obj, 1);
            } else {
                owner_40->Notify_c4(this, 0x1a, (E5E2Obj*)(int)pick.x, (int)pick.y);
                SetRect_5D40F0((int)pick.x, (int)pick.y, (int)pick.x, (int)pick.y);
            }
            Redraw_20(1);
        }
        g_6645c4->slot_004(0, 0);
        return 1;
    }
    case 15:
        if (Pick_5E1A50(0x29, 0, a, b, &pick, (E5E2Obj*)player_10c->sel_1a4, 1) == 0x34
            && ((T5DF7Kind*)pick.obj->kind_8)->w16 != 0x22) {
            unsigned char lv = Level_5DF7F0(pick.obj);
            f8cc = (E5E2Obj*)g_6645c4->CurrentPlayer_41F840();
            g_6645c4->SelectPlayer_014(((T5DF7Owner*)pick.obj->owner_c)->w9c);
            ((T5DF7Sel*)g_6645c4)->Set(((T5DF7Kind*)pick.obj->kind_8)->w10, 0, 0);
            preview_178 = pick.obj;
            pick.obj->b48 = 7;
            E5E2Obj** out = f17c;
            for (int i = 0; i < 4; i++)
                f17c[i] = 0;
            if (preview_178->kind_8->kind_4 == 0x50) {
                ((T5DF7Sel*)g_6645c4)->Set(((T5DF7Kind*)pick.obj->kind_8)->w10, 0, 0);
                E5E2Obj** src = preview_178->sub_1c8;
                for (int k = 0; k < 4; k++, src++, out++) {
                    E5E2Obj* u = *src;
                    if (u) {
                        if (u->attr_18) {
                            if (lv >= ((C_vt61DDB0*)u->attr_18)->Min_41ABD0())
                                lv = ((C_vt61DDB0*)u->attr_18)->Min_41ABD0();
                        } else if (u->attr_10) {
                            if (lv >= ((C_cluster_525610*)u->attr_10)->MinType_526430())
                                lv = ((C_cluster_525610*)u->attr_10)->MinType_526430();
                        } else if (lv >= 0x14)
                            lv = 0x14;
                        *out = u;
                        u->b48 = 7;
                    }
                }
            }
            if (lv == 0)
                Redraw_20(2);
            g_6645c4->slot_004(8, 1);
            if (preview_178->attr_10) {
                ((T5DF7Unit*)preview_178)->Box_52AD70(&x0, &y0, &x1, &y1);
                pt.x = pick.sx - x0;
                pt.y = pick.sy - y0;
                if (area_20->draw_0->b3d == 1)
                    ClientToScreen(area_20->hwnd_4, &pt);
            }
            Slot63(9, a, b, c, d);
        }
        return 1;
    default:
        CaptureMouse_4A1C70();
        return 1;
    }
    }
    return 0;
}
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
// WIP 2026-12-17 (Scripts/guided_search.py) blk 8 -> 2: Redraw_20(1) in both selection arms, the
// `b95 < 2` exit breaks to the final return 1.
WIP_FUNC(0x5DFF50)
int C_vt62D080::Slot40_5DFF50(int x, int y, int c, int d)
{
    E5E2Pick pick;
    {
        int mode = g_6645c4->gameMode_1D8;
        if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
            return 0;
    }
    int screen = g_6645c4->field_1DC;
    if (drag_16c) {
        Cancel_104();
        if (g_6645c4->field_1DC == 0x15)
            Box_12c(box_148[0], box_148[1], box_148[2], box_148[3],
                                     c == 0 && d == 0);
        if (screen != 0) {
            if (screen != 8)
                return 1;
            Click_11c(x, y, 1);
            if (g_6645c4->field_1E0 == 1) {
                preview_178->b48 = 2;
                preview_178 = 0;
                for (int i = 0; i < 4; i++) {
                    if (f17c[i]) {
                        f17c[i]->b48 = 2;
                        f17c[i] = 0;
                    }
                }
                g_6645c4->slot_004(0xf, 0);
                if (f8cc) {
                    g_6645c4->SelectPlayer_014(f8cc->w9c);
                    f8cc = 0;
                    return 1;
                }
            }
            return 1;
        }
        if (g_6645c4->field_1E0 == 5) {
            if (owner_40) {
                owner_40->Notify_c4(this, 0, 0, 0);
                Redraw_20(1);
            }
            g_6645c4->slot_004(0, 5);
            return 1;
        }
        return 1;
    }
    Hook_4A1CD0();
    if (g_6645c4->Hook_41F660(0))
        return 0;
    int alt = GetKeyState(0x12) < 0;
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
            Redraw_20(1);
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
        Click_124(x, y);
        return 1;
    case 5:
        Click_128(x, y, 0);
        return 1;
    case 7:
        Click_11c(x, y, c == 0 && d == 0);
        return 1;
    case 8:
        Pick_5E1A50(0x29, 1, x, y, &pick, 0, 0);
        if (Click_11c(x, y, 1) == 9) {
            player_10c->Unsel_4AD800();
            player_10c->Add_4AD680(pick.obj, 0);
        }
        if (g_6645c4->field_1E0 == 1) {
            preview_178->b48 = 2;
            preview_178 = 0;
            for (int i = 0; i < 4; i++) {
                if (f17c[i]) {
                    f17c[i]->b48 = 2;
                    f17c[i] = 0;
                }
            }
            g_6645c4->slot_004(0xf, 0);
            if (f8cc) {
                g_6645c4->SelectPlayer_014(f8cc->w9c);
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
            lvl = pick.obj->attr_18->Min_41ABD0();
        else if (pick.obj->attr_10)
            lvl = pick.obj->attr_10->MinType_526430();
        else
            lvl = 0x14;
        if (g_6645c4->gameMode_1D8 == 7) {
            if (pick.obj->kind_8->kind_4 == 0x50) {
                E5E2Obj** pp = pick.obj->sub_1c8;
                for (int k = 0; k < 4; k++) {
                    E5E2Obj* o = pp[k];
                    if (o) {
                        if (o->attr_18) {
                            if (lvl >= (unsigned char)o->attr_18->Min_41ABD0())
                                lvl = o->attr_18->Min_41ABD0();
                        } else if (o->attr_10) {
                            if (lvl >= (unsigned char)o->attr_10->MinType_526430())
                                lvl = o->attr_10->MinType_526430();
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
            Redraw_20(2);
        return 1;
    }
    case 23: {
        if (Pick_5E1A50(0x29, 0, x, y, &pick, (E5E2Obj*)player_10c->sel_1a4, 1) != 0x34)
            return 1;
        unsigned char lvl;
        if (pick.obj->attr_18)
            lvl = pick.obj->attr_18->Min_41ABD0();
        else if (pick.obj->attr_10)
            lvl = pick.obj->attr_10->MinType_526430();
        else
            lvl = 0x14;
        ((E5E0Obj*)pick.obj)->V_74();
        ((E5E0Obj*)pick.obj)->V_64(3);
        if (!lvl)
            Redraw_20(2);
        return 1;
    }
    case 17:
        if (owner_40) {
            owner_40->Notify_c4(this, 0x11, 0, 0);
            Redraw_20(1);
            return 1;
        }
        return 1;
    case 16:
        if (Pick_5E1A50(0x29, 1, x, y, &pick, (E5E2Obj*)player_10c->sel_1a4, 1) != 0x34)
            return 1;
        if (owner_40) {
            owner_40->Notify_c4(this, 0x10, pick.obj, 0);
            player_10c->Add_4AD680(pick.obj, 1);
            Redraw_20(1);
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
                    Redraw_20(1);
                } else {
                    player_10c->Unsel_4AD800();
                    player_10c->Sel_4AD5A0(pick.obj, 1);
                    Redraw_20(1);
                }
                last_x_8bc = x;
                last_y_8c0 = y;
            } else {
                player_10c->Unsel_4AD800();
                Redraw_20(1);
            }
            if (g_6645c4->field_1E0 == 5) {
                if (owner_40) {
                notify5:
                    owner_40->Notify_c4(this, 0, 0, 0);
                    Redraw_20(1);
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
            Redraw_20(1);
        }
        last_x_8bc = -1;
        last_y_8c0 = -1;
        if (r == 0x34) {
            int mode = g_6645c4->gameMode_1D8;
            if (mode != 5 && player_10c->nsel_24c > 0 && mode != 7) {
                if (Select_120(x, y, 0, -1, alt))
                    return 1;
            }
            if ((pick.obj->b36 & 1) && !(pick.obj->b36 & 8)) {
                if (player_10c->nsel_24c <= 1)
                    return 1;
                player_10c->Unsel_4AD800();
                player_10c->Add_4AD680(pick.obj, 1);
                Redraw_20(1);
                last_y_8c0 = y;
                last_x_8bc = x;
                return 1;
            }
            if (pick.obj->owner_c != player_10c && player_10c->nsel_24c) {
                mode = g_6645c4->gameMode_1D8;
                if (mode != 5 && mode != 7) {
                    if (Select_120(x, y, 1, -1, alt))
                        return 1;
                }
                if (pick.obj->kind_8->b95 < 2)
                    break;
                if (!map_110->b8ecd &&
                    player_10c->map_88->Vis_5DDB50((int)pick.obj->x_38, (int)pick.obj->y_3c) != 0xf)
                    return 1;
                player_10c->Unsel_4AD800();
                player_10c->Sel_4AD5A0(pick.obj, 1);
                Redraw_20(1);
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
            Redraw_20(1);
            last_y_8c0 = y;
            last_x_8bc = x;
            return 1;
        }
        if (r == 0x33) {
            int mode = g_6645c4->gameMode_1D8;
            if (mode == 5 || mode == 7)
                return 1;
            if (!d) {
                Select_120(x, y, 1, -1, 0);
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
int C_vt62D080::Slot45_5E0C90(int x, int y, int ctrl, int shift)
{
#ifndef MATCHED_NATIVE
    E5E2Pick pick;
    {
        int mode = g_6645c4->gameMode_1D8;
        if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
            return 0;
    }
    int screen = g_6645c4->field_1DC;
    if (drag_16c) {
        Cancel_104();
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
    int alt = GetKeyState(0x12) < 0;
    if (mouse_f0 != 1 && mouse_f0 != 2)
        return 0;
    if (*(short*)(g_6645c4->field_24 + 0x8e0) == 2) {
        int mode = g_6645c4->gameMode_1D8;
        if (mode == 5 || mode == 7)
            return 1;
        screen = g_6645c4->field_1DC;
        if (screen == 0) {
            if (!shift) {
                Select_120(x, y, 1, -1, alt);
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
            SetRect_5D40F0(-1, -1, -1, -1);
            Redraw_20(1);
        }
        g_6645c4->slot_004(0, 0);
        return 1;
    }
    if (g_6645c4->gameMode_1D8 == 7)
        return 1;
    ClearMarks_5E2850();
    if (g_6645c4->field_1DC) {
        g_6645c4->slot_004(0, 0);
        return 1;
    }
    player_10c->Unsel_4AD800();
    Redraw_20(1);
    return 1;
#else
    return 0;
#endif
}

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
class T5E10Type { public: char pad_00[0x5e]; short w5e; short w60; char pad_62[0x70 - 0x62]; unsigned char b70; };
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
    E5DFAttr10* attr_10;          // +0x10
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
    T5E10Type* type_18;           // +0x18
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
static inline C_vt62D238* W_5E1070() { return (C_vt62D238*)g_6645c4->world_41C; }
extern int __cdecl rand_5FCA45();
static inline unsigned char Level_5E1070(T5E10Unit* u)
{
    if (u->attr_18)
        return u->attr_18->Min_41ABD0();
    if (u->attr_10)
        return u->attr_10->MinType_526430();
    return 0x14;
}
#define GAME_5E1070 ((T5E10Game*)g_6645c4->CurrentPlayer_41F840())
MATCH_FUNC(0x5E1070)
unsigned char C_vt62D080::Click_5E1070(int x, int y, int notify)
{
    char sel = 1;
    int id = -1;
    E5E2Pick pick;
    if (!g_6542c0)
        return 0;
    if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) != 0x33)
        return 0;
    Clamp_5E2690(&pick.x);
    int pl = g_6645c4->field_424;
    if (pl == -1)
        return 0;
    if (GAME_5E1070->ctls_74[pl] == 0)
        return 0;
    T5E10Ctl* ctl = GAME_5E1070->ctls_74[pl];
    int flag = 1;
    if (g_6645c4->field_1E0 == 3)
        flag = 0;
    ctl->Prep_28(&pick.x, &pick.y, table_108, flag);
    if (g_6645c4->field_1DC == 8)
        sel = 0;
    int r = ctl->Cmd_24(g_6645c4->CurrentPlayer_41F840(), pick.x, pick.y, &id, sel, ctl->b6c,
                                  0, 1, 1, 1, 0, 0);
    if (r == 0) {
        int screen = g_6645c4->field_1DC;
        if (screen == 1) {
            if (!GAME_5E1070->Place_c8(pl, pick.x, pick.y, 0))
                return 0;
            if (notify)
                g_6645c4->slot_004(0, 0);
            return 1;
        }
        if (screen != 8)
            return 0;
        T5E10Unit* u;
        if (g_6645c4->field_1E0 == 1) {
            for (int i = 0; i < 4; i++) {
                T5E10Unit* v = (T5E10Unit*)f17c[i];
                if (v)
                    v->Move_38(pick.x - preview_178->x_38 + v->x_38, pick.y - preview_178->y_3c + v->y_3c, 0);
            }
            u = (T5E10Unit*)preview_178;
            u->Move_38(pick.x, pick.y, 0);
        } else {
            u = GAME_5E1070->Make_a4(pl, pick.x, pick.y, 0, 1);
            if (!u)
                return 0;
            if (ctl && ctl->type_18 && (ctl->type_18->b70 & 4)) {
                short v = g_6645c4->field_426;
                short n;
                if (ctl->type_18->w60 == 1) {
                    if (u->attr_18)
                        u->attr_18->Set_1c(u->attr_10, (unsigned char)v);
                    if (u->kind_8->kind_4 == 0x50)
                        u->b21c = (unsigned char)v;
                    short m = ctl->type_18->w5e;
                    n = (short)(rand_5FCA45() * m / 0x7fff);
                    if (n >= m)
                        n = m - 1;
                } else {
                    u->SetFacing_52C200((char)v);
                    short m = ctl->type_18->w60;
                    n = (short)(rand_5FCA45() * m / 0x7fff);
                    if (n >= m)
                        n = m - 1;
                }
                ((T5E10Sel*)g_6645c4)->Set(pl, n, g_6645c4->field_428);
            }
        }
        if (!u)
            return 0;
        if (Level_5E1070(u) == 0) {
            Redraw_20(2);
            return 1;
        }
        Redraw_20(1);
        return 1;
    }
    if (r == 9 && g_6645c4->field_1DC == 8) {
        T5E10Unit* t = ((T5E10Unit*)W_5E1070()->GetObject_5EA420(id));
        if (!t)
            return 0;
        T5E10Unit* q = GAME_5E1070->Make_a4(pl, pick.x, pick.y, 0, 1);
        if (!q)
            return 0;
        if (t->kind_8->kind_4 == 0x50) {
            if (t->ref_1c4) {
                q->Target_e0(t->ref_1c4, 0);
                return 9;
            }
            q->Target_e0(t, 0);
            return 9;
        }
        q->Target_e0(t, 0);
        return 9;
    }
    return 0;
}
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
extern void __cdecl sub_5F90B0(void* p);   // free
extern int g_6542c0;
extern int g_65e578;              // last clicked object id
extern int g_772240;              // last click x
extern int g_772244;              // last click y
extern unsigned long g_77223c;    // last click time
// WIP 2026-12-17 (Scripts/guided_search.py, blk 54 -> 1): `d < f158` arm first and the
// `!a3` exit joined to the later `return 0` fixed every register; left: the original lays
// the 0xBFB/picked arm after the big out-of-range block (ours right after the test: one
// moved block, jump sizes shift by 6 bytes). The no-else spelling gives the same layout.
// blk-near 2026-12-18: 2 tries + guided_search, best blk 1 (baseline), no drop.
// Left: 0xBFB block after big out-of-range block vs right after test; inverted d >= f158 arms gave
// big block first but swapped 0xBFB/0xBFC block order (11); independent ifs no-else stayed 1.
// close-wave 2026-12-18: the orig's 0xBFB block shares only the call with 0xBFC (n=1 merge, not in
// the jumps.sh FlowOpts log) and sits between the big block's `return 1` and 0xBFC. Labels don't move
// it: `goto close` with close: before or after bad:, the big block moved out of the loop under its own
// label, `break` instead of goto picked, `sk->f158 > d`, `!(d >= f158)`, nested if for f134: all 1.
// Inverted arms (also with goto close) give big, 0xBFC, 0xBFB with the merge reversed (11); per-site
// 0xBFC copies 75/44.
WIP_FUNC(0x5E1470)
int C_vt62D080::Order_5E1470(int x, int y, int a3, int a4, int a5)
{
    short count;
    E5E2Obj** list;
    int out;
    E5E2Pick pick;
    ClearMarks_5E2850();
    if (!g_6542c0)
        return 0;
    list = 0;
    if (!player_10c->Mouse_a8((short*)&list, &count, -1, -1, -1, -1, 0, 0))
        return 0;
    if (g_6645c4->field_1C90)
        a5 = 1;
    E5E2Obj* o = Find_130(x, y, &out, a4, 0, 0, 0, a5);
    if (o || (g_65e578 != -1 && abs(g_772240 - x) < 20 && abs(g_772244 - y) < 20 &&
              timeGetTime() - g_77223c <= 300 &&
              (o = ((E5E2Obj*)table_108->GetObject_5EA420(g_65e578))) != 0 && ((E5E1Unit*)o)->Ok_d4())) {
        if (out) {
            for (int k = 0; k < player_10c->nsel_24c; k++) {
                E5E1Unit* s = (E5E1Unit*)player_10c->sels_1a8[k];
                if (s && ((E5E2Obj*)s)->kind_8->kind_4 >= 0x46 && s->M_52BDA0()) {
                    E5E2Kind* sk = ((E5E2Obj*)s)->kind_8;
                    float d = s->Dist_52B460(o);
                    if (d < sk->f158) {
                        g_6645c4->slot_017(0xbfb, player_10c->id_9c);
                        goto picked;
                    } else {
                        if (d > sk->f134 && s->Range_118() == 0.0f) {
                            {
                                if (*(short*)(g_6645c4->field_24 + 0x8e0) != 2)
                                    goto bad;
                                char any = 0;
                                for (short q = 0; q < count; q++) {
                                    if (list[q]->kind_8->b95 != 3)
                                        goto bad;
                                    if (list[q]->kind_8->f134 > 0.0f)
                                        any = 1;
                                }
                                if (out && any)
                                    goto bad;
                                if (!player_10c->Mouse_a8((short*)&list, &count, 3, -1, -1, -1, 0, 0))
                                    goto bad;
                                int ok = 0;
                                void* buf = 0;
                                for (short r = 0; r < count; r++) {
                                    short n2;
                                    player_10c->List_59E910(&buf, &n2, list[r]->kind_8->w10);
                                    if (n2 > 0 || (list[r]->kind_8->b30 > 0 && list[r]->kind_8->b200)) {
                                        ok = 1;
                                        g_6645c4->slot_004(0x6f, 1);
                                        M_5C56B0(0, x, y, 0, 0);
                                        break;
                                    }
                                }
                                if (buf)
                                    sub_5F90B0(buf);
                                if (ok)
                                    return 1;
                            }
                            goto bad;
                        }
                    }
                }
            }
        }
        goto picked;
    bad:
        g_6645c4->slot_017(0xbfc, player_10c->id_9c);
    picked:
        if (o) {
            int r;
            if (a5 && o == Find_130(x, y, 0, 3, 0, 0, 0, a5)) {
                if (o->kind_8->kind_4 == 0x50 && o->kind_8->id_16 != 0x27 && o->ref_1c4)
                    o = o->ref_1c4;
                r = player_10c->Cmd_59F400(o);
            } else {
                if (o->kind_8->kind_4 == 0x50 && o->kind_8->id_16 != 0x27 && o->ref_1c4)
                    o = o->ref_1c4;
                r = player_10c->Cmd_bc(o, o->x_38, o->y_3c);
            }
            if (r) {
                int id = o->id_4;
                if (o->kind_8->kind_4 == 0x50 && o->ref_1c4)
                    id = o->ref_1c4->id_4;
                Flash_5D3AA0(id, 0x5dc, 2, 2);
            }
            return r;
        }
    }
    if (!a3)
        goto none;
    {
        for (short q = 0; q < count; q++)
            if (list[q]->kind_8->b95 != 3)
                goto move;
    }
    if (*(short*)(g_6645c4->field_24 + 0x8e0) != 2) {
    none:
        return 0;
    }
    if (!player_10c->Mouse_a8((short*)&list, &count, 3, -1, -1, -1, 0, 0))
        return 0;
    {
        void* buf = 0;
        for (short r = 0; r < count; r++) {
            short n2;
            player_10c->List_59E910(&buf, &n2, list[r]->kind_8->w10);
            if (n2 > 0 || (list[r]->kind_8->b30 > 0 && list[r]->kind_8->b200)) {
                g_6645c4->slot_004(0x6f, 1);
                M_5C56B0(0, x, y, 0, 0);
                break;
            }
        }
        if (buf)
            sub_5F90B0(buf);
    }
    return 0;
move:
    if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 1) != 0x33)
        return 0;
    Clamp_5E2690(&pick.x);
    {
        int r = player_10c->Cmd_b4(0, pick.x, pick.y);
        if (r)
            Mark_5E2760(0xb91, pick.x, pick.y, 0, -1, 1);
        return r;
    }
}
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
struct E5E1Hit {                  // 0x771F08 hit list entry (0x5D9B00)
    int id;
    short level;
    short prio;
    short s8;
    short sa;
};
extern E5E1Hit g_771f08[64];
struct E5E1Hit20 { int d[5]; };
struct E5E1Task { char pad_00[6]; short act_6; };
struct E5E1Tasks {
    virtual void v00();
    virtual E5E1Task* Find_04(E5E2Obj* actor, E5E2Kind* kind, E5E2Obj* target, int a4, int a5,
                              int a6, short act, int a8);                // +0x04
    virtual int Ok_08(E5E1Task* t);                                     // +0x08
};
MATCH_FUNC(0x5E1F30)
E5E2Obj* C_vt62D080::Find_5E1F30(int x, int y, int* out, short act, int score_only,
                                E5E2Kind* kind, E5E2Obj* actor, int a8)
{
    E5E2Obj** list = 0;
    int count;
    int scores[64];
    int flags[64];
    E5E1Hit recs[64];
    if (out)
        *out = 0;
    int n = Hits_114(x, y, 10, 0x1e, 0xf, 4, 1);
    if (n == 0)
        return 0;
    int i;
    int front = 0;
    int back = n - 1;
    for (i = n - 1; i >= 0; i--) {
        E5E2Obj* o;
        if (g_771f08[i].id >= 0 && (o = ((E5E2Obj**)table_108->ids_ac)[g_771f08[front].id]) != 0 &&
            o->kind_8->id_16 == 0xf)
            *(E5E1Hit20*)&recs[front++] = *(E5E1Hit20*)&g_771f08[i];
        else
            *(E5E1Hit20*)&recs[back--] = *(E5E1Hit20*)&g_771f08[i];
    }
    if (kind)
        count = 1;
    else if (!player_10c->Mouse_a8((short*)&list, (short*)&count, -1, -1, -1, -1, 0, 0))
        return 0;
    for (i = 0; i < n; i++) {
        scores[i] = 0;
        flags[i] = 0;
    }
    for (int j = 0; j < (short)count; j++) {
        E5E2Kind* cur;
        if (kind)
            cur = kind;
        else
            cur = list[j]->kind_8;
        for (int k = 0; k < n; k++) {
            if (recs[k].id < 0)
                continue;
            E5E2Obj* o = ((E5E2Obj**)table_108->ids_ac)[recs[k].id];
            if (!o || o->b48 >= 7)
                continue;
            if (score_only) {
                scores[k] += Score_f8(o, recs[k].level);
                continue;
            }
            E5E1Task* t;
            if (actor)
                t = cur->tasks_f8->Find_04(actor, cur, o, 0, 0, 0, act, a8);
            else
                t = cur->tasks_f8->Find_04(list[j], cur, o, 0, 0, 0, act, a8);
            if (t && (act == -1 || t->act_6 == act)) {
                scores[k] += Score_f8(o, recs[k].level);
                if (cur->tasks_f8->Ok_08(t))
                    flags[k] = 1;
            } else if (cur->b10c) {
                i = 0;
                if (i < player_10c->nkinds_70) {
                    while (1) {
                        E5E2Kind* like = player_10c->kinds_74[i];
                        if (like && like->id_16 == cur->id_16 && like->kind_4 == cur->kind_4 &&
                            like->b10c == cur->b10c) {
                            if (actor)
                                t = like->tasks_f8->Find_04(actor, like, o, 0, 0, 0, act, 0);
                            else
                                t = like->tasks_f8->Find_04(list[j], like, o, 0, 0, 0, act, 0);
                            if (t && (act == -1 || t->act_6 == act)) {
                                scores[k] += Score_f8(o, recs[k].level);
                                if (like->tasks_f8->Ok_08(t))
                                    flags[k] = 1;
                                break;
                            }
                        }
                        if (++i >= player_10c->nkinds_70)
                            break;
                    }
                }
            }
        }
    }
    int best = 0;
    E5E2Obj* found = 0;
    for (i = 0; i < n; i++) {
        if (scores[i] > best) {
            found = ((E5E2Obj**)table_108->ids_ac)[recs[i].id];
            if (out)
                *out = flags[i];
            best = scores[i];
        }
    }
    return found;
}

// 0x5E2370 — player command +0xB4 at the picked map point (mode 0x2A),
// unless the pick hit the 0x32 class; a successful command drops marker
// 0xB91 there. Then game slot 4. (Only with 0x6542C0 and a mouse position.)
#ifndef MATCHED_NATIVE
extern int g_6542c0;
MATCH_FUNC(0x5E2370)
int C_vt62D080::Cmd_5E2370(int x, int y)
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
int C_vt62D080::Cmd_5E2450(int x, int y, int a3)
{
    ClearMarks_5E2850();
    short mx[2];
    short my[2];
    int out;
    E5E2Pick pick;
    if (g_6542c0 && player_10c->Mouse_a8(&my[0], &mx[1], -1, -1, -1, -1, 0, 0)) {
        E5E2Obj* o = Find_130(x, y, &out, -1, 0, 0, 0, a3);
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
            Redraw_20(1);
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
char C_vt62D080::Tip_5E25F0(char** text, int* value, int x, int y)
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
