// C_vt623920 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "ui/C_cluster_4BF6B0.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);
extern float g_61c584;   // 0.0f barrier constant

class Td4c3b60 {
public:
    void Other_4c3b60();
};
class Sd4C3B40 {
public:
    Sd4C3B40* D_4C3B40(int flags);
};
MATCH_FUNC(0x4C3B40)
Sd4C3B40* Sd4C3B40::D_4C3B40(int flags)
{
    ((Td4c3b60*)this)->Other_4c3b60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// ---- vtable-0x623920 row class (ctor 0x4C3A50, size past +0x1C48) ----
// One 0x38-byte row of the +0x3C table, passed to 4C3CD0 by address (+9 state).
struct S4C3Row {
    char pad_00[9];
    unsigned char state_09;      // +0x09
    char pad_0a[0x14 - 0x0a];
    int field_14;                // +0x14
    char pad_18[0x20 - 0x18];
    int field_20;                // +0x20
    int field_24;                // +0x24
    int field_28;                // +0x28
    char pad_2c[0x38 - 0x2c];
};
// One 0x10-byte entry of the +0x15E8 table (x,y,id,value).
struct S4C3Entry {
    int x;                       // +0x00
    int y;                       // +0x04
    int id;                      // +0x08
    int value;                   // +0x0C
};
// Row at +0x38 whose +0x48 word is read by 4C3CD0; +0x4C points at the
// player-pointer table used by 4C3C20's paint call.
class S4C3Map {
public:
    char pad_00[0x48];
    short field_48;              // +0x48
    char pad_4a[0x4c - 0x4a];
    void* field_4c;              // +0x4C player-pointer array
    char pad_50[0x60 - 0x50];
    void* field_60;              // +0x60 terrain->float-table array
};
class T4C3World {
public:
    void M_481BA0(int a1, int a2, int a3, int a4, unsigned short a5,
                  unsigned short a6, char a7, int a8, int a9);
};
class S5EC700 {
public:
    void Clear_5EC700();
};
// The 12-byte object at +0x1C44 (ctor 0x4872D0 with map_38, dtor 0x4872F0):
// +0 item-pointer array, +4 count, +8 map_38.
class S4C3Owner {
public:
    void D_4872F0();
};
// One 0x1C-byte node hung off an +0x1C48 entry; +0x18 is the next-node link.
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

class C_vt623920 : public C_cluster_4BF6B0 {
public:
    S4C3Map* map_38;             // +0x38
    S4C3Row rows_3c[99];         // +0x3C..+0x15E4 (0x38-byte rows)
    int count_15e4;              // +0x15E4 row count
    S4C3Entry entries_15e8[99];  // +0x15E8..+0x1C18
    int count_1c18;              // +0x1C18 entry count
    int a_1c1c[8];               // +0x1C1C..+0x1C3C cleared by 4C3C20
    unsigned char byte_1c3c;     // +0x1C3C paint switch
    int field_1c40;              // +0x1C40 region result from 5EC5D0
    S4C3Owner* obj_1c44;         // +0x1C44 owner object (ctor 4872D0)
    S4C3OwnerArray* array_1c48;  // +0x1C48 owned entry array

    char M_4C3C20();
    void M_4C3CD0(S4C3Row* a2);
    void M_4C3FD0(int x, int y, int r, unsigned char colour, int pi);
    void M_4C4700(S4C3Row* row, int x, int y, int a4, int a5, int a6);
    void M_4C4460(S4C3Row* row);
    void M_4C41A0(S4C3Row* row, int a3);
};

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
char C_vt623920::M_4C3C20()
{
    if (byte_1c3c != 0)
    {
        unsigned short x1 = width - 1;
        unsigned short y1 = height - 1;
        ((T4C3World*)map)->M_481BA0(
            (int)*(void**)map_38->field_4c, (int)map_38, 0, 0,
            x1, y1, 1, 0, 0);
    }
    memset(pool_28, 0x01010101, height * width);
    ClearLinks_4BF840();
    for (int k = 0; k < 8; k++)
        a_1c1c[k] = 0;
    for (int i = 0; i < count_15e4; i++)
    {
        S4C3Row* p = &rows_3c[i];
        M_4C3CD0(p);
    }
    ((S5EC700*)*(void**)((char*)map + 0x8eec))->Clear_5EC700();
    return 1;
}
#pragma function(memset)

MATCH_FUNC(0x4C3CD0)
void C_vt623920::M_4C3CD0(S4C3Row* a2)
{
    unsigned char st = a2->state_09;
    if (st == 1)
    {
        int v = height * width * a2->field_14 / 10000;
        a2->field_14 = v;
        if (v < 1)
            a2->field_14 = 1;
    }
    else if (st == 2)
    {
        int v = ((int)map_38->field_48 - 1) * a2->field_14;
        a2->field_14 = v;
        if (v < 1)
            a2->field_14 = 1;
    }
    int id = a2->field_20;
    if (id >= 0)
    {
        int i = 0;
        if (count_1c18 > 0)
        {
            int* p = (int*)((char*)this + 0x15ec);
            do
            {
                if (p[1] == a2->field_20)
                    M_4C4700(a2, p[-1], p[0], a2->field_24, a2->field_28, i);
                i++;
                p += 4;
            } while (i < count_1c18);
        }
    }
    else
    {
        if (id == -1)
        {
            M_4C4460(a2);
            return;
        }
        if (id == -2)
            M_4C41A0(a2, a2->field_24);
    }
}

// 0x4C3FD0 — paint a minimap square: for every tile in the radius-r box
// around (x,y), look up the player's terrain colour table and, when the
// tile's terrain entry is not the 0.0f barrier constant, write the colour
// byte into the +0x2C cell row. The player search walks the +0x4C array of
// map objects; each +0x74 table is indexed by pi, and the resulting entry's
// +0x6E short terrain selects the +0x60 float-table array.
//
// WIP: 304 vs 290 bytes, logic/tile indexing correct. Original keeps y0 in
// edx, x1 in [esp+0x20], y1 in [esp+0x10], x0 in [esp+0x14], the +0x4C array
// cursor in [esp+0x1C] with i in eax and n in esi, farr in [esp+0x24], and a
// running tile offset esi += 0x1C; ours rotates those locals/registers and
// recomputes the tile address. Tried declaration order y1,x1,x0,y0 and
// tiles[yy][xi]; no change to the allocation phase.
WIP_FUNC(0x4C3FD0)
void C_vt623920::M_4C3FD0(int x, int y, int r, unsigned char colour, int pi)
{
    int y1 = y + r;
    int x1 = x + r;
    int x0 = x - r;
    int y0 = y - r;
    S4C3Map* m = map_38;
    float* farr = 0;
    int n = m->field_48;
    if (n > 0)
    {
        int* slots = (int*)m->field_4c;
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
                farr = (float*)((int*)m->field_60)[terr];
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
                if (farr[terr] == g_61c584)
                    continue;
                ((unsigned char**)(void*)pool_2c)[yy][xi] = colour;
            }
        }
    }
}
