// tribe_action_make_tech.cpp: TU219 of the original link order (0x54AB40-0x54AFE0), low confidence; name: inferred: core vt:0x6290C4 TRIBE_Action_Make_Tech.
// Classes: vt:0x6290C4; TRIBE_Action_Make_Tech (code 0x67 = 103 research)
// Assembled by Scripts/tu_move.py from Source/sim/C_vt61C9D4.cpp, Source/sim/C_vt6290C4.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt6290C4.cpp
// TRIBE_Action_Make_Tech — see C_vt6290C4.hpp.
#include "ptrint.h"
#include "C_vt6290C4.hpp"
#include "crt/crt_callees.hpp"

// 0x54AB40 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x6290C4, code 0x67; reads the tech id (+0x40) and +0x44.
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int file, void* buf, int len);
class T54AB40Action {
public:
    T54AB40Action(int file, PTRINT unit, int a3);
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
    C_vt6290C4_54AB40(int file, PTRINT unit);
};
#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
class Td54ac20 {
public:
    void Other_54ac20();
};

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x54ABE0 — three-argument constructor wrapper, word +0x40, dword +0x44.
extern char g_vt_6290C4f;

// 0x54AC20 — dtor: an unfinished research in a running game is cancelled
// in the tech tree (0x5910EE), reported (0x65) and refunded (owner slot
// +0x178); cancel sound; base action dtor 0x409630.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"
class C_vt6290C4_54AC20 : public T54AB40Action {
public:
    ~C_vt6290C4_54AC20();
};
#endif

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
#include "sim/Ta4098D0.hpp"

// ---- from Source/sim/C_vt61C9D4.cpp
#include "C_vt61C9D4.hpp"

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54AB40)
C_vt6290C4_54AB40::C_vt6290C4_54AB40(int file, PTRINT unit)
    : T54AB40Action(file, unit, 1)
{
    code_04 = 0x67;
    sub_4BE980(file, &type_40, 2);
    sub_4BE980(file, &f44, 4);
}
#endif

MATCH_FUNC(0x54ABC0)
TRIBE_Action_Make_Tech* TRIBE_Action_Make_Tech::D_54ABC0(int flags)
{
    ((Td54ac20*)this)->Other_54ac20();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x54ABE0)
TRIBE_Action_Make_Tech* TRIBE_Action_Make_Tech::Init_54ABE0(PTRINT a1, int a2, int a3)
{
    Init_409600(a1, 1);
    this->f44 = a3;
    *(void**)this = &g_vt_6290C4f;
    this->actionType_04 = 0x67;
    this->type_40 = a2;
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54AC20)
C_vt6290C4_54AC20::~C_vt6290C4_54AC20()
{
    TRIBE_Action_Make_Tech* self = (TRIBE_Action_Make_Tech*)this;
    if (self->state_0c != 1) {
        RGE_Game_World* w = g_game_6645c4->world_41C;
        if (!w->game_state_29) {
            ((T6290C4Player*)self->actor_08->owner_0c)->tech_102c->Cancel_5910EE(self->type_40, 1);
            g_game_6645c4->Notify_40(0x65, self->actor_08->owner_0c->player_id, self->type_40, 0, 0);
            ((T6290C4Player*)self->actor_08->owner_0c)->Done_178(self->type_40, self->actor_08->id_04, -1, self->f44);
            self->actor_08->Notify_407BF0(self->actor_08->id_04, self->actor_08->id_04, 0x1f9, 0x26c, 0, 0);
        }
    }
}
#endif

// 0x54AD00 — helper then appends at +0x40 (size 2) and +0x44 (size 4).
MATCH_FUNC(0x54AD00)
void TRIBE_Action_Make_Tech::Save_54AD00(PTRINT a1)
{
    Save_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 2);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

#ifndef MATCHED_NATIVE
// 0x54AD30 — vtable +0x1C: start researching (state 6) when the tech tree
// accepts it, else refund through owner slot +0x178 and stop (state 1).
MATCH_FUNC(0x54AD30)
void TRIBE_Action_Make_Tech::Start_54AD30(char ok)
{
    if (ok && type_40 >= 0) {
        short cost;
        if (((T6290C4Player*)actor_08->owner_0c)->tech_102c->Start_590E73(type_40, 1, &cost, actor_08->master_08->id_10) == 1) {
            SetState_4015F0(6);
            return;
        }
        ((T6290C4Player*)actor_08->owner_0c)->Done_178(cost, type_40, actor_08->id_04, f44);
        actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x26c, 0, 0);
        SetState_4015F0(1);
    }
}
#endif

MATCH_FUNC(0x54ADD0)
void RGE_Action_Guard::SetByte_54ADD0(unsigned char v)
{
    this->state_0c = v;
}

#ifndef MATCHED_NATIVE
// 0x54ADE0 — vtable +0x28 update: state 6 advances the research (difficulty-
// scaled for human players, instant with the cheat flag); when it completes,
// stop, report (0x64) and finish through owner slot +0x17C.
MATCH_FUNC(0x54ADE0)
char TRIBE_Action_Make_Tech::Update_54ADE0()
{
    switch (state_0c) {
    case 1:
        return 1;
    case 6: {
        float rate;
        if (g_game_6645c4->field_9DC)
            rate = 1000.0f;
        else {
            rate = actor_08->owner_0c->world_8c->delta_sec_a8 * ((RGE_Master_Action_Object*)actor_08->master_08)->work_rate_104;
            if (actor_08->owner_0c->Get_48F970()) {
                int d = actor_08->owner_0c->world_8c->Get194_5EA3A0();
                if (d == 3)
                    rate *= 0.75f;
                else if (d == 4)
                    rate *= 0.5f;
            }
        }
        if (!((T6290C4Player*)actor_08->owner_0c)->tech_102c->Research_590793(type_40, rate)) {
            SetState_4015F0(1);
            g_game_6645c4->Notify_40(0x64, actor_08->owner_0c->player_id, type_40, actor_08->id_04, 0);
            ((T6290C4Player*)actor_08->owner_0c)->Done_17C(type_40, actor_08->id_04, f44);
            actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1fa, 0x26c, 0, 0);
            return 1;
        }
        break;
    }
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// 0x54AF10 — cancel the research: stop, cancel in the tech tree, report
// (0x65), refund (owner slot +0x178), cancel sound.
MATCH_FUNC(0x54AF10)
int TRIBE_Action_Make_Tech::Cancel_54AF10()
{
    SetState_4015F0(1);
    ((T6290C4Player*)actor_08->owner_0c)->tech_102c->Cancel_5910EE(type_40, 1);
    g_game_6645c4->Notify_40(0x65, actor_08->owner_0c->player_id, type_40, 0, 0);
    ((T6290C4Player*)actor_08->owner_0c)->Done_178(type_40, actor_08->id_04, -1, f44);
    actor_08->Notify_407BF0(actor_08->id_04, actor_08->id_04, 0x1f9, 0x26c, 0, 0);
    return 1;
}
#endif

// 0x54AFA0 — report the tech being researched and its progress in percent
// (100 in state 1).
MATCH_FUNC(0x54AFA0)
void TRIBE_Action_Make_Tech::Progress_54AFA0(short* type, short* pct, int a3, int a4)
{
    *type = type_40;
    if (state_0c == 1) {
        *pct = 100;
        return;
    }
    *pct = ((T6290C4Player*)actor_08->owner_0c)->tech_102c->Progress_59167D(type_40);
}
