// C_cluster_480C20 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_480C20.hpp"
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
extern bool ClipRect_5CFA40(short* x0, short* y0, short* x1, short* y1, int minx, int miny,
                            int maxx, int maxy);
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
    virtual float Seat_38(float x, float y, int z);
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
    char pad_10[0x38 - 0x10];
    float x;                    // +0x38
    float y;                    // +0x3C
};

class S480C20Player {
public:
    char pad_00[0x74];
    S480C20Master** masters;    // +0x74
};

struct S480C20Tile {            // 0x1C bytes
    short f0;                   // +0x00 (0x47C870 projected x+y coordinate)
    short f2;                   // +0x02 elevation-adjusted coordinate
    unsigned char shade;        // +0x04 (0x481DA0)
    unsigned char terrain;      // +0x05
    unsigned char elev;         // +0x06 0..8
    unsigned char pad_07[0xd - 7];
    unsigned char objCount;     // +0x0D
    unsigned char pad_0E[0x10 - 0xe];
    int f10;                    // +0x10
    S480C20Obj** objs;          // +0x14
    unsigned char pad_18[4];
};


struct S481AA0Sub {             // player +0xC0
    void Touch_4AEF90(int x, int y);
};

struct S481AA0Player {
    char pad_00[0xc0];
    S481AA0Sub fc0;             // +0xC0
};

struct S481AA0World {
    char pad_00[0x29];
    unsigned char kind;         // +0x29
    char pad_2a[0x4c - 0x2a];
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

// 0x47C210 — new map: resize to w x h (0x47C270), then paint all of it with
// terrain `terr` for player `pl`, bracketed by the world's clock reset and
// player init.
#include "engine-late/C_vt62D238.hpp"
MATCH_FUNC(0x47C210)
void C_cluster_480C20::New_47C210(S480C20Player* pl, C_vt62D238* world, unsigned char terr, int w,
                                  int h)
{
    Resize_47C270(w, h);
    if (world)
        world->Reset_5E3090();
    Paint_481BA0(pl, (int)world, 0, 0, w - 1, h - 1, terr, 1, 0);
    if (world)
        world->PlayersInit_5E4630();
}

// 0x47C270 — resize the map to w x h: clear the players' visibility maps and
// free the tile objects / blocks / pools, allocate the tile block, shade map
// and row tables, set every elevation to 1, project the tiles, then rebuild
// the +0x8EEC/+0x8EF0/+0x8EF4 helpers, the obstruction map and the pools.
class T49AC40Map { public: void Clear_49AC40(); };
struct T47C270Player {
    char pad_00[0x78];
    T49AC40Map* f78;            // +0x78
    T49AC40Map* f7c;            // +0x7C
    T49AC40Map* f80;            // +0x80
};
struct T47C270World {
    char pad_00[0x48];
    short nPlayers;             // +0x48
    char pad_4a[2];
    T47C270Player** players;    // +0x4C
};
class T47C270Tobj { public: void Dtor_51EAE0(); };
class T5EC440 {
public:
    T5EC440(void* map);         // 0x5EC440
    void Dtor_5EC460();
    char pad[0xc];
};
class T5DE630 {
public:
    T5DE630(int w, int h);      // 0x5DE630
    void Dtor_5DE730();
    char pad[0xc];
};
class T5DCC40 {
public:
    T5DCC40(int n, int m);      // 0x5DCC40
    void Dtor_5DCD10();
    char pad[0x24];
};
class T49AFB0 {
public:
    T49AFB0();                  // 0x49AFB0
    void Dtor_49B030();
    void Init_49B1D0(void* world);
    char pad[0x210];
};
void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
void __cdecl sub_5F90B0(void* p);
extern int g_66db74;
struct S47C270Map {
    int vt_00;
    S480C20Tile* tiles;         // +0x04
    int width;                  // +0x08
    int height;                 // +0x0C
    int pixW;                   // +0x10
    int pixH;                   // +0x14
    char pad_18[0x8e8c - 0x18];
    S480C20Tile** rows;         // +0x8E8C
    int f8e90;                  // +0x8E90
    int f8e94;                  // +0x8E94
    float fw;                   // +0x8E98
    float fh;                   // +0x8E9C
    float fw1;                  // +0x8EA0
    float fh1;                  // +0x8EA4
    char pad_8ea8[0x8eae - 0x8ea8];
    short tileW;                // +0x8EAE
    short tileH;                // +0x8EB0
    char pad_8eb2[0x8ec4 - 0x8eb2];
    unsigned char* shade;       // +0x8EC4
    unsigned char** shadeRows;  // +0x8EC8
    char pad_8ecc[0x8ee0 - 0x8ecc];
    T49AFB0* obst;              // +0x8EE0
    char pad_8ee4[4];
    T47C270World* world;        // +0x8EE8
    T5EC440* s8eec;             // +0x8EEC
    T5DE630* s8ef0;             // +0x8EF0
    T5DCC40* s8ef4;             // +0x8EF4
};
class S47C270MapFn {
public:
    void FreeShapes_483010();
    void FreePools_482410();
    void InitPools_4822E0();
};
#ifndef MATCHED_NATIVE
// WIP: 60 diff lines, all in the last two delete blocks + EH tail: the original
// caches +0x8EF4/+0x8EE0 in edi (like the first two); caching them here (or all
// four, or via a shared local/inline helper) flips the allocator: const -1 takes
// ebx instead of ebp, const 1 is not registered (ebx in the original, push/pop
// scoped to the first half) and h stays in ebp, moving the float/new temp slot
// from [esp+0x14] to h's home (71-136 lines). Tried all 81 cached/uncached/
// helper/shared-local combinations and permute.py --climb 8.
// W8-5 (45 -> 40): fw1/fh1 add the rdata 1.0f global (alias keeps the second
// fadd after the width store) and width = w moves before fh1 (hill-climb).
// Left: the delete blocks above (caching both again: 56), and the shade alloc
// loads height before width (swapping the operands changes nothing).
extern float g_61c598;            // 1.0f
// WIP: 38 instructions differ (was 40; permute: field pointer f10p = &t->f10 for the zero store). Left: delete-block cached pointers and shade alloc load order.
WIP_FUNC(0x47C270)
void C_cluster_480C20::Resize_47C270(int w, int h)
{
    S47C270Map* m = (S47C270Map*)this;
    int i, y, x;
    if (w > 0 && h > 0) {
        if (m->tiles) {
            if (m->world) {
                int n = m->world->nPlayers;
                for (i = 0; i < n; i++) {
                    if (m->world->players && m->world->players[i]) {
                        m->world->players[i]->f78->Clear_49AC40();
                        m->world->players[i]->f7c->Clear_49AC40();
                        m->world->players[i]->f80->Clear_49AC40();
                    }
                }
            }
            ((S47C270MapFn*)this)->FreeShapes_483010();
            for (y = 0; y < m->height; y++) {
                for (x = 0; x < m->width; x++) {
                    S480C20Tile* t = &m->rows[y][x];
                    T47C270Tobj* o = (T47C270Tobj*)t->f10;
                    if (o) {
                        int* f10p = &t->f10;
                        o->Dtor_51EAE0();
                        sub_5F90B0(o);
                        (*f10p) = 0;
                    }
                }
            }
            sub_5F90B0(m->tiles);
            ((S47C270MapFn*)this)->FreePools_482410();
        }
        if (m->shade)
            sub_5F90B0(m->shade);
        if (m->rows)
            sub_5F90B0(m->rows);
        if (m->shadeRows)
            sub_5F90B0(m->shadeRows);
        m->fw = (float)w;
        m->fh = (float)h;
        m->fw1 = m->fw + g_61c598;
        m->width = w;
        m->fh1 = m->fh + g_61c598;
        m->height = h;
        m->f8e90 = 0;
        m->f8e94 = 0;
        m->pixW = m->tileW * w;
        m->pixH = m->tileH * h;
        m->tiles = (S480C20Tile*)sub_5F8FF0(w * h, 0x1c);
        m->shade = (unsigned char*)sub_5F8FF0(m->width * m->height, 1);
        m->rows = (S480C20Tile**)sub_5F8FF0(m->height + 1, 4);
        m->shadeRows = (unsigned char**)sub_5F8FF0(m->height + 1, 4);
        for (y = 0; y < m->height; y++) {
            m->rows[y] = &m->tiles[y * m->width];
            m->shadeRows[y] = m->shade + y * m->width;
        }
        m->rows[m->height] = m->tiles;
        m->shadeRows[m->height] = m->shade;
        for (y = 0; y < m->height; y++)
            for (x = 0; x < m->width; x++)
            {
                S480C20Tile* t = &m->rows[y][x];
                t->elev = 1;
            }
        Refresh_47C870(0, 0, m->width - 1, m->height - 1);
        {
            T5EC440* p = m->s8eec;
            if (p) {
                p->Dtor_5EC460();
                sub_5F90B0(p);
            }
        }
        m->s8eec = new T5EC440(this);
        {
            T5DE630* p = m->s8ef0;
            if (p) {
                p->Dtor_5DE730();
                sub_5F90B0(p);
            }
        }
        m->s8ef0 = new T5DE630(w, h);
        {
            if (m->s8ef4) {
                m->s8ef4->Dtor_5DCD10();
                sub_5F90B0(m->s8ef4);
            }
        }
        m->s8ef4 = new T5DCC40(m->world->nPlayers, 0x40);
        {
            if (m->obst) {
                m->obst->Dtor_49B030();
                sub_5F90B0(m->obst);
            }
        }
        m->obst = new T49AFB0();
        g_66db74 = (int)m->obst;
        m->obst->Init_49B1D0(m->world);
        ((S47C270MapFn*)this)->InitPools_4822E0();
    }
}
#endif


// 0x47C850 — refresh the whole map rectangle by forwarding width-1/height-1.
MATCH_FUNC(0x47C850)
void C_cluster_480C20::RefreshAll_47C850()
{
    Refresh_47C870(0, 0, width - 1, height - 1);
}

// 0x47C870 — clamp the four cell coordinates to the map extents, then project
// every cell in the rectangle: +0 = (y+x)*half_x, +2 = (y-x)*half_y minus the
// elevation term; shade classes 2/6/8/10/13/14/15/16 subtract one more
// elevation step. The original assigns the clamped values back into the a1/a4
// parameter homes (re-read for each row), while a2/a3 stay in registers.
MATCH_FUNC(0x47C870)
void C_cluster_480C20::Refresh_47C870(int a1, int a2, int a3, int a4)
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
            tile->f0 = (short)((y + x) * halfTileX_8eb4);
            short a = (short)((y - x) * halfTileY_8eb2);
            short b = (short)(tile->elev * elevScale_8eb6);
            tile->f2 = a - b;
            switch (tile->shade)
            {
            case 2: case 6: case 8: case 10: case 14: case 15: case 16:
                tile->f2 -= elevScale_8eb6;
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
// Bucket LAYOUT (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// Sweep 2: dropping the `id` local (re-read obj->master->id, as in 480F50)
// plus permute.py's fx/fy init order: 158 -> 140 diff lines; still the
// RemoveObj cross-jump and the objs pointer kept in [esp+10].
// W5-04: fx/fy both before TerrainAt (either order), int/uchar t: 115-122 lines.
// W11-2: fx/fy both before TerrainAt: 137, fy first: 136 (134 as is).
// WIP: 96 instructions differ (was 99; permute: reordered fy/fx/unused declarations, comm swap pl == obj->owner, swapped fx/fy initialization). Left: remaining register/scheduling differences.
WIP_FUNC(0x480C20)
void C_cluster_480C20::PlaceUnits_480C20(S480C20Player* pl, int unused, short y, short x, short only,
                                   int remove, int keepMin, int keepMax)
{
    float fy = 0.0f;
    (void)unused;
    float fx = 0.0f;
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
            if (pl == obj->owner && (obj->master->id < keepMin || obj->master->id > keepMax)) {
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
                        if (terrains[only].unitId[k] == obj->master->id)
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
                fy = y + 0.5f;
                fx = x + 0.5f;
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

// 0x480F50 — clear tile (x, y)'s units whose master id is outside
// [keepMin, keepMax]: all of them when only < 0, else those that are units of
// terrain `only` plus those that fail their placement check there. remove:
// take them off the tile (0x482670) instead of Remove_70. Returns the last
// examined master id (-1 none).
// Matched: no `id` local -- the master id is re-read (CSE temp in ax/dx), the
// result takes it, and the unit list is compared against the result.
MATCH_FUNC(0x480F50)
int C_cluster_480C20::F_480F50(S481AA0Src* src, short y, short x, short only, int remove,
                         int keepMin, int keepMax)
{
    (void)src;
    short ret = -1;
    TerrainAt_481740(x, y);
    S480C20Tile* tile = &rows[y][x];
    int n = tile->objCount;
    S480C20Obj** objs = tile->objs;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            S480C20Obj* obj = objs[i];
            if (obj->master->id < keepMin || obj->master->id > keepMax) {
                if (only < 0) {
                    if (remove) {
                        RemoveObj_482670(tile, i);
                        i--;
                        n--;
                    } else {
                        obj->Remove_70();
                    }
                } else {
                    ret = obj->master->id;
                    short k;
                    for (k = terrains[only].unitCount; k >= 0; k--) {
                        if (terrains[only].unitId[k] == ret)
                            break;
                    }
                    if (k >= 0) {
                        if (remove) {
                            RemoveObj_482670(tile, i);
                            i--;
                            n--;
                        } else {
                            obj->Remove_70();
                        }
                    } else if (obj->master->CheckPlacement_24(obj->owner, obj->x, obj->y, 0, 0,
                                                              1, 1, 1, 0, 0, 0, 0)) {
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
    return ret;
}

// 0x481100 — spawn the units of tile (x, y)'s terrain for player v (the
// source's first list word): mode 0 = every placement (density /1000, as in
// 0x480C20), mode 1 = only the first one that passes its placement check.
// The placement test is an `ok` flag (setl + test in the original), not a
// `||` condition; with `||` the whole loop's register allocation shifted.
MATCH_FUNC(0x481100)
void C_cluster_480C20::F_481100(int v, S481AA0Src* src, short y, short x, int r, int mode)
{
    (void)src;
    (void)r;
    int t = TerrainAt_481740(x, y);
    int cnt = terrains[t].unitCount;
    for (int j = 0; j < cnt; j++) {
        int type = terrains[t].unitId[j];
        if (type == -1)
            continue;
        S480C20Player* pl = (S480C20Player*)v;
        S480C20Master* m = pl->masters[type];
        short d = terrains[t].density[j];
        unsigned char c = terrains[t].central[j];
        if (m == 0)
            continue;
        float fx, fy;
        if (mode == 0) {
            for (; d > 0; d -= 1000) {
                if (c) {
                    fx = x + 0.5f;
                    fy = y + 0.5f;
                } else {
                    fx = rand_5FCA45() * 3.0518509e-05f + x;
                    fy = rand_5FCA45() * 3.0518509e-05f + y;
                }
                int ok = 1;
                if (d < 1000)
                    ok = rand_5FCA45() * 1000 / 32767 < d;
                if (ok) {
                    if (!m->CheckPlacement_24((S480C20Player*)v, fx, fy, 0, 0, 1, 0, 1, 0, 1, 0, 0))
                        m->Create_1c((S480C20Player*)v, fx, fy, 0);
                }
            }
        } else if (mode == 1) {
            if (c) {
                fx = x + 0.5f;
                fy = y + 0.5f;
            } else {
                fx = rand_5FCA45() * 3.0518509e-05f + x;
                fy = rand_5FCA45() * 3.0518509e-05f + y;
            }
            if (!m->CheckPlacement_24(pl, fx, fy, 0, 0, 1, 0, 1, 0, 1, 0, 0)) {
                m->Create_1c(pl, fx, fy, 0);
                return;
            }
        }
    }
}

// 0x481410 — pixel offset (px, py) inside a tile -> fractional tile coords
// (*outX, *outY), corrected for the tile's slope shape (+4, see 0x481DA0).
// Tile pixel size at +0x8EAE/+0x8EB0. The slope tests compare against the raw
// py, not the normalized y (original behaviour).
struct S481410Tile {
    unsigned char pad_00[4];
    unsigned char shape;        // +0x04
};


MATCH_FUNC(0x481410)
void C_cluster_480C20::Project_481410(short px, short py, S481410Tile* tile, float* outX, float* outY)
{
    double x = (double)px / (double)tileW;
    double yp = py;
    double y = yp / (double)tileH;
    double h = 0.0;
    switch (tile->shape) {
    case 0:
    case 9:
        h = 0.0;
        break;
    case 1:
        if (x > 0.5)
            h = y * 2.0 - (x - 0.5) * 2.0;
        else
            h = y * 2.0 - (0.5 - x) * 2.0;
        break;
    case 2:
        if (x > 0.5)
            h = x * -0.5 - (y - 0.5);
        else
            h = (1.0 - x) * -0.5 - (y - 0.5);
        break;
    case 3:
        if (x * 0.5 < yp)
            h = (1.0 - x) * 0.5 - (y - 0.5);
        else
            h = (1.0 - x) * 2.0 - 1.0 + y * 2.0;
        break;
    case 4:
        if ((1.0 - x) * 0.5 < yp)
            h = x * 0.5 - (y - 0.5);
        else
            h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 5:
        h = 1.0 - x * 2.0 + y * 2.0;
        break;
    case 6:
        h = x * -0.5 - (y - 0.5);
        break;
    case 7:
        h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 8:
        h = (1.0 - x) * -0.5 - (y - 0.5);
        break;
    case 10:
        if (y < 1.0)
            h = -y;
        else
            h = -1.0;
        break;
    case 11:
        if (x > 0.5)
            h = 0.0;
        else
            h = (0.5 - x) * 2.0;
        break;
    case 12:
        if (x > 0.5)
            h = (x - 0.5) * 2.0;
        else
            h = 0.0;
        break;
    case 13:
        if (x > 0.5)
            h = (x - 0.5 + y) * 2.0;
        else
            h = (0.5 - x + y) * 2.0;
        break;
    case 14:
        if (x > 0.5)
            h = (1.0 - x) * -0.5 - (y - 0.5);
        else
            h = x * -0.5 - (y - 0.5);
        break;
    case 15:
        if (1.0 - x * 0.5 < yp)
            h = (1.0 - x) * -0.5 - (y - 0.5);
        else
            h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 16:
        if (1.0 - (1.0 - x) * 0.5 < yp)
            h = x * -0.5 - (y - 0.5);
        else
            h = 1.0 - x * 2.0 + y * 2.0;
        break;
    }
    double x2 = x * 2.0;
    float r = (float)((y * 2.0 - 1.0 + x2 + h) * 0.5);
    *outY = r;
    *outX = (float)(x2 - r);
}

// 0x481740 — terrain id of tile (x, y); 0 when above 0x20 or disabled with no alias.
MATCH_FUNC(0x481740)
unsigned char C_cluster_480C20::TerrainAt_481740(short x, short y)
{
    unsigned char t = rows[y][x].terrain;
    if (t <= 0x20) {
        if (terrains[t].enabled || terrains[t].alias >= 0)
            return t;
    }
    return 0;
}

// 0x4817A0 — set (apply, delta 0: to h clamped to 0..8) or raise by delta
// (clamped to 0..8) the elevation of the clipped tile rect; then for the rect
// grown by one tile recompute each tile's slope byte (0x481DA0), re-seat its
// objects (slot +0x38) and notify the current player's view; refresh and
// redraw.
// Matched: the clamp bounds are int locals (`int lo = 0; if (h < lo) h = lo;`
// survives the front-end fold of unsigned < 0 as test al,al / jae; `int hi = 8`
// keeps the reload), and x/y are function-scope so every loop shares one
// spill home per counter.
MATCH_FUNC(0x4817A0)
void C_cluster_480C20::Elevate_4817A0(short x0, short y0, short x1, short y1, unsigned char h,
                                short delta, char apply)
{
    short x, y;
    S481AA0Player* pl = 0;
    if (world->players)
        pl = world->players[world->cur];
    if (!ClipRect_5CFA40(&x0, &y0, &x1, &y1, 0, 0, width - 1, height - 1))
        return;
    if (apply) {
        if (delta != 0) {
            for (y = y0; y <= y1; y++) {
                for (x = x0; x <= x1; x++) {
                    S480C20Tile* tile = &rows[y][x];
                    if (tile->f10)
                        Touch_483470(tile);
                    int v = tile->elev + delta;
                    int c = v;
                    if (c < 0)
                        c = 0;
                    if (v > 8)
                        c = 8;
                    tile->elev = c;
                }
            }
        } else {
            int lo = 0;
            if (h < lo)
                h = lo;
            int hi = 8;
            if (h > hi)
                h = hi;
            for (y = y0; y <= y1; y++) {
                for (x = x0; x <= x1; x++) {
                    S480C20Tile* tile = &rows[y][x];
                    if (tile->f10)
                        Touch_483470(tile);
                    tile->elev = h;
                }
            }
        }
    }
    if (y0 > 0)
        y0--;
    if (y1 < height - 1)
        y1++;
    if (x0 > 0)
        x0--;
    if (x1 < width - 1)
        x1++;
    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            S480C20Tile* tile = &rows[y][x];
            if (tile->f10)
                Touch_483470(tile);
            tile->shade = Slope_481DA0(x, y);
            if (tile->objCount > 0) {
                for (int i = 0; i < tile->objCount; i++) {
                    S480C20Obj* o = tile->objs[i];
                    o->Seat_38(o->x, o->y, 0);
                }
            }
            if (world->kind != 3 && pl)
                pl->fc0.Touch_4AEF90(x, y);
        }
    }
    Refresh_47C870(x0, y0, x1, y1);
    Redraw_47C740(x0, y0, x1, y1, 0);
}

// 0x481AA0 — change tile (x, y) to terrain terr; when the source has a unit
// list, redraw the tile, notify the current player's view and re-place units.
// Neighbour edge flags are refreshed either way.
MATCH_FUNC(0x481AA0)
void C_cluster_480C20::SetTerrain_481AA0(S481AA0Src* src, short x, short y, unsigned char terr,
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

// 0x481BA0 — paint terrain terr over the clipped tile rect (x0, y0)-(x1, y1)
// (when replace) and re-place each tile's units for player pl (0x480C20,
// clearing those of the old terrain); then refresh the edge flags of the
// rect grown by one tile and redraw it.
// The original keeps the (short)terr copy in the high half of its dword
// stack slot (`mov word ptr [esp+6], cx`); a plain short local is stored as a
// dword at [esp+4]. The two-short struct reproduces the slot.
MATCH_FUNC(0x481BA0)
void C_cluster_480C20::Paint_481BA0(S480C20Player* pl, int a2, short x0, short y0, short x1,
                              short y1, unsigned char terr, char replace, int remove)
{
    struct { short lo; short hi; } tv;
    tv.hi = terr;
    if (tv.hi >= terrCount)
        return;
    if (!terrains[terr].enabled) {
        if (terrains[terr].alias <= -1)
            return;
        if (terrains[terrains[terr].alias].enabled != 1)
            return;
    }
    ClipRect_5CFA40(&x0, &y0, &x1, &y1, 0, 0, width - 1, height - 1);
    if (replace || pl) {
        for (short y = y0; y <= y1; y++) {
            S480C20Tile* tile = &rows[y][x0];
            for (short x = x0; x <= x1; x++, tile++) {
                short old = tile->terrain;
                if (old != tv.hi && replace)
                    tile->terrain = terr;
                if (pl)
                    PlaceUnits_480C20(pl, a2, y, x, old, remove, -1, -1);
            }
        }
    }
    if (y0 > 0)
        y0--;
    if (y1 < height - 1)
        y1++;
    if (x0 > 0)
        x0--;
    if (x1 < width - 1)
        x1++;
    for (short yy = y0; yy <= y1; yy++) {
        for (short xx = x0; xx <= x1; xx++) {
            S480C20Tile* tile = &rows[yy][xx];
            if (tile->f10)
                Touch_483470(tile);
            Edge_482080(xx, yy);
        }
    }
    Redraw_47C740(x0, y0, x1, y1, 0);
}

// 0x481DA0 — map tile slope shape from the 8 neighbours' elevation: 0 = flat,
// 5..8 / 0xd..0x10 = one or two raised edges, 1..4 / 9..12 = raised corner.
// Map object: width +8, height +0xc, tile rows +0x8E8C (0x1C-byte tiles).
struct S481DA0Tile {            // 0x1C bytes
    unsigned char pad_00[6];
    unsigned char elev;         // +0x06
    unsigned char pad_07[0x1c - 7];
};


MATCH_FUNC(0x481DA0)
char C_cluster_480C20::Slope_481DA0(short x, short y)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return 0;
    short e = (*(S481DA0Tile ***)&rows)[y][x].elev;
    short up = e + 1;
    short down = e - 1;
    short ur, u, r, dl, l, d, ul, dr;
    if (y > 0 && x < width - 1) ur = (*(S481DA0Tile ***)&rows)[y - 1][x + 1].elev; else ur = e;
    if (y > 0) u = (*(S481DA0Tile ***)&rows)[y - 1][x].elev; else u = e;
    if (x < width - 1) r = (*(S481DA0Tile ***)&rows)[y][x + 1].elev; else r = e;
    if (x > 0 && y < height - 1) dl = (*(S481DA0Tile ***)&rows)[y + 1][x - 1].elev; else dl = e;
    if (x > 0) l = (*(S481DA0Tile ***)&rows)[y][x - 1].elev; else l = e;
    if (y < height - 1) d = (*(S481DA0Tile ***)&rows)[y + 1][x].elev; else d = e;
    if (y > 0 && x > 0) ul = (*(S481DA0Tile ***)&rows)[y - 1][x - 1].elev; else ul = e;
    if (y < height - 1 && x < width - 1) dr = (*(S481DA0Tile ***)&rows)[y + 1][x + 1].elev; else dr = e;

    if (u == up && r == up) return 0xe;
    if (l == up && d == up) return 0xd;
    if (u == up && l == up) return 0x10;
    if (r == up && d == up) return 0xf;
    if (u == up) return 6;
    if (r == up) return 8;
    if (l == up) return 5;
    if (d == up) return 7;
    if (ur == up) {
        if (l == down && d == down) return 2;
        return 10;
    }
    if (dl == up) {
        if (u == down && r == down) return 1;
        return 9;
    }
    if (ul == up) {
        if (r == down && d == down) return 3;
        return 11;
    }
    if (dr == up) {
        if (u == down && l == down) return 4;
        return 12;
    }
    return 0;
}
