// C_vt61D5A8 — vtable class 0x61D5A8 (skeleton: Source/skeleton/app/
// C_vt61D5A8_61D5A8.h holds all slots). Owns an int id list at +0xF4 and
// queries the objects those ids resolve to through the world at +0xF0.
#pragma once

#include "Function.hpp"

void* __cdecl sub_5F8F60(int);
extern void __cdecl sub_5F90B0(void* p);

// Growable id list (data, count, limit, cap); At() grows like the engine's
// inline vector accessor: cap+32 or the requested size.
struct C_vt61D5A8_List {
    int* data;    // +0
    int count;    // +4
    int limit;    // +8
    int cap;      // +C

    int& At(int i)
    {
        int n = i + 1;
        if (i > cap - 1) {
            int nc;
            if (n < cap) nc = n;
            else nc = (cap + 32 > n) ? cap + 32 : n;
            int* p = (int*)sub_5F8F60(nc * 4);
            if (p) {
                for (int j = 0; j < cap && j < nc; j++) p[j] = data[j];
                sub_5F90B0(data);
                data = p;
                cap = nc;
            }
        }
        return data[i];
    }
};

class C_vt61D5A8_Player {
public:
    int Id_5BF820();
    int Target_412C00();
    int TargetType_412C10();
};

struct C_vt61D5A8_Type {
    char pad_00[0x10];
    short f10;                    // +0x10
    char pad_12[0x16 - 0x12];
    short f16;                    // +0x16
    char pad_18[0x2a - 0x18];
    short hp_2a;                  // +0x2a max hit points
};

class C_vt61D5A8_Obj {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94();
    virtual int V98();            // +0x98
    virtual void v9c(); virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0(); virtual void ve4(); virtual void ve8(); virtual void vec();
    virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfc();
    virtual void v100();
    virtual bool V104();          // +0x104

    int id_4;                     // +0x4
    C_vt61D5A8_Type* type_8;      // +0x8
    char pad_0c[0x30 - 0xc];
    float hp_30;                  // +0x30
    char pad_34[0x44 - 0x34];
    float f44;                    // +0x44
    unsigned char f48;            // +0x48
    char pad_49[0x4e - 0x49];
    unsigned char kind_4e;        // +0x4e
    char pad_4f[0x68 - 0x4f];
    unsigned char f68;            // +0x68
    char pad_69[0x1c4 - 0x69];
    C_vt61D5A8_Obj* f1c4;         // +0x1c4

    C_vt61D5A8_Player* Owner_52BDA0();
};

class C_vt61D5A8_Table {
public:
    C_vt61D5A8_Obj* Get_5EA420(int id);
};

struct C_vt61D5A8_World {
    char pad_00[0x8c];
    C_vt61D5A8_Table* objects_8c; // +0x8c
};

class C_vt61D5A8 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual int V50(int id, int a); // +0x50 (0x4364F0)

    char pad_04[0xf0 - 4];
    C_vt61D5A8_World* world_f0;   // +0xf0
    C_vt61D5A8_List ids;          // +0xf4

    int Save_410BA0(int fd);      // 0x410BA0
    int Count_410E10(int player);
    C_vt61D5A8_Obj* Get_410F20(int id);
    int M_410CC0(int a);          // 0x410CC0
    int M_410DA0(int a);          // 0x410DA0
    C_vt61D5A8_Obj* Find_410F40(int id, int t10, int t16, int player, int v, int g1,
                                int g2, int unused, int b48, int f44);
    C_vt61D5A8_Obj* Best_4111E0(int t16, int t10, int all);
    C_vt61D5A8* D_410950(int flags);   // 0x410950 scalar deleting dtor
};
