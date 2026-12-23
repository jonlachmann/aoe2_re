// The fields of TRIBE_Panel_Timeline from its first own one on, written once for the class, its constructor
// and its destructor.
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
    int field_130;                 // +0x130 (ctor 2)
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
    TShape* shape_164;       // +0x164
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
