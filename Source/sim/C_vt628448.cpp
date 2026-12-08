#include "C_vt628448.hpp"

#include "app/Tc4095A0.hpp"
// 0x540750 — three-argument constructor wrapper with type word 0x85.
extern char g_vt_628448;
class Sc540750 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc540750* Init_540750(int a1, int a2);
};
MATCH_FUNC(0x540750)
Sc540750* Sc540750::Init_540750(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_628448;
    this->type_04 = 0x85;
    return this;
}

// 0x540790 — ctor (unit, target): base action 0x409600(unit, 1), vptr
// 0x628448, code 0x85; with a target, aim at it and clear the goal point.
#ifndef MATCHED_NATIVE
class T540790Action {
public:
    T540790Action(int unit, int a2);
    ~T540790Action();
    virtual void V0();
    void Hook_409AD0(int target);
    short code_04;                // +0x04
    short pad_06;
    char pad_08[0x20 - 0x08];
    float x_20, y_24, z_28;       // +0x20
};
class C_vt628448_540790 : public T540790Action {
public:
    C_vt628448_540790(int unit, int target);
};
MATCH_FUNC(0x540790)
C_vt628448_540790::C_vt628448_540790(int unit, int target)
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
void C_vt628448::M_540800(unsigned char unused)
{
    (void)unused;
    if (field_10 != 0)
        Vat_5C(4);
    else
        Vat_5C(0xd);
}

class S540BD0 {
public:
    char pad_00[8];
    int* field_8;
    int Get_540BD0();
};
MATCH_FUNC(0x540BD0)
int S540BD0::Get_540BD0()
{
    int* p = *(int**)((char*)field_8 + 8);
    return *(int*)((char*)p + 0xc8);
}

// 0x540BE0 — choose between a fallback and a table value using a signed index.
class S540BE0 {
public:
    char pad_00[8];
    int* field_08;                // self[2]
    int Get_540BE0();
};
MATCH_FUNC(0x540BE0)
int S540BE0::Get_540BE0()
{
    int* v1 = this->field_08;
    int* v2 = *(int**)((char*)v1 + 8);
    int v3 = *(int*)((char*)v2 + 428);
    if (v3 >= 0) {
        int* v4 = *(int**)((char*)*(int**)((char*)v1 + 12) + 140);
        int* v5 = *(int**)((char*)v4 + 68);
        return *(int*)((char*)v5 + 4 * v3);
    }
    return *(int*)((char*)v2 + 200);
}
