// S4AGetBulk — shared accessor view (bodies: 0x4A21A0 panel base and the
// 0x4A3CB0..0x4A3D30 panel_ez getters in ui/C_vt621F6C.cpp, 0x4AD430 player
// +0x154 flag in ui/S4ACC60.cpp).
#pragma once

class S4AGetBulk {
public:
    int Get_4A21A0();
    char* Get_4A3CB0();
    int Get_4A3CC0();
    int Get_4A3CD0();
    int Get_4A3CE0();
    int Get_4A3D10();
    char* Get_4A3D20();
    int Get_4A3D30();
    unsigned char Get_4AD430();
};
