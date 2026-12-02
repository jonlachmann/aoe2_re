// C_pnl_txt — recovered 73-slot vtable class (vtable 0x623318). Field
// offsets are provisional until the owning class is fully decompiled.
#pragma once

#include "Function.hpp"

class TDrawAreaHooks;
class TShapeTxt;
class C_pnl_txt_parent;

class C_pnl_txt {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_010(int a1);
    virtual void slot_011();
    virtual void draw_4BC260();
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
    virtual void slot_051();
    virtual void slot_052();
    virtual void slot_053();
    virtual void slot_054();
    virtual void slot_055();
    virtual void slot_056();
    virtual void slot_057();
    virtual void slot_058();
    virtual void slot_059();
    virtual void slot_060();
    virtual void slot_061();
    virtual void slot_062();
    virtual void slot_063();
    virtual void slot_064();
    virtual void slot_065();
    virtual void slot_066();
    virtual void slot_067();
    virtual void slot_068();
    virtual void slot_069(int a1, int a2, short a3, int a4);
    virtual void slot_070();
    virtual void slot_071();
    virtual void slot_072();

    char pad_04[0x0c - 0x04];
    int field_0c;                 // +0x0C x
    int field_10;                 // +0x10 y
    int field_14;                 // +0x14 width
    int field_18;                 // +0x18 height
    char pad_1c[0x20 - 0x1c];
    TDrawAreaHooks* field_20;     // +0x20 draw surface (TDrawArea)
    int field_24[4];              // +0x24 panel rect
    char pad_34[0x38 - 0x34];
    int field_38;                 // +0x38 result
    char pad_3c[0x40 - 0x3c];
    C_pnl_txt_parent* field_40;   // +0x40 parent panel
    char pad_44[0x68 - 0x44];
    int field_68;                 // +0x68
    int field_6c;                 // +0x6C
    int field_70;                 // +0x70
    int field_74;                 // +0x74
    int field_78;                 // +0x78
    char pad_7c[0x8c - 0x7c];
    int field_8c;                 // +0x8C
    char pad_90[0x100 - 0x90];
    short field_100;              // +0x100 start index
    short field_102;              // +0x102 end index
    char pad_104[0x108 - 0x104];
    int field_108;                // +0x108
    char pad_10c[0x15c - 0x10c];
    TShapeTxt* field_15c;         // +0x15C background shape
    short field_160;              // +0x160 shape tile width
    short field_162;              // +0x162 shape tile height
    int field_164;                // +0x164 background mode (1 = fill)
    unsigned char field_168;      // +0x168 fill colour
    char pad_169[0x170 - 0x169];
    unsigned char field_170;      // +0x170 frame colour
    char pad_171[0x188 - 0x171];
    int field_188;                // +0x188 bevel type (0 none, 1..7)
    unsigned char field_18c;      // +0x18C bevel colours 0x18C..0x191
    unsigned char field_18d;
    unsigned char field_18e;
    unsigned char field_18f;
    unsigned char field_190;
    unsigned char field_191;

    void M_4BC360();              // 0x4BC360 draw background
    void M_4BC560();              // 0x4BC560 draw bevel/border
};
