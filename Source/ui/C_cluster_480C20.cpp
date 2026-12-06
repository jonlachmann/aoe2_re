// C_cluster_480C20 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x480C20 — map: clear a tile's own units (optionally only the unit types of
// terrain `only`, keeping master ids in [keepMin, keepMax]) and then spawn the
// tile terrain's units (density /1000 per placement, centralize 0 = random
// offset, 1 = tile centre). Terrain array (0x1A0 each) at map +0x8C.
// WIP: register allocation. Original keeps y in ebp through the spawn loop and
// re-converts (int)x/(int)y per use; ours CSEs the tile-index conversions into
// stack temps, which also merges the two RemoveObj call sites into one tail
// and moves every later stack slot.
extern int __cdecl rand_5FCA45();
class S480C20Obj;
class S480C20Player;

class S480C20Master {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void Create_1c(S480C20Player* pl, float x, float y, int z);
    virtual void v20();
    virtual char CheckPlacement_24(S480C20Player* pl, float x, float y, int* out_id,
                                   char a4, char a5, int a6, char a7, char a8, char a9,
                                   S480C20Obj* skip, int a11);
    char pad_04[0x10 - 4];
    short id;                   // +0x10
};

class S480C20Obj {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void Remove_70();
    int f4;
    S480C20Master* master;      // +0x08
    S480C20Player* owner;       // +0x0C
};

class S480C20Player {
public:
    char pad_00[0x74];
    S480C20Master** masters;    // +0x74
};

struct S480C20Tile {            // 0x1C bytes
    short f0;                   // +0x00 (0x47C870 projected x+y coordinate)
    short f2;                   // +0x02 elevation-adjusted coordinate
    unsigned char shade;        // +0x04 shade class (0x47C870)
    unsigned char terrain;      // +0x05
    unsigned char elev;         // +0x06 elevation (0x47C870)
    unsigned char pad_07[0xd - 7];
    unsigned char objCount;     // +0x0D
    unsigned char pad_0E[0x10 - 0xe];
    int f10;                    // +0x10
    S480C20Obj** objs;          // +0x14
    unsigned char pad_18[4];
};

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

struct S481AA0Sub {             // player +0xC0
    void Touch_4AEF90(int x, int y);
};

struct S481AA0Player {
    char pad_00[0xc0];
    S481AA0Sub fc0;             // +0xC0
};

struct S481AA0World {
    char pad_00[0x4c];
    S481AA0Player** players;    // +0x4C
    char pad_50[0x94 - 0x50];
    short cur;                  // +0x94
};

struct S481AA0Src {
    char pad_00[0x29];
    unsigned char kind;         // +0x29
    char pad_2a[0x4c - 0x2a];
    int* list;                  // +0x4C
};

// The map (same object as C_vt6213C0: tile rows at +0x8E8C).
class S480C20Map {
public:
    char pad_00[8];
    int width;                  // +0x08
    int height;                 // +0x0C
    char pad_08[0x8c - 0x10];
    S480C20Terrain terrains[1];
    char pad[0x8e8c - 0x8c - 0x1a0];
    S480C20Tile** rows;         // +0x8E8C
    char pad_8e90[0x8eb2 - 0x8e90];
    short f8eb2;                // +0x8EB2 y half-tile
    short f8eb4;                // +0x8EB4 x half-tile
    short f8eb6;                // +0x8EB6 elevation scale
    char pad_8eb8[0x8ee8 - 0x8eb8];
    S481AA0World* world;        // +0x8EE8
    void Refresh_47C870(int x0, int y0, int x1, int y1);
    void M_47C850();
    void Redraw_47C740(int x0, int y0, int x1, int y1, int flags);
    int F_480F50(S481AA0Src* src, short y, short x, short old, int one, int a5, int a6);
    void F_481100(int v, S481AA0Src* src, short y, short x, int r, int zero);
    void SetTerrain_481AA0(S481AA0Src* src, short x, short y, unsigned char terr, int a5, int a6);
    void Edge_482080(int x, int y);
    void Touch_483470(S480C20Tile* t);
    unsigned char TerrainAt_481740(short x, short y);
    void RemoveObj_482670(S480C20Tile* tile, int i);
    void PlaceUnits_480C20(S480C20Player* pl, int unused, short y, short x, short only,
                           int remove, int keepMin, int keepMax);
};

// 0x47C850 — refresh the whole map rectangle by forwarding width-1/height-1.
MATCH_FUNC(0x47C850)
void S480C20Map::M_47C850()
{
    Refresh_47C870(0, 0, width - 1, height - 1);
}

// 0x47C870 — clamp the four cell coordinates to the map extents, then project
// every cell in the rectangle: +0 = (y+x)*half_x, +2 = (y-x)*half_y minus the
// elevation term; shade classes 2/6/8/10/14/15/16 subtract one more elevation
// step. The original assigns the clamped values back into the a1/a4 parameter
// homes (re-read for each row), while a2/a3 stay in registers.
MATCH_FUNC(0x47C870)
void S480C20Map::Refresh_47C870(int a1, int a2, int a3, int a4)
{
    if (a1 < 0)
        a1 = 0;
    else if (a1 > width - 1)
        a1 = width - 1;
    if (a2 < 0)
        a2 = 0;
    else if (a2 > height - 1)
        a2 = height - 1;
    if (a3 < 0)
        a3 = 0;
    else if (a3 > width - 1)
        a3 = width - 1;
    if (a4 < 0)
        a4 = 0;
    else if (a4 > height - 1)
        a4 = height - 1;
    if (a2 > a4)
        return;
    for (int y = a2; y <= a4; y++)
    {
        S480C20Tile* tile = &rows[y][a1];
        for (int x = a1; x <= a3; tile++, x++)
        {
            tile->f0 = (short)((y + x) * f8eb4);
            short a = (short)((y - x) * f8eb2);
            short b = (short)(tile->elev * f8eb6);
            tile->f2 = a - b;
            switch (tile->shade)
            {
            case 2: case 6: case 8: case 10: case 14: case 15: case 16:
                tile->f2 -= f8eb6;
                break;
            case 3: case 4: case 5: case 7: case 9: case 11: case 12: case 13:
                break;
            }
        }
    }
}

// WIP (807 vs 752): (1) the original keeps the two RemoveObj_482670 branches
// separate (tile reloaded from [esp+1c] via eax / edx) where ours cross-jumps
// them; (2) the original does not CSE (int)x/(int)y from the rows[y][x]
// index: case 0/1 reconvert x from its arg slot each pass, ours spills both
// ints up front. Tried tile->objs[i], objs scoped in the if, inline Tile()
// getters (short/int), rows[y] + x.
WIP_FUNC(0x480C20)
void S480C20Map::PlaceUnits_480C20(S480C20Player* pl, int unused, short y, short x, short only,
                                   int remove, int keepMin, int keepMax)
{
    (void)unused;
    float fx = 0.0f;
    float fy = 0.0f;
    short t = TerrainAt_481740(x, y);
    short cnt = terrains[t].unitCount;
    if (cnt <= 0)
        return;
    S480C20Tile* tile = &rows[y][x];
    int n = tile->objCount;
    S480C20Obj** objs = tile->objs;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            S480C20Obj* obj = objs[i];
            short id = obj->master->id;
            if (obj->owner == pl && (id < keepMin || id > keepMax)) {
                if (only < 0) {
                    if (remove) {
                        RemoveObj_482670(tile, i);
                        i--;
                        n--;
                    } else {
                        obj->Remove_70();
                    }
                } else {
                    short k;
                    for (k = terrains[only].unitCount; k >= 0; k--) {
                        if (terrains[only].unitId[k] == id)
                            break;
                    }
                    if (k >= 0) {
                        if (remove) {
                            RemoveObj_482670(tile, i);
                            i--;
                            n--;
                        } else {
                            objs[i]->Remove_70();
                        }
                    }
                }
            }
        }
    }
    for (short j = 0; j < cnt; j++) {
        short type = terrains[t].unitId[j];
        if (type == -1)
            continue;
        short d = terrains[t].density[j];
        S480C20Master* m = pl->masters[type];
        unsigned char c = terrains[t].central[j];
        if (m == 0)
            continue;
        for (; d > 0; d -= 1000) {
            switch (c) {
            case 0:
                fx = rand_5FCA45() * 3.0518509e-05f + x;
                fy = rand_5FCA45() * 3.0518509e-05f + y;
                break;
            case 1:
                fx = x + 0.5f;
                fy = y + 0.5f;
                break;
            }
            int ok;
            if (d >= 1000)
                ok = 1;
            else
                ok = rand_5FCA45() * 1000 / 32767 < d;
            if (ok) {
                if (!m->CheckPlacement_24(pl, fx, fy, 0, 0, 1, 0, 1, 0, 1, 0, 0))
                    m->Create_1c(pl, fx, fy, 0);
            }
        }
    }
}

// 0x481740 — terrain id of tile (x, y); 0 when above 0x20 or disabled with no alias.
MATCH_FUNC(0x481740)
unsigned char S480C20Map::TerrainAt_481740(short x, short y)
{
    unsigned char t = rows[y][x].terrain;
    if (t <= 0x20) {
        if (terrains[t].enabled || terrains[t].alias >= 0)
            return t;
    }
    return 0;
}

// 0x481AA0 — change tile (x, y) to terrain terr; when the source has a unit
// list, redraw the tile, notify the current player's view and re-place units.
// Neighbour edge flags are refreshed either way.
MATCH_FUNC(0x481AA0)
void S480C20Map::SetTerrain_481AA0(S481AA0Src* src, short x, short y, unsigned char terr,
                                   int a5, int a6)
{
    int v = *src->list;
    S481AA0Player* pl = world->players[world->cur];
    S480C20Tile* tile = &rows[y][x];
    short old = tile->terrain;
    if (old != (short)terr) {
        tile->terrain = terr;
        if (tile->f10)
            Touch_483470(tile);
        if (v) {
            Redraw_47C740(x, y, x, y, 0);
            if (src->kind != 3)
                pl->fc0.Touch_4AEF90(x, y);
            int r = F_480F50(src, y, x, old, 1, a5, a6);
            F_481100(v, src, y, x, r, 0);
        }
    }
    Edge_482080(x, y);
}
