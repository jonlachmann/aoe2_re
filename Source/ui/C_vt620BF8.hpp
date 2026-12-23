// C_vt620BF8 — ui vtable class 0x620BF8 (anchor 0x4734B0). The constructor
// 0x473410 fills +4/+8/+C/+10/+14/+18: a row width, a row count, the flat
// buffer pointer and the per-row pointer array. The destructor bodies 0x4734B0
// and 0x4734D0 are already matched under ad-hoc names in free_ui.cpp.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class C_vt620BF8 {
public:
    virtual void slot_00();

    int row_width_4;                  // +0x04 row width
    int rows_8;                  // +0x08 row count
    int origin_x_c;                  // +0x0C
    int origin_y_10;                 // +0x10
    char* buffer_14;                 // +0x14 flat buffer
    char** row_ptrs_18;                 // +0x18 per-row pointer array
    char pad_1C[PAD(0x24 - 0x1C, 1)];
    unsigned char decay_max_24;          // +0x24 decay ceiling (set by 0x473AA0)

    C_vt620BF8* Init_473410(int a1, int a2, int a3);
    int Fill_473500(int value);
    int FillRect_473710(int x1, int y1, int x2, int y2, char value);
    void SetOrigin_41ADB0(int x, int y);   // COMDAT-folded with RGE_Active_Sprite::M_41ADB0 (+0xC/+0x10)
    int FillRectAt_473820(int x1, int y1, int x2, int y2, int value);   // rect relative to the +0xC/+0x10 origin
    int Max_473AB0();                      // largest cell value
    int Decay_4739A0(int x1, int y1, int x2, int y2, unsigned char amount);
    void Dtor_4734D0();
    void Save_473540(int fd);
    void Load_4735E0(PTRINT fd);
    int Raise_4737A0(int x, int y, unsigned char amount);
    int Lower_473930(int x, int y, unsigned char amount);
    C_vt620BF8* D_4734B0(int flags);   // 0x4734B0 scalar deleting dtor
    void Set_473AA0(unsigned char value);
    int Get_473690(int a1, int a2);
    int Set_4736C0(int a1, int a2, char a3);
};
