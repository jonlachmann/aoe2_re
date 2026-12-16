// C_vt628FE4 — see C_vt628FE4.hpp.
#include "C_vt628FE4.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif

// 0x5492A0 / 0x549350 — ctors (saved game / unit, target, target object):
// base action 0x4095A0 / 0x409600, vptr 0x628FE4, code 0x95; tell the unit's
// sound object 0x2DC/0x278.
#ifndef MATCHED_NATIVE
class T5492A0Sound {
public:
    void SetOrder_412BE0(int id);
    void SetAction_412BF0(int id);
};
class T5492A0Unit {
public:
    T5492A0Sound* Get_52BDA0();
};
class T5492A0Obj {
public:
    char pad_00[0x38];
    int x_38;                     // +0x38
    int y_3c;                     // +0x3C
    int z_40;                     // +0x40
};
class T5492A0Action {
public:
    T5492A0Action(T5492A0Unit* unit, int a2);
    T5492A0Action(int file, int unit, int a3);
    ~T5492A0Action();
    virtual void V0();
    void SetTarget_409AD0(T5492A0Obj* obj);
    short code_04;                // +0x04
    short pad_06;
    T5492A0Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    int x_20;                     // +0x20
    int y_24;                     // +0x24
    int z_28;                     // +0x28
    char pad_2c[4];
    int target_30;                // +0x30
};
class C_vt628FE4_5492A0 : public T5492A0Action {
public:
    C_vt628FE4_5492A0(int file, int unit);
};
MATCH_FUNC(0x5492A0)
C_vt628FE4_5492A0::C_vt628FE4_5492A0(int file, int unit)
    : T5492A0Action(file, unit, 1)
{
    code_04 = 0x95;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2dc);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x278);
    }
}

#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td549400 {
public:
    void Other_549400();
};
MATCH_FUNC(0x549330)
C_vt628FE4* C_vt628FE4::D_549330(int flags)
{
    ((Td549400*)this)->Other_549400();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE

class C_vt628FE4_549350 : public T5492A0Action {
public:
    C_vt628FE4_549350(T5492A0Unit* unit, int target, T5492A0Obj* obj);
};
MATCH_FUNC(0x549350)
C_vt628FE4_549350::C_vt628FE4_549350(T5492A0Unit* unit, int target, T5492A0Obj* obj)
    : T5492A0Action(unit, 1)
{
    target_30 = target;
    code_04 = 0x95;
    SetTarget_409AD0(obj);
    if (obj) {
        x_20 = obj->x_38;
        y_24 = obj->y_3c;
        z_28 = obj->z_40;
    }
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->SetOrder_412BE0(0x2dc);
        unit_08->Get_52BDA0()->SetAction_412BF0(0x278);
    }
}

// 0x549400 — dtor: drop the carried load (0x54A720), stop the unit's work
// sound, then the base action dtor 0x409630.
class C_vt628FE4_549400 : public T5492A0Action {
public:
    ~C_vt628FE4_549400();
};
MATCH_FUNC(0x549400)
C_vt628FE4_549400::~C_vt628FE4_549400()
{
    ((C_vt628FE4*)this)->Stop_54A720(1);
    if (unit_08->Get_52BDA0()) {
        T628FE4Obj* u = (T628FE4Obj*)unit_08;
        ((C_vt61CE24*)u)->M_407BF0(u->id_04, u->id_04, 0x1fa, 0x278, 0, 0);
    }
}
#endif

// 0x549480 — arrived: hand the load to the drop site target (+0x10) when it
// belongs to the unit's player and accepts the resource.
// WIP: register roles only — the original keeps the drop-site id (DropId)
// in ecx and the unit in ebp; ours swaps them (tried inline member/static
// switch, switch returns, no unit local, int tid compare, permuter).
// W7-6: ralog: switch temp (18) and t (17) are coloured before the unit (14)
// and id (13), so t takes ecx and id ebp; the original needs id before t.
// Re-reading target_10, a unit local, inline tid compare: no change.
// W8: short id (and short tid), switch default arm, u defined before the switch
// / before id, fewer u uses (CSE'd back): no change or worse. Same family as
// 0x54A470/0x54A5A0: in 0x54A5A0 the original pushes/pops ebp only around the
// unit's short range, so id must be coloured before the unit.
MATCH_FUNC(0x549480)
void C_vt628FE4::Activate_549480(char ok)
{
    Stop_54A720(0);
    if (ok) {
        T628FE4Obj* t = target_10;
        if (t) {
            int id = unit_08->DropId();
            if (t->owner_0c == unit_08->owner_0c) {
                int tid = t->master_08->id_10;
                if ((tid == 0x6d || tid == id) && unit_08->f44 > 0.0f) {
                    SetTarget2_58(t);
                    SetTarget_54(0);
                    x_20 = -1.0f;
                    y_24 = -1.0f;
                    z_28 = -1.0f;
                    SetState_5C(8);
                    return;
                }
            }
            SetState_5C(4);
            return;
        }
        SetState_5C(3);
        return;
    }
    SetState_5C(3);
}

// 0x5495B0 — vtable +0x5C: store the state and start it. 3 waits (-10 s
// timer), 2/1/13/14 set the idle graphic (0x54A450) and 2 also drops both
// targets, 11/15 queue a move to the goal point (0x4073F0), 4 a move to the
// work target (0x407460), 6 the walk graphic (0x54A430), 0xCA a 2 s timer,
// 7 the work graphic and sound, 8 finds the nearest own drop site
// (0x49A6F0) and moves there; failures go to state 0xD (4, 11, 15) or 2 (8).
#ifndef MATCHED_NATIVE
#include "sim/C_cluster_54A3E0.hpp"
MATCH_FUNC(0x5495B0)
void C_vt628FE4::SetState_5495B0(unsigned char s)
{
    sub_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        f2c = -10.0f;
        ((C_vt61CE24*)unit_08)->SetGraphic_52A380(((C_cluster_54A3E0*)this)->M_54A450());
        break;
    case 2:
        f2c = 0;
        ((C_vt61CE24*)unit_08)->SetGraphic_52A380(((C_cluster_54A3E0*)this)->M_54A450());
        SetTarget_54(0);
        SetTarget2_58(0);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
        return;
    case 11:
    case 15: {
        f2c = 0;
        T628FE4Move* a = new T628FE4Move(unit_08, x_20, y_24, z_28, task_30->range_24,
                                         ((C_cluster_54A3E0*)this)->M_54A430());
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        a->SetByte_409E10(1);
        sub_34->Prepend_405F00(a);
        return;
    }
    case 4: {
        f2c = 0;
        T628FE4Obj* t = target_10;
        if (!t) {
            SetState_5C(0xd);
            return;
        }
        x_20 = t->x_38;
        y_24 = t->y_3c;
        z_28 = t->z_40;
        T628FE4Move* a = new T628FE4Move(unit_08, target_10, task_30->range_24,
                                         ((C_cluster_54A3E0*)this)->M_54A430());
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        sub_34->Prepend_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 6:
        f2c = 0;
        ((C_vt61CE24*)unit_08)->SetGraphic_52A380(((C_cluster_54A3E0*)this)->M_54A430());
        break;
    case 0xca:
        f2c = 2.0f;
        return;
    case 7:
        f2c = 0;
        Stop_54A720(0);
        ((C_vt61CE24*)unit_08)->SetGraphic_52A380(task_30->graphic_38);
        if (task_30->sound_44) {
            task_30->sound_44->Play_51FF10(1, 0, 0, -1, -1);
            return;
        }
        break;
    case 8: {
        T628FE4Obj* u = unit_08;
        if (u->f44 > 0.0f) {
            SetTarget2_58(u->owner_0c->objects_78->Find_49A6F0(0x6d, u->DropId(), u->x_38, u->y_3c, 1, 2, 0));
            if (target_14) {
                T628FE4Move* a = new T628FE4Move(unit_08, target_14, task_30->range_24,
                                                 ((C_cluster_54A3E0*)this)->M_54A430());
                if (!a) {
                    SetState_5C(2);
                    return;
                }
                sub_34->Prepend_405F00(a);
                a->SetByte_409E10(1);
                return;
            }
            ((C_vt61CE24*)unit_08)->M_407BF0(unit_08->id_04, unit_08->id_04, 0x203, 0x278, 0, 0);
            SetState_5C(2);
            return;
        }
        T628FE4Obj* t = target_10;
        if (t && t->f44 <= 0.0f) {
            if (!((C_vt61CE24*)u)->M_407BC0(t->master_08->id_10))
                SetTarget_54(0);
        }
        SetState_5C(3);
        return;
    }
    case 1:
    case 13:
    case 14:
        f2c = 0;
        ((C_vt61CE24*)unit_08)->SetGraphic_52A380(((C_cluster_54A3E0*)this)->M_54A450());
        break;
    }
}
#endif

// 0x549B20 — slot +0x28 update: drop dead/foreign targets, then step the
// gather state machine (3 wait, 4 go to work, 6 face, 0xCA claim, 7 work,
// 8 deliver, 0xB/0xF/0xD move/idle, 1 done, 13 stop).
// WIP: cross-jumping only (body otherwise byte-identical, 18 B long): the
// original keeps case 0xCA's no-target "f44 > 0 ? SetCode(8) : SetCode(3)"
// copy and case 7 jumps into it at the fcomp; ours keeps case 7's copy. And
// the original keeps the case-8 "!target_14 -> SetCode(8)" block (0x54A235)
// unmerged; ours merges it into case 7's SetCode(8) (jumps.sh: L377 -> case 7,
// n=4, as list head). Tried: swapping case 7/0xCA source order (fixes the
// direction, breaks layout), goto into a shared 0xCA tail, break vs return
// in either copy, case order in the case-8 sub-switch.
// W9-5: jumps.sh: the jump list to the shared return is in descending source line
// order and earlier entries become targets, so case 7's copies (L409/L412) beat
// 0xCA's (L393/L396); only putting 0xCA's code later in source flips it. Park.
#ifndef MATCHED_NATIVE
#include <math.h>
#include "sim/C_vt62C1E0.hpp"
#include "sim/C_vt627094.hpp"
// WIP: 145 instructions differ (was 160; permute: comm swap state_0c==11, return->break case 0xca (switch ends with return 0), parens around target_10->res_4c; cleaned parens). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0/1 = codegen: +5 is our switch table data disassembled past the body end
// WIP: 132 instructions differ (was 145; permute: replaced two return 0 in switch cases with break; switch falls through to return 0 so equivalent). Left: register/scheduling differences.
WIP_FUNC(0x549B20)
char C_vt628FE4::Update_549B20()
{
    if (id_18 != -1 && !unit_08->owner_0c->world_8c->Get_5EA420(id_18))
        SetTarget_54(0);
    if (id_1c != -1 && !unit_08->owner_0c->world_8c->Get_5EA420(id_1c))
        SetTarget2_58(0);
    if (target_10 && target_10->state_48 >= 7)
        SetTarget_54(0);
    if (target_14 && target_14->state_48 >= 7)
        SetTarget2_58(0);
    if (target_10 && target_10->holder_20 && target_10->holder_20 != unit_08)
        SetTarget_54(0);
    switch (state_0c) {
    case 3:
        if (f2c < 0.0) {
            f2c += unit_08->owner_0c->world_8c->step_a8;
            if (f2c > 0.0) {
                f2c = -10.0f;
                ((C_vt61CE24*)unit_08)->M_407BF0(unit_08->id_04, unit_08->id_04, 0x202, 0x278,
                                                 task_30->id_0a, 0);
                return 0;
            }
        }
        break;
    case 11:
    case 15:
        switch (sub_34->State_10()) {
        case 4:
            SetTarget_54(0);
            if (state_0c == 11) {
                SetState_5C(11);
                return 0;
            }
            SetState_5C(15);
            return 0;
        case 3:
            if (unit_08->owner_0c->IsHuman_48F970() == 1) {
                SetState_5C(13);
                return 0;
            }
            SetState_5C(3);
            return 0;
        case 1:
        case 2:
        case 5:
            if (11 == state_0c) {
                SetState_5C(3);
                return 0;
            }
            if (unit_08->owner_0c->IsHuman_48F970() == 1) {
                SetState_5C(1);
                return 0;
            }
            SetState_5C(2);
            return 0;
        }
        break;
    case 4: {
        T628FE4Obj* t = target_10;
        if (t) {
            T628FE4Player* pl = unit_08->owner_0c;
            if (t->owner_0c != pl && (t->x_38 != x_20 || t->y_3c != y_24)
                && pl->vis_88->Get_5DDB50((int)t->x_38, (int)t->y_3c) != 15) {
                SetTarget_54(0);
                SetState_5C(4);
            }
        }
        switch (sub_34->State_10()) {
        case 4:
        case 5:
            SetTarget_54(0);
            SetState_5C(11);
            return 0;
        case 3:
            if (unit_08->owner_0c->IsHuman_48F970() == 1) {
                SetState_5C(13);
                return 0;
            }
            SetState_5C(3);
            return 0;
        case 1:
        case 2:
            SetState_5C(6);
            return 0;
        }
        break;
    }
    case 6:
        if (!target_10) {
            SetState_5C(3);
            return 0;
        }
        if (!((C_vt61CE24*)unit_08)->Turn_48CC70((C_vt61CE24*)target_10, 0, 0))
            break;
        if (target_10->f44 <= 0.0f
            && !((C_vt61CE24*)unit_08)->M_407BC0(target_10->master_08->id_10)) {
            SetTarget_54(0);
            SetState_5C(3);
            return 0;
        }
        SetState_5C(0xca);
        return 0;
    case 0xca:
        if (!target_10) {
            if (unit_08->f44 > 0.0f) {
                SetState_5C(8);
                break;
            }
            SetState_5C(3);
            break;
        }
        Scan_54A7B0();
        if (target_10->owner_0c == unit_08->owner_0c) {
            SetState_5C(7);
            return 0;
        }
        break;
    case 7: {
        T628FE4Obj* t = target_10;
        if (!t) {
            if (unit_08->f44 > 0.0f) {
                SetState_5C(8);
                break;
            }
            SetState_5C(3);
            return 0;
        }
        T628FE4Obj* u = unit_08;
        T628FE4Player* pl = u->owner_0c;
        if (t->owner_0c != pl) {
            SetState_5C(0xca);
            return 0;
        }
        float dx = t->x_38 - u->x_38;
        float dy = t->y_3c - u->y_3c;
        if (dx > 1.0f || dx < -1.0f || dy > 1.0f || dy < -1.0f) {
            SetState_5C(4);
            return 0;
        }
        float amt;
        if (g_6645c4->field_9DC)
            amt = t->f44;
        else
            amt = pl->world_8c->step_a8 * u->master_08->rate_104 * task_30->rate_1c;
        if (amt > t->f44)
            amt = t->f44;
        float cap;
        short r = task_30->res_16;
        if (r != -1)
            cap = pl->attrs_a8[r];
        else
            cap = 1.0f;
        float lim = (float)u->master_08->cap_84 * cap;
        float gain = cap * amt;
        if (gain + u->f44 > lim) {
            float over = gain + u->f44 - lim;
            gain -= over;
            amt -= over / cap;
        }
        t->AddAttr_8C(-amt, 1, 0);
        unit_08->res_4c = target_10->res_4c;
        if (target_10->f44 <= 0.0f)
            target_10->V_74();
        unit_08->AddAttr_8C(gain, 1, 0);
        if (fabs(unit_08->f44 - lim) < 0.5
            || (target_10->f44 <= 0.0f
                && !((C_vt61CE24*)unit_08)->M_407BC0(target_10->master_08->id_10)))
            SetState_5C(8);
        return 0;
    }
    case 8:
        if (f2c < 0.0) {
            f2c += unit_08->owner_0c->world_8c->step_a8;
            if (f2c > 0.0) {
                f2c = 0;
                SetState_5C(8);
                return 0;
            }
            return 0;
        }
        switch (sub_34->State_10()) {
        case 3:
        case 4:
        case 5:
            f2c = -3.0f;
            ((C_vt61CE24*)unit_08)->Set_48CBB0();
            return 0;
        case 1:
        case 2:
            if (target_14) {
            if (((C_vt61CE24*)unit_08)->Dist_52B460((C_vt627094*)target_14) > 1.0) {
                f2c = -3.0f;
                ((C_vt61CE24*)unit_08)->Set_48CBB0();
                return 0;
            }
            if (task_30->sound_48)
                task_30->sound_48->Play_51FF10(1, 0, 0, -1, -1);
            unit_08->f44 = (float)(int)(unit_08->f44 + 0.5f);
            unit_08->owner_0c->AddAttr_78(unit_08->res_4c, unit_08->f44, 1);
            unit_08->owner_0c->Notify_58(unit_08->id_04, unit_08->res_4c, (int)unit_08->f44);
            unit_08->Set_88(-1, 0);
            if (target_10) {
                SetTarget2_58(0);
                SetState_5C(4);
                return 0;
            }
            if (x_20 != -1.0f && y_24 != -1.0f && task_30->b28) {
                SetState_5C(11);
                return 0;
            }
            if (unit_08->owner_0c->IsHuman_48F970() == 1) {
                SetState_5C(1);
                return 0;
            }
            SetState_5C(2);
            return 0;
            }
            SetState_5C(8);
            return 0;
        }
        break;
    case 1:
        return 1;
    case 13:
        ((C_vt61CE24*)unit_08)->M_407BF0(unit_08->id_04, unit_08->id_04, 0x1f9, 0x278, 0, 0);
        if (unit_08->owner_0c->IsHuman_48F970() == 1) {
            SetState_5C(1);
            return 3;
        }
        SetState_5C(2);
        return 3;
    }
    return 0;
}
#endif

// 0x54A470 — new drop site: go to it (code 8) when it accepts the load,
// else move to the point (code 0xF).
// WIP: register roles only — the original keeps the drop-site id (DropId)
// in ecx and the unit in ebp; ours swaps them (tried inline member/static
// switch, switch returns, no unit local, int tid compare, permuter).
MATCH_FUNC(0x54A470)
int C_vt628FE4::MoveTo_54A470(T628FE4Obj* o, float x, float y, float z)
{
    int id = -1;
    switch (unit_08->res_4c) {
    case 2:
        id = 0x248;
        break;
    case 3:
        id = 0x248;
        break;
    case 56:
        id = 0x248;
        break;
    case 1:
        id = 0x232;
        break;
    case 0:
        id = 0x44;
        break;
    }
    T628FE4Obj* u = unit_08;
    int tid;
    if (o && o->owner_0c == u->owner_0c
        && ((tid = o->master_08->id_10) == 0x6d || tid == id) && u->f44 > 0.0f) {
        if (o != target_14 || state_0c != 8) {
            SetTarget_54(0);
            x_20 = -1.0f;
            y_24 = -1.0f;
            z_28 = -1.0f;
            SetTarget2_58(o);
            SetState_5C(8);
        }
        return 1;
    }
    x_20 = x;
    y_24 = y;
    z_28 = z;
    SetTarget_54(0);
    SetState_5C(0xf);
    return 1;
}

// 0x54A5A0 — new target: a drop site (code 8), another work object
// (code 4), or a point (code 0xF).
// WIP: register roles only — the original keeps the drop-site id (DropId)
// in ecx and the unit in ebp; ours swaps them (tried inline member/static
// switch, switch returns, no unit local, int tid compare, permuter).
MATCH_FUNC(0x54A5A0)
int C_vt628FE4::Work_54A5A0(T628FE4Obj* o, float x, float y, float z)
{
    if (o) {
        if (o == target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        T628FE4Obj* u = unit_08;
        int id = u->DropId();
        if (o->owner_0c == u->owner_0c) {
            int tid = o->master_08->id_10;
            if (tid == 0x6d || tid == id) {
            f2c = 0;
            SetTarget_54(0);
            x_20 = -1.0f;
            y_24 = -1.0f;
            z_28 = -1.0f;
            SetTarget2_58(o);
            SetState_5C(8);
            return 1;
            }
        }
        SetTarget_54(o);
        x_20 = o->x_38;
        y_24 = o->y_3c;
        z_28 = o->z_40;
        SetTarget2_58(0);
        Stop_54A720(0);
        SetState_5C(4);
        return 1;
    }
    x_20 = x;
    y_24 = y;
    z_28 = z;
    SetTarget_54(0);
    SetState_5C(0xf);
    return 1;
}

// 0x54A720 — drop the carried resource (unit slot 0x88) unless the unit
// still works the target's matching resource.
// The `i != -1` arm falls through to the final drop: VC6 duplicates that
// short tail into the arm (dupB) and merges the final copy into the f44<=0
// arm's call, which is what the original's round-robin picks need.
MATCH_FUNC(0x54A720)
void C_vt628FE4::Stop_54A720(int force)
{
    T628FE4Obj* u = unit_08;
    if (!(u->f44 > 0.0f)) {
        u->Set_88(-1, 0);
        return;
    }
    short r = u->res_4c;
    if (r == 0x39)
        return;
    if (!force) {
        T628FE4Obj* t = target_10;
        if (t) {
            if (t->res_4c == 0xc) {
                short i = t->Group_536FF0(r);
                if (i != -1) {
                    if (t->carry_170[i] > 0)
                        return;
                }
            } else if (r == t->res_4c) {
                return;
            }
        }
    }
    unit_08->Set_88(-1, 0);
}

// 0x54A7B0 — scan the visible tiles within the unit type's range (+0x2C)
// for objects of type 0x252 and try to claim each (0x54A8F0).
MATCH_FUNC(0x54A7B0)
void C_vt628FE4::Scan_54A7B0()
{
    T628FE4Obj* u = unit_08;
    T628FE4Master* m = u->master_08;
    int x0 = (int)(u->x_38 - m->range_2c);
    int x1 = (int)(m->range_2c + u->x_38);
    int y0 = (int)(u->y_3c - m->range_2c);
    int y1 = (int)(m->range_2c + u->y_3c);
    T628FE4Map* map = u->owner_0c->world_8c->map_34;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= map->w_08)
        x1 = map->w_08 - 1;
    if (y1 >= map->h_0c)
        y1 = map->h_0c - 1;
    for (int x = x0; x <= x1; x++) {
        for (int y = y0; y <= y1; y++) {
            if (unit_08->owner_0c->vis_88->Get_5DDB50(x, y) == 0xf) {
                T628FE4Tile* t = &map->rows_8e8c[y][x];
                for (int i = 0; i < t->count_0d; i++) {
                    if (t->objs_14[i]->master_08->id_10 == 0x252)
                        Take_54A8F0(t->objs_14[i]);
                }
            }
        }
    }
}

// 0x54A8F0 — claim object o unless one of its owner's type-0x46 objects
// (other than 0x252) stands in range; human owners then pick a drop site.
MATCH_FUNC(0x54A8F0)
void C_vt628FE4::Take_54A8F0(T628FE4Obj* o)
{
    T628FE4Master* m = unit_08->master_08;
    int x0 = (int)(o->x_38 - m->range_2c);
    int x1 = (int)(m->range_2c + o->x_38);
    int y0 = (int)(o->y_3c - m->range_2c);
    int y1 = (int)(m->range_2c + o->y_3c);
    T628FE4Map* map = unit_08->owner_0c->world_8c->map_34;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 >= map->w_08)
        x1 = map->w_08 - 1;
    if (y1 >= map->h_0c)
        y1 = map->h_0c - 1;
    if (o->owner_0c->f9c) {
        for (int x = x0; x <= x1; x++) {
            for (int y = y0; y <= y1; y++) {
                if (o->owner_0c->vis_88->Get_5DDB50(x, y) == 0xf) {
                    T628FE4Tile* t = &map->rows_8e8c[y][x];
                    int n = t->count_0d;
                    for (int i = 0; i < n; i++) {
                        T628FE4Obj* p = t->objs_14[i];
                        if (p->master_08->type_04 == 0x46 && p->owner_0c == o->owner_0c
                            && p->master_08->id_10 != 0x252)
                            return;
                    }
                }
            }
        }
    }
    o->SetOwner_4C(unit_08->owner_0c);
    if (!unit_08->owner_0c->IsHuman_48F970())
        return;
    if (!target_14) {
        T628FE4Obj* u = unit_08;
        int id = -1;
        switch (u->res_4c) {
        case 2:
            id = 0x248;
            break;
        case 3:
            id = 0x248;
            break;
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        SetTarget2_58(u->owner_0c->objects_78->Find_49A6F0(0x6d, id, u->x_38, u->y_3c, 1, 2, 0));
    }
    if (target_14)
        o->Notify_A8(target_14, target_14->x_38, target_14->y_3c, target_14->z_40);
}
