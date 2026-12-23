// The fields of TRIBE_Panel_Time from its first own one on, written once for the class, its constructor
// and its destructor.
    PTRINT font_f8;                   // +0xF8 font
    int color_fc;                  // +0xFC color
    int shade_100;                 // +0x100 shade
    int display_mode_104;                 // +0x104 display mode
    int shown_mode_108;            // +0x108 mode last rendered (0x5ACDD0)
    int icon_state_10c;                 // +0x10C icon state (1/2)
    int shown_icon_110;            // +0x110 icon state last rendered
    int field_114;                 // +0x114 (ctor 0)
    C_tpnl_tim_Clock* clock_118;   // +0x118
    C_tpnl_tim_Player* player_11c;  // +0x11C
    unsigned long start_time_120;       // +0x120 start time
    int cur_value_124;                 // +0x124 current value
    int shown_value_128;                 // +0x128 shown value
    unsigned draw_value_12c;       // +0x12C value to draw (rounded to 5 unless icon state 1)
    unsigned shown_draw_130;       // +0x130 value last rendered (default -1)
    PTRINT old_draw_134;                 // +0x134 old draw handle (released via 0x61C098)
    TDrawArea* draw_area_138;      // +0x138 owned 0x208 draw area
    int rect_x_13c;                 // +0x13C rect x
    int rect_y_140;                 // +0x140 rect y
    int rect_w_144;                 // +0x144 rect w
    int rect_h_148;                 // +0x148 rect h
    int rect_14c[4];               // +0x14C copied rect
    C_tpnl_tim_Rect rect_15c;      // +0x15C (0x5ACC00)
    int cached_16c;                // +0x16C image buffer holds the current text
    int edge_x_170;                 // +0x170 run edge x (default -1)
    int edge_y_174;                 // +0x174 run edge y (default -1)
