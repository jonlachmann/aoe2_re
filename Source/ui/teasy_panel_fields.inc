// The fields TEasy_Panel adds to TPanel, from +0xF8 to +0x7E3 (sizeof 0x7E4), written once.
    int design_w_F8;                 // +0xF8
    int design_h_FC;                 // +0xFC
    char name_100[0x103];         // +0x100 background picture name (0x4A33C0)
    unsigned char terminator_203;      // +0x203 terminator
    int bg_id_204;                // +0x204 background picture id
    TShape* bg_pic_208;      // +0x208 background picture (normal)
    TShape* bg_pic_alt_20C;      // +0x20C background picture (alternate)
    PTRINT palette_210;                // +0x210 cached palette (0x49FB60/0x49FE00)
    char name_214[0x104];         // +0x214 alternate picture name (0x4A38A0)
    int alt_bg_id_318;                // +0x318 alternate picture id
    int bg_mode_31C;                // +0x31C background mode: 0 at pos, 1 centred, 2 tiled
    int draw_fill_320;                // +0x320 fill/bevel enable
    int draw_bevel_324;                // +0x324 bevel enable
    unsigned char bevel_colors_328[6];   // +0x328 bevel colours
    char pad_32E[0x330 - 0x32E];
    int btn_color0_330;                // +0x330 button colour pair 0
    int btn_color0b_334;                // +0x334
    int btn_color1_338;                // +0x338 button colour pair 1
    int btn_color1b_33C;                // +0x33C
    int btn_color2_340;                // +0x340 button colour pair 2
    int btn_color2b_344;                // +0x344
    int text_color_348;                // +0x348 text colour pair
    int text_color2_34C;                // +0x34C
    int text_style_350;                // +0x350 text style
    char name_354[0x104];         // +0x354 button shape name (0x4A39F0)
    int btn_shape_id_458;                // +0x458 button shape id
    T4A3A50Shape* btn_shape_45C;                // +0x45C button shape (0x4A4010/0x4A4270)
    PTRINT bg_remap_460;                // +0x460 remap table for the background
    int shade_id_464;                // +0x464
    unsigned char fill_color_468;      // +0x468 fill colour (normal)
    unsigned char fill_color_alt_469;      // +0x469 fill colour (alternate)
    char pad_46A_2[0x2];
    int f_46c;  // +0x46C
    unsigned char modal_470;      // +0x470 modal flag (the game screen 0x4E2C00)
    char pad_471[0x474 - 0x471];
    int field_474;                // +0x474 (0x4A3710)
    PTRINT edit_color_478;                // +0x478 edit colour pair (0x4A4CE0)
    int edit_color2_47C;                // +0x47C
    T4A2F90Shape* bg_shape_480;      // +0x480 background shape
    int info_arg_484;                // +0x484 last argument of the setup (0x4A23E0)
    int saved_hot_rect_488;                // +0x488 mouse hot rect state while busy (0x4A61E0)
    int f_48c;                // +0x48C (0x4A6510)
    class TPanel* help_panel_490;      // +0x490 panel that shows the help text (0x4A6500)
    int help_count_494;                // +0x494 entries used in the three tables below
    class TPanel* help_child_498[70];  // +0x498 child under the mouse
    int help_text_5b0[70];             // +0x5B0 its help string
    int help_sound_6c8[70];            // +0x6C8 its sound
    class TPanel* help_current_7e0;    // +0x7E0 child whose help is shown
