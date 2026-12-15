// C_tpnl_btn — recovered panel-button class (vtable 0x62B970, 63 slots). The
// declarations preserve every vtable offset so slot calls in the body stay
// byte-exact. Fields begin after the implicit vtable pointer.
#pragma once

#include "Function.hpp"

class TDrawArea;
class C_tpnl_btn_parent;
class C_tpnl_btn_shape;

// Guest objects keep their 32-bit layout in the native matched build, so the
// pointer fields stay 4 bytes there (draw_5A6030 is VC6-only for now).
#if defined(MATCHED_NATIVE)
#define TPNL_BTN_PTR(T) unsigned int
#else
#define TPNL_BTN_PTR(T) T*
#endif

class C_tpnl_btn {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007(int x, int y, int w, int h);  // +0x1C set rect
    virtual void slot_008(int a1);
    virtual void slot_009();
    virtual void slot_010(int a1);
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void slot_016();
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot_022();
    virtual void slot_023();
    virtual void slot_024();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void slot_028();
    virtual void slot_029();
    virtual void slot_030();
    virtual void slot_031();
    virtual void slot_032();
    virtual void slot_033();
    virtual void slot_034();
    virtual void slot_035();
    virtual void slot_036();
    virtual void slot_037();
    virtual void slot_038();
    virtual void slot_039();
    virtual void slot_040();
    virtual void slot_041();
    virtual void slot_042();
    virtual void slot_043();
    virtual void slot_044();
    virtual void slot_045();
    virtual void slot_046();
    virtual void slot_047();
    virtual void slot_048();
    virtual void slot_049();
    virtual void slot_050();
    virtual int HitTest_CC(int x, int y);         // +0xCC hit test
    virtual void slot_052();
    virtual void slot_053();
    virtual void slot_054();
    virtual void slot_055();
    virtual void slot_056();
    virtual void slot_057();
    virtual void slot_058();
    virtual void slot_059();
    virtual int HelpAt_F0(int x, int y, int* a, int* b, int* mode, int* page, char* buf, int len);  // +0xF0
    virtual int HelpAt_F4(int x, int y, int* a, int* b, int* mode, int* page, int* c, char* buf, int len);  // +0xF4
    virtual int HitTest_F8(int x, int y);         // +0xF8

    char pad_04[0x0c - 0x04];      // +0x04..+0x0C
    int field_c;                   // +0x0C screen x
    int field_10;                  // +0x10 screen y
    char pad_14[0x20 - 0x14];      // +0x14..+0x20
    TPNL_BTN_PTR(TDrawArea) field_20;           // +0x20 render area
    int field_24;                  // +0x24 rect left
    int field_28;                  // +0x28 rect top
    int field_2c;                  // +0x2C rect right
    int field_30;                  // +0x30 rect bottom
    char pad_34[0x38 - 0x34];      // +0x34
    int field_38;                  // +0x38 draw result
    char pad_3c[0x40 - 0x3c];      // +0x3C
    TPNL_BTN_PTR(C_tpnl_btn_parent) field_40;   // +0x40 parent panel
    char pad_44[0x6c - 0x44];      // +0x44..+0x6C
    int field_6c;                  // +0x6C
    int field_70;                  // +0x70
    char pad_74[4];                // +0x74
    int field_78;                  // +0x78
    char pad_7c[0x8c - 0x7c];      // +0x7C..+0x8C
    int field_8c;                  // +0x8C font
    char pad_90[0x140 - 0x90];     // +0x90..+0x140
    int f140;                      // +0x140 (0x4E68A0 sets 0x13)
    int f144;                      // +0x144 (0x4E68A0 stores the entry word)
    char pad_148[0x14c - 0x148];
    int field_14c;                 // +0x14C
    char pad_150[0x158 - 0x150];   // +0x150..+0x158
    TPNL_BTN_PTR(C_tpnl_btn_shape) field_158;   // +0x158 picture shape
    char pad_15c[0x17c - 0x15c];   // +0x15C..+0x17C
    short field_17c[9];            // +0x17C per-state picture frame
    short pad_18e;
    int field_190;                 // +0x190
    int field_194;                 // +0x194
    int field_198;                 // +0x198
    int field_19c;                 // +0x19C
    int field_1a0;                 // +0x1A0
    TPNL_BTN_PTR(char) field_1a4[9];          // +0x1A4 text line 1
    TPNL_BTN_PTR(char) field_1c8[9];          // +0x1C8 text line 2
    char pad_1ec[0x202 - 0x1ec];   // +0x1EC..+0x202
    short field_202;               // +0x202 current state
    int field_204;                 // +0x204 pressed
    char pad_208[0x2a8 - 0x208];   // +0x208..+0x2A8
    int field_2a8;                 // +0x2A8 mapped command id (low byte)
    int field_2ac;                 // +0x2AC type flag 0x10000000
    int field_2b0;                 // +0x2B0 type flag 0x40000000
    int field_2b4;                 // +0x2B4 type flag 0x20000000
    char pad_2b8[0x2c8 - 0x2b8];   // +0x2B8..+0x2C8
    int field_2c8;                 // +0x2C8
    char pad_2cc[0x2d0 - 0x2cc];   // +0x2CC..+0x2D0
    char field_2d0;                // +0x2D0
    char pad_2d1[0x2d4 - 0x2d1];   // +0x2D1..+0x2D4
    unsigned char field_2d4;       // +0x2D4
    char pad_2d5[0x2d8 - 0x2d5];   // +0x2D5
    int field_2d8;                 // +0x2D8 count mode
    int field_2dc;                 // +0x2DC count
    int field_2e0;                 // +0x2E0 total (0x5A6720)
    unsigned char field_2e4;       // +0x2E4 (100 = plain pnl_btn draw)
    char pad_2e5[0x2e8 - 0x2e5];   // +0x2E5
    TPNL_BTN_PTR(C_tpnl_btn_shape) field_2e8;   // +0x2E8 background shape
    int field_2ec;                 // +0x2EC player color
    int field_2f0;                 // +0x2F0 running total
    char text_2f4[0x100];          // +0x2F4 text buffer (0xFF terminator at +0x3F3)
    int field_3f4;                 // +0x3F4
    int field_3f8;                 // +0x3F8
    char name_3fc[0x5fb - 0x3fc];  // +0x3FC name buffer (0x1FF)
    unsigned char zero_5fb;        // +0x5FB forced terminator
    unsigned char field_5fc;       // +0x5FC enabled flag
    unsigned char field_5fd;       // +0x5FD
    unsigned char field_5fe;       // +0x5FE reset flag
    char pad_5ff[0x600 - 0x5ff];   // +0x5FF..+0x600
    int field_600;                 // +0x600 base value
    char pad_604[0x608 - 0x604];   // +0x604..+0x608
    int field_608;                 // +0x608 tick counter
    unsigned int field_60c;        // +0x60C elapsed threshold
    unsigned int field_610;        // +0x610 last timestamp
    int field_614;                 // +0x614
    int field_618;                 // +0x618
    int field_61c;                 // +0x61C
    int field_620;                 // +0x620

    C_tpnl_btn(int area, int parent, int pal, int f0, int f1, int f2, int shape); // 0x5A5C50
    int M_4A1D10(int x, int y);
    int Type_4AFA00();
    int Id_4AFA10();
    int HelpId_4A21A0();
    void Set_48A850(int v);
    void Sound_4B0EA0(int v);
    void M_4AF4B0(short index, int a, int b);
    void M_4A21B0(int a, int b);
    void M_5A5DD0(char* text);
    void M_5A5D90(int id);
    void M_5A5E10(char* name);
    int M_5A5E50(int x, int y);
    int M_5A5EF0(int x, int y);
    void draw_5A6030();
    int M_5A6680();
    void M_5A6810(int a1);
    void M_5A67D0(int a1);
    void SetFrame_5A6870(int frame);
    void M_4AF980(int v);
    void M_4AF760(int a1, int a2, int a3);   // 0x4AF760 (0x4E6C30)
    void M_4AF4D0(int index, int a, int b);
    void M_4B0E30();
    void M_5A6700(int v);
    void M_5A6720(int count, int total);
    void Set_5A6780();            // +0x2D4 = 0
    void Set_5A6790();            // +0x2D4 = 1
    void M_5A67A0();
    void M_5AED50(int a1);        // pnl_btn 0x5AED50
    void M_5A67B0(int frame);
    void M_5A6830(int frame);
};
