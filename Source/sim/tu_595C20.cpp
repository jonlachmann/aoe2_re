// C_vt62B024 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt62B024.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>

// Scalar deleting destructor wrappers.

// 0x595E20 — destructor body: free the +0x08 chain (next at +0x2C) and
// reset the fields.
struct S595E20Node { char pad_00[0x2c]; int next_2c; };

// 0x595FC0 — advance every record of the +0x08 chain whose start time lies
// in (previous computed time, current computed time], clearing stale
// u1c/u24 references to objects in state >= 8 first.
extern float g_flt_0_001_61e158;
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
#include "engine-late/C_vt62D238.hpp"   // folded: S595FC0World
#include "vtable.h"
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
// 0x595C20 — load constructor: the header fields, then field_c records
// (calloc'd, chained through +0x2C) with their unit references resolved
// through the owning players' object lists (0x49AA90).
// The second lookup indexes the player list with p1 (the original's own bug:
// it tests p2 >= 0 but reads players_4c[p1]); wave 5 fixed that here.
// W8: `field_8 = 0` before the tail pointer (raises this' priority above the
// &r->s20 temp: ebx/ebp swap fixed) and a new-tail local stored before the
// link (`*t2 = 0; *tail = r; tail = t2;`, no named prev) fixed the last ecx/edx.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
class T595C20Objs { public: S595FC0Unit* Find_49AA90(int id); };
struct T595C20Player { char pad_00[0x78]; T595C20Objs* objs_78; };

// 0x595E70 — save: the three header fields, then each 0x30 record of the
// +0x08 block with its two unit references as owner player ids (-1 none).
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);
struct T595E70Owner { char pad_00[0x9c]; short id_9c; };
struct T595E70Unit { char pad_00[0xc]; T595E70Owner* owner_c; };

MATCH_FUNC(0x595C20)
C_vt62B024* C_vt62B024::Load_595C20(int fd, void* owner)
{
#ifndef MATCHED_NATIVE
    short p1;
    short p2;
    vtbl_0 = 0x62b024;
    sub_4BE980(fd, &field_c, 2);
    sub_4BE980(fd, &field_e, 2);
    sub_4BE980(fd, &field_10, 4);
    owner_4 = (RGE_Game_World*)owner;
    field_8 = 0;
    PTRINT* tail = &field_8;
    for (int i = 0; i < field_c; i++) {
        S595FC0Rec* r = (S595FC0Rec*)calloc_5F8FF0(1, 0x30);
        sub_4BE980(fd, &r->start_0, 4);
        sub_4BE980(fd, &r->kind_4, 1);
        sub_4BE980(fd, &r->id_6, 2);
        sub_4BE980(fd, &r->player_8, 1);
        sub_4BE980(fd, &r->a_c, 4);
        sub_4BE980(fd, &r->b_10, 4);
        sub_4BE980(fd, &r->c_14, 4);
        sub_4BE980(fd, &r->s18, 2);
        sub_4BE980(fd, &r->s20, 2);
        sub_4BE980(fd, &p1, 2);
        sub_4BE980(fd, &r->s28, 2);
        sub_4BE980(fd, &p2, 2);
        if (p1 >= 0 && owner_4)
            r->u1c = ((T595C20Player*)((S595FC0Player**)owner_4->players_4c)[p1])->objs_78->Find_49AA90(r->s20);
        else
            r->u1c = 0;
        if (p2 >= 0 && owner_4)
            r->u24 = ((T595C20Player*)((S595FC0Player**)owner_4->players_4c)[p1])->objs_78->Find_49AA90(r->s28);
        else
            r->u24 = 0;
        PTRINT* t2 = (PTRINT*)&r->next_2c;
        *t2 = 0;
        *tail = (PTRINT)r;
        tail = t2;
    }
#endif
    return this;
}

MATCH_FUNC(0x595DD0)
C_vt62B024* C_vt62B024::D_595DD0(int flags)
{
    Dtor_595E20();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x595DF0)
C_vt62B024* C_vt62B024::Init_595DF0(void* owner)
{
    owner_4 = (RGE_Game_World*)owner;
    SET_VTABLE(this, 62B024);
    field_8 = 0;
    field_c = 0;
    field_e = 0;
    field_10 = -1.0f;
    return this;
}

MATCH_FUNC(0x595E20)
void C_vt62B024::Dtor_595E20()
{
#ifndef MATCHED_NATIVE
    vtbl_0 = 0x62b024;
    while (field_8) {
        int next = ((S595E20Node*)field_8)->next_2c;
        free_5F90B0((void*)field_8);
        field_8 = next;
    }
    field_e = 0;
    field_10 = -1.0f;
    owner_4 = 0;
    field_c = 0;
#endif
}

MATCH_FUNC(0x595E70)
void C_vt62B024::Save_595E70(int fd)
{
#ifndef MATCHED_NATIVE
    sub_4BEBD0(fd, &field_c, 2);
    sub_4BEBD0(fd, &field_e, 2);
    sub_4BEBD0(fd, &field_10, 4);
    for (int i = 0; i < field_c; i++) {
        S595FC0Rec* r = &((S595FC0Rec*)field_8)[i];
        short p1;
        short p2;
        if (r->u1c)
            p1 = ((T595E70Unit*)r->u1c)->owner_c->id_9c;
        else
            p1 = -1;
        if (r->u24)
            p2 = ((T595E70Unit*)r->u24)->owner_c->id_9c;
        else
            p2 = -1;
        sub_4BEBD0(fd, &r->start_0, 4);
        sub_4BEBD0(fd, &r->kind_4, 1);
        sub_4BEBD0(fd, &r->id_6, 2);
        sub_4BEBD0(fd, &r->player_8, 1);
        sub_4BEBD0(fd, &r->a_c, 4);
        sub_4BEBD0(fd, &r->b_10, 4);
        sub_4BEBD0(fd, &r->c_14, 4);
        sub_4BEBD0(fd, &r->s18, 2);
        sub_4BEBD0(fd, &r->s20, 2);
        sub_4BEBD0(fd, &p1, 2);
        sub_4BEBD0(fd, &r->s28, 2);
        sub_4BEBD0(fd, &p2, 2);
    }
#endif
}

#ifndef MATCHED_NATIVE
// Jump table (5 entries): 0 attach V_B4, 1 spawn V_1C + relink, 2 V_A8,
// 3 none, 4 V_70 (wave 5 fixed the old 1/2/3 case mapping).
// WIP: single-tail goto form is 384 vs 341. Remaining diff: VC6 re-emits the
// +0x596075 start-time check inline at the loop back (13 bytes, ours 0x142)
// instead of jne to scan, plus this/zero swap (ours this=edi, zero=ebx;
// original this=ebx, zero=edi). `if (pick) while (1) { if (start > t) break;
// ...; pick = next; if (!pick) break; }` gets the loop shape exactly but VC6
// then duplicates the field_10 = t epilogue per exit (400 bytes); permute.py
// on that form: nothing.
// W8: `if (pick) do { if (start > t) break; ... } while (pick)`, a for loop with `goto store`,
// and `if (start <= t) { ... goto scan; }` all keep the re-emitted test (or duplicate the tail).
// W9-6: a flag loop `if (pick) { int go = 1; do { if (start > t) go = 0; else
// { switch..; pick = next; } } while (go && pick); }` gives the original loop
// shape exactly (VC6 threads the flag; same lever matched 0x4C1560), but then
// ebp is pushed late (after the pick guard) and the epilogue is duplicated:
// 68. Goto-free nesting: 74. this/zero swap: ralog prio this -50 vs #0 -54.
// WIP: 13 instructions differ (was 42; permute: split reassigned pick in loop into pick_s1). Left (W12, 8): re-emitted +0x596075 start-time check at loop back and this/zero swap.
// W12: `for (; pick != 0; pick = pick->next_2c) { if (pick->start_0 > t) break/goto store; ...}`
// gives the original's unrotated jne-to-test loop, but then the field_10 = t store is emitted per
// exit (3 copies, t loaded into ecx/edx/eax by the round robin so they never cross-jump; 48) and
// this/zero swap back (this=edi). do/while + break and while forms re-emit the test or duplicate too.
// The original's early `xor esi,esi` (pick = 0 before the r == 0 test) is also not reproduced.
// close-WIP 2026-12-18: for/while + break loops (50; 3 epilogue copies with t in ecx/edx/eax), `if (r) do..while`
// without the r == 0 goto, pick direct or via pick_s1, with for/while/goto scan (49/49/50/48/7): no drop.
// 2026-12-22 wave 9 (7): `pick = 0; if (r != 0) { do .. while (r); }` (no `goto store`) gives the original's
// early `xor esi,esi` (pick = 0 in the entry block, the r == 0 edge threaded past the pick test) but this/#0
// swap (this -53 > #0 -55, ralog; 48 with goto scan, do-while, for, while(1)); pick_s1 inside the if: back to 7.
// 2026-12-23 wave 11 (7): `for (; pick; pick = next) { if (start > t) break; .. }` after a plain first loop has the original's
// layout; what is left there (40..49) is this/#0 (prio -50 vs -54) and one `field_10 = t` copy per conditional exit, whose
// picks are 1 apart so they do not merge. ~400 exit/flag/inline spellings of both loops: none merges them and swaps this/#0.
// 2026-12-23 wave 12 (7): written blind first, same logic. 750 pairs of scan and event loop forms, single `field_10 = t`. Nearest
// (39, 26 masked): plain for scan, then `int go = 1; if (pick) do { if (start > t) go = 0; else {..} } while (pick && go);`:
// this in ebx, zero in edi and the scan as in the original, but `go` stays in memory and the epilogue is doubled.
// 2026-12-23 wave 12, agent K (7): with both loops as plain `for` and a tail that is more than a store (`if (field_10 != t) ..`, a
// compare the original lacks, or a float copy) the layout is exact with one exit (39 / 32); this/#0 stay swapped. 15000 bodies.
// 2026-12-23 wave 12, agent V (7): the loops are two plain `for` loops (`break` on start > t; 49 as written). Two decisions
// are left: this (-44) must colour after #0 (-54), and the tail must not be copied per exit. A tail with a second statement is
// not copied and brings this to -52. With `field_10 = t; field_8 = 0;` and this forced to -60 the distance is 1, the added
// store itself. So the original's tail had one more operation that leaves no code. 720 loop forms and 60 tails: not found.
WIP_FUNC(0x595FC0)
void C_vt62B024::Update_595FC0()
{
    float t = (float)((unsigned __int64)owner_4->world_time_10) * g_flt_0_001_61e158;
    S595FC0Rec* r = (S595FC0Rec*)field_8;
    S595FC0Rec* pick = 0;
    if (r == 0)
        goto store;
    {
        unsigned char d = 8;
        S595FC0Rec* pick_s1 = pick;
        do
        {
            if (pick_s1 == 0 && r->start_0 > field_10)
                pick_s1 = r;
            if (r->u1c != 0 && ((S595FC0UnitState*)r->u1c)->b48 >= d)
                r->u1c = 0;
            if (r->u24 != 0 && ((S595FC0UnitState*)r->u24)->b48 >= d)
                r->u24 = 0;
            r = r->next_2c;
        } while (r != 0);
        pick = pick_s1;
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
    case 1:
    {
        S595FC0Player* pl = ((S595FC0Player**)owner_4->players_4c)[pick->player_8];
        S595FC0Unit* unit = pl->units_74[pick->id_6];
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
    case 2:
        if (pick->u1c != 0)
            pick->u1c->V_A8(0, pick->a_c, pick->b_10, pick->c_14);
        break;
    case 4:
        if (pick->u1c != 0)
            pick->u1c->V_70();
        break;
    }
    pick = pick->next_2c;
    if (pick != 0)
        goto scan;
store:
    field_10 = t;
}
#endif
