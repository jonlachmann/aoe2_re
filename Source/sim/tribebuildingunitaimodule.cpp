// tribebuildingunitaimodule.cpp: TU251 of the original link order (0x589520-0x589AE0), low confidence; name: inferred: core vt:0x62A8D8 TribeBuildingUnitAIModule.
// Classes: vt:0x62A8D8; unit AI for passive buildings (role)
// Assembled by Scripts/tu_move.py from Source/sim/C_vt62A8D8.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt62A8D8.cpp
// TribeBuildingUnitAIModule — AI expert-family class (vtable 0x62A8D8, base C_cluster_411D20).
#include "ptrint.h"
#include "sim/C_vt62A8D8.hpp"
#include "C_cluster_411D20.hpp"
#include "S62AExpert.hpp"
#include "sim/C_vt629C5C.hpp"

#include "sim/C_cluster_585FF0.hpp"

#ifndef MATCHED_NATIVE
class C_vt62A8D8_589520 : public C_cluster_411D20 {
public:
    C_vt62A8D8_589520(PTRINT a, int b);
    virtual void vslot_00();
};

#endif

#ifndef MATCHED_NATIVE
// 0x589520 — TribeBuildingUnitAIModule constructor: 38-entry type table.
MATCH_FUNC(0x589520)
C_vt62A8D8_589520::C_vt62A8D8_589520(PTRINT a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0x26;
    types_160 = new int[0x26];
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
        types_160[27] = 0x35;
        types_160[28] = 0x36;
        types_160[29] = 0x37;
        types_160[30] = 0x38;
        types_160[31] = 0x39;
        types_160[32] = 0x13;
        types_160[33] = 0x3b;
        types_160[34] = 0x34;
        types_160[35] = 0x31;
        types_160[36] = 0x27;
        types_160[37] = 0x2a;
    }
    f169 = 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x5897A0 — slot 53 (notify). 0x1F4: with no count send 0x209 and re-arm
// the timer (4); else send 0x201 to our player and to every group member of
// another player, maybe retarget (0x417250), record the caller and flag the
// unit. 0x258 records the caller, 0x2BB forgets it. Always 2 otherwise.
MATCH_FUNC(0x5897A0)
int TribeBuildingUnitAIModule::Notify_5897A0(S62ANote* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x1f4: {
        if (n->p2_10 <= 0) {
            unit_04->owner_0c->Notify_4AE900(unit_04->id_04, unit_04->id_04, 0x209, n->caller_0, 0, 0);
            F_419700(t);
            return 4;
        }
        unit_04->owner_0c->Notify_4AE900(unit_04->id_04, unit_04->id_04, 0x201, n->caller_0, 0, 0);
        if (unit_04->objects_24) {
            for (int i = 0; i < unit_04->objects_24->count_4; i++) {
                RGE_Action_Object* m = ((S62AList*)unit_04->objects_24)->p_0[i];
                if (((TRIBE_Player*)m->owner_0c) != ((TRIBE_Player*)unit_04->owner_0c))
                    m->owner_0c->Notify_4AE900(m->id_04, m->id_04, 0x201, n->caller_0, 0, 0);
            }
        }
        T629C5CList* l = (T629C5CList*)&arr_9c;
        if (!l->Contains(n->caller_0) && !unit_04->owner_0c->Get_48F970() && target_34 != n->caller_0)
            CallForHelp_417250(n->caller_0);
        l->AddUniqueR(n->caller_0);
        unit_04->SetByte_52BC90(1);
        return 2;
    }
    case 0x20f:
        return 2;
    case 0x258: {
        T629C5CList* l = (T629C5CList*)&arr_9c;
        l->AddUniqueR(n->caller_0);
        unit_04->SetByte_52BC90(1);
        return 2;
    }
    case 0x2bb:
        if (Contains(n->caller_0))
            ((T629C5CList*)&arr_9c)->RemoveValue(n->caller_0);
        return 2;
    }
    return 2;
}
#endif
