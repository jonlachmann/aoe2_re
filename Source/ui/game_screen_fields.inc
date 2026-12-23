// The game screen's own fields, +0x7E4..+0x181B, for TRIBE_Screen_Game, its constructor (0x4D70C0) and
// its destructor (0x4D9B10). The includer names the panel types it works with (GS_*); they are undefined
// again at the end.
    int f_7e4;  // +0x7E4
    int f_7e8;  // +0x7E8
    int f_7ec;  // +0x7EC
    int f_7f0[5];  // +0x7F0
    int f_804[5];  // +0x804
    char pad_818[0x14];
    int mode_82c;                 // +0x82C map mode (0x4E34C0)
    int arr_830[250];             // +0x830 reset table (1000 bytes)
    int field_c18;                // +0xC18
    int arr_c1c[250];             // +0xC1C reset table (1000 bytes)
    int field_1004;               // +0x1004
    TShape* shape_1008;     // +0x1008 background shape (0x4E1AC0)
    TShape* shape_100c;     // +0x100C
    TShape* shape_1010;     // +0x1010
    TShape* shape_1014;     // +0x1014
    TShape* shape_1018;     // +0x1018
    TShape* shape_101c;                // +0x101C
    TShape* research_shape_1020;                    // +0x1020 research button shape (0x4E6C30)
    TShape* train_shape_1024;                    // +0x1024 train button shape
    TShape* arr_1028[5];          // +0x1028 building icons by interface style (0x4E68A0)
    char pad_103c[0x1040 - 0x103c];
    TShape* btn_bg_shape_1040;                    // +0x1040 button background shape
    TShape* flashShape_1044;       // +0x1044 (0x4E6480 button value)
    TShape* shape_1048;     // +0x1048 btnmisc.shp
    TShape* shape_104c;                // +0x104C (0x4E4CE0 button shape)
    TShape* shape_1050;     // +0x1050 overlay shape (0x4E1AC0)
    TShape* shape_1054;     // +0x1054 ovl2.shp score-row icons (0x4E03B0)
    TShape* shape_1058;     // +0x1058 button shapes for 800 wide
    TShape* shape_105c;     // +0x105C 1024
    TShape* shape_1060;     // +0x1060 1280
    GS_VIEW* view_1064;         // +0x1064
    GS_MAP* map_1068;          // +0x1068
    GS_PNL* pnl_106c;          // +0x106C
    GS_PNL* pnl_1070;          // +0x1070
    GS_BTN* btn_1074[29];  // +0x1074
    GS_BTN* pnl_10e8;      // +0x10E8
    GS_BTN_10EC* pnl_10ec;          // +0x10EC
    GS_BTN* pnl_10f0;      // +0x10F0
    GS_BTN* pnl_10f4;
    GS_BTN* pnl_10f8;
    GS_BTN* pnl_10fc;
    GS_BTN* pnl_1100;
    GS_BTN* pnl_1104;
    void* pnl_1108;               // +0x1108
    TShape *shape_110c;  // +0x110C aka f_110c
    int f_1110;  // +0x1110
    char pad_1114[0x4];
    GS_PNL* pnl_1118;          // +0x1118
    GS_PNL* pnl_111c;          // +0x111C
    GS_PNL* pnl_1120;          // +0x1120
    GS_PNL_1124* pnl_1124;      // +0x1124
    GS_MSG* pnl_1128;          // +0x1128
    char pad_112c[0x1130 - 0x112c];
    GS_PNL* pnl_1130;          // +0x1130
    GS_PNL* pnl_1134;          // +0x1134
    GS_TIM* pnl_1138;          // +0x1138 (0x4E84C0)
    GS_TIM* pnl_113c[10];      // +0x113C player score rows (0x4E0110)
    GS_MSG* pnl_1164;
    GS_MSG* pnl_1168;
    GS_MSG* pnl_116c;
    GS_MSG* pnl_1170;
    GS_MSG* pnl_1174;
    GS_MSG* pnl_1178;
    GS_MSG* chat_117c[8];          // +0x117C chat lines (0x4E82B0)
    int chat_n_119c;              // +0x119C chat line count
    GS_OVL* ovl_11a0;     // +0x11A0 (0x4DF1A0)
    GS_TXT* pnl_11a4;          // +0x11A4 (0x4DF830 age/attr label)
    GS_PNL* pnl_11a8;          // +0x11A8
    GS_TXT* pnl_11ac;          // +0x11AC (0x4E30C0)
    GS_MSG* rows_11b0[15];     // +0x11B0 unit-count rows, filled from [14] down (0x4E0A40)
    char pad_11ec[0x11f4 - 0x11ec];
    GS_MSG* pnl_11f4[3];       // +0x11F4
    GS_WORLD* game_1200;        // +0x1200
    unsigned interval_1204;       // +0x1204
    unsigned last_1208;           // +0x1208
    unsigned interval_120c;       // +0x120C
    unsigned last_1210;           // +0x1210
    PTRINT player_1214;              // +0x1214
    short val_1218;               // +0x1218
    char pad_121a[0x121c - 0x121a];
    SRec1224* records_121c;              // +0x121C record list (0x4E6C30)
    SRec1224* records_1220;              // +0x1220 record list (0x4DCBF0)
    SRec1224* records_1224;              // +0x1224 record list (0x4E68A0)
    void* rec_1228;               // +0x1228
    short count_122c;             // +0x122C
    short count_122e;             // +0x122E (+0x1220 count)
    short count_1230;             // +0x1230 (+0x121C count)
    short f_1232;  // +0x1232
    short f_1234;  // +0x1234
    char pad_1236[0x92];
    unsigned interval_12c8;       // +0x12C8 terrain-music check interval
    unsigned last_12cc;           // +0x12CC
    int playing_12d0;             // +0x12D0
    unsigned start_12d4;          // +0x12D4
    int tip_x_12d8;               // +0x12D8
    int tip_y_12dc;               // +0x12DC
    unsigned tip_time_12e0;       // +0x12E0
    int tip_shown_12e4;           // +0x12E4
    void* help_obj_12e8;          // +0x12E8 panel under the cursor
    int help_12ec;                // +0x12EC
    int help_12f0;                // +0x12F0
    int help_mode_12f4;           // +0x12F4
    int help_id_12f8;             // +0x12F8
    int help_12fc;                // +0x12FC
    int help_page_1300;           // +0x1300
    int help_1304;                // +0x1304
    char help_text_1308[0x400];   // +0x1308
    int f1708;                    // +0x1708
    int civ_170c;                 // +0x170C interface style in use
    int width_1710;               // +0x1710 screen width it was built for
    unsigned time_1714;           // +0x1714
    int pending_1718;             // +0x1718
    int chat_shown_171c;          // +0x171C chat lines in use (0x4DC860)
    unsigned interval_1720;       // +0x1720
    unsigned last_1724;           // +0x1724
    int f_1728;  // +0x1728
    unsigned f_172c;  // +0x172C
    int f1730;                    // +0x1730
    int mapmode_1734;             // +0x1734 (0x4E34C0)
    int f_1738;  // +0x1738
    int f_173c;  // +0x173C
    int f_1740;  // +0x1740
    int f_1744;  // +0x1744
    int f_1748;  // +0x1748
    int f_174c;  // +0x174C
    int f_1750;  // +0x1750
    int f_1754;  // +0x1754
    int f_1758;  // +0x1758
    int cheat_len_175c;           // +0x175C typed cheat length (0x4DCBF0)
    char cheat_1760[0x34];        // +0x1760 typed cheat text
    int f1794;                    // +0x1794
    unsigned interval_1798;       // +0x1798
    unsigned last_179c;           // +0x179C
    int f17a0;                    // +0x17A0
    int over_17a4;                // +0x17A4
    int won_17a8;                 // +0x17A8
    GS_SOUND* sound_17ac;      // +0x17AC
    unsigned time_17b0;           // +0x17B0 last speed change (0x4E3140)
    unsigned time_17b4;           // +0x17B4 last 0x4E3850 run
    char f17b8;                   // +0x17B8 (0x4DB730: run 0x4E6430)
    char pad_17b9[0x17bc - 0x17b9];
    unsigned last_toggle_17bc;               // +0x17BC last 0x4E6430 toggle
    unsigned flash_17c0;          // +0x17C0 last button flash (0x4E6480)
    PTRINT f17c4;                    // +0x17C4
    int chat_end_17c8;            // +0x17C8 scrolled to the end (0x4E82B0)
    int chat_reset_17cc;          // +0x17CC
    int f_17d0;                   // +0x17D0
    int chat_last_17d4;           // +0x17D4 newest chat line
    int f_17d8;  // +0x17D8
    int f_17dc;  // +0x17DC
    int chat_pos_17e0;            // +0x17E0 first shown chat line
    unsigned char chat_jump_17e4; // +0x17E4
    char pad_17E5[0x3];
    int f_17e8;  // +0x17E8
    int last_idle_vill_17ec;                    // +0x17EC last idle villager id (0x4E7A80)
    int last_idle_mil_17f0;                    // +0x17F0 last idle military id (0x4E7CA0)
    int f_17f4;  // +0x17F4
    char f_17f8;  // +0x17F8
    unsigned char field_17f9;   // +0x17F9
    unsigned char field_17fa;   // +0x17FA
    char pad_17FB[0x1];
    int f_17fc;  // +0x17FC
    unsigned f_1800;  // +0x1800
    int track_1804;               // +0x1804 terrain music track id
    int f_1808;  // +0x1808
    unsigned char f_180c;  // +0x180C
    unsigned char f_180d;  // +0x180D
    unsigned char f_180e;  // +0x180E
    char pad_180F[0x5];
    int f1814;                    // +0x1814
    int f1818;                    // +0x1818
#undef GS_VIEW
#undef GS_MAP
#undef GS_PNL
#undef GS_BTN
#undef GS_BTN_10EC
#undef GS_PNL_1124
#undef GS_TIM
#undef GS_OVL
#undef GS_TXT
#undef GS_WORLD
#undef GS_SOUND
#undef GS_MSG
