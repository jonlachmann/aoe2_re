// TribeBoarUnitAIModule / TribeSoldierUnitAIModule — AI expert-family classes (base C_cluster_411D20 /
// unit AI 0x61D890), one TU in address order:
//  - TribeBoarUnitAIModule (vtable 0x629EF4): ctor 0x584580 keeps the unit's start point
//    at +0x1A0; slots 53 (notify, 0x5845D0) and 54 (update, 0x584770).
//  - TribeSoldierUnitAIModule (vtable 0x62A544): ctor 0x5876D0, slots 53 (0x587DC0) and
//    54 (0x588090). 0x5876D0 must not be the first function of its TU (as the
//    first one VC6 duplicates the EH epilogue into each +0x169 branch), which
//    is why both classes share this file.
// VC6-only views; the unit at +0x04 is the authoritative RGE_Action_Object.
#include "ptrint.h"
#include "C_vt62A544.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt629EF4.hpp"
#include "C_cluster_411D20.hpp"
#include "app/C_vt61CE24.hpp"
#include "ui/C_cluster_494560.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"
#include "app/C_vt61D890.hpp"   // base unit AI (0x419B20)
#include "globals.hpp"

class C_vt629EF4_584580 : public C_cluster_411D20 {
public:
    C_vt629EF4_584580(RGE_Action_Object* unit, int b);
    virtual void vslot_00();
    float home_x_1a4;    // +0x1A4 (f1a0 holds x)
    float home_z_1a8;    // +0x1A8
};

// 0x584580 — constructor: no type table (+0x169 = 0), home point = the
// unit's position (+0x38/+0x3C/+0x40) at +0x1A0.
MATCH_FUNC(0x584580)
C_vt629EF4_584580::C_vt629EF4_584580(RGE_Action_Object* unit, int b) : C_cluster_411D20((PTRINT)unit, b)
{
    f169 = 0;
    *(float*)&f1a0 = unit->world_x_38;
    home_x_1a4 = unit->world_y_alias_3c;
    home_z_1a8 = unit->world_z_40;
}

struct S629EF4Notify { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
#include "ui/C_vt621200.hpp"   // folded: T629EF4Type
#include "engine-late/C_vt62D238.hpp"   // folded: T629EF4World, T62A544World
struct T629EF4Owner { char pad_00[PAD(0x8c, 168)]; RGE_Game_World* world_8c; };

// 0x5845D0 — slot 53 (notify): 0x1F4 with no count re-arms the timer and
// returns 4; otherwise records the caller, flags the unit (slot +0x108) and
// picks a target (slot +0x38); unless its class is 3/0x34/0xD/0x36 it is
// ordered (slot +0x58, flag = mode != 0x258). 0x20F returns 2; the rest go
// to the base handler 0x417A40.
MATCH_FUNC(0x5845D0)
int TribeBoarUnitAIModule::Notify_5845D0(S629EF4Notify* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x1f4: {
        if (n->p2_10 <= 0) {
            F_419700(t);
            return 4;
        }
        AddUnique(n->caller_0);
        unit_04->SetByte_52BC90(1);
        int id = V_38(0);
        RGE_Action_Object* obj = unit_04->owner_0c->world_8c->GetObject_5EA420(id);
        if (!obj) return 3;
        short c = obj->master_08->cls_16;
        if (c == 3 || c == 0x34 || c == 0xd || c == 0x36) return 3;
        if (field_30 != 0x258) {
            V_58(id, 1);
            return 3;
        }
        V_58(id, 0);
        return 3;
    }
    case 0x20f:
        return 2;
    }
    return Notify_417A40(n, t);
}

// 0x584770 — slot 54 (update): 1 in 7 ticks wander back toward the home
// point (slot +0x8C) when more than 2 tiles away, else jitter around the
// unit; returns 6 when moving, 5 otherwise.
MATCH_FUNC(0x584770)
int TribeBoarUnitAIModule::Update_584770(int a1)
{
    if (rand_5FCA45() % 7 == 0) {
        float hx = home_x_1a0;
        float hy = home_y_1a4;
        float dx = unit_04->world_x_38 - hx;
        float dy = unit_04->world_y_alias_3c - hy;
        if ((float)sqrt(dy * dy + dx * dx) > 2.0f) {
            V_8C(hx, hy, unit_04->world_z_40, 0.5f, 1, 1);
            return 6;
        }
        int rx = rand_5FCA45() % 6 - 3;
        int ry = rand_5FCA45() % 6 - 3;
        V_8C(rx + unit_04->world_x_38, ry + unit_04->world_y_alias_3c, unit_04->world_z_40, 0.5f, 1, 1);
        return 6;
    }
    return 5;
}

// ---- TribeSoldierUnitAIModule (vtable 0x62A544) ----
class T62A544Player { public: int F_48F970(); };
#include "sim/C_vt62B198.hpp"   // folded: Type55FA40, T62A544Type
struct T62A544Unit { char pad_00[PAD(8, 16)]; TRIBE_Master_Combat_Object* type_08; T62A544Player* owner_0c; };

class C_vt62A544_5876D0 : public C_cluster_411D20 {
public:
    C_vt62A544_5876D0(T62A544Unit* unit, int b);
    virtual void vslot_00();
};

// 0x5876D0 — constructor: 38-entry type table (39 with type 10 for the
// owner whose 0x48F970 flag is 1), 1.5 s period; +0x169 from the unit
// type (2: class 0x2F not 0x222, 3: id 0x20F/0x210, else type +0x1B1).
MATCH_FUNC(0x5876D0)
C_vt62A544_5876D0::C_vt62A544_5876D0(T62A544Unit* unit, int b) : C_cluster_411D20((PTRINT)unit, b)
{
    if (unit->owner_0c->F_48F970() == 1)
        count_164 = 0x27;
    else
        count_164 = 0x26;
    types_160 = new int[count_164];
    if (types_160) {
        types_160[0] = 0;
        types_160[1] = 3;
        types_160[2] = 4;
        types_160[3] = 0x1a;
        types_160[4] = 0x18;
        types_160[5] = 6;
        types_160[6] = 0x23;
        types_160[7] = 0x19;
        types_160[8] = 0x11;
        types_160[9] = 0xc;
        types_160[10] = 0x17;
        types_160[11] = 0x24;
        types_160[12] = 0x1c;
        types_160[13] = 0x12;
        types_160[14] = 0xd;
        types_160[15] = 0x1b;
        types_160[16] = 0x16;
        types_160[17] = 0x14;
        types_160[18] = 2;
        types_160[19] = 0x15;
        types_160[20] = 0x2c;
        types_160[21] = 0x2e;
        types_160[22] = 0x2b;
        types_160[23] = 0x2d;
        types_160[24] = 0x2f;
        types_160[25] = 0x32;
        types_160[26] = 0x33;
        types_160[27] = 0x34;
        types_160[28] = 0x35;
        types_160[29] = 0x36;
        types_160[30] = 0x37;
        types_160[31] = 0x27;
        types_160[32] = 0x38;
        types_160[33] = 0x39;
        types_160[34] = 0x13;
        types_160[35] = 0x3b;
        types_160[36] = 0x31;
        types_160[37] = 0x2a;
        if (unit->owner_0c->F_48F970() == 1)
            types_160[38] = 0xa;
    }
    period_13c = 0x5dc;
    ResetTimer_416E60();
    if (!unit->owner_0c->F_48F970() && unit->type_08->cls_16 == 0x2f && unit->type_08->copy_id_12 != 0x222)
        f169 = 2;
    else if (!unit->owner_0c->F_48F970() && (unit->type_08->id_10 == 0x20f || unit->type_08->id_10 == 0x210))
        f169 = 3;
    else if (unit->type_08->hero_mode_1b1)
        f169 = 1;
    else
        f169 = 0;
}

struct S62A544Notify { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
#include "sim/C_vt627094.hpp"   // folded: T62A544Obj
#include "engine-late/C_vt62D238.hpp"   // folded: T629EF4World, T62A544World
class T62A544Owner {
public:
    int F_48F970();
    char pad_00[PAD(0x8c, 168)];
    RGE_Game_World* world_8c;          // +0x8C
    char pad_90[PAD(0x9c - 0x90, 24)];
    int id_9c;                       // +0x9C
    char pad_a0[PAD(0x1028 - 0xa0, 4172)];
    char f1028;                      // +0x1028
    char pad_1029[PAD(0x16c5 - 0x1029, 1720)];
    unsigned char f16c5;             // +0x16C5
};
// VC6 view of the unit's vtable slots used here (RGE_Action_Object names them slot_NNN).
class T62A544U {
public:
    virtual void u_000(); virtual void u_004(); virtual void u_008(); virtual void u_00C(); virtual void u_010(); virtual void u_014(); virtual void u_018(); virtual void u_01C();
    virtual void u_020(); virtual void u_024(); virtual void u_028(); virtual void u_02C(); virtual void u_030(); virtual void u_034(); virtual void u_038(); virtual void u_03C();
    virtual void u_040(); virtual void u_044(); virtual void u_048(); virtual void u_04C(); virtual void u_050(); virtual void u_054(); virtual void u_058(); virtual void u_05C();
    virtual void u_060(); virtual void u_064(); virtual void u_068(); virtual void u_06C(); virtual void u_070(); virtual void u_074(); virtual void u_078(); virtual void u_07C();
    virtual void u_080(); virtual void u_084(); virtual void u_088(); virtual void u_08C(); virtual void u_090(); virtual void u_094(); virtual void u_098(); virtual void u_09C();
    virtual void u_0A0(); virtual void u_0A4(); virtual void u_0A8(); virtual void u_0AC(); virtual void u_0B0(); virtual void u_0B4(); virtual void u_0B8(); virtual void u_0BC();
    virtual void u_0C0(); virtual void u_0C4(); virtual void u_0C8(); virtual void u_0CC(); virtual void u_0D0(); virtual void u_0D4(); virtual void u_0D8(); virtual void u_0DC();
    virtual void u_0E0(); virtual void u_0E4(); virtual void u_0E8(); virtual void u_0EC(); virtual void u_0F0(); virtual void u_0F4(); virtual void u_0F8(); virtual void u_0FC();
    virtual void u_100(); virtual void u_104(); virtual void u_108(); virtual void u_10C(); virtual void u_110(); virtual void u_114();
    virtual float Get_118();        // +0x118 (0x48E2D0)
    virtual float Get_11C();         // +0x11C
    virtual void u_120(); virtual void u_124();
    virtual float Range_128();       // +0x128
    virtual float Range_12C();       // +0x12C
    virtual void u_130(); virtual void u_134(); virtual void u_138(); virtual void u_13C();
    virtual void u_140(); virtual void u_144(); virtual void u_148(); virtual void u_14C(); virtual void u_150(); virtual void u_154(); virtual void u_158(); virtual void u_15C();
    virtual void u_160(); virtual void u_164(); virtual void u_168(); virtual void u_16C(); virtual void u_170(); virtual void u_174(); virtual void u_178(); virtual void u_17C();
    virtual void u_180(); virtual void u_184(); virtual void u_188(); virtual void u_18C(); virtual void u_190(); virtual void u_194(); virtual void u_198(); virtual void u_19C();
    virtual void u_1A0(); virtual void u_1A4(); virtual void u_1A8(); virtual void u_1AC(); virtual void u_1B0(); virtual void u_1B4(); virtual void u_1B8(); virtual void u_1BC();
    virtual void u_1C0(); virtual void u_1C4(); virtual void u_1C8(); virtual void u_1CC(); virtual void u_1D0(); virtual void u_1D4(); virtual void u_1D8(); virtual void u_1DC();
    virtual void u_1E0(); virtual void u_1E4(); virtual void u_1E8(); virtual void u_1EC(); virtual void u_1F0(); virtual void u_1F4(); virtual void u_1F8(); virtual void u_1FC();
    virtual float Dist_200(Vector3 p);   // +0x200
    virtual void u_204(); virtual void u_208(); virtual void u_20C(); virtual void u_210(); virtual void u_214(); virtual void u_218(); virtual void u_21C();
    virtual void u_220(); virtual void u_224(); virtual void u_228(); virtual void u_22C(); virtual void u_230(); virtual void u_234(); virtual void u_238();
    virtual Point3i Pos_23C();   // +0x23C
    virtual void u_240(); virtual void u_244(); virtual void u_248(); virtual void u_24C(); virtual void u_250(); virtual void u_254(); virtual void u_258(); virtual void u_25C();
    virtual void u_260(); virtual void u_264(); virtual void u_268(); virtual void u_26C(); virtual void u_270(); virtual void u_274(); virtual void u_278(); virtual void u_27C();
    virtual void u_280(); virtual void u_284(); virtual void u_288(); virtual void u_28C(); virtual void u_290(); virtual void u_294(); virtual void u_298(); virtual void u_29C();
    virtual void u_2A0(); virtual void u_2A4(); virtual void u_2A8(); virtual void u_2AC(); virtual void u_2B0(); virtual void u_2B4(); virtual void u_2B8(); virtual void u_2BC();
    virtual void u_2C0();
    virtual int V_2C4();             // +0x2C4
    float Dist_52B460(T62A544U* o);
    float Dist_52B510(float x, float y, float z);
    int id_04;                       // +0x04
    TRIBE_Master_Combat_Object* type_08;            // +0x08
    T62A544Owner* owner_0c;          // +0x0C
    char pad_10[PAD(0x38 - 0x10, 64)];
    float x_38, y_3c, z_40;          // +0x38
    char pad_44[0x4c - 0x44];
    unsigned short f4c;              // +0x4C
    char pad_4e[PAD(0x78 - 0x4e, 66)];
    int field_78;                    // +0x78
    char pad_7c[PAD(0x130 - 0x7c, 212)];
    T4058C0Target* actions_130;      // +0x130
    char pad_134[PAD(0x21d - 0x134, 333)];
    char f21d;                       // +0x21D
};
extern int g_6642E0;

extern int __cdecl IsClass_583F60(char* p);

// 0x587A20 — slot +0x4C: whether this AI may target o. Needs both players
// ranked (o's unranked only for classes 9/0xA); the 0x48F970 player skips
// live targets for its 0x23/0x1A6/0x224 class-0xD units and out-ranged
// IsClass_583F60 targets; never for classes 0x33/1/0x2A, type 0x1BC, busy
// 0x36/0x6D units (action 0x7C/0x7D), a +0x4C 0x39 unit, a flagged class-0x50
// target or mode 3; mode 2 (not on 0x2BD) and mode 1 bound the distance.
MATCH_FUNC(0x587A20)
int TribeSoldierUnitAIModule::CanTarget_587A20(T62A544U* o)
{
    if (!o)
        return 0;
    if (!unit_04->owner_0c->id_9c)
        return 0;
    if (!o->owner_0c->id_9c) {
        short c = o->type_08->cls_16;
        if (c != 9 && c != 0xa)
            return 0;
    }
    if (unit_04->owner_0c->F_48F970() == 1) {
        TRIBE_Master_Combat_Object* t = unit_04->type_08;
        if (t->cls_16 == 0xd) {
            short id = t->id_10;
            if ((id == 0x23 || id == 0x1a6 || id == 0x224) && o->Get_118() > 0.0f)
                return 0;
        }
        if (IsClass_583F60((char*)o) && !IsClass_583F60((char*)unit_04)) {
            float r = unit_04->Range_128();
            if (o->Range_128() > r)
                return 0;
        }
    }
    TRIBE_Master_Combat_Object* t = unit_04->type_08;
    short id = t->id_10;
    short c = t->cls_16;
    if (c == 0x33)
        return 0;
    if (id == 0x1bc)
        return 0;
    if ((c == 0x36 || id == 0x6d) && unit_04->actions_130) {
        T61CE24Action* a = unit_04->actions_130->Cur_406170();
        if (a && (a->type_04 == 0x7c || a->type_04 == 0x7d))
            return 0;
    }
    if (unit_04->f4c == 0x39)
        return 0;
    TRIBE_Master_Combat_Object* ot = o->type_08;
    if (ot->cls_16 == 1 || ot->cls_16 == 0x2a)
        return 0;
    if (ot->type_04 == 0x50 && o->f21d)
        return 0;
    if (f169 == 3)
        return 0;
    float d = o->Dist_52B510(hx_16c, hy_170, unit_04->z_40);
    float lim = unit_04->Range_128() + 0.5f;
    if (!o->owner_0c->id_9c)
        lim += 1.5f;
    if (f169 == 2 && order_28 != 0x2bd && d > lim)
        return 0;
    if (f169 == 1) {
        if (order_28 == 0x2c7 && unit_04->V_2C4() == 1) {
            float dd = unit_04->Dist_200(((RGE_Action_Object*)o)->Position_407CB0());
            if (unit_04->Range_128() + 5.0f < dd)
                return 0;
        } else if (F_419810() == 1) {
            float dd = path_180->Dist_4A71D0(((RGE_Action_Object*)o)->Position_407CB0());
            if (unit_04->Range_128() + 5.0f < dd)
                return 0;
        } else if (unit_04->Range_128() + 5.0f < d)
            return 0;
    }
    return 1;
}

extern int g_occ_counts_77224c[5];
extern int* g_occ_buckets_772260[5];            // 8-byte rows (id at +0, value at +4), indexed i*2

// 0x587D20 — nearest live object (nonzero +0x11C) of the g_occ_buckets_772260[4] row table;
// its id, or -1.
MATCH_FUNC(0x587D20)
int TribeSoldierUnitAIModule::Nearest_587D20()
{
    int bestId = -1;
    float best = 0;
    for (int i = 0; i < g_occ_counts_77224c[4]; i++) {
        T62A544U* o = (T62A544U*)unit_04->owner_0c->world_8c->GetObject_5EA420(g_occ_buckets_772260[4][i * 2]);
        if (o != 0 && o->Get_11C() != 0.0f) {
            float d = unit_04->Dist_52B460(o);
            if (bestId == -1 || d < best) {
                bestId = o->id_04;
                best = d;
            }
        }
    }
    return bestId;
}

// 0x587DC0 — slot 53 (notify). 0x20F (attacked by class 0xD/0x36 while
// owned by the 0x48F970 player): resume the current order (slot +0x10) and
// sidestep up to 4 tiles at random (slot +0x9C), returning 3. 0x1FE / 0x200
// (0x200 only with range >= 1, an allowed task and a +0x16C5 roll) retarget
// through 0x419B20 when the mode is 0x258 or the type is 0x1FE (3 / 2).
// The rest go to the base handler 0x417A40.
MATCH_FUNC(0x587DC0)
int TribeSoldierUnitAIModule::Notify_587DC0(S62A544Notify* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x1fe:
    case 0x200:
        if (n->type_8 == 0x200) {
            if (!unit_04->owner_0c->F_48F970())
                break;
            if (unit_04->Range_128() < 1.0f)
                break;
            if (TargetType_412C10() == 3 || TargetType_412C10() == 0x1b || TargetType_412C10() == 0x27
                || TargetType_412C10() == 0x31 || TargetType_412C10() == 4)
                break;
            if (unit_04->owner_0c->f16c5 > rand_5FCA45() * 100 / 0x7fff)
                break;
        }
        if (field_30 == 0x258 || n->type_8 == 0x1fe) {
            float r;
            int f;
            if (n->type_8 == 0x1fe) {
                r = unit_04->Range_12C();
                f = 1;
            } else {
                r = unit_04->Range_128();
                f = 0;
            }
            int id = n->p1_c;
            if (id == -1 || n->type_8 != 0x1fe)
                id = field_34;
            if (((UnitAIModule*)this)->BackAway_419B20(id, r, f) == 1)   // base unit-AI 0x419B20
                return 3;
        }
        return 2;
    case 0x20f: {
        if (!unit_04->owner_0c->F_48F970())
            break;
        RGE_Static_Object* obj = unit_04->owner_0c->world_8c->GetObject_5EA420(n->caller_0);
        if (!obj)
            break;
        short c = obj->master_08->cls_16;
        if (c != 0xd && c != 0x36)
            break;
        if (field_30 == -1)
            break;
        if (order_28 != -1)
            V_10(unit_04->id_04, order_28, field_34, -1, field_3c, field_40, field_44, field_48, 0, 0, field_2c);
        T62A544U* u = unit_04;
        float x = (float)(rand_5FCA45() % 8) + (u->x_38 - 4.0f);
        if (x == u->x_38) {
            if (x > 10.0f)
                x -= 2.0f;
            else
                x += 2.0f;
        }
        u = unit_04;
        float y = (float)(rand_5FCA45() % 8) + (u->y_3c - 4.0f);
        if (y == u->y_3c) {
            if (y > 10.0f)
                y -= 2.0f;
            else
                y += 2.0f;
        }
        if (V_9C(x, y, u->z_40, 1, 1) == 1) {
            g_6642E0 = 1;
            return 3;
        }
        break;
    }
    }
    return Notify_417A40(n, t);
}

// 0x588090 — slot 54 (update). Mode 3 holds position (slot +0x20); class
// 0x2C2 idles; otherwise pick a target from the unit's surroundings
// (slot +0x23C -> 0x413810) and attack it (slot +0x58). Units of a
// non-0x48F970 owner fall back to 0x419810/0x419850 or re-home (0x4174F0);
// the others, when allowed, pick a target through slot +0x3C and step 3x
// the unit's range away from it (slot +0x98).
MATCH_FUNC(0x588090)
int TribeSoldierUnitAIModule::Update_588090(int a1)
{
    if (a1 == 1 && V_E0() == 8)
        return 6;
    if (unit_04->owner_0c->id_9c) {
        if (f169 == 3) {
            V_20(unit_04->x_38, unit_04->y_3c, 1);
            if (order_28 != 0x2c7)
                F_4174F0();
            if (f178 > 0)
                f17c = V_CC();
        } else if (unit_04->type_08->id_10 != 0x2c2) {
            int id = ((UnitAIModule*)this)->PickTarget_413810(((RGE_Action_Object*)unit_04)->Position_407CB0(), 0, 1, 1, 0, 0, 1, 0);
            if (id != -1) {
                if (order_28 == 0x2c7)
                    F_419820();
                if (V_58(id, 1) == 1) {
                    if (order_28 != 0x2bd)
                        order_28 = -1;
                    return 6;
                }
                if (order_28 == 0x2c7)
                    F_419980();
            }
            if (order_28 != 0x2c7) {
                if (f178 > 0)
                    f17c = V_CC();
                if (!unit_04->owner_0c->F_48F970()) {
                    if (unit_04->field_78 == -1) {
                        if (F_419810() == 1 && F_419850() == 1)
                            return 6;
                        if (f169 == 1 || f169 == 2) {
                            F_4174F0();
                            return 5;
                        }
                    }
                } else if ((g_game_6645c4->Get9A9_4217B0() != 1 || g_comm_handler_664520->cmdLog_1610->field_524 == 1
                            || unit_04->owner_0c->f1028) && order_28 != 0x2bd) {
                    int tgt = V_3C(-1, 3, -1, -1, -1, 0);
                    if (tgt != -1) {
                        RGE_Static_Object* obj = unit_04->owner_0c->world_8c->GetObject_5EA420(tgt);
                        if (obj) {
                            float r = unit_04->Get_118() * 3.0f;
                            float dx = obj->world_x_38 - unit_04->x_38;
                            float dy = obj->world_y_3c - unit_04->y_3c;
                            float len = (float)sqrt(dy * dy + dx * dx);
                            float sx = -(dx / len * r);   // a named step keeps fchs; fadd
                            float sy = -(dy / len * r);
                            V_98(sx + unit_04->x_38, sy + unit_04->y_3c, unit_04->z_40, 1);
                            return 6;
                        }
                    }
                }
            }
        }
    }
    return 5;
}
