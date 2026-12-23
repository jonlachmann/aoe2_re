// tu_540750.cpp: TU204 of the original link order (0x540750-0x540C10), low confidence; name: placeholder.
// Classes: vt:0x628448; TRIBE action code 0x85 (133)
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_403DC0.cpp, Source/sim/C_vt628448.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt628448.cpp
#include "ptrint.h"
#include "C_vt628448.hpp"
#include "sim/C_vt627844.hpp"   // downcasts of folded views

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
#include "app/C_vt61CAB4.hpp"
// 0x540750 — three-argument constructor wrapper with type word 0x85.
extern char g_vt_628448;

// 0x540790 — ctor (unit, target): base action 0x409600(unit, 1), vptr
// 0x628448, code 0x85; with a target, aim at it and clear the goal point.
#ifndef MATCHED_NATIVE
class T540790Action {
public:
    T540790Action(PTRINT unit, int a2);
    ~T540790Action();
    virtual void V0();
    void Hook_409AD0(PTRINT target);
    short code_04;                // +0x04
    short pad_06;
    char pad_08[0x20 - 0x08];
    float x_20, y_24, z_28;       // +0x20
};
class C_vt628448_540790 : public T540790Action {
public:
    C_vt628448_540790(PTRINT unit, PTRINT target);
};
#endif

// 0x540820 — vtable +0x5C: store the state; 4 / 100 queue a 0x44 move-to-
// object action (ctor 0x407460, range 2 / 0) on the +0x34 list (state 0xD
// when it cannot be built); 6 hands the target to the unit (slot +0x338),
// stops (state 1) and faces it (slot +0xAC).
#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"   // folded: T540820Obj
class T540820Move {
public:
    T540820Move(RGE_Action_Object* unit, RGE_Action_Object* target, float range, PTRINT a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
#endif

// 0x5409A0 — vtable +0x28 update: drop a vanished / dead target; states
// 4 / 100 wait out a negative +0x2C delay, else follow the queued move's
// status (done -> 100 / 6, blocked -> retry in 0.5 s, failed -> 0xD).
// Matched with `break` everywhere (one shared exit) and the inner cases in
// body order 3/4, 5, 1/2; case 4's 3/4 and 5 then cross-jump into case 100's
// copies as in the original.
#ifndef MATCHED_NATIVE
#include "types/engine-late/C_cluster_5EA420.h"
class T5409A0Player { public: char pad_00[0x8c]; RGE_Game_World* world_8c; };
#include "sim/C_vt627094.hpp"   // folded: T406830, T52AF30Sub, T5409A0Obj, Tg403250, A405710, T52AF50Self, T577A90Obj, T57CCA0Obj
#endif

// ---- from Source/sim/C_cluster_403DC0.cpp
#include "C_cluster_403DC0.hpp"

MATCH_FUNC(0x540750)
C_vt628448* C_vt628448::Init_540750(int a1, PTRINT a2)
{
    Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_628448;
    this->actionType_04 = 0x85;
    return this;
}

MATCH_FUNC(0x540780)
void C_cluster_403DC0::M_540780()
{
    ((T409630*)this)->Init_409630();
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x540790)
C_vt628448_540790::C_vt628448_540790(PTRINT unit, PTRINT target)
    : T540790Action(unit, 1)
{
    code_04 = 0x85;
    if (target) {
        Hook_409AD0(target);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
    }
}
#endif

MATCH_FUNC(0x540800)
void C_vt628448::Activate_540800(unsigned char unused)
{
    (void)unused;
    if (((RGE_Action_Object*)target_10) != 0)
        SetState_4015F0(4);
    else
        SetState_4015F0(0xd);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x540820)
void C_vt628448::SetState_540820(unsigned char s)
{
    subActions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 4: {
        T540820Move* a = new T540820Move(actor_08, ((RGE_Action_Object*)target_10), 2.0f, Get_540BD0());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        break;
    }
    case 6:
        ((TRIBE_Combat_Object*)actor_08)->LaunchProjectile_338(target_10, actor_08);
        SetState_4015F0(1);
        actor_08->OrderTaskMode1_408330(target_10, target_10->world_x_38, ((RGE_Action_Object*)target_10)->world_y_3c, target_10->world_z_40);
        break;
    case 100: {
        T540820Move* a = new T540820Move(actor_08, ((RGE_Action_Object*)target_10), 0, Get_540BE0());
        if (!a) {
            SetState_4015F0(0xd);
            return;
        }
        a->SetByte_409E10(1);
        subActions_34->Prepend_405F00(a);
        break;
    }
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5409A0)
char C_vt628448::Update_5409A0()
{
    if (targetId_18 != -1 && !actor_08->owner_0c->world_8c->GetObject_5EA420(targetId_18))
        SetTarget_402960(0);
    if (target_10 && target_10->object_state_48 >= 7)
        SetTarget_402960(0);
    switch (state_0c) {
    case 4:
        if (timer_2C < 0.0) {
            timer_2C += actor_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = 0;
                if (target_10)
                    SetState_4015F0(4);
                else
                    SetState_4015F0(0xd);
            }
        } else {
            switch (subActions_34->Status_10()) {
            case 3:
            case 4:
                timer_2C = -0.5f;
                break;
            case 5:
                SetTarget_402960(0);
                SetState_4015F0(0xd);
                break;
            case 1:
            case 2:
                SetState_4015F0(100);
                break;
            }
        }
        break;
    case 100:
        if (timer_2C < 0.0) {
            timer_2C += actor_08->owner_0c->world_8c->delta_sec_a8;
            if (timer_2C > 0.0) {
                timer_2C = 0;
                if (target_10)
                    SetState_4015F0(100);
                else
                    SetState_4015F0(0xd);
            }
        } else {
            switch (subActions_34->Status_10()) {
            case 3:
            case 4:
                timer_2C = -0.5f;
                break;
            case 5:
                SetTarget_402960(0);
                SetState_4015F0(0xd);
                break;
            case 1:
            case 2:
                SetState_4015F0(6);
                break;
            }
        }
        break;
    case 1:
        return 1;
    case 13:
        return 3;
    }
    return 0;
}
#endif

MATCH_FUNC(0x540BD0)
int C_vt628448::Get_540BD0()
{
    int* p = ((int *)actor_08->master_08);
    return *(int*)((char*)p + 0xc8);
}

// 0x540BE0 — choose between a fallback and a table value using a signed index.
MATCH_FUNC(0x540BE0)
int C_vt628448::Get_540BE0()
{
    int* v1 = (int*)this->actor_08;
    int* v2 = *(int**)((char*)v1 + 8);
    int v3 = *(int*)((char*)v2 + 428);
    if (v3 >= 0) {
        int* v4 = *(int**)((char*)*(int**)((char*)v1 + 12) + 140);
        int* v5 = *(int**)((char*)v4 + 68);
        return *(int*)((char*)v5 + 4 * v3);
    }
    return *(int*)((char*)v2 + 200);
}
