#include "ptrint.h"
#include "C_vt62A460.hpp"
#include "crt/crt_callees.hpp"
#include "C_cluster_411D20.hpp"
#include "S62AExpert.hpp"

#ifndef MATCHED_NATIVE
class C_vt62A460_587300 : public C_cluster_411D20 {
public:
    C_vt62A460_587300(PTRINT a, int b);
    virtual void vslot_00();
};

#endif


#ifndef MATCHED_NATIVE
// 0x587300 — TribeFishingShipUnitAIModule constructor: 13-entry type table.
MATCH_FUNC(0x587300)
C_vt62A460_587300::C_vt62A460_587300(PTRINT a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0xd;
    types_160 = new int[0xd];
    if (types_160) {
        types_160[0] = 3;
        types_160[1] = 0x16;
        types_160[2] = 0x14;
        types_160[3] = 2;
        types_160[4] = 0x15;
        types_160[5] = 5;
        types_160[6] = 0x1f;
        types_160[7] = 0x21;
        types_160[8] = 0x35;
        types_160[9] = 0x34;
        types_160[10] = 0x1b;
        types_160[11] = 0x27;
        types_160[12] = 0x31;
    }
    f169 = 0;
}
#endif

MATCH_FUNC(0x587420)
int TribeFishingShipUnitAIModule::M_587420(int v)
{
    return v == 0x1f || v == 5;
}

// 0x587440 — map a small set of tags to slot 2; -1 when unknown.
MATCH_FUNC(0x587440)
int TribeFishingShipUnitAIModule::MapTag_587440(int a1)
{
    if (a1 == 31 || a1 == 5 || a1 == 33)
        return 2;
    else
        return -1;
}

#ifndef MATCHED_NATIVE
// 0x587470 — slot 53 (notify). 0x20F: 2 when the player's stance beats a
// percent roll, else handled like 0x1F4: record the caller (0x201/0x209
// notifies), flag the unit; idle (or 0x48F970-player) units resume their
// order (slot +0x10) unless on 0x262 and re-run slot +0xA0.
MATCH_FUNC(0x587470)
int TribeFishingShipUnitAIModule::Notify_587470(S62ANote* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x20f:
        {
            int r = rand_5FCA45() * 100 / 0x7fff;
            if (((TRIBE_Player*)unit_04->owner_0c)->f_16c4 > r)
                return 2;
        }
        break;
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
#endif
