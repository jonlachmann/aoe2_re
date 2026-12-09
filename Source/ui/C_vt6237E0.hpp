// C_vt6237E0 — vtable class 0x6237E0. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once

#include "Function.hpp"

// 0x34-byte player/land record (array at +0x44, count at +0x1460).
struct S6237E0Land {
    int size_00;
    int f_04;
    int x_08;
    int y_0c;
    char pad_10[0x18 - 0x10];
    unsigned char team_18;
    char pad_19[0x20 - 0x19];
    int f_20;
    int f_24;
    int f_28;
    int f_2c;
    char pad_30[0x34 - 0x30];
};

// 0x2C-byte terrain record (array at +0x147C, count at +0x2580).
struct S6237E0Terrain {
    int f_00;
    int f_04;
    int type_08;
    int f_0c;
    char pad_10[0x1c - 0x10];
    int f_1c;
    char pad_20[0x2c - 0x20];
};
// 0x18-byte elevation record (array at +0x4798, count at +0x50E0).
struct S6237E0Elev {
    int f_00;
    char pad_04[0x18 - 0x04];
};
// 0x48-byte map type record (list at +0x571C, count at +0x5718).
struct S6237E0Map {
    char pad_00[0x20];
    int terrain_pct_20;
    char pad_24[0x48 - 0x24];
};

class C_vt6237E0 {   // random-map land generator base
public:
    void* vtbl_00;
    char pad_04[0x0c - 0x04];
    int map_0c;
    char pad_10[0x14 - 0x10];
    int w_14;
    int h_18;
    char pad_1c[0x38 - 0x1c];
    int f_38;
    int type_3c;
    int f_40;
    S6237E0Land land_44[99];
    int land_count_1460;
    unsigned char b_1464;
    char pad_1465[3];
    int f_1468;
    int f_146c;
    int f_1470;
    int f_1474;
    char pad_1478[0x147c - 0x1478];
    S6237E0Terrain terr_147c[99];
    int terr_count_2580;
    char pad_2584[0x4798 - 0x2584];
    S6237E0Elev elev_4798[99];
    int elev_count_50e0;
    char pad_50e4[0x5718 - 0x50e4];
    int map_count_5718;
    S6237E0Map* maps_571c;

    C_vt6237E0* D_4C0F70(int flags);   // 0x4C0F70 scalar deleting dtor (slot 0)
    void M_4C1910(int a1);             // slot 8
    void M_4C2050();                   // slot 0xC
    void M_4C2360();                   // slot 0x14
    C_vt6237E0* Ctor_4C0AE0(int a1, int a2, int a3, int a4);   // 0x4C0AE0 ctor
    char M_4C14B0(int a1, int a2, char a3, int a4, char a5);
};
