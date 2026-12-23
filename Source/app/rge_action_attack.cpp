// rge_action_attack.cpp: TU001 of the original link order (0x401000-0x402990), medium confidence; name: inferred: core vt:0x61C524 RGE_Action_Attack.
// Classes: vt:0x61C524; attack unit action, type 9 (struct1 correction: was recorded as move-to; it read
// Assembled by Scripts/tu_move.py from Source/app/C_vt61C524.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61C524.cpp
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
class T_401000 : public BActApp {
public:
    MOVE_FIELDS
    T_401000(int fd, int a2);
};
class T_4012F0 : public BActApp {
public:
    MOVE_FIELDS
    T_4012F0(RGE_Action_Object* unit, float x, float y, float z, int a5, int a6, int a7,
             float a8, int a9, short a10, short a11);
};
#endif
#ifndef MATCHED_NATIVE
// 0x401170 — move-to action constructor (type 9): base 0x409600(unit, 1),
// target (a garrison's container when the actor's speed is positive and the
// target is a type-0x50 object with one), destination point, and the
// defaults the actor's master object supplies for zero arguments.
class B401170 {
public:
    B401170(RGE_Action_Object* unit, int a2);   // 0x409600
    ~B401170();
    virtual void V0();
};
class T_401170 : public B401170 {
public:
    short type_04;                // +0x04
    char pad_06[2];
    RGE_Action_Object* unit_08;             // +0x08
    char pad_0c[0x20 - 0x0c];
    float field_20;               // +0x20
    float field_24;               // +0x24
    float field_28;               // +0x28
    char pad_2c[0x40 - 0x2c];
    int move_graphic_40;                 // +0x40
    int attack_graphic_44;                 // +0x44
    int idle_graphic_48;                 // +0x48
    float range_4c;               // +0x4C
    float field_50;               // +0x50 (x87 in 0x402230)
    short field_54;               // +0x54
    short field_56;               // +0x56
    unsigned char field_58;       // +0x58
    unsigned char field_59;       // +0x59
    unsigned char field_5a;       // +0x5A
    char pad_5b;
    float field_5c;               // +0x5C
    float world_y_60;               // +0x60
    float world_z_64;               // +0x64

    T_401170(RGE_Action_Object* unit, RGE_Action_Object* target, int a3, int a4, int a5, float a6,
             float a7, short a8, short a9);
    void M_402960(RGE_Action_Object* t);
};
#endif

#ifndef MATCHED_NATIVE
// 0x4013F0 — vtable +0x14 save: base 0x4098D0, the saved fields, and the ids
// (+0x72) of the three master-object references (-1 when unset).
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
#include "app/C_vt61C62C.hpp"   // folded: Ta4098D0_4013F0
struct Id72_4013F0 { char pad[0x72]; short id_72; };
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

#ifndef MATCHED_NATIVE
// 0x402230 — attack range step (state 6). Returns 2 when an obstruction
// blocks the target and it is out of range, 0 after a state change (too
// close: 0x1FE; out of range: 0x1FD and re-approach with state 4, or give up
// with 0xD), else 1 with *out = 1 when the actor can start the attack
// (slot +0x2F0 accepts the target point) and slot +0x84 reports ready.
// A moving target is re-measured once it has moved more than 0.5 on an axis;
// a type-0x27 target also counts its two linked objects (slot +0x2E4).
// Matched 2026-12-17 (Scripts/guided_search.py, blk 16 -> 0): the out-of-range
// give-up `SetState(0xD)` jumps to the final `return 0` (label `ret0`) instead of
// returning itself; that one shared return lets the six 0xD exits cross-jump like
// the original (96 inline/goto combinations of the 0xD tails had not found it).
#include "sim/C_vt62C1E0.hpp"   // folded: T5CA230App, T5E48C0Game, T4A6570App, G402230
#endif

// 0x402890 — master-object upgrade: remap the +0x40/+0x44/+0x48 references
// from the old task entry to the new one, else from the actor's current
// master defaults (+0xC8/+0x11C/+0x18) to the new master's.
struct E_402890 {
    char pad_00[0x34];
    int f34, f38, f3c, f40;       // +0x34..+0x40
};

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

#ifndef MATCHED_NATIVE
// 0x401000 — move-to action load ctor: base 0x4095A0(fd, a2, 1), the saved
// fields, the three master-object references rebuilt from saved ids, and the
// +0x5C point when the data version is >= 9.02.
MATCH_FUNC(0x401000)
T_401000::T_401000(int fd, int a2) : BActApp(fd, a2, 1)
{
    short id;
    this->type_04 = 9;
    sub_4BE980(fd, &this->field_4c, 4);
    sub_4BE980(fd, &this->field_50, 4);
    sub_4BE980(fd, &this->field_54, 2);
    sub_4BE980(fd, &this->field_56, 2);
    sub_4BE980(fd, &this->field_58, 1);
    sub_4BE980(fd, &this->field_59, 1);
    sub_4BE980(fd, &this->field_5a, 1);
    sub_4BE980(fd, &id, 2);
    this->field_40 = this->unit_08->Get_529B60(id);
    sub_4BE980(fd, &id, 2);
    this->field_44 = this->unit_08->Get_529B60(id);
    sub_4BE980(fd, &id, 2);
    this->field_48 = this->unit_08->Get_529B60(id);
    if (g_save_version_6611fc >= 9.02f)
    {
        sub_4BE980(fd, &this->field_5c, 4);
        sub_4BE980(fd, &this->field_60, 4);
        sub_4BE980(fd, &this->field_64, 4);
    }
}
#endif

MATCH_FUNC(0x401150)
RGE_Action_Attack* RGE_Action_Attack::D_401150(int flags)
{
    Dtor_4013E0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x401170)
T_401170::T_401170(RGE_Action_Object* unit, RGE_Action_Object* target, int a3, int a4, int a5, float a6,
                   float a7, short a8, short a9)
    : B401170(unit, 1)
{
    this->type_04 = 9;
    if (((RGE_Master_Combat_Object*)this->unit_08->master_08)->blast_width_138 > 0.0f &&
        ((RGE_Master_Combat_Object*)target->master_08)->type_04 == 0x50 && ((TRIBE_Building_Object*)target)->host_1c4 != 0)
        target = ((TRIBE_Building_Object*)target)->host_1c4;
    M_402960(target);
    if (target != 0)
    {
        this->field_5c = target->world_x_38;
        this->world_y_60 = target->world_y_3c;
        this->world_z_64 = target->world_z_40;
    }
    else
    {
        this->field_5c = -1.0f;
        this->world_y_60 = -1.0f;
        this->world_z_64 = -1.0f;
    }
    this->field_20 = -1.0f;
    this->field_24 = -1.0f;
    this->field_28 = -1.0f;
    this->move_graphic_40 = a3;
    this->attack_graphic_44 = a4;
    this->idle_graphic_48 = a5;
    this->range_4c = a6;
    this->field_50 = a7;
    this->field_54 = a8;
    this->field_56 = a9;
    this->field_58 = 0;
    this->field_5a = 0;
    if (target != 0 && target->owner_0c == unit->owner_0c)
        this->field_59 = 1;
    else
        this->field_59 = 0;
    if (!a3)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        if (((int)m->run_graphic_CC))
            this->move_graphic_40 = ((int)m->run_graphic_CC);
        else
            this->move_graphic_40 = ((int)m->walk_graphic_C8);
    }
    if (!a4)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        this->attack_graphic_44 = ((int)m->attack_graphic_11c);
    }
    if (!a5)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        this->idle_graphic_48 = ((int)m->standing_graphic_18);
    }
    if (a6 == 0.0f)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        this->range_4c = m->max_range_134;
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x4012F0 — move-to action ctor to a point: no target, defaults from the
// actor's master object for zero arguments.
MATCH_FUNC(0x4012F0)
T_4012F0::T_4012F0(RGE_Action_Object* unit, float x, float y, float z, int a5, int a6, int a7,
                   float a8, int a9, short a10, short a11)
    : BActApp(unit, 1)
{
    this->type_04 = 9;
    this->field_5c = -1.0f;
    this->field_60 = -1.0f;
    this->field_64 = -1.0f;
    this->field_20 = x;
    this->field_24 = y;
    this->field_28 = z;
    this->field_40 = a5;
    this->field_44 = a6;
    this->field_48 = a7;
    this->field_4c = a8;
    this->field_50 = a9;
    this->field_54 = a10;
    this->field_56 = a11;
    this->field_58 = 0;
    this->field_59 = 0;
    this->field_5a = 2;
    if (!a5)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        if (((int)m->run_graphic_CC))
            this->field_40 = ((int)m->run_graphic_CC);
        else
            this->field_40 = ((int)m->walk_graphic_C8);
    }
    if (!a6)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        this->field_44 = ((int)m->attack_graphic_11c);
    }
    if (!a7)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        this->field_48 = ((int)m->standing_graphic_18);
    }
    if (a8 == 0.0f)
    {
        RGE_Master_Combat_Object* m = ((RGE_Master_Combat_Object*)this->unit_08->master_08);
        this->field_4c = m->max_range_134;
    }
}
#endif

MATCH_FUNC(0x4013E0)
void RGE_Action_Attack::Dtor_4013E0()
{
    *(void**)this = (void*)0x61C524;
    sub_409630();
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4013F0)
void RGE_Action_Attack::Save_4013F0(int fd)
{
    short id;
    Save_4098D0(fd);
    sub_4BEBD0(fd, &range_4c, 4);
    sub_4BEBD0(fd, &field_50, 4);
    sub_4BEBD0(fd, &field_54, 2);
    sub_4BEBD0(fd, &field_56, 2);
    sub_4BEBD0(fd, &field_58, 1);
    sub_4BEBD0(fd, &field_59, 1);
    sub_4BEBD0(fd, &field_5a, 1);
    if ((*(Id72_4013F0 **)&move_graphic_40)) id = (*(Id72_4013F0 **)&move_graphic_40)->id_72; else id = -1;
    sub_4BEBD0(fd, &id, 2);
    if ((*(Id72_4013F0 **)&attack_graphic_44)) id = (*(Id72_4013F0 **)&attack_graphic_44)->id_72; else id = -1;
    sub_4BEBD0(fd, &id, 2);
    if ((*(Id72_4013F0 **)&idle_graphic_48)) id = (*(Id72_4013F0 **)&idle_graphic_48)->id_72; else id = -1;
    sub_4BEBD0(fd, &id, 2);
    sub_4BEBD0(fd, &world_x_5c, 4);
    sub_4BEBD0(fd, &world_y_60, 4);
    sub_4BEBD0(fd, &world_z_64, 4);
}
#endif

// The final state choice is a nested `if (r == 0) { out == 1 ? 6 : 0xd; return; } 6`:
// its codegen order gives the original's eax/edx vtable loads.
MATCH_FUNC(0x401500)
void RGE_Action_Attack::M_401500(char a1)
{
    int out;
    if (((G61C524*)this->actor_08->AI_52BDA0()) == 0)
    {
        SetState_4015F0(0xd);
        return;
    }
    if (this->actor_08->inside_obj_20 != 0)
    {
        SetState_4015F0(0xd);
        return;
    }
    if (a1)
        ((TRIBE_Combat_Object*)this->actor_08)->field_164 = 0;
    out = -1;
    int r = M_402230(&out);
    if (r == 2)
        SetState_4015F0(0xd);
    if (this->actor_08->GetSpeed_48E2D0() != 0.0f)
    {
        if (((G61C524*)this->actor_08->AI_52BDA0())->V_C8(this->targetId_18))
        {
            SetState_4015F0(4);
            return;
        }
    }
    if (r == 0)
    {
        if (out == 1)
            SetState_4015F0(6);
        else
            SetState_4015F0(0xd);
        return;
    }
    SetState_4015F0(6);
}

MATCH_FUNC(0x4015E0)
int RGE_Action_Attack::M_4015E0()
{
    SetState_4015F0(1);
    return 1;
}

// State change: 2 resets the retry count; 4/5/11 (re)queue the sub-move
// (to the stored point for 5/11, else to the target, the +0x20 point or the
// +0x5C point), giving up with state 1 when there is nothing to move to;
// 6 runs the 0x402230 step; 7 and 1/13/14 restart the actor's 0x40 slot.
MATCH_FUNC(0x4015F0)
void RGE_Action_Attack::SetState_4015F0(unsigned char st)
{
#ifndef MATCHED_NATIVE
    subActions_34->Clear_4058C0();
    state_0c = st;
    switch (st)
    {
    case 2:
        field_5a = 0;
        return;
    case 4:
    case 5:
    case 11:
    {
        if (field_5a > 0)
            field_5a--;
        N4073F0* a;
        if (st == 5)
            a = new N4073F0(actor_08, world_x_5c, world_y_60, world_z_64, range_4c, move_graphic_40);
        else if (st == 11)
            a = new N4073F0(actor_08, world_x_5c, world_y_60, world_z_64, 0, move_graphic_40);
        else if (target_10 != 0)
            a = (N4073F0*)new N407460(actor_08, (int)target_10, range_4c, move_graphic_40);
        else if (targetX_20 != -1.0f)
            a = new N4073F0(actor_08, targetX_20, targetY_24, targetZ_28, range_4c, move_graphic_40);
        else if (world_x_5c != -1.0f)
            a = new N4073F0(actor_08, world_x_5c, world_y_60, world_z_64, range_4c, move_graphic_40);
        else
            a = 0;
        if (a == 0)
        {
            if (!field_3c)
                actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x258, 0, 0);
            SetState_4015F0(1);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        a->field_3d = field_3d;
        timer_2C = 0;
        return;
    }
    case 6:
    {
        if (target_10 == 0 && targetX_20 == -1.0f)
        {
            if (!field_3c)
                actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1fa, 0x258, 0, 0);
            SetState_4015F0(1);
            return;
        }
        if (field_5a > 0 && target_10 != 0)
            field_5a = 0;
        int out = -1;
        int r = M_402230(&out);
        if (r == 1)
        {
            ((TRIBE_Combat_Object*)actor_08)->ResetReload_435830();
            SetState_4015F0(7);
            return;
        }
        if (r == 2)
        {
            SetState_4015F0(0xd);
            return;
        }
        if (field_54 == -1)
            actor_08->SetGraphic_52A380(attack_graphic_44);
        else
            actor_08->SetGraphic_52A380(idle_graphic_48);
        return;
    }
    case 7:
        actor_08->SetGraphic_52A380(attack_graphic_44);
        field_58 = 1;
        return;
    case 1:
    case 13:
    case 14:
        actor_08->SetGraphic_52A380(idle_graphic_48);
        return;
    }
#endif
}

#ifndef MATCHED_NATIVE
// 0x401930 — attack action update (slot +0x28). Advances the +0x2C timer,
// drops stale targets, follows a moving target (re-queueing the approach),
// handles a lost target (re-search through the AI or give up: state 1/5),
// ends on an allied target (0x1FB), then runs the state machine: 4/5/11 poll
// the approach move, 6 runs the 0x402230 range step, 7 waits for the attack
// frame and fires through 0x402850, 2 waits for the reload, 13 reports.
// WIP: one round-robin pick off. Case 4 of the poll switch loads the vtable
// for SetState(0xE) into edx (original eax), so the dead-target path's
// SetState(1) (edx) cross-jumps into it instead of keeping its own call:
// 5 bytes short, all later code identical. Tried: switch on a local, every
// inner/outer case source order, a goto for the shared 0x1FB tail, permute.py.
// close2: ralog -l: outer switch index is a pref pick, Poll_10's vptr rr eax
// (cursor 1), so SetState(0xE) gets edx; orig needs cursor 0 there. Rule-1
// split of the outer case 4/5/11 bodies: 303 (copies are not merged back).
// pickwhatif 2026-12-17: only rr cursor -1 just before the SetState(0xE) vptr (pick 54) matches: one rr pick fewer after the Poll_10 vptr (pure count).
// WIP 2026-12-17 goto-join study (20 tries, build/study/goto_join_log.txt): best 5 (baseline), no drop. Case-4 target SetState(0xE) copies fix the pick (orig eax) but leave a visible branch/call (9-13); V_170 tail copy merges away yet duplicate SetState stays visible (9); dead-path copy 10; locals 36.
// 2026-12-23 wave 11 (5): form search (failure-exit copies, case orders, dead / lost tails): best 5.
WIP_FUNC(0x401930)
char RGE_Action_Attack::Update_401930()
{
    timer_2C += ACT->owner_0c->world_8c->rate_a8;
    if (target_10 && targetId_18 == -1)
        target_10 = 0;
    if (target2_14 && target2Id_1C == -1)
        target2_14 = 0;
    int id = ACT->field_78;
    O401930* obj = ACT->owner_0c->world_8c->Find_5EB0F0(id);
    if (targetId_18 != -1)
    {
        if (target_10 && ACT->owner_0c->world_8c->Get_5EA420(targetId_18) &&
            (!target_10 || TGT->state_48 < 3))
        {
            if (TGT->x_38 != world_x_5c || TGT->y_3c != world_y_60)
            {
                world_x_5c = TGT->x_38;
                world_y_60 = TGT->y_3c;
                world_z_64 = TGT->z_40;
                unsigned char r = TGT->V_FC(ACT->owner_0c);
                if (r != 0xf && (r != 0x80 || !TGT->master_08->fog_visibility_6d))
                {
                    if (state_0c == 4 || state_0c == 5)
                    {
                        if (ACT->owner_0c->id_9c == 0)
                            goto fail;
                        if (ACT->Get_52BDA0() && ACT->Get_52BDA0()->Order_412BD0() == -1)
                            goto fail;
                        if (state_0c != 5)
                        {
                            SetState_4015F0(5);
                            return 0;
                        }
                    }
                }
                else if (state_0c == 5 || state_0c == 11)
                {
                    SetState_4015F0(4);
                    return 0;
                }
            }
        }
        else
        {
            if (target_10 && !ACT->owner_0c->world_8c->Get_5EA420(targetId_18))
                SetTarget_402960(0);
            if (ACT->Get_52BDA0())
            {
                if (!target_10 || TGT->owner_0c->id_9c != 0 || ACT->master_08->cls_16 != 4)
                    ACT->Get_52BDA0()->ClearTarget_416D20();
            }
            SetTarget_402960(0);
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            if (!ACT->owner_0c->id_9c || ACT->owner_0c->Get_48F970() ||
                (ACT->Get_52BDA0() && ACT->Get_52BDA0()->Order_412BD0() == -1))
            {
                if (!field_3c)
                    ACT->V_170(ACT->id_04, ACT->id_04, 0x1fa, 0x258, 0, 0);
                SetState_4015F0(1);
                return 5;
            }
            if (!ACT->Get_52BDA0()->stance_169 && ACT->V_118() > 0.0f &&
                ACT->master_08->cls_16 != 4 && (!obj || !obj->field_f4))
            {
                SetState_4015F0(5);
                return 5;
            }
            if (!field_3c)
                ACT->V_170(ACT->id_04, ACT->id_04, 0x1fa, 0x258, 0, 0);
            SetState_4015F0(1);
            return 5;
        }
    }
    if (target2Id_1C != -1 && !ACT->owner_0c->world_8c->Get_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && ACT->owner_0c->id_9c)
    {
        if ((!field_59 && TGT->master_08->cls_16 == 0x3a) || TGT->master_08->cls_16 != 0x3a)
        {
            if (ACT->owner_0c->V_1C(TGT->owner_0c->id_9c))
            {
                SetState_4015F0(1);
                if (!field_3c)
                    ACT->V_170(ACT->id_04, ACT->id_04, 0x1fb, 0x258, targetId_18, 0);
                return 1;
            }
        }
    }
    if (target_10 && TGT->field_20)
    {
        if (ACT->owner_0c->id_9c && !ACT->owner_0c->Get_48F970() &&
            (!ACT->Get_52BDA0() || ACT->Get_52BDA0()->Order_412BD0() != -1))
        {
            SetTarget_402960(0);
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            if (ACT->Get_52BDA0())
                ACT->Get_52BDA0()->ClearTarget_416D20();
            SetState_4015F0(5);
            return 0;
        }
        SetState_4015F0(1);
        if (!field_3c)
            ACT->V_170(ACT->id_04, ACT->id_04, 0x1fb, 0x258, targetId_18, 0);
        return 4;
    }
    switch (state_0c)
    {
    case 4:
    case 5:
    case 11:
        switch (subActions_34->Status_10())
        {
        case 4:
            SetState_4015F0(0xe);
            if (!field_3c)
                ACT->V_170(ACT->id_04, ACT->id_04, 0x1fb, 0x258, targetId_18, 0);
            return 4;
        case 1:
        case 2:
            if (state_0c == 5 || state_0c == 11)
            {
                if (!target_10)
                {
                    if (!field_3c)
                        ACT->V_170(ACT->id_04, ACT->id_04, 0x1fa, 0x258, 0, 0);
                    SetState_4015F0(1);
                    return 1;
                }
                unsigned char r = TGT->V_FC(ACT->owner_0c);
                if (r == 0 || (r == 0x80 && !TGT->master_08->fog_visibility_6d))
                {
                    if (state_0c == 5 && ACT->owner_0c->id_9c && range_4c >= 1.0f &&
                        !ACT->owner_0c->Get_48F970())
                    {
                        SetState_4015F0(0xb);
                        return 0;
                    }
                    goto fail;
                }
            }
            SetState_4015F0(6);
            return 0;
        fail:
            SetTarget_402960(0);
        case 3:
            SetState_4015F0(0xd);
            if (!field_3c)
                ACT->V_170(ACT->id_04, ACT->id_04, 0x1f9, 0x258, 0, 0);
            return 3;
        case 0:
            if (target_10 && fabs(range_4c) > 1e-7f &&
                ACT->Dist_52B460(TGT) <= range_4c)
            {
                SetState_4015F0(6);
                return 0;
            }
            break;
        }
        break;
    case 6:
    {
        int out = -1;
        int r = M_402230(&out);
        if (r == 2)
        {
            SetState_4015F0(0xd);
            return 0;
        }
        if (r == 1)
        {
            ACT->ResetReload_435830();
            SetState_4015F0(7);
            return 0;
        }
        break;
    }
    case 7:
        if (!field_58 && ACT->V_84() == 1)
        {
            if (!target_10 && !field_5a)
            {
                SetState_4015F0(2);
                return 0;
            }
            ACT->ResetReload_435830();
            SetState_4015F0(6);
            if (state_0c == 0xd || state_0c == 4 || state_0c == 5)
                return 0;
            SetState_4015F0(7);
        }
        if (!field_58)
        {
            if (ACT->sprite_18->V_28(ACT->data_10) != 1 && (ACT->data_10->flags_70 & 1))
                return 0;
            if (!target_10 && !field_5a)
            {
                SetState_4015F0(2);
                return 0;
            }
            SetState_4015F0(6);
            return 0;
        }
        if (ACT->master_08->cls_16 == 0x33 && ACT->owner_0c->Get_48F970())
        {
            M_402850();
            return 1;
        }
        {
            U401930* u = ACT;
            short frame;
            if (u->master_08->projectile_144 == -1)
                frame = (short)(u->data_10->range_5e * 0.5f);
            else
                frame = field_56;
            if (frame && !u->sprite_18->V_24(u->data_10, frame))
                return 0;
            M_402850();
            return 0;
        }
    case 1:
        return 1;
    case 2:
        if (ACT->sprite_18->V_28(ACT->data_10) != 1)
            return 0;
        SetTarget_402960(0);
        if (!field_3c)
            ACT->V_170(ACT->id_04, ACT->id_04, 0x1fa, 0x258, 0, 0);
        SetState_4015F0(1);
        if (field_3c == 1)
            return 5;
        return 2;
    case 13:
        if (!field_3c)
            ACT->V_170(ACT->id_04, ACT->id_04, 0x1f9, 0x258, 0, 0);
        return 3;
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x402110)
int RGE_Action_Attack::Retarget_402110(RGE_Action_Object* t, int a2, int a3, int a4)
{
    if (t != 0)
    {
        if (((RGE_Master_Combat_Object*)actor_08->master_08)->blast_width_138 > 0.0f && t->master_08->type_04 == 0x50 && ((TRIBE_Building_Object*)t)->host_1c4)
            t = ((TRIBE_Building_Object*)t)->host_1c4;
        if (t == (RGE_Action_Object*)target_10)
        {
            if (state_0c == 4 || state_0c == 5 || state_0c == 11 || state_0c == 6 || state_0c == 7)
                return 1;
        }
        if (actor_08->GetSpeed_48E2D0() != 0.0f && ((G61C524*)actor_08->AI_52BDA0())->V_C8(t->id_04))
            goto set;
        {
        float d = actor_08->Dist_52B460(t);
        float r = range_4c;
        if (actor_08->GetMaxRange_128() <= 0.1f)
            r += 0.5f;
        if (d <= r)
            goto set;
        }
    }
    return 0;
set:
    field_5a = 0;
    SetTarget_402960(t);
    world_x_5c = t->world_x_38;
    world_y_60 = t->world_y_3c;
    world_z_64 = t->world_z_40;
    SetState_4015F0(4);
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x402230)
int RGE_Action_Attack::M_402230(int* out)
{
    float dist = 3.4028235e38f;
    float x, x2, range, dx, dy, dz, hx, hy, d;
    if (target_10)
        dist = ACT->Dist_52B460(TGT);
    if (ACT->V_128() <= 0.1f)
        dist -= 0.5f;
    int id = ACT->field_78;
    O401930* obj = ACT->owner_0c->world_8c->Find_5EB0F0(id);
    if (obj && obj->field_f4 == 1 && target_10 && !obj->M_46C770(ACT->id_04, TGT->id_04))
    {
        if (dist > range_4c || (dist < field_50 && field_50 > 0.1f))
            return 2;
    }
    if (!target_10)
    {
        x = targetX_20;
        if (x != -1.0f)
            dist = ACT->Dist_52B510(x, targetY_24, targetZ_28);
        else
        {
            x2 = world_x_5c;
            if (x2 == -1.0f)
                goto fail;
            dist = ACT->Dist_52B510(x2, world_y_60, world_z_64);
        }
        if (dist < field_50)
        {
            *out = 0;
            if (!field_3c)
                ACT->V_170(ACT->id_04, ACT->id_04, 0x1fe, -1, -1, -1);
            if (ACT->V_118() == 0.0f || !ACT->Get_52BDA0()->V_C8(targetId_18))
            {
                SetState_4015F0(0xd);
                return 0;
            }
            return 0;
        }
        range = range_4c;
        if (ACT->V_128() <= 0.1f)
            range += 0.5f;
        if (dist > range)
        {
            *out = 2;
            if (!field_3c)
                ACT->V_170(ACT->id_04, ACT->id_04, 0x1fd, 0, 0, 0);
            if (ACT->V_118() != 0.0f && ACT->Get_52BDA0()->V_C8(targetId_18))
            {
                SetState_4015F0(4);
                return 0;
            }
        fail2:
            SetState_4015F0(0xd);
            return 0;
        }
    }
    else
    {
        if (TGT->owner_0c->id_9c > 0)
        {
            unsigned char r = TGT->V_FC(ACT->owner_0c);
            if (r == 0 || (r == 0x80 && !TGT->master_08->fog_visibility_6d))
            {
                if (!ACT->Get_52BDA0()->stance_169 && ACT->V_118() > 0.0f &&
                    ACT->Get_52BDA0()->V_C8(targetId_18) == 1)
                {
                    SetState_4015F0(5);
                    return 0;
                }
                goto fail2;
            }
        }
        if (TGT->x_38 != targetX_20 || TGT->y_3c != targetY_24 || TGT->z_40 != targetZ_28)
        {
            dx = TGT->x_38 - targetX_20;
            dy = TGT->y_3c - targetY_24;
            dz = TGT->z_40 - targetZ_28;
            if (dx > 0.5f || dx < -0.5f || dy > 0.5f || dy < -0.5f || dz > 0.5f || dz < -0.5f)
            {
                dist = ACT->Dist_52B460(TGT);
                if (dist < field_50)
                {
                    *out = 0;
                    if (!field_3c)
                        ACT->V_170(ACT->id_04, ACT->id_04, 0x1fe, -1, -1, -1);
                    if (ACT->V_118() == 0.0f || !ACT->Get_52BDA0()->V_C8(targetId_18))
                    {
                        SetState_4015F0(0xd);
                        return 0;
                    }
                    return 0;
                }
                range = range_4c;
                if (ACT->V_128() <= 0.1f)
                    range += 0.5f;
                if (TGT->master_08->cls_16 == 0x27)
                {
                    for (int i = 0; i < 2; i++)
                    {
                        W401930* w = ((W401930*)g_game_6645c4->world_41C);
                        U401930* u = w->Get_5EA420(TGT->V_2E4(i));
                        if (u)
                        {
                            float du = ACT->Dist_52B460(u);
                            if (du < dist)
                                dist = du;
                        }
                    }
                }
                if (dist > range)
                {
                    *out = 2;
                    if (!field_3c)
                        ACT->V_170(ACT->id_04, ACT->id_04, 0x1fd, 0, 0, 0);
                    if (ACT->Get_52BDA0()->stance_169 == 1)
                    {
                        hx = TGT->x_38 - ACT->Get_52BDA0()->HomeX();
                        hy = TGT->y_3c - ACT->Get_52BDA0()->HomeY();
                        d = (float)sqrt(hx * hx + hy * hy);
                        if (d >= ACT->V_128() + 5.0f)
                        {
                        fail:
                            SetState_4015F0(0xd);
                            return 0;
                        }
                    }
                    if (ACT->V_118() != 0.0f && ACT->Get_52BDA0()->V_C8(targetId_18))
                    {
                        SetState_4015F0(4);
                        return 0;
                    }
                    SetState_4015F0(0xd);
                    goto ret0;
                }
                targetX_20 = TGT->x_38;
                targetY_24 = TGT->y_3c;
                targetZ_28 = TGT->z_40;
            }
        }
    }
    *out = 1;
    if (!ACT->V_2F0(TGT, targetX_20, targetY_24)) {
    ret0:
        return 0;
    }
    return ACT->V_84() != 0;
}
#endif

MATCH_FUNC(0x402850)
void RGE_Action_Attack::M_402850()
{
    if (this->target_10 != 0)
    {
        ((TRIBE_Combat_Object*)this->actor_08)->LaunchProjectile_338(this->target_10, this->actor_08);
        this->field_58 = 0;
        return;
    }
    ((TRIBE_Combat_Object*)this->actor_08)->Fire_334(this->targetX_20, this->targetY_24, this->targetZ_28, this->actor_08);
    this->field_58 = 0;
}

MATCH_FUNC(0x402890)
void RGE_Action_Attack::Remap_402890(RGE_Master_Combat_Object* m, E_402890* from, E_402890* to)
{
    if (move_graphic_40)
    {
        if (from && to && move_graphic_40 == from->f34)
            move_graphic_40 = to->f34;
        else if (move_graphic_40 == ((int)(RGE_Sprite*)((RGE_Master_Combat_Object*)actor_08->master_08)->walk_graphic_C8))
            move_graphic_40 = ((int)(RGE_Sprite*)m->walk_graphic_C8);
    }
    if (attack_graphic_44)
    {
        if (from && to && attack_graphic_44 == from->f38)
            attack_graphic_44 = to->f38;
        else if (from && to && attack_graphic_44 == from->f3c)
            attack_graphic_44 = to->f3c;
        else if (attack_graphic_44 == ((int)(RGE_Sprite*)((RGE_Master_Combat_Object*)actor_08->master_08)->attack_graphic_11c))
            attack_graphic_44 = ((int)(RGE_Sprite*)m->attack_graphic_11c);
    }
    if (idle_graphic_48)
    {
        if (from && to && idle_graphic_48 == from->f38)
            idle_graphic_48 = to->f38;
        else if (from && to && idle_graphic_48 == from->f3c)
            idle_graphic_48 = to->f3c;
        else if (idle_graphic_48 == ((int)(RGE_Sprite*)actor_08->master_08->standing_graphic_18))
            idle_graphic_48 = ((int)(RGE_Sprite*)m->standing_graphic_18);
    }
}

MATCH_FUNC(0x402960)
void RGE_Action_Attack::SetTarget_402960(RGE_Static_Object* a1)
{
    if (a1 != this->target_10)
    {
        int p = (int)this->actor_08;
        *(int*)((char*)p + 0x164) = 0;
    }
    this->SetTarget_409AD0(a1);
}
