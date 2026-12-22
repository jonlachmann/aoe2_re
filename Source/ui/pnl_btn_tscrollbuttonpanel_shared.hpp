// pnl_btn_tscrollbuttonpanel_shared.hpp: TU-local records the files ui/pnl_btn.cpp, ui/tscrollbuttonpanel.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// C_pnl_btn_4AF0E0 — the pnl_btn constructor at 0x4AF0E0. Derives from the
// 0x621F6C base object (base ctor 0x4A0270), extends the layout from +0xF8 to
// +0x2D4, installs the pnl_btn vtable 0x6224E4 at +0 and sets +0xF2 = 3. The
// class carries the ctor address in its name so the ctor symbol is comparable.
class C_pnl_btn_4AF0E0 : public C_vt621F6C_4A0270 {
public:
    int field_f8[9];              // +0xF8
    int field_11c[9];             // +0x11C
    int field_140;                // +0x140
    int field_144;                // +0x144
    int state_148;                // +0x148 state
    int display_mode_14c;                // +0x14C display mode
    int field_150;                // +0x150
    int field_154;                // +0x154
    void* state_shapes_158[9];           // +0x158 per-state shapes
    short state_frames_17c[9];           // +0x17C per-state shape frame
    short pad_18e;
    int field_190;                // +0x190
    int field_194;                // +0x194
    int field_198;                // +0x198
    int field_19c;                // +0x19C
    int field_1a0;                // +0x1A0
    char* state_text1_1a4[9];           // +0x1A4 per-state text line 1
    char* state_text2_1c8[9];           // +0x1C8 per-state text line 2
    int field_1ec;                // +0x1EC
    int field_1f0;                // +0x1F0
    int field_1f4;                // +0x1F4
    int field_1f8;                // +0x1F8
    int field_1fc;                // +0x1FC
    short field_200;              // +0x200
    short field_202;              // +0x202
    int field_204;                // +0x204
    int field_208;                // +0x208
    short field_20c;              // +0x20C
    short pad_20e;
    int field_210;                // +0x210
    int text_color_214[9];             // +0x214 text colour
    int shadow_color_238[9];             // +0x238 shadow colour
    int highlight_text_color_25c[9];             // +0x25C highlight text colour
    int highlight_shadow_color_280[9];             // +0x280 highlight shadow colour
    int field_2a4;                // +0x2A4
    int field_2a8;                // +0x2A8
    int field_2ac;                // +0x2AC
    int field_2b0;                // +0x2B0
    int field_2b4;                // +0x2B4
    int bevel_style_2b8;                // +0x2B8 bevel style
    unsigned char bevel_colors_2bc[6];   // +0x2BC bevel colours
    short pad_2c2;
    int field_2c4;                // +0x2C4
    int field_2c8;                // +0x2C8
    int field_2cc;                // +0x2CC
    unsigned char field_2d0;      // +0x2D0

    C_pnl_btn_4AF0E0();
};
