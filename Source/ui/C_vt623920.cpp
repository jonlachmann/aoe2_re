// C_vt623920 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "ui/C_vt623920.hpp"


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
    S4C3Player143* pl = *(S4C3Player143**)map_38->field_4c;
    int arg = *(int*)((char*)pl->tab_74 + 0x14c);
    obj->Init_4873F0(arg);
    array_1c48 = 0;
}
#pragma function(memcpy)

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

// ---- vtable-0x623920 row class: types and layout live in ui/C_vt623920.hpp ----
class T4C3World {
public:
    void M_481BA0(int a1, int a2, int a3, int a4, unsigned short a5,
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

// 0x4C3F70 — test whether (x,y) lies inside the +0x15EC entry square of the
// row's +0x24 id. Entries are 0x10-byte (x,y,id,value) records; the scan uses
// abs(x-ex) and abs(y-ey) both strictly under id. Returns 1 on a hit, 0 else.
//
// WIP: 96 vs 93 bytes; logic and block layout exact, only the loop-counter
// registers rotate: original n in edi / i in esi, ours n in esi / i in edi.
// Tried declaring i before n, n/i before the guard, and a plain member-count
// loop (worse); the counter register pair stays swapped.
WIP_FUNC(0x4C3F70)
char C_vt623920::M_4C3F70(S4C3Row* a1, int x, int y)
{
    int id = a1->field_24;
    if (id > -1)
    {
        int i = 0;
        int n = count_1c18;
        if (n > 0)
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
