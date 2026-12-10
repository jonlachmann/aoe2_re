#include "C_vt6222D4.hpp"
#include "matched_mem.h"
#include "ui/C_cluster_494560.hpp"

#pragma intrinsic(memset)

// The global object at 0x66FA50 is a C_vt6222D4 instance (0x4A8240 writes its
// vtable pointer 0x6222D4 and its own fields). 0x4A76E0 constructs it with five
// constant arguments.
MATCH_FUNC(0x4A76E0)
void sub_4A76E0()
{
    ((C_vt6222D4*)0x66fa50)->Hook_4A8240(0xff, 0xff, 0, 0, 0);
}

// 0x4A8240 — five-argument constructor. It stores a3 at +0xCE848, writes the
// vtable pointer and the -1/0 field block, runs the 0x4A8320 initializer with
// (a1,a2,a4,a5), seeds the +0xCE83C/-840/-844 sentinels and fills the
// 0x66F64C..0x66FA4C 256-entry table with the scaled float sequence.
// Matched once the table was indexed directly (VC6 strength-reduces the index
// to the edi pointer compare and spills the counter to the dead a3 slot); a
// cached `int* dst` local put the counter in a register instead.
MATCH_FUNC(0x4A8240)
C_vt6222D4* C_vt6222D4::Hook_4A8240(int a1, int a2, int a3, int a4, int a5)
{
    field_ce848 = a3;
    vtbl_00 = 0x6222d4;
    field_04 = -1;
    field_08 = -1;
    field_ce62c = 0;
    field_ce630 = 0;
    field_0c = 0;
    field_10 = 0;
    this->M_4A8320(a1, a2, a4, a5);
    field_ce83c = -1;
    field_ce840 = -1;
    field_ce844 = -1;
    for (int i = 0; i < 0x100; i++)
        ((int*)ADDR(0x66f64c))[i] = (int)((float)i * *(float*)ADDR(0x6222d0)
            * *(float*)ADDR(0x6201ec) + *(float*)ADDR(0x61c588));
    return this;
}



MATCH_FUNC(0x4A82F0)
C_vt6222D4* C_vt6222D4::D_4A82F0(int flags)
{
    SetVt_4A8310();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4A8310)
void C_vt6222D4::SetVt_4A8310()
{
    vtbl_00 = 0x6222d4;
}

// 0x4A8320 — initializer: store the passed extent/step pair, derive +4/+8 from
// the optional subobject (a3), then clear the three regions and set the tail.
MATCH_FUNC(0x4A8320)
bool C_vt6222D4::M_4A8320(int a1, int a2, int a3, int a4)
{
    field_0c = a3;
    field_10 = a4;

    int value;
    if (a3)
    {
        field_04 = *(int*)(a3 + 8);
        value = *(int*)(a3 + 0xc);
        field_08 = value;
    }
    else
    {
        int head = a1;
        value = a2;
        field_04 = head;
        field_08 = value;
    }

    memset(region_14, 0xff, 0xfe01);
    memset(region_fe18, 0xff, 0x3f804);
    memset(region_4f61c, 0xff, 0x7f010);

    field_ce62c = 0;
    field_ce630 = 0;
    field_ce634 = 0xf0;
    field_ce638 = 0;
    return true;
}

#ifndef MATCHED_NATIVE
// 0x4A9680 — tile occupancy test: walk the object list of map tile (x,y) and
// return true at the first object whose master +0x3C value is positive and
// whose id is not in the ids[0..n) exclusion list.
struct PathTileObj_4A9680 {
    int pad_00;
    int id;                       // +0x04
    char* master;                 // +0x08
};
struct PathTile_4A9680 {
    char pad_00[0xd];
    unsigned char count;          // +0x0D
    char pad_0e[6];
    PathTileObj_4A9680** list;    // +0x14
    char pad_18[4];
};
MATCH_FUNC(0x4A9680)
bool C_vt6222D4::Blocked_4A9680(int x, int y, int* ids, int n)
{
    PathTile_4A9680* tile = &(*(PathTile_4A9680***)(field_0c + 0x8e8c))[y][x];
    int count = tile->count;
    for (int i = 0; i < count; i++)
    {
        PathTileObj_4A9680* o = tile->list[i];
        if (*(float*)(o->master + 0x3c) > 0.0f)
        {
            int j;
            for (j = 0; j < n; j++)
                if (o->id == ids[j])
                    break;
            if (j >= n)
                return true;
        }
    }
    return false;
}
#endif

#ifndef MATCHED_NATIVE
// 0x4A9710 — trace the tile search result back into a point list: start at
// the goal tile +0x4F624 (x,y bytes), follow the 3-bit direction codes of
// region_14 (valid while the high 5 bits equal the +0xCE634 generation) until
// (x0, y0), pushing each tile centre to the front of `path`; with a6 != -1
// also collect up to 0x80 ids of type a6/player a5 from the 3x3 window around
// every step into +0xCE63C. Points are (x+.5, obj+0x40, y+.5).
// WIP (153 lines): frame and register roles differ: the original keeps path in
// ebx/y in ebp (ours swapped), stores dir 0xff straight to its slot with cl
// = 0xff hoisted, and has no zero register; the 3x3 window and switch match
// in shape. Tried signed/unsigned dir, separate floats vs a point local,
// permute --climb 6.
struct P3_9710 { float x, y, z; };
struct World_9710 {
    char pad[0x10]; int field_10;
    int FindObj_5EA2C0(int player, int type, int x, int y, int* count, int flag);
};
struct Obj_9710 { char pad[0x40]; float f40; };
struct Pos_9710 { unsigned char x, y; };

class C_vt6222D4_4A9710 {
public:
    int vtbl_00;
    int field_04;
    int field_08;
    int field_0c;
    World_9710* field_10;
    unsigned char region_14[0xfe04];
    char region_fe18[0x3f804];
    char pad_4f61c[8];
    Pos_9710 cur_4f624;
    char pad_x[0xce634 - 0x4f626];
    unsigned char field_ce634;
    char pad_ce635[3];
    int field_ce638;
    int list_ce63c[0x80];
    bool Trace_4A9710(Obj_9710* obj, int x0, int y0, TPtList_4A6E60* path, int a5, int a6);
};

WIP_FUNC(0x4A9710)
bool C_vt6222D4_4A9710::Trace_4A9710(Obj_9710* obj, int x0, int y0, TPtList_4A6E60* path, int a5, int a6)
{
    if (!path)
        return false;
    path->count_0c = 0;
    path->field_1c = field_10->field_10;
    Pos_9710 pos;
    pos.x = cur_4f624.x;
    pos.y = cur_4f624.y;
    int x = pos.x;
    int y = pos.y;
    char dir;
    unsigned char v = region_14[x * 255 + y];
    if ((v & 0xf8) == field_ce634)
        dir = v & 7;
    else
        dir = -1;
    P3_9710 p;
    p.x = x + 0.5f;
    p.y = y + 0.5f;
    p.z = obj->f40;
    P3_9710 t;
    field_ce638 = 0;
    while (x != x0 || y != y0)
    {
        if (dir != -1)
        {
            t.x = p.x; t.y = p.z; t.z = p.y;
            if (!path->PushFront_4A6F50((TPt12&)t))
                return false;
        }
        if (a6 != -1)
        {
            int lo = x - 1, hi = x + 1;
            if (lo < 0) { lo = 0; hi++; }
            else if (hi >= field_04) { lo--; hi = field_04 - 1; }
            int ylo = y - 1, yhi = y + 1;
            if (ylo < 0) { ylo = 0; yhi++; }
            else if (yhi >= field_08) { ylo--; yhi = field_08 - 1; }
            for (int i = lo; i <= hi && field_ce638 < 0x80; i++)
                for (int j = ylo; j <= yhi && field_ce638 < 0x80; j++)
                {
                    int cnt = 0;
                    int id = field_10->FindObj_5EA2C0(a5, a6, i, j, &cnt, 0);
                    if (id != -1)
                    {
                        list_ce63c[field_ce638] = id;
                        field_ce638++;
                    }
                }
        }
        switch ((unsigned char)dir)
        {
        case 0: pos.x++; pos.y++; break;
        case 1: pos.y++; break;
        case 2: pos.x--; pos.y++; break;
        case 3: pos.x--; break;
        case 4: pos.x--; pos.y--; break;
        case 5: pos.y--; break;
        case 6: pos.x++; pos.y--; break;
        case 7: pos.x++; break;
        }
        x = pos.x;
        y = pos.y;
        v = region_14[x * 255 + y];
        if ((v & 0xf8) == field_ce634)
            dir = v & 7;
        else
            dir = -1;
        p.x = x + 0.5f;
        p.y = y + 0.5f;
    }
    t.x = p.x; t.y = p.z; t.z = p.y;
    return path->PushFront_4A6F50((TPt12&)t) != 0;
}
#endif

// 0x4A9A00 — copy the ids collected by 0x4A9710 into `set` (cleared first,
// duplicates skipped). The original walks list[count]..list[0].
// WIP: only ebx/edi are swapped for the new capacity and the new buffer in
// the grow path (TIdSet_4A9A00::AddUnique). Tried: inline-expanded body,
// ternary capacity, one pointer local shared with the search loop,
// permute --climb 6 (stuck at 14 lines).
WIP_FUNC(0x4A9A00)
void C_vt6222D4::CopyIds_4A9A00(TIdSet_4A9A00* set)
{
    set->count_04 = 0;
    if (field_ce638 > 0)
        for (int i = field_ce638; i >= 0; i--)
            set->AddUnique(list_ce63c[i]);
}
