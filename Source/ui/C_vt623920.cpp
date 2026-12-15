// C_vt623920 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "ui/C_vt623920.hpp"
#include "ui/C_cluster_4C5170.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);
extern float g_61c584;   // 0.0f barrier constant

// 0x4C3A50 — vtable-0x623920 constructor. Shadow base carries the proven
// 0x38-byte grid prefix and a non-virtual out-of-line dtor (EH frame); the
// helper derives from it so VC6 emits the base-ctor call and the EH state.
class B4C3A50 {
public:
    void* vtbl_00;               // +0x00 (literal 0x623920 store here)
    int field_04;                // +0x04
    GridLink4BF6B0* children_08; // +0x08
    void* map_0c;                // +0x0C
    MapTile4BF6B0** tiles_10;    // +0x10
    int width_14;                // +0x14
    int height_18;               // +0x18
    int width_m1_1c;             // +0x1C
    int height_m1_20;            // +0x20
    float field_24;              // +0x24
    int* pool_28;                // +0x28
    int* pool_2c;                // +0x2C
    int* cells_30;               // +0x30
    GridNode4BF6B0** rows_34;    // +0x34
    B4C3A50(int a1, int a2, char a3);
    ~B4C3A50();
};

// The +0x4C player pointer array's first record: +0x74 type table, whose
// +0x14C dword is passed to the owner's 0x4873F0 init.
class S4C3TypeTable {
public:
    char pad_00[0x14c];
    int field_14c;               // +0x14C
};
class S4C3Player143 {
public:
    char pad_00[0x74];
    S4C3TypeTable* tab_74;       // +0x74
};

class C_vt623920_4C3A50 : public B4C3A50 {
public:
    S4C3Map* map_38;             // +0x38
    S4C3Row rows_3c[99];         // +0x3C..+0x15E4 (0x38-byte rows)
    int count_15e4;              // +0x15E4
    S4C3Entry entries_15e8[99];  // +0x15E8..+0x1C18
    int count_1c18;              // +0x1C18
    int a_1c1c[8];               // +0x1C1C..+0x1C3C
    unsigned char byte_1c3c;     // +0x1C3C
    int field_1c40;              // +0x1C40
    S4C3Owner* obj_1c44;         // +0x1C44
    S4C3OwnerArray* array_1c48;  // +0x1C48
    C_vt623920_4C3A50(int a1, int a2, S4C3Map* map, void* src,
                      unsigned char paint);
};

#pragma intrinsic(memcpy)
MATCH_FUNC(0x4C3A50)
C_vt623920_4C3A50::C_vt623920_4C3A50(int a1, int a2, S4C3Map* map, void* src,
                                     unsigned char paint)
    : B4C3A50(a1, a2, 1)
{
    vtbl_00 = (void*)0x623920;
    map_38 = map;
    if (src != 0)
    {
        memcpy((void*)((char*)this + 0x3c), src, 0x1be0);
    }
    else
    {
        count_15e4 = 0;
        count_1c18 = 0;
    }
    field_24 = 3.0f;
    field_1c40 = 0;
    byte_1c3c = paint;
    S4C3Owner* obj = new S4C3Owner(map_38);
    obj_1c44 = obj;
    S4C3Player143* pl = *(S4C3Player143**)map_38->players_4c;
    int arg = *(int*)((char*)pl->tab_74 + 0x14c);
    obj->Init_4873F0(arg);
    array_1c48 = 0;
}
#pragma function(memcpy)

class Td4c3b60 {
public:
    void Other_4c3b60();
};
MATCH_FUNC(0x4C3B40)
C_vt623920* C_vt623920::D_4C3B40(int flags)
{
    ((Td4c3b60*)this)->Other_4c3b60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// ---- vtable-0x623920 row class: types and layout live in ui/C_vt623920.hpp ----
class T4C3World {
public:
    void Paint_481BA0(int a1, int a2, int a3, int a4, unsigned short a5,
                  unsigned short a6, char a7, int a8, int a9);
};
class S5EC700 {
public:
    void Clear_5EC700();
};
// ---- owned +0x1C44/+0x1C48 types live in ui/C_vt623920.hpp ----

// The class destructor (0x4C3B60). Helper name carries the address suffix so
// match.py can find VC6's mangled destructor symbol. Set the 0x623920 vptr,
// release the +0x1C44 owner object (its dtor 4872F0 then free 5F90B0), walk the
// +0x1C48 entry array's per-entry node chains (each node's +0x18 link becomes
// the new head), free the array, then the automatic base dtor 4BF2A0.
class S4C3BaseB60 {
public:
    virtual void Vt_00();        // polymorphic by +0; dtor stays non-virtual
    ~S4C3BaseB60();              // non-virtual base dtor call (masked)
    char pad_04[0x38 - 4];
};
class C_vt623920_4C3B60 : public S4C3BaseB60 {
public:
    char pad_38[0x1c44 - 0x38];
    S4C3Owner* obj_1c44;         // +0x1C44
    S4C3OwnerArray* array_1c48;  // +0x1C48
    ~C_vt623920_4C3B60();
};
MATCH_FUNC(0x4C3B60)
C_vt623920_4C3B60::~C_vt623920_4C3B60()
{
    S4C3Owner* obj = obj_1c44;
    if (obj != 0)
    {
        obj->D_4872F0();
        sub_5F90B0(obj);
    }
    if (array_1c48 != 0)
    {
        for (int i = 0; i < array_1c48->count; i++)
        {
            S4C3OwnerNode* p = array_1c48->items[i].node;
            while (p != 0)
            {
                S4C3OwnerNode* next = p->next_18;
                sub_5F90B0(p);
                array_1c48->items[i].node = next;
                p = array_1c48->items[i].node;
            }
        }
        S4C3OwnerArray* arr = array_1c48;
        sub_5F90B0(arr);
    }
}

#pragma intrinsic(memset)
MATCH_FUNC(0x4C3C20)
char C_vt623920::Generate_4C3C20()
{
    if (paint_1c3c != 0)
    {
        unsigned short x1 = width - 1;
        unsigned short y1 = height - 1;
        ((T4C3World*)map)->Paint_481BA0(
            (int)*(void**)map_38->players_4c, (int)map_38, 0, 0,
            x1, y1, 1, 0, 0);
    }
    memset(pool_28, 0x01010101, height * width);
    ClearLinks_4BF840();
    for (int k = 0; k < 8; k++)
        a_1c1c[k] = 0;
    for (int i = 0; i < row_count_15e4; i++)
    {
        S4C3Row* p = &rows_3c[i];
        PlaceRow_4C3CD0(p);
    }
    ((S5EC700*)*(void**)((char*)map + 0x8eec))->Clear_5EC700();
    return 1;
}
#pragma function(memset)

MATCH_FUNC(0x4C3CD0)
void C_vt623920::PlaceRow_4C3CD0(S4C3Row* a2)
{
    unsigned char st = a2->state_09;
    if (st == 1)
    {
        int v = height * width * a2->count_14 / 10000;
        a2->count_14 = v;
        if (v < 1)
            a2->count_14 = 1;
    }
    else if (st == 2)
    {
        int v = ((int)map_38->player_count_48 - 1) * a2->count_14;
        a2->count_14 = v;
        if (v < 1)
            a2->count_14 = 1;
    }
    int id = a2->land_id_20;
    if (id >= 0)
    {
        int i = 0;
        if (entry_count_1c18 > 0)
        {
            int* p = (int*)((char*)this + 0x15ec);
            do
            {
                if (p[1] == a2->land_id_20)
                    PlaceAround_4C4700(a2, p[-1], p[0], a2->min_dist_24, a2->max_dist_28, i);
                i++;
                p += 4;
            } while (i < entry_count_1c18);
        }
    }
    else
    {
        if (id == -1)
        {
            PlaceRandom_4C4460(a2);
            return;
        }
        if (id == -2)
            PlaceScattered_4C41A0(a2, a2->min_dist_24);
    }
}

// 0x4C3F70 — test whether (x,y) lies inside the +0x15EC entry square of the
// row's +0x24 id. Entries are 0x10-byte (x,y,id,value) records; the scan uses
// abs(x-ex) and abs(y-ey) both strictly under id. Returns 1 on a hit, 0 else.
// The `0 < n` guard form reproduces the original's counter registers
// (n in edi, i in esi) — `n > 0` swaps them.
MATCH_FUNC(0x4C3F70)
char C_vt623920::InEntrySquare_4C3F70(S4C3Row* a1, int x, int y)
{
    int id = a1->min_dist_24;
    if (id > -1)
    {
        int i = 0, n = entry_count_1c18;
        if (0 < n)
        {
            int* p = (int*)((char*)this + 0x15ec);
            for (; i < n; i++, p += 4)
            {
                int dx = x - p[-1];
                if (dx < 0)
                    dx = -dx;
                int dy = y - p[0];
                if (dy < 0)
                    dy = -dy;
                if (dx < id && dy < id)
                    return 1;
            }
        }
    }
    return 0;
}

// 0x4C3FD0 — paint a minimap square: for every tile in the radius-r box
// around (x,y), look up the player's terrain colour table and, when the
// tile's terrain entry is not the 0.0f barrier constant, write the colour
// byte into the +0x2C cell row. The player search walks the +0x4C array of
// map objects; each +0x74 table is indexed by pi, and the resulting entry's
// +0x6E short terrain selects the +0x60 float-table array.
//
// WIP (288 vs 290). Fixed a logic bug: the colour is written only when the
// terrain entry is > the 0.0f constant (`test ah,0x41`), not when != it.
// permute (132 -> 42 lines) found the definition order below. Left: the
// player search keeps n in esi, i in eax and the cursor on the stack, and
// the found arm re-indexes field_4c[i]; ours keeps i on the stack and the
// cursor in edi (also farr/x1 swap arg-slot homes). Tried field_4c[i] in
// the found arm, index-only loops, a separate i<n test after the loop.
// W5-06: the found arm re-indexing `m->field_4c[i]` without the `if (n > 0)`
// wrapper (79) and an all-indexed loop (134) are worse than this body (43).
WIP_FUNC(0x4C3FD0)
void C_vt623920::PaintSquare_4C3FD0(int x, int y, int r, unsigned char colour, int pi)
{
    int y0 = y - r;
    S4C3Map* m = map_38;
    int y1 = y + r;
    int x0 = x - r;
    float* farr = 0;
    int x1 = r + x;
    int n = m->player_count_48;
    if (n > 0)
    {
        int* slots = (int*)m->players_4c;
        for (int i = 0; i < n; i++, slots++)
        {
            int obj = *slots;
            int* q = *(int**)(obj + 0x74);
            if (q[pi] != 0)
            {
                int obj2 = *slots;
                int* q2 = *(int**)(obj2 + 0x74);
                int ent = q2[pi];
                short terr = *(short*)(ent + 0x6e);
                farr = (float*)((int*)m->terrain_tables_60)[terr];
                break;
            }
        }
    }
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    for (int yy = y0; yy <= y1; yy++)
    {
        for (int xi = x0; xi <= x1; xi++)
        {
            if (farr != 0)
            {
                unsigned char terr = tiles[yy][xi].terrain;
                if (farr[terr] > g_61c584)
                    ((unsigned char**)(void*)pool_2c)[yy][xi] = colour;
            }
        }
    }
}

// ---- 0x4C41A0..0x4C4700 placement passes ----
extern float g_61c588;   // 0.5f
extern int __cdecl rand_5FCA45();
struct S4C4Costs { float v[0x20]; };
class S4C4Zones {
public:
    int Get_5EC5D0(float* costs, int n, int* index);
};
class S4C4Type {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual char V24(void* player, float fx, float fy, int a4, int a5,
        int a6, int a7, int a8, int a9, int a10, int a11, int a12);
    char pad_04[0x10 - 4];
    short class_10;              // +0x10
    char pad_12[0x16 - 0x12];
    short kind_16;               // +0x16
    char pad_18[0x34 - 0x18];
    float f34;                   // +0x34
    float f38;                   // +0x38
    char pad_3c[0x6e - 0x3c];
    short terrain_6e;            // +0x6E
};
class S4C4Attrs {
public:
    char pad_00[0x148];
    float f148;                  // +0x148
    char pad_14c[0x150 - 0x14c];
    float f150;                  // +0x150
};
class S4C4Player {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual char VA4(int type, float fx, float fy, int a4, int a5);
    char pad_04[0x74 - 4];
    S4C4Type** types_74;         // +0x74
    char pad_78[0xa8 - 0x78];
    S4C4Attrs* attrs_a8;         // +0xA8
    int Get_48F970();
};

// 0x4C41A0 — row id -2: scatter the row's objects over the whole map (like
// 4C4460) but skip cells inside any +0x15E8 entry square (4C3F70).
MATCH_FUNC(0x4C41A0)
void C_vt623920::PlaceScattered_4C41A0(S4C3Row* row, int a3)
{
    int spread = row->spread_34;
    int inner = spread * 10 / 14;
    GridNode4BF6B0 node;
    InitNode_4BF6B0((int*)&node);
    CollectOccupied_4C3DB0(&node, -1, -1, -1, -1);
    int pi = row->player_1c > -1 ? row->player_1c : 0;
    S4C4Player* pl = ((S4C4Player**)map_38->players_4c)[pi];
    S4C4Type* ty = pl->types_74[row->type_00];
    int idx;
    region_1c40 = ((S4C4Zones*)*(void**)((char*)map + 0x8eec))->Get_5EC5D0(
        ((float**)map_38->terrain_tables_60)[ty->terrain_6e], 0x20, &idx);
    int budget = row->count_14;
    int x, y, c;
    {
        while (Pop_4BF790(&node, &x, &y, &c))
        {
            if (budget <= 0)
                break;
            if (((C_cluster_4C5170*)this)->Uniform_4C5170(x, y, spread, inner))
            {
                if ((row->terrain_04 < 0 || tiles[y][x].terrain == row->terrain_04)
                    && !InEntrySquare_4C3F70(row, x, y))
                {
                    float fx = (float)x;
                    float fy = (float)y;
                    if (ty->f34 - (short)ty->f34 > g_61c584)
                    {
                        float t = fx;
                        t += g_61c588;
                        fx = t;
                    }
                    if (ty->f38 - (short)ty->f38 > g_61c584)
                    {
                        float t = fy;
                        t += g_61c588;
                        fy = t;
                    }
                    if (!ty->V24(pl, fx, fy, 0, 0, 1, 1, 1, 0, 1, 0, 1))
                    {
                        UnlinkSquare2_4C4100(x, y, row->clear_2c);
                        UnlinkSquare2_4C4100(x, y, row->clear_30);
                        switch (row->mode_08)
                        {
                        case 2:
                            PlaceClump_4C4DD0((int)row, x, y, (int)pl);
                            break;
                        case 1:
                            M_4C4C00((int)row, x, y, (int)pl);
                            break;
                        case 0:
                            pl->VA4(row->type_00, fx, fy, 0, 1);
                            break;
                        }
                        PaintSquare_4C3FD0(x, y, row->clear_2c, 0, row->type_00);
                        budget--;
                    }
                }
            }
        }
    }
    Detach_4BF6E0(&node);
}

// 0x4C4460 — row id -1: random pass over all occupied cells; each cell with a
// uniform terrain ring (4C5170), the wanted terrain and a free slot (type
// slot 0x24) places the object (mode 0 direct via slot 0xA4, 1 = 4C4C00,
// 2 = 4C4DD0 clump), unlinks two radii and paints the minimap square.
// `while (Pop)` (rotated by VC6) gives the original two-Pop loop.
MATCH_FUNC(0x4C4460)
void C_vt623920::PlaceRandom_4C4460(S4C3Row* row)
{
    int spread = row->spread_34;
    int inner = spread * 10 / 14;
    GridNode4BF6B0 node;
    InitNode_4BF6B0((int*)&node);
    CollectOccupied_4C3DB0(&node, -1, -1, -1, -1);
    int pi = row->player_1c > -1 ? row->player_1c : 0;
    S4C4Player* pl = ((S4C4Player**)map_38->players_4c)[pi];
    S4C4Type* ty = pl->types_74[row->type_00];
    int idx;
    region_1c40 = ((S4C4Zones*)*(void**)((char*)map + 0x8eec))->Get_5EC5D0(
        ((float**)map_38->terrain_tables_60)[ty->terrain_6e], 0x20, &idx);
    int budget = row->count_14;
    int x, y, c;
    {
        while (Pop_4BF790(&node, &x, &y, &c))
        {
            if (budget <= 0)
                break;
            if (((C_cluster_4C5170*)this)->Uniform_4C5170(x, y, spread, inner))
            {
                if (row->terrain_04 < 0 || tiles[y][x].terrain == row->terrain_04)
                {
                    float fx = (float)x;
                    float fy = (float)y;
                    if (ty->f34 - (short)ty->f34 > g_61c584)
                    {
                        float t = fx;
                        t += g_61c588;
                        fx = t;
                    }
                    if (ty->f38 - (short)ty->f38 > g_61c584)
                    {
                        float t = fy;
                        t += g_61c588;
                        fy = t;
                    }
                    if (!ty->V24(pl, fx, fy, 0, 0, 1, 1, 1, 0, 1, 0, 1))
                    {
                        UnlinkSquare2_4C4100(x, y, row->clear_2c);
                        UnlinkSquare2_4C4100(x, y, row->clear_30);
                        switch (row->mode_08)
                        {
                        case 2:
                            PlaceClump_4C4DD0((int)row, x, y, (int)pl);
                            break;
                        case 1:
                            M_4C4C00((int)row, x, y, (int)pl);
                            break;
                        case 0:
                            pl->VA4(row->type_00, fx, fy, 0, 1);
                            break;
                        }
                        PaintSquare_4C3FD0(x, y, row->clear_2c, 0, row->type_00);
                        budget--;
                    }
                }
            }
        }
    }
    Detach_4BF6E0(&node);
}

// 0x4C4700 — place the row's objects around entry (x,y) (radius a4): zone-map
// costs from the type's terrain table with the start terrain forced to 1.0,
// cells must share the start zone and lie on the box border; type kind 0x1B
// delegates to 4C52D0. Struct copy of the 0x20-float table = rep movsd.
MATCH_FUNC(0x4C4700)
void C_vt623920::PlaceAround_4C4700(S4C3Row* row, int x, int y, int a4, int a5, int a6)
{
    int spread = row->spread_34;
    int inner = spread * 10 / 14;
    int x0 = x - a4;
    int y0 = y - a4;
    int x1 = x + a4;
    int y1 = y + a4;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    GridNode4BF6B0 node;
    InitNode_4BF6B0((int*)&node);
    CollectOccupied_4C3DB0(&node, x, y, a4, a5);
    int pi = 0;
    if (row->player_1c > -1)
        pi = row->player_1c;
    else if (entries_15e8[a6].value > 0)
        pi = entries_15e8[a6].value;
    S4C4Player* pl = ((S4C4Player**)map_38->players_4c)[pi];
    S4C4Type* ty = pl->types_74[row->type_00];
    if (ty == 0)
        return;
    if (ty->kind_16 == 0x1b)
    {
        M_4C52D0(row, a4, a5, pi);
        region_1c40 = 0;
        Detach_4BF6E0(&node);
        return;
    }
    S4C4Costs costs = *((S4C4Costs**)map_38->terrain_tables_60)[ty->terrain_6e];
    int idx;
    costs.v[tiles[y][x].terrain] = 1.0f;
    region_1c40 = ((S4C4Zones*)*(void**)((char*)map + 0x8eec))->Get_5EC5D0(costs.v, 0x20, &idx);
    unsigned char zone = ((S5EC090*)region_1c40)->Get_5EC090(x, y);
    int budget = row->count_14;
    if (row->type_00 == 0x53 && budget == 1)
        budget = (int)pl->attrs_a8->f150;
    int px, py, c;
    while (Pop_4BF790(&node, &px, &py, &c))
    {
        if (budget <= 0)
            break;
        if (InEntrySquare_4C3F70(row, px, py))
            continue;
        if (zone != ((S5EC090*)region_1c40)->Get_5EC090(px, py))
            continue;
        if (!((C_cluster_4C5170*)this)->Uniform_4C5170(px, py, spread, inner))
            continue;
        if (row->terrain_04 >= 0 && tiles[py][px].terrain != row->terrain_04)
            continue;
        if (px > x0 && px < x1 && py > y0 && py < y1)
            continue;
        float fx = (float)px;
        float fy = (float)py;
        if (ty->f34 - (short)ty->f34 > g_61c584)
        {
            float t = fx;
            t += g_61c588;
            fx = t;
        }
        if (ty->f38 - (short)ty->f38 > g_61c584)
        {
            float t = fy;
            t += g_61c588;
            fy = t;
        }
        if (!ty->V24(pl, fx, fy, 0, 0, 1, 1, 1, 1, 1, 0, 1))
        {
            UnlinkSquare2_4C4100(px, py, row->clear_2c);
            UnlinkSquare2_4C4100(px, py, row->clear_30);
            switch (row->mode_08)
            {
            case 2:
                PlaceClump_4C4DD0((int)row, px, py, (int)pl);
                break;
            case 1:
                M_4C4C00((int)row, px, py, (int)pl);
                break;
            case 0:
            {
                int t = row->type_00;
                if (t == 0x6d && pl->attrs_a8->f148 > g_61c584 && !pl->Get_48F970())
                    t = 0x1bc;
                if (row->type_00 == 0x53 && rand_5FCA45() > 0x3fff)
                    t = 0x125;
                pl->VA4(t, fx, fy, 0, 1);
                break;
            }
            }
            PaintSquare_4C3FD0(px, py, row->clear_2c, 0, row->type_00);
            budget--;
        }
        else
        {
            UnlinkSquare2_4C4100(px, py, row->clear_2c);
            if (row->mode_08 == 0 && node.next == 0 && ty->class_10 != 0x32)
                pl->VA4(row->type_00, fx, fy, 0, 1);
            PaintSquare_4C3FD0(px, py, row->clear_2c, 0, row->type_00);
        }
    }
    region_1c40 = 0;
    Detach_4BF6E0(&node);
}
