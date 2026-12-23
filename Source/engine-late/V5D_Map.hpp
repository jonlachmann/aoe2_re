// V5D_Map — shared declaration (identical copies were in engine-late/C_cluster_5D3A00.cpp, engine-late/free_engine-late.cpp)
#pragma once
#include "engine-late/V5D_Elev.hpp"
#include "engine-late/V5D_Surface.hpp"
#include "engine-late/V5D_Terrain.hpp"
#include "engine-late/V5D_Tile.hpp"

class V5D_Map {
public:
    char pad_00[PAD(8, 16)];
    int width;                    // +0x08
    int height;                   // +0x0c
    char pad_10[6];
    V5D_Elev elev[16];            // +0x16
    char pad_76[0x8c - 0x76];
    V5D_Terrain terrain[32];      // +0x8c
    char pad_348c[PAD(0x8e8c - 0x348c, 23168)];   // the border records
    V5D_Tile** rows;              // +0x8e8c
    char pad_8e90[0x8ea8 - 0x8e90];
    short num_terrains;           // +0x8ea8
    char pad_8eaa[PAD(0x8ecd - 0x8eaa, 47)];
    unsigned char b8ecd;          // +0x8ecd
    unsigned char fog;            // +0x8ece
    char pad_8ecf[PAD(0x9038 - 0x8ecf, 493)];
    int f9038;                    // +0x9038
    void Update_483080(V5D_Tile* t);
    void DrawTile_482BB0(V5D_Tile* t, V5D_Surface* s, int x, short y, void* list, unsigned char vis);
};
