#include "ptrint.h"
// TEditPanel's own fields, +0xF8..+0x173, for the class and its destructor.
    void* hwnd_f8;               // +0xF8
    short maxLen_fc;               // +0xFC
    char pad_fe[0x100 - 0xfe];
    char* text_100;              // +0x100 text buffer
    int textLen_104;                // +0x104 text length
    int field_108;                // +0x108
    PTRINT stock_object_10C;                // +0x10C
    char pad_110[0x114 - 0x110];
    int field_114[6];             // +0x114..+0x12C
    int editStyle_12c;                // +0x12C edit style (7 = multi-line)
    int font_130;                // +0x130 font (HFONT)
    char pad_134[0x138 - 0x134];
    int field_138;                // +0x138
    int field_13c;                // +0x13C
    int field_140;                // +0x140
    int field_144;                // +0x144
    int formatFlags_148;                // +0x148 text format flags
    int field_14c;                // +0x14C
    int field_150;                // +0x150
    int field_154;                // +0x154
    unsigned char array_158[6];   // +0x158..+0x15E
    char pad_15e[0x160 - 0x15e];
    int border_160;                // +0x160
    PTRINT field_164;                // +0x164
    int field_168;                // +0x168
    int field_16C;                // +0x16C
    int field_170;                // +0x170
