#include "ptrint.h"
// TTextPanel's own fields, +0xF8..+0x1A7. Included inside every class that is a
// text panel (TTextPanel, TListPanel, TInputPanel and the constructor view), so
// all of them have one layout whatever the pointer size. The four font handles
// at +0x108 are walked as an int array. The includer declares TTextLine,
// TPanel and TShape first.
    TTextLine* lines_f8;               // +0xF8
    short lineCount_fc;               // +0xFC
    short visibleLines_fe;               // +0xFE
    short topLine_100;              // +0x100 start index
    short bottomLine_102;              // +0x102 end index
    short curLine_104;              // +0x104
    short field_106;              // +0x106
    PTRINT font_108;                   // +0x108 font
    int field_10c;                // +0x10C
    int field_110;                // +0x110
    int field_114;                // +0x114
    PTRINT field_118;                // +0x118
    int lineHeight_11c;                // +0x11C
    int field_120;                // +0x120
    int field_124;                // +0x124
    int field_128;                // +0x128 (default 7)
    int field_12c;                // +0x12C
    int field_130;                // +0x130 (default 2)
    int field_134;                // +0x134 (default 2)
    int textColor_138;                // +0x138 (default 0xFFFFFF)
    int shadowColor_13c;                // +0x13C
    int field_140;                // +0x140 (default 0xFFFF)
    int field_144;                // +0x144
    TPanel* scrollbar_148;             // +0x148 value source (S5C07A0, 0x4BA530)
    int field_14c;                // +0x14C
    short field_150;              // +0x150
    char pad_152[0x154 - 0x152];
    int field_154;                // +0x154
    int row_height_158;                // +0x158
    TShape* bgShape_15c;      // +0x15C background shape
    short bgTileW_160;              // +0x160 shape tile width
    short bgTileH_162;              // +0x162 shape tile height
    int bgMode_164;                // +0x164 background mode (1 = fill)
    unsigned char fillColor_168;      // +0x168 fill colour (default 0xFF)
    char pad_169[0x16c - 0x169];
    int field_16c;                // +0x16C
    unsigned char frameColor_170;      // +0x170 frame colour
    char pad_171[0x174 - 0x171];
    int sorted_174;                 // +0x174
    int field_178;                // +0x178
    int field_17c;                // +0x17C
    PTRINT field_180;                // +0x180
    int field_184;                // +0x184
    int bevelType_188;                // +0x188 bevel type (0 none, 1..7)
    unsigned char bevelColor0_18c;      // +0x18C bevel colours 0x18C..0x191
    unsigned char bevelColor1_18d;
    unsigned char bevelColor2_18e;
    unsigned char bevelColor3_18f;
    unsigned char bevelColor4_190;
    unsigned char bevelColor5_191;
    char pad_192[0x194 - 0x192];
    PTRINT gdiObject_194;                // +0x194
    int borderWidth_198;                // +0x198
    int mode_19c;                // +0x19C
    char pad_1a0[0x1a4 - 0x1a0];
    int field_1a4;                // +0x1A4
