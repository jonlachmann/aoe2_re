// TRIBE_Panel_Timeline — a TRIBE screen (vtable 0x62C064, 62 slots; slot 0x30 =
// 0x5AE710, slot 0xF4 = 0x5B0A90; entered through 0x5B0530 from the ui at
// 0x4A6730). Its own methods span 0x5AD410..0x5B0D00; the ones below
// 0x5B0000 sit in the sim 0x590000-0x5AFFFF range (still in free_sim.cpp).
// This header carries the record helpers its methods build:
//   S5B0800 — 0x1C record (byte key +0x00, ints +0x04..+0x0C = -1, floats
//             +0x10..+0x18 = -1.0f): ctor 0x5B0800 (stack copy in 0x5AF080),
//             copy ctor 0x5B0820 (new'd by 0x5B09E0 into the 0x5B0910
//             container's +0x24 list);
//   S5B0870 — 0xB0 record new'd by 0x5AF540 (ctor 0x5B0870);
//   S5B08F0 — 0x14 record new'd by the 0x5B0910 container ctor into its +0x20.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"

class S5B0800 {
public:
    unsigned char key_00;          // +0x00 event kind (0x5B0220 switch)
    char pad_01[3];
    int f04;                       // +0x04
    int f08;                       // +0x08 (0x5B0220: label side)
    int f0c;                       // +0x0C
    float f10, f14, f18;           // +0x10
    S5B0800* Init_5B0800();
    S5B0800* Init_5B0820(char* src);   // copy ctor
};

class S5B0870 {
public:
    S5B0800* rec_00;               // +0x00 event record
    int f04;                       // +0x04
    int x_08;                      // +0x08 marker line
    int y_0c;                      // +0x0C
    int len_10;                    // +0x10
    char pad_14_2[0x8];
    int f_1c;  // +0x1C
    int f_20;  // +0x20
    int icon_x_24;                 // +0x24
    int icon_y_28;                 // +0x28
    char pad_2C[0x8];
    int f_34;  // +0x34
    int f_38;  // +0x38
    char pad_3C[0x4];
    char text_40[0x34];            // +0x40 label line 1
    int f74;                       // +0x74
    char text_78[0x34];            // +0x78 label line 2
    int icon_ac;                   // +0xAC draw the icon
    S5B0870* Init_5B0870();
};

class S5B08F0 {
public:
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    S5B08F0* Fill_5B08F0();
};

class TTextPanel;
class TShape;
class S4378C0;   // folded empty destructor view (sim/C_vt62C064.cpp)
// 0x5B0910 container: keys +0x00..+0x10, +0x20 record, +0x24/+0x28/+0x2C list.
class S5B0910 {
public:
    int key_00;                    // +0x00 = -1
    int key_04;                    // +0x04 = -1
    int field_08;                  // +0x08
    int key_0c;                    // +0x0C = -1
    int key_10;                    // +0x10 = -1
    int field_14;                  // +0x14
    int field_18;                  // +0x18
    int field_1c;                  // +0x1C
    S5B08F0* rec_20;               // +0x20
    int cap_24;                    // +0x24
    int count_28;                  // +0x28
    S5B0800** items_2c;            // +0x2C

    S5B0910* Init_5B0910();
    S5B0910();                     // 0x5B0910 called as a real ctor by `new` (0x5B0530)
    void Free_5B0970();
    int Add_5B09E0(S5B0800* src);
};
// The holder slot that owns one object (0x5B08C0 frees it).
class S5B08C0 {
public:
    S4378C0* obj_00;               // +0x00 owned object
    void Free_5B08C0();
};

// Real inheritance: the 0x62C064 screen derives from the 0x621F6C panel base
// (ctor 0x5AD270 calls 0x4A0270; sizeof 0x27C = base 0xF8 + own fields).
// engine: tpnl_tml (timeline panel; scoped assert strings)
// vtable 0x62C064 (was C_vt62C064)
class TRIBE_Panel_Timeline : public TPanel {
public:
    char pad_f8[0x100 - 0xf8];
    // +0x100..+0x12C: four {font, height, a3} triples, set by 0x5AE440/70/A0/D0
    // (Setup 0x5AD5E0 passes each from a 3-dword record).
    void* font_100;                // +0x100
    int line_h_104;                // +0x104 legend line height (0x5B0220)
    int c_108;                 // +0x108
    void* font_10c;                // +0x10C HFONT for the legend (0x5B0220)
    int h_110;                 // +0x110
    int c_114;                 // +0x114
    void* font_118;                // +0x118
    int h_11c;                 // +0x11C
    int c_120;                 // +0x120
    void* font_124;                // +0x124
    int h_128;                 // +0x128
    int c_12c;                 // +0x12C
    char pad_130[0x134 - 0x130];
    int color_134;                 // +0x134..+0x13C text colours (0x5B0A90)
    int color_138;
    int color_13c;
    unsigned char line_140;        // +0x140 marker line colour (0x5B0220)
    unsigned char line_141;        // +0x141 (setup: white, then 0xFF)
    unsigned char line_142;        // +0x142 (setup: grey 0x646464)
    char pad_143[0x144 - 0x143];
    int text_color_144;            // +0x144 legend text colour (0x5B0220)
    int field_148;                 // +0x148 (ctor 0)
    int field_14c;                 // +0x14C (ctor 0xffffff)
    int field_150;                 // +0x150 (ctor 0)
    TShape* shape_154;       // +0x154 background shape (0x5ADE70 load/store)
    unsigned short w_158;          // +0x158 loaded shape width (0x5ADE70)
    unsigned short h_15a;          // +0x15A loaded shape height (0x5ADE70)
    TShape* shape_15c;       // +0x15C marker icon shape (0x51EFF0)
    unsigned short w_160;          // +0x160 marker shape width (0x5AE130)
    unsigned short h_162;          // +0x162 marker shape height (0x5AE130)
    char pad_164_2[0x4];
    short f_168;  // +0x168 aka f168
    short f_16a;  // +0x16A aka f16a
    int fillColor_16c;   // +0x16C
    unsigned char field_170;   // +0x170
    char pad_171[0x174 - 0x171];
    int field_174;                 // +0x174 (setup 0x5AD5E0 stores an int)
    unsigned char frameColor_178;       // +0x178 (setup 0x5AD5E0 stores a byte)
    char pad_179[0x180 - 0x179];
    int frameMode_180;                 // +0x180 draw mode (setup stores 1; 0x5AEAA0 tests 2..7)
    unsigned char bevel_184;       // +0x184..+0x189 (0x5ADE20 stores six bytes)
    unsigned char bevel_185;
    unsigned char bevel_186;
    unsigned char bevel_187;
    unsigned char bevel_188;
    unsigned char bevel_189;
    char pad_18a[0x18c - 0x18a];
    int left_18c;                  // +0x18C graph area (0x5B0530)
    int top_190;                   // +0x190
    int right_194;                 // +0x194
    int bottom_198;                // +0x198
    int width_19c;                 // +0x19C
    int height_1a0;                 // +0x1A0
    float scale_1a4;               // +0x1A4 pixels per step (>= 1.0)
    int groups_1a8;                // +0x1A8 columns per label group (0x5AEE00)
    int steps_1ac;                 // +0x1AC columns drawn
    int max_1b0;                   // +0x1B0 longest history
    int field_1b4;                 // +0x1B4
    int entry_1b8;                 // +0x1B8
    unsigned char f_1bc;  // +0x1BC aka f1bc
    char pad_1BD[0x3];
    int enabled_1c0;               // +0x1C0
    int mode_1c4;                  // +0x1C4
    int lastPlayer_1c8;   // +0x1C8 last player index (0x5AED70)
    int cols_1cc;                 // +0x1CC
    int skip_1d0;                  // +0x1D0 history entries dropped
    float skip_1d4;                // +0x1D4
    int cols_1d8;                  // +0x1D8 entries per player row
    int count_1dc;                 // +0x1DC (players - 1) * cols
    S5B0910** items_1e0;           // +0x1E0
    int count_1e4;                 // +0x1E4
    S5B0870** items_1e8;           // +0x1E8 legend markers
    TTextPanel* label_1ec[10];      // +0x1EC legend captions (setup 0x5AD5E0)
    TTextPanel* value_214[10];      // +0x214 legend values
    TTextPanel* civ_23c[8];         // +0x23C per-player civ text
    TTextPanel* name_25c[8];        // +0x25C per-player name text
    // sizeof == 0x27C (operator new in 0x4A6730)
    TRIBE_Panel_Timeline();                      // 0x5AD270 constructor (0x27C bytes, new'd by 0x4A6730)
    int Setup_5AD5E0(void* area, void* parent, int a3, int a4, int a5, int a6,
                     void* c7, void* c8, void* c9, void* c10, PTRINT z11, PTRINT z12,
                     int z13, int z14, int z15, int z16, int z17); // 0x5AD5E0
    void Rebuild_5B0530();                   // 0x5B0530
    TRIBE_Panel_Timeline* D_5AD410(int flags);   // 0x5AD410 scalar deleting dtor (slot 0)
    void Set_5ADE20(int a, unsigned char b, unsigned char c, unsigned char d, unsigned char e, unsigned char f, unsigned char g);
    int SetShape_5ADE70(char* name);   // 0x5ADE70
    int SetBackgroundShape_5ADF80(char* name, int a2);   // 0x5ADF80 background shape with name transform
    int SetMarkerShape_5AE130(char* name);          // 0x5AE130 marker shape
    int SetMarkerShapeX_5AE260(char* name, int a2);  // 0x5AE260 marker shape with name transform
    int MarkerLabels_5AF760(S5B0870* m);          // 0x5AF760 marker labels (returns 0 for a null marker, else 1)
    void SetTextColor_48A840(int v);   // 0x48A840 +0x144 (linker-folded with TMousePointer's setter)
    void SetField148_48A850(int v);    // 0x48A850 +0x148 (folded likewise)
    void SetInt_5AED50(int v);
    void SetInt_5AED60(int v);
    void SetFont1_5AE440(void* font, int h, int c);   // 0x5AE440 set +0x100 triple, redraw
    void SetFont2_5AE470(void* font, int h, int c);   // 0x5AE470 set +0x10C triple
    void SetFont3_5AE4A0(void* font, int h, int c);   // 0x5AE4A0 set +0x118 triple
    void SetFont4_5AE4D0(void* font, int h, int c);   // 0x5AE4D0 set +0x124 triple
    void Set_5AE500(int a, unsigned char b);
    void FillColumn_5AF080(int entry, int col, int first);   // 0x5AF080 fill one column record
    int ColumnBars_5AF320(int col, int x);                   // 0x5AF320 column bar rects
    int BuildLegend_5AF540();                                 // 0x5AF540 build the legend markers
    float Lerp_5AFDB0(PTRINT a, PTRINT b, int step, int total);
    void Draw_5AE710();                // slot +0x30
    void DrawBorder_5AE520();
    void DrawAxis_5AE770();
    void DrawBackground_5AEAA0();
    void M_5AEC30();
    void FillColumns_5AEE00();                   // 0x5AEE00 fill the column records
    unsigned int PalColor_5AED70(int player, int which, int a3);
    void DrawTimeline_5AFE40();
    void DrawSpecialEvent_5B0220();
    int MakeText_5B0A90(PTRINT a1, TTextPanel** out, int a3, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);   // slot +0xF4 create text
    void PlaceNames_5B0C30();
    void Colors_5B0DB0(int index, int* fill, int* edge);   // thiscall (0x5AED70 passes this)
};
