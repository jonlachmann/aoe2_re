// TribePredatorUnitAIModule — AI expert-family class (vtable 0x629FD8, base C_cluster_411D20).
#include "ptrint.h"
#include "C_vt629FD8.hpp"
#include "C_cluster_411D20.hpp"

#ifndef MATCHED_NATIVE
class C_vt629FD8_584870 : public C_cluster_411D20 {
public:
    C_vt629FD8_584870(PTRINT a, int b);
    virtual void vslot_00();
};

// 0x584870 — TribePredatorUnitAIModule constructor: 18-entry type table.
MATCH_FUNC(0x584870)
C_vt629FD8_584870::C_vt629FD8_584870(PTRINT a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0x12;
    types_160 = new int[0x12];
    if (types_160) {
        types_160[0] = 4;
        types_160[1] = 0;
        types_160[2] = 0x1a;
        types_160[3] = 0x18;
        types_160[4] = 6;
        types_160[5] = 0x19;
        types_160[6] = 0xc;
        types_160[7] = 0x23;
        types_160[8] = 0x17;
        types_160[9] = 0x24;
        types_160[10] = 0x1c;
        types_160[11] = 0x2c;
        types_160[12] = 0x2e;
        types_160[13] = 0x2d;
        types_160[14] = 0x32;
        types_160[15] = 0x38;
        types_160[16] = 0x39;
        types_160[17] = 9;
    }
    f169 = 0;
    period_13c = 0x1770;
    ResetTimer_416E60();
    f1a0 = 0;
}
#endif

// 0x5849E0 / 0x584A60 — slots 19 / 20: does this expert handle the object's
// unit class / the given unit class?
#include "ui/C_vt621200.hpp"   // folded: T584B90Type, T5849E0Type
struct T5849E0Obj { char pad_00[8]; RGE_Master_Static_Object* type_8; };
MATCH_FUNC(0x5849E0)
int TribePredatorUnitAIModule::Handles_5849E0(T5849E0Obj* o)
{
    if (!o)
        return 0;
    switch (o->type_8->cls_16) {
    case 0: case 4: case 6: case 9: case 0xc: case 0x17: case 0x18: case 0x19: case 0x1a:
    case 0x1c: case 0x23: case 0x24: case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x32:
    case 0x38: case 0x39:
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x584A60)
int TribePredatorUnitAIModule::Keeps_584A60(int cls)
{
    switch (cls) {
    case 0xd: case 0x16: case 0x34: case 0x36: case 0x37:
        return 0;
    }
    return 1;
}

// 0x584AC0 — slot 53: message handler. 0x1FC: attack the +0x34 target when
// it is within the unit type's +0x2C range (3), else give up and pass the
// message on; 0x1FA with +0xC 600: re-arm the 1 s timer and give up. Others
// go to the base handler 0x417A40.
// The give-up path `break`s to the shared base call: dupB copies that short
// tail back in place, with the shared block's registers.
#ifndef MATCHED_NATIVE
struct Msg584AC0 { char pad_00[8]; int kind_8; int fc; };
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "types/engine-late/C_cluster_5EA420.h"
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct Unit584AC0 {
    char pad_00[8];
    RGE_Master_Static_Object* type_8;           // +0x08
    RGE_Player* info_c;           // +0x0C
    float Dist_52B460(void* o);
};
MATCH_FUNC(0x584AC0)
int TribePredatorUnitAIModule::Notify_584AC0(Msg584AC0* m, int a2)
{
    switch (m->kind_8) {
    case 0x1fc: {
        void* t = ((Unit584AC0*)unit_04)->info_c->world_8c->GetObject_5EA420(target_34);
        if (t && ((Unit584AC0*)unit_04)->Dist_52B460(t) <= ((Unit584AC0*)unit_04)->type_8->line_of_sight_2c) {
            V_58(target_34, 1);
            return 3;
        }
        GiveUp_416D20();
        V_54(1);
        V_1C(m);
        break;
    }
    case 0x1fa:
        if (m->fc == 0x258) {
            period_13c = 1000;
            ResetTimer_416E60();
            GiveUp_416D20();
            V_54(1);
        }
        break;
    }
    return Notify_417A40(m, a2);
}
#endif

// 0x584B90 — slot 54: re-arm the 6 s timer, then pick a target of type 4
// (any type when none) through slot +0x3C; the allowed range is the unit
// type's +0x2C scaled by game mode (3: 1/2, 4 / fallback: 1/3;
// negative = unlimited). In range: order it (slot +0x58), keep +0x1A0, 6;
// else 5.
#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
MATCH_FUNC(0x584B90)
int TribePredatorUnitAIModule::Update_584B90(int a1)
{
    period_13c = 0x1770;
    ResetTimer_416E60();
    int saved = f1a0;
    float range = -1.0f;
    int id = V_3C(4, 2, 2, -1, -1, 0);
    switch (g_game_6645c4->Get9BE_4219E0()) {
    case 4:
        range = unit_04->master_08->line_of_sight_2c * 0.33333334f;
        break;
    case 3:
        range = unit_04->master_08->line_of_sight_2c * 0.5f;
        break;
    }
    if (id < 0) {
        id = V_3C(-1, 2, 2, -1, -1, 0);
        range = unit_04->master_08->line_of_sight_2c * 0.33333334f;
    }
    void* obj = Lookup_419790(id);
    if (id != -1 && obj) {
        if (range < 0.0f || unit_04->Dist_52B460((RGE_Static_Object*)obj) <= range) {
            V_58(id, 0);
            f1a0 = saved;
            return 6;
        }
    }
    return 5;
}
#endif
