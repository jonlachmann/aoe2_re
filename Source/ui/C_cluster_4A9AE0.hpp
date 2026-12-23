// C_cluster_4A9AE0 — the 0x24-byte bitmap object (functions 0x4A9AE0..0x4A9F30,
// bodies in ui/C_pnl_pic.cpp; formerly the TU-local view T4B83D0Obj210). Owned
// at TPicturePanel +0x210, at RGE_Scenario +0x19F0 (view T623E5C19F0) and at the
// victory screen +0x804. 0x4A9F20 (row pitch, S4A9F20 in ui/free_ui.cpp) is a
// method of the same object.
#pragma once
#include "ptrint.h"

class TDrawArea;

class C_cluster_4A9AE0 {
public:
    PTRINT buffer_00;                 // +0x00 bitmap handle / buffer
    PTRINT bmi_04;                 // +0x04 header + palette (0x428 bytes)
    PTRINT rows_08;                 // +0x08 pixel rows
    PTRINT detail_0c;                 // +0x0C 0x18-byte detail record (0x446090)
    int mode_10;                 // +0x10 mode (2 = heap buffer)
    int width_14;                 // +0x14 width
    int height_18;                 // +0x18 height
    short field_1c;               // +0x1C sign word
    short field_1e;
    int field_20;                 // +0x20

    C_cluster_4A9AE0* Init_4A9AE0(PTRINT a1, int a2, int a3, PTRINT a4, int a5);
    C_cluster_4A9AE0* Init_4A9B30(int a1, int a2);   // load from fd a1
    void Destroy_4A9CA0();                                  // release
    void Save_4A9D00(int fd);
    void Load_4A9D80(PTRINT a1, int a2, int a3, PTRINT a4, int a5);
    void Draw_4A9F30(TDrawArea* dst, int x, int y, int a4, int a5);
};
