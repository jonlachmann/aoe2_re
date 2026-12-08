// C_vt6287CC — see C_vt6287CC.hpp.
#include "C_vt6287CC.hpp"

#include "app/Tc4095A0.hpp"
// 0x542A50 — three-argument constructor wrapper with type word 0x69.
extern char g_vt_6287CC;
class Sc542A50 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc542A50* Init_542A50(int a1, int a2);
};
MATCH_FUNC(0x542A50)
Sc542A50* Sc542A50::Init_542A50(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_6287CC;
    this->type_04 = 0x69;
    return this;
}

// 0x542A80 — ctor (unit, type, target): base action 0x409600(unit, 1), vptr
// 0x6287CC, code 0x69; aims at the target and takes its position as goal.
#ifndef MATCHED_NATIVE
class T542A80Target {
public:
    char pad_00[0x38];
    float x_38, y_3c, z_40;       // +0x38
};
class T542A80Action {
public:
    T542A80Action(int unit, int a2);
    ~T542A80Action();
    virtual void V0();
    void Hook_409AD0(T542A80Target* target);
    short code_04;                // +0x04
    short pad_06;
    char pad_08[0x20 - 0x08];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    int type_30;                  // +0x30
};
class C_vt6287CC_542A80 : public T542A80Action {
public:
    C_vt6287CC_542A80(int unit, int type, T542A80Target* target);
};
MATCH_FUNC(0x542A80)
C_vt6287CC_542A80::C_vt6287CC_542A80(int unit, int type, T542A80Target* target)
    : T542A80Action(unit, 1)
{
    type_30 = type;
    code_04 = 0x69;
    Hook_409AD0(target);
    x_20 = target->x_38;
    y_24 = target->y_3c;
    z_28 = target->z_40;
}
#endif

extern void __stdcall sub_409600(int a1, int a2);
// 0x542B00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_6287CCf;
class Sc542B00 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    Sc542B00* Init_542B00(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x542B00)
Sc542B00* Sc542B00::Init_542B00(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_6287CCf;
    this->type_04 = 0x69;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
}

// 0x542B40 — vtable +0x1C: no target -> code 3; a target of class 0x15 / 2 /
// 0x14 / 0x16 / 0x35 keeps the code, anything else -> code 4.
#include "sim/TActionView.hpp"
class C_vt6287CC_542B40 : public TActView {
public:
    void M_542B40(char a);
    int M_543160(TActUnit* t, float x, float y, float z);
};
MATCH_FUNC(0x542B40)
void C_vt6287CC_542B40::M_542B40(char a)
{
    if (target_10) {
        short c = target_10->master_08->class_16;
        if (c != 0x15 && c != 2 && c != 0x14 && c != 0x16 && c != 0x35)
            SetCode_5C(4);
    } else
        SetCode_5C(3);
}

// 0x543160 — vtable +0x34: follow target t (kept when already moving to it
// in state 4/6/7): aim at its position, then vtable +0x1C(1).
MATCH_FUNC(0x543160)
int C_vt6287CC_542B40::M_543160(TActUnit* t, float x, float y, float z)
{
    if (t) {
        if (t == target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        SetTarget_54(t);
        x_20 = t->x_38;
        y_24 = t->y_3c;
        z_28 = t->z_40;
        Slot_1C(1);
        return 1;
    }
    return 0;
}
