// rge_action_gather.cpp: TU005 of the original link order (0x403CF0-0x405680), medium confidence; name: inferred: core vt:0x61C8E4 RGE_Action_Gather.
// Classes: vt:0x61C8E4
// Assembled by Scripts/tu_move.py from Source/app/C_vt61C62C.cpp, Source/sim/C_vt61C8E4.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt61C8E4.cpp
#include "ptrint.h"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "C_vt61C8E4.hpp"
#include "globals.hpp"
#include "crt/crt_callees.hpp"

// 0x403CF0 / 0x403DE0 — the type-5 action ctors (real C++ ctors over the
// BActApp view of the 0x409600 action base; formerly app/free_app.cpp).
void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_save_version_6611fc;
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
#include "app/BActApp.hpp"
#include "ui/C_cluster_51FB60.hpp"
#include "sim/C_vt62C1E0.hpp"
#include <math.h>
#include <stdlib.h>
#include "app/C_vt61C524.hpp"
#include "types/game/M401930.h"
#include "app/C_vt61CAB4.hpp"
#include "sim/rge_action_gather_tribe_action_trade_shared.hpp"   // P403DE0, U403DE0, I403FC0, N403FC0, P403FC0
struct O403DE0 {                  // target object
    char pad_00[PAD(8, 16)];
    struct { char pad_00[0x16]; short field_16; }* master_08;   // +0x08
    char pad_0c[PAD(0x38 - 0x0c, 72)];
    float field_38;               // +0x38
    float field_3c;               // +0x3C
    float field_40;               // +0x40
};
#include "sim/S589AF0.hpp"   // folded: D403DE0
// 0x61C8E4 action (type 5) fields after the action base.
#define T5_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U403DE0* unit_08;             /* +0x08 */ \
    char pad_0c[PAD(0x20 - 0x0c, 32)]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[PAD(0x30 - 0x2c, 4)]; \
    RGE_Task* field_30;            /* +0x30 */ \
    char pad_34[PAD(0x40 - 0x34, 20)]; \
    int field_40;                 /* +0x40 */ \
    unsigned char field_44;       /* +0x44 */ \
    unsigned char field_45;       /* +0x45 */ \
    char pad_46[2]; \
    float field_48;               /* +0x48 */ \
    int field_4c;                 /* +0x4C */ \
    unsigned char field_50;       /* +0x50 */ \
    unsigned char field_51;       /* +0x51 */
// 0x403CF0 — type-5 action load ctor; the +0x44..+0x51 state is saved from
// data version 9.01 on.
class T_403CF0 : public BActApp {
public:
    T5_FIELDS
    T_403CF0(int fd, PTRINT a2);
};
// 0x403DE0 — type-5 action ctor: data a2, target (its point and master
// +0x16 id); master id 0x31 with data starts in state 4 with the computed
// +0x48 rate.
class T_403DE0 : public BActApp {
public:
    T5_FIELDS
    T_403DE0(U403DE0* unit, RGE_Task* a2, O403DE0* target);
    void Hook_409AD0(O403DE0* t);
};

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x403EF0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C8E4f;

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// Type-5 (gather) action view used by its slots 0x403FC0 / 0x405440.
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
class RGE_Static_Object;
class P403FC0;
#include "sim/C_vt627094.hpp"   // folded: R403FC0, T4053A0Data
#include "engine-late/C_vt62D238.hpp"   // folded: W403FC0
#define U4_403FC0(n) virtual void w##n##_0(); virtual void w##n##_1(); virtual void w##n##_2(); virtual void w##n##_3();
#include "sim/rge_action_gather_tribe_action_trade_shared2.hpp"   // U403FC0
#undef U4_403FC0
#include "sim/S589AF0.hpp"   // folded: D403FC0 (task record)
// Movement object at [action+0x34]: slot +0x10 reports the move result.
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue

#include "globals.hpp"

// 0x404850 — type-5 (gather) action update (slot +0x28): drop dead targets,
// then run the state machine (3 search drop site, 4 approach, 6 start work,
// 7 gather, 8 return, 0xB/0xF/0xF2 move, 0xD done).
// WIP: case bodies match the original instruction for instruction; the diff
// is which `V_5C(k); return 0` copies cross-jumping merges, plus the round-
// robin register (eax/edx) of each copy's `mov r,[esi]`. Batch 46 (c2 tools):
// block layout is reverse postorder, so a goto label's source position never
// mattered; a goto-shared tail is laid out after its last pred, a per-site
// copy stays in place. Hence every tail is now a per-site copy (the original
// has in-place copies in the 0xB group that later cases cross-jump into) and
// idle/retry are written out per site: that puts idle after case 8 like the
// original and fixes the rotation through case 4 (each deleted copy still
// consumed its pick). Normalized diff 319 -> 269 lines. Still off: case 6 on
// (V_5C(7) eax vs edx, t-part 0xF2 merges into the !t copy), case 4's V_2EC /
// V_5C(4) copies stay separate (original: merged into case 8's), and the
// return-0 block sits after case 3's first V_170 (original: after case 7's
// final V_5C(8), which falls into it). Small extra: case 8 stores the resource
// type to [esp+0x10] in both arms of the -1 fallback (original once after).
// WIP: 190 instructions differ (was 238; permute: return->break in case 7 (switch ends with return 0), duplicated merged case 3/4/5 body for case 4; formatted case label line). Left: register/scheduling differences.
// logic-check 2026-12-16: imm 5, calls 83/87 = codegen: 5 is a jump-table byte (tables counted past ret); extra calls are per-site `V_5C(k); return` copies (v+0x5C 23/26, 0x48F970 4/5) the original cross-jumps
// W13: goto-shared L_f2 f2 tails from case0xb/case6/case8 -> 111; guided baseline no gain.

// 0x4053A0 / 0x4053F0 — the work-rate pickers called from the 0x4040D0
// slot (ecx = this): the target record's alternate value while the unit
// carries its resource, else the default (cf. TRIBE_Action_Off_Map_Trade 0x547EF0/0x547F20).
// Node at [this+0x30] used by the 0x4053A0/0x4053F0 guards.
#include "sim/S589AF0.hpp"   // folded: T4053A0Node (native: the include above is guest-only)
// Data at [this+0x08] used by the same guards.
#include "sim/C_vt627094.hpp"   // folded: R403FC0, T4053A0Data

// 0x4053F0 — same id/threshold guard, default value from the nested pointers.
class T4053F0Inner {
public:
    char pad_00[PAD(0x18, 40)];
    PTRINT field_18;                 // +0x18
};

#undef T5_FIELDS
#undef U4_403FC0

// ---- from Source/app/C_vt61C62C.cpp
#include "app/C_vt61C62C.hpp"

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
#include "app/C_vt61CAB4.hpp"

// Scalar deleting destructor wrappers.

#include "sim/C_cluster_403DC0.hpp"

MATCH_FUNC(0x403CF0)
T_403CF0::T_403CF0(int fd, PTRINT a2) : BActApp(fd, a2, 1)
{
    this->type_04 = 5;
    sub_4BE980(fd, &this->field_40, 4);
    if (g_save_version_6611fc >= 9.01f)
    {
        sub_4BE980(fd, &this->field_44, 1);
        sub_4BE980(fd, &this->field_45, 1);
        sub_4BE980(fd, &this->field_48, 4);
        sub_4BE980(fd, &this->field_4c, 4);
        sub_4BE980(fd, &this->field_50, 1);
        sub_4BE980(fd, &this->field_51, 1);
    }
}

MATCH_FUNC(0x403DC0)
RGE_Action_Bird* RGE_Action_Bird::D_403DC0(int flags)
{
    ((C_cluster_403DC0*)this)->M_540780();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x403DE0)
T_403DE0::T_403DE0(U403DE0* unit, RGE_Task* a2, O403DE0* target)
    : BActApp(unit, 1), field_40(-1)
{
    this->type_04 = 5;
    this->field_30 = a2;
    Hook_409AD0(target);
    if (target != 0)
    {
        this->field_20 = target->field_38;
        this->field_24 = target->field_3c;
        this->field_28 = target->field_40;
        this->field_40 = target->master_08->field_16;
    }
    this->field_44 = 1;
    this->field_45 = 0;
    this->field_48 = 0;
    this->field_4c = 0;
    this->field_50 = 0;
    this->field_51 = 0;
    if (this->field_30 != 0 && this->field_40 == 0x31)
    {
        float f = 1.0f;
        this->field_44 = 4;
        this->field_45 = 0;
        if (this->field_30->resMult_16 != -1)
            f = this->unit_08->owner_0c->field_a8[this->field_30->resMult_16];
        this->field_48 = (this->unit_08->master_08->f_84 * f) /
                         (this->unit_08->master_08->rate_104 * this->field_30->workValue1_1c) * 0.25f;
        this->field_4c = 0;
    }
}

MATCH_FUNC(0x403EF0)
RGE_Action_Gather* RGE_Action_Gather::Init_403EF0(PTRINT a1, RGE_Task* a2, float a3, float a4, float a5)
{
    Init_409600(a1, 1);
    this->task_30 = (a2);
    *(void**)this = &g_vt_61C8E4f;
    this->actionType_04 = 5;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->field_45 = 0;
    this->field_48 = 0;
    this->field_4c = 0;
    this->field_50 = 0;
    this->field_51 = 0;
    this->targetZ_28 = a5;
    this->field_40 = -1;
    this->field_44 = 1;
    return this;
}

// 0x403F50 — clear six sub-fields then the +0x51 byte.
MATCH_FUNC(0x403F50)
void RGE_Action_Gather::Clear_403F50(void* a1)
{
    Save_4098D0((PTRINT)a1);
    sub_4BEBD0((PTRINT)a1, &this->field_40, 4);
    sub_4BEBD0((PTRINT)a1, &this->field_44, 1);
    sub_4BEBD0((PTRINT)a1, &this->field_45, 1);
    sub_4BEBD0((PTRINT)a1, &this->field_48, 4);
    sub_4BEBD0((PTRINT)a1, &this->field_4c, 4);
    sub_4BEBD0((PTRINT)a1, &this->field_50, 1);
    sub_4BEBD0((PTRINT)a1, &this->field_51, 1);
}

// 0x403FC0 — (re)start: match the unit's carried type to the data, then
// return the load to the target's drop site or go idle/search.
MATCH_FUNC(0x403FC0)
void RGE_Action_Gather::Restart_403FC0(char a1)
{
    if (actor_08->attribute_type_held_4c != task_30->resIn_14)
        ((RGE_Static_Object*)actor_08)->SetHeldAttribute_52B330(task_30->resIn_14, 0);
    if (field_40 == 0x31 && target_10 && target_10->worker_num_4f > 1) {
        SetTarget_402960(0);
        SetState_4015F0(1);
        return;
    }
    if (a1) {
        RGE_Static_Object* t = ((RGE_Static_Object*)target_10);
        if (t) {
            RGE_Static_Object* t2 = t;
            if (((RGE_Master_Action_Object*)t->master_08)->type_04 == 0x50 && ((TRIBE_Building_Object*)t)->host_1c4)
                t2 = ((TRIBE_Building_Object*)t)->host_1c4;
            RGE_Static_Object* u = ((RGE_Static_Object*)actor_08);
            if (((P403FC0*)t->owner_0c) == ((P403FC0*)u->owner_0c) &&
                (((RGE_Master_Action_Object*)t2->master_08)->id_10 == ((RGE_Master_Action_Object*)u->master_08)->drop_site_108 ||
                 ((RGE_Master_Action_Object*)t2->master_08)->id_10 == ((RGE_Master_Action_Object*)u->master_08)->drop_site2_10A) &&
                u->attribute_amount_held_44 > 0.0f) {
                SetTarget2_409B50((RGE_Action_Object*)(t));
                SetTarget_402960(0);
                targetX_20 = -1.0f;
                targetY_24 = -1.0f;
                targetZ_28 = -1.0f;
                SetState_4015F0(8);
            } else
                SetState_4015F0(4);
        } else
            SetState_4015F0(3);
    } else
        SetState_4015F0(3);
}

// 0x4040D0 — type-5 (gather) action state change (slot +0x5C): 3 searches
// a drop site, 2 stops, 0xB/0xF/0xF2 move to the point, 4 moves next to
// the target (a random spot around a non-unit target), 6 adopts the
// target's owner, 7 starts work (sound), 8 returns the load, 1/0xD/0xE idle.
MATCH_FUNC(0x4040D0)
void RGE_Action_Gather::SetState_4040D0(unsigned char st)
{
    subActions_34->Clear_4058C0();
    state_0c = st;
    switch (st) {
    case 3: {
        RGE_Static_Object* u = ((RGE_Static_Object*)actor_08);
        if (target2_14) {
            u->Notify_407BF0(u->id_04, u->id_04, 0x202, 0x261, field_40, target2_14->id_04);
            timer_2C = -10.0f;
        } else {
            RGE_Master_Action_Object* m = ((RGE_Master_Action_Object*)u->master_08);
            short id = m->drop_site_108;
            if (id == -1) {
                u->Notify_407BF0(u->id_04, u->id_04, 0x202, 0x261, field_40, -1);
                timer_2C = -10.0f;
            } else {
                RGE_Static_Object* r = ((P403FC0*)u->owner_0c)->field_78->NearestReachable_49A6F0(
                    id, m->drop_site2_10A, u->world_x_38, u->world_y_3c, 1, 2, u);
                u = ((RGE_Static_Object*)actor_08);
                if (r) {
                    u->Notify_407BF0(u->id_04, u->id_04, 0x202, 0x261, field_40, r->id_04);
                    timer_2C = -10.0f;
                } else {
                    u->Notify_407BF0(u->id_04, u->id_04, 0x202, 0x261, field_40, 0);
                    timer_2C = -10.0f;
                }
            }
        }
        ((RGE_Static_Object*)actor_08)->SetGraphic_52A380(M_4053F0());
        return;
    }
    case 2:
        timer_2C = 0;
        ((RGE_Static_Object*)actor_08)->SetGraphic_52A380(M_4053F0());
        SetTarget_402960(0);
        SetTarget2_409B50(0);
        targetX_20 = -1.0f;
        targetY_24 = -1.0f;
        targetZ_28 = -1.0f;
        return;
    case 0xb: case 0xf: case 0xf2: {
        timer_2C = 0;
        N4073F0* a = new N4073F0(actor_08, targetX_20, targetY_24, targetZ_28,
                                 task_30->workRange_24, M_4053A0());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        return;
    }
    case 4: {
        timer_2C = 0;
        RGE_Static_Object* t = ((RGE_Static_Object*)target_10);
        if (!t) {
            SetState_4015F0(0xd);
            return;
        }
        targetX_20 = t->world_x_38;
        targetY_24 = t->world_y_3c;
        targetZ_28 = t->world_z_40;
        N4073F0* a;
        if (field_44 == 1 || g_game_6645c4->field_9DC) {
            a = (N4073F0*)new N407460(actor_08, (PTRINT)target_10, task_30->workRange_24, M_4053A0());
        } else {
            RGE_Master_Action_Object* m = ((RGE_Master_Action_Object*)t->master_08);
            int x0 = (int)(targetX_20 - m->radius_x_34);
            int y0 = (int)(targetY_24 - m->radius_y_38);
            int w = (int)(m->radius_x_34 + m->radius_x_34);
            int h = (int)(m->radius_y_38 + m->radius_y_38);
            int x = field_50;
            int y = field_51;
            for (int i = 0; i < 10; i++) {
                if (x != field_50 || y != field_51)
                    break;
                x = rand() % w + x0;
                y = rand() % h + y0;
            }
            field_50 = (unsigned char)x;
            field_51 = (unsigned char)y;
            a = new N4073F0(actor_08, (float)x, (float)y, targetZ_28,
                            task_30->workRange_24, M_4053A0());
        }
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        subActions_34->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 6: {
        RGE_Static_Object* t = ((RGE_Static_Object*)target_10);
        if (t && ((RGE_Master_Action_Object*)t->master_08)->cls_16 == 0x31 && ((P403FC0*)t->owner_0c) != ((P403FC0*)((RGE_Static_Object*)actor_08)->owner_0c))
            t->ChangeOwner_408960((RGE_Player*)(((P403FC0*)((RGE_Static_Object*)actor_08)->owner_0c)));
        timer_2C = 0;
        ((RGE_Static_Object*)actor_08)->SetGraphic_52A380(M_4053A0());
        return;
    }
    case 7:
        timer_2C = 0;
        {
            short id = task_30->resIn_14;
            if (actor_08->attribute_type_held_4c != id)
                ((RGE_Static_Object*)actor_08)->SetHeldAttribute_52B330(id, 0);
        }
        ((RGE_Static_Object*)actor_08)->SetGraphic_52A380(((PTRINT)task_30->procGfx_38));
        if (task_30->gatherSnd_44)
            task_30->gatherSnd_44->Play_51FF10(1, 0, 0, -1, -1);
        return;
    case 8:
        field_45 = 0;
        if (actor_08->attribute_amount_held_44 > g_flt_0_61c584) {
            if (!target2_14) {
                if (((RGE_Master_Action_Object*)((RGE_Static_Object*)actor_08)->master_08)->drop_site_108 != -1) {
                    if (((RGE_Static_Object*)actor_08)->IsOther_407BE0() == 1) {
                        RGE_Static_Object* u = ((RGE_Static_Object*)actor_08);
                        RGE_Master_Action_Object* m = ((RGE_Master_Action_Object*)u->master_08);
                        SetTarget2_409B50((RGE_Action_Object*)((RGE_Static_Object*)((P403FC0*)u->owner_0c)->field_78->NearestReachable_49A6F0(
                            m->drop_site_108, m->drop_site2_10A, u->world_x_38, u->world_y_3c, 1, 2, u)));
                    }
                    if (!target2_14) {
                        RGE_Static_Object* u = ((RGE_Static_Object*)actor_08);
                        RGE_Master_Action_Object* m = ((RGE_Master_Action_Object*)u->master_08);
                        SetTarget2_409B50((RGE_Action_Object*)((RGE_Static_Object*)((P403FC0*)u->owner_0c)->field_78->NearestReachable_49A6F0(
                            m->drop_site_108, m->drop_site2_10A, u->world_x_38, u->world_y_3c, 1, 2, 0)));
                    }
                } else
                    SetTarget2_409B50(0);
            }
            if (target2_14) {
                N4073F0* a = (N4073F0*)new N407460(actor_08, (PTRINT)target2_14, task_30->workRange_24, M_4053A0());
                if (!a) {
                    SetState_4015F0(0xd);
                    return;
                }
                subActions_34->Prepend_405F00(a);
                a->SetByte_409E10(1);
                return;
            }
            ((RGE_Static_Object*)actor_08)->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x203, 0x261, 0, 0);
            SetState_4015F0(0xd);
            return;
        }
        if (target_10 && target_10->attribute_amount_held_44 <= g_flt_0_61c584 &&
            !((RGE_Static_Object*)actor_08)->M_407BC0(target_10->master_08->id_10))
            SetTarget_402960(0);
        SetState_4015F0(3);
        return;
    case 1: case 0xd: case 0xe:
        timer_2C = 0;
        ((RGE_Static_Object*)actor_08)->SetGraphic_52A380(M_4053F0());
        return;
    }
}

MATCH_FUNC(0x404850)
char RGE_Action_Gather::Update_404850()
{
    RGE_Static_Object* u;
    RGE_Static_Object* t;
    short id;
    if (targetId_18 != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(targetId_18))
        SetTarget_402960(0);
    if (target2Id_1C != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(target2Id_1C))
        SetTarget2_409B50(0);
    if (target_10 && ((RGE_Static_Object*)target_10)->object_state_48 >= 7)
        SetTarget_402960(0);
    if (target2_14 && ((RGE_Static_Object*)target2_14)->object_state_48 >= 7)
        SetTarget2_409B50(0);
    switch (state_0c) {
    case 3:
        if (timer_2C < 0.0) {
            u = ((RGE_Static_Object*)actor_08);
            timer_2C += ((P403FC0*)u->owner_0c)->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = -10.0f;
                if (target2_14) {
                    u->Notify_407BF0(u->id_04, u->id_04, 0x202, 0x261, field_40, target2_14->id_04);
                    return 0;
                }
                RGE_Master_Action_Object* m = ((RGE_Master_Action_Object*)u->master_08);
                id = m->drop_site_108;
                if (id == -1) {
                    u->Notify_407BF0(u->id_04, u->id_04, 0x202, 0x261, field_40, -1);
                    return 0;
                }
                RGE_Static_Object* r = ((P403FC0*)u->owner_0c)->field_78->NearestReachable_49A6F0(
                    id, m->drop_site2_10A, u->world_x_38, u->world_y_3c, 1, 2, u);
                u = ((RGE_Static_Object*)actor_08);
                if (r) {
                    u->Notify_407BF0(u->id_04, u->id_04, 0x202, 0x261, field_40, r->id_04);
                    return 0;
                }
                u->Notify_407BF0(u->id_04, u->id_04, 0x202, 0x261, field_40, 0);
                break;
            }
        }
        break;
    case 0xb: case 0xf: case 0xf2:
        switch (subActions_34->Status_10()) {
        case 4:
            SetTarget_402960(0);
            if (state_0c == 0xb) {
                SetState_4015F0(0xb);
                return 0;
            }
            if (state_0c == 0xf) {
                SetState_4015F0(0xf);
                return 0;
            }
            SetState_4015F0(0xf2);
            break;
        case 3:
            if (state_0c == 0xf2)
                g_game_6645c4->Notify_40(0x7f, actor_08->owner_0c->player_id, actor_08->id_04, 0, 0);
            if (actor_08->owner_0c->Get_48F970() == 1) {
                SetState_4015F0(0xd);
                return 0;
            }
            if (state_0c == 0xb) {
                SetState_4015F0(3);
                return 0;
            }
            SetState_4015F0(2);
            return 0;
        case 1: case 2: case 5:
            if (state_0c == 0xf2)
                g_game_6645c4->Notify_40(0x7f, actor_08->owner_0c->player_id, actor_08->id_04, 0, 0);
            if (state_0c == 0xb) {
                SetState_4015F0(3);
                return 0;
            }
            if (actor_08->owner_0c->Get_48F970() == 1) {
                SetState_4015F0(1);
                return 0;
            }
            SetState_4015F0(2);
            return 0;
        }
        return 0;
    case 4:
        if (timer_2C < 0.0) {
            timer_2C += actor_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0f) {
                timer_2C = 0;
                if (field_44 <= 1) {
                    SetState_4015F0(0xb);
                    return 0;
                }
                SetState_4015F0(4);
                return 0;
            }
            return 0;
        }
        switch (subActions_34->Status_10()) {
        case 4: case 5:
            SetTarget_402960(0);
            SetState_4015F0(0xb);
            return 0;
        case 3:
            if (actor_08->owner_0c->Get_48F970() == 1) {
                SetState_4015F0(0xd);
                return 0;
            }
            timer_2C = -3.0f;
            ((RGE_Action_Object*)actor_08)->Set_48CBB0();
            return 0;
        case 1: case 2:
            SetState_4015F0(6);
            return 0;
        }
        return 0;
    case 6:
        t = ((RGE_Static_Object*)target_10);
        u = ((RGE_Static_Object*)actor_08);
        if (!t) {
            if (u->attribute_amount_held_44 > 0.0f) {
                SetState_4015F0(8);
                return 0;
            }
            id = ((RGE_Master_Action_Object*)u->master_08)->id_10;
            if (id == 0x103 || id == 0xd6) {
                SetState_4015F0(0xf2);
                return 0;
            }
            if (id == 0xd && field_40 == 0x31) {
                SetState_4015F0(0xf2);
                return 0;
            }
            SetState_4015F0(3);
            return 0;
        }
        if (!((RGE_Action_Object*)u)->Turn_48CC70((RGE_Action_Object*)(t), 0, 0))
            return 0;
        t = ((RGE_Static_Object*)target_10);
        if (t->attribute_amount_held_44 > 0.0f || ((RGE_Static_Object*)actor_08)->M_407BC0(((RGE_Master_Action_Object*)t->master_08)->id_10)) {
            SetState_4015F0(7);
            field_4c = 0;
            return 0;
        }
        SetTarget_402960(0);
        id = actor_08->master_08->id_10;
        if (id == 0x103 || id == 0xd6) {
            SetState_4015F0(0xf2);
            return 0;
        }
        if (id == 0xd && field_40 == 0x31) {
            SetState_4015F0(0xf2);
            return 0;
        }
        SetState_4015F0(3);
        return 0;
    case 7: {
        float amount, scale, cap, gain, total, diff;
        if (field_44 > 1 && field_44 > field_45 + 1 && g_game_6645c4->field_9DC == 0) {
            field_4c += actor_08->owner_0c->world_8c->delta_sec_a8;
            if (!(field_4c < field_48)) {
                field_45++;
                SetState_4015F0(4);
                return 0;
            }
        }
        t = ((RGE_Static_Object*)target_10);
        if (!t) {
            if (actor_08->attribute_amount_held_44 > 0.0f)
                SetState_4015F0(8);
            else
                SetState_4015F0(3);
            return 0;
        }
        if (g_game_6645c4->field_9DC)
            amount = t->attribute_amount_held_44;
        else
            amount = actor_08->owner_0c->world_8c->delta_sec_a8 * ((RGE_Master_Action_Object*)((RGE_Static_Object*)actor_08)->master_08)->work_rate_104 *
                     task_30->workValue1_1c;
        if (amount > t->attribute_amount_held_44)
            amount = t->attribute_amount_held_44;
        if (task_30->resMult_16 != -1)
            scale = actor_08->owner_0c->attrs[task_30->resMult_16];
        else
            scale = 1.0f;
        cap = actor_08->master_08->resource_capacity_84 * scale;
        gain = scale * amount;
        total = gain + actor_08->attribute_amount_held_44;
        if (total > cap) {
            float over = total - cap;
            gain = gain - over;
            amount = amount - over / scale;
        }
        t->SetAttr_52B350(-amount, 1, 0);
        t = ((RGE_Static_Object*)target_10);
        if (t->attribute_amount_held_44 < 0.1f) {
            gain = gain + t->attribute_amount_held_44 + 0.01f;
            t->SetAttr_52B350(0, 0, 0);
        }
        ((RGE_Static_Object*)actor_08)->SetAttr_52B350(gain, 1, 0);
        u = ((RGE_Static_Object*)actor_08);
        diff = (float)fabs(u->attribute_amount_held_44 - cap);
        if (u->attribute_amount_held_44 < cap && diff < 0.1f) {
            t = ((RGE_Static_Object*)target_10);
            if (!(t->attribute_amount_held_44 < diff)) {
                t->SetAttr_52B350(-diff, 1, 0);
                ((RGE_Static_Object*)actor_08)->SetAttr_52B350(diff, 1, 0);
            }
        }
        if (!(diff < 0.1f)) {
            t = ((RGE_Static_Object*)target_10);
            if (t->attribute_amount_held_44 > 0.0f || ((RGE_Static_Object*)actor_08)->M_407BC0(((RGE_Master_Action_Object*)t->master_08)->id_10))
                return 0;
        }
        SetState_4015F0(8);
        break;
    }
    case 8:
        if (timer_2C < 0.0) {
            timer_2C += actor_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = 0;
                SetState_4015F0(8);
            }
            break;
        }
        switch (subActions_34->Status_10()) {
        case 3: case 4: case 5:
            timer_2C = -3.0f;
            ((RGE_Action_Object*)actor_08)->Set_48CBB0();
            return 0;
        case 1: case 2:
            if (target2_14) {
                if (((RGE_Static_Object*)actor_08)->Dist_52B460(((RGE_Static_Object*)target2_14)) > 1.0) {
                    timer_2C = -3.0f;
                    ((RGE_Action_Object*)actor_08)->Set_48CBB0();
                    return 0;
                }
                if (task_30->depositSnd_48)
                    task_30->depositSnd_48->Play_51FF10(1, 0, 0, -1, -1);
                id = task_30->resOut_18 == -1 ? actor_08->attribute_type_held_4c : task_30->resOut_18;
                ((P403FC0*)((RGE_Static_Object*)actor_08)->owner_0c)->V_78(id, actor_08->attribute_amount_held_44, 1);
                u = ((RGE_Static_Object*)actor_08);
                ((P403FC0*)u->owner_0c)->V_58(u->id_04, id, (int)u->attribute_amount_held_44);
                ((RGE_Static_Object*)actor_08)->SetHeldAttribute_52B330(-1, 0);
                if (target_10) {
                    SetTarget2_409B50(0);
                    SetState_4015F0(4);
                    return 0;
                }
                if (((RGE_Static_Object*)actor_08)->GetAI_52BDA0()) {
                    int r;
                    if (((I403FC0*)((RGE_Static_Object*)actor_08)->GetAI_52BDA0())->GetA_412C10() != -1)
                        r = ((I403FC0*)((RGE_Static_Object*)actor_08)->GetAI_52BDA0())->Pick_BC(((I403FC0*)((RGE_Static_Object*)actor_08)->GetAI_52BDA0())->GetA_412C10());
                    else if (((I403FC0*)((RGE_Static_Object*)actor_08)->GetAI_52BDA0())->GetB_412C20() != -1)
                        r = ((I403FC0*)((RGE_Static_Object*)actor_08)->GetAI_52BDA0())->Pick_BC(((I403FC0*)((RGE_Static_Object*)actor_08)->GetAI_52BDA0())->GetB_412C20());
                    else
                        r = ((I403FC0*)((RGE_Static_Object*)actor_08)->GetAI_52BDA0())->Pick_BC(field_40);
                    if (r != -1) {
                        int found;
                        if (target2_14)
                            found = ((I403FC0*)((RGE_Static_Object*)actor_08)->GetAI_52BDA0())->Find_40(r, target2_14->id_04, -1, 0);
                        else
                            found = ((I403FC0*)((RGE_Static_Object*)actor_08)->GetAI_52BDA0())->Find_40(r, -1, -1, 0);
                        if (found != -1) {
                            RGE_Static_Object* o = ((RGE_Static_Object*)actor_08->owner_0c->world_8c->GetObject_5EA420(found));
                            if (!o)
                                return 0;
                            Work_34((RGE_Static_Object*)(o), o->world_x_38, o->world_y_3c, o->world_z_40);
                            return 0;
                        }
                    }
                }
                if (*(int*)&targetX_20 != (int)0xbf800000 && *(int*)&targetY_24 != (int)0xbf800000) {
                    id = actor_08->master_08->id_10;
                    if (id == 0x103 || id == 0xd6) {
                        SetState_4015F0(0xf2);
                        break;
                    }
                    if (id == 0xd && field_40 == 0x31) {
                        SetState_4015F0(0xf2);
                        return 0;
                    }
                    SetState_4015F0(0xb);
                    return 0;
                }
                if (actor_08->owner_0c->Get_48F970() == 1) {
                    SetState_4015F0(1);
                    return 0;
                }
                SetState_4015F0(2);
                return 0;
            }
            SetState_4015F0(8);
            return 0;
        }
        return 0;
    case 1:
        return 1;
    case 0xd:
        ((RGE_Static_Object*)actor_08)->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x261, 0, 0);
        if (actor_08->owner_0c->Get_48F970() == 1) {
            SetState_4015F0(1);
            return 3;
        }
        SetState_4015F0(2);
        return 3;
    }
    return 0;
}

// 0x4053A0 — guard on the +0x30 node id, then float threshold lookup.
MATCH_FUNC(0x4053A0)
PTRINT RGE_Action_Gather::M_4053A0()
{
    RGE_Task* node = this->task_30;
    unsigned short id = node->resIn_14;
    if (id != 0xffff)
    {
        RGE_Static_Object* data = this->actor_08;
        if (data->attribute_type_u_4c == id)
        {
            int value = (int)data->attribute_amount_held_44;
            if (value > g_flt_0_61c584)
            {
                if (((PTRINT)node->carryGfx_40) != 0)
                    return ((PTRINT)node->carryGfx_40);
            }
        }
    }
    return ((PTRINT)node->moveGfx_34);
}

MATCH_FUNC(0x4053F0)
PTRINT RGE_Action_Gather::M_4053F0()
{
    RGE_Task* node = this->task_30;
    unsigned short id = node->resIn_14;
    if (id != 0xffff)
    {
        void* data = this->actor_08;
        if (id == *(unsigned short*)((char*)data + OFF(RGE_Static_Object, 0x4c, 116)))
        {
            int value = (int)*(float*)((char*)data + OFF(RGE_Static_Object, 0x44, 108));
            if (value > g_flt_0_61c584)
            {
                if (((PTRINT)node->carryGfx_40) != 0)
                    return ((PTRINT)node->carryGfx_40);
            }
        }
    }
    return ((T4053F0Inner*)((PTRINT)this->actor_08->master_08))->field_18;
}

// 0x405440 — new target: a drop site of the carried type takes the load
// (state 8), anything else moves to the point (state 0xF).
MATCH_FUNC(0x405440)
int RGE_Action_Gather::SetTarget_405440(RGE_Static_Object* t, float x, float y, float z)
{
    RGE_Static_Object* t2 = t;
    if (t) {
        if (((RGE_Master_Action_Object*)t->master_08)->type_04 == 0x50 && ((TRIBE_Building_Object*)t)->host_1c4)
            t2 = ((TRIBE_Building_Object*)t)->host_1c4;
        RGE_Static_Object* u = ((RGE_Static_Object*)actor_08);
        if (((P403FC0*)t->owner_0c) == ((P403FC0*)u->owner_0c) &&
            (((RGE_Master_Action_Object*)t2->master_08)->id_10 == ((RGE_Master_Action_Object*)u->master_08)->drop_site_108 ||
             ((RGE_Master_Action_Object*)t2->master_08)->id_10 == ((RGE_Master_Action_Object*)u->master_08)->drop_site2_10A) &&
            u->attribute_amount_held_44 > 0.0f) {
            if (t == ((RGE_Static_Object*)target2_14) && state_0c == 8)
                return 1;
            SetTarget_402960(0);
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            SetTarget2_409B50((RGE_Action_Object*)(t));
            SetState_4015F0(8);
            return 1;
        }
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xf);
    return 1;
}

// 0x405510 — new work target: keep a running gather, refuse an occupied
// 0x31 source, take a drop site (state 8), else approach it (state 4).
MATCH_FUNC(0x405510)
int RGE_Action_Gather::SetWorkTarget_405510(RGE_Static_Object* t, float x, float y, float z)
{
    if (t) {
        if (t == ((RGE_Static_Object*)target_10)) {
            unsigned char st = state_0c;
            if (st == 4 || st == 6 || st == 7 || st == 0xb || st == 0xf)
                return 1;
        }
        if (t != ((RGE_Static_Object*)target_10) && ((RGE_Master_Action_Object*)t->master_08)->id_10 == 0x31 && t->worker_num_4f > 0) {
            SetTarget_402960(0);
            SetState_4015F0(1);
            return 1;
        }
        RGE_Static_Object* t2 = t;
        if (((RGE_Master_Action_Object*)t->master_08)->type_04 == 0x50 && ((TRIBE_Building_Object*)t)->host_1c4)
            t2 = ((TRIBE_Building_Object*)t)->host_1c4;
        RGE_Static_Object* u = ((RGE_Static_Object*)actor_08);
        if (((P403FC0*)t->owner_0c) == ((P403FC0*)u->owner_0c) &&
            (((RGE_Master_Action_Object*)t2->master_08)->id_10 == ((RGE_Master_Action_Object*)u->master_08)->drop_site_108 ||
             ((RGE_Master_Action_Object*)t2->master_08)->id_10 == ((RGE_Master_Action_Object*)u->master_08)->drop_site2_10A) &&
            u->attribute_amount_held_44 > 0.0f) {
            timer_2C = 0;
            SetTarget_402960(0);
            targetX_20 = -1.0f;
            targetY_24 = -1.0f;
            targetZ_28 = -1.0f;
            SetTarget2_409B50((RGE_Action_Object*)(t));
            SetState_4015F0(8);
            return 1;
        }
        SetTarget_402960((RGE_Static_Object*)(t));
        targetX_20 = t->world_x_38;
        targetY_24 = t->world_y_3c;
        targetZ_28 = t->world_z_40;
        SetTarget2_409B50(0);
        SetState_4015F0(4);
        return 1;
    }
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    SetTarget_402960(0);
    SetState_4015F0(0xf);
    return 1;
}
