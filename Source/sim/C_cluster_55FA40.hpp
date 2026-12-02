// C_cluster_55FA40 — sim cluster anchored at 0x55FA40 (this-edge component, no
// vtable). Holds three int id lists at +0x2060/+0x2070/+0x2080 and the owning
// player at +0x100.
#pragma once

#include "Function.hpp"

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

struct Type55FA40 { char pad[0x10]; short f10; };
struct Info55FA40 { char pad[0x9c]; int f9c; };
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
};

class C_cluster_55FA40 {
public:
    char pad_00[0x100];
    Player55FA40* player_100;   // +100
    char pad_104[0x2060 - 0x104];
    List55FA40 list_2060;       // +2060
    List55FA40 list_2070;       // +2070
    List55FA40 list_2080;       // +2080

    int M_5605B0(Obj55FA40* o);
    int M_5606A0(Obj55FA40* o);
    int Map_560E10(int id);
    void M_56A470(Obj55FA40* o);
};

