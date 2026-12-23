// rge_action.cpp: TU013 of the original link order (0x4095A0-0x409E60), low confidence; name: inferred: core vt:0x61D2C0 RGE_Action.
// Classes: vt:0x61D2C0; unit action base (RGE_Action)
// Assembled by Scripts/tu_move.py from Source/app/C_vt61C524.cpp, Source/app/C_vt61C62C.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61C524.cpp
#include "vtable.h"
#include "ptrint.h"
#include "C_vt61CB58.hpp"
#include "crt/crt_callees.hpp"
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

class D61C524 { public: virtual void Delete(int flags); };

// 0x4095A0 / 0x409600 / 0x409660 — base action (vptr 0x61D2C0) ctor bodies and
// load, as methods of the base-action model RGE_Action_Attack (formerly view S409600).
// 0x409600 — base constructor: default fields, vtable, optional hook.
extern char g_vt_61D2C0f;
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_flt_9_92_61c718;
extern float g_save_version_6611fc;
// Nested lookup behind the +0x08 unit: unit->field_08->field_f8->field_04[idx].
class W409600C {
public:
    char pad_00[4];
    RGE_Task** field_04;   // +0x04
};
class W409600B {
public:
    char pad_00[0xf8];
    W409600C* field_f8;           // +0xf8
};
#include "sim/C_vt627094.hpp"   // folded: W409600

#ifndef MATCHED_NATIVE
class N409810 {
public:
    N409810(RGE_Action_Object* u);
    int f0, f4, f8;
};
#endif

// 0x409880 — slot +0x10: rebuild the +0x10 / +0x14 object pointers from the
// ids loaded into them (unit 0x529B40), refresh their ids, and relink the
// +0x34 list (0x405860).
#ifndef MATCHED_NATIVE
class R409880 { public: RGE_Action_Object* Relink_529B40(PTRINT id); };
class L409880 { public: void Relink_405860(); };

// 0x409A80 — Check_409A40, then the +0x34 sub-action list's slot +0x10 while
// it holds entries, else state == 1 (the ternary drops VC6's xor eax).
class L409A80 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual bool Done_10();                     // +0x10
    char pad_04[4];
    int count_08;                 // +0x08
};
#endif

#ifndef MATCHED_NATIVE
// 0x409BD0 — re-target the +0x30 entry: find the entry with the same +0x06 id
// in the object's +0xF8 list (searching backwards), restart the actor's 0x40
// slot with the matching +0x34..+0x40 value, notify via slot +0x44 and the
// +0x34 list's slot +0x1C, and store the new entry; no list clears both.
struct E_409BD0 {
    char pad_00[6];
    short id_06;                  // +0x06
    char pad_08[0x34 - 8];
    int f34, f38, f3c, f40;       // +0x34..+0x40
    int Match(PTRINT d)
    {
        if (d == f34) return f34;
        if (d == f38) return f38;
        if (d == f3c) return f3c;
        if (d == f40) return f40;
        return 0;
    }
};
struct L_409BD0 {
    char pad_00[4];
    E_409BD0** items_04;          // +0x04
    short count_08;               // +0x08
};
struct O_409BD0 {
    char pad_00[0xf8];
    L_409BD0* list_f8;            // +0xF8
};
class Q_409BD0 {
public:
    virtual void q0(); virtual void q1(); virtual void q2(); virtual void q3();
    virtual void q4(); virtual void q5(); virtual void q6();
    virtual void V_1C(O_409BD0* o, E_409BD0* from, E_409BD0* to);
};
#endif

// 0x409CC0 — action state name (state +0x0C) into buf.
#include <string.h>

// 0x409E10 (formerly app/free_app.cpp).
#include "app/S40SetBulk.hpp"

#ifndef MATCHED_NATIVE
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue
#endif

#undef MOVE_FIELDS
#undef T3_FIELDS
#undef V8
#undef ACT
#undef TGT

// ---- from Source/app/C_vt61C62C.cpp
#include "C_vt61C62C.hpp"

// 0x402990 — three-argument constructor wrapper with type word 0xa.
extern char g_vt_61C62C;
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
#include "app/C_vt61CAB4.hpp"

// 0x4029C0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C62Cf;

#include "sim/C_cluster_403DC0.hpp"

MATCH_FUNC(0x4095A0)
RGE_Action* RGE_Action::Init_4095A0(int a1, PTRINT a2, int a3)
{
    this->targetId_18 = -1;
    this->target2Id_1C = -1;
    this->field_3d = 0;
    *(void**)this = &g_vt_61D2C0f;
    if (a3 != 0)
        this->RGE_Action::Load_409660(a1, a2);
    return this;
}

MATCH_FUNC(0x4095E0)
RGE_Action* RGE_Action::D_4095E0(int flags)
{
    Dtor_409630();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x409600)
RGE_Action* RGE_Action::Init_409600(PTRINT a1, int a2)
{
    this->targetId_18 = -1;
    this->target2Id_1C = -1;
    this->field_3d = 0;
    *(void**)this = &g_vt_61D2C0f;
    if (a2 != 0)
        this->RGE_Action::Init_4097C0((RGE_Action_Object*)a1);
    return this;
}

MATCH_FUNC(0x409630)
void RGE_Action::Dtor_409630()
{
    SET_VTABLE(this, 61D2C0);
    this->SetTarget_409AD0(0);
    this->RGE_Action::SetTarget2_409B50(0);
    if (this->subActions_34 != 0)
    {
        ((D61C524*)this->subActions_34)->Delete(1);
        this->subActions_34 = 0;
    }
}

MATCH_FUNC(0x409660)
int RGE_Action::Load_409660(int fd, PTRINT a2)
{
    short idx;
    this->actionType_04 = 0;
    this->actor_08 = (RGE_Action_Object*)a2;
    this->subActions_34 = this->MakeActionList_409810(a2);
    sub_4BE980(fd, &this->state_0c, 1);
    sub_4BE980(fd, &a2, 4);
    if (a2 == -1)
        this->target_10 = 0;
    else
        this->target_10 = (RGE_Static_Object*)a2;
    sub_4BE980(fd, &a2, 4);
    if (a2 == -1)
        this->target2_14 = 0;
    else
        this->target2_14 = (RGE_Static_Object*)a2;
    sub_4BE980(fd, &this->targetId_18, 4);
    sub_4BE980(fd, &this->target2Id_1C, 4);
    sub_4BE980(fd, &this->targetX_20, 4);
    sub_4BE980(fd, &this->targetY_24, 4);
    sub_4BE980(fd, &this->targetZ_28, 4);
    sub_4BE980(fd, &this->timer_2C, 4);
    if (g_save_version_6611fc >= g_flt_9_92_61c718)
        sub_4BE980(fd, &this->field_3d, 1);
    else
        this->field_3d = 0;
    sub_4BE980(fd, &idx, 2);
    if (idx == -1)
        this->task_30 = 0;
    else
        this->task_30 = ((W409600B*)this->actor_08->master_08)->field_f8->field_04[idx];
    sub_4BE980(fd, &this->field_3c, 1);
    this->subActions_34->Load_4057F0(fd);
    sub_4BE980(fd, &idx, 2);
    this->sprite_38 = (RGE_Sprite*)this->actor_08->Get_529B60(idx);
    return 1;
}

MATCH_FUNC(0x4097C0)
int RGE_Action::Init_4097C0(RGE_Action_Object* a1)
{
    this->actionType_04 = 0;
    this->actor_08 = a1;
    this->state_0c = 0;
    this->target_10 = 0;
    this->target2_14 = 0;
    this->targetX_20 = 0;
    this->targetY_24 = 0;
    this->targetZ_28 = 0;
    this->timer_2C = 0;
    this->task_30 = 0;
    this->subActions_34 = MakeActionList_409810((PTRINT)a1);
    this->sprite_38 = 0;
    this->field_3c = 0;
    this->field_3d = 0;
    return 1;
}

MATCH_FUNC(0x409810)
RGE_Action_List* RGE_Action::MakeActionList_409810(PTRINT a1)
{
#ifndef MATCHED_NATIVE
    return (RGE_Action_List*)new N409810(this->actor_08);
#else
    return 0;
#endif
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x409880)
void RGE_Action::Relink_409880()
{
    if (target_10) {
        target_10 = ((R409880*)actor_08)->Relink_529B40((PTRINT)target_10);
        if (target_10)
            targetId_18 = target_10->id_04;
    }
    if (target2_14) {
        target2_14 = ((R409880*)actor_08)->Relink_529B40((PTRINT)target2_14);
        if (target2_14)
            target2Id_1C = target2_14->id_04;
    }
    if (subActions_34)
        ((L409880*)subActions_34)->Relink_405860();
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4098D0)
void RGE_Action::Save_4098D0(PTRINT fd)
{
    int id;
    short sid;
    sub_4BEBD0(fd, &actionType_04, 2);
    sub_4BEBD0(fd, &state_0c, 1);
    if (target_10 == 0) id = -1; else id = target_10->id_04;
    sub_4BEBD0(fd, &id, 4);
    if (target2_14 == 0) id = -1; else id = target2_14->id_04;
    sub_4BEBD0(fd, &id, 4);
    sub_4BEBD0(fd, &targetId_18, 4);
    sub_4BEBD0(fd, &target2Id_1C, 4);
    sub_4BEBD0(fd, &targetX_20, 4);
    sub_4BEBD0(fd, &targetY_24, 4);
    sub_4BEBD0(fd, &targetZ_28, 4);
    sub_4BEBD0(fd, &timer_2C, 4);
    sub_4BEBD0(fd, &field_3d, 1);
    if (task_30 == 0) sid = -1; else sid = task_30->taskId_02;
    sub_4BEBD0(fd, &sid, 2);
    sub_4BEBD0(fd, &field_3c, 1);
    subActions_34->Save_405880(fd);
    if (sprite_38 == 0) sid = -1; else sid = sprite_38->id_72;
    sub_4BEBD0(fd, &sid, 2);
}
#endif

MATCH_FUNC(0x409A00)
short RGE_Action::GetActionType_409A00()
{
    return this->actionType_04;
}

MATCH_FUNC(0x409A10)
int RGE_Action_Bird::M_409A10()
{
    return 0;
}

MATCH_FUNC(0x409A20)
bool RGE_Action::M_409A20(int unused)
{
    (void)unused;
    return false;
}

MATCH_FUNC(0x409A30)
bool RGE_Action::M_409A30(int a, int b)
{
    (void)a; (void)b;
    return false;
}

#ifndef MATCHED_NATIVE
// 0x409A40 — slots +0x20/+0x24: drop the +0x10 / +0x14 objects once gone
// (state >= 7) through slots +0x54 / +0x58.
MATCH_FUNC(0x409A40)
bool RGE_Action::Check_409A40()
{
    if (target_10 && target_10->state_48 >= 7)
        SetTarget_402960(0);
    if (target2_14 && target2_14->object_state_48 >= 7)
        SetTarget2_409B50(0);
    return true;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x409A80)
bool RGE_Action::Check_409A80()
{
    if (target_10 && target_10->state_48 >= 7)
        SetTarget_402960(0);
    if (target2_14 && target2_14->object_state_48 >= 7)
        SetTarget2_409B50(0);
    if (((L409A80*)subActions_34)->count_08)
        return ((L409A80*)subActions_34)->Done_10();
    return state_0c == 1 ? true : false;
}
#endif

// 0x409AD0 — slot +0x54: notify the owner world's old target before switching
// to the new one; a non-null new target stores its +4 id and gets the unit,
// this's +4 code and 0 through its +0xCC slot; null stores -1.
MATCH_FUNC(0x409AD0)
void RGE_Action_Bird::SetTarget_409AD0(T402AF0Unit* t)
{
    if (target_10 && ((T402AF0Unit*)target_10) != t)
    {
        T402AF0Ref* found = ((T402AF0Ref*)actor_08->owner_0c->world_8c->GetObject_5EA420(targetId_18));
        if (found)
            ((T409AD0Target*)found)->Td0(((T402AF0Unit*)actor_08));
    }
    if (((T402AF0Unit*)target_10) != t)
    {
        target_10 = (RGE_Static_Object*)(t);
        if (t)
        {
            targetId_18 = t->id_04;
            ((T409AD0Target*)t)->Tcc(((T402AF0Unit*)actor_08), this->actionType_04, 0);
        }
        else
        {
            targetId_18 = -1;
        }
    }
}

MATCH_FUNC(0x409B50)
void RGE_Action::SetTarget2_409B50(RGE_Static_Object* t)
{
    if (this->target2_14 != 0 && this->target2_14 != t)
    {
        RGE_Action_Object* u = this->actor_08->owner_0c->world_8c->GetObject_5EA420(this->target2Id_1C);
        if (u != 0)
            u->Dec_41A410(this->actor_08);
    }
    if (this->target2_14 != t)
    {
        this->target2_14 = t;
        if (t != 0)
        {
            this->target2Id_1C = t->id_04;
            t->AddWorker_CC(this->actor_08, this->actionType_04, 0);
            return;
        }
        this->target2Id_1C = -1;
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x409BD0)
void RGE_Action::M_409BD0(O_409BD0* o)
{
    if (task_30 != 0 && o->list_f8 != 0)
    {
        E_409BD0** items = o->list_f8->items_04;
        int i;
        for (i = o->list_f8->count_08 - 1; i >= 0; i--)
        {
            if (items[i]->id_06 == task_30->id_06)
                break;
        }
        if (i < 0)
            return;
        E_409BD0* e = items[i];
        RGE_Static_Object* u = actor_08;
        int v = e->Match(((PTRINT)u->sprite_10));
        if (v)
            u->SetGraphic_52A380(v);
        V_44(o, (E_409BD0*)task_30, items[i]);
        ((Q_409BD0*)subActions_34)->V_1C(o, (E_409BD0*)task_30, items[i]);
        task_30 = (RGE_Task*)items[i];
        return;
    }
    V_44(o, 0, 0);
    ((Q_409BD0*)subActions_34)->V_1C(o, 0, 0);
}
#endif

MATCH_FUNC(0x409CB0)
void RGE_Action_Bird::Remap_409CB0(PTRINT a, int b, int c)
{
    (void)a; (void)b; (void)c;
}

MATCH_FUNC(0x409CC0)
void RGE_Action::StateName_409CC0(char* buf)
{
    switch (state_0c)
    {
    case 0: strcpy(buf, "None"); break;
    case 1: strcpy(buf, "Done"); break;
    case 2: strcpy(buf, "Wait"); break;
    case 3: strcpy(buf, "Search"); break;
    case 4: strcpy(buf, "Goto"); break;
    case 5: strcpy(buf, "Goto2"); break;
    case 6: strcpy(buf, "Work"); break;
    case 7: strcpy(buf, "Work2"); break;
    case 8: strcpy(buf, "Return"); break;
    case 9: strcpy(buf, "Turn"); break;
    case 10: strcpy(buf, "Delay"); break;
    case 11: strcpy(buf, "Move"); break;
    case 12: strcpy(buf, "Attack"); break;
    case 13: strcpy(buf, "Failed"); break;
    case 14: strcpy(buf, "Invalidated"); break;
    case 15: strcpy(buf, "MoveNoSearch"); break;
    default: strcpy(buf, "Unknown"); break;
    }
}

MATCH_FUNC(0x409DE0)
float RGE_Action::TargetX_409DE0()
{
    return this->targetX_20;
}

MATCH_FUNC(0x409DF0)
float RGE_Action::TargetY_409DF0()
{
    return this->targetY_24;
}

MATCH_FUNC(0x409E00)
float RGE_Action::TargetZ_409E00()
{
    return this->targetZ_28;
}

MATCH_FUNC(0x409E10)
void S40SetBulk::SetByte_409E10(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x3c) = v;
}

MATCH_FUNC(0x409E20)
RGE_Static_Object* RGE_Action::Target_409E20()
{
    if (this->targetId_18 >= 0)
        return this->actor_08->owner_0c->world_8c->GetObject_5EA420(this->targetId_18);
    return 0;
}

// 0x409E40 — slot +0x50: the +0x14 target looked up again by its id.
MATCH_FUNC(0x409E40)
RGE_Static_Object* RGE_Action::Target2_409E40()
{
    if (this->target2Id_1C >= 0)
        return this->actor_08->owner_0c->world_8c->GetObject_5EA420(this->target2Id_1C);
    return 0;
}
