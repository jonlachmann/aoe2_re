// C_vt6290C4 — see C_vt6290C4.hpp.
#include "C_vt6290C4.hpp"

// 0x54AB40 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x6290C4, code 0x67; reads the tech id (+0x40) and +0x44.
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int file, void* buf, int len);
class T54AB40Action {
public:
    T54AB40Action(int file, int unit, int a3);
    ~T54AB40Action();
    virtual void V0();
    short code_04;                // +0x04
    char pad_06[0x40 - 0x06];
    short type_40;                // +0x40
    short pad_42;
    int f44;                      // +0x44
};
class C_vt6290C4_54AB40 : public T54AB40Action {
public:
    C_vt6290C4_54AB40(int file, int unit);
};
MATCH_FUNC(0x54AB40)
C_vt6290C4_54AB40::C_vt6290C4_54AB40(int file, int unit)
    : T54AB40Action(file, unit, 1)
{
    code_04 = 0x67;
    sub_4BE980(file, &type_40, 2);
    sub_4BE980(file, &f44, 4);
}
#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td54ac20 {
public:
    void Other_54ac20();
};
MATCH_FUNC(0x54ABC0)
C_vt6290C4* C_vt6290C4::D_54ABC0(int flags)
{
    ((Td54ac20*)this)->Other_54ac20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x54ABE0 — three-argument constructor wrapper, word +0x40, dword +0x44.
extern char g_vt_6290C4f;
MATCH_FUNC(0x54ABE0)
C_vt6290C4* C_vt6290C4::Init_54ABE0(int a1, int a2, int a3)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->f44 = a3;
    *(void**)this = &g_vt_6290C4f;
    this->actionType_04 = 0x67;
    this->type_40 = a2;
    return this;
}

// 0x54AC20 — dtor: an unfinished research in a running game is cancelled
// in the tech tree (0x5910EE), reported (0x65) and refunded (owner slot
// +0x178); cancel sound; base action dtor 0x409630.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"
class C_vt6290C4_54AC20 : public T54AB40Action {
public:
    ~C_vt6290C4_54AC20();
};
MATCH_FUNC(0x54AC20)
C_vt6290C4_54AC20::~C_vt6290C4_54AC20()
{
    C_vt6290C4* self = (C_vt6290C4*)this;
    if (self->state_0c != 1) {
        C_vt62D238* w = g_6645c4->world_41C;
        if (!w->game_state_29) {
            ((T6290C4Unit*)self->actor_08)->owner_0c->tech_102c->Cancel_5910EE(self->type_40, 1);
            g_6645c4->Notify_40(0x65, ((T6290C4Unit*)self->actor_08)->owner_0c->id_9c, self->type_40, 0, 0);
            ((T6290C4Unit*)self->actor_08)->owner_0c->Done_178(self->type_40, ((T6290C4Unit*)self->actor_08)->id_04, -1, self->f44);
            ((T6290C4Unit*)self->actor_08)->Sound_170(((T6290C4Unit*)self->actor_08)->id_04, ((T6290C4Unit*)self->actor_08)->id_04, 0x1f9, 0x26c, 0, 0);
        }
    }
}
#endif

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"
// 0x54AD00 — helper then appends at +0x40 (size 2) and +0x44 (size 4).
MATCH_FUNC(0x54AD00)
void C_vt6290C4::Save_54AD00(int a1)
{
    ((Ta4098D0*)this)->Save_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 2);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

#ifndef MATCHED_NATIVE
// 0x54AD30 — vtable +0x1C: start researching (state 6) when the tech tree
// accepts it, else refund through owner slot +0x178 and stop (state 1).
MATCH_FUNC(0x54AD30)
void C_vt6290C4::Start_54AD30(char ok)
{
    if (ok && type_40 >= 0) {
        short cost;
        if (((T6290C4Unit*)actor_08)->owner_0c->tech_102c->Start_590E73(type_40, 1, &cost, ((T6290C4Unit*)actor_08)->master_08->id_10) == 1) {
            SetState_4015F0(6);
            return;
        }
        ((T6290C4Unit*)actor_08)->owner_0c->Done_178(cost, type_40, ((T6290C4Unit*)actor_08)->id_04, f44);
        ((T6290C4Unit*)actor_08)->Sound_170(((T6290C4Unit*)actor_08)->id_04, ((T6290C4Unit*)actor_08)->id_04, 0x1f9, 0x26c, 0, 0);
        SetState_4015F0(1);
    }
}

// 0x54ADE0 — vtable +0x28 update: state 6 advances the research (difficulty-
// scaled for human players, instant with the cheat flag); when it completes,
// stop, report (0x64) and finish through owner slot +0x17C.
MATCH_FUNC(0x54ADE0)
char C_vt6290C4::Update_54ADE0()
{
    switch (state_0c) {
    case 1:
        return 1;
    case 6: {
        float rate;
        if (g_6645c4->field_9DC)
            rate = 1000.0f;
        else {
            rate = ((T6290C4Unit*)actor_08)->owner_0c->world_8c->delta_sec_a8 * ((T6290C4Unit*)actor_08)->master_08->work_rate_104;
            if (((T6290C4Unit*)actor_08)->owner_0c->IsHuman_48F970()) {
                int d = ((T6290C4Unit*)actor_08)->owner_0c->world_8c->Get194_5EA3A0();
                if (d == 3)
                    rate *= 0.75f;
                else if (d == 4)
                    rate *= 0.5f;
            }
        }
        if (!((T6290C4Unit*)actor_08)->owner_0c->tech_102c->Research_590793(type_40, rate)) {
            SetState_4015F0(1);
            g_6645c4->Notify_40(0x64, ((T6290C4Unit*)actor_08)->owner_0c->id_9c, type_40, ((T6290C4Unit*)actor_08)->id_04, 0);
            ((T6290C4Unit*)actor_08)->owner_0c->Done_17C(type_40, ((T6290C4Unit*)actor_08)->id_04, f44);
            ((T6290C4Unit*)actor_08)->Sound_170(((T6290C4Unit*)actor_08)->id_04, ((T6290C4Unit*)actor_08)->id_04, 0x1fa, 0x26c, 0, 0);
            return 1;
        }
        break;
    }
    }
    return 0;
}

// 0x54AF10 — cancel the research: stop, cancel in the tech tree, report
// (0x65), refund (owner slot +0x178), cancel sound.
MATCH_FUNC(0x54AF10)
int C_vt6290C4::Cancel_54AF10()
{
    SetState_4015F0(1);
    ((T6290C4Unit*)actor_08)->owner_0c->tech_102c->Cancel_5910EE(type_40, 1);
    g_6645c4->Notify_40(0x65, ((T6290C4Unit*)actor_08)->owner_0c->id_9c, type_40, 0, 0);
    ((T6290C4Unit*)actor_08)->owner_0c->Done_178(type_40, ((T6290C4Unit*)actor_08)->id_04, -1, f44);
    ((T6290C4Unit*)actor_08)->Sound_170(((T6290C4Unit*)actor_08)->id_04, ((T6290C4Unit*)actor_08)->id_04, 0x1f9, 0x26c, 0, 0);
    return 1;
}
#endif

// 0x54AFA0 — report the tech being researched and its progress in percent
// (100 in state 1).
MATCH_FUNC(0x54AFA0)
void C_vt6290C4::Progress_54AFA0(short* type, short* pct, int a3, int a4)
{
    *type = type_40;
    if (state_0c == 1) {
        *pct = 100;
        return;
    }
    *pct = ((T6290C4Unit*)actor_08)->owner_0c->tech_102c->Progress_59167D(type_40);
}
