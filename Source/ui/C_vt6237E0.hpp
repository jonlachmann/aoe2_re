// RGE_RMM_Database_Module — vtable class 0x6237E0. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// 0x34-byte player/land record (array at +0x44, count at +0x1460).
struct S6237E0Land {
    int size_00;
    int f_04;
    int x_08;
    int y_0c;
    int f_10;                     // +0x10 (map land record +0x0C)
    int f_14;                     // +0x14 (map land record +0x08)
    unsigned char team_18;
    char pad_19[0x1c - 0x19];
    int f_1c;                     // +0x1C (map land record +0x28)
    int left_20;
    int top_24;
    int right_28;
    int bottom_2c;
    unsigned char b_30;           // +0x30
    char pad_31[0x34 - 0x31];
};

// 0x2C-byte terrain record (array at +0x147C, count at +0x2580).
struct S6237E0Terrain {
    int f_00;
    int f_04;
    int type_08;
    int f_0c;
    int f_10;
    int f_14;
    int f_18;
    int f_1c;
    char pad_20[0x2c - 0x20];
};
// 0x10-byte placement point (lists at +0x2584 and +0x4164).
struct S6237E0Pt {
    int x_00;
    int y_04;
    int a_08;
    int b_0c;
};
// 0x38-byte generator spot (array at +0x2BB8, count at +0x4160).
struct S6237E0Spot {
    int f_00;
    int f_04;
    unsigned char b_08;
    unsigned char b_09;
    char pad_0a[2];
    int f_0c;
    int f_10;
    int f_14;
    int f_18;
    int f_1c;
    int f_20;
    int f_24;
    int f_28;
    int f_2c;
    char pad_30[0x38 - 0x30];
};
// Map type record arrays (0x4C0F90 loads them).
struct S6237E0MapLand {           // 0x2C bytes at map record +0x2C
    int f_00;
    unsigned char b_04;           // +0x04 land terrain
    char pad_05[0x08 - 0x05];
    int f_08;                     // +0x08
    int f_0c;                     // +0x0C
    unsigned char b_10;           // +0x10 team (b_1d == 1)
    unsigned char b_11;           // +0x11 (0x4C0AE0 reads it)
    char pad_12[0x14 - 0x12];
    int f_14;                     // +0x14
    int f_18;                     // +0x18
    unsigned char b_1c;           // +0x1C land percent
    unsigned char b_1d;           // +0x1D per-player land (1: own team)
    char pad_1e[0x20 - 0x1e];
    int f_20;
    int f_24;
    int f_28;                     // +0x28
};
struct S6237E0MapTerr {           // 0x18 bytes at map record +0x34
    int f_00;
    int f_04;
    int f_08;
    int f_0c;
    int f_10;
    int f_14;
};
struct S6237E0MapSpot {           // 0x2C bytes at map record +0x3C
    int f_00;
    int f_04;
    unsigned char b_08;
    unsigned char b_09;
    char pad_0a[2];
    int f_0c;
    int f_10;
    int f_14;
    int f_18;
    int f_1c;
    int f_20;
    int f_24;
    int f_28;
};
// 0x18-byte elevation record (array at +0x4798, count at +0x50E0).
struct S6237E0Elev {
    int f_00;                     // +0x00 amount (share of the land area)
    int f_04;
    int f_08;
    int f_0c;
    int f_10;
    int f_14;
};
// The 0x2C-byte header block at map record +0x04 (0x4C2360 addresses it).
struct S6237E0MapHdr {
    int f_00;                     // +0x00 -> +0x1468
    int f_04;                     // +0x04 -> +0x146C
    int f_08;                     // +0x08 width margin (+0x1470 = w - f_08)
    int f_0c;                     // +0x0C height margin (+0x1474 = h - f_0c)
    unsigned char b_10;           // +0x10 -> +0x1478
    char pad_11[3];
    int f_14;                     // +0x14 (0x4C1560 argument)
    unsigned char b_18;           // +0x18 -> +0x1464
    char pad_19[0x1c - 0x19];
    int pct_1c;                   // +0x1C (record +0x20 terrain_pct_20)
    char pad_20[0x24 - 0x20];
    int n_24;                     // +0x24 (record +0x28)
    struct S6237E0MapLand* p_28;  // +0x28 (record +0x2C)
};
// 0x48-byte map type record (list at +0x571C, count at +0x5718).
struct S6237E0Map {
    char pad_00[PAD(0x20, 36)];   // int, S6237E0MapHdr
    int terrain_pct_20;
    char pad_24[0x28 - 0x24];
    int n_28;                     // +0x28 {count, array} blocks owned by the
    S6237E0MapLand* p_2c;         // +0x2C record (0x4C0F90 loads, 0x4C1160 frees)
    int n_30;                     // +0x30
    S6237E0MapTerr* p_34;         // +0x34
    int n_38;                     // +0x38
    S6237E0MapSpot* p_3c;         // +0x3C
    int n_40;                     // +0x40
    void* p_44;                   // +0x44
};

// vtable 0x6237E0 (was C_vt6237E0)
class RGE_RMM_Database_Module {   // random-map land generator base
public:
    void* vtbl_00;
    char pad_04[PAD(0x0c - 0x04, 16)];
    PTRINT map_0c;
    char pad_10[PAD(0x14 - 0x10, 8)];
    int right_14;
    int h_18;
    char pad_1c[PAD(0x38 - 0x1c, 48)];
    PTRINT world_38;
    int map_type_3c;
    int player_count_40;
    S6237E0Land land_44[99];
    int land_count_1460;
    unsigned char b_1464;
    char pad_1465[3];
    int left_1468;
    int top_146c;
    int right_1470;
    int bottom_1474;
    unsigned char b_1478;
    char pad_1479[0x147c - 0x1479];
    S6237E0Terrain terr_147c[99];
    int terr_count_2580;
    S6237E0Pt pts_2584[99];       // +0x2584 land placement points (0x4C2050)
    int pts_count_2bb4;           // +0x2BB4
    S6237E0Spot objects_2bb8[99];   // +0x2BB8 (0x4C2210)
    int object_count_4160;          // +0x4160
    S6237E0Pt pts_4164[99];       // +0x4164 (0x4C2210)
    int pts_count_4794;           // +0x4794
    S6237E0Elev elev_4798[99];
    int elev_count_50e0;
    S6237E0Pt pts_50e4[99];       // +0x50E4 (0x4C2360)
    int pts_count_5714;           // +0x5714
#ifdef MATCHED_NATIVE
    int pad_5718;                 // the constructor has count and list as one 8-aligned struct
#endif
    int map_count_5718;
    S6237E0Map* maps_571c;

    RGE_RMM_Database_Module* D_4C0F70(int flags);   // 0x4C0F70 scalar deleting dtor (slot 0)
    void InitLands_4C1910(int a1);             // slot 8
    void CalcLands_4C1560(int n, int a2, int count, S6237E0MapLand* rec);
    void InitTerrain_4C2050();                   // slot 0xC
    void InitObjects_4C2210();
    void InitElevation_4C2360();                   // slot 0x14
    RGE_RMM_Database_Module* Ctor_4C0AE0(PTRINT a1, PTRINT a2, PTRINT a3, PTRINT a4);   // 0x4C0AE0 ctor
    void Destroy_4C1160();                   // 0x4C1160 dtor body
    char Save_4C1240(int fd);          // save counterpart of the 0x4C0F90 load ctor
    void Build_4C13A0();               // slot +0x04: create the four sub-generators, run
    char Generate_4C14B0(PTRINT a1, int a2, char a3, int a4, char a5);
    char Reset_4C1510();                   // reset (slot)
};
