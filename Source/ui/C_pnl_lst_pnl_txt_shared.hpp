// C_pnl_lst_pnl_txt_shared.hpp: TU-local records the files ui/C_pnl_lst.cpp, ui/pnl_txt.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// One 0x28-byte line node of the +0xF8 chain.
struct TLstNode {
    char* text_00;                // +0x00 owned text
    char* text_04;                // +0x04 owned second text
    int value_08;                 // +0x08
    int field_0c;                 // +0x0C
    unsigned char colored_10;     // +0x10 own colours set
    char pad_11[3];
    int color_14;                 // +0x14..+0x20 colours
    int color_18;
    int color_1c;
    int color_20;
    TLstNode* next_24;            // +0x24
};
