// rge_rmm_object_generator.cpp: TU150 of the original link order (0x4C3A50-0x4C5540), low confidence; name: inferred: core vt:0x623920 RGE_RMM_Object_Generator.
// Classes: vt:0x623920 nv:0x4BF6B0 nv:0x4C5170; RMM object generator
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4BF6B0.cpp, Source/ui/C_cluster_4C5170.cpp, Source/ui/C_vt623920.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt623920.cpp
// RGE_RMM_Object_Generator — bodies moved out of free_ui.cpp by owner evidence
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
#include "ui/C_vt622368.hpp"   // folded: PlyQ_4C3FD0, S4C3Player143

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

class Td4c3b60 {
public:
    void Other_4c3b60();
};

// ---- vtable-0x623920 row class: types and layout live in ui/C_vt623920.hpp ----
class T4C3World {
public:
    void Paint_481BA0(int a1, int a2, int a3, int a4, unsigned short a5,
                  unsigned short a6, char a7, int a8, int a9);
};
#include "engine-late/C_zonemap.hpp"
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

// ---- from Source/ui/C_cluster_4BF6B0.cpp
#include "C_cluster_4BF6B0.hpp"
#include <math.h>
#include "ui/S47GetBulk.hpp"
#include "ui/S47D9F0.hpp"
#include "ui/C_cluster_47DA00.hpp"

// The child payload destroys through virtual slot +0 with argument 1.
class TVt4BF2A0 {
public:
    virtual void slot_00(int a1);
};

// 0x4BF310 — run the child generators: insertion-sort the +0x08 child links
// by each child's +0x24 priority (0x409DF0, ascending), log, then run every
// child through its virtual slot +4 (pumping the comm object first); 0 as
// soon as one fails.
#include "game/C_global_66451C.hpp"   // g_comm_handler_664520
class T4BF310Obj {
public:
    virtual void slot_00(int a1);
    virtual char slot_04();
    float Get_409DF0();
};
struct T4BF310Link { T4BF310Obj* obj; T4BF310Link* next; };
extern int g_669558;
typedef void (__cdecl* Log3_4BF310)(int, char*, int);

// 0x4BF9D0 — A* search on the byte state grid (+0x2C rows) from (a1,a2) to
// (*a3,*a4) with per-terrain costs a5: 4 straight steps (states 7/6/4/5),
// 4 diagonals (8/9/0xA/0xB, cost x1.36) allowed only when both adjacent
// straight steps are open; reaching the goal cell (state 2) stores the step
// cell in *a3/*a4.
// WIP (2336 bytes, distance 18; was 599). The terrain byte is one
// function-scope `t` read twice per step (`if (BF_COST[t] > 0) ng = g +
// BF_COST[t]`): a twice-used variable is spilled like the original's
// `mov [esp+18],dl; mov eax,[esp+18]; and eax,ff`, where `float* c` or a single
// use kept it in a register; the W step indexes through a tile pointer (the
// original's dead `lea eax,[ecx+eax*4]`). One function-scope `ng` (24 refs)
// and `h` shared by all four straight steps, and a separate okE for the east
// step (okW/okE share one byte slot) give the original's frame (0x24) and
// slots. Left: hm1 [esp+2c] and the slot shared by the west-diagonal p spills
// and the sqrt temp [esp+28] are swapped (hm1 has 4 refs, the temps 3, so
// hm1 sorts first; the original needs the temp slot first); the east-south
// diagonal schedules `fadd [ng]` before the two loads; the final n->next
// test loads n into ecx instead of edx.
// 2026-12-17: slotlog lists the 3-ref slots as `?` spill pieces of the
// register-allocated diagonal pointers, so one shared `p`/`pd` (W block or
// function scope) or a named sqrt operand (int/double d2) leaves the list
// unchanged (18).
// blk-near 2026-12-18: 3 tries + cached guided_search (no improvement), best blk 18 (baseline), no drop.
// Tried split float dist declaration/assignment (18), swap hm1/wm1 declaration order (23), swap sqrt sum dx*dx+dy*dy (18);
// guided_search 18 -> 18.
#define BF_POOL ((unsigned char**)pool_2c)
#define BF_PX ((int*)a3)
#define BF_PY ((int*)a4)
#define BF_COST ((float*)a5)
#undef BF_POOL
#undef BF_PX
#undef BF_PY
#undef BF_COST

// 0x4C2790 — RMS tile test at (x,y): with radius > 0 every tile within the
// clamped square must have terrain `need` (never 0xFF) and elevation >=
// minElev, else 0; then return the count of tiles in the clamped 5x5 whose
// elevation byte equals `terr`.
// The row pointer lives in the outer for: `p = &rows[y0][x0], j = y0` init and
// `j++, p = &rows[j][x0]` step (VC6 then loads the next row before the test,
// as orig); the box bounds are shared function-scope locals.
#include "ui/RmMap_4C2790.hpp"

// 0x4C4C00 — walk the node list built by 0x4C3DB0: pop nodes, check the map
// terrain against a1's +0x04, round the tile record's two float offsets
// (adding 0.5 when fractional), call the tile's vtable slot 0x24, and on a
// false result call a4's slot 0xA4 then decrement the budget.
struct S4C4C00Target {
    int index_00;                 // +0x00
    int terrain_04;               // +0x04 signed desired terrain
    char pad_08[4];
    int count_0c;                 // +0x0C
    int scale_10;                 // +0x10
    char pad_14[4];
    int size_18;                  // +0x18
};

class S4C4C00Tile {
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
    virtual char V24(void* a1, float fa, float fb, int a4, int a5,
        int a6, int a7, int a8, int a9, int a10, int a11, int a12);
    virtual void V28(float* fx, float* fy, void* map, int a4);
    char pad_04[0x34 - 4];
    float f34;                    // +0x34
    float f38;                    // +0x38
};

class S4C4C00Obj {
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
    virtual char VA4(int idx, float fa, float fb, int a3, int a4);
    char pad_04[0x74 - 4];
    S4C4C00Tile** tiles_74;       // +0x74 array indexed by a1->index_00
};

#undef BF_POOL
#undef BF_PX
#undef BF_PY
#undef BF_COST

// ---- from Source/ui/C_cluster_4C5170.cpp
#include "C_cluster_4C5170.hpp"

// 0x4C52D0 — kind-0x1B rows (4C4700): build the +0x1C48 region array once
// (0x487370 on the +0x1C44 owner with player 0's type 0x53, then 0x485620),
// then walk player pi's region list: place the row type along each region's
// edge (x up to x2 and y toward y2), and for regions of at least four cells
// place one of four corner types (0x29B/0x293/0x40/0x58, each at most once)
// at the region's middle.
#include "ui/C_vt623920.hpp"
extern float g_61c598;           // 1.0f
struct S4C52D0Node {
    char pad_00[4];
    char on_04;                  // +0x04
    char pad_05[3];
    int x_08;                    // +0x08
    int y_0c;                    // +0x0C
    int x2_10;                   // +0x10
    int y2_14;                   // +0x14
    S4C52D0Node* next_18;        // +0x18
};
struct S4C52D0Arr {
    int count;
    struct { S4C52D0Node* node; int f04; } items[1];
};
class S4C52D0Player {
public:
#define V4C52(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4C52(0) V4C52(1) V4C52(2) V4C52(3) V4C52(4) V4C52(5) V4C52(6) V4C52(7) V4C52(8) V4C52(9)
#undef V4C52
    virtual void v40();
    virtual char VA4(int type, float fx, float fy, int a4, int a5);
    char pad_04[0x74 - 4];
    void** types_74;             // +0x74
};
class T4C52D0Gen { public: S4C3OwnerArray* Analyze_485620(); };
class T4C52D0Own { public: T4C52D0Gen* GetQuadtree_487370(void* type, int r, int a5, int one); };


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
        memcpy(((char*)this + 0x3c), src, 0x1be0);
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
    RGE_Player* pl = *(RGE_Player**)map_38->players_4c;
    int arg = *(int*)((char*)pl->masters_74 + 0x14c);
    obj->Init_4873F0(arg);
    array_1c48 = 0;
}
#pragma function(memcpy)
#pragma intrinsic(memcpy)

#pragma function(memcpy)
MATCH_FUNC(0x4C3B40)
RGE_RMM_Object_Generator* RGE_RMM_Object_Generator::D_4C3B40(int flags)
{
    ((Td4c3b60*)this)->Other_4c3b60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#pragma intrinsic(memcpy)

#pragma function(memcpy)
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
#pragma intrinsic(memcpy)

#pragma function(memcpy)
#pragma intrinsic(memset)
MATCH_FUNC(0x4C3C20)
char RGE_RMM_Object_Generator::Generate_4C3C20()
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
    ((TZoneMapList*)*(void**)((char*)map + 0x8eec))->Clear_5EC700();
    return 1;
}
#pragma function(memset)
#pragma intrinsic(memcpy)
#pragma function(memset)

#pragma function(memcpy)
MATCH_FUNC(0x4C3CD0)
void RGE_RMM_Object_Generator::PlaceRow_4C3CD0(S4C3Row* a2)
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
#pragma intrinsic(memcpy)

// 0x4C3DB0 — clear the head node's links, choose the square around (a2,a3)
// with radius a5 (a five-arg method; a4 is unused; negative coordinates fall
// back to the whole grid), then chain every occupied cell in row/column order
// through Insert_4BF7D0 onto the head node. Afterwards a random pass picks
// (span_x*span_y)/4 cells and appends the occupied ones to the head.
// Matched by: two separate link stores (+0x10 first), x0/y0/x1/y1 in that
// order, and one `c = &rows[y][x]` local passed to Insert and kept as p.
MATCH_FUNC(0x4C3DB0)
void RGE_RANDOM_MAP_MODULE::CollectOccupied_4C3DB0(GridNode4BF6B0* head, int a2, int a3, int a4, int a5)
{
    head->next = 0;
    head->prev = 0;
    int x0, y0, x1, y1;
    if (a2 < 0 || a3 < 0 || a5 < 0)
    {
        x0 = y0 = 0;
        x1 = width - 1;
        y1 = height - 1;
    }
    else
    {
        x0 = a2 - a5;
        y0 = a3 - a5;
        x1 = a2 + a5;
        y1 = a3 + a5;
        if (x0 < 0)
            x0 = 0;
        if (y0 < 0)
            y0 = 0;
        if (x1 >= width)
            x1 = width - 1;
        if (y1 >= height)
            y1 = height - 1;
    }
    GridNode4BF6B0* p = head;
    for (int y = y0; y <= y1; y++)
    {
        for (int x = x0; x <= x1; x++)
        {
            if (pool_2c[y][x] != 0)
            {
                GridNode4BF6B0* c = &rows[y][x];
                Insert_4BF7D0(p, c);
                p = c;
            }
        }
    }
    int span_x = x1 - x0 - 1;
    int span_y = y1 - y0 - 1;
    if (span_x > 1 && span_y > 1)
    {
        int count = (span_x * span_y) / 4;
        for (int i = 0; i < count; i++)
        {
            int rx = x0 + rand_5FCA45() * span_x / 32767;
            int ry = y0 + rand_5FCA45() * span_y / 32767;
            if (pool_2c[ry][rx] != 0)
                Insert_4BF7D0(head, &rows[ry][rx]);
        }
    }
}

#pragma function(memcpy)
// 0x4C3F70 — test whether (x,y) lies inside the +0x15EC entry square of the
// row's +0x24 id. Entries are 0x10-byte (x,y,id,value) records; the scan uses
// abs(x-ex) and abs(y-ey) both strictly under id. Returns 1 on a hit, 0 else.
// The `0 < n` guard form reproduces the original's counter registers
// (n in edi, i in esi) — `n > 0` swaps them.
MATCH_FUNC(0x4C3F70)
char RGE_RMM_Object_Generator::InEntrySquare_4C3F70(S4C3Row* a1, int x, int y)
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
#pragma intrinsic(memcpy)

#pragma function(memcpy)
// 0x4C3FD0 — paint a minimap square: for every tile in the radius-r box
// around (x,y), look up the player's terrain colour table and, when the
// tile's terrain entry is not the 0.0f barrier constant, write the colour
// byte into the +0x2C cell row. The player search walks the +0x4C array of
// map objects; each +0x74 table is indexed by pi, and the resulting entry's
// +0x6E short terrain selects the +0x60 float-table array.
//
// The colour is written only when the terrain entry is > the 0.0f constant
// (`test ah,0x41`). The player search indexes players_4c[i] directly (VC6
// strength-reduces the test into a stack cursor; the found arm re-indexes);
// `farr = 0` right before the loop shares the zero register with i; the
// definition order x0, y0, y1, m, x1 (brute force) fixes the arg-slot homes.
MATCH_FUNC(0x4C3FD0)
void RGE_RMM_Object_Generator::PaintSquare_4C3FD0(int x, int y, int r, unsigned char colour, int pi)
{
    int x0 = x - r;
    int y0 = y - r;
    int y1 = y + r;
    S4C3Map* m = map_38;
    int x1 = r + x;
    int n = m->player_count_48;
    float* farr = 0;
    for (int i = 0; i < n; i++)
    {
        if (((int*)((RGE_Player**)m->players_4c)[i]->masters_74)[pi] != 0)
        {
            farr = (float*)((int*)m->terrain_tables_60)[*(short*)(((int*)((RGE_Player**)m->players_4c)[i]->masters_74)[pi] + 0x6e)];
            break;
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
#pragma intrinsic(memcpy)

// 0x4C4100 — unlink the square around (a1,a2) with radius a3: clamp the lower
// bounds to 0 and the upper bounds to width-1/height-1, then for each row walk
// the cell nodes from x0..x1 through Unlink_4BF810, stepping a node 0x18.
MATCH_FUNC(0x4C4100)
void RGE_RANDOM_MAP_MODULE::UnlinkSquare2_4C4100(int a1, int a2, int a3)
{
    int x0 = a1 - a3;
    int y0 = a2 - a3;
    int x1 = a1 + a3;
    int y1 = a2 + a3;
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
        if (x0 > x1)
            continue;
        for (int xx = x0; xx <= x1; xx++)
            Unlink_4BF810(&rows[yy][xx]);
    }
}

#pragma function(memcpy)
// 0x4C41A0 — row id -2: scatter the row's objects over the whole map (like
// 4C4460) but skip cells inside any +0x15E8 entry square (4C3F70).
MATCH_FUNC(0x4C41A0)
void RGE_RMM_Object_Generator::PlaceScattered_4C41A0(S4C3Row* row, int a3)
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
#pragma intrinsic(memcpy)

#pragma function(memcpy)
// 0x4C4460 — row id -1: random pass over all occupied cells; each cell with a
// uniform terrain ring (4C5170), the wanted terrain and a free slot (type
// slot 0x24) places the object (mode 0 direct via slot 0xA4, 1 = 4C4C00,
// 2 = 4C4DD0 clump), unlinks two radii and paints the minimap square.
// `while (Pop)` (rotated by VC6) gives the original two-Pop loop.
MATCH_FUNC(0x4C4460)
void RGE_RMM_Object_Generator::PlaceRandom_4C4460(S4C3Row* row)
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
#pragma intrinsic(memcpy)

#pragma function(memcpy)
// 0x4C4700 — place the row's objects around entry (x,y) (radius a4): zone-map
// costs from the type's terrain table with the start terrain forced to 1.0,
// cells must share the start zone and lie on the box border; type kind 0x1B
// delegates to 4C52D0. Struct copy of the 0x20-float table = rep movsd.
MATCH_FUNC(0x4C4700)
void RGE_RMM_Object_Generator::PlaceAround_4C4700(S4C3Row* row, int x, int y, int a4, int a5, int a6)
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
#pragma intrinsic(memcpy)

MATCH_FUNC(0x4C4C00)
void RGE_RANDOM_MAP_MODULE::M_4C4C00(int a1, int a2, int a3, int a4)
{
    S4C4C00Target* tgt = (S4C4C00Target*)a1;
    GridNode4BF6B0 node;
    InitNode_4BF6B0((int*)&node);

    CollectOccupied_4C3DB0(&node, a2, a3, 0, tgt->size_18);

    int budget = tgt->count_0c;
    int scale = tgt->scale_10;
    budget += rand_5FCA45() * (scale << 1) / 32767 - scale;
    if (budget < 1)
        budget = 1;

    int a, b, c;
    {
        S4C4C00Obj* obj = (S4C4C00Obj*)a4;
        while (Pop_4BF790(&node, &a, &b, &c))
        {
            if (budget <= 0)
                break;
            char skip = 0;
            if (tgt->terrain_04 >= 0)
            {
                if (tiles[b][a].terrain != tgt->terrain_04)
                    skip = 1;
            }
            if (!skip)
            {
                float fa = (float)a;
                float fb = (float)b;
                S4C4C00Tile* tile = obj->tiles_74[tgt->index_00];
                if (tile->f34 - (short)tile->f34 > g_61c584)
                {
                    float t = fa;
                    t += g_61c588;
                    fa = t;
                }
                if (tile->f38 - (short)tile->f38 > g_61c584)
                {
                    float t = fb;
                    t += g_61c588;
                    fb = t;
                }
                char ok = tile->V24(obj, fa, fb, 0, 0, 1, 1, 1, 0, 1, 0, 1);
                if (!ok)
                {
                    obj->VA4(tgt->index_00, fa, fb, 0, 1);
                    budget--;
                }
            }
        }
    }
    Detach_4BF6E0(&node);
}

// 0x4C4DD0 — clump placement (mode 2): flood outward from (x,y) through the
// node list. Each popped cell places one a1->index_00 object (the tile's
// slot 0x28 snaps the position, a4's slot 0xA4 creates it), clears the
// +0x2C cell, then pushes each of the four neighbours inside the radius-
// a1->size_18 box that the tile's slot 0x24 accepts, keyed by rand().
MATCH_FUNC(0x4C4DD0)
void RGE_RANDOM_MAP_MODULE::PlaceClump_4C4DD0(int a1, int a2, int a3, int a4)
{
    S4C4C00Target* tgt = (S4C4C00Target*)a1;
    S4C4C00Obj* obj = (S4C4C00Obj*)a4;
    float fx, fy;
    GridNode4BF6B0 node;
    node.next = 0;
    node.prev = 0;
    InitNode_4BF6B0((int*)&node);
    Insert_4BF7D0(&node, &rows[a3][a2]);
    int r = tgt->size_18;
    int x0 = a2 - r;
    int y0 = a3 - r;
    int x1 = a2 + r;
    int y1 = a3 + r;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= width)
        x1 = width - 1;
    if (y1 >= height)
        y1 = height - 1;
    int budget = tgt->count_0c;
    int scale = tgt->scale_10;
    budget += rand_5FCA45() * (scale << 1) / 32767 - scale;
    if (budget < 1)
        budget = 1;
    int x, y, c;
    while (Pop_4BF790(&node, &x, &y, &c))
    {
        if (budget <= 0)
            break;
        S4C4C00Tile* tile = obj->tiles_74[tgt->index_00];
        fx = (float)x;
        fy = (float)y;
        if (tile->f34 - (short)tile->f34 > g_61c584)
        {
            float t = fx;
            t += g_61c588;
            fx = t;
        }
        if (tile->f38 - (short)tile->f38 > g_61c584)
        {
            float t = fy;
            t += g_61c588;
            fy = t;
        }
        tile->V28(&fx, &fy, *(void**)((char*)this + 0x38), 1);
        obj->VA4(tgt->index_00, fx, fy, 0, 1);
        budget--;
        pool_2c[y][x] = 0;
        if (x > x0 && !tile->V24(obj, fx - 1.0f, fy, 0, 0, 1, 1, 1, 0, 1, 0, 1))
            Push_4BF700_alias(&node, x - 1, y, 0, (float)rand_5FCA45());
        if (x < x1 && !tile->V24(obj, fx + 1.0f, fy, 0, 0, 1, 1, 1, 0, 1, 0, 1))
            Push_4BF700_alias(&node, x + 1, y, 0, (float)rand_5FCA45());
        if (y > y0 && !tile->V24(obj, fx, fy - 1.0f, 0, 0, 1, 1, 1, 0, 1, 0, 1))
            Push_4BF700_alias(&node, x, y - 1, 0, (float)rand_5FCA45());
        if (y < y1 && !tile->V24(obj, fx, fy + 1.0f, 0, 0, 1, 1, 1, 0, 1, 0, 1))
            Push_4BF700_alias(&node, x, y + 1, 0, (float)rand_5FCA45());
    }
    Detach_4BF6E0(&node);
}

// 0x4C5170 — true when no grid / r <= 0 / d < 0, or when the cell at (x,y)
// equals the eight cells at distance r (axis) and d (diagonal) around it.
MATCH_FUNC(0x4C5170)
unsigned char C_cluster_4C5170::Uniform_4C5170(int x, int y, int r, int d)
{
    if (grid == 0 || r <= 0 || d < 0)
        return 1;
    unsigned char c = GetClamped_4C5280(x, y);
    if (GetClamped_4C5280(x, y - r) != c || GetClamped_4C5280(x + d, y - d) != c
        || GetClamped_4C5280(x + r, y) != c || GetClamped_4C5280(x + d, y + d) != c
        || GetClamped_4C5280(x, y + r) != c || GetClamped_4C5280(x - d, y + d) != c
        || GetClamped_4C5280(x - r, y) != c || GetClamped_4C5280(x - d, y - d) != c)
        return 0;
    return 1;
}

// 0x4C5280 — grid cell with x clamped to [0,max_x] and y to [0,max_y].
MATCH_FUNC(0x4C5280)
unsigned char C_cluster_4C5170::GetClamped_4C5280(int x, int y)
{
    if (x < 0)
        x = 0;
    else if (x > max_x)
        x = max_x;
    if (y < 0)
        y = 0;
    else if (y > max_y)
        y = max_y;
    return grid->Get_5EC090(x, y);
}

MATCH_FUNC(0x4C52D0)
void RGE_RMM_Object_Generator::M_4C52D0(S4C3Row* row, int r, int a5, int pi)
{
    char used[4];
    used[0] = 0;
    used[1] = 0;
    used[2] = 0;
    used[3] = 0;
    if (!array_1c48)
        array_1c48 = ((T4C52D0Own*)obj_1c44)->GetQuadtree_487370(
            ((S4C52D0Player**)map_38->players_4c)[0]->types_74[0x53], r, a5, 1)->Analyze_485620();
    S4C52D0Player* pl = ((S4C52D0Player**)map_38->players_4c)[pi];
    S4C52D0Arr* arr = (S4C52D0Arr*)array_1c48;
    if (!arr || pi <= 0)
        return;
    S4C52D0Node* n = arr->items[pi].node;
    if (!n)
        return;
    do {
        if (n->on_04) {
            int x = n->x_08;
            int y = n->y_0c;
            int cnt = 0;
            for (;;) {
                float fy = y + g_61c588;
                cnt++;
                pl->VA4(row->type_00, x + g_61c588, fy, 0, 1);
                char more = 0;
                if (x < n->x2_10) {
                    x++;
                    more = 1;
                }
                if (n->y_0c > n->y2_14) {
                    if (y > n->y2_14) {
                        y--;
                        continue;
                    }
                } else if (y < n->y2_14) {
                    y++;
                    continue;
                }
                if (!more)
                    break;
            }
            if (cnt >= 4) {
                int k, type;
                float fx, fy;
                if (n->y_0c > n->y2_14) {
                    fx = (n->x2_10 - n->x_08) / 2 + n->x_08 + g_61c598;
                    fy = (n->y_0c - n->y2_14) / 2 + n->y2_14 + g_61c598;
                    k = 0;
                    type = 0x29b;
                } else if (n->x_08 < n->x2_10 && n->y_0c < n->y2_14) {
                    fx = (n->x2_10 - n->x_08) / 2 + n->x_08;
                    fy = (n->y2_14 - n->y_0c) / 2 + n->y_0c;
                    k = 1;
                    type = 0x293;
                } else if (n->x_08 < n->x2_10) {
                    fx = (n->x2_10 - n->x_08) / 2 + n->x_08;
                    fy = (n->y2_14 - n->y_0c) / 2 + n->y_0c + g_61c588;
                    k = 2;
                    type = 0x40;
                } else {
                    fx = (n->x2_10 - n->x_08) / 2 + n->x_08 + g_61c588;
                    fy = (n->y2_14 - n->y_0c) / 2 + n->y_0c;
                    k = 3;
                    type = 0x58;
                }
                if (!used[k]) {
                    used[k] = 1;
                    pl->VA4(type, fx, fy, 0, 1);
                }
            }
        }
        n = n->next_18;
    } while (n);
}
