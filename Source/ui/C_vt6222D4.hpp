// RGE_Path_Finder — vtable class 0x6222D4 (skeleton: Source/skeleton/ui/
// C_vt6222D4_6222D4.h holds all slots and lifted methods).
// This TU carries the vtable-pointer store (0x4A8310) and the initializer
// (0x4A8320). The object is huge (~0xce63c bytes): the initializer clears
// three large regions at +0x14, +0xfe18 and +0x4f61c, then sets the four
// tail fields at +0xce62c..+0xce638.
#pragma once

#include "Function.hpp"

extern void* __cdecl sub_5F8F60(int n);
extern void __cdecl sub_5F90B0(void* p);

// Growable id set filled by 0x4A9A00: data, count, (unused), capacity.
class TIdSet_4A9A00 {
public:
    int* data_00;                 // +0x00
    int count_04;                 // +0x04
    int field_08;                 // +0x08
    int cap_0c;                   // +0x0C
    int Contains(int v)
    {
        for (int k = 0; k < count_04 && k < cap_0c; k++)
            if (data_00[k] == v) return 1;
        return 0;
    }
    void Grow(int n)
    {
        int nc;
        if (n < cap_0c)
            nc = n;
        else
            nc = (cap_0c + 32 > n) ? cap_0c + 32 : n;
        int* p = (int*)sub_5F8F60(nc * 4);
        if (!p) return;
        for (int j = 0; j < cap_0c && j < nc; j++) p[j] = data_00[j];
        sub_5F90B0(data_00);
        data_00 = p;
        cap_0c = nc;
    }
    // Append v unless present; grow to count+1 (at least cap+0x20) when full.
    void AddUnique(int v)
    {
        if (Contains(v)) return;
        if (count_04 > cap_0c - 1) Grow(count_04 + 1);
        data_00[count_04] = v;
        count_04++;
    }
};

// Open-list heap entry of the 0x4A83B0 tile search.
struct TPathNode_4A83B0 {
    unsigned char x, y;           // +0x00 tile
    short pad_02;
    int cost;                     // +0x04
};
class RGE_Static_Object;          // unit view (ui/C_vt6222D4.cpp)
class TPtList_4A6E60;

class RGE_Game_World;
// vtable 0x6222D4 (was C_vt6222D4)
class RGE_Path_Finder {
public:
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, RGE_Static_Object* u, float r,
                              int target, float* len, int a9, int a10,
                              TPtList_4A6E60* path, char a12);   // A* tile search
    bool Trace_4A9710(RGE_Static_Object* u, int x0, int y0, TPtList_4A6E60* path, int a5, int a6);
    void SetVt_4A8310();
    bool Init_4A8320(int a1, int a2, int a3, int a4);
    RGE_Path_Finder* Hook_4A8240(int a1, int a2, int a3, int a4, int a5);
    bool Blocked_4A9680(int x, int y, int* ids, int n);
    void CopyIds_4A9A00(TIdSet_4A9A00* set);

    int vtbl_00;
    int field_04;
    int field_08;
    int field_0c;
    RGE_Game_World* field_10;
    union {
        char region_14[0xfe04];   // 0x14..0xfe18
        unsigned char dir_14[0xfe04];   // per tile (x*255+y): generation<<3 | arrival dir
    };
    union {
        char region_fe18[0x3f804];    // 0xfe18..0x4f61c
        int cost_fe18[0xfe01];    // per tile (x*255+y): best cost
    };
    union {
        char region_4f61c[0x7f010];   // 0x4f61c..0xce62c
        TPathNode_4A83B0 heap_4f61c[0xfe02];   // open-list heap, 1-based, [0] = sentinel
    };
    int heap_count_ce62c;
    int field_ce630;
    char field_ce634;
    char pad_ce635[3];
    int id_count_ce638;              // +0xCE638 id count (0x4A9710)
    int list_ce63c[0x80];         // +0xCE63C ids collected by 0x4A9710
    int field_ce83c;
    int field_ce840;
    int field_ce844;
    int field_ce848;
    RGE_Path_Finder* D_4A82F0(int flags);   // 0x4A82F0 scalar deleting dtor

    // Open-list heap (0x4A83B0): sift entry k down.
    void HeapDown(int k)
    {
        unsigned char tx = heap_4f61c[k].x;
        unsigned char ty = heap_4f61c[k].y;
        int tc = heap_4f61c[k].cost;
        int k0 = k;
        while (k < heap_count_ce62c / 2) {
            int j = k + k;
            if (j < heap_count_ce62c && heap_4f61c[j].cost > heap_4f61c[j + 1].cost)
                j++;
            if (tc < heap_4f61c[j].cost)
                break;
            heap_4f61c[k] = heap_4f61c[j];
            k = j;
        }
        if (k != k0) {
            heap_4f61c[k].x = tx;
            heap_4f61c[k].y = ty;
            heap_4f61c[k].cost = tc;
        }
    }
    // Open-list heap (0x4A83B0): append (x, y, cost) and sift it up.
    void HeapPush(int x, int y, int cost)
    {
        heap_count_ce62c++;
        heap_4f61c[heap_count_ce62c].x = (unsigned char)x;
        heap_4f61c[heap_count_ce62c].y = (unsigned char)y;
        heap_4f61c[heap_count_ce62c].cost = cost;
        int n = heap_count_ce62c;
        int k = n;
        if (n < 1)
            return;
        int p = n / 2;
        unsigned char tx = heap_4f61c[n].x;
        unsigned char ty = heap_4f61c[n].y;
        int tc = heap_4f61c[n].cost;
        while (tc <= heap_4f61c[p].cost) {
            heap_4f61c[k] = heap_4f61c[p];
            k = k / 2;
            p = p / 2;
        }
        if (k != n) {
            heap_4f61c[k].x = tx;
            heap_4f61c[k].y = ty;
            heap_4f61c[k].cost = tc;
        }
    }
};
