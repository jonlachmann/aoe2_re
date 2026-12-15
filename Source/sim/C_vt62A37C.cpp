// C_vt62A37C — AI expert-family class (vtable 0x62A37C, base C_cluster_411D20).
#include "C_vt62A37C.hpp"
#include "C_cluster_411D20.hpp"
#include "S62AExpert.hpp"
#include "app/C_vt61CE24.hpp"

#ifndef MATCHED_NATIVE
class C_vt62A37C_586FC0 : public C_cluster_411D20 {
public:
    C_vt62A37C_586FC0(int a, int b);
    virtual void vslot_00();
};

// 0x586FC0 — C_vt62A37C constructor: 10-entry type table.
MATCH_FUNC(0x586FC0)
C_vt62A37C_586FC0::C_vt62A37C_586FC0(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0xa;
    types_160 = new int[0xa];
    if (types_160) {
        types_160[0] = 3;
        types_160[1] = 0x16;
        types_160[2] = 0x14;
        types_160[3] = 2;
        types_160[4] = 0x15;
        types_160[5] = 0x35;
        types_160[6] = 0x34;
        types_160[7] = 0x1b;
        types_160[8] = 0x27;
        types_160[9] = 0x31;
    }
    f169 = 0;
}

extern "C" int __cdecl rand_5FCA45();

// 0x5870B0 — slot 53 (notify). 0x20F: 2 when the player's stance beats a
// percent roll, else handled like 0x1F4: record the caller (0x201/0x209
// notifies), flag the unit and, with no order, re-run slot +0xA0 unless the
// current action is still in state 2.
MATCH_FUNC(0x5870B0)
int C_vt62A37C::Notify_5870B0(S62ANote* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x20f:
        {
            int r = rand_5FCA45() * 100 / 0x7fff;
            if (((S62AUnit*)unit_04)->owner_0c->stance_16c4 > r)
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
        ((S62AUnit*)unit_04)->owner_0c->Notify_11C(((S62AUnit*)unit_04)->id_04, ((S62AUnit*)unit_04)->id_04, 0x209, n->caller_0, 0, 0);
        F_419700(t);
        return 4;
    }
    ((S62AUnit*)unit_04)->owner_0c->Notify_11C(((S62AUnit*)unit_04)->id_04, ((S62AUnit*)unit_04)->id_04, 0x201, n->caller_0, 0, 0);
    if (!Contains(n->caller_0) && !((S62AUnit*)unit_04)->owner_0c->F_48F970() && target_34 != n->caller_0)
        CallForHelp_417250(n->caller_0);
    AddUnique(n->caller_0);
    ((S62AUnit*)unit_04)->SetByte_108(1);
    if (order_28 != -1)
        return 2;
    S62AUnit* u = (S62AUnit*)unit_04;
    if (!u->actions_130->State_4060A0() || u->actions_130->Cur_406170()->byte_0c == 2)
        Flee_A0(1, -1);
    return 3;
}
#endif

// 0x5872E0 — nested pointer call returning constant five.
#include "app/S48F970Get.hpp"   // T48F970
class A5872E0 {
public:
    char pad_00[0xc];
    T48F970* field_0c;            // +0xc
};
MATCH_FUNC(0x5872E0)
int C_vt62A37C::M_5872E0(int a1)
{
    ((A5872E0*)unit_04)->field_0c->Other_48F970();
    return 5;
}
