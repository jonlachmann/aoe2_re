// TribeSiegeWeaponUnitAIModule — AI expert-family class (vtable 0x62A7F0, base C_cluster_411D20).
#include "ptrint.h"
#include "C_vt62A7F0.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "S62AExpert.hpp"
#include "app/C_vt61CE24.hpp"
#include "ui/C_cluster_494560.hpp"

#ifndef MATCHED_NATIVE
#include "ui/C_vt621200.hpp"   // folded: T62A7F0Type
// +0x16 unit class
class T62A7F0Unit {               // the +0x04 unit
public:
#define V62A7F0(n) virtual void V_##n();
    V62A7F0(00) V62A7F0(01) V62A7F0(02) V62A7F0(03) V62A7F0(04) V62A7F0(05) V62A7F0(06) V62A7F0(07)
    V62A7F0(08) V62A7F0(09) V62A7F0(0a) V62A7F0(0b) V62A7F0(0c) V62A7F0(0d) V62A7F0(0e) V62A7F0(0f)
    V62A7F0(10) V62A7F0(11) V62A7F0(12) V62A7F0(13) V62A7F0(14) V62A7F0(15) V62A7F0(16) V62A7F0(17)
    V62A7F0(18) V62A7F0(19) V62A7F0(1a) V62A7F0(1b) V62A7F0(1c) V62A7F0(1d) V62A7F0(1e) V62A7F0(1f)
    V62A7F0(20) V62A7F0(21) V62A7F0(22) V62A7F0(23) V62A7F0(24) V62A7F0(25) V62A7F0(26) V62A7F0(27)
    V62A7F0(28) V62A7F0(29) V62A7F0(2a) V62A7F0(2b) V62A7F0(2c) V62A7F0(2d) V62A7F0(2e) V62A7F0(2f)
    V62A7F0(30) V62A7F0(31) V62A7F0(32) V62A7F0(33) V62A7F0(34) V62A7F0(35)
#undef V62A7F0
    virtual int Busy_D8();        // +0xD8
    int f04;                      // +0x04
    RGE_Master_Static_Object* type_08;         // +0x08
};


class C_vt62A7F0_588CF0 : public C_cluster_411D20 {
public:
    C_vt62A7F0_588CF0(RGE_Action_Object* a, int b);
    virtual void vslot_00();
};

// 0x588CF0 — TribeSiegeWeaponUnitAIModule constructor: 39-entry type table, 1 s period; mode
// 1 except for the 0x48F970 player and classes 0x36/0x33, types 0x117/0x21E.
MATCH_FUNC(0x588CF0)
C_vt62A7F0_588CF0::C_vt62A7F0_588CF0(RGE_Action_Object* a, int b) : C_cluster_411D20((PTRINT)a, b)
{
    count_164 = 0x27;
    types_160 = new int[0x27];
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
        types_160[36] = 0x27;
        types_160[37] = 0x31;
        types_160[38] = 0x2a;
    }
    if (!a->owner_0c->Get_48F970() && a->master_08->cls_16 != 0x36 && a->master_08->cls_16 != 0x33
        && a->master_08->id_10 != 0x117 && a->master_08->id_10 != 0x21e)
        f169 = 1;
    else
        f169 = 0;
    period_13c = 0x3e8;
    ResetTimer_416E60();
}

// 0x588FC0 — slot +0x4C: whether this AI may target o (cf. 0x587A20): not
// classes 1/0x2A, o's player ranked, mode 3 never, modes 2/1 bound the
// distance; then our player ranked, no flagged class-0x50 target, unit +0x48
// >= 2, class 0x33 only for the 0x48F970 player, not mid action 0x7C/0x7D;
// types 0x1A6/0x23/0x224 and classes 0x36/0x33 only hit a few classes.
MATCH_FUNC(0x588FC0)
int TribeSiegeWeaponUnitAIModule::CanTarget_588FC0(RGE_Action_Object* o)
{
    if (!o)
        return 0;
    short c = o->master_08->cls_16;
    if (c == 1 || c == 0x2a)
        return 0;
    if (!o->owner_0c->player_id)
        return 0;
    if (stance_169 == 3)
        return 0;
    float d = o->Dist_52B510(hx_16c, hy_170, unit_04->world_z_40);
    float lim = unit_04->GetMaxRange_128() + 0.5f;
    if (!o->owner_0c->player_id)
        lim += 1.5f;
    if (stance_169 == 2 && order_28 != 0x2bd && d > lim)
        return 0;
    if (stance_169 == 1) {
        if (order_28 == 0x2c7 && unit_04->PathFlag_492180() == 1) {
            float dd = unit_04->PathDist_48E710(o->Position_407CB0());
            if (unit_04->GetMaxRange_128() + 5.0f < dd)
                return 0;
        } else if (F_419810() == 1) {
            float dd = (path_180)->Dist_4A71D0(o->Position_407CB0());
            if (unit_04->GetMaxRange_128() + 5.0f < dd)
                return 0;
        } else if (unit_04->GetMaxRange_128() + 5.0f < d)
            return 0;
    }
    RGE_Action_Object* u = unit_04;
    if (!u->owner_0c->player_id)
        return 0;
    if (o->master_08->type_04 == 0x50 && ((TRIBE_Building_Object*)o)->field_21D)
        return 0;
    if (u->object_state_48 < 2)
        return 0;
    if (u->master_08->cls_16 == 0x33 && !u->owner_0c->Get_48F970())
        return 0;
    T61CE24Action* a = unit_04->actions_130->Cur_406170();
    if (a && (a->type_04 == 0x7d || a->type_04 == 0x7c))
        return 0;
    int uid = unit_04->master_08->id_10;
    int oc = o->master_08->cls_16;
    if (uid == 0x1a6 || uid == 0x23 || uid == 0x224) {
        if (oc == 3 || oc == 0x1b || oc == 0x27 || oc == 0x31 || oc == 0x34)
            return 1;
        return 0;
    }
    short uc = unit_04->master_08->cls_16;
    if (uc != 0x36 && uc != 0x33)
        return 1;
    if (oc == 3 || oc == 0x1b || oc == 0x27 || oc == 0x31 || oc == 0x34 || oc == 0x36 || oc == 0x33)
        return 1;
    return 0;
}

// 0x589290 — 0 for kinds 3, 0x1B, 0x27, 0x31, 4, 0x15, 2 and 0x14, else 1.
MATCH_FUNC(0x589290)
int TribeSiegeWeaponUnitAIModule::Accepts_589290(int a)
{
    if (a == 3 || a == 0x1b || a == 0x27 || a == 0x31 || a == 4 || a == 0x15 || a == 2 || a == 0x14)
        return 0;
    return 1;
}

// 0x5892D0 — base 0x416610(a, -1) unless the unit is busy (slot +0xD8) or of
// class 0x36.
MATCH_FUNC(0x5892D0)
int TribeSiegeWeaponUnitAIModule::Act_5892D0(int a)
{
    if (!((T62A7F0Unit*)unit_04)->Busy_D8() && unit_04->master_08->cls_16 != 0x36)
        return Flee_416610(a, -1);
    return 0;
}


// 0x589310 — slot 53 (notify). 0x1FE / 0x200 (0x200 only for the 0x48F970
// player with range >= 1, an allowed task and a +0x16C5 roll) retarget
// through 0x419B20 when the mode is 0x258 or the type is 0x1FE (3 / 2).
// 0x1F4 for a class-0x33 unit of that player records the caller (0x209 + 4
// with no count) and, when it is known, re-runs slots +0x54/+0xE4 (3). The
// rest go to the base handler 0x417A40.
MATCH_FUNC(0x589310)
int TribeSiegeWeaponUnitAIModule::Notify_589310(S62ANote* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x1fe:
    case 0x200:
        if (n->type_8 == 0x200) {
            if (!unit_04->owner_0c->Get_48F970())
                break;
            if (unit_04->GetMaxRange_128() < 1.0f)
                break;
            if (TargetType_412C10() == 3 || TargetType_412C10() == 0x1b || TargetType_412C10() == 0x27
                || TargetType_412C10() == 0x31 || TargetType_412C10() == 4)
                break;
            if (((TRIBE_Player*)unit_04->owner_0c)->f_16c5 > rand_5FCA45() * 100 / 0x7fff)
                break;
        }
        if (action_30 == 0x258 || n->type_8 == 0x1fe) {
            float r;
            int f;
            if (n->type_8 == 0x1fe) {
                f = 1;
                r = unit_04->GetMinRange_12C();
            } else {
                f = 0;
                r = unit_04->GetMaxRange_128();
            }
            int id = n->p1_c;
            if (id == -1 || n->type_8 != 0x1fe)
                id = target_34;
            if (BackAway_419B20(id, r, f) == 1)
                return 3;
        }
        return 2;
    case 0x1f4:
        if (unit_04->master_08->cls_16 != 0x33 || !unit_04->owner_0c->Get_48F970())
            break;
        NotifyGroup_413580((S413Note*)n);
        if (n->p2_10 <= 0) {
            unit_04->owner_0c->Notify_4AE900(unit_04->id_04, unit_04->id_04, 0x209, n->caller_0, 0, 0);
            F_419700(t);
            return 4;
        }
        if (!Lookup_419790(n->caller_0))
            return 2;
        V_54(1);
        V_E4(1);
        return 3;
    }
    return Notify_417A40((struct S417A40Notify*)n, t);
}
#endif
