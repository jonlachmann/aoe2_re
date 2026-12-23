// The fields of TRIBE_Panel_Inven from its first own one on, written once for the class, its constructor
// and its destructor.
    class TShape* shape_f8;    // +0xF8 "resico.shp"
    C_tpnl_inv_Player* player_fc;   // +0xFC
    float res_cache_100;               // +0x100 cached resources
    float res_cache_104;               // +0x104
    float res_cache_108;               // +0x108
    float res_cache_10c;               // +0x10C
    float res_cache_110;               // +0x110
    float res_cache_114;               // +0x114
    float res_cache_118;               // +0x118
    unsigned long last_poll_11c;       // +0x11C last poll time
    unsigned long poll_interval_120;       // +0x120 poll interval
    int font_124;                 // +0x124 font handle
    int text_color_128;                 // +0x128 text colour (0x5A6E80)
    int shadow_color_12c;                 // +0x12C shadow colour (0x5A6E80)
    unsigned char row_on_130[7];   // +0x130..+0x136 row-draw flags (0x5A6B60)
    char pad_137;
    unsigned long last_blink_138;       // +0x138 last blink time
    char blink_13c;                // +0x13C blink enabled
    char blink_phase_13d;                // +0x13D blink phase
    char pad_13E[0x2];
    int rect_140[5][4];  // +0x140
    class TShape* row_draw_190;  // +0x190 "pocap.shp" (drawn by 0x51EFF0)
