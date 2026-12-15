// C_vt6239A8 — large RMS/parser world-grid class (vtable 0x6239A8, base ctor
// 0x4BF1C0 and base dtor 0x4BF2A0 of C_cluster_4BF6B0). The 0x38 grid prefix is
// the inherited C_cluster_4BF6B0 layout; own fields start at +0x38.
#pragma once

#include "Function.hpp"
#include "C_cluster_4BF6B0.hpp"

struct S4C82Arg {
    char pad_00[0x68];
    int field_68;                // +0x68 category/reference dword
};

// View of the game world at +0x140 (C_vt62D238 player_count_48/players_4c) and
// of its players (C_vt622368: slot +0x1C is 0x4AAEE0, which that header
// declares non-virtual). local view kept: the call needs the vtable slot.
class RmsPlayer6239A8 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18();
    virtual int IsAlly_1C(int p);  // +0x1C 0x4AAEE0
};
struct RmsWorld6239A8 {
    char pad_00[0x48];
    short player_count_48;        // +0x48
    short pad_4a;
    RmsPlayer6239A8** players_4c; // +0x4C
};

// One land of the current RMS (create_land / create_player_lands), 0x34 bytes,
// 99 of them at +0x27414; count at +0x28830.
struct RmsLand6239A8 {
    int area_00;                  // +0x00 land_percent / number_of_tiles
    int terrain_04;               // +0x04 terrain_type
    int x_08;                     // +0x08 land_position x
    int y_0c;                     // +0x0C land_position y
    int f10;                      // +0x10 (0x16)
    int f14;                      // +0x14 (0x1F)
    unsigned char b18;            // +0x18 (0x1C/0x1D/0x1E)
    char pad_19[3];
    int f1c;                      // +0x1C (0x49)
    int left_20;                  // +0x20 left_border
    int top_24;                   // +0x24 top_border
    int right_28;                 // +0x28 right_border
    int bottom_2c;                // +0x2C bottom_border
    unsigned char b30;            // +0x30 (0x1B)
    char pad_31[3];
};
// Per-land 16-byte entry at +0x2691C (M_4C8A60 sets +8/+0xC).
// The other 99-entry tables M_4C5AF0 finalises (scaled by the map size or
// filled from the placed lands):
struct RmsPt6239A8 { int x; int y; };
struct RmsPt3_6239A8 { int x; int y; int c; };
struct RmsQuad6239A8 { int x; int y; int c; int d; };
struct RmsElev6239A8 {            // +0x15C, 0x18 bytes
    int f00;                      // +0x00 (kind 1: scaled)
    int f04;
    int f08;                      // +0x08 (kind 2: scaled)
    int f0c;
    int f10;
    int f14;
};
struct RmsArea6239A8 {            // +0x10DC, 0x59C bytes
    RmsPt6239A8 pts[99];          // +0x000
    int count_318;                // +0x318
    char pad_31c[0x59c - 0x31c];
};
struct RmsTerr6239A8 {            // +0x23C34, 0x2C bytes
    int f00;                      // +0x00 (>0: per 10000 of the map, <0: per -100)
    int f04;
    int f08;
    int f0c;                      // +0x0C (kind 2: scaled)
    char pad_10[0x2c - 0x10];
};
struct RmsLandPos6239A8 {
    int x_00;                     // +0x00
    int y_04;                     // +0x04
    int f08;                      // +0x08
    int f0c;                      // +0x0C
};

class C_vt6239A8 : public C_cluster_4BF6B0 {
public:
    char buf_38[0x104];          // +0x38..+0x13C string buffer
    int field_13c;               // +0x13C
    RmsWorld6239A8* world_140;   // +0x140 game world
    int field_144;               // +0x144
    int field_148;               // +0x148
    int field_14c;               // +0x14C
    int field_150;               // +0x150
    int field_154;               // +0x154
    int field_158;               // +0x158
    // +0x15C..+0x2691B: the first parser block (0xF80 bytes) and the
    // +0x10DC/+0x23C34/+0x25370 memset regions of Init_4C5A50.
    RmsElev6239A8 elev_15c[99];       // +0x15C
    int elev_count_aa4;               // +0xAA4
    RmsQuad6239A8 quad_aa8[99];       // +0xAA8
    int quad_count_10d8;              // +0x10D8
    RmsArea6239A8 area_10dc[99];      // +0x10DC
    int area_count_23c30;             // +0x23C30
    RmsTerr6239A8 terr_23c34[99];     // +0x23C34
    int terr_count_24d38;             // +0x24D38
    RmsQuad6239A8 quad_24d3c[99];     // +0x24D3C
    int quad_count_2536c;             // +0x2536C
    char pad_25370[0x2691c - 0x25370];
    // +0x26924/+0x26928 (f08/f0c): per-index pair selected by M_4C8A60 (`this + a1*16`).
    RmsLandPos6239A8 pos_2691c[99];   // +0x2691C
    int field_26f4c;             // +0x26F4C
    int field_26f50;             // +0x26F50
    int field_26f54;             // +0x26F54
    int field_26f58;             // +0x26F58
    int field_26f5c;             // +0x26F5C
    int field_26f60;             // +0x26F60
    int field_26f64;             // +0x26F64
    int field_26f68;             // +0x26F68
    // +0x27414..+0x2884B: the 52-byte record array filled by M_4C8A60, reset
    // by Init_4C5A50 (0x1438 bytes).
    RmsPt3_6239A8 pt_26f6c[99];  // +0x26F6C land positions (c = 0xF)
    int pt_count_27410;          // +0x27410
    RmsLand6239A8 land_27414[99];  // +0x27414
    int land_count_28830;        // +0x28830
    unsigned char b_28834;       // +0x28834
    char pad_28835[0x2884c - 0x28835];
    unsigned char b_2884c;       // +0x2884C
    unsigned char b_2884d;       // +0x2884D
    unsigned char b_2884e;       // +0x2884E
    unsigned char b_2884f;       // +0x2884F
    unsigned char b_28850;       // +0x28850
    int field_28854;             // +0x28854 RMS command tree root
    int field_28858;             // +0x28858
    int field_2885c;             // +0x2885C
    int field_28860;             // +0x28860
    int field_28864;             // +0x28864
    int field_28868;             // +0x28868
    char pad_2886c[0x289f8 - 0x2886c];
    int field_289f8;             // +0x289F8
    char pad_289fc[0x2ef8c - 0x289fc];
    int field_2ef8c;             // +0x2EF8C
    unsigned char b_2ef90;       // +0x2EF90
    char pad_2ef91[0x2f2b4 - 0x2ef91];
    int land_first_2f2b4;        // +0x2F2B4 current land range (first, last)
    int land_last_2f2b8;         // +0x2F2B8
    unsigned char b_2f2bc;       // +0x2F2BC create_player_lands
    unsigned char b_2f2bd;       // +0x2F2BD create_land
    char pad_2f2be[2];
    int arr_2f2c0[99];           // +0x2F2C0 per-land min distance (M_4C8A60 sets -1)
    int field_2f44c;             // +0x2F44C
    unsigned char terr_kind_2f450[100];  // +0x2F450
    int field_2f4b4;             // +0x2F4B4
    int field_2f4b8;             // +0x2F4B8
    int elev_kind_2f4bc[99];     // +0x2F4BC
    int field_2f648;             // +0x2F648
    int field_2f64c;             // +0x2F64C
    int area_kind_2f650[99];     // +0x2F650 (0x3F..0x42)
    int field_2f7dc;             // +0x2F7DC value copied by M_4C8E20
    int field_2f7e0;             // +0x2F7E0 second int argument
    char pad_2f7e4[0x2f97c - 0x2f7e4];
    S4C82Arg* arg_cmd_2f97c;     // +0x2F97C first command argument

    char Init_4C5540(char* s, int v);  // member-shaped, helper ctor below
    void Init_4C5A50();
    void M_4C5AF0();
    char M_4C82B0(S4C82Arg* a1);
    char Cmd14_4C82E0(S4C82Arg* c);    // slot +0x14
    void M_4C8A60(int a1, int a2);
    char M_4C8B20(S4C82Arg* a1);
    char M_4C8E20(S4C82Arg* a1);
    char M_4C94B0(S4C82Arg* a1);
    char M_4C96D0(S4C82Arg* a1);
    C_vt6239A8* D_4C5620(int flags);   // 0x4C5620 scalar deleting dtor (slot 0)
    void Init_4C8204(int unused);
    void Init_4C8222(int unused);
};
