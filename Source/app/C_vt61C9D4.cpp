// C_vt61C9D4 — unit action class 0x61C9D4 (action type 0xD; base: the
// 0x4095A0/0x409600 action in app/C_vt61C524.cpp). This TU carries the
// load-ctor wrapper 0x405680 and the type-0xD ctor 0x4056B0 (a real C++ ctor
// over the BActApp view), both moved out of app/free_app.cpp.
#include "Function.hpp"
#include "app/Tc4095A0.hpp"

// 0x405680 — three-argument constructor wrapper with type word 0xd.
extern char g_vt_61C9D4;
class Sc405680 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc405680* Init_405680(int a1, int a2);
};
MATCH_FUNC(0x405680)
Sc405680* Sc405680::Init_405680(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61C9D4;
    this->type_04 = 0xd;
    return this;
}

#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
#include "app/BActApp.hpp"
// 0x4056B0 — type-0xD action ctor: base 0x409600(unit, 1), target a2.
class T_4056B0 : public BActApp {
public:
    short type_04;                // +0x04
    T_4056B0(void* unit, int a2);
    void Hook_409AD0(int t);
};
MATCH_FUNC(0x4056B0)
T_4056B0::T_4056B0(void* unit, int a2) : BActApp(unit, 1)
{
    this->type_04 = 0xd;
    Hook_409AD0(a2);
}

// 0x405710 — type-0xD slot +0x1C: when asked and the actor has a 0x52BDA0
// object and a target, notify it (slot +0x10: message 0x2BD with both owners,
// the target id and point, 2.0, 100); then state 1.
struct P405710 { char pad_00[0x9c]; int id_9c; };
struct U405710 {
    char pad_00[4];
    int id_04;                    // +0x04
    char pad_08[4];
    P405710* owner_0c;            // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
};
class N405710 {
public:
    virtual void n0(); virtual void n1(); virtual void n2(); virtual void n3();
    virtual void V_10(int player, int msg, int id, int owner, float x, float y,
                      float z, float r, int a9, int a10, int a11);   // +0x10
};
class A405710 {
public:
    N405710* Get_52BDA0();
    char pad_00[0xc];
    P405710* owner_0c;            // +0x0C
};
class T_405710 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void SetState_5C(unsigned char st);  // +0x5C
    char pad_04[4];
    A405710* unit_08;             // +0x08
    char pad_0c[4];
    U405710* target_10;           // +0x10
    void M_405710(char a1);
};
MATCH_FUNC(0x405710)
void T_405710::M_405710(char a1)
{
    if (a1 && unit_08->Get_52BDA0() && target_10)
        unit_08->Get_52BDA0()->V_10(unit_08->owner_0c->id_9c, 0x2bd, target_10->id_04,
            target_10->owner_0c->id_9c, target_10->x_38, target_10->y_3c,
            target_10->z_40, 2.0f, 0, 0, 100);
    SetState_5C(1);
}
#endif
