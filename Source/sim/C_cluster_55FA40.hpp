// C_cluster_55FA40 — sim cluster anchored at 0x55FA40 (this-edge component, no
// vtable). Holds three int id lists at +0x2060/+0x2070/+0x2080 and the owning
// player at +0x100.
#pragma once

#include "Function.hpp"
#include "guest_ptr.hpp"

void* __cdecl sub_5F8F60(int);
extern void __cdecl sub_5F90B0(void* p);

struct List55FA40 {
    int* data;   // +0
    int count;   // +4
    int limit;   // +8
    int cap;     // +C
    int Resize_440A20(int n);
    int Contains(int v)
    {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    void Grow(int n)
    {
        int nc;
        if (n < cap)
            nc = n;
        else
            nc = (cap + 32 > n) ? cap + 32 : n;
        int* p = (int*)sub_5F8F60(nc * 4);
        if (!p) return;
        for (int j = 0; j < cap && j < nc; j++) p[j] = data[j];
        sub_5F90B0(data);
        data = p;
        cap = nc;
    }
    void AddInline(int v)
    {
        if (Contains(v)) return;
        if (count > cap - 1) Grow(count + 1);
        data[count] = v;
        count++;
    }
    void Add(int v)
    {
        if (Contains(v)) return;
        if (count > cap - 1) Resize_440A20(count + 1);
        data[count] = v;
        count++;
    }
};

struct Type55FA40 { char pad[0x10]; short f10; char pad_12[0x16 - 0x12]; short f16; char pad_18[0x180 - 0x18]; short f180; };
struct Info55FA40 { char pad[0x9c]; int f9c; };
struct Obj55FA40;
class World55FA40 {
public:
    Obj55FA40* Find_5EA420(int id);
};
struct Ctx55FA40 {
    char pad_00[0x8c];
    GPTR(World55FA40) world_8c; // +8C
};
// 0x2C-byte record of the +0x2BC table.
struct Rec55FA40 {
    int id_0;              // +0
    char pad_04[0xb - 0x4];
    unsigned char b_b;     // +B
    char pad_0c[0x2c - 0xc];
};
// The grid at +0x300 (byte cells, 0xFF = empty).
class Grid55FA40 {
public:
    int Get_473690(int x, int y);
    int Set_4736C0(int x, int y, int v);
};
struct Obj55FA40 {
    int f0;
    int id_4;              // +4
    Type55FA40* type_8;    // +8
    Info55FA40* info_c;    // +C
};
class Vt55FA40 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18();
    virtual int Check_1c(int);
};
class Unit55FA40 {
public:
    float Dist_52B460(Obj55FA40* o);
};
class Attr55FA40 {
public:
    int Get_579640(int i);
};
class Player55FA40 {
public:
    Unit55FA40* Find_410F40(int, int, int, int, int, int, int, int, int, int);
    char pad_00[0xf0];
    Vt55FA40* f0f0;        // +F0
    char pad_f4[0x40e4 - 0xf4];
    Attr55FA40 attrs;      // +40E4
    char pad_40e5[0x5278 - 0x40e5];
    GPTR(Ctx55FA40) ctx_5278;   // +5278
};

class C_cluster_55FA40 {
public:
    char pad_00[0x100];
    Player55FA40* player_100;   // +100
    char pad_104[0x2ac - 0x104];
    int width_2ac;              // +2AC (lazily cached, 0x55F910)
    int height_2b0;             // +2B0 (lazily cached, 0x55F940)
    char pad_2b4[4];
    int count_2b8;              // +2B8
    GPTR(Rec55FA40) recs_2bc;   // +2BC
    char pad_2c0[0x300 - 0x2c0];
    Grid55FA40 grid_300;        // +300
    char pad_301[0x120c - 0x301];
    char name_120c[0x104];      // +120C AI file name (0x55D4E0)
    char pad_1310[0x2060 - 0x1310];
    List55FA40 list_2060;       // +2060
    List55FA40 list_2070;       // +2070
    List55FA40 list_2080;       // +2080

    int Init_55D4E0();
    int IsSet_55EAD0(int x, int y);
    void Clear_55EB20(int x, int y);
    int Count_55F0E0(int b, int type);
    int Find_55F170(int id);
    Rec55FA40* Find_55F970(int id);
    int Add_55F9B0(void* obj);
    int Add_55FA40(int id, short type, short cls, int x, int y, int z, char player, int hp,
                   int a9, int a10, float a11, float a12, float a13);
    int M_5605B0(Obj55FA40* o);
    int M_5606A0(Obj55FA40* o);
    int Map_560E10(int id);
    void M_56A470(Obj55FA40* o);
};

