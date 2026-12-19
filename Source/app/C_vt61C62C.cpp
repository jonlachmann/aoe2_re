#include "C_vt61C62C.hpp"

// 0x402990 — three-argument constructor wrapper with type word 0xa.
extern char g_vt_61C62C;
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
MATCH_FUNC(0x402990)
C_vt61C62C* C_vt61C62C::Init_402990(int a1, int a2)
{
    ((C_vt61C524*)this)->Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61C62C;
    this->actionType_04 = 0xa;
    return this;
}

// 0x4029C0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C62Cf;
MATCH_FUNC(0x4029C0)
C_vt61C62C* C_vt61C62C::Init_4029C0(int a1, int a2, int a3, int a4, int a5)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->task_30 = (TMasterActEntry*)((S589AF0*)a2);
    *(void**)this = &g_vt_61C62Cf;
    this->actionType_04 = 0xa;
    *(int*)&this->targetX_20 = a3;
    *(int*)&this->targetY_24 = a4;
    *(int*)&this->targetZ_28 = a5;
    return this;
}

extern int __cdecl rand_5FCA45();

// 0x402A00 — slot +0x1C: nothing when the flag is 0; otherwise drive the
// unit's +0x38 slot with its two fields and 9.0f, then set state 3.
MATCH_FUNC(0x402A00)
void C_vt61C62C::M_402A00(char a1)
{
    if (a1)
    {
        T402AF0Unit* u = ((T402AF0Unit*)actor_08);
        ((T402AUnitVt*)u)->U_38(u->f38_38, u->f3c_3c, 9.0f);
        SetState_4015F0(3);
    }
    else
        SetState_4015F0(3);
}

// 0x402A40 — slot +0x5C: set the state byte; in states 4/2 roll a 5..10 timer
// and notify the unit's +0x40 slot with target 0x38/0x34 (or the unit's +8
// object's +0x18 when zero); any other state clears the action list.
MATCH_FUNC(0x402A40)
void C_vt61C62C::M_402A40(unsigned char state)
{
    state_0c = state;
    int v;
    switch (state)
    {
    case 6:
        timer_2C = (float)(rand_5FCA45() * 10 / 32767 + 5);
        v = ((int)((S589AF0*)task_30)->procGfx_38);
        if (v)
            ((T402AUnitVt*)actor_08)->U_40(v);
        else
            ((T402AUnitVt*)actor_08)->U_40(*(int*)(*(int*)((char*)actor_08 + 8) + 0x18));
        break;
    case 4:
        timer_2C = (float)(rand_5FCA45() * 10 / 32767 + 5);
        v = ((int)((S589AF0*)task_30)->moveGfx_34);
        if (v)
            ((T402AUnitVt*)actor_08)->U_40(v);
        else
            ((T402AUnitVt*)actor_08)->U_40(*(int*)(*(int*)((char*)actor_08 + 8) + 0x18));
        break;
    default:
        ((T402AF0List*)subActions_34)->Clear_4058C0();
        return;
    }
}

// 0x402AF0 — slot +0x28 update: random wander (state 3 picks a map point and
// queues a 0x61CD2C move action), waits in states 4/6 on the action list.
MATCH_FUNC(0x402AF0)
char C_vt61C62C::Update_402AF0()
{
    if (timer_2C > 0.0)
        timer_2C -= ((T402AF0Unit*)actor_08)->owner_0c->world_8c->dt_a8;

    switch (state_0c)
    {
    case 4:
        if (timer_2C <= 0.0)
            SetState_4015F0(6);
        switch (((T402AF0List*)subActions_34)->State_10())
        {
        case 1:
        case 3:
            SetState_4015F0(3);
            return 0;
        }
        break;
    case 6:
        if (timer_2C <= 0.0)
            SetState_4015F0(4);
        switch (((T402AF0List*)subActions_34)->State_10())
        {
        case 1:
            SetState_4015F0(3);
            break;
        }
        break;
    case 3:
    {
        T402AF0Map* map = ((T402AF0Unit*)actor_08)->owner_0c->world_8c->map_34;
        targetX_20 = (float)(rand_5FCA45() * map->w_08 / 32767);
        targetY_24 = (float)(rand_5FCA45() * map->h_0c / 32767);
        targetZ_28 = ((T402AF0Unit*)actor_08)->z_40;
        if (targetX_20 <= 0.0f)
            targetX_20 = 1.0f;
        if (targetX_20 > (float)(map->w_08 - 1))
            targetX_20 = (float)(map->w_08 - 1);
        if (targetY_24 <= 0.0f)
            targetY_24 = 1.0f;
        if (targetY_24 > (float)(map->h_0c - 1))
            targetY_24 = (float)(map->h_0c - 1);
        T402AF0Move* m = new T402AF0Move(((T402AF0Unit*)actor_08), targetX_20, targetY_24, targetZ_28, ((S589AF0*)task_30)->workRange_24, ((T402AF0Unit*)actor_08)->field_10);
        if (m == 0)
        {
            SetState_4015F0(3);
            return 0;
        }
        ((T402AF0List*)subActions_34)->Prepend_405F00(m);
        SetState_4015F0(4);
        break;
    }
    case 1:
        return 1;
    }
    return 0;
}


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

#include "sim/C_cluster_403DC0.hpp"
MATCH_FUNC(0x403DC0)
C_vt61C62C* C_vt61C62C::D_403DC0(int flags)
{
    ((C_cluster_403DC0*)this)->M_540780();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x409AD0 — slot +0x54: notify the owner world's old target before switching
// to the new one; a non-null new target stores its +4 id and gets the unit,
// this's +4 code and 0 through its +0xCC slot; null stores -1.
MATCH_FUNC(0x409AD0)
void C_vt61C62C::M_409AD0(T402AF0Unit* t)
{
    if (target_10 && ((T402AF0Unit*)target_10) != t)
    {
        T402AF0Ref* found = ((T402AF0Unit*)actor_08)->owner_0c->world_8c->Find_5EA420(targetId_18);
        if (found)
            ((T409AD0Target*)found)->Td0(((T402AF0Unit*)actor_08));
    }
    if (((T402AF0Unit*)target_10) != t)
    {
        target_10 = (C_vt627094*)(t);
        if (t)
        {
            targetId_18 = *(int*)((char*)t + 4);
            ((T409AD0Target*)t)->Tcc(((T402AF0Unit*)actor_08), this->actionType_04, 0);
        }
        else
        {
            targetId_18 = -1;
        }
    }
}

MATCH_FUNC(0x409A10)
int C_vt61C62C::M_409A10()
{
    return 0;
}

MATCH_FUNC(0x409CB0)
void C_vt61C62C::M_409CB0(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
}
