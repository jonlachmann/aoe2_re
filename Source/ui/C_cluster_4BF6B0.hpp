// RGE_RANDOM_MAP_MODULE — grid of 0x18-byte list nodes (ui region, 0x4BF5F0..0x4BF840).
// One object: +0x08 child list (each child is the same class), +0x0C map,
// +0x14/+0x18 width/height, +0x34 row pointers. Nodes form a doubly linked
// priority list (sorted by key, +0x0C) hanging off a head node.
// The class map also names 0x4BF790..0x4BF810 C_cluster_4BF790; same object.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct GridNode4BF6B0 {
    int a;                       // +0x00
    int b;                       // +0x04
    int c;                       // +0x08
    float key;                   // +0x0C
    GridNode4BF6B0* next;        // +0x10
    GridNode4BF6B0* prev;        // +0x14
};

// One 0x1C-byte map tile of the map's +0x8E8C row table (terrain at +5).
struct MapTile4BF6B0 {
    char pad_00[4];
    unsigned char occupied;      // +0x04 object-present byte
    unsigned char terrain;       // +0x05
    unsigned char elevation;     // +0x06
    char pad_07[PAD(0x1c - 7, 33)];
};

class RGE_RANDOM_MAP_MODULE;

struct GridLink4BF6B0 {
    RGE_RANDOM_MAP_MODULE* obj;       // +0x00
    GridLink4BF6B0* next;        // +0x04
};

// was C_cluster_4BF6B0
class RGE_RANDOM_MAP_MODULE {
public:
    PTRINT field_00;                // +0x00
    RGE_RANDOM_MAP_MODULE* field_04;                // +0x04
    GridLink4BF6B0* children;    // +0x08
    void* map;                   // +0x0C
    MapTile4BF6B0** tiles;       // +0x10 map tile rows (map->Get_47D9E0())
    int width;                   // +0x14
    int height;                  // +0x18
    int width_m1;                // +0x1C
    int height_m1;               // +0x20
    float field_24;              // +0x24 (derived ctors write 2.0f/2.1f)
    int* pool_28;                // +0x28
    unsigned char** pool_2c;                // +0x2C
    int* cells_30;               // +0x30
    GridNode4BF6B0** rows;       // +0x34

    RGE_RANDOM_MAP_MODULE* Init_4BF1C0(PTRINT a1, PTRINT a2, char a3);
    void GetPools_4BF670(int** a1, int** a2, int** a3, GridNode4BF6B0*** a4);
    RGE_RANDOM_MAP_MODULE* D_4BF280(int flags);
    void D_4BF2A0();
    char Run_4BF310();
    char AddChild_4BF410(RGE_RANDOM_MAP_MODULE* obj);
    char Remove_4BF450(RGE_RANDOM_MAP_MODULE* obj);
    void InitGrid_4BF4B0();
    void Clear_4BF590();
    void Propagate_4BF5F0();
    void SetMap_4BF610(void* m);
    void InitNode_4BF6B0(int* out);
    void Push_4BF700(GridNode4BF6B0* head, int x, int y, int c, float key);
#ifdef MATCHED_NATIVE
    void Push_4BF700_alias(GridNode4BF6B0* head, int x, int y, float c, float key) { Push_4BF700(head, x, y, *(int*)&c, key); }
#else
    void Push_4BF700_alias(GridNode4BF6B0* head, int x, int y, float c, float key);  // 0x4BF700, c passed as float (g cost)
#endif
    GridNode4BF6B0* Pop_4BF790(GridNode4BF6B0* head, int* a, int* b, int* c);
    void Insert_4BF7D0(GridNode4BF6B0* after, GridNode4BF6B0* n);
    void Unlink_4BF810(GridNode4BF6B0* n);
    void ClearLinks_4BF840();
    void Detach_4BF6E0(GridNode4BF6B0* n);
    char FindPath_4BF9D0(GridNode4BF6B0* n, int a1, int a2, PTRINT a3, PTRINT a4, PTRINT a5);
    char FindPathOnce_4BF980(int a1, int a2, PTRINT a3, PTRINT a4, PTRINT a5);
    char CheckBox_4C26C0(int x, int y, unsigned char terrain, unsigned char elevation, int radius);
    void CollectCells_4C2A20(GridNode4BF6B0* head, unsigned char terrain, unsigned char elevation);
    void UnlinkSquare_4C2AD0(int x, int y, int r);
    void UnlinkSquare2_4C4100(int a1, int a2, int a3);
    void CollectOccupied_4C3DB0(GridNode4BF6B0* head, int a2, int a3, int a4, int a5);
    void M_4C4C00(PTRINT a1, int a2, int a3, PTRINT a4);
    void PlaceClump_4C4DD0(PTRINT a1, int a2, int a3, PTRINT a4);
    void TestShuffle_4BF890(GridNode4BF6B0* a1);
};
