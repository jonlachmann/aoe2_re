// TribeTradeUnitAIModule — AI expert-family class (vtable 0x62A298, base C_cluster_411D20).
#include "ptrint.h"
#include "C_vt62A298.hpp"
#include "crt/crt_callees.hpp"
#include "C_cluster_411D20.hpp"
#include "S62AExpert.hpp"
#include <math.h>

#ifndef MATCHED_NATIVE

class C_vt62A298_586A00 : public C_cluster_411D20 {
public:
    C_vt62A298_586A00(PTRINT a, int b);
    virtual void vslot_00();
};

// 0x586A00 — TribeTradeUnitAIModule constructor: 7-entry type table for class-2 units,
// else 5 entries.
MATCH_FUNC(0x586A00)
C_vt62A298_586A00::C_vt62A298_586A00(PTRINT a, int b) : C_cluster_411D20(a, b)
{
    if (((RGE_Action_Object*)a)->master_08->cls_16 == 2) {
        count_164 = 7;
        types_160 = new int[7];
        if (types_160) {
            types_160[0] = 3;
            types_160[1] = 0x16;
            types_160[2] = 0x14;
            types_160[3] = 2;
            types_160[4] = 0x15;
            types_160[5] = 0x35;
            types_160[6] = 0x34;
        }
    } else {
        count_164 = 5;
        types_160 = new int[5];
        if (types_160) {
            types_160[0] = 3;
            types_160[1] = 0x11;
            types_160[2] = 0x12;
            types_160[3] = 0x34;
            types_160[4] = 0x13;
        }
    }
    f169 = 0;
}
#endif

#ifndef MATCHED_NATIVE

// 0x586B30 — slot 53 (notify). 0x20F: 2 when the player's stance beats a
// percent roll, else handled like 0x1F4. 0x202: retry a class-dependent
// target pick (orders 0x267 / 0x25D). 0x1F4: record the caller and resume.
MATCH_FUNC(0x586B30)
int TribeTradeUnitAIModule::Notify_586B30(S62ANote* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x20f:
        {
            int r = rand_5FCA45() * 100 / 0x7fff;
            if (((TRIBE_Player*)unit_04->owner_0c)->f_16c4 > r)
                return 2;
        }
        break;
    case 0x202:
        if (action_30 == 0x267) {
            int id;
            if (unit_04->master_08->cls_16 == 2)
                id = V_3C(-1, 0, 2, 0x2d, -1, 0);
            else
                id = V_3C(-1, 0, 2, 0x54, -1, 0);
            if (id != -1 && V_78(id, 1) == 1)
                return 6;
            if (unit_04->master_08->cls_16 == 2)
                id = V_3C(-1, 1, 2, 0x2d, -1, 0);
            else
                id = V_3C(-1, 1, 2, 0x54, -1, 0);
            if (id != -1 && V_78(id, 1) == 1)
                return 6;
        } else if (action_30 == 0x25d) {
            int x, y;
            if (V_44(&x, &y, 1) != 1 || (AddVisited_4156B0(x, y), V_7C(x, y, 1) == 0)) {
                ClearTarget_416D20();
                V_54(1);
                ForwardNotify_1C((S413Note*)n);
            }
        }
        ClearTarget_416D20();
        V_54(1);
        ForwardNotify_1C((S413Note*)n);
        return 2;
    case 0x1f4:
        break;
    default:
        return Notify_417A40((struct S417A40Notify*)n, t);
    }
    NotifyGroup_413580((S413Note*)n);
    if (n->p2_10 <= 0) {
        unit_04->owner_0c->Notify_4AE900(unit_04->id_04, unit_04->id_04, 0x209, n->caller_0, 0, 0);
        F_419700(t);
        return 4;
    }
    if (num_a0 == 0 || unit_04->owner_0c->Get_48F970() == 1)
        unit_04->owner_0c->Notify_4AE900(unit_04->id_04, unit_04->id_04, 0x201, n->caller_0, 0, 0);
    if (!Contains(n->caller_0) && !unit_04->owner_0c->Get_48F970() && target_34 != n->caller_0)
        CallForHelp_417250(n->caller_0);
    AddUnique(n->caller_0);
    unit_04->SetByte_52BC90(1);
    if (!unit_04->owner_0c->Get_48F970() && order_28 != -1)
        return 2;
    if (action_30 != 0x262) {
        V_10(unit_04->id_04, order_28, target_34, -1, tx_3c, ty_40, tz_44, range_48, 0, 0, field_2c);
        V_54(1);
    }
    Flee_A0(1, -1);
    return 3;
}

// 0x586EF0 — slot 54 (update): for the 0x48F970 player, step away from the
// nearest threat (slot +0x3C) by 7x the unit's speed (slot +0x98), 6; else 5.
MATCH_FUNC(0x586EF0)
int TribeTradeUnitAIModule::Update_586EF0(int a1)
{
    if (unit_04->owner_0c->Get_48F970()) {
        int id = V_3C(-1, -1, -1, -1, -1, 0);
        if (id != -1) {
            RGE_Action_Object* obj = unit_04->owner_0c->world_8c->GetObject_5EA420(id);
            if (obj) {
                float r = unit_04->GetSpeed_48E2D0() * 7.0f;
                float dx = obj->world_x_38 - unit_04->world_x_38;
                float dy = obj->world_y_3c - unit_04->world_y_3c;
                float len = (float)sqrt(dy * dy + dx * dx);
                float sx = -(dx / len * r);
                float sy = -(dy / len * r);
                V_98(sx + unit_04->world_x_38, sy + unit_04->world_y_3c, unit_04->world_z_40, 1);
                return 6;
            }
        }
    }
    return 5;
}
#endif
