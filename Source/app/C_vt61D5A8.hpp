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

#include "app/C_vt61CE24.hpp"   // folded: C_vt61D5A8_Obj

#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30

struct C_vt61D5A8_World {
    char pad_00[0x8c];
    C_vt62D238* objects_8c; // +0x8c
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
    C_vt61CE24* Get_410F20(int id);
    int M_410CC0(int a);          // 0x410CC0
    int M_410DA0(int a);          // 0x410DA0
    C_vt61CE24* Find_410F40(int id, int t10, int t16, int player, int v, int g1,
                                int g2, int unused, int b48, int f44);
    C_vt61CE24* Best_4111E0(int t16, int t10, int all);
    C_vt61D5A8* D_410950(int flags);   // 0x410950 scalar deleting dtor
};
