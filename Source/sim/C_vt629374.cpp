// C_vt629374 — vtable class 0x629374 (unit action, code 0x86). This TU carries
// the two constructors and the 0x54C720 scalar deleting dtor.
#include "Function.hpp"
#include "C_vt629374.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif

// 0x54C6B0 / 0x54C740 — ctors (saved game / unit, a2): base action 0x4095A0 /
// 0x409600, vptr 0x629374, code 0x86, +0x40 dword. The unit ctor resets two
// ids (0x2DB, 0x277) on the unit's 0x52BDA0 object when it has one.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
class T54C740Obj {
public:
    void M_412BE0(int id);
    void M_412BF0(int id);
};
class T54C740Unit {
public:
    T54C740Obj* Get_52BDA0();
};
class T54C6B0Action {
public:
    T54C6B0Action(T54C740Unit* unit, int a2);
    T54C6B0Action(int file, int unit, int a3);
    ~T54C6B0Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T54C740Unit* unit_08;         // +0x08
    char pad_0c[0x40 - 0x0c];
};
class C_vt629374_54C6B0 : public T54C6B0Action {
public:
    C_vt629374_54C6B0(int file, int unit);
    int f40;                      // +0x40
};
class C_vt629374_54C740 : public T54C6B0Action {
public:
    C_vt629374_54C740(T54C740Unit* unit, int a2);
    int f40;                      // +0x40
};
MATCH_FUNC(0x54C6B0)
C_vt629374_54C6B0::C_vt629374_54C6B0(int file, int unit)
    : T54C6B0Action(file, unit, 1)
{
    code_04 = 0x86;
    sub_4BE980(file, &f40, 4);
}
#endif

// 0x54C720 — scalar deleting destructor (vtable slot 0): the 0x54C7D0 dtor,
// then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td54c7d0 {
public:
    void Other_54c7d0();
};
MATCH_FUNC(0x54C720)
C_vt629374* C_vt629374::D_54C720(int flags)
{
    ((Td54c7d0*)this)->Other_54c7d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54C740)
C_vt629374_54C740::C_vt629374_54C740(T54C740Unit* unit, int a2)
    : T54C6B0Action(unit, 1), f40(a2)
{
    code_04 = 0x86;
    if (unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
    }
}

// 0x54C7D0 — dtor: stop the unit's work sound (unit slot +0x170), then the
// base action dtor 0x409630.
class C_vt629374_54C7D0 : public T54C6B0Action {
public:
    ~C_vt629374_54C7D0();
};
MATCH_FUNC(0x54C7D0)
C_vt629374_54C7D0::~C_vt629374_54C7D0()
{
    if (unit_08->Get_52BDA0()) {
        C_vt61CE24* u = (C_vt61CE24*)unit_08;
        u->M_407BF0(u->field_04, u->field_04, 0x1fa, 0x277, 0, 0);
    }
}

// 0x54C850 — vtable +0x5C: store the state; 3 picks a target near the unit
// (player +0x78 map, 0x49A920 kind 0x6D) -> 4, else 2; 2 idles and clears the
// targets and goal; 11 / 4 queue a 0x44 move to the goal point (0x4073F0) /
// to the target (0x407460, goal = target position) on the +0x34 list (state
// 0xD when it cannot be built); 1 and 13 set the master's task.
class T54C850List { public: void Clear_4058C0(); void M_405F00(void* a); };
class T54C850Map { public: struct T54C850Unit* M_49A920(int a1, float x, float y, int a4, int a5, struct T54C850Unit* u); };
class T54C850Player { public: char pad_00[0x78]; T54C850Map* map_78; };
class T54C850Master { public: char pad_00[0x18]; int task_18; };
struct T54C850Unit {
public:
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a04(); virtual void a05(); virtual void a06(); virtual void a07();
    virtual void a08(); virtual void a09(); virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void SetTask_40(int task);                        // +0x40
    int id_04;
    T54C850Master* master_08;     // +0x08
    T54C850Player* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
};
class T54C850Move {
public:
    T54C850Move(T54C850Unit* unit, T54C850Unit* target, float range, int a4);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class T54C850Move3 {
public:
    T54C850Move3(T54C850Unit* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class C_vt629374_54C850 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void SetTarget_54(T54C850Unit* t);                // +0x54
    virtual void SetTarget2_58(T54C850Unit* t);               // +0x58
    virtual void SetState_5C(unsigned char s);                // +0x5C
    short code_04;
    short pad_06;
    T54C850Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T54C850Unit* target_10;       // +0x10
    char pad_14[0x20 - 0x14];
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    char pad_2c[0x34 - 0x2c];
    T54C850List* actions_34;      // +0x34
    void SetState_54C850(unsigned char s);
};
MATCH_FUNC(0x54C850)
void C_vt629374_54C850::SetState_54C850(unsigned char s)
{
    actions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        SetTarget_54(unit_08->owner_0c->map_78->M_49A920(0x6d, unit_08->x_38, unit_08->y_3c, 1, 2, unit_08));
        if (target_10) {
            SetState_5C(4);
            return;
        }
        SetState_5C(2);
        return;
    case 2:
        unit_08->SetTask_40(unit_08->master_08->task_18);
        SetTarget_54(0);
        SetTarget2_58(0);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
        return;
    case 11: {
        T54C850Move3* a = new T54C850Move3(unit_08, x_20, y_24, z_28, 0, 0);
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        a->SetByte_409E10(1);
        actions_34->M_405F00(a);
        return;
    }
    case 4: {
        if (target_10) {
            x_20 = target_10->x_38;
            y_24 = target_10->y_3c;
            z_28 = target_10->z_40;
        }
        T54C850Move* a = new T54C850Move(unit_08, target_10, 0, 0);
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        actions_34->M_405F00(a);
        a->SetByte_409E10(1);
        return;
    }
    case 1:
    case 13:
        unit_08->SetTask_40(unit_08->master_08->task_18);
        return;
    }
}

// 0x54CAB0 (vtable 0x629374 slot +0x28) — action update twin of A403250::Update_403250:
// drop vanished field_18/field_1c targets, then per state 1/4/6/11/13. State 4/11 poll the
// +0x34 list's slot +0x10 and sub-switch; state 6 clears a null target, asks field_10's
// slot +0xDC, flags the unit (+0x180 = 5), hands the target to the unit's slot +0xE0,
// sets state 1 and then passes the owner's +0x74 table[f40] to unit slot +0x5C.
#define V8(p, n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3(); \
    virtual void p##n##_4(); virtual void p##n##_5(); virtual void p##n##_6(); virtual void p##n##_7();
class L54CAB0 {
public:
    virtual void l_0(); virtual void l_1(); virtual void l_2(); virtual void l_3();
    virtual unsigned char Poll_10();      // +0x10
};
class T54CAB0Target {
public:
    V8(t, 0) V8(t, 1) V8(t, 2) V8(t, 3) V8(t, 4) V8(t, 5)
    virtual void t_48(); virtual void t_49(); virtual void t_50(); virtual void t_51();
    virtual void t_52(); virtual void t_53(); virtual void t_54();
    virtual char V_DC();                  // +0xDC
};
class O54CAB0 {
public:
    char pad_00[0x74];
    int* f74;                             // +0x74
    char pad_78[0x8c - 0x78];
    class T54CAB0Tab* tab_8c;             // +0x8C
};
class T54CAB0Tab {
public:
    T54CAB0Target* Get_5EA420(int id);    // 0x5EA420
};
class U54CAB0 {
public:
    V8(u, 0) V8(u, 1)
    virtual void u_16(); virtual void u_17(); virtual void u_18(); virtual void u_19();
    virtual void u_20(); virtual void u_21(); virtual void u_22();
    virtual void M_408010(int v);         // +0x5C 0x408010
    V8(u, 3) V8(u, 4) V8(u, 5) V8(u, 6)
    virtual void M_52AE50(T54CAB0Target* t, unsigned char a2);  // +0xE0 0x52AE50 (ret 8)
    int id_04;                            // +0x04
    char pad_08[4];
    O54CAB0* owner_0c;                    // +0x0C
    char pad_10[0x180 - 0x10];
    int field_180;                        // +0x180
};
class A54CAB0 {
public:
    V8(a, 0) V8(a, 1)
    virtual void a_16(); virtual void a_17(); virtual void a_18(); virtual void a_19();
    virtual void a_20();
    virtual void V_54(int a);             // +0x54 0x409AD0
    virtual void V_58(T54CAB0Target* t);  // +0x58 0x409B50
    virtual void SetState_5C(unsigned char st);  // +0x5C 0x54C850
    char pad_04[4];
    U54CAB0* unit_08;                     // +0x08
    unsigned char state_0c;               // +0x0C
    char pad_0d[3];
    T54CAB0Target* target_10;             // +0x10
    char pad_14[0x18 - 0x14];
    int target_id_18;                     // +0x18
    int field_1c;                         // +0x1C
    char pad_20[0x34 - 0x20];
    L54CAB0* list_34;                     // +0x34
    char pad_38[0x40 - 0x38];
    int field_40;                         // +0x40
};
#undef V8
// WIP: 2 instructions: case 4's r 1/2 SetState(6) loads the vptr into eax in
// the original, edx in ours (scratch-register rotation). Inner switches use
// `break` so the end block sits after the first SetState(3) like the
// original (W4-11 fixed the case 11/4 inner case mapping: 11 = 4 -> 0xB,
// 1/2/3/5 -> 3; 4 = 4/5 -> 0xB, 1/2 -> 6, 3 -> 3). Inner case reorders and
// permute.py (6 rounds) did not move the rotation.
WIP_FUNC(0x54CAB0)
char C_vt629374::Update_54CAB0()
{
    A54CAB0* self = (A54CAB0*)this;
    if (self->target_id_18 != -1) {
        T54CAB0Target* u = self->unit_08->owner_0c->tab_8c->Get_5EA420(self->target_id_18);
        if (u == 0) {
            self->V_54((int)u);
            if (self->state_0c != 2) {
                self->SetState_5C(3);
                return 0;
            }
        }
    }
    if (self->field_1c != -1 && !self->unit_08->owner_0c->tab_8c->Get_5EA420(self->field_1c))
        self->V_58(0);
    switch (self->state_0c) {
    case 11: {
        unsigned char r = self->list_34->Poll_10();
        switch (r) {
        case 4:
            self->V_54(0);
            self->SetState_5C(0xb);
            break;
        case 1:
        case 2:
        case 5:
            self->SetState_5C(3);
            break;
        case 3:
            self->SetState_5C(3);
            break;
        }
        break;
    }
    case 4: {
        unsigned char r = self->list_34->Poll_10();
        switch (r) {
        case 4:
        case 5:
            self->V_54(0);
            self->SetState_5C(0xb);
            break;
        case 1:
        case 2:
            self->SetState_5C(6);
            break;
        case 3:
            self->SetState_5C(3);
            break;
        }
        break;
    }
    case 6: {
        if (self->target_10 == 0) {
            self->SetState_5C(3);
            break;
        }
        if (!self->target_10->V_DC())
            break;
        self->unit_08->field_180 = 5;
        self->unit_08->M_52AE50(self->target_10, 0);
        self->SetState_5C(1);
        self->unit_08->M_408010(self->unit_08->owner_0c->f74[self->field_40]);
        return 1;
    }
    case 1:
        return 1;
    case 13:
        self->SetState_5C(2);
        return 3;
    }
    return 0;
}
#endif
