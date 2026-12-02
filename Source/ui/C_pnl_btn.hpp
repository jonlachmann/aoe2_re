// C_pnl_btn — recovered panel-button class (skeleton: Source/skeleton/ui/
// C_pnl_btn_<vtable>.h). This TU carries the 3 byte-verified methods. Only the
// virtual slot used by 0x4AF8D0 (+0x20) is declared; fields start at +4.
#pragma once

#include "Function.hpp"

class C_pnl_btn {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot02_4A0750(int a1, int a2, int a3, int a4);
    virtual void slot03_4AF9D0(int a, int b, int c, int d);
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual int Vat_20(int v);
    virtual void slot_09();
    virtual void slot10_4AFAC0_pre(int a1);   // +0x28, called with 0 before drawing
    virtual void slot11_4AFAC0_post();        // +0x2C, called after drawing
    virtual void draw_4AFAC0();               // +0x30 (pnl_btn::draw)
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28();
    virtual void s29(); virtual void s30(); virtual void s31(); virtual void s32();
    virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36();
    virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40();
    virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44();
    virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48();
    virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52();
    virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56();
    virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60();
    virtual void SetState_F4(short v);        // +0xF4
    virtual int HitTest_F8(int x, int y);     // +0xF8

    char pad_04[0x0c - 4];
    int field_0c;                 // +0x0C x
    int field_10;                 // +0x10 y
    int field_14;                 // +0x14 width
    int field_18;                 // +0x18 height
    char pad_1c[0x20 - 0x1c];
    int field_20;                 // +0x20 subobject pointer (draw area)
    char field_24[0x38 - 0x24];   // +0x24 render rect
    int field_38;                 // +0x38 redraw flag
    char pad_3c[0x40 - 0x3c];
    struct C_pnl_btn_parent* field_40; // +0x40 parent panel
    char pad_44[0x68 - 0x44];
    int field_68;                 // +0x68
    int field_6c;                 // +0x6C
    int field_70;                 // +0x70
    char pad_74[0x78 - 0x74];
    int field_78;                 // +0x78
    char pad_7c[0x8c - 0x7c];
    int field_8c;                 // +0x8C clip region
    char pad_90[0xf3 - 0x90];
    unsigned char field_f3;       // +0xF3 background colour
    char pad_f4[0xf8 - 0xf4];
    int field_f8[9];              // +0xF8 per-state notify id 1
    int field_11c[9];             // +0x11C per-state notify id 2
    int field_140;                // +0x140 override notify id 1
    int field_144;                // +0x144 override notify id 2
    int field_148;                // +0x148 state
    int field_14c;                // +0x14C display mode
    int field_150;                // +0x150
    int field_154;                // +0x154
    struct S51EB90* field_158[9]; // +0x158 per-state shapes
    short field_17c[9];           // +0x17C per-state shape frame
    char pad_18e[0x190 - 0x18e];
    int field_190;                // +0x190 centre the shape
    int field_194;                // +0x194 shape x offset
    int field_198;                // +0x198 shape y offset
    char pad_19c[0x1a0 - 0x19c];
    int field_1a0;                // +0x1A0
    char* field_1a4[9];           // +0x1A4 per-state text line 1
    char* field_1c8[9];           // +0x1C8 per-state text line 2
    int field_1ec;                // +0x1EC text centre x (-1 = width/2)
    int field_1f0;                // +0x1F0 text centre y (-1 = height/2)
    int field_1f4;                // +0x1F4 font
    char pad_1f8[0x1fc - 0x1f8];
    int field_1fc;                // +0x1FC text height
    short field_200;              // +0x200 state count
    short field_202;              // +0x202
    int field_204;                // +0x204
    void* field_208;              // +0x208 owned block released by 0x4AF270
    char pad_20c[0x210 - 0x20c];
    int field_210;                // +0x210 press time
    int field_214[9];             // +0x214 text colour
    int field_238[9];             // +0x238 shadow colour
    int field_25c[9];             // +0x25C highlight text colour
    int field_280[9];             // +0x280 highlight shadow colour
    int field_2a4;                // +0x2A4
    int field_2a8;                // +0x2A8
    char pad_2ac[0x2b8 - 0x2ac];
    int field_2b8;                // +0x2B8 bevel style 1..4
    unsigned char field_2bc[6];   // +0x2BC bevel colours
    char pad_2c2[0x2c4 - 0x2c2];
    int field_2c4;                // +0x2C4 active message object
    int field_2c8;                // +0x2C8

    void Hook_4A0630(int a, int b, int c, int d);   // unresolved callee at 0x4A0630
    int Hook_4A0CD0(int a1, int a2, int a3, int a4); // unresolved callee at 0x4A0CD0
    void Hook_4B0C30(int a1);     // 0x4B0C30 notify parent / post WM_COMMAND
    int Hook_4A16C0(int a1, int a2, int a3, int a4, int a5);
    void Hook_4A1C70();
    void Hook_4A1CD0();
    void M_4AF870();
    int M_4B0390(int a1, int a2, int a3, int a4, int a5);
    int M_4B0430(int a1, int a2, int a3, int a4);
    int M_4B0590(int a1, int a2, int a3, int a4);
    void M_4B0E30();

    void M_4AF8D0(short v);
    void M_4AF270();              // 0x4AF270 release per-state text lines and +0x208
    int M_4AF8F0(int v);
    int Get_4AF9F0();
    void GetColors_4AFA60(short index, int* color, int* shadow);
    int GetText_4AFA20(short index, char** line1, char** line2);
    void M_4AF980(int disabled);
    void M_4B0EE0();
    int M_5C6880(int a, int b, int c, int d);
    int M_4B0AE0(int a1, int a2, int a3, int a4);
};
