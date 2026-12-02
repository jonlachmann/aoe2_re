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
    unsigned char pad_00[0xd];
    unsigned char objCount;     // +0x0D
    unsigned char pad_0E[0x14 - 0xe];
    S480C20Obj** objs;          // +0x14
    unsigned char pad_18[4];
};

struct S480C20Terrain {         // 0x1A0 bytes, array at map +0x8C
    char pad_00[0x106];
    short unitId[30];           // +0x106 (map +0x192)
    short density[30];          // +0x142
    unsigned char central[30];  // +0x17E
    short unitCount;            // +0x19C
    char pad_19e[2];
};

class S480C20Map {
public:
    char pad_00[0x8c];
    S480C20Terrain terrains[1];
    char pad[0x8e8c - 0x8c - 0x1a0];
    S480C20Tile** rows;         // +0x8E8C
    unsigned char TerrainAt_481740(short x, short y);
    void RemoveObj_482670(S480C20Tile* tile, int i);
    void PlaceUnits_480C20(S480C20Player* pl, int unused, short y, short x, short only,
                           int remove, int keepMin, int keepMax);
};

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
