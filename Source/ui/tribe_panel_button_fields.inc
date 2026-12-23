// TRIBE_Panel_Button's own fields, +0x2D4..+0x623, for the class and its constructor.
    unsigned char field_2d4;       // +0x2D4
    int count_mode_2d8;                 // +0x2D8 count mode
    int count_2dc;                 // +0x2DC count
    int total_2e0;                 // +0x2E0 total (0x5A6720)
    unsigned char field_2e4;       // +0x2E4 (100 = plain pnl_btn draw)
    class TShape* bg_shape_2e8;   // +0x2E8 background shape
    int player_color_2ec;                 // +0x2EC player color
    int running_total_2f0;                 // +0x2F0 running total
    char text_2f4[0x100];          // +0x2F4 text buffer (0xFF terminator at +0x3F3)
    int field_3f4;                 // +0x3F4
    int field_3f8;                 // +0x3F8
    char name_3fc[0x5fb - 0x3fc];  // +0x3FC name buffer (0x1FF)
    unsigned char zero_5fb;        // +0x5FB forced terminator
    unsigned char enabled_5fc;       // +0x5FC enabled flag
    unsigned char field_5fd;       // +0x5FD
    unsigned char reset_5fe;       // +0x5FE reset flag
    int base_frame_600;                 // +0x600 base value
    int field_604;                 // +0x604
    int tick_count_608;                 // +0x608 tick counter
    unsigned int elapsed_threshold_60c;        // +0x60C elapsed threshold
    unsigned int last_time_610;        // +0x610 last timestamp
    int field_614;                 // +0x614
    int field_618;                 // +0x618
    int field_61c;                 // +0x61C
    int running_total_620;                 // +0x620
