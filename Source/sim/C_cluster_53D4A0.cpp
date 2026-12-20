// C_cluster_53D4A0 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_53D4A0.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include "sim/C_vt62C1E0.hpp"
#include <math.h>


// 0x53D4A0 — three-argument wrapper reading the field at +8.
class T53Obj;
class C_vt62B5A0;
MATCH_FUNC(0x53D4A0)
void C_cluster_53D4A0::M_53D4A0(int a1)
{
    NotifyNearby_53D4C0((T53Obj*)this->field_08, (C_vt62B5A0*)a1, 1);
}

#ifndef MATCHED_NATIVE

class T53Unit;
class T53List;
#include "engine-late/C_visgrid.hpp"
class C_vt62D238;
class C_vt621200;

// Object at arg1: a vtable-bearing unit record.
#define V53(n) virtual void s##n##_();
class T53Obj {
public:
    V53(0) V53(1) V53(2) V53(3)
    V53(4) V53(5) V53(6) V53(7)
    V53(8) V53(9) V53(10) V53(11)
    V53(12) V53(13) V53(14) V53(15)
    V53(16) V53(17) V53(18)
#undef V53
    virtual void s19_(C_vt62B5A0* p);        // +0x4C
    // 20..41: no-argument slots
#define V53(n) virtual void s##n##_();
    V53(20) V53(21) V53(22) V53(23)
    V53(24) V53(25) V53(26) V53(27)
    V53(28) V53(29) V53(30) V53(31)
    V53(32) V53(33) V53(34) V53(35)
    V53(36) V53(37) V53(38) V53(39)
    V53(40) V53(41)
#undef V53
    virtual void s42_(T53Unit* place, float x, float y, float z);  // +0xA8
    virtual void s43_();                 // +0xAC
    virtual void s44_();                 // +0xB0

    int id_4;                     // +0x04
    C_vt621200* type_8;              // +0x08 type record
    C_vt62B5A0* owner_c;              // +0x0C player
    char pad_10[0x38 - 0x10];
    float f38;                    // +0x38
    float f3c;                    // +0x3C
    float f40;                    // +0x40
    char pad_44[0x48 - 0x44];
    unsigned char b48;            // +0x48
};

#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0

class T53Unit {
public:
    char pad_00[0x38];
    float f38;                    // +0x38
    float f3c;                    // +0x3C
    float f40;                    // +0x40
};

class T53List {
public:
    char pad_00[4];
    void** items_4;               // +0x04
    int count_8;                  // +0x08
    T53Unit* NearestReachable_49A6F0(int type1, int type2, float x, float y,
                                     char byOwner, unsigned char owner, void* ref);
};


struct T53Tile {
    char pad_00[0xd];
    unsigned char count_d;        // +0x0D
    char pad_e[0x14 - 0xe];
    T53Obj** objs_14;             // +0x14
    char pad_18[0x1c - 0x18];     // tile size 28
};

class T53Map {
public:
    char pad_00[8];
    int w_08;                     // +0x08
    int h_0c;                     // +0x0C
    char pad_10[0x8e8c - 0x10];
    T53Tile** rows_8e8c;          // +0x8E8C
};

#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30

#include "sim/C_vt62B5A0.hpp"   // folded: T546CC0Player, T53Plr, T5C2100Player, S593D30Arg, T590AFFPlayer, T59D370Self, T59EF90Vt, T59F2A0Vt, T5A0F60Self, T5A13A0Self, T5A19C0Vt

class T53Flash {
public:
    void Flash_5D3AA0(int id, int ms, int kind, int clear);
};

class T53View5C {
public:
    void AddPing_5C3260(T53Obj* o, int a);
};

class T53AI {
public:
    int NoteObject_55FF90(T53Obj* o, int flag);
};

#include "game/C_cluster_422A40.hpp"

extern int g_664524;

// 0x53D4C0 — reachable-unit lookup and a 7x7 tile scan for the same type,
// then a recursive notification pass over matching cell objects.
MATCH_FUNC(0x53D4C0)
void C_cluster_53D4A0::NotifyNearby_53D4C0(T53Obj* a1, C_vt62B5A0* a2, int a3)
{
    a1->s44_();
    a1->s19_(a2);
    if (a2->Get_48F970() && a2->view_1068)
        ((T53AI*)((char*)a2->view_1068 + 0x1658))->NoteObject_55FF90(a1, 0);

    if (a2 == (C_vt62B5A0*)g_6645c4->CurrentPlayer_41F840()) {
        void* flash = g_6645c4->slot_011();
        if (flash)
            ((T53Flash*)flash)->Flash_5D3AA0(a1->id_4, 0x5dc, 2, 4);
        if (a3 && a1->type_8->id_10 == 0x252) {
            g_6645c4->PlaySound_4222C0(0x25, 0, 0);
            void* view = g_6645c4->slot_012();
            if (view)
                ((T53View5C*)view)->AddPing_5C3260(a1, 1);
            if (g_6645c4->helpMode_B48 && g_664524)
                ((C_cluster_422A40*)g_664524)->AddLine_422A80(
                    0, g_6645c4->GetStringStatic_020(0x29129), -1, 1);
        }
    }

    if (a1->type_8->id_10 == 0x252 && a1->owner_c->Get_48F970()) {
        T53Unit* u = ((T53List*)a1->owner_c->list_78)->NearestReachable_49A6F0(
            0x6d, 0x44, a1->f38, a1->f3c, 1, 2, 0);
        if (u)
            a1->s42_(u, u->f38, u->f3c, u->f40);
    }

    if (a1->type_8->id_10 == 0x252) {
        int x1 = (int)a1->f38 + 3;
        int x0 = (int)a1->f38 - 3;
        int y0 = (int)a1->f3c - 3;
        int y1 = (int)a1->f3c + 3;
        T53Map* map = ((T53Map*)a1->owner_c->world_8c->map_34);
        if (x0 < 0)
            x0 = 0;
        if (y0 < 0)
            y0 = 0;
        if (x1 >= map->w_08)
            x1 = map->w_08 - 1;
        if (y1 >= map->h_0c)
            y1 = map->h_0c - 1;
        for (int x = x0; x <= x1; x++) {
            for (int y = y0; y <= y1; y++) {
                if (((VisGrid*)a1->owner_c->visible_88)->Get_5DDB50(x, y) == 0xf) {
                    T53Tile* cell = &map->rows_8e8c[y][x];
                    for (int k = 0; k < cell->count_d; k++) {
                        T53Obj* obj = (T53Obj*)cell->objs_14[k];
                        if (obj->type_8->id_10 != 0x252)
                            continue;
                        if (obj->owner_c->player_id != 0)
                            continue;
                        if (obj->b48 != 2)
                            continue;
                        this->NotifyNearby_53D4C0(obj, a2, 0);
                    }
                }
            }
        }
    }
    goto done;
done:;
}

#else

MATCH_FUNC(0x53D4C0)
void C_cluster_53D4A0::NotifyNearby_53D4C0(T53Obj* a1, C_vt62B5A0* a2, int a3)
{
    (void)a1; (void)a2; (void)a3;
}

#endif
