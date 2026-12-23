// tribetowerunitaimodule.cpp: TU249 of the original link order (0x5888D0-0x588CF0), medium confidence; name: inferred: core vt:0x62A70C TribeTowerUnitAIModule.
// Classes: vt:0x62A70C; unit AI for attacking buildings / towers (role)
// Assembled by Scripts/tu_move.py from Source/sim/C_vt62A1AC.cpp, Source/sim/C_vt62A70C.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt62A70C.cpp
// TribeTowerUnitAIModule — AI expert-family class (vtable 0x62A70C, base C_cluster_411D20).
#include "ptrint.h"
#include "C_vt62A70C.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "C_cluster_411D20.hpp"
#include "S62AExpert.hpp"

#ifndef MATCHED_NATIVE
class C_vt62A70C_5888D0 : public C_cluster_411D20 {
public:
    C_vt62A70C_5888D0(PTRINT a, int b);
    virtual void vslot_00();
};

#endif

// ---- from Source/sim/C_vt62A1AC.cpp
#include "C_vt62A1AC.hpp"
#include <math.h>
#include "C_cluster_411D20.hpp"

// Slot view of the 0x62A1AC expert for the bodies below (unit at +0x04,
// current task at +0x28).
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"   // folded: Tbl62A1AC
#include "ui/C_vt622368.hpp"   // folded: S412C30Player, T662Player, T53F670Player, Info62A1AC, Owner568DA0
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "sim/C_vt627094.hpp"   // folded: Obj62A1AC, T586820Unit

#endif

#ifndef MATCHED_NATIVE

#include "sim/T586330Row.hpp"
#include "ui/C_vt621200.hpp"   // folded: T586330Type

#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524

// local view (Unit62A1AC's +0x128 now also takes no argument; kept as is).
#include "sim/C_vt627094.hpp"   // folded: Obj62A1AC, T586820Unit

#endif

#ifndef MATCHED_NATIVE
// 0x5888D0 — TribeTowerUnitAIModule constructor: 39-entry type table.
MATCH_FUNC(0x5888D0)
C_vt62A70C_5888D0::C_vt62A70C_5888D0(PTRINT a, int b) : C_cluster_411D20(a, b)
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
        types_160[36] = 0x31;
        types_160[37] = 0xa;
        types_160[38] = 0x2a;
    }
    f169 = 0;
    period_13c = 0x3e8;
    ResetTimer_416E60();
}
#endif

#ifndef MATCHED_NATIVE
// 0x588B70 — slot +0x4C: whether this AI may target o: both players ranked
// (o unranked only for classes 9/0xA), not classes 1/0x2A, not a flagged
// class-0x50 type, not type 0x32, unit +0x48 >= 2; class 0xA only type 0x7E.
MATCH_FUNC(0x588B70)
int TribeTowerUnitAIModule::CanTarget_588B70(RGE_Action_Object* o)
{
    if (!o)
        return 0;
    RGE_Action_Object* u = unit_04;
    if (!u->owner_0c->player_id)
        return 0;
    short c = o->master_08->cls_16;
    if (c == 1 || c == 0x2a)
        return 0;
    if (!o->owner_0c->player_id && c != 9 && c != 0xa)
        return 0;
    if (o->master_08->type_04 == 0x50 && ((TRIBE_Building_Object*)o)->field_21D)
        return 0;
    short id = o->master_08->id_10;
    if (id == 0x32)
        return 0;
    if (u->object_state_48 < 2)
        return 0;
    if (c == 0xa)
        return id == 0x7e;
    return 1;
}
#endif

// 0x588C00 — slot 20: unit classes this expert keeps (all but 2-4, 0x13-0x15,
// 0x1B, 0x27, 0x31).
MATCH_FUNC(0x588C00)
int TribeMonkUnitAIModule::Keeps_588C00(int cls)
{
    if (cls == 3 || cls == 0x1b || cls == 0x27 || cls == 0x31 || cls == 4 || cls == 0x15
        || cls == 2 || cls == 0x13 || cls == 0x14)
        return 0;
    return 1;
}

#ifndef MATCHED_NATIVE
// 0x588C40 — slot 53 (notify): 0x1F4 with no count sends 0x209 and re-arms
// the timer (4); else 0x201 goes to every group member of another player.
// Everything then goes to the base handler 0x417A40.
MATCH_FUNC(0x588C40)
int TribeTowerUnitAIModule::Notify_588C40(S62ANote* n, unsigned long t)
{
    if (n->type_8 == 0x1f4) {
        if (n->p2_10 <= 0) {
            unit_04->owner_0c->Notify_4AE900(unit_04->id_04, unit_04->id_04, 0x209, n->caller_0, 0, 0);
            F_419700(t);
            return 4;
        }
        if (unit_04->objects_24) {
            for (int i = 0; i < unit_04->objects_24->count_4; i++) {
                RGE_Action_Object* m = ((S62AList*)unit_04->objects_24)->p_0[i];
                if (((TRIBE_Player*)m->owner_0c) != ((TRIBE_Player*)unit_04->owner_0c))
                    m->owner_0c->Notify_4AE900(unit_04->id_04, unit_04->id_04, 0x201, n->caller_0, 0, 0);
            }
        }
    }
    return Notify_417A40((struct S417A40Notify*)n, t);
}
#endif
