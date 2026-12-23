// C_vt6230B0 — vtable class 0x6230B0 (ui region). Its constructor 0x4B9D20
// writes vtable 0x6230B0 and the two +0x1C8/+0x1CC flags; slot +0x00C forwards
// four arguments through one shared body (0x4B9E00).
#pragma once

#include "Function.hpp"
#include "ui/C_pnl_scbr.hpp"

class C_vt6230B0 : public TScrollBarPanel {
public:
    void SetPos_4B9E00(int a1, int a2, int a3, int a4);

    int field_1c8;                // +0x1C8
    int field_1cc;                // +0x1CC

    C_vt6230B0* Init_4B9D20();
    int Setup14_4B9D80(PTRINT a1, PTRINT a2, int a3, int a4, int a5, int a6, PTRINT a7,
                 PTRINT a8, int a9, int a10, int a11, int a12, int a13,
                 int a14);
    void Draw_4B9F60();                // 0x4B9F60 forwards to DrawAll_4B9600
    C_vt6230B0* D_4B9D50(int flags);   // 0x4B9D50 scalar deleting dtor
};
