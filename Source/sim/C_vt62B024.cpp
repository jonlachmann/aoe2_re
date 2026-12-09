// C_vt62B024 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// Inlined-constructor shape: returns this.
class S595DF0 {
public:
    int vtbl_0;
    S595DF0* owner_4;
    int field_8;
    short field_c;
    short field_e;
    float field_10;
    S595DF0* Init_595DF0(S595DF0* owner);
    void Dtor_595E20();
    void Update_595FC0();
};

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td595e20 {
public:
    void Other_595e20();
};
class Sd595DD0 {
public:
    Sd595DD0* D_595DD0(int flags);
};
MATCH_FUNC(0x595DD0)
Sd595DD0* Sd595DD0::D_595DD0(int flags)
{
    ((Td595e20*)this)->Other_595e20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x595DF0)
S595DF0* S595DF0::Init_595DF0(S595DF0* owner)
{
    owner_4 = owner;
    vtbl_0 = 0x62b024;
    field_8 = 0;
    field_c = 0;
    field_e = 0;
    field_10 = -1.0f;
    return this;
}


// 0x595E20 — destructor body: free the +0x08 chain (next at +0x2C) and
// reset the fields.
struct S595E20Node { char pad_00[0x2c]; int next_2c; };
MATCH_FUNC(0x595E20)
void S595DF0::Dtor_595E20()
{
#ifndef MATCHED_NATIVE
    vtbl_0 = 0x62b024;
    while (field_8) {
        int next = ((S595E20Node*)field_8)->next_2c;
        sub_5F90B0((void*)field_8);
        field_8 = next;
    }
    field_e = 0;
    field_10 = -1.0f;
    owner_4 = 0;
    field_c = 0;
#endif
}

// 0x595FC0 — advance every record of the +0x08 chain whose start time lies
// in (previous computed time, current computed time], clearing stale
// u1c/u24 references to objects in state >= 8 first.
extern float g_61e158;
class S595FC0Unit;
struct S595FC0Rec {
    float start_0;                // +0x00
    unsigned char kind_4;         // +0x04
    char pad_05;
    short id_6;                   // +0x06 target object id
    unsigned char player_8;       // +0x08 owner player index
    char pad_09[3];
    float a_c;                    // +0x0C
    float b_10;                   // +0x10
    float c_14;                   // +0x14
    short s18;                    // +0x18
    char pad_1a[2];
    S595FC0Unit* u1c;             // +0x1C
    short s20;                    // +0x20
    char pad_22[2];
    S595FC0Unit* u24;             // +0x24
    short s28;                    // +0x28
    char pad_2a[2];
    S595FC0Rec* next_2c;          // +0x2C
};
struct S595FC0UnitState {
    char pad_00[0x48];
    unsigned char b48;            // +0x48
};
struct S595FC0Player {
    char pad_00[0x74];
    S595FC0Unit** units_74;       // +0x74
};
struct S595FC0World {
    char pad_00[0x10];
    unsigned time_10;             // +0x10 world time
    char pad_14[0x4c - 0x14];
    S595FC0Player** players_4c;   // +0x4C
};
#define V4F(n) virtual void f##n##_a(); virtual void f##n##_b(); virtual void f##n##_c(); virtual void f##n##_d();
class S595FC0Unit {
public:
    V4F(0)                      // 0x00..0x0C
    virtual void p4();          // +0x10
    virtual void p5();          // +0x14
    virtual void p6();          // +0x18
    virtual S595FC0Unit* V_1C(S595FC0Player* player, float a, float b, int c);  // +0x1C
#undef V4F
#define V4G(n) virtual void g##n##_a(); virtual void g##n##_b(); virtual void g##n##_c(); virtual void g##n##_d();
    V4G(2) V4G(3) V4G(4) V4G(5) V4G(6)   // +0x20..+0x6C
    virtual void V_70();          // +0x70
    V4G(7) V4G(8) V4G(9)          // +0x74..+0xA4
    virtual void p41();           // +0xA4?  (slot 41 = byte 0xA4)
    virtual void V_A8(int a, float b, float c, float d);  // +0xA8
    virtual void p43();           // +0xAC
    virtual void p44();           // +0xB0
    virtual void V_B4(S595FC0Unit* p);                    // +0xB4
    virtual void p46();           // +0xB8
    virtual void p47();           // +0xBC
#undef V4G
};
#ifndef MATCHED_NATIVE
// WIP: single-tail goto form is 384 vs 341. Remaining diff: VC6 re-emits the
// +0x596075 start-time check inline at the loop back (13 bytes, ours 0x142)
// instead of jne to scan, plus all register roles rotate (ours this=edi,
// zero=ebx; original this=ebx, zero=edi). Tried while/for/do-while, break vs
// goto, and declaration orders.
WIP_FUNC(0x595FC0)
void S595DF0::Update_595FC0()
{
    float t = (float)((unsigned __int64)((S595FC0World*)owner_4)->time_10) * g_61e158;
    S595FC0Rec* r = (S595FC0Rec*)field_8;
    S595FC0Rec* pick = 0;
    if (r == 0)
        goto store;
    {
        unsigned char d = 8;
        do
        {
            if (pick == 0 && r->start_0 > field_10)
                pick = r;
            if (r->u1c != 0 && ((S595FC0UnitState*)r->u1c)->b48 >= d)
                r->u1c = 0;
            if (r->u24 != 0 && ((S595FC0UnitState*)r->u24)->b48 >= d)
                r->u24 = 0;
            r = r->next_2c;
        } while (r != 0);
    }
    if (pick == 0)
        goto store;
scan:
    if (pick->start_0 > t)
        goto store;
    switch (pick->kind_4)
    {
    case 0:
        if (pick->u1c != 0 && pick->u24 != 0)
            pick->u1c->V_B4(pick->u24);
        break;
    case 2:
    {
        S595FC0Player* pl = ((S595FC0World*)owner_4)->players_4c[pick->player_8];
        S595FC0Unit* unit = (S595FC0Unit*)pl->units_74[pick->id_6];
        if (unit != 0)
        {
            S595FC0Unit* found = unit->V_1C(pl, pick->a_c, pick->b_10, 0);
            S595FC0Rec* q = (S595FC0Rec*)field_8;
            if (q != 0)
            {
                do
                {
                    if (pick->s20 == q->s20)
                        q->u1c = found;
                    if (pick->s20 == q->s28)
                        q->u24 = found;
                    q = q->next_2c;
                } while (q != 0);
            }
        }
        break;
    }
    case 1:
        if (pick->u1c != 0)
            pick->u1c->V_A8(0, pick->a_c, pick->b_10, pick->c_14);
        break;
    case 3:
        if (pick->u1c != 0)
            pick->u1c->V_70();
        break;
    case 4:
        break;
    default:
        break;
    }
    pick = pick->next_2c;
    if (pick != 0)
        goto scan;
store:
    field_10 = t;
}
#endif
