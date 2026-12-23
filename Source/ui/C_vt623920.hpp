// RGE_RMM_Object_Generator — the minimap/terrain grid object deriving from the occupancy
// grid RGE_RANDOM_MAP_MODULE (vtable 0x623920; constructor 0x4C3A50, destructor
// 0x4C3B60). The class adds the +0x38 map row, a 99-entry 0x38-byte row table
// at +0x3C, a 99-entry 0x10-byte (x,y,id,value) table at +0x15E8, then the
// minimap state: eight scratch dwords, the +0x1C3C paint switch, a region
// result, the owned 12-byte +0x1C44 object and the owned +0x1C48 entry array.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_cluster_4BF6B0.hpp"

// One 0x38-byte row of the +0x3C table, passed to 4C3CD0 by address (+9 state).
struct S4C3Row {
    int type_00;                 // +0x00 object type id (player +0x74 index)
    int terrain_04;              // +0x04 required terrain (<0 = any)
    unsigned char mode_08;       // +0x08 placement mode (0 single, 1, 2 clump)
    unsigned char state_09;      // +0x09
    char pad_0a[0x14 - 0x0a];
    int count_14;                // +0x14 count
    char pad_18[0x1c - 0x18];
    int player_1c;               // +0x1C player index (<= -1 = 0)
    int land_id_20;                // +0x20
    int min_dist_24;                // +0x24
    int max_dist_28;                // +0x28
    int clear_2c;                // +0x2C unlink radius / paint radius
    int clear_30;                // +0x30 second unlink radius
    int spread_34;               // +0x34 uniform-terrain radius
};

// One 0x10-byte entry of the +0x15E8 table (x,y,id,value).
struct S4C3Entry {
    int x;                       // +0x00
    int y;                       // +0x04
    int id;                      // +0x08
    int value;                   // +0x0C
};

// Row at +0x38 whose +0x48 word sizes the state-2 row height; +0x4C is the
// player-pointer array and +0x60 the terrain->float-table array.
class S4C3Map {
public:
    char pad_00[PAD(0x48, 104)];
    short player_count_48;              // +0x48
    char pad_4a[0x4c - 0x4a];
    void* players_4c;              // +0x4C player-pointer array
    char pad_50[PAD(0x60 - 0x50, 32)];
    void* terrain_tables_60;              // +0x60 terrain->float-table array
};

// The 12-byte object at +0x1C44 (ctor 0x4872D0 with the +0x38 map, dtor
// 0x4872F0): +0 item-pointer array, +4 count, +8 map.
class S4C3Owner {
public:
    void* items_00;              // +0x00 item-pointer array
    int count_04;                // +0x04
    S4C3Map* map_08;             // +0x08
    S4C3Owner(S4C3Map* map);     // 0x4872D0
    void Init_4873F0(PTRINT a);     // 0x4873F0
    void D_4872F0();
};

// One node hung off an +0x1C48 entry; +0x18 is the next-node link.
struct S4C3OwnerNode {
    char pad_00[0x18];
    S4C3OwnerNode* next_18;
};

// The +0x1C48 array: count at +0, then 8-byte entries {node,+4 int}.
struct S4C3OwnerEntry {
    S4C3OwnerNode* node;         // +0x00
    int field_04;                // +0x04
};

class S4C3OwnerArray {
public:
    int count;                   // +0x00
    S4C3OwnerEntry items[1];     // +0x04
};

// vtable 0x623920 (was C_vt623920)
class RGE_RMM_Object_Generator : public RGE_RANDOM_MAP_MODULE {
public:
    S4C3Map* map_38;             // +0x38
    S4C3Row rows_3c[99];         // +0x3C..+0x15E4 (0x38-byte rows)
    int row_count_15e4;              // +0x15E4 row count
    S4C3Entry entries_15e8[99];  // +0x15E8..+0x1C18
    int entry_count_1c18;              // +0x1C18 entry count
    int a_1c1c[8];               // +0x1C1C..+0x1C3C cleared by 4C3C20
    unsigned char paint_1c3c;     // +0x1C3C paint switch
    PTRINT region_1c40;              // +0x1C40 region result from 5EC5D0
    S4C3Owner* obj_1c44;         // +0x1C44 owner object (ctor 4872D0)
    S4C3OwnerArray* array_1c48;  // +0x1C48 owned entry array

    char Generate_4C3C20();
    void PlaceRow_4C3CD0(S4C3Row* a2);
    char InEntrySquare_4C3F70(S4C3Row* row, int x, int y);
    void PaintSquare_4C3FD0(int x, int y, int r, unsigned char colour, int pi);
    void PlaceAround_4C4700(S4C3Row* row, int x, int y, int a4, int a5, int a6);
    void PlaceRandom_4C4460(S4C3Row* row);
    void PlaceScattered_4C41A0(S4C3Row* row, int a3);
    void M_4C52D0(S4C3Row* row, int r, int a5, int pi);
    RGE_RMM_Object_Generator* D_4C3B40(int flags);   // 0x4C3B40 scalar deleting dtor
};
