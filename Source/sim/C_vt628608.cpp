#include "C_vt628608.hpp"

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x541020 — three-argument constructor wrapper with type word 0x79.
extern char g_vt_628608;
MATCH_FUNC(0x541020)
C_vt628608* C_vt628608::Init_541020(int a1, int a2)
{
    ((C_vt61C524*)this)->Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_628608;
    this->actionType_04 = 0x79;
    return this;
}

// 0x541050 — two-argument constructor wrapper, field +0x30.
extern char g_vt_628608f;
MATCH_FUNC(0x541050)
C_vt628608* C_vt628608::Init_541050(int a1, int a2)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    *(void**)this = &g_vt_628608f;
    this->actionType_04 = 0x79;
    this->task_30 = (S589AF0*)a2;
    return this;
}

// 0x541080 — vtable +0x1C: code 100, and deselect a selected unit.
#ifndef MATCHED_NATIVE
#include "ui/C_vt622368.hpp"
class U541080 {
public:
    char pad_00[0x0c];
    C_vt622368* owner_0c;         // +0x0C
    char pad_10[0x36 - 0x10];
    unsigned char sel_36;         // +0x36
    unsigned char sel_37;         // +0x37
};
MATCH_FUNC(0x541080)
void C_vt628608::Activate_541080(char a)
{
    SetState_4015F0(100);
    U541080* u = ((U541080*)actor_08);
    if (u->sel_36 & 1)
    {
        u->owner_0c->SelectRemove_4AD860((S622368Item*)u);
        ((U541080*)actor_08)->sel_37 = 0;
    }
}
#endif

MATCH_FUNC(0x5410B0)
void C_vt628608::SetState_5410B0(unsigned char v)
{
    state_0c = v;
    if (v == 0x64) {
        char* a = (char*)actor_08;
        char* b = *(char**)(a + 0xc);
        char* c = *(char**)(b + 0xa8);
        *(int*)&timer_2C = *(int*)(c + 0x90);
    }
}

// 0x5410E0 — vtable +0x28 update: states 100/101 wait (+0x2C countdown) while
// the unit is busy (+0x4F), then hand over (0x531470(8), state 0x65); states
// 102/103 wait until it is free again, then 0x531470(7) / state 0x67 (from
// 102) or the unit's slot +0x74 and state 1.
#include "engine-late/C_vt62D238.hpp"   // folded: U5410E0World
class U5410E0Player { public: char pad_00[0x8c]; C_vt62D238* world_8c; };
#include "sim/C_vt627428.hpp"   // folded: U5410E0
MATCH_FUNC(0x5410E0)
char C_vt628608::Update_5410E0()
{
    switch (state_0c) {
    case 100:
    case 101: {
        C_vt627428* u = (C_vt627428*)actor_08;
        if (!u->worker_num_4f) {
            SetState_4015F0(0x66);
            break;
        }
        u->SetAttr_52B350(1000.0f, 0, 0);
        if (state_0c == 100) {
            timer_2C -= ((U5410E0Player*)((C_vt627428*)actor_08)->owner_0c)->world_8c->delta_sec_a8;
            if (timer_2C <= 0.0f) {
                ((C_vt627428*)actor_08)->M_531470(8);
                SetState_4015F0(0x65);
            }
        }
        break;
    }
    case 102:
    case 103: {
        C_vt627428* u = (C_vt627428*)actor_08;
        if (u->worker_num_4f > 0) {
            SetState_4015F0(0x64);
            break;
        }
        timer_2C -= ((U5410E0Player*)u->owner_0c)->world_8c->delta_sec_a8;
        if (timer_2C <= 0.0f) {
            if (state_0c == 0x66) {
                u->M_531470(7);
                SetState_4015F0(0x67);
                break;
            }
            u->ZeroHp_74();
            SetState_4015F0(1);
        }
        break;
    }
    case 1:
        return 1;
    }
    return 0;
}
