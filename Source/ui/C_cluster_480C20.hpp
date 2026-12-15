// C_cluster_480C20 — the game map object of the 0x47C740-0x481DA0 cluster (one
// this-edge component: width/height +0x08/+0x0C, terrain table +0x8C, tile rows
// +0x8E8C, world +0x8EE8). Layout promoted from the TU-local views S480C20Map /
// S481410Map / S481DA0Map (ui/C_cluster_480C20.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"

class S480C20Player;   // ui/C_cluster_480C20.cpp
struct S480C20Tile;   // ui/C_cluster_480C20.cpp
struct S481AA0Src;   // ui/C_cluster_480C20.cpp
struct S481AA0World;   // ui/C_cluster_480C20.cpp

struct S480C20Terrain {         // 0x1A0 bytes, array at map +0x8C
    unsigned char enabled;      // +0x00
    char pad_01[0xc0 - 1];
    short alias;                // +0xC0 (map +0x14C), -1 = none
    char pad_c2[0x106 - 0xc2];
    short unitId[30];           // +0x106 (map +0x192)
    short density[30];          // +0x142
    unsigned char central[30];  // +0x17E
    short unitCount;            // +0x19C
    char pad_19e[2];
};
struct S481410Tile;   // TU-local view in ui/C_cluster_480C20.cpp
class C_cluster_480C20 {
public:
    char pad_00[8];
    int width;                  // +0x08
    int height;                 // +0x0C
    char pad_10[0x8c - 0x10];
    S480C20Terrain terrains[1];
    char pad[0x8e8c - 0x8c - 0x1a0];
    S480C20Tile** rows;         // +0x8E8C
    char pad_8e90[0x8ea8 - 0x8e90];
    short terrCount;            // +0x8EA8
    char pad_8eaa[0x4];
    short tileW;                // +0x8EAE
    short tileH;                // +0x8EB0
    short halfTileY_8eb2;                // +0x8EB2 y half-tile
    short halfTileX_8eb4;                // +0x8EB4 x half-tile
    short elevScale_8eb6;                // +0x8EB6 elevation scale
    char pad_8eb8[0x8ee8 - 0x8eb8];
    S481AA0World* world;        // +0x8EE8
    void Redraw_47C740(int x0, int y0, int x1, int y1, int flags);
    int F_480F50(S481AA0Src* src, short y, short x, short only, int remove, int keepMin,
                 int keepMax);
    void F_481100(int v, S481AA0Src* src, short y, short x, int r, int mode);
    void SetTerrain_481AA0(S481AA0Src* src, short x, short y, unsigned char terr, int a5, int a6);
    void Elevate_4817A0(short x0, short y0, short x1, short y1, unsigned char h, short delta,
                        char apply);
    char Slope_481DA0(short x, short y);
    void Refresh_47C870(int x0, int y0, int x1, int y1);
    void New_47C210(S480C20Player* pl, class C_vt62D238* world, unsigned char terr, int w, int h);
    void Resize_47C270(int w, int h);
    void RefreshAll_47C850();
    void Paint_481BA0(S480C20Player* pl, int a2, short x0, short y0, short x1, short y1,
                      unsigned char terr, char replace, int remove);
    void Edge_482080(int x, int y);
    void Touch_483470(S480C20Tile* t);
    unsigned char TerrainAt_481740(short x, short y);
    void RemoveObj_482670(S480C20Tile* tile, int i);
    void PlaceUnits_480C20(S480C20Player* pl, int unused, short y, short x, short only,
                           int remove, int keepMin, int keepMax);
    void Project_481410(short px, short py, S481410Tile* tile, float* outX, float* outY);
};
