// rge_action_transport.cpp: TU012 of the original link order (0x408ED0-0x4095A0), medium confidence; name: inferred: core vt:0x61D1D8 RGE_Action_Transport.
// Classes: vt:0x61D1D8
// Assembled by Scripts/tu_move.py from Source/app/C_vt61C524.cpp, Source/app/C_vt61D1D8.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61D1D8.cpp
// RGE_Action_Transport — unit action class 0x61D1D8 (action type 0xC; base: the
// 0x4095A0/0x409600 action, RGE_Action_Attack::Init_4095A0 / Init_409600 in app/C_vt61C524.cpp). This TU carries the load-ctor
// wrapper 0x408ED0 and the five-argument ctor 0x408F00, moved out of
// app/free_app.cpp.
#include "Function.hpp"
#include "C_vt61D1D8.hpp"
#include "C_vt61CAB4.hpp"
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600

// 0x408ED0 — three-argument constructor wrapper with type word 0xc.
extern char g_vt_61D1D8;

// 0x408F00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61D1D8f;

class V61D1D8Unit {
public:
    char pad_00[0x40];
    int field_40;                 // +0x40
    float Dist_52B510(float x, float y, int a3);
    unsigned char Zone_52BDB0(int x, int y);
    int M_52BF20(int zone, float r);
};

// 0x408F90 — slot +0x5C set state: 4/11 queue a 0x44-byte move-to-point
// action (0x4073F0, radius 0.3) to the stored point on the +0x34 list, giving
// up with state 2; 2 restarts the actor's slot +0x40 with its master +0x18.
#ifndef MATCHED_NATIVE
class N408F90 {
public:
    N408F90(void* unit, float x, float y, float z, float r, int a6);   // 0x4073F0
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "sim/C_vt627094.hpp"   // folded: U408F90
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
#endif

#ifndef MATCHED_NATIVE
// 0x4090D0 — slot: per-state update. 11/4 poll the +0x34 move list (done ->
// state 2 / 6), 6 checks the reached point (zone, terrain 1/0x16/0x17 or slot
// +0x60 with 0x52B840) and notifies the owner 0x206/0x207, 13 notifies 0x1F9.
#define V8(p, n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3(); \
    virtual void p##n##_4(); virtual void p##n##_5(); virtual void p##n##_6(); virtual void p##n##_7();
#include "app/C_vt61CAB4.hpp"   // folded: L4090D0, B4058E0
#include "ui/C_vt6213C0.hpp"   // folded: MapT4093F0, Map4090D0
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "types/game/T5836B0Units.h"   // folded: G4090D0
class U4090D0 {
public:
    V8(u, 0) V8(u, 1) V8(u, 2) V8(u, 3) V8(u, 4) V8(u, 5) V8(u, 6) V8(u, 7)
    V8(u, 8) V8(u, 9) V8(u, 10)
    virtual void ub_0(); virtual void ub_1(); virtual void ub_2(); virtual void ub_3();
    virtual void Notify_170(int a, int b, int msg, int c, int d, int e);   // +0x170
    int id_04;                    // +0x04
    char pad_08[4];
    RGE_Player* owner_0c;            // +0x0C
    char pad_10[0x24 - 0x10];
    T5836B0Units* field_24;            // +0x24
    char M_52B840(int zone);
    int M_52BF20(int zone, float r);
};
#undef V8
#endif

#ifndef MATCHED_NATIVE
// 0x4093F0 — slot: is the target reached? (no-target object done; else any
// tile in the unit's footprint grown by 2.0 lies in the target zone, or with
// no zone is terrain 2 or 4).
#include "ui/C_vt6213C0.hpp"   // folded: MapT4093F0, Map4090D0
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class U4093F0 {
public:
    char pad_00[8];
    RGE_Master_Static_Object* master_08;           // +0x08
    RGE_Player* owner_0c;            // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    unsigned char Zone_52BDB0(int x, int y);
};
#endif

#undef V8

// ---- from Source/app/C_vt61C524.cpp
#include "C_vt61CB58.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "C_vt61D2C0.hpp"
#include "C_vt61C71C.hpp"
#include "C_vt61C524.hpp"
#include "C_vt61CAB4.hpp"

// 0x4013E0 — install the vtable at 0x61C524 and forward to 0x409630.
extern void sub_409630();

// 0x402EB0 — install the vtable at 0x61C71C and forward to 0x409630.

// Scalar deleting destructor wrappers.

// --- 0x406330: mode write + node/data derived value pair.
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
#include "sim/C_vt627094.hpp"   // folded: T406330Data, U_409BD0
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_save_version_6611fc;
// The move-to actor as the load ctor 0x401000 sees it: its master record and 0x529B60.
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
#include "app/BActApp.hpp"
// 0x61C524 move-to action (type 9) fields after the action base.
#define MOVE_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Static_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x40 - 0x2c]; \
    int field_40;                 /* +0x40 */ \
    int field_44;                 /* +0x44 */ \
    int field_48;                 /* +0x48 */ \
    float field_4c;               /* +0x4C */ \
    int field_50;                 /* +0x50 */ \
    short field_54;               /* +0x54 */ \
    short field_56;               /* +0x56 */ \
    unsigned char field_58;       /* +0x58 */ \
    unsigned char field_59;       /* +0x59 */ \
    unsigned char field_5a;       /* +0x5A */ \
    char pad_5b; \
    float field_5c;               /* +0x5C */ \
    float field_60;               /* +0x60 */ \
    float field_64;               /* +0x64 */
#endif

#ifndef MATCHED_NATIVE
// 0x4013F0 — vtable +0x14 save: base 0x4098D0, the saved fields, and the ids
// (+0x72) of the three master-object references (-1 when unset).
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
#include "app/C_vt61C62C.hpp"   // folded: Ta4098D0_4013F0
#endif
#ifndef MATCHED_NATIVE
// 0x61C71C action (type 3): +0x30 parameter, +0x40 flag (1 by default).
#define T3_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    RGE_Action_Object* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    char pad_28[0x30 - 0x28]; \
    int field_30;                 /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */
#endif
#ifndef MATCHED_NATIVE
// 0x403250 — type-3 action update: drop a vanished/finished/hostile target
// (state 0xB), then per state: 11 waits for the approach, 4 checks range and
// completes through 0x403490, 2 counts the +0x2C delay down, 13 notifies.
// The break/return choice per exit sets the block layout: the out-of-range
// arms `break` to the shared exit (placed after case 4's else), case 3 and
// the in-range arms `return 0` (brute-forced over 32 break/return combos).
#include "types/engine-late/C_cluster_5EA420.h"
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "types/game/T5836B0Units.h"
#define V8(p, n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3(); \
    virtual void p##n##_4(); virtual void p##n##_5(); virtual void p##n##_6(); virtual void p##n##_7();
#undef V8
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue
#endif
#ifndef MATCHED_NATIVE
// 0x403490 — type-3 action (gather/attack-object) completion step: a
// villager carrying a stockpile resource drops its rounded load on the owner,
// a depleted 0x50 target ends the action (message 0xBEB), otherwise the
// target is handed to the actor (slot +0xE0), the selection/minimap ping and
// owner-change bookkeeping run, and the action finishes with state 1.
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "sim/C_vt62C1E0.hpp"   // folded: G402EC0, PGame_4A7720, C_tpnl_inv_App, T5AB8B0Game, TApp6299, G403490, O5AADG, T498700App
#endif
#ifndef MATCHED_NATIVE
// 0x403740 — type-3 action target point: the target's position, a free tile
// next to it (0x1DC search, or the actor's own tile centre on a type-2 map
// cell) for a living gatherable target, or its +0x130 resource point.
extern "C" double __cdecl floor(double);
#include "types/game/T5836B0Units.h"
#include "ui/C_vt6213C0.hpp"   // folded: Map403740
#include "ui/C_vt621200.hpp"   // folded: M_402110v, M403740
#include "app/C_vt61CE24.hpp"   // folded: U403740, U_402110
#endif

// 0x409DE0 (formerly app/free_app.cpp).

#ifndef MATCHED_NATIVE
#include "app/D401930.hpp"   // D401930
#include "app/S401930.hpp"   // S401930
#include "app/rge_action_shared.hpp"   // O401930
class U401930;
#include "app/W401930.hpp"   // W401930
#include "app/P401930.hpp"   // P401930
#include "ui/C_vt620E50.hpp"   // folded: M401930L
#include "app/A401930.hpp"   // A401930
#include "app/U401930.hpp"   // U401930
#include <math.h>
#define ACT ((U401930*)actor_08)
#define TGT ((U401930*)target_10)

#endif

#ifndef MATCHED_NATIVE
// 0x402110 — retarget to unit t (a type-80 unit's +0x1C4 holder replaces it
// when the actor has +0x138 range): accept if already moving to it, else when
// in work range (0x52BDA0 slot +0xC8) or within the +0x4C range (+0.5 when
// slot +0x128 <= 0.1): set the target, store its point, state 4.
#include "ui/C_vt621200.hpp"   // folded: M_402110v, M403740
#endif

// 0x4095A0 / 0x409600 / 0x409660 — base action (vptr 0x61D2C0) ctor bodies and
// load, as methods of the base-action model RGE_Action_Attack (formerly view S409600).
// 0x409600 — base constructor: default fields, vtable, optional hook.
extern char g_vt_61D2C0f;
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_flt_9_92_61c718;
extern float g_save_version_6611fc;
#include "sim/C_vt627094.hpp"   // folded: W409600

// 0x409880 — slot +0x10: rebuild the +0x10 / +0x14 object pointers from the
// ids loaded into them (unit 0x529B40), refresh their ids, and relink the
// +0x34 list (0x405860).

// 0x409CC0 — action state name (state +0x0C) into buf.
#include <string.h>

// 0x409E10 (formerly app/free_app.cpp).
#include "app/S40SetBulk.hpp"

#ifndef MATCHED_NATIVE
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue
#endif

MATCH_FUNC(0x408ED0)
RGE_Action_Transport* RGE_Action_Transport::Init_408ED0(int a1, int a2)
{
    Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61D1D8;
    this->actionType_04 = 0xc;
    return this;
}

MATCH_FUNC(0x408F00)
RGE_Action_Transport* RGE_Action_Transport::Init_408F00(int a1, int a2, float a3, float a4, float a5)
{
    Init_409600(a1, 1);
    this->task_30 = (RGE_Task*)a2;
    *(void**)this = &g_vt_61D1D8f;
    this->actionType_04 = 0xc;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->targetZ_28 = a5;
    return this;
}

// 0x408F40 — slot +0x1C: state 0xB when the point is valid (x, y >= 0), else 2.
MATCH_FUNC(0x408F40)
void RGE_Action_Transport::Start_408F40(char a1)
{
    if (a1) {
        if (targetX_20 >= 0.0f && targetY_24 >= 0.0f)
            SetState_4015F0(0xb);
        else
            SetState_4015F0(2);
    } else {
        SetState_4015F0(2);
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x408F90)
void RGE_Action_Transport::SetState_408F90(unsigned char st)
{
    subActions_34->Clear_4058C0();
    state_0c = st;
    switch (st) {
    case 4:
    case 11: {
        N408F90* a;
        if (task_30)
            a = new N408F90(actor_08, targetX_20, targetY_24, targetZ_28, 0.3f, ((int)task_30->moveGfx_34));
        else
            a = new N408F90(actor_08, targetX_20, targetY_24, targetZ_28, 0.3f, ((int)actor_08->master_08->standing_graphic_18));
        if (a == 0) {
            SetState_4015F0(2);
            return;
        }
        subActions_34->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 2:
        actor_08->SetGraphic_52A380(((int)actor_08->master_08->standing_graphic_18));
        return;
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4090D0)
char RGE_Action_Transport::Update_4090D0()
{
    switch (state_0c) {
    case 11: {
        unsigned char r = subActions_34->Status_10();
        if (r > 0 && r <= 5)
            SetState_4015F0(2);
        break;
    }
    case 4: {
        unsigned char r = subActions_34->Status_10();
        if (r > 0 && r <= 5) {
            SetState_4015F0(6);
            return 0;
        }
        break;
    }
    case 6: {
        int zone = M_409560();
        if (zone == -1 || ((U4090D0*)actor_08)->M_52BF20(zone, 2.0f)) {
            if (((U4090D0*)actor_08)->field_24 && actor_08->objects_24->count_4 > 0) {
                if (Reached_4093F0()) {
                    if (actor_08->Scatter_52B840(M_409560())) {
                        if (((U4090D0*)actor_08)->field_24 && actor_08->objects_24->count_4 > 0)
                            actor_08->owner_0c->Notify_4AE900(actor_08->id_04, actor_08->id_04, 0x206, 0x266, 0, 0);
                    } else
                        actor_08->owner_0c->Notify_4AE900(actor_08->id_04, actor_08->id_04, 0x207, 0x266, 0, 0);
                } else {
                    RGE_Map* map = actor_08->owner_0c->world_8c->map_34;
                    if (targetX_20 == -1.0f ||
                        (map->TerrainAt_481740((int)targetX_20, (int)targetY_24) != 1 &&
                         map->TerrainAt_481740((int)targetX_20, (int)targetY_24) != 0x16 &&
                         map->TerrainAt_481740((int)targetX_20, (int)targetY_24) != 0x17))
                        actor_08->owner_0c->Notify_4AE900(actor_08->id_04, actor_08->id_04, 0x207, 0x266, 0, 0);
                }
            }
        } else
            actor_08->owner_0c->Notify_4AE900(actor_08->id_04, actor_08->id_04, 0x207, 0x266, 0, 0);
        SetState_4015F0(2);
        return 0;
    }
    case 1:
        return 1;
    case 13:
        ((U4090D0*)actor_08)->Notify_170(actor_08->id_04, actor_08->id_04, 0x1f9, 0x266, 0, 0);
        SetState_4015F0(2);
        return 3;
    }
    return 0;
}
#endif

// 0x4092B0 — slot +0x30: new target point, clear +0x1C, state 0xB.
MATCH_FUNC(0x4092B0)
int RGE_Action_Transport::SetPoint_4092B0(int a1, float x, float y, float z)
{
    targetX_20 = x;
    targetY_24 = y;
    target2Id_1C = 0;
    targetZ_28 = z;
    SetState_4015F0(0xb);
    return 1;
}

// 0x4092E0 — slot +0x34: move to (x, y, z): state 6 when the point is within
// 2.0 and its zone passes the unit's 0x52BF20 test; else, for a valid point,
// state 4 (unit == the actor) or 0xB.
MATCH_FUNC(0x4092E0)
int RGE_Action_Transport::MoveTo_4092E0(void* unit, float x, float y, float z)
{
    target2Id_1C = 1;
    int zone = ((V61D1D8Unit*)actor_08)->Zone_52BDB0((int)x, (int)y);
    float d = ((V61D1D8Unit*)actor_08)->Dist_52B510(x, y, ((V61D1D8Unit*)actor_08)->field_40);
    if (zone != -1 && ((V61D1D8Unit*)actor_08)->M_52BF20(zone, 2.0f) == 1 && d <= 2.0f) {
        targetX_20 = x;
        targetY_24 = y;
        targetZ_28 = z;
        SetState_4015F0(6);
        return 1;
    }
    if (x < 0.0 || y < 0.0)
        return 1;
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    if (unit != actor_08)
        SetState_4015F0(0xb);
    else
        SetState_4015F0(4);
    return 1;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4093F0)
int RGE_Action_Transport::Reached_4093F0()
{
    if (task_30 && task_30->terrain_0e == -1)
        return 1;
    U4093F0* u = ((U4093F0*)actor_08);
    RGE_Master_Static_Object* m = u->master_08;
    int x0 = (int)(u->x_38 - m->radius_x_34 - 2.0f);
    int y0 = (int)(u->y_3c - m->radius_y_38 - 2.0f);
    int x1 = (int)(m->radius_x_34 + u->x_38 + 2.0f);
    int y1 = (int)(u->y_3c + m->radius_y_38 + 2.0f);
    RGE_Map* map = u->owner_0c->world_8c->map_34;
    if (x0 < 0)
        x0 = 0;
    if (x1 >= map->width)
        x1 = map->width - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= map->height)
        y1 = map->height - 1;
    int zone = M_409560();
    if (targetX_20 != -1.0f)
        zone = ((U4093F0*)actor_08)->Zone_52BDB0((int)targetX_20, (int)targetY_24);
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            if (zone != -1) {
                if (((U4093F0*)actor_08)->Zone_52BDB0(x, y) == zone)
                    return 1;
            } else {
                if (map->TerrainAt_481740(x, y) == 2)
                    return 1;
                if (map->TerrainAt_481740(x, y) == 4)
                    return 1;
            }
        }
    }
    return 0;
}
#endif

MATCH_FUNC(0x409560)
int RGE_Action::M_409560()
{
    if (targetX_20 != -1.0f)
        return (unsigned char)actor_08->Sound_52BDB0((int)targetX_20, (int)targetY_24);
    return -1;
}
