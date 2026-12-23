// rge_action_make.cpp: TU008 of the original link order (0x406230-0x406460), medium confidence; name: inferred: core vt:0x61CB58 RGE_Action_Make.
// Classes: vt:0x61CB58
// Assembled by Scripts/tu_move.py from Source/app/C_vt61C524.cpp, Source/app/C_vt61CB58.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61CB58.cpp
// RGE_Action_Make — unit action class 0x61CB58 (action type 0x15; base: the
// 0x4095A0/0x409600 action, RGE_Action_Attack::Init_4095A0 / Init_409600 in app/C_vt61C524.cpp). This TU carries the two-argument
// ctor 0x4062D0 and the type-0x15 load ctor 0x406230 (BActApp view), both
// moved out of app/free_app.cpp.
#include "ptrint.h"
#include "app/C_vt61CB58.hpp"
#include "Function.hpp"

#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(PTRINT fd, void* buf, int n);
extern float g_save_version_6611fc;
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
#include "app/BActApp.hpp"
#endif
#ifndef MATCHED_NATIVE   // (formerly app/free_app.cpp)
// 0x406230 — type-0x15 action load ctor: +0x40 saved from data version 9.41
// on, else 120.0. Matches only as the first function of this TU: VC6 gives
// the read branch its own EH epilogue there (in free_app it was a WIP).
class T_406230 : public BActApp {
public:
    short type_04;                // +0x04
    char pad_06[0x40 - 6];
    float field_40;               // +0x40
    T_406230(int fd, int a2);
};
#endif

// 0x4062D0 — two-argument constructor wrapper, fields +0x30 and +0x40.
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
extern char g_vt_61CB58f;

// 0x406300 — slot +0x1C: state 6, then switch the unit (+0x08, slot +0x88)
// to the +0x30 object's +0x14 id when it differs from the unit's +0x4C.
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
#include "app/C_vt61CE24.hpp"   // folded: Bb53F020, Bb53F040, T629EF4Obj, V406300Unit, O43E7F0, T5BD640ObjV
#undef V4

// 0x406380 — slot: state 1 is done; state 6 works the target at the unit's
// rate (player +0x8C rate * master +0x104 * data +0x1C) and counts the gained
// amount off +0x2C; an exhausted job with an empty unit calls unit slot +0x74.
struct P406380 { char pad_00[0xa8]; float rate_a8; };
class O406380 {
public:
    virtual void o0(); virtual void o1(); virtual void o2(); virtual void o3();
    virtual void o4(); virtual void o5(); virtual void o6(); virtual void o7();
    virtual void o8(); virtual void o9(); virtual void o10(); virtual void o11();
    virtual void o12(); virtual void o13(); virtual void o14(); virtual void o15();
    virtual void o16(); virtual void o17(); virtual void o18(); virtual void o19();
    virtual void o20(); virtual void o21(); virtual void o22(); virtual void o23();
    virtual void o24(); virtual void o25(); virtual void o26(); virtual void o27();
    virtual void o28(); virtual void o29();
    virtual void V_78(short id, float amount, int a3);   // +0x78
    char pad_04[0x8c - 4];
    P406380* field_8c;            // +0x8C
};
struct M406380 { char pad_00[0x104]; float field_104; };
class U406380 {
public:
    virtual void u0(); virtual void u1(); virtual void u2(); virtual void u3();
    virtual void u4(); virtual void u5(); virtual void u6(); virtual void u7();
    virtual void u8(); virtual void u9(); virtual void u10(); virtual void u11();
    virtual void u12(); virtual void u13(); virtual void u14(); virtual void u15();
    virtual void u16(); virtual void u17(); virtual void u18(); virtual void u19();
    virtual void u20(); virtual void u21(); virtual void u22(); virtual void u23();
    virtual void u24(); virtual void u25(); virtual void u26(); virtual void u27();
    virtual void u28();
    virtual void V_74();                                 // +0x74
    virtual void u30(); virtual void u31(); virtual void u32(); virtual void u33();
    virtual void u34();
    virtual void V_8C(float amount, int a2, int a3);     // +0x8C
    int field_04;                 // +0x04
    M406380* master_08;           // +0x08
    O406380* owner_0c;            // +0x0C
    char pad_10[0x44 - 0x10];
    float field_44;               // +0x44
};
struct D406380 {
    char pad_00[0x14];
    short field_14;               // +0x14
    char pad_16[0x1c - 0x16];
    float field_1c;               // +0x1C
    char pad_20[0x30 - 0x20];
    short field_30;               // +0x30
};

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
extern void __cdecl sub_4BE980(PTRINT fd, void* buf, int n);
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

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x406230)
T_406230::T_406230(int fd, int a2) : BActApp(fd, a2, 1)
{
    this->type_04 = 0x15;
    if (g_save_version_6611fc >= 9.41f)
        sub_4BE980(fd, &this->field_40, 4);
    else
        this->field_40 = 120.0f;
}
#endif

MATCH_FUNC(0x4062D0)
RGE_Action_Make* RGE_Action_Make::Init_4062D0(PTRINT a1, PTRINT a2)
{
    Init_409600(a1, 1);
    *(void**)this = &g_vt_61CB58f;
    this->actionType_04 = 0x15;
    this->task_30 = (RGE_Task*)a2;
    this->timer_40 = 120.0f;
    return this;
}

MATCH_FUNC(0x406300)
void RGE_Action_Make::Start_406300(char a1)
{
    SetState_4015F0(6);
    short id = task_30->resIn_14;
    if (id >= 0 && actor_08->attribute_type_held_4c != id)
        actor_08->SetHeldAttribute_52B330(id, 0);
}

MATCH_FUNC(0x406330)
void RGE_Action_Make::M_406330(char a1)
{
    this->state_0c = a1;
    if (a1 == 6)
    {
        // Both branches store field_2c directly; field_40 then copies it
        // (VC6 forwards the store through edx).
        if (this->task_30->resIn_14 == 0x10)
            this->timer_2C = *(float*)(((char *)(((RGE_Static_Object*)this->actor_08)->owner_0c)->attrs) + 0x90);
        else
            this->timer_2C = *(float*)(((char *)(((RGE_Static_Object*)this->actor_08)->owner_0c)->attrs) + 0x160);
        this->timer_40 = this->timer_2C;
    }
}

MATCH_FUNC(0x406380)
char RGE_Action_Make::Update_406380()
{
    switch ((state_0c)) {
    case 1:
        return 1;
    case 6:
        if ((timer_2C) <= 0.0 && (timer_40) > 0.0) {
            if ((*(U406380 **)&actor_08)->field_44 > 0.0)
                break;
            (*(U406380 **)&actor_08)->V_74();
            return 0;
        }
        {
            U406380* u = (*(U406380 **)&actor_08);
            D406380* d = (*(D406380 **)&task_30);
            float rate = u->owner_0c->field_8c->rate_a8 * u->master_08->field_104 * d->field_1c;
            float before = u->field_44;
            if (d->field_30 != 0)
                u->owner_0c->V_78(d->field_14, rate, 0);
            else
                u->V_8C(rate, 1, 1);
            (timer_2C) -= (*(U406380 **)&actor_08)->field_44 - before;
        }
        break;
    }
    return 0;
}
