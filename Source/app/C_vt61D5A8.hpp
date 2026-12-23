// C_vt61D5A8 — vtable class 0x61D5A8 (skeleton: Source/skeleton/app/
// C_vt61D5A8_61D5A8.h holds all slots). Owns an int id list at +0xF4 and
// queries the objects those ids resolve to through the world at +0xF0.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "crt/crt_callees.hpp"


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
            int* p = (int*)new_5F8F60(nc * 4);
            if (p) {
                for (int j = 0; j < cap && j < nc; j++) p[j] = data[j];
                free_5F90B0(data);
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

#include "ui/C_vt621200.hpp"   // folded: C_vt61D5A8_Type

#include "app/C_vt61CE24.hpp"   // folded: C_vt61D5A8_Obj

#include "engine-late/C_vt62D238.hpp"   // folded: C_vt61D5A8_Table

struct C_vt61D5A8_World {
    char pad_00[PAD(0x8c, 168)];
    RGE_Game_World* objects_8c; // +0x8c
};

class C_vt61D5A8 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual int V50(PTRINT id, int a); // +0x50 (0x4364F0)

    char pad_4[PAD(0x48, 80)];
    int f_4c;  // +0x4C
    char pad_50[PAD(0x3C, 52)];
    RGE_Game_World *world_8c;  // +0x8C aka objects_8c
    char pad_90[PAD(0x60, 104)];
    C_vt61D5A8_World* world_f0;   // +0xf0
    C_vt61D5A8_List ids;          // +0xf4

    int Save_410BA0(int fd);      // 0x410BA0
    int Count_410E10(int player);
    RGE_Action_Object* Get_410F20(PTRINT id);
    int M_410CC0(PTRINT a);          // 0x410CC0
    int M_410DA0(int a);          // 0x410DA0
    RGE_Action_Object* Find_410F40(int id, int t10, int t16, int player, int v, int g1,
                                int g2, int unused, int b48, int f44);
    RGE_Action_Object* Best_4111E0(int t16, int t10, int all);
    C_vt61D5A8* D_410950(int flags);   // 0x410950 scalar deleting dtor
};
