// S5BDBD0 — scenario trigger condition (methods 0x5BD520..0x5BE880), moved
// out of free_sim.cpp. Layout and notes: sim/S5BDBD0.hpp.
#include "Function.hpp"
#include "sim/S5BDBD0.hpp"

extern double g_65dcf8;                                   // scenario file version
extern void __cdecl sub_4BE980(int fd, void* p, int n);    // read
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);    // write

// 0x5BD520 — ctor: field table, +0x08, no type, all 16 fields -1.
MATCH_FUNC(0x5BD520)
S5BDBD0* S5BDBD0::Init_5BD520(int** table, int a2)
{
    table_00 = table;
    field_8 = a2;
    field_4 = 0;
    for (int i = 0; i < 0x10; ++i)
        field_0c[i] = -1;
    return this;
}

#ifndef MATCHED_NATIVE   // guest file I/O
// 0x5BD550 — load ctor: the type, then 13 fields (version <= 1.0) or a
// counted field block; missing fields stay -1.
MATCH_FUNC(0x5BD550)
S5BDBD0* S5BDBD0::Load_5BD550(int fd, int** table, int a3)
{
    table_00 = table;
    field_8 = a3;
    field_4 = 0;
    for (int i = 0; i < 0x10; ++i)
        field_0c[i] = -1;
    sub_4BE980(fd, &field_4, 4);
    if (g_65dcf8 <= 1.0) {
        sub_4BE980(fd, field_0c, 0x34);
        return this;
    }
    int n;
    sub_4BE980(fd, &n, 4);
    sub_4BE980(fd, field_0c, n * 4);
    for (; n < 0x10; n++)
        field_0c[n] = -1;
    return this;
}

// 0x5BD600 — save: the type, the field count (16) and the fields.
MATCH_FUNC(0x5BD600)
void S5BDBD0::Save_5BD600(int fd)
{
    sub_4BEBD0(fd, &field_4, 4);
    int n = 0x10;
    sub_4BEBD0(fd, &n, 4);
    sub_4BEBD0(fd, field_0c, 0x40);
}

#endif

// 0x5BD640 — evaluate the condition at game time `time`: 2 when it is not
// valid (0x5BDC20) or of an unknown type, else 1 when it holds, 0 when not.
// Types: 1 object in area, 2 two objects close, 3/4/5 object counts (at least /
// at most / in area), 6 object destroyed, 7 owned by the player, 8 attribute
// reached, 9/17 research state 3/2, 10 timer, 11 object selected, 12 AI
// signal, 13 player defeated, 14 object garrisoned in / of type, 15/16 unit
// visible / not, 18 garrison count, 19 difficulty.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T5BD640Obj {
public:
    char pad_00[0x4];
    int id_4;                                 // +0x04
    C_vt621200* type_8;                      // +0x08
    void* owner_c;                            // +0x0C
    char pad_10[0x24 - 0x10];
    struct T5BD640Garr { int pad_0; int count_4; }* garr_24;  // +0x24
    char pad_28[0x38 - 0x28];
    float x_38;                               // +0x38
    float y_3c;                               // +0x3C
};
class T5BD640ObjV {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53();
    virtual T5BD640Obj* Container_d8();       // +0xD8
};
class T5BD640Obst { public: int Collect_49AC80(int player, int type, int mode, int x0, int y0, int x1, int y1, int a8, int a9); };
#include "types/sim/T59C600Tech.h"
class T5BD640Player {
public:
    char pad_00[0x78];
    T5BD640Obst* list_78;                     // +0x78
    T5BD640Obst* list_7c;                     // +0x7C
    char pad_80[0xa2 - 0x80];
    unsigned char state_a2;                   // +0xA2
    char pad_a3[0xa8 - 0xa3];
    float* attrs_a8;                          // +0xA8
    char pad_ac[0x102c - 0xac];
    T59C600Tech* tech_102c;                   // +0x102C
};
class T5BD640Sel { public: int Has_4ADC60(T5BD640Obj* o); };
class T5BD640View { public: char Visible_5DB240(int id, int a2); };
class T5BD640App {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual T5BD640View* View_2c();           // +0x2C
    int Get9AA_4217C0();
    int Get9BE_4219E0();
    T5BD640Sel* CurrentPlayer_41F840();
};
extern "C" int __cdecl sub_55A0C0(int id);
#define APP_5BD640 ((T5BD640App*)g_6645c4)
MATCH_FUNC(0x5BD640)
unsigned char S5BDBD0::Check_5BD640(int time, C_vt62D238* world)
{
    unsigned char r = 0;
    C_vt61CE24* obj1;
    C_vt61CE24* obj2;
    T5E5CF0Player* player;
    if (!Valid_5BDC20(world, &obj1, &obj2, &player))
        goto invalid;
    switch (field_4) {
    case 1: {
        int x = (int)((T5BD640Obj*)obj1)->x_38;
        int y = (int)((T5BD640Obj*)obj1)->y_3c;
        if (x >= field_0c[9] && y >= field_0c[10] && x <= field_0c[11] && y <= field_0c[12])
            r = 1;
        break;
    }
    case 2: {
        int dx = (int)(((T5BD640Obj*)obj1)->x_38 - ((T5BD640Obj*)obj2)->x_38);
        int dy = (int)(((T5BD640Obj*)obj1)->y_3c - ((T5BD640Obj*)obj2)->y_3c);
        int d = (int)(((T5BD640Obj*)obj1)->type_8->radius_x_34 + ((T5BD640Obj*)obj2)->type_8->radius_x_34) + 2;
        if (dx >= -d && dy >= -d && dx <= d && dy <= d)
            r = 1;
        break;
    }
    case 3: {
        int n = ((T5BD640Player*)player)->list_78->Collect_49AC80(field_0c[4], field_0c[13], 2, -1, -1, -1, -1, field_0c[14], 0);
        n += ((T5BD640Player*)player)->list_7c->Collect_49AC80(field_0c[4], field_0c[13], 2, -1, -1, -1, -1, field_0c[14], 0);
        if (n >= field_0c[0])
            r = 1;
        break;
    }
    case 4: {
        int n = ((T5BD640Player*)player)->list_78->Collect_49AC80(field_0c[4], field_0c[13], 2, -1, -1, -1, -1, field_0c[14], 0);
        n += ((T5BD640Player*)player)->list_7c->Collect_49AC80(field_0c[4], field_0c[13], 2, -1, -1, -1, -1, field_0c[14], 0);
        if (n <= field_0c[0])
            r = 1;
        break;
    }
    case 5: {
        int n = ((T5BD640Player*)player)->list_78->Collect_49AC80(field_0c[4], field_0c[13], 2, field_0c[9], field_0c[10],
                                      field_0c[11], field_0c[12], field_0c[14], 0);
        n += ((T5BD640Player*)player)->list_7c->Collect_49AC80(field_0c[4], field_0c[13], 2, field_0c[9], field_0c[10],
                                   field_0c[11], field_0c[12], field_0c[14], 0);
        if (n >= field_0c[0])
            r = 1;
        break;
    }
    case 6:
        if (!((T5BD640Obj*)obj1))
            r = 1;
        break;
    case 7:
        if (((T5BD640Obj*)obj1)->owner_c == ((T5BD640Player*)player))
            r = 1;
        break;
    case 8:
        if (field_0c[0] <= ((T5BD640Player*)player)->attrs_a8[field_0c[1]])
            r = 1;
        break;
    case 9:
        if (((T5BD640Player*)player)->tech_102c->M_5903AB((short)field_0c[6]) == 3)
            r = 1;
        break;
    case 10:
        if (time >= field_0c[7])
            r = 1;
        break;
    case 11:
        if (!APP_5BD640->Get9AA_4217C0() && APP_5BD640->CurrentPlayer_41F840()->Has_4ADC60(((T5BD640Obj*)obj1)))
            r = 1;
        break;
    case 12:
        if (!APP_5BD640->Get9AA_4217C0() && sub_55A0C0(field_0c[15]))
            r = 1;
        break;
    case 13:
        if (((T5BD640Player*)player)->state_a2 == 2)
            r = 1;
        break;
    case 14: {
        T5BD640Obj* c = ((T5BD640ObjV*)obj1)->Container_d8();
        if (c) {
            if (((T5BD640Obj*)obj2) && ((T5BD640Obj*)obj2) == c)
                r = 1;
            else if (field_0c[4] >= 0 && c->type_8->id_10 == field_0c[4])
                r = 1;
            else if (field_0c[13] >= 0 && c->type_8->id_10 == field_0c[13])
                r = 1;
            else if (field_0c[14] >= 0 && c->type_8->id_10 == field_0c[14])
                r = 1;
            else
                r = 1;
        }
        break;
    }
    case 15:
        if (!APP_5BD640->Get9AA_4217C0() && APP_5BD640->View_2c() && ((T5BD640Obj*)obj1)
            && APP_5BD640->View_2c()->Visible_5DB240(((T5BD640Obj*)obj1)->id_4, 0))
            r = 1;
        break;
    case 16:
        if (!APP_5BD640->Get9AA_4217C0() && APP_5BD640->View_2c() && ((T5BD640Obj*)obj1)
            && !APP_5BD640->View_2c()->Visible_5DB240(((T5BD640Obj*)obj1)->id_4, 0))
            r = 1;
        break;
    case 17:
        if (((T5BD640Player*)player)->tech_102c->M_5903AB((short)field_0c[6]) == 2)
            r = 1;
        break;
    case 18:
        if (((T5BD640Obj*)obj1)->garr_24 && ((T5BD640Obj*)obj1)->garr_24->count_4 >= field_0c[0])
            r = 1;
        break;
    case 19:
        if (APP_5BD640->Get9BE_4219E0() >= field_0c[0])
            r = 1;
        break;
    default:
    invalid:
        r = 2;
        break;
    }
    return r;
}
#endif

// 0x5BDBD0 — clear the type and set all 16 fields to -1.
MATCH_FUNC(0x5BDBD0)
void S5BDBD0::Init_5BDBD0()
{
    field_4 = 0;
    for (int i = 0; i < 0x10; ++i)
        ((int*)this)[3 + i] = -1;
}

// 0x5BDBF0 — store field a2 when the current type uses it.
MATCH_FUNC(0x5BDBF0)
char S5BDBD0::Set_5BDBF0(int a2, int a3)
{
    int* row = this->table_00[this->field_4];
    if (!*(unsigned char*)((char*)row + a2))
        return 0;
    this->field_0c[a2] = a3;
    return 1;
}

// 0x5BDC20 — validate the condition: a type is set, unused fields are reset
// to -1, every required field (row byte 1) is set and optional ones (2) count;
// with a world, fields 2/3 must name live objects (except type 6), field 5 a
// player and fields 9..12 lie inside the map. Hands back the resolved objects
// and player.
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"
#include "engine-late/T5E5CF0Map.hpp"
MATCH_FUNC(0x5BDC20)
char S5BDBD0::Valid_5BDC20(C_vt62D238* world, C_vt61CE24** obj1, C_vt61CE24** obj2,
                           T5E5CF0Player** player)
{
    C_vt61CE24* a = 0;
    C_vt61CE24* b = 0;
    T5E5CF0Player* p = 0;
    char optional = 0;
    int set = 0;
    if (field_4 == 0)
        return 0;
    int i = 0;
    for (;;) {
        char used = ((char*)table_00[field_4])[i];
        if (used) {
            int v = field_0c[i];
            if (v != -1) {
                if (used == 2) {
                    optional = 1;
                    set++;
                }
                if (world) {
                    switch (i) {
                    case 2:
                        a = world->GetObject_5EA420(v);
                        if (field_4 == 6)
                            break;
                        if (a == 0)
                            return 0;
                        break;
                    case 3:
                        b = world->GetObject_5EA420(v);
                        if (field_4 == 6)
                            break;
                        if (b == 0)
                            return 0;
                        break;
                    case 5:
                        if (world->player_count_48 <= v)
                            return 0;
                        p = world->players_4c[v];
                        break;
                    case 9:
                    case 11:
                        if (v >= world->map_34->width_8)
                            return 0;
                        break;
                    case 10:
                    case 12:
                        if (v >= world->map_34->height_c)
                            return 0;
                        break;
                    }
                }
            } else if (used != 2)
                return 0;
        } else
            field_0c[i] = -1;
        if (++i >= 0x10)
            break;
    }
    if (optional && set == 0)
        return 0;
    if (obj1)
        *obj1 = a;
    if (obj2)
        *obj2 = b;
    if (player)
        *player = p;
    return 1;
}
#endif
