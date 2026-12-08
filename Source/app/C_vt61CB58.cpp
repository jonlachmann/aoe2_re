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
