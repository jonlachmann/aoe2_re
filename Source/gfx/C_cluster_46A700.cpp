#include "C_cluster_46A700.hpp"

MATCH_FUNC(0x46A260)
S46A260* S46A260::Init_46A260()
{
    field_0 = 0;
    sub_4.Init_469C60();
    sub_4.self_0 = &sub_4;
    sub_4.self_4 = &sub_4;
    return this;
}

// 0x46A280 — free every rank group of the circular list, then the sentinel.
extern void __cdecl sub_5F90B0(void* p);
class S46A260_46A280 {
public:
    int field_0;                  // +0x00
    C_cluster_469D80 sub_4;       // +0x04 sentinel (its dtor clears it)

    ~S46A260_46A280();
};
MATCH_FUNC(0x46A280)
S46A260_46A280::~S46A260_46A280()
{
    C_cluster_469D80* p = sub_4.self_0;
    while (p != &sub_4) {
        C_cluster_469D80* next = p->self_0;
        delete p;
        p = next;
    }
    field_0 = 0;
}

#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
static inline C_vt62D238* World() { return g_6645c4->field_41c; }
extern int __cdecl sub_465770(void* unit, void* target);   // free_gfx.cpp
extern void* __cdecl sub_5F8F60(int n);                    // operator new

// 0x46A300 — add unit id to the group for its rank against targetId,
// creating and appending a new group when none exists yet.
MATCH_FUNC(0x46A300)
int S46A260::Add_46A300(int id, int targetId)
{
    C_vt61CE24* u = World()->GetObject_5EA420(id);
    if (!u)
        return 0;
    int rank = sub_465770(u, World()->GetObject_5EA420(targetId));
    if (rank == -1)
        return 0;
    C_cluster_469D80* g = Find_46A500(rank);
    if (g)
        return g->Add_469CE0(id);
    C_cluster_469D80* mem = (C_cluster_469D80*)sub_5F8F60(0x1b8);
    C_cluster_469D80* n = mem ? mem->Init_469C60() : 0;
    if (!n)
        return 0;
    n->Add_469CE0(id);
    n->self_0 = &sub_4;
    n->self_4 = sub_4.self_4;
    sub_4.self_4->self_0 = n;
    sub_4.self_4 = n;
    field_0++;
    n->field_8 = rank;
    return 1;
}

// 0x46A3D0 — remove unit id from its rank group (all groups when the unit
// is gone).
MATCH_FUNC(0x46A3D0)
int S46A260::Remove_46A3D0(int a1, int id)
{
    C_vt61CE24* u = World()->GetObject_5EA420(id);
    if (!u) {
        for (C_cluster_469D80* p = sub_4.self_0; p != &sub_4; p = p->self_0) {
            if (p->Remove_469D80(a1, id) == 1)
                return 1;
        }
    } else {
        int rank = sub_465770(u, 0);
        if (rank != -1) {
            C_cluster_469D80* g = Find_46A500(rank);
            if (g)
                return g->Remove_469D80(a1, id);
        }
    }
    return 0;
}

// 0x46A460 — unlink and free every empty group.
MATCH_FUNC(0x46A460)
void S46A260::Prune_46A460()
{
    C_cluster_469D80* p = sub_4.self_0;
    while (p != &sub_4) {
        if (p->count_C > 0) {
            p = p->self_0;
        } else {
            C_cluster_469D80* next = p->self_0;
            p->self_4->self_0 = next;
            p->self_0->self_4 = p->self_4;
            delete p;
            field_0--;
            p = next;
        }
    }
}

MATCH_FUNC(0x46A4B0)
C_cluster_469D80* S46A260::GroupOf_46A4B0(int id)
{
    C_vt61CE24* u = World()->GetObject_5EA420(id);
    if (!u)
        return 0;
    int rank = sub_465770(u, 0);
    if (rank == -1)
        return 0;
    return Find_46A500(rank);
}

// 0x46A500 — group whose +8 rank equals rank (circular sentinel list).
MATCH_FUNC(0x46A500)
C_cluster_469D80* S46A260::Find_46A500(int rank)
{
    C_cluster_469D80* p = sub_4.self_0;
    for (; p != &sub_4; p = p->self_0) {
        if (p->field_8 == rank)
            return p;
    }
    return 0;
}

// 0x46A520 — group with the largest +0x1C radius (skipping +0x18 == 1
// groups unless all).
MATCH_FUNC(0x46A520)
C_cluster_469D80* S46A260::Best_46A520(int all)
{
    float best = -1.0f;
    C_cluster_469D80* res = 0;
    for (C_cluster_469D80* p = sub_4.self_0; p != &sub_4; p = p->self_0) {
        if (p->field_18 == 1 && !all)
            continue;
        if (p->Radius() > best) {
            best = *(float*)&p->field_1C;
            res = p;
        }
    }
    return res;
}

MATCH_FUNC(0x46A570)
void S46A260::Update_46A570()
{
    for (C_cluster_469D80* p = sub_4.self_0; p != &sub_4; p = p->self_0)
        p->Update_469E90();
}

extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x46A590)
void S46A260::Save_46A590(int fd)
{
    sub_4BEBD0(fd, this, 4);
    for (C_cluster_469D80* p = sub_4.self_0; p != &sub_4; p = p->self_0)
        p->Save_469F30(fd);
}

extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_6611fc;                     // data file version
MATCH_FUNC(0x46A5D0)
void S46A260::Load_46A5D0(int fd)
{
    if (g_6611fc >= 9.88f) {
        sub_4BE980(fd, this, 4);
        for (int i = 0; i < field_0; i++) {
            C_cluster_469D80* mem = (C_cluster_469D80*)sub_5F8F60(0x1b8);
            if (!mem)
                return;
            C_cluster_469D80* n = mem->Init_469C60();
            if (!n)
                return;
            n->self_0 = &sub_4;
            n->self_4 = sub_4.self_4;
            sub_4.self_4->self_0 = n;
            sub_4.self_4 = n;
            n->Load_469FE0(fd);
        }
    }
}

MATCH_FUNC(0x46A650)
void S46A650::Save_46A650(int fd)
{
    sub_4BEBD0(fd, &target_00, 4);
    sub_4BEBD0(fd, &field_04, 4);
    sub_4BEBD0(fd, pos_08, 12);
    sub_4BEBD0(fd, &range_14, 4);
    sub_4BEBD0(fd, &field_18, 4);
}

MATCH_FUNC(0x46A6A0)
void S46A650::Load_46A6A0(int fd)
{
    sub_4BE980(fd, &target_00, 4);
    sub_4BE980(fd, &field_04, 4);
    sub_4BE980(fd, pos_08, 12);
    if (g_6611fc >= 9.94f) {
        sub_4BE980(fd, &range_14, 4);
        sub_4BE980(fd, &field_18, 4);
    }
}

#ifndef MATCHED_NATIVE
// 0x46A700 — unit group (vtable 0x620A64) constructor: base 0x488160, then
// the +0x130 path list (0x469570), the +0x174 rank groups (0x46A260), the
// +0x340 saved formation (0x43F8B0), the +0x34C order record and the +0x370
// self-linked node, vtable, self pointers at +0xBC/+0xC0, flags +0xFC from
// the 0x620978 mask, and the +0x36C timer (0x472820).
// Layout notes (measured): the original's lea placement needs +0x10C..+0x12C
// and +0x368/+0x36C as inline-ctor subobjects, and the +0x174 ctor nothrow
// (no EH state 1 store before it).
extern unsigned g_620978;
class B46A700_488160 {
public:
    B46A700_488160();
    ~B46A700_488160();
    char pad_00[0xbc];
    void* self_bc;                // +0xBC
    void* self_c0;                // +0xC0
};
class M46A700_130 { public: M46A700_130(); ~M46A700_130(); char pad[0x44]; };
class M46A700_174 { public: __declspec(nothrow) M46A700_174(); ~M46A700_174(); char pad[0x1bc]; };
class M46A700_340 { public: M46A700_340(); ~M46A700_340(); int a, b, c; };
struct V46A700 {
    float x, y, z;
    V46A700() { x = 0; y = 0; z = 0; }
};
struct R46A700_34C {
    int target_00;                // +0x00
    int field_04;                 // +0x04
    V46A700 pos_08;               // +0x08
    R46A700_34C()
    {
        field_04 = -1;
        target_00 = -1;
        pos_08.x = 0;
        pos_08.y = 0;
        pos_08.z = 0;
    }
};
struct G46A700_10C {
    int f_10c, f_110, f_114, f_118, f_11c, f_120, f_124, f_128, f_12c;
    G46A700_10C()
    {
        f_10c = 0; f_110 = 0; f_114 = 0; f_118 = 0; f_11c = 0;
        f_120 = 0; f_124 = 0; f_128 = 0; f_12c = 0;
    }
};
struct G46A700_368 { int a0, a1; G46A700_368() { a0 = 0; a1 = 0; } };
struct N46A700_370 {
    int field_00;
    int field_04;
    int field_08;
    V46A700 pos_0c;
    int field_18;
    N46A700_370* next_1c;
    N46A700_370* prev_20;
    N46A700_370()
    {
        field_04 = -1;
        field_00 = -1;
        field_08 = 0;
        pos_0c.x = 0;
        pos_0c.y = 0;
        pos_0c.z = 0;
        field_18 = 0;
        next_1c = this;
        prev_20 = this;
    }
};
class C_vt620A64_46A700 : public B46A700_488160 {
public:
    C_vt620A64_46A700();
    void RandTimer_472820();
    int f_c4, f_c8, f_cc, f_d0, f_d4, f_d8, f_dc, f_e0, f_e4, f_e8, f_ec, f_f0, f_f4, f_f8;
    unsigned int f_fc;            // +0xFC flags
    int f_100, f_104, f_108;
    G46A700_10C g_10c;            // +0x10C
    M46A700_130 m_130;            // +0x130 path list
    M46A700_174 m_174;            // +0x174 rank groups
    int f_330, f_334, f_338, f_33c;
    M46A700_340 m_340;            // +0x340
    R46A700_34C r_34c;            // +0x34C
    int f_360, f_364;
    G46A700_368 g_368;            // +0x368
    N46A700_370 n_370;            // +0x370
    int f_394, f_398, f_39c, f_3a0, f_3a4;
    char pad_3a8[0x480 - 0x3a8];
    int f_480;                    // +0x480
};
MATCH_FUNC(0x46A700)
C_vt620A64_46A700::C_vt620A64_46A700()
    : f_c4(-1), f_c8(-1), f_cc(-1), f_d0(0), f_d4(0), f_d8(0), f_dc(0), f_e0(-1),
      f_e4(0), f_e8(0), f_ec(0), f_f0(0), f_f4(0), f_f8(0), f_fc(0), f_100(0), f_104(0),
      f_108(0), f_330(0), f_334(0), f_338(0), f_33c(-1), f_360(0), f_364(0),
      f_394(0), f_398(0), f_39c(0), f_3a0(0), f_3a4(0), f_480(0)
{
    *(int*)this = 0x620a64;
    self_bc = this;
    self_c0 = this;
    f_fc = 0;
    { unsigned int* p = &f_fc; *p |= g_620978; }
    n_370.next_1c = &n_370;
    n_370.prev_20 = &n_370;
    RandTimer_472820();
}
#endif
