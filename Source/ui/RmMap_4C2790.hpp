// RmMap_4C2790 - the random-map tile grid as the 0x4C2790 terrain check reads
// it: rows +0x10, width +0x14, height +0x18; 0x1C-byte tiles. Check_4C2790 is
// matched in ui/C_cluster_4BF6B0.cpp and called from ui/C_vt6236D0.cpp.
#pragma once

struct RmTile_4C2790 {
    char pad0[4];
    unsigned char b4;   // +4
    unsigned char terrain_5;   // +5 terrain
    unsigned char elevation_6;   // +6 elevation
    char pad7[PAD(0x1c - 7, 33)];
};
class RmMap_4C2790 {
public:
    char pad0[0x10];
    RmTile_4C2790** rows; // +0x10
    NPAD(14, 4)
    int w;                // +0x14
    int h;                // +0x18
    unsigned char Check_4C2790(unsigned char terr, int x, int y, int radius, unsigned char need, unsigned char minElev);
};
