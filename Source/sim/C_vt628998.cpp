#include "C_vt628998.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"

extern float g_6289F8;


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td544db0 {
public:
    void Other_544db0();
};
class Sd544D60 {
public:
    Sd544D60* D_544D60(int flags);
};
extern void __stdcall sub_409600(int a1, int a2);

// 0x544D80 — two-argument constructor wrapper, field +0x40.
extern char g_vt_628998f;
class Sc544D80 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x3a];
    int field_40;                 // +0x40
    Sc544D80* Init_544D80(int a1, int a2);
};
// 0x544CF0 — ctor from a saved game (file, unit): base action 0x4095A0,
// vptr 0x628998, code 0x7B, then the 4-byte field +0x40.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
class T628998Action {
public:
    T628998Action(int file, int unit, int a3);
    ~T628998Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    char pad_08[0x40 - 0x08];
    int f40;                      // +0x40
};
class C_vt628998_544CF0 : public T628998Action {
public:
    C_vt628998_544CF0(int file, int unit);
};
MATCH_FUNC(0x544CF0)
C_vt628998_544CF0::C_vt628998_544CF0(int file, int unit)
    : T628998Action(file, unit, 1)
{
    code_04 = 0x7b;
    sub_4BE980(file, &f40, 4);
}
#endif

MATCH_FUNC(0x544D60)
Sd544D60* Sd544D60::D_544D60(int flags)
{
    ((Td544db0*)this)->Other_544db0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x544D80)
Sc544D80* Sc544D80::Init_544D80(int a1, int a2)
{
    sub_409600(a1, 1);
    *(void**)this = &g_vt_628998f;
    this->field_40 = a2;
    this->type_04 = 0x7b;
    return this;
}

// 0x544DB0 — dtor: in state 6 (world not in game state 0x29) finish the job
// through 0x544FD0 first, then the base action dtor 0x409630.
#ifndef MATCHED_NATIVE
class C_vt628998_544DB0 : public T628998Action {
public:
    ~C_vt628998_544DB0();
    unsigned char State() { return *((unsigned char*)this + 0xc); }
};
MATCH_FUNC(0x544DB0)
C_vt628998_544DB0::~C_vt628998_544DB0()
{
    if (State() == 6) {
        C_vt62D238* w = g_6645c4->field_41c;
        if (!w->game_state_29)
            ((C_vt628998*)this)->M_544FD0();
    }
}
#endif

// 0x544E20 — vtable +0x1C: when a, pay the cost (player attribute 1) and go
// to code 6, or code 0xD when it cannot be paid.
#include "sim/TActionView.hpp"
extern float g_6289f8;
class C_vt628998_544E20 : public TActView {
public:
    void M_544E20(char a);
};
MATCH_FUNC(0x544E20)
void C_vt628998_544E20::M_544E20(char a)
{
    if (!a)
        return;
    TActRes* r = unit_08->player_0c->res_a8;
    if (r->f[1] < g_6289f8) {
        SetCode_5C(0xd);
        return;
    }
    r->f[1] = r->f[1] - g_6289f8;
    SetCode_5C(6);
}

MATCH_FUNC(0x544E70)
void C_vt628998::M_544E70(unsigned char v)
{
    field_0C = v;
    if (v == 6) {
        char* a = (char*)field_08;
        char* b = *(char**)(a + 0xc);
        char* c = *(char**)(b + 0xa8);
        field_2C = *(int*)(c + 0xf8);
    }
}

MATCH_FUNC(0x544FD0)
int C_vt628998::M_544FD0()
{
    Vat_5c(1);
    C544FD0* c = ((A544FD0*)field_08)->field_c->field_a8;
    float t = c->field_4;
    t += g_6289F8;
    c->field_4 = t;
    return 1;
}

// 0x545000 — progress in percent: 100 once done (state 1), else the share of
// the job time (+0x2C) used so far.
MATCH_FUNC(0x545000)
void C_vt628998::Progress_545000(short* pct)
{
    if (field_0C == 1) {
        *pct = 100;
        return;
    }
    char* a = (char*)field_08;
    char* b = *(char**)(a + 0xc);
    char* c = *(char**)(b + 0xa8);
    float t = *(float*)(c + 0xf8);
    *pct = (short)((t - *(float*)&field_2C) / t * 100.0f);
}
