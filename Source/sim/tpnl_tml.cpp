// TRIBE_Panel_Timeline — the 0x62C064 screen: its small methods 0x5AD410..0x5AED60 and
// the record helpers 0x5B0800..0x5B08F0, moved out of free_sim.cpp. Layout and
// notes: sim/C_vt62C064.hpp.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt62B5A0.hpp"   // downcasts of folded views
#include "engine-late/C_vt62C9CC.hpp"
#include "C_vt62C064.hpp"
#include "sim/C_vt62C064.hpp"
#include "ui/T51E7F0Entry.hpp"

// 0x5AD270 — TRIBE_Panel_Timeline constructor (0x27C bytes, new'd by 0x4A6730): panel
// base ctor 0x4A0270, zero/default the screen fields, install vtable 0x62C064,
// clear the two 10-entry and two 8-entry pointer tables, marker size 16x16.
#include "ui/C_vt621F6C.hpp"
#include "crt/win32_imports.hpp"
class C_vt62C064_5AD270 : public C_vt621F6C_4A0270 {
public:
    char pad_f8[0x100 - 0xf8];
    int font_100, line_h_104, c_108, font_10c, h_110, c_114, font_118, h_11c, c_120, font_124, h_128, c_12c;
    int f130;
    int color_134;
    int color_138;
    int color_13c;
    char pad_140[0x144 - 0x140];
    int text_color_144;
    int f148;
    int f14c;
    int f150;
    int shape_154;
    short f158;
    short h_15a;
    int shape_15c;
    short f160;
    short h_162;
    int shape_164;
    short f168;
    short f16a;
    int fillColor_16c;
    unsigned char f170;
    char pad_171[3];
    int f174;
    unsigned char frameColor_178;
    char pad_179[0x180 - 0x179];
    int frameMode_180;
    unsigned char bevel_184, bevel_185, bevel_186, bevel_187, bevel_188, bevel_189;
    char pad_18a[0x1a8 - 0x18a];
    int groups_1a8;
    char pad_1ac[0x1bc - 0x1ac];
    unsigned char f1bc;
    char pad_1bd[3];
    int enabled_1c0;
    int mode_1c4;
    char pad_1c8[0x1d8 - 0x1c8];
    int cols_1d8;
    int count_1dc;
    int items_1e0;
    int count_1e4;
    int items_1e8;
    int a_1ec[10];
    int value_214[10];
    int c_23c[8];
    int d_25c[8];
    C_vt62C064_5AD270();
};

// ---- 0x5AD410-0x5AED60: methods of the screen itself (formerly sim/free_sim.cpp).
class Td5ad430 {
public:
    void Other_5ad430();
};

// 0x5AD430 — TRIBE_Panel_Timeline destructor body (called by the deleting dtor 0x5AD410):
// free the column records (+0x1E0, 0x5B0970 each) and the legend markers
// (+0x1E8, 0x5B08C0 each) with their arrays, the three shapes (+0x154/+0x15C/
// +0x164), destroy the four text-panel tables (0x4A2120), then the panel base
// dtor 0x4A03B0. The vtable store is compiler-emitted (EH state 0 = base).
#ifndef MATCHED_NATIVE
class B5AD430 {
public:
    virtual void vslot_00(int a1);
    ~B5AD430();                    // 0x4A03B0
};
class C_vt62C064_5AD430 : public B5AD430 {
public:
    virtual void vslot_00(int a1);
    char pad_04[0x154 - 0x04];
    TShape* shape_154;
    char pad_158[0x15c - 0x158];
    TShape* shape_15c;
    char pad_160[0x164 - 0x160];
    TShape* shape_164;
    char pad_168[0x1dc - 0x168];
    int count_1dc;
    S5B0910** items_1e0;
    int count_1e4;
    S5B08C0** items_1e8;
    void* a_1ec[10];
    void* value_214[10];
    void* c_23c[8];
    void* d_25c[8];
    ~C_vt62C064_5AD430();
    void Destroy_4A2120(void* slot);
};
#endif

// 0x5AD5E0 — set up the timeline (achievements chart) panel: panel base setup
// (0x4A0460), fill colour/border (a14..a17; a16 also selects frame mode 1),
// palette indices for black/white/grey (+0x140..+0x142; the first two then
// reset to 0/0xFF), the four font records a7..a10 (3 dwords each), text
// colours, the background (a11) and marker (a12) shapes; then the two 10-entry
// legend text rows (+0x1EC/+0x214, " ") and the two 8-entry player text rows
// (+0x23C/+0x25C, empty), the seven legend captions (string ids 0x2C58..
// 0x2C63; the last two columns get " ") and their positions: seven columns of
// (width - 27) / 7 from x 31, rows at height - 32 and height - 20.
#ifndef MATCHED_NATIVE
#include "ui/C_pnl_txt.hpp"
extern "C" __declspec(dllimport) unsigned int __stdcall GetNearestPaletteIndex(void* pal, unsigned long color);
#include "globals.hpp"
extern int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);     // sprintf
// Slot +0xF4 (0x5B0A90) is the screen's own first virtual.
class Scr5AD5E0 : public TPanel {
public:
    virtual int MakeText_F4(TRIBE_Panel_Timeline* parent, TTextPanel** out, int a3, int x, int y, int w, int h,
                            int font, int a9, int a10, int a11);
};
#endif

extern int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);     // sprintf

// Family 0x5AE440/70/A0/D0: four setters writing three consecutive dwords in the
// block at +0x100 (+0x10c, +0x118, +0x124), each then calling virtual slot 0x20
// with 1.

#include "sim/S5AGetBulk.hpp"

// 0x5AE710 — slot +0x30 draw: base draw, clear the redraw state; when
// drawable, pre-draw, the six graph/legend passes, post-draw.
#include "ui/C_vt621F6C.hpp"
#include "vtable.h"

// 0x5AE770 — draw the graph axes: five filled bars (colours +0x140/+0x141)
// around the graph area (+0x19C wide, +0x1A0 high) offset from the panel
// origin, then the three axis labels (strings 0x2C57/0x2C56/0x2C64) with the
// legend font (+0x100) and text colour (+0x144) through GDI on the surface DC.
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long c);
class T5AE770View {
public:
    int GetX_47DA00();   // +0x0C x
    PTRINT GetCurrentPanel_49F620();   // +0x10 y
};
#endif

// 0x5AEC30 — draw the seven legend key icons of the marker shape (+0x15C,
// frames 0,1,2,7,8,3,9) in a row along the bottom edge: x from +0x0C + 17 in
// (width - 27) / 7 steps, y = height + top - 26. Missing shape/frames: no-op.
class T5AEC30View {
public:
    int GetX_47DA00();   // +0x0C
    int Get_5C07A0();   // +0x14
    int Get_5C05A0();   // +0x18
    PTRINT GetCurrentPanel_49F620();   // +0x10
};

// 0x5AED70 — palette index for player's graph colour (which 1 = edge, else
// fill); white when the player is out of range or missing.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_vt622368.hpp"   // folded: T5AED70Player, T5AEE00Player, T5AF540Player, T5B0530Player
#include "game/C_vt61E15C.hpp"
#endif

// 0x5AEE00 — fill the column records: walk the history (+0x1B0 entries) and
// lay out one column per entry (0x5AF080 then 0x5AF320 at the running x),
// x advancing by the +0x1A4 scale with its fraction carried; while skipping
// (+0x1D0 > 0), up to +0x1D0 entries with no player event (0x5398D0) are
// dropped, one every +0x1D4 columns (fraction carried). Column groups of
// +0x1A8 (steps / 12, at least 1) start a new label; then build the legend
// markers (0x5AF540).
#ifndef MATCHED_NATIVE
#include "sim/S538660.hpp"
#include "ui/C_vt622368.hpp"   // folded: T5AED70Player, T5AEE00Player, T5AF540Player, T5B0530Player
static inline RGE_Game_World* T5AEE00W() { return g_game_6645c4->world_41C; }
struct T5AEE00Groups { char pad_00[0x1a8]; int groups_1a8; };   // +0x1A8 columns per label group (header pad)
#endif

// 0x5AF080 — fill history entry `entry` into column `col`: sum every player's
// two resource values (0x5397A0) as the column total (new maximum -> +0x1B4/
// +0x1B8), then per player row store entry/col/total/value/parts/row into the
// column record and copy the player's site events of this entry (0x539910 /
// 0x539890; kinds 11/12 only at f14 == 1.0) into it (0x5B09E0). With `first`
// set, a kind-3 total event goes to record [entry]. Note: the event copy
// writes +0x14 twice (f10, then f14) and never +0x18 (original bug).
#ifndef MATCHED_NATIVE
class T5AF080Ev {
public:
    unsigned char key_00;
    char pad_01[3];
    int f04;
    int f08;
    int f0c;
    float f10;
    float f14;
    float f18;
    T5AF080Ev();                   // 0x5B0800
    ~T5AF080Ev();                  // 0x4378C0 (folded empty dtor)
};
static inline RGE_Game_World* T5AF080W() { return g_game_6645c4->world_41C; }
#endif

// 0x5AF540 — turn the column records' pending event lists into legend
// markers: count the non-null events of every (column, player row) record,
// allocate +0x1E8 for them, then per event new a 0xB0 marker (0x5B0870) with
// the event time, the record's bar rect, the player colour byte (+0x155) and
// row, move the event into it, build its labels (0x5AF760) and append it.
#ifndef MATCHED_NATIVE
class T5AF540Marker {
public:
    S5B0800* rec_00;
    int f04;
    int x_08;
    int y_0c;
    int len_10;
    unsigned char color_14;
    unsigned char player_15;
    char pad_16[2];
    int value_18;
    char pad_1c[0xb0 - 0x1c];
    T5AF540Marker();               // 0x5B0870
};
#include "ui/C_vt622368.hpp"   // folded: T5AED70Player, T5AEE00Player, T5AF540Player, T5B0530Player
#endif

#ifndef MATCHED_NATIVE
// 0x5AF760 — build a legend marker's two label lines by event kind: kinds
// 0..2 load string 0x106A..0x106C into line 1, kind 3 prints the value (+0x18)
// and the event time (world +0x26C * +0x04, as h:mm) into lines 1/2 with
// their lengths; then the icon flag from 0x5AF950, cleared for kinds 6/7/12.
struct T5AF760Marker {
    S5B0800* rec_00;
    int time_04;
    char pad_08[0x18 - 0x08];
    int value_18;
    char pad_1c[0x3c - 0x1c];
    int len_3c;
    char text_40[0x34];
    int len_74;
    char text_78[0x34];
    int icon_ac;
};
class T5AF950View {
public:
    int M_5AF950(S5B0870* m);
};

#endif

// 0x5AF950 — place a legend marker's icon and label: the icon frame by event
// kind (as 0x5B0220) must exist in the marker shape (+0x15C; 16x16 without
// one) and fit the bar (+0x10) and the graph x range, else no icon (returns
// 0). The icon is centred on the bar at x; the label goes right of x (kinds
// 0/2: clamped to the graph, below the bar; kind 1: at the top; kind 9: two
// characters under the icon).
#ifndef MATCHED_NATIVE
struct T5AF950Marker {
    S5B0800* rec_00;
    int f04;
    int x_08;
    int y_0c;
    int len_10;
    char pad_14[0x24 - 0x14];
    int icon_x_24;
    int icon_y_28;
    int text_x_2c;
    int text_y_30;
    char pad_34[0x3c - 0x34];
    int len_3c;
    char text_40[0x34];
};
struct T5AF950Fields { char pad_00[0x110]; int cw_110; int lh_114; };
#endif

// 0x5AFE40 — draw the timeline: for every column pixel of every history
// column, stack each player's band (fill + edge colour); when the column is
// wider than one step the band heights are interpolated (0x5AFDB0) and the
// rounding error is carried down the stack.
// WIP: 89 instructions differ (was 103; permute: moved bc and x declarations earlier; rejected candidate that moved acc += h - hi after the rounding check and e computation, changing rounding timing). Left: register allocation/scheduling differences.
// WIP: 87 instructions differ (was 89; permute: swapped acc += h - hi before bc read, independent local update/field read; kept prior bc/x decl moves). Left: register/scheduling differences.
// 2026-12-21 (wave 5, 87 -> 74): the two Lerp calls read rb's +0x20 record +8 through an inline
// accessor, and the first also ra's (accessor sweep + 12-combination cross product); the e Lerp's ra
// record through Rec_5AFE40 (greedy accessor search): 74 -> 72. Left: frame
// slot numbering (start/w/acc and friends one slot off) and the rb/y register story above.
// 2026-12-21 (wave 6, 72 -> 30): bc read right before the e Lerp, after `int ea = ..` (the e Lerp's
// arguments as locals in left-to-right order) and the first Lerp's ra height as an `int ha` local
// (declmove.py: each declaration moved through its block; argloc.py). Left: frame slot numbering of
// p/k/hi and friends, the else arm's Lerp argument loads (ha/hb locals or plain chains: 39..49).
// Then (30 -> 15) one function-scope `int hi` for the two arms' block-scoped `int hi` (scopehoist.py).
// Left: the `y + hi` lea operand order (any `hi + y` site subset: 15), the else arm's Lerp argument
// loads, its lim load order.
static inline PTRINT RecF8_5AFE40(S5B0910* r) { return r->rec_20->field_8; }
static inline S5B08F0* Rec_5AFE40(S5B0910* r) { return r->rec_20; }

// 0x5B0220 — draw the special-event markers: per event kind a marker line
// and an icon frame (shape +0x15C), then the two-line labels of kind-3
// events (Win32 GDI on the locked surface DC, font +0x10C).
#ifndef MATCHED_NATIVE
#include "ui/T51E7F0Entry.hpp"
#endif

// 0x5B0530 — (re)build the graph: free the per-player column records and the
// legend markers, lay out the graph area from the panel rect, find the longest
// player history (player +0x1674 count), derive the column scale, allocate
// (players - 1) * columns 0x5B0910 records, then fill them (0x5AEE00) and
// place the name texts (0x5B0C30).
#ifndef MATCHED_NATIVE
#include "sim/S538660.hpp"
#include "ui/C_vt622368.hpp"   // folded: T5AED70Player, T5AEE00Player, T5AF540Player, T5B0530Player
#endif

// 0x5B08C0..0x5B09E0 — the 0x5B0910 container (two -1 key pairs, a 0x14
// S5B08F0 at +0x20 and a growable S5B0800* list +0x24 cap / +0x28 count /
// +0x2C items) and the holder slot that owns one. Allocation goes through
// operator new (0x5F8F60) + the record init methods (no EH frame).
class S4378C0 { public: void D_4378C0(); };       // folded empty destructor

// Guest-only bodies (folded 0x4378C0 dtor, guest heap).

// 0x5B0A90 — slot +0xF4: create a text panel at the unscaled rect with the
// font slot `font` (10 when negative) for all four states, the a9/a10
// alignment, a11, and the +0x134..+0x13C colours.
#ifndef MATCHED_NATIVE
#include "ui/C_pnl_txt.hpp"
#include "ui/C_vt622368.hpp"

#endif

#ifdef MATCHED_NATIVE
// Native stub for the marker label body 0x5AF760 (guest-only: world/string helpers).
int TRIBE_Panel_Timeline::MarkerLabels_5AF760(S5B0870* m) { (void)m; return 0; }
#endif


MATCH_FUNC(0x5AD270)
C_vt62C064_5AD270::C_vt62C064_5AD270()
{
    font_100 = 0;
    line_h_104 = 0;
    c_108 = 0;
    font_10c = 0;
    h_110 = 0;
    c_114 = 0;
    font_118 = 0;
    h_11c = 0;
    c_120 = 0;
    font_124 = 0;
    h_128 = 0;
    c_12c = 0;
    f130 = 2;
    color_134 = 0xffffff;
    color_138 = 0;
    color_13c = 0;
    text_color_144 = 0xffffff;
    f148 = 0;
    f14c = 0xffffff;
    enabled_1c0 = 1;
    mode_1c4 = 1;
    f150 = 0;
    shape_154 = 0;
    f158 = 0;
    h_15a = 0;
    shape_15c = 0;
    f160 = 0;
    h_162 = 0;
    shape_164 = 0;
    f168 = 0;
    f16a = 0;
    fillColor_16c = 0;
    f170 = 0xff;
    f174 = 0;
    frameColor_178 = 0;
    frameMode_180 = 0;
    bevel_184 = 0;
    bevel_185 = 0;
    bevel_186 = 0;
    bevel_187 = 0;
    bevel_188 = 0;
    bevel_189 = 0;
    cols_1d8 = 0;
    count_1dc = 0;
    items_1e0 = 0;
    count_1e4 = 0;
    items_1e8 = 0;
    SET_VTABLE(this, 62C064);
    handle_mouse_80 = 0;
    groups_1a8 = 0xc;
    f1bc = 0;
    for (int i = 0; i < 10; i++) {
        a_1ec[i] = 0;
        value_214[i] = 0;
    }
    for (int j = 0; j < 8; j++) {
        c_23c[j] = 0;
        d_25c[j] = 0;
    }
    f160 = 0x10;
    h_162 = 0x10;
}

MATCH_FUNC(0x5AD410)
TRIBE_Panel_Timeline* TRIBE_Panel_Timeline::D_5AD410(int flags)
{
    ((Td5ad430*)this)->Other_5ad430();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5AD430)
C_vt62C064_5AD430::~C_vt62C064_5AD430()
{
    int i;
    for (i = 0; i < count_1dc; i++) {
        S5B0910* r = items_1e0[i];
        if (r != 0) {
            r->Free_5B0970();
            free_5F90B0(r);
        }
        items_1e0[i] = 0;
    }
    if (items_1e0 != 0) {
        delete items_1e0;
        items_1e0 = 0;
    }
    for (i = 0; i < count_1e4; i++) {
        S5B08C0* m = items_1e8[i];
        if (m != 0) {
            m->Free_5B08C0();
            free_5F90B0(m);
        }
        items_1e8[i] = 0;
    }
    if (items_1e8 != 0) {
        delete items_1e8;
        items_1e8 = 0;
    }
    if (shape_154 != 0) {
        delete shape_154;
        shape_154 = 0;
    }
    if (shape_15c != 0) {
        delete shape_15c;
        shape_15c = 0;
    }
    if (shape_164 != 0) {
        delete shape_164;
        shape_164 = 0;
    }
    for (i = 0; i < 10; i++) {
        Destroy_4A2120(&a_1ec[i]);
        Destroy_4A2120(&value_214[i]);
    }
    for (i = 0; i < 8; i++) {
        Destroy_4A2120(&c_23c[i]);
        Destroy_4A2120(&d_25c[i]);
    }
}
#endif

MATCH_FUNC(0x5AD5E0)
int TRIBE_Panel_Timeline::Setup_5AD5E0(void* area, void* parent, int a3, int a4, int a5, int a6,
                             void* c7, void* c8, void* c9, void* c10, PTRINT z11, PTRINT z12,
                             int z13, int z14, int z15, int z16, int z17)   // z15 later holds the row y (its dead home)
{
#ifndef MATCHED_NATIVE
    Setup_4A0460((PTRINT)area, (PTRINT)parent, a3, a4, a5, a6, 0);
    fillColor_16c = z14;
    field_170 = (unsigned char)z15;
    field_174 = z16;
    frameColor_178 = (unsigned char)z17;
    if (z16)
        frameMode_180 = 1;
    line_140 = GetNearestPaletteIndex(*(void**)(((PTRINT)render_area_20->DrawSystem_0) + 8), 0);
    line_141 = GetNearestPaletteIndex(*(void**)(((PTRINT)render_area_20->DrawSystem_0) + 8), 0xffffff);
    line_142 = GetNearestPaletteIndex(*(void**)(((PTRINT)render_area_20->DrawSystem_0) + 8), 0x646464);
    line_140 = 0;
    line_141 = 0xff;
    SetFont1_5AE440((void*)((int*)c7)[0], ((int*)c7)[1], ((int*)c7)[2]);
    SetFont2_5AE470((void*)((int*)c8)[0], ((int*)c8)[1], ((int*)c8)[2]);
    SetFont3_5AE4A0((void*)((int*)c9)[0], ((int*)c9)[1], ((int*)c9)[2]);
    SetFont4_5AE4D0((void*)((int*)c10)[0], ((int*)c10)[1], ((int*)c10)[2]);
    SetTextColor_48A840(0xffffff);
    SetField148_48A850(0);
    SetInt_5AED50(0);
    SetInt_5AED60(0xffffff);
    SetShape_5ADE70((char*)z11);
    SetMarkerShape_5AE130((char*)z12);
    Set_5AE500(1, line_142);
    int i;
    for (i = 0; i < 10; i++) {
        ((Scr5AD5E0*)this)->MakeText_F4(this, &label_1ec[i], 0, 0, 0, 0, 0, 0xd, 0, 0, 0);
        label_1ec[i]->SetTextLines_FC(" ", 0);
        label_1ec[i]->SetTextColors_4BBA80(color_134, color_138);
        label_1ec[i]->SetActive_14(1);
        ((Scr5AD5E0*)this)->MakeText_F4(this, &value_214[i], 0, 0, 0, 0, 0, 0xd, 0, 0, 0);
        value_214[i]->SetTextLines_FC(" ", 0);
        value_214[i]->SetTextColors_4BBA80(color_134, color_138);
        value_214[i]->SetActive_14(1);
    }
    for (i = 0; i < 8; i++) {
        ((Scr5AD5E0*)this)->MakeText_F4(this, &civ_23c[i], 0, 0, 0, 0, 0, 0xd, 0, 0, 0);
        civ_23c[i]->SetTextLines_FC(g_str_empty_662BE0, 0);
        civ_23c[i]->SetTextColors_4BBA80(color_138, color_134);
        civ_23c[i]->SetActive_14(0);
        ((Scr5AD5E0*)this)->MakeText_F4(this, &name_25c[i], 0, 0, 0, 0, 0, 0xd, 0, 0, 0);
        name_25c[i]->SetTextLines_FC(g_str_empty_662BE0, 0);
        name_25c[i]->SetTextColors_4BBA80(color_138, color_134);
        name_25c[i]->SetActive_14(0);
    }
    int w = (GetWidth_5C07A0() - 27) / 7;
    z15 = GetHeight_5C05A0() - 28;
    char text[0x34];
    char buf[0x34];
    if (Hook_4A2140(0x2c60, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        label_1ec[0]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c63, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        value_214[0]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c61, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        label_1ec[1]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c63, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        value_214[1]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c62, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        label_1ec[2]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c63, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        value_214[2]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c58, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        label_1ec[3]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c5b, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        value_214[3]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c58, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        label_1ec[4]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c5c, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        value_214[4]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c59, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        label_1ec[5]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c5d, text, 0x32) == 1) {
        sub_5FCE14(buf, "%s", text);
        value_214[5]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c5a, text, 0x32) == 1) {
        sub_5FCE14(buf, " ");
        label_1ec[6]->SetTextLines_FC(buf, 0);
    }
    if (Hook_4A2140(0x2c5e, text, 0x32) == 1) {
        sub_5FCE14(buf, " ");
        value_214[6]->SetTextLines_FC(buf, 0);
    }
    label_1ec[0]->SetFixedPos_1C(31, z15 - 4, w - 16, 16);
    value_214[0]->SetFixedPos_1C(31, z15 + 8, w - 16, 16);
    label_1ec[1]->SetFixedPos_1C(w + 31, z15 - 4, w - 16, 16);
    value_214[1]->SetFixedPos_1C(w + 31, z15 + 8, w - 16, 16);
    label_1ec[2]->SetFixedPos_1C(w * 2 + 31, z15 - 4, w - 16, 16);
    value_214[2]->SetFixedPos_1C(w * 2 + 31, z15 + 8, w - 16, 16);
    label_1ec[3]->SetFixedPos_1C(w * 3 + 31, z15 - 4, w - 16, 16);
    value_214[3]->SetFixedPos_1C(w * 3 + 31, z15 + 8, w - 16, 16);
    label_1ec[4]->SetFixedPos_1C(w * 4 + 31, z15 - 4, w - 16, 16);
    value_214[4]->SetFixedPos_1C(w * 4 + 31, z15 + 8, w - 16, 16);
    label_1ec[5]->SetFixedPos_1C(w * 5 + 31, z15 - 4, w - 16, 16);
    value_214[5]->SetFixedPos_1C(w * 5 + 31, z15 + 8, w - 16, 16);
    label_1ec[6]->SetFixedPos_1C(w * 6 + 31, z15 - 4, w - 16, 16);
    value_214[6]->SetFixedPos_1C(w * 6 + 31, z15 + 8, w - 16, 16);
    return 1;
#else
    return 0;
#endif
}

MATCH_FUNC(0x5ADE20)
void TRIBE_Panel_Timeline::Set_5ADE20(int a, unsigned char b, unsigned char c,
                          unsigned char d, unsigned char e, unsigned char f,
                          unsigned char g)
{
    this->frameMode_180 = a;
    this->bevel_184 = b;
    this->bevel_185 = c;
    this->bevel_186 = d;
    this->bevel_187 = e;
    this->bevel_188 = f;
    this->bevel_189 = g;
}

// 0x5ADE70 — load/replace the background shape: release the +0x154 entry,
// zero its width/height (+0x158/+0x15A), then, when `name` is non-empty,
// allocate a new TShape(name, -1), get its frame corners through
// 0x51EB90 and store the +1 sizes; false when the name is empty.
MATCH_FUNC(0x5ADE70)
int TRIBE_Panel_Timeline::SetShape_5ADE70(char* name)
{
    TShape* old = shape_154;
    if (old != 0) {
        old->~TShape();
        free_5F90B0(old);
        shape_154 = 0;
        w_158 = 0;
        h_15a = 0;
    }
    if (name == 0 || *name == 0)
        return 0;
    shape_154 = new TShape(name, -1);
    int y0, y1, x0, x1;
    shape_154->FrameRect_51EB90(&x0, &y0, &x1, &y1, 0);
    w_158 = (unsigned short)(x1 - x0 + 1);
    h_15a = (unsigned short)(y1 - y0 + 1);
    return 1;
}

// 0x5ADF80 — load/replace the background shape with a name transform: same
// release as 0x5ADE70 but on the +0x154 entry (zero +0x158/+0x15A), then when
// `name` holds a suffix marker it sprintf's a buffer (two formats for
// dotted/plain names) and allocates TShape(buf, a2); a plain or missing
// name allocates the default string with a2 (no allocation at a2 == -1). The
// new entry is dropped when valid_14 is 0; then it reads the frame corners
// (0x51EB90) into +0x158/+0x15A. No marker draw loop here.
MATCH_FUNC(0x5ADF80)
int TRIBE_Panel_Timeline::SetBackgroundShape_5ADF80(char* name, int a2)
{
    int y0, y1, x0, x1;
    TShape* old = shape_154;
    if (old != 0) {
        old->~TShape();
        free_5F90B0(old);
        shape_154 = 0;
        w_158 = 0;
        h_15a = 0;
    }
    if (name != 0 && *name != 0 && strcmpi_5FF460(name, ".") != 0) {
        char buf[0x104];
        if (strchr_5FEE50(name, '.') == 0)
            sub_5FCE14(buf, "%s", name);
        else
            sub_5FCE14(buf, "%s.%s", name);
        shape_154 = new TShape(buf, a2);
    } else if (a2 != -1) {
        shape_154 = new TShape("", a2);
    }
    if (shape_154 != 0 && shape_154->valid_14 == 0) {
        delete shape_154;
        shape_154 = 0;
    }
    if (shape_154 != 0) {
        shape_154->FrameRect_51EB90(&x0, &y0, &x1, &y1, 0);
        w_158 = (unsigned short)(x1 - x0 + 1);
        h_15a = (unsigned short)(y1 - y0 + 1);
        return 1;
    }
    return 0;
}

// 0x5AE130 — load/replace the marker icon shape: release the cached +0x15C
// entry (zero +0x160/+0x162), then, when `name` is non-empty, allocate a new
// TShape(name, -1), read its frame corners through 0x51EB90 and store
// the +1 sizes; then draw every legend marker (0x5AF760). Empty name returns 0.
MATCH_FUNC(0x5AE130)
int TRIBE_Panel_Timeline::SetMarkerShape_5AE130(char* name)
{
    TShape* old = shape_15c;
    if (old != 0) {
        old->~TShape();
        free_5F90B0(old);
        shape_15c = 0;
        w_160 = 0;
        h_162 = 0;
    }
    if (name == 0 || *name == 0)
        return 0;
    shape_15c = new TShape(name, -1);
    int y0, y1, x0, x1;
    shape_15c->FrameRect_51EB90(&x0, &y0, &x1, &y1, 0);
    w_160 = (unsigned short)(x1 - x0 + 1);
    h_162 = (unsigned short)(y1 - y0 + 1);
    for (int i = 0; i < count_1e4; i++) {
        S5B0870* m = items_1e8[i];
        if (m != 0)
            MarkerLabels_5AF760(m);
    }
    return 1;
}

// 0x5AE260 — load the marker shape with a name transform: same release as
// 0x5AE130 but on the +0x15C entry, then when `name` holds a suffix marker it
// sprintf's a buffer (two formats for dotted/plain names) and allocates
// TShape(buf, a2); a plain or missing name allocates the default string
// with a2 (no allocation at a2 == -1). The new entry is dropped when valid_14
// is 0; then it reads the frame corners (0x51EB90) into +0x160/+0x162 and draws
// every legend marker (0x5AF760).
MATCH_FUNC(0x5AE260)
int TRIBE_Panel_Timeline::SetMarkerShapeX_5AE260(char* name, int a2)
{
    int y0, y1, x0, x1;
    TShape* old = shape_15c;
    if (old != 0) {
        old->~TShape();
        free_5F90B0(old);
        shape_15c = 0;
        w_160 = 0;
        h_162 = 0;
    }
    if (name != 0 && *name != 0 && strcmpi_5FF460(name, ".") != 0) {
        char buf[0x104];
        if (strchr_5FEE50(name, '.') == 0)
            sub_5FCE14(buf, "%s", name);
        else
            sub_5FCE14(buf, "%s.%s", name);
        shape_15c = new TShape(buf, a2);
    } else if (a2 != -1) {
        shape_15c = new TShape("", a2);
    }
    if (shape_15c != 0 && shape_15c->valid_14 == 0) {
        delete shape_15c;
        shape_15c = 0;
    }
    if (shape_15c != 0) {
        shape_15c->FrameRect_51EB90(&x0, &y0, &x1, &y1, 0);
        w_160 = (unsigned short)(x1 - x0 + 1);
        h_162 = (unsigned short)(y1 - y0 + 1);
        for (int i = 0; i < count_1e4; i++) {
            S5B0870* m = items_1e8[i];
            if (m != 0)
                MarkerLabels_5AF760(m);
        }
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x5AE440)
void TRIBE_Panel_Timeline::SetFont1_5AE440(void* a, int b, int c)
{
    font_100 = a;
    line_h_104 = b;
    c_108 = c;
    SetRedraw_20(1);
}

MATCH_FUNC(0x5AE470)
void TRIBE_Panel_Timeline::SetFont2_5AE470(void* a, int b, int c)
{
    font_10c = a;
    h_110 = b;
    c_114 = c;
    SetRedraw_20(1);
}

MATCH_FUNC(0x5AE4A0)
void TRIBE_Panel_Timeline::SetFont3_5AE4A0(void* a, int b, int c)
{
    font_118 = a;
    h_11c = b;
    c_120 = c;
    SetRedraw_20(1);
}

MATCH_FUNC(0x5AE4D0)
void TRIBE_Panel_Timeline::SetFont4_5AE4D0(void* a, int b, int c)
{
    font_124 = a;
    h_128 = b;
    c_12c = c;
    SetRedraw_20(1);
}

MATCH_FUNC(0x5AE500)
void TRIBE_Panel_Timeline::Set_5AE500(int a, unsigned char b)
{
    fillColor_16c = a;
    field_170 = b;
}

// 0x5AE520 — draw the background frame by +0x180 mode: 1 = FrameRect with
// +0x178, 2 = Bevel2(189,184), 3 = Bevel3(189,188,185,184), 4 = Bevel6
// (189..184), 5 = Bevel2(184,189), 6 = Bevel3(184,185,188,189), 7 = Bevel6
// (184..189); any other mode just unlocks. The whole rect is +0x0C/+0x10/
// +0x14/+0x18. Mode 0 and a failed lock return directly.
MATCH_FUNC(0x5AE520)
void TRIBE_Panel_Timeline::DrawBorder_5AE520()
{
    TPanel* b = this;
    if (frameMode_180 == 0)
        return;
    if (!b->render_area_20->Lock_45FD90("tpnl_tml::new_draw_frame", 1))
        return;
    switch (frameMode_180) {
    case 1:
        b->render_area_20->FrameRect_461130(b->x_0c, b->y_10, b->x_0c + b->width_14 - 1, b->y_10 + b->height_18 - 1, frameColor_178);
        b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 2:
        b->render_area_20->Bevel2_461590(b->x_0c, b->y_10, b->x_0c + b->width_14 - 1, b->y_10 + b->height_18 - 1, bevel_189, bevel_184);
        b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 3:
        b->render_area_20->Bevel4_461640(b->x_0c, b->y_10, b->x_0c + b->width_14 - 1, b->y_10 + b->height_18 - 1, bevel_189, bevel_188, bevel_185, bevel_184);
        b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 4:
        b->render_area_20->Bevel6_461760(b->x_0c, b->y_10, b->x_0c + b->width_14 - 1, b->y_10 + b->height_18 - 1, bevel_189, bevel_188, bevel_187,
                                   bevel_186, bevel_185, bevel_184);
        b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 5:
        b->render_area_20->Bevel2_461590(b->x_0c, b->y_10, b->x_0c + b->width_14 - 1, b->y_10 + b->height_18 - 1, bevel_184, bevel_189);
        b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 6:
        b->render_area_20->Bevel4_461640(b->x_0c, b->y_10, b->x_0c + b->width_14 - 1, b->y_10 + b->height_18 - 1, bevel_184, bevel_185, bevel_188, bevel_189);
        b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    case 7:
        b->render_area_20->Bevel6_461760(b->x_0c, b->y_10, b->x_0c + b->width_14 - 1, b->y_10 + b->height_18 - 1, bevel_184, bevel_185, bevel_186,
                                   bevel_187, bevel_188, bevel_189);
        b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    default:
        b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_frame");
        return;
    }
}

MATCH_FUNC(0x5AE710)
void TRIBE_Panel_Timeline::Draw_5AE710()
{
    TPanel* b = this;
    b->Draw_4A0A50();
    b->need_redraw_38 = 0;
    if (!b->render_area_20 || !b->visible_70 || !b->active_6c)
        return;
    b->BeginDraw_28(0);
    DrawBackground_5AEAA0();
    DrawBorder_5AE520();
    DrawAxis_5AE770();
    DrawTimeline_5AFE40();
    DrawSpecialEvent_5B0220();
    M_5AEC30();
    b->EndDraw_2C();
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5AE770)
void TRIBE_Panel_Timeline::DrawAxis_5AE770()
{
    TPanel* b = this;
    T5AE770View* v = (T5AE770View*)this;
    TRIBE_Panel_Timeline* f = this;
    char buf[100];
    if (b->render_area_20->Lock_45FD90("tpnl_tml::draw_axis", 1)) {
        b->render_area_20->FillRect_461490(v->GetX_47DA00() + 0x23, v->GetCurrentPanel_49F620() + 0x19,
                                     v->GetX_47DA00() + width_19c + 0x22, v->GetCurrentPanel_49F620() + 0x19, line_140);
        b->render_area_20->FillRect_461490(v->GetX_47DA00() + width_19c + 0x22, v->GetCurrentPanel_49F620() + 0x19,
                                     v->GetX_47DA00() + width_19c + 0x22, v->GetCurrentPanel_49F620() + height_1a0 + 0x19, line_140);
        b->render_area_20->FillRect_461490(v->GetX_47DA00() + 0x23, v->GetCurrentPanel_49F620() + height_1a0 + 0x15,
                                     v->GetX_47DA00() + width_19c + 0x22, v->GetCurrentPanel_49F620() + height_1a0 + 0x19, f->line_141);
        b->render_area_20->FillRect_461490(v->GetX_47DA00() + 0x23, v->GetCurrentPanel_49F620() + 0x19,
                                     v->GetX_47DA00() + 0x27, v->GetCurrentPanel_49F620() + height_1a0 + 0x19, f->line_141);
        b->render_area_20->FillRect_461490(v->GetX_47DA00() + 0xa, v->GetCurrentPanel_49F620() + 0x19,
                                     v->GetX_47DA00() + 0x23, v->GetCurrentPanel_49F620() + 0x1a, f->line_141);
        b->render_area_20->Unlock_45FE10("tpnl_tml::draw_axis");
    }
    if (b->render_area_20->GetDC_45FE50("tpnl_tml::draw_axis")) {
        SetBkMode(b->render_area_20->DC_38, 1);
        void* old = SelectObject(b->render_area_20->DC_38, f->font_100);
        if (Hook_4A2140(0x2c57, buf, 100)) {
            int x = v->GetX_47DA00() + 8;
            PTRINT y = v->GetCurrentPanel_49F620() + height_1a0 + 0x1d;
            SetTextColor(b->render_area_20->DC_38, text_color_144);
            TextOutA(b->render_area_20->DC_38, x, y, buf, strlen(buf));
        }
        if (Hook_4A2140(0x2c56, buf, 100)) {
            int x = v->GetX_47DA00() + 8;
            PTRINT y = v->GetCurrentPanel_49F620() + height_1a0 + 0x2c;
            SetTextColor(b->render_area_20->DC_38, text_color_144);
            TextOutA(b->render_area_20->DC_38, x, y, buf, strlen(buf));
        }
        if (Hook_4A2140(0x2c64, buf, 100)) {
            int x = v->GetX_47DA00() + 0xa;
            PTRINT y = v->GetCurrentPanel_49F620() + 6;
            SetTextColor(b->render_area_20->DC_38, text_color_144);
            TextOutA(b->render_area_20->DC_38, x, y, buf, strlen(buf));
        }
        SelectObject(b->render_area_20->DC_38, old);
        b->render_area_20->ReleaseDC_45FEA0("tpnl_tml::draw_axis");
    }
}
#endif

// 0x5AEAA0 — paint the graph background: the +0x154 shape tiles the rect in
// ceil(width/w) x ceil(height/h) cells through 0x51EFF0; the +0x16C fill colour
// paints the whole rect; otherwise the parent panel (+0x40) draws its own
// background rect. A failed draw-area lock returns immediately.
// The cell loops are plain `short` for loops against the (short) counts: VC6 makes the
// row/col counters and the left/n countdowns itself (int counters: 50; the hand-written
// countdown do-whiles let VC6 thread the rows=1 arm past the guard).
MATCH_FUNC(0x5AEAA0)
void TRIBE_Panel_Timeline::DrawBackground_5AEAA0()
{
    TPanel* b = this;
    if (shape_154 != 0) {
        if (!b->render_area_20->Lock_45FD90("tpnl_tml::new_draw_background_shape", 1))
            return;
        int cols;
        if ((short)w_158 >= b->width_14)
            cols = 1;
        else {
            cols = b->width_14 / (short)w_158;
            if ((short)cols * (short)w_158 < b->width_14)
                cols++;
        }
        int rows;
        if ((short)h_15a < b->height_18) {
            rows = b->height_18 / (short)h_15a;
            if ((short)rows * (short)h_15a < b->height_18)
                rows++;
        } else
            rows = 1;
        for (short row = 0; row < (short)rows; row++) {
            for (short col = 0; col < (short)cols; col++) {
                shape_154->Draw_51EFF0(b->render_area_20,
                                       b->x_0c + col * (short)w_158,
                                       b->y_10 + row * (short)h_15a, 0, 0);
            }
        }
        b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_background_shape");
        return;
    }
    if (fillColor_16c != 0) {
        if (!b->render_area_20->Lock_45FD90("tpnl_tml::new_draw_background_fill", 1))
            return;
        b->render_area_20->FillRect_461490(b->x_0c, b->y_10,
                                     b->x_0c + b->width_14 - 1,
                                     b->y_10 + b->height_18 - 1, field_170);
        b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_background_fill");
        return;
    }
    if (parent_40 != 0) {
        if (frameMode_180 >= 2 && frameMode_180 <= 7) {
            parent_40->DrawBackground_3C(&clip_rect_24[0]);
        } else if (parent_40->just_drawn_84 == 0) {
            parent_40->DrawBackground_34(&clip_rect_24[0]);
        }
    }
}

MATCH_FUNC(0x5AEC30)
void TRIBE_Panel_Timeline::M_5AEC30()
{
    TPanel* b = this;
    T5AEC30View* v = (T5AEC30View*)this;
    if (shape_15c == 0 || shape_15c->count_18 == 0)
        return;
    int x = v->GetX_47DA00() + 17;
    int step = (v->Get_5C07A0() - 27) / 7;
    PTRINT y = v->Get_5C05A0() + v->GetCurrentPanel_49F620() - 26;
    shape_15c->Draw_51EFF0(b->render_area_20, x, y, 0, 0);
    shape_15c->Draw_51EFF0(b->render_area_20, x + step, y, 1, 0);
    shape_15c->Draw_51EFF0(b->render_area_20, x + step * 2, y, 2, 0);
    shape_15c->Draw_51EFF0(b->render_area_20, x + step * 2 + step, y, 7, 0);
    shape_15c->Draw_51EFF0(b->render_area_20, x + step * 4, y, 8, 0);
    shape_15c->Draw_51EFF0(b->render_area_20, x + step * 4 + step, y, 3, 0);
    shape_15c->Draw_51EFF0(b->render_area_20, x + step * 3 * 2, y, 9, 0);
}

MATCH_FUNC(0x5AED50)
void TRIBE_Panel_Timeline::SetInt_5AED50(int v)
{
    this->field_14c = v;
}

MATCH_FUNC(0x5AED60)
void TRIBE_Panel_Timeline::SetInt_5AED60(int v)
{
    this->field_150 = v;
}

MATCH_FUNC(0x5AED70)
unsigned int TRIBE_Panel_Timeline::PalColor_5AED70(int player, int which, int a3)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    TPanel* b = this;
    int fill;
    int edge;
    unsigned int r = GetNearestPaletteIndex(*(void**)(((PTRINT)b->render_area_20->DrawSystem_0) + 8), 0xffffff);
    if (player >= 0 && player <= lastPlayer_1c8) {
        RGE_Player* p = g_game_6645c4->world_41C->players_4c[player];
        if (p) {
            Colors_5B0DB0(p->color_table_158->type_04, &fill, &edge);
            int c;
            switch (which) {
            case 0:
                c = fill;
                break;
            case 1:
                c = edge;
                break;
            default:
                c = fill;
                break;
            }
            r = GetNearestPaletteIndex(*(void**)(((PTRINT)b->render_area_20->DrawSystem_0) + 8), c);
        }
    }
    return r;
#endif
}

#ifndef MATCHED_NATIVE
// 2026-12-21 (wave 6): MATCH. No wait0 local (`wait = si - 1` written at both sites; unname.py, 24 -> 2:
// the named local was the wait0 web that took eax), and the double-step decrement as
// `acc2 = (float)(acc2 - 1.0)` (fstp before the w++ like the original; `-=` scheduled the inc between).
MATCH_FUNC(0x5AEE00)
void TRIBE_Panel_Timeline::FillColumns_5AEE00()
{
    PTRINT out;
    float skipf = 0.0f;
    int skipped = 0;
    int skipping = 0;
    if (skip_1d0 > 0) {
        skipf = skip_1d4;
        skipping = 1;
    }
    int cnt = 0;
    int si = (int)skipf;
    int wait = si - 1;
    if (wait < 1)
        wait = 1;
    float frac1 = skipf - si;
    float acc1 = 0.0f;
    int x = left_18c;
    int sub = 0;
    int sc = (int)scale_1a4;
    float frac2 = scale_1a4 - sc;
    float acc2 = 0.0f;
    if (steps_1ac < 12)
        this->groups_1a8 = 1;
    else
        this->groups_1a8 = (int)((steps_1ac - 1) * 0.083333336f);
    int first = 1;
    int i = 0;
    int col = 0;
    for (; i < max_1b0; i++) {
        if (col >= cols_1cc)
            break;
        int any = 0;
        for (int p = 1; p < lastPlayer_1c8; p++) {
            if (((S5398D0*)((TRIBE_Player*)T5AEE00W()->players_4c[p])->res_1674)->Find_5398D0(i, &out))
                any = 1;
        }
        if (skipping == 1 && any != 1 && skipped < skip_1d0 && cnt >= wait) {
            wait = si - 1;
            if (wait < 1)
                wait = 1;
            acc1 += frac1;
            if (acc1 >= 1.0) {
                acc1 -= 1.0f;
                wait++;
            }
            skipped++;
            cnt = 0;
        } else {
            FillColumn_5AF080(i, col, first);
            ColumnBars_5AF320(col, x);
            int w = sc;
            acc2 += frac2;
            if (acc2 >= 1.0) {
                acc2 = (float)(acc2 - 1.0);
                w++;
            }
            x += w;
            first = 0;
            sub++;
            if (sub >= this->groups_1a8) {
                first = 1;
                sub = 0;
            }
            cnt++;
            col++;
        }
    }
    BuildLegend_5AF540();
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5AF080)
void TRIBE_Panel_Timeline::FillColumn_5AF080(int entry, int col, int first)
{
    T5AF080Ev ev;
    float a;
    float b;
    int total = 0;
    int p;
    for (p = 1; p < lastPlayer_1c8; p++) {
        ((TRIBE_Player*)T5AF080W()->players_4c[p])->res_1674->Get_5397A0(0, entry, &a, &b);
        total += (int)(a + b);
    }
    if (total > field_1b4) {
        field_1b4 = total;
        entry_1b8 = entry;
    }
    for (p = 1; p < lastPlayer_1c8; p++) {
        int ix = (p - 1) * cols_1d8 + col;
        S5B0910* r = items_1e0[ix];
        ((TRIBE_Player*)T5AF080W()->players_4c[p])->res_1674->Get_5397A0(0, entry, &a, &b);
        int v = (int)(a + b);
        r->key_00 = entry;
        r->key_04 = col;
        r->field_08 = total;
        r->key_0c = -1;
        r->field_14 = v;
        r->field_18 = (int)a;
        r->field_1c = (int)b;
        r->key_10 = p;
        TRIBE_Player* pl = (TRIBE_Player*)T5AF080W()->players_4c[p];
        if (pl != 0) {
            int start;
            unsigned char n;
            if (pl->res_1674->Count_539910(entry, &start, (char*)&n) == 1) {
                for (int k = 0; k < n; k++) {
                    S539870Node* e;
                    if (((S539890*)pl->res_1674)->Find_539890(start + k, (PTRINT*)&e) == 1) {
                        if (e->key_0 == 11 && e->f14 != 1.0f)
                            continue;
                        if (e->key_0 == 12 && e->f14 != 1.0f)
                            continue;
                        ev.key_00 = e->key_0;
                        ev.f04 = entry;
                        ev.f08 = col;
                        ev.f0c = e->time_08;
                        ev.f10 = e->f0c;
                        ev.f14 = e->f10;
                        ev.f14 = e->f14;
                        r->Add_5B09E0((S5B0800*)&ev);
                    }
                }
            }
        }
    }
    if (first == 1) {
        S5B0910* t = items_1e0[entry];
        ev.key_00 = 3;
        ev.f04 = entry;
        ev.f08 = col;
        ev.f0c = 0;
        ev.f10 = (float)total;
        ev.f14 = 0.0f;
        t->Add_5B09E0((S5B0800*)&ev);
    }
}
#endif

// 0x5AF320 — lay out one graph column `col` at screen x: per player row
// (1..+0x1C8-1) the bar height = share (+0x14 / +0x08) of the graph height
// (+0x198), >= 2, with the fractional rest carried; clipped to the graph; the
// last row takes the remaining height when any row below it is non-empty. The
// record's +0x20 rect gets x, top + y, height and the +0x18 split (>= 1).
// WIP: 4 instructions differ. W12: `float v` (was double) removed the fxch before faddp st(2);
// `if (p == lastPlayer_1c8 - 1)` + `for (int k = lastPlayer_1c8 - 1; ...)` gave the lea k-1 (8 -> 4).
// Left: the clip `y + hi > bottom_198`: the original adds into y's load register (add edx,edi) and
// reloads y for `bottom_198 - y`; ours CSEs y (lea ecx,[edi+edx]; mov ecx,edx). Tried: hi + y,
// named b/yy/sum/end locals, bottom < y+hi, hi = bottom; hi -= y, comma form, acc as double.
// pickwhatif 2026-12-17: only rr cursor -1 at the clip `y + hi > bottom_198` (pick 3) matches: one rr pick fewer in that statement (pure count).
// blk-near 2026-12-18: 1 try, best blk 4 (baseline), no drop.
// Tried block-scoped int yv = y for bottom_198 - y clamp (4).
// close-WIP 2026-12-18: our listing keeps the y reload in edx across the jle (`lea ecx,[edi+edx]`, then
// `mov ecx,edx; sub eax,ecx`); the original reloads per block (`add edx,edi`, `sub eax,[y]`). Clamp after the
// n>0 if/else (44), `-y + bottom` / `!(<=)` / `0 > hi` (4), unnested hi<0 test (6); guided_search 4 -> 4.
// 2026-12-23 wave 11 (4): ~45 more forms of the clip (y as struct/array/pointer, inline helpers, named sums, unsigned
// compares): 4 or worse; pick 3 -1 is still the only what-if hit.
// 2026-12-23 wave 11 (4): joint search over 14 groups of spellings, about 2500 bodies: nothing below 4.
// 2026-12-23 wave 12 (4): written blind first, same logic. 156 clip forms (13 tests, 6 clamps, inside or after the n > 0 arm)
// and redundant tests in every condition: nothing below 4.
// 2026-12-23 wave 12, agent K (4): 3900 clip bodies. A second operand in the clip test gives the y reload, but as a test the
// original does not have.
// 2026-12-23 wave 12, agent V (4): the difference is one round-robin pick (pickwhatif: cursor -1 at pick 3 alone gives 0). In
// `y + hi > bottom_198` C2 makes a LEA, which takes its own pick, when both operands are plain variables; the original has
// `mov edx,[y]; add edx,edi`, so there y reached C2 as a temp that copy propagation left alone. Only a value selected by a
// test of y against 0 does that here (`(y ? y : y) + hi`, or the same as if / else: 0), a test the binary does not show, so it
// is not used. Casts, copies, inline helpers, structs, unions, arrays, min / max forms (about 250) and 328 ablations: 4.
// 2026-12-23 wave 12, agent CC (4): guards and duplicated arms on every statement, loop and condition (5600), zero / one locals, clip per
// arm, second position variable, casts: only `y ? y : y` gives 0. `(short)y + hi` gives 1 (movsx): y must arrive as a conversion-like temp.
WIP_FUNC(0x5AF320)
int TRIBE_Panel_Timeline::ColumnBars_5AF320(int col, int x)
{
    if (col < 0 || col >= cols_1d8)
        return 0;
    float acc = 0.0f;
    float gh = (float)bottom_198;
    int y = 0;
    for (int p = 1; p < lastPlayer_1c8; p++) {
        S5B0910** items = items_1e0;
        S5B0910* r = items[(p - 1) * cols_1d8 + col];
        int n = r->field_14;
        int hi;
        if (n <= 0)
            hi = 0;
        else {
            float fn = (float)n;
            float fd = (float)r->field_08;
            float v = fn / fd * gh;
            hi = (int)v;
            if (hi < 2)
                hi = 2;
            else {
                acc += v - hi;
                if (acc >= 1.0) {
                    hi++;
                    acc -= 1.0f;
                }
            }
            if (y + hi > bottom_198) {
                hi = bottom_198 - y;
                if (hi < 0)
                    hi = 0;
            }
        }
        if (p == lastPlayer_1c8 - 1) {
            for (int k = lastPlayer_1c8 - 1; k >= 1; k--) {
                int v = items[(k - 1) * cols_1d8 + col]->field_14;
                if (0 < v) {
                    hi = bottom_198 - y;
                    break;
                }
            }
        }
        r->rec_20->field_0 = x;
        r->rec_20->field_4 = top_190 + y;
        r->rec_20->field_8 = hi;
        r->rec_20->field_c = 0;
        r->rec_20->field_10 = 0;
        n = r->field_14;
        if (n > 0) {
            int part = r->field_18;
            if (part >= 0) {
                int e = (int)((float)part / n * hi + 0.5);
                if (e < 1)
                    e = 1;
                r->rec_20->field_c = e;
                r->rec_20->field_10 = hi - e;
            } else {
                r->rec_20->field_c = 0;
                r->rec_20->field_10 = hi;
            }
        }
        y += hi;
    }
    return 1;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5AF540)
int TRIBE_Panel_Timeline::BuildLegend_5AF540()
{
    int total = 0;
    int c;
    for (c = 0; c < cols_1d8; c++) {
        for (int p = 1; p < lastPlayer_1c8; p++) {
            S5B0910* r = items_1e0[(p - 1) * cols_1d8 + c];
            for (int k = 0; k < r->count_28; k++) {
                if (r->items_2c[k] != 0)
                    total++;
            }
        }
    }
    count_1e4 = total;
    items_1e8 = (S5B0870**)new_5F8F60(total * 4);
    for (int i = 0; i < count_1e4; i++)
        items_1e8[i] = 0;
    int idx = 0;
    for (c = 0; c < cols_1d8; c++) {
        for (int p = 1; p < lastPlayer_1c8; p++) {
            S5B0910* r = items_1e0[(p - 1) * cols_1d8 + c];
            RGE_Player* pl = T5AF080W()->players_4c[p];
            for (int k = 0; k < r->count_28; k++) {
                S5B0800* e = r->items_2c[k];
                if (e != 0) {
                    T5AF540Marker* m = new T5AF540Marker;
                    m->f04 = e->f04;
                    m->x_08 = r->rec_20->field_0;
                    m->y_0c = r->rec_20->field_4;
                    m->len_10 = r->rec_20->field_8;
                    m->color_14 = pl->civ_155;
                    m->player_15 = (unsigned char)p;
                    m->value_18 = r->field_08;
                    m->rec_00 = e;
                    r->items_2c[k] = 0;
                    MarkerLabels_5AF760((S5B0870*)m);
                    items_1e8[idx] = (S5B0870*)m;
                    idx++;
                }
            }
        }
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5AF760)
int TRIBE_Panel_Timeline::MarkerLabels_5AF760(S5B0870* mk)
{
    T5AF760Marker* m = (T5AF760Marker*)mk;
    char buf[0x32];
    if (m == 0)
        return 0;
    switch (m->rec_00->key_00) {
    case 0:
        if (Hook_4A2140(0x106a, buf, 0x32))
            sub_5FCE14(m->text_40, "%s", buf);
        else
            m->text_40[0] = 0;
        break;
    case 1:
        if (Hook_4A2140(0x106b, buf, 0x32))
            sub_5FCE14(m->text_40, "%s", buf);
        else
            m->text_40[0] = 0;
        break;
    case 2:
        if (Hook_4A2140(0x106c, buf, 0x32))
            sub_5FCE14(m->text_40, "%s", buf);
        else
            m->text_40[0] = 0;
        break;
    case 4:
        m->text_40[0] = 0;
        break;
    case 5:
        m->text_40[0] = 0;
        break;
    case 6:
        m->text_40[0] = 0;
        break;
    case 7:
        m->text_40[0] = 0;
        break;
    case 8:
        m->text_40[0] = 0;
        break;
    case 9:
        m->text_40[0] = 0;
        break;
    case 10:
        m->text_40[0] = 0;
        break;
    case 11:
        m->text_40[0] = 0;
        break;
    case 12:
        m->text_40[0] = 0;
        break;
    case 3: {
        sub_5FCE14(m->text_40, "%ld", m->value_18);
        m->len_3c = strlen(m->text_40);
        int h = 0;
        int t = ((TRIBE_World*)g_game_6645c4->world_41C)->file_26c[0] * m->time_04;
        int mn = 0;
        if (t > 59) {
            mn = t / 60;
            if (mn > 59) {
                h = mn / 60;
                mn -= h * 60;
            }
        }
        ((int (__cdecl*)(char*, const char*, int, int))sub_5FCE14)(buf, "%1ld:%02ld", h, mn);
        ((int (__cdecl*)(char*, const char*, char*))sub_5FCE14)(m->text_78, "%s", buf);
        m->len_74 = strlen(m->text_78);
        break;
    }
    case 14: case 15: case 19: case 20:
        break;
    default:
        m->text_40[0] = 0;
        m->text_78[0] = 0;
        break;
    }
    m->icon_ac = ((T5AF950View*)this)->M_5AF950(mk);
    switch (m->rec_00->key_00) {
    case 6:
        m->icon_ac = 0;
        break;
    case 7:
        m->icon_ac = 0;
        break;
    case 12:
        m->icon_ac = 0;
        break;
    }
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
// WIP: blk 62 -> 61 via moving ok=1 init after the frame switch (118 instr differ, was 119; guided on 61 no gain). Permute: parens around tw/h/0, if->ternary for tx, temps tmp2/tmp3, field pointers fp1/fp2, comm swap iy addition, reordered frame/ok/ty declarations; cleaned parens and inlined tmp1. Left: register/scheduling differences.
// logic-check 2026-12-16: imms 1/1 = codegen: -2 is folded as add ecx,-2 on the sum in the original vs sub eax,2 in ours (same `x+w-off-2 > limit` test); +4 is our switch table past the body end
// 2026-12-21 (wave 5): a clean rewrite with the real TRIBE_Panel_Timeline fields (h_110/c_114, no T5AF950Fields /
// fp1 / tmp locals) and all six zero inits at the top (ty's home stored in the prologue like the
// original) is 79: #0 then keeps edi through the Size call (the original splits it: a fresh `xor ecx,ecx`
// after the call); with `ty = 0` after the frame switch the rewrite is 66. The case 0/1/2 tx arm is
// reassociated onto the compare's `left + right` CSE in every spelling (36 operand orders/parens, an
// accessor, another base pointer, mk vs m: identical code).
// 2026-12-21 (wave 6): MATCH. Unnamed tw/hw/yy/fp1/fp2 (greedy unname sweep, 61 -> 37 with `tx = ..`
// assigned straight from the ternary, then 3), `ty = 0` with the other entry inits, and the
// count test as its own `if (shape && count == 0)` (the original's `je` reuses the shape==0 flags).
MATCH_FUNC(0x5AF950)
int T5AF950View::M_5AF950(S5B0870* mk)
{
    TRIBE_Panel_Timeline* t = (TRIBE_Panel_Timeline*)this;
    T5AF950Fields* f = (T5AF950Fields*)this;
    T5AF950Marker* m = (T5AF950Marker*)mk;
    int h = 0;
    int w = 0;
    int ix = 0;
    int iy = 0;
    int tx = 0;
    int ty = 0;
    short frame;
    if (m == 0)
        return 0;
    switch (m->rec_00->key_00) {
    case 1:
    case 10:
        frame = 1;
        break;
    case 2:
        frame = 2;
        break;
    case 4:
        frame = 7;
        break;
    case 5:
        frame = 8;
        break;
    case 8:
        frame = 0xd;
        break;
    case 11:
        frame = 3;
        break;
    case 3:
        frame = -1;
        break;
    case 14:
        frame = 0xa;
        break;
    case 15:
        frame = 0xb;
        break;
    case 19:
        frame = 0xc;
        break;
    case 20:
        frame = 9;
        break;
    case 0:
        frame = 0;
        break;
    default:
        frame = 0;
        break;
    }
    int ok = 1;
    if (t->shape_15c == 0) {
        ok = 0;
        w = 16;
        h = 16;
    }
    if (t->shape_15c != 0 && t->shape_15c->count_18 == 0)
        ok = 0;
    if (t->shape_15c != 0 && (frame >= t->shape_15c->count_18 || frame < 0))
        ok = 0;
    else if (ok == 1) {
        t->shape_15c->Size_51EB40(frame, &w, &h);
        if (w <= 0)
            ok = 0;
        if (h <= 0)
            ok = 0;
        else if (ok == 1) {
            if (h > m->len_10 + 2)
                ok = 0;
            else
                iy = m->y_0c + m->len_10 / 2 - h / 2;
            if (m->x_08 + w / 2 > t->left_18c + t->right_194)
                ok = 0;
            else if (m->x_08 - w / 2 < t->left_18c)
                ok = 0;
            else
                ix = m->x_08 - w / 2;
        }
    }
    switch (m->rec_00->key_00) {
    case 0: {
        m->len_3c = strlen(m->text_40);
        tx = f->cw_110 * m->len_3c + m->x_08 + 2 >= t->left_18c + t->right_194 ? t->left_18c - f->cw_110 * m->len_3c + t->right_194 - 3 : m->x_08 + 2;
        if ((m->len_10 + m->y_0c - f->lh_114 - 2) <= t->top_190)
            ty = t->top_190 + 2;
        else if ((m->len_10 + m->y_0c - f->lh_114 - 2) >= t->bottom_198 + t->top_190)
            ty = t->bottom_198 - f->lh_114 + t->top_190 - 3;
        else
            ty = (m->len_10 + m->y_0c - f->lh_114 - 2);
        break;
    }
    case 1: {
        m->len_3c = strlen(m->text_40);
        if (f->cw_110 * m->len_3c + m->x_08 + 2 >= t->left_18c + t->right_194)
            tx = t->left_18c - f->cw_110 * m->len_3c + t->right_194 - 8;
        else
            tx = m->x_08 + 2;
        if (f->lh_114 + m->y_0c + 2 >= t->bottom_198 + t->top_190)
            ty = t->bottom_198 - f->lh_114 + t->top_190 - 2;
        else
            ty = m->y_0c + 2;
        break;
    }
    case 2: {
        m->len_3c = strlen(m->text_40);
        tx = f->cw_110 * m->len_3c + m->x_08 + 2 >= t->left_18c + t->right_194 ? t->left_18c - f->cw_110 * m->len_3c + t->right_194 - 3 : m->x_08 + 2;
        if ((m->len_10 + m->y_0c - f->lh_114 - 2) <= t->top_190)
            ty = t->top_190 + 2;
        else if ((m->len_10 + m->y_0c - f->lh_114 - 2) >= t->bottom_198 + t->top_190)
            ty = t->bottom_198 - f->lh_114 + t->top_190 - 3;
        else
            ty = (m->len_10 + m->y_0c - f->lh_114 - 2);
        break;
    }
    case 9:
        if ((int)strlen(m->text_40) * f->cw_110 + m->x_08 > t->left_18c + t->right_194)
            m->len_3c = (t->left_18c - m->x_08 + t->right_194) / f->cw_110;
        else
            m->len_3c = strlen(m->text_40);
        if (m->len_3c > 2)
            m->len_3c = 2;
        if (f->lh_114 + iy + h + 1 > t->bottom_198 + t->top_190)
            iy = t->bottom_198 - f->lh_114 - h + t->top_190 - 1;
        tx = ix;
        ty = iy + h + 1;
        break;
    }
    m->icon_x_24 = ix;
    m->text_x_2c = tx;
    m->icon_y_28 = iy;
    m->text_y_30 = ty;
    return ok;
}
#endif

// 0x5AFDB0 — bar height between two counts (clamped to >= 2), interpolated by
// step/total; called by the graph draw 0x5AFE40.
MATCH_FUNC(0x5AFDB0)
float TRIBE_Panel_Timeline::Lerp_5AFDB0(PTRINT a, PTRINT b, int step, int total)
{
    if (a < 1)
        return 0.0f;
    if (b < 1)
        b = 1;
    if (a < 2)
        a = 2;
    if (b >= 1 && b < 2)
        b = 2;
    float fa = (float)a;
    float fb = (float)b;
    if (step <= 1)
        return fa;
    if (total >= step)
        return fb;
    float ft = (float)total;
    float fs = (float)step;
    float r = fa + ft / fs * (fb - fa);
    if (r < 1.0)
        r += 1.0f;
    return r;
}

// Older notes: regalloc only (original keeps rb in ebp and y in a stack slot, cached in ebp per region);
// W9-5: logic re-checked against the asm (OK).
// wave 7 2026-12-22 (15 -> MATCH): the else arm's first Lerp argument as a local (`int ha`, both args
// loaded before the pushes like the mode-1 arm) and its clamp without the `lim` local (y loaded before
// bottom + top: 2); `int hi = 0;` makes hi's first reference precede y's, so `y + hi` in the mode-1 arm
// takes y as the SIB base (C2 key order, docs/matching.md "SIB base/index order").
MATCH_FUNC(0x5AFE40)
void TRIBE_Panel_Timeline::DrawTimeline_5AFE40()
{
    TPanel* b = this;
    int hi = 0;
    if (!enabled_1c0)
        return;
    if (!b->render_area_20->Lock_45FD90("tpnl_tml::new_draw_timeline", 1))
        return;
    for (int c = 0; c < cols_1d8; c++) {
        int start;
        int end;
        if (c >= cols_1d8 - 1) {
            start = items_1e0[c]->rec_20->field_0;
            end = left_18c + right_194;
        } else {
            start = items_1e0[c]->rec_20->field_0;
            end = items_1e0[c + 1]->rec_20->field_0;
        }
        int w = end - start;
        if (w <= 0)
            w = c >= cols_1d8 - 1;
        for (int k = 0; k < w; k++) {
            int y = top_190;
            float acc = 0.0f;
            for (int p = 1; p < lastPlayer_1c8; p++) {
                S5B0910* ra;
                S5B0910* rb;
                if (c >= cols_1d8 - 1) {
                    ra = items_1e0[(p - 1) * cols_1d8 + c];
                    rb = ra;
                } else {
                    ra = items_1e0[(p - 1) * cols_1d8 + c];
                    rb = items_1e0[(p - 1) * cols_1d8 + c + 1];
                }
                unsigned char fill;
                unsigned char edge;
                if (mode_1c4 == 1) {
                    fill = (unsigned char)PalColor_5AED70(p, 0, 0);
                    edge = (unsigned char)PalColor_5AED70(p, 1, 0);
                } else {
                    fill = (unsigned char)PalColor_5AED70(p, 2, 0);
                    edge = (unsigned char)PalColor_5AED70(p, 2, 0);
                }
                if (scale_1a4 <= 1.0) {
                    if (mode_1c4 == 1) {
                        b->render_area_20->VLine_461400(ra->rec_20->field_0, ra->rec_20->field_4,
                                                  ra->rec_20->field_c, fill);
                        b->render_area_20->VLine_461400(ra->rec_20->field_0,
                                                  ra->rec_20->field_4 + ra->rec_20->field_c,
                                                  ra->rec_20->field_10, edge);
                    } else
                        b->render_area_20->VLine_461400(ra->rec_20->field_0, ra->rec_20->field_0,
                                                  ra->rec_20->field_8, fill);
                } else if (mode_1c4 == 1) {
                    PTRINT ha = RecF8_5AFE40(ra);
                    float h = Lerp_5AFDB0(ha, RecF8_5AFE40(rb), w, k);
                    hi = (int)h;
                    acc += h - hi;
                    if (acc >= 1.0) {
                        acc -= 1.0f;
                        hi++;
                    }
                    int lim = bottom_198 + top_190;
                    if (y + hi > lim)
                        hi = lim - y;
                    if (p >= lastPlayer_1c8 - 1 && y + hi < lim)
                        hi = lim - y;
                    int x = start + k;
                    int ea = Rec_5AFE40(ra)->field_c;
                    int bc = rb->rec_20->field_c;
                    int e = (int)Lerp_5AFDB0(ea, bc, w, k);
                    if (e < 1 && bc > 0)
                        e = 1;
                    b->render_area_20->VLine_461400(x, y, e, fill);
                    b->render_area_20->VLine_461400(x, e + y, hi - e, edge);
                    y += hi;
                } else {
                    int ha = ra->rec_20->field_8;
                    float h = Lerp_5AFDB0(ha, RecF8_5AFE40(rb), w, k);
                    hi = (int)h;
                    acc += h - hi;
                    if (acc >= 1.0) {
                        acc -= 1.0f;
                        hi++;
                    }
                    if (y + hi > bottom_198 + top_190)
                        hi = bottom_198 + top_190 - y;
                    if (p >= lastPlayer_1c8 - 1 && y + hi < bottom_198 + top_190)
                        hi = bottom_198 + top_190 - y;
                    b->render_area_20->VLine_461400(start + k, y, hi, fill);
                    y += hi;
                }
            }
        }
    }
    b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_timeline");
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B0220)
void TRIBE_Panel_Timeline::DrawSpecialEvent_5B0220()
{
    TPanel* b = this;
    if (!enabled_1c0)
        return;
    if (b->render_area_20->Lock_45FD90("tpnl_tml::new_draw_special_event", 1)) {
        for (int i = 0; i < count_1e4; i++) {
            S5B0870* m = items_1e8[i];
            if (m) {
                short frame;
                switch (m->rec_00->key_00) {
                case 0:
                    b->render_area_20->VLine_461400(m->x_08, m->y_0c, m->len_10, line_140);
                    frame = 0;
                    break;
                case 1:
                    b->render_area_20->VLine_461400(m->x_08, m->y_0c, m->len_10, line_140);
                    frame = 1;
                    break;
                case 10:
                    frame = 1;
                    break;
                case 2:
                    b->render_area_20->VLine_461400(m->x_08, m->y_0c, m->len_10, line_140);
                    frame = 2;
                    break;
                case 4:
                    frame = 7;
                    break;
                case 5:
                    frame = 8;
                    break;
                case 8:
                    frame = 0xd;
                    break;
                case 11:
                    frame = 3;
                    break;
                case 3:
                    frame = -1;
                    break;
                case 14:
                    frame = 0xa;
                    break;
                case 15:
                    frame = 0xb;
                    break;
                case 19:
                    frame = 0xc;
                    break;
                case 20:
                    frame = 9;
                    break;
                default:
                    frame = 0;
                    break;
                }
                if (m->icon_ac == 1)
                    shape_15c->Draw_51EFF0(b->render_area_20, m->icon_x_24, m->icon_y_28, frame, 0);
            }
        }
        b->render_area_20->Unlock_45FE10("tpnl_tml::new_draw_special_event");
    }
    if (b->render_area_20->GetDC_45FE50("tpnl_tml::new_draw_special_event")) {
        SetBkMode(b->render_area_20->DC_38, 1);
        void* old = SelectObject(b->render_area_20->DC_38, font_10c);
        for (int j = 0; j < count_1e4; j++) {
            S5B0870* m = items_1e8[j];
            if (m && m->rec_00->key_00 == 3) {
                int dy = m->rec_00->f08 ? -2 : 5;
                SetTextColor(b->render_area_20->DC_38, text_color_144);
                int x = m->x_08 - strlen(m->text_40) / 2 * line_h_104 + dy;
                PTRINT y = b->GetY_49F620() + height_1a0 + 0x1d;
                if (x > 0xb0) {
                    TextOutA(b->render_area_20->DC_38, x, y, m->text_40, strlen(m->text_40));
                    PTRINT y2 = b->GetY_49F620() + height_1a0 + 0x2c;
                    TextOutA(b->render_area_20->DC_38, x, y2, m->text_78, strlen(m->text_78));
                }
            }
        }
        SelectObject(b->render_area_20->DC_38, old);
        b->render_area_20->ReleaseDC_45FEA0("tpnl_tml::new_draw_special_event");
    }
}
#endif

#ifndef MATCHED_NATIVE
// local view kept: TRIBE player +0x1674 only
// The array frees are `delete items` (the delete temp takes a copy-hint pick)
// and both world reads go through the T5AEE00W() getter.
MATCH_FUNC(0x5B0530)
void TRIBE_Panel_Timeline::Rebuild_5B0530()
{
    TPanel* b = this;
    if (items_1e0) {
        for (int i = 0; i < count_1dc; i++) {
            S5B0910* p = items_1e0[i];
            if (p) {
                p->Free_5B0970();
                free_5F90B0(p);
            }
            items_1e0[i] = 0;
        }
        delete items_1e0;
        items_1e0 = 0;
    }
    if (items_1e8) {
        for (int j = 0; j < count_1e4; j++) {
            S5B08C0* p = (S5B08C0*)items_1e8[j];
            if (p) {
                p->Free_5B08C0();
                free_5F90B0(p);
                items_1e8 = 0;
            }
        }
        delete items_1e8;
        items_1e8 = 0;
    }
    lastPlayer_1c8 = T5AEE00W()->player_count_48;
    field_1b4 = 0;
    entry_1b8 = 0;
    int w = b->GetWidth_5C07A0() - 0x3d;
    left_18c = b->GetX_47DA00() + 0x28;
    top_190 = b->GetY_49F620() + 0x1a;
    width_19c = b->GetWidth_5C07A0() - 0x37;
    height_1a0 = b->GetHeight_5C05A0() - 0x62;
    bottom_198 = height_1a0 - 5;
    right_194 = width_19c - 6;
    max_1b0 = 0;
    for (int k = 1; k < lastPlayer_1c8; k++) {
        PTRINT n = ((TPanel*)((TRIBE_Player*)T5AEE00W()->players_4c[k])->res_1674)->GetY_49F620();
        if (max_1b0 < n)
            max_1b0 = n;
    }
    if (max_1b0 == 0) {
        max_1b0 = 1;
        enabled_1c0 = 0;
    }
    scale_1a4 = (float)w / (float)max_1b0;
    if (scale_1a4 < 1.0f) {
        scale_1a4 = 1.0f;
        steps_1ac = w;
        skip_1d0 = max_1b0 - w;
        skip_1d4 = (float)max_1b0 / (float)skip_1d0;
    } else {
        steps_1ac = max_1b0;
        skip_1d0 = 0;
        skip_1d4 = 0;
    }
    cols_1d8 = steps_1ac;
    count_1dc = (lastPlayer_1c8 - 1) * steps_1ac;
    cols_1cc = cols_1d8;
    items_1e0 = (S5B0910**)new_5F8F60(count_1dc * 4);
    for (int m = 0; m < count_1dc; m++)
        items_1e0[m] = new S5B0910;
    FillColumns_5AEE00();
    PlaceNames_5B0C30();
}
#endif

MATCH_FUNC(0x5B0800)
S5B0800* S5B0800::Init_5B0800()
{
    int negative = -1;
    this->f04 = negative;
    this->f08 = negative;
    this->f0c = negative;
    *(unsigned char*)((char*)this) = 0xff;
    *(int*)&this->f10 = 0xbf800000;
    *(int*)&this->f14 = 0xbf800000;
    *(int*)&this->f18 = 0xbf800000;
    return this;
}

MATCH_FUNC(0x5B0820)
S5B0800* S5B0800::Init_5B0820(char* src)
{
    int negative = -1;
    this->f04 = negative;
    this->f08 = negative;
    this->f0c = negative;
    *(int*)&this->f10 = 0xbf800000;
    *(int*)&this->f14 = 0xbf800000;
    *(int*)&this->f18 = 0xbf800000;
    *(unsigned char*)((char*)this) = 0xff;
    *(unsigned char*)((char*)this) = *(unsigned char*)src;
    this->f04 = *(int*)(src + 4);
    this->f0c = *(int*)(src + 0xc);
    *(int*)&this->f10 = *(int*)(src + 0x10);
    *(int*)&this->f14 = *(int*)(src + 0x14);
    *(int*)&this->f18 = *(int*)(src + 0x18);
    return this;
}

MATCH_FUNC(0x5B0870)
S5B0870* S5B0870::Init_5B0870()
{
    int zero = 0;
    *(int*)((char*)this) = zero;
    this->f04 = -1;
    this->x_08 = zero;
    this->y_0c = zero;
    this->len_10 = zero;
    *(unsigned char*)((char*)this + 0x14) = zero;
    *(unsigned char*)((char*)this + 0x15) = zero;
    *(int*)((char*)this + 0x18) = zero;
    this->f_1c = zero;
    this->f_20 = zero;
    this->icon_x_24 = zero;
    this->icon_y_28 = zero;
    *(int*)((char*)this + 0x2c) = zero;
    *(int*)((char*)this + 0x30) = zero;
    this->f_34 = zero;
    this->f_38 = zero;
    *(int*)((char*)this + 0x3c) = zero;
    this->f74 = zero;
    this->icon_ac = zero;
    *(unsigned char*)&this->text_40[0] = zero;
    *(unsigned char*)&this->text_78[0] = zero;
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B08C0)
void S5B08C0::Free_5B08C0()
{
    S4378C0* p = obj_00;
    if (p) {
        p->D_4378C0();
        free_5F90B0(p);
        obj_00 = 0;
    }
}
#endif

MATCH_FUNC(0x5B08F0)
S5B08F0* S5B08F0::Fill_5B08F0()
{
    field_0 = -1;
    field_4 = -1;
    field_8 = -1;
    field_c = -1;
    field_10 = -1;
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B0910)
S5B0910* S5B0910::Init_5B0910()
{
    key_00 = -1;
    key_04 = -1;
    field_08 = 0;
    key_0c = -1;
    key_10 = -1;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    rec_20 = 0;
    cap_24 = 0;
    count_28 = 0;
    items_2c = 0;
    S5B08F0* r = (S5B08F0*)new_5F8F60(0x14);
    if (r)
        rec_20 = r->Fill_5B08F0();
    else
        rec_20 = 0;
    return this;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B0970)
void S5B0910::Free_5B0970()
{
    S4378C0* r = (S4378C0*)rec_20;
    if (r) {
        r->D_4378C0();
        free_5F90B0(r);
        rec_20 = 0;
    }
    for (int i = 0; i < count_28; i++) {
        S4378C0* p = (S4378C0*)items_2c[i];
        if (p) {
            p->D_4378C0();
            free_5F90B0(p);
            items_2c[i] = 0;
        }
    }
    if (count_28 > 0)
        free_5F90B0(items_2c);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B09E0)
int S5B0910::Add_5B09E0(S5B0800* src)
{
    if (src == 0)
        return 0;
    S5B0800* r = (S5B0800*)new_5F8F60(0x1c);
    if (r)
        r = r->Init_5B0820((char*)src);
    else
        r = 0;
    if (count_28 >= cap_24) {
        S5B0800** n = (S5B0800**)new_5F8F60((cap_24 + 10) * 4);
        memcpy(n, items_2c, cap_24 * 4);
        free_5F90B0(items_2c);
        items_2c = n;
        cap_24 += 10;
    }
    items_2c[count_28] = r;
    count_28++;
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B0A90)   // W9-5: the early `if (!*out || error_dc) { error_dc = 1; return 0; }` exit gives `this` an entry piece in esi (zero register then shares ebp with m8)
int TRIBE_Panel_Timeline::MakeText_5B0A90(PTRINT a1, TTextPanel** out, int a3, int x, int y, int w, int h,
                         int font, int a9, int a10, int a11)
{
    int m4 = 0;
    int m8 = 0;
    int fonts[4];
    int ids[4];
    *out = (TTextPanel*)new C_pnl_txt_4B9F70;
    if (*out == 0 || (*out)->error_dc != 0) {
        error_dc = 1;
        return 0;
    }
    {
        ids[0] = font;
        ids[1] = font;
        ids[2] = font;
        ids[3] = font;
        for (int i = 0; i < 4; i++) {
            int* f;
            if (ids[i] >= 0)
                f = (int*)g_game_6645c4->Font_41F6A0(ids[i]);
            else
                f = (int*)g_game_6645c4->Font_41F6A0(10);
            if (f) {
                fonts[i] = f[0];
                if (m4 <= f[1])
                    m4 = f[1];
                if (m8 <= f[2])
                    m8 = f[2];
            } else
                fonts[i] = 0;
        }
        if ((*out)->Setup16_4BA190(this->render_area_20, a1, x, y, w, h, fonts, m4, m8,
                             0, 0, 0, 0, 0, 0, 0)) {
            if (a9) {
                if (a10)
                    (*out)->SetAlign_4BB9E0(0, 0);
                else
                    (*out)->SetAlign_4BB9E0(3, 0);
            } else if (a10)
                (*out)->SetAlign_4BB9E0(0, 1);
            else
                (*out)->SetAlign_4BB9E0(3, 1);
            (*out)->M_4BBA20(a11);
            (*out)->SetTextColors_4BBA80(color_134, color_138);
            (*out)->M_4BBA40(0);
            (*out)->M_4BBAA0(color_13c, color_138);
            return 1;
        }
    }
    error_dc = 1;
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x5B0C30 — place the per-player civ / name texts at the left of each
// player's first graph row (vertically centred on it), filled from the
// civ string (id 0x69, player +0x155) and the player name.
MATCH_FUNC(0x5B0C30)
void TRIBE_Panel_Timeline::PlaceNames_5B0C30()
{
    TPanel* b = this;
    int x = b->GetX_47DA00() + 6;
    for (int i = 1; i < lastPlayer_1c8; i++) {
        char civ[128];
        char name[128];
        civ[0] = 0;
        name[0] = 0;
        RGE_Player* p = g_game_6645c4->world_41C->players_4c[i];
        if (p) {
            g_game_6645c4->GetMessageText_028(0x69, p->civ_155, 0, (PTRINT)civ, 0x80);
            strcpy(name, p->str_98);
            S5B0910* r = items_1e0[cols_1d8 * (i - 1)];
            int h = r->rec_20->field_8;
            int y = r->rec_20->field_4 - b->GetY_49F620();
            if (h > 0) {
                name_25c[i - 1]->SetTextLines_FC(name, 0);
                name_25c[i - 1]->SetActive_14(1);
                civ_23c[i - 1]->SetTextLines_FC(civ, 0);
                civ_23c[i - 1]->SetActive_14(1);
                y += (h - 0x20) / 2;
                name_25c[i - 1]->SetFixedPos_1C(x, y, 0xaa, 0x10);
                civ_23c[i - 1]->SetFixedPos_1C(x, y + 0x10, 0xaa, 0x10);
            }
        }
    }
}
#endif

// 0x5B0DB0 — the two RGB colours of graph line <index> (0..7, else white).
MATCH_FUNC(0x5B0DB0)
void TRIBE_Panel_Timeline::Colors_5B0DB0(int index, int* fill, int* edge)
{
    switch (index) {
    case 0: *fill = 0xcb9467; *edge = 0x771f0d; return;
    case 1: *fill = 0x5055f5; *edge = 0x1318a9; return;
    case 2: *fill = 0x85aa7c; *edge = 0x205011; return;
    case 3: *fill = 0x94edfc; *edge = 0x2cd5ff; return;
    case 4: *fill = 0xaaa88c; *edge = 0x848439; return;
    case 5: *fill = 0x986678; *edge = 0x511c25; return;
    case 6: *fill = 0xcfd0d0; *edge = 0x808080; return;
    case 7: *fill = 0x81b6e8; *edge = 0x1f9ffb; return;
    default: *fill = 0xffffff; *edge = 0xffffff; return;
    }
}
