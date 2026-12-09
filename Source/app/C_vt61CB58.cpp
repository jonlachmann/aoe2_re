// C_vt61CB58 — unit action class 0x61CB58 (action type 0x15; base: the
// 0x4095A0/0x409600 action in app/S409600). This TU carries the two-argument
// ctor 0x4062D0 and the type-0x15 load ctor 0x406230 (BActApp view), both
// moved out of app/free_app.cpp.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
#include "app/BActApp.hpp"
#endif
#ifndef MATCHED_NATIVE   // (formerly app/free_app.cpp)
// 0x406230 — type-0x15 action load ctor: +0x40 saved from data version 9.41
// on, else 120.0. Matches only as the first function of this TU: VC6 gives
// the read branch its own EH epilogue there (in free_app it was a WIP).
class T_406230 : public BActApp {
public:
    short type_04;                // +0x04
    char pad_06[0x40 - 6];
    float field_40;               // +0x40
    T_406230(int fd, int a2);
};
MATCH_FUNC(0x406230)
T_406230::T_406230(int fd, int a2) : BActApp(fd, a2, 1)
{
    this->type_04 = 0x15;
    if (g_6611fc >= 9.41f)
        sub_4BE980(fd, (char*)&this->field_40, 4);
    else
        this->field_40 = 120.0f;
}
#endif

// 0x4062D0 — two-argument constructor wrapper, fields +0x30 and +0x40.
extern void __stdcall sub_409600(int a1, int a2);
extern char g_vt_61CB58f;
class Sc4062D0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x2a];
    int field_30;                 // +0x30
    char pad_34[0xc];
    float field_40;               // +0x40
    Sc4062D0* Init_4062D0(int a1, int a2);
};
MATCH_FUNC(0x4062D0)
Sc4062D0* Sc4062D0::Init_4062D0(int a1, int a2)
{
    sub_409600(a1, 1);
    *(void**)this = &g_vt_61CB58f;
    this->type_04 = 0x15;
    this->field_30 = a2;
    this->field_40 = 120.0f;
    return this;
}

// 0x406300 — slot +0x1C: state 6, then switch the unit (+0x08, slot +0x88)
// to the +0x30 object's +0x14 id when it differs from the unit's +0x4C.
class V406300Obj { public: char pad_00[0x14]; short id_14; };
class V406300Unit {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7)
    virtual void v32(); virtual void v33();
    virtual void SetId_88(short id, int a2);    // +0x88
    char pad_04[0x4c - 4];
    short id_4c;                  // +0x4C
};
class V406300 {
public:
    V4(0) V4(1) V4(2) V4(3) V4(4)
#undef V4
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void SetState(unsigned char st);    // +0x5C
    char pad_04[4];
    V406300Unit* unit_08;         // +0x08
    char pad_0c[0x30 - 0xc];
    V406300Obj* obj_30;           // +0x30
    void Start_406300(char a1);
};
MATCH_FUNC(0x406300)
void V406300::Start_406300(char a1)
{
    SetState(6);
    short id = obj_30->id_14;
    if (id >= 0 && unit_08->id_4c != id)
        unit_08->SetId_88(id, 0);
}

// 0x406380 — slot: state 1 is done; state 6 works the target at the unit's
// rate (player +0x8C rate * master +0x104 * data +0x1C) and counts the gained
// amount off +0x2C; an exhausted job with an empty unit calls unit slot +0x74.
struct P406380 { char pad_00[0xa8]; float rate_a8; };
class O406380 {
public:
    virtual void o0(); virtual void o1(); virtual void o2(); virtual void o3();
    virtual void o4(); virtual void o5(); virtual void o6(); virtual void o7();
    virtual void o8(); virtual void o9(); virtual void o10(); virtual void o11();
    virtual void o12(); virtual void o13(); virtual void o14(); virtual void o15();
    virtual void o16(); virtual void o17(); virtual void o18(); virtual void o19();
    virtual void o20(); virtual void o21(); virtual void o22(); virtual void o23();
    virtual void o24(); virtual void o25(); virtual void o26(); virtual void o27();
    virtual void o28(); virtual void o29();
    virtual void V_78(short id, float amount, int a3);   // +0x78
    char pad_04[0x8c - 4];
    P406380* field_8c;            // +0x8C
};
struct M406380 { char pad_00[0x104]; float field_104; };
class U406380 {
public:
    virtual void u0(); virtual void u1(); virtual void u2(); virtual void u3();
    virtual void u4(); virtual void u5(); virtual void u6(); virtual void u7();
    virtual void u8(); virtual void u9(); virtual void u10(); virtual void u11();
    virtual void u12(); virtual void u13(); virtual void u14(); virtual void u15();
    virtual void u16(); virtual void u17(); virtual void u18(); virtual void u19();
    virtual void u20(); virtual void u21(); virtual void u22(); virtual void u23();
    virtual void u24(); virtual void u25(); virtual void u26(); virtual void u27();
    virtual void u28();
    virtual void V_74();                                 // +0x74
    virtual void u30(); virtual void u31(); virtual void u32(); virtual void u33();
    virtual void u34();
    virtual void V_8C(float amount, int a2, int a3);     // +0x8C
    int field_04;                 // +0x04
    M406380* master_08;           // +0x08
    O406380* owner_0c;            // +0x0C
    char pad_10[0x44 - 0x10];
    float field_44;               // +0x44
};
struct D406380 {
    char pad_00[0x14];
    short field_14;               // +0x14
    char pad_16[0x1c - 0x16];
    float field_1c;               // +0x1C
    char pad_20[0x30 - 0x20];
    short field_30;               // +0x30
};
class A406380 {
public:
    char pad_00[8];
    U406380* unit_08;             // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x2c - 0xd];
    float field_2c;               // +0x2C
    D406380* field_30;            // +0x30
    char pad_34[0x40 - 0x34];
    float field_40;               // +0x40
    char Update_406380();
};
MATCH_FUNC(0x406380)
char A406380::Update_406380()
{
    switch (state_0c) {
    case 1:
        return 1;
    case 6:
        if (field_2c <= 0.0 && field_40 > 0.0) {
            if (unit_08->field_44 > 0.0)
                break;
            unit_08->V_74();
            return 0;
        }
        {
            U406380* u = unit_08;
            D406380* d = field_30;
            float rate = u->owner_0c->field_8c->rate_a8 * u->master_08->field_104 * d->field_1c;
            float before = u->field_44;
            if (d->field_30 != 0)
                u->owner_0c->V_78(d->field_14, rate, 0);
            else
                u->V_8C(rate, 1, 1);
            field_2c -= unit_08->field_44 - before;
        }
        break;
    }
    return 0;
}
