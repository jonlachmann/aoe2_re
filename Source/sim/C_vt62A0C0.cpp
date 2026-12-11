#include "C_vt62A0C0.hpp"
#include "C_cluster_411D20.hpp"
#include <math.h>

#ifndef MATCHED_NATIVE
class C_vt62A0C0_584C90 : public C_cluster_411D20 {
public:
    C_vt62A0C0_584C90(int a, int b);
    virtual void vslot_00();
};

// 0x584C90 — C_vt62A0C0 constructor: 37-entry type table.
MATCH_FUNC(0x584C90)
C_vt62A0C0_584C90::C_vt62A0C0_584C90(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0x25;
    types_160 = new int[0x25];
    if (types_160) {
        types_160[0] = 3;
        types_160[1] = 7;
        types_160[2] = 8;
        types_160[3] = 9;
        types_160[4] = 0xa;
        types_160[5] = 0xf;
        types_160[6] = 0x11;
        types_160[7] = 0x12;
        types_160[8] = 0x20;
        types_160[9] = 0x21;
        types_160[10] = 0x1b;
        types_160[11] = 0x31;
        types_160[12] = 0x27;
        types_160[13] = 0x34;
        types_160[14] = 0x3a;
        types_160[15] = 0;
        types_160[16] = 4;
        types_160[17] = 0x1a;
        types_160[18] = 0x18;
        types_160[19] = 6;
        types_160[20] = 0x23;
        types_160[21] = 0x19;
        types_160[22] = 0xc;
        types_160[23] = 0x17;
        types_160[24] = 0x24;
        types_160[25] = 0x1c;
        types_160[26] = 0x16;
        types_160[27] = 0x2c;
        types_160[28] = 0x2e;
        types_160[29] = 0x2d;
        types_160[30] = 0x2f;
        types_160[31] = 0x32;
        types_160[32] = 0x34;
        types_160[33] = 0x37;
        types_160[34] = 0x38;
        types_160[35] = 0x39;
        types_160[36] = 0x13;
    }
    f169 = 0;
}
#endif


// 0x584EF0 — slot 9: unit classes this expert handles (7-10, 0xF, 0x20).
MATCH_FUNC(0x584EF0)
int C_vt62A0C0::Handles_584EF0(int cls)
{
    if (cls == 7 || cls == 9 || cls == 0xa || cls == 0xf || cls == 8 || cls == 0x20)
        return 1;
    return 0;
}

// 0x584F20 — slot 22: order object id; classes 9/0xA/0xF through slot 24,
// the rest through the base 0x4157E0.
struct Type584F20 { char pad_00[0x16]; short f16; };
struct Obj584F20 {
    char pad_00[8];
    Type584F20* type_8;           // +0x08
    char pad_0c[0x38 - 0xc];
    float x_38, y_3c, z_40;       // +0x38
};
struct Tbl584F20 { Obj584F20* Find_5EA420(int id); };
struct Info584F20 { char pad_00[0x8c]; Tbl584F20* table_8c; };
struct Unit584F20 {
    char pad_00[0xc];
    Info584F20* info_c;           // +0x0C
    int M_537DE0(int id, int a2);
};
MATCH_FUNC(0x584F20)
int C_vt62A0C0::Order_584F20(int id, int a2)
{
#ifndef MATCHED_NATIVE
    Obj584F20* o = unit_04->info_c->table_8c->Find_5EA420(id);
    if (!o)
        return 0;
    int c = o->type_8->f16;
    if (c == 9 || c == 0xa || c == 0xf)
        return slot_24(id, a2);
    return Base_4157E0(id, a2);
#else
    return 0;
#endif
}

MATCH_FUNC(0x584F80)
int __stdcall C_vt62A0C0::M_584F80(char* p)
{
    if (p == 0)
        return 0;
    char* o = *(char**)(p + 8);
    short id = *(short*)(o + 0x16);
    if (id == 1 || id == 0x2a)
        return 0;
    return 1;
}

// 0x584FB0 — slot 10: unit types this expert handles (0x2C1, 0x2C5, 0x2C9).
MATCH_FUNC(0x584FB0)
int C_vt62A0C0::HandlesType_584FB0(int type)
{
    if (type == 0x2c1 || type == 0x2c5 || type == 0x2c9)
        return 1;
    return 0;
}

// 0x584FE0 — slot 47: group of a unit class, -1 if none.
MATCH_FUNC(0x584FE0)
int C_vt62A0C0::Group_584FE0(int cls)
{
    switch (cls) {
    case 7:
        return 1;
    case 0x20:
        return 4;
    case 8:
        return 3;
    case 0xf:
        return 0;
    case 5: case 0x1f: case 0x21:
        return 2;
    }
    return -1;
}

// 0x585060 — slot 53 (notify). 0x200 (transport types 0x7A/0xD8 on task
// 0x265, player active): step away from the target, averaged with every
// tracked id (slot +0x9C). 0x20F (random against the player's +0x16C4):
// record the attacker and answer the attack by order / task. 0x1F9/0x1FA:
// the task finished. 0x1FB/0x1FC/0x202: retry the 0x265 / 0x278 / 0x261 /
// 0x25A / 0x25D task or drop it. The rest go to the base handler 0x417A40.
// WIP: full size, layout identical; only scratch-register rotation left (vptr loads
// eax<->edx): 0x278 branch V_3C (orig edx), the shared done block (V_54 orig eax,
// V_1C orig edx) and the 0x261 V_BC (orig eax). Tried switch(task_30) (jump table),
// duplicated drop/none tails (no merge), permute.py 5x48 (no gain).
#ifndef MATCHED_NATIVE
struct S585060Note { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
struct T585060Type { char pad_00[0x10]; short id_10; char pad_12[0x16 - 0x12]; short class_16; };
class T585060Owner;
struct T585060Obj {
    char pad_00[4];
    int id_4;                     // +0x04
    T585060Type* type_8;          // +0x08
    T585060Owner* owner_c;        // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[0x48 - 0x44];
    unsigned char state_48;       // +0x48
};
class T585060World { public: T585060Obj* Find_5EA420(int id); };
class T585060Owner {
public:
#define S585060(n) virtual void s##n();
#define S585060x8(n) S585060(n##0) S585060(n##1) S585060(n##2) S585060(n##3) S585060(n##4) \
    S585060(n##5) S585060(n##6) S585060(n##7)
    S585060x8(a) S585060x8(b) S585060x8(c) S585060x8(d) S585060x8(e) S585060x8(f) S585060x8(g)
    S585060x8(h) S585060(i0) S585060(i1) S585060(i2) S585060(i3) S585060(i4) S585060(i5)
    S585060(i6)
    virtual void Notify_11C(int a, int b, int type, int c, int d, int e);   // +0x11C
    char pad_04[0x8c - 4];
    T585060World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
    char pad_a0[0x16c4 - 0xa0];
    unsigned char f16c4;          // +0x16C4
    int F_48F970();
};
// local view kept: the expert's unit (+0x04) is only modelled as Unit584F20, which has no
// vptr; this body needs its +0x108..+0x1BC slots.
class T585060Unit {
public:
    S585060x8(m) S585060x8(n) S585060x8(o) S585060x8(p) S585060x8(q) S585060x8(r) S585060x8(s)
    S585060x8(t) S585060(u0) S585060(u1)
    virtual void V_108(int f);    // +0x108
    S585060(u3)
    virtual float V_110();        // +0x110
    S585060(u5) S585060(u6) S585060(u7) S585060(v0) S585060(v1)
    virtual float V_128();        // +0x128
    S585060(v7) S585060x8(w)
    virtual char V_150();         // +0x150
    S585060(y0) S585060(y1) S585060(y2) S585060(y3) S585060(y4) S585060(y5) S585060(y6)
    virtual void Notify_170(int a, int b, int type, int c, int d, int e);   // +0x170
    S585060x8(z) S585060x8(A) S585060(B0) S585060(B1)
    virtual int V_1BC(int id, float r, int a, int b, int c, int d);   // +0x1BC
#undef S585060x8
#undef S585060
    int id_4;                     // +0x04
    T585060Type* type_8;          // +0x08
    T585060Owner* owner_c;        // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float Dist_52B460(T585060Obj* o);
};
extern "C" int __cdecl rand_5FCA45();
#define U_585060 ((T585060Unit*)unit_04)
WIP_FUNC(0x585060)
int C_vt62A0C0::Notify_585060(S585060Note* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x200: {
        if (!U_585060->owner_c->F_48F970())
            goto dflt;
        short id = U_585060->type_8->id_10;
        if (id != 0x7a && id != 0xd8)
            goto dflt;
        if (task_30 != 0x265)
            break;
        T585060Obj* o = U_585060->owner_c->world_8c->Find_5EA420(target_34);
        if (!o || o->state_48 > 2)
            goto dflt;
        float r = U_585060->V_128();
        float gap = r - U_585060->Dist_52B460(o);
        if (gap < 1.0f)
            goto dflt;
        float dx = o->x_38 - U_585060->x_38;
        float dy = o->y_3c - U_585060->y_3c;
        V_10(U_585060->id_4, 0x2c9, target_34, -1, f3c, f40, f44, f48, 0, 1, f2c);
        for (int i = 0; i < num_a0; i++) {
            if (At(i) != target_34) {
                T585060Obj* q = U_585060->owner_c->world_8c->Find_5EA420(At(i));
                if (q) {
                    dx += q->x_38 - U_585060->x_38;
                    dy += q->y_3c - U_585060->y_3c;
                }
            }
        }
        float len = (float)sqrt(dy * dy + dx * dx);
        float ax = -(dx / len * gap);
        float nx = ax + U_585060->x_38;
        float ay = -(dy / len * gap);
        float ny = ay + U_585060->y_3c;
        if (V_9C(nx, ny, U_585060->z_40, 0, 1) == 1)
            return 3;
        break;
    }
    case 0x20f:
        if (U_585060->owner_c->f16c4 > rand_5FCA45() * 100 / 0x7fff)
            goto ret2;
    case 0x1f4: {
        F_413580(n);
        if (n->p2_10 <= 0) {
            U_585060->owner_c->Notify_11C(U_585060->id_4, U_585060->id_4, 0x209, n->caller_0, 0, 0);
            F_419700(t);
            return 4;
        }
        T585060Obj* a = Lookup_419790(n->caller_0);
        T585060Obj* b = Lookup_419790(target_34);
        if (!a)
            goto ret2;
        if (U_585060->owner_c->F_48F970())
            V_20(U_585060->x_38, U_585060->y_3c, 1);
        U_585060->owner_c->Notify_11C(U_585060->id_4, U_585060->id_4, 0x201, n->caller_0, 0, 0);
        if (U_585060->owner_c->F_48F970() == 1)
            goto ret2;
        if (!Contains(n->caller_0) && !U_585060->owner_c->F_48F970() && target_34 != n->caller_0)
            F_417250(n->caller_0);
        AddUnique(n->caller_0);
        U_585060->V_108(1);
        float w = U_585060->V_110();
        int c = (unsigned char)U_585060->V_150();
        if ((order_28 == 0x2c6 || order_28 == 0x2cd) && w > 0.0f)
            break;
        if (order_28 == 0x2bc)
            break;
        if (order_28 == 0x2c9 && c == 0xc && b && b->type_8->class_16 == 0xa
            && !a->owner_c->id_9c)
            break;
        if (order_28 == 0x2ce)
            break;
        if (order_28 == 0x2c9 && c == 0xf)
            break;
        if (!a->owner_c->id_9c) {
            if (order_28 != -1 && a->id_4 != target_34) {
                V_10(U_585060->id_4, order_28, target_34, -1, f3c, f40, f44, f48, 0, 0, f2c);
                order_28 = 0x2bc;
                f2c = 0x64;
                V_58(n->caller_0, 1);
                f168 = 1;
                return 3;
            }
            V_58(n->caller_0, 1);
            return 3;
        }
        if (task_30 != 0x262 || w == 0.0f) {
            V_10(U_585060->id_4, order_28, target_34, -1, f3c, f40, f44, f48, 0, 0, f2c);
            slot_21(1);
            V_E8(1);
        }
        return 3;
    }
    case 0x1f9:
    case 0x1fa:
        if (task_30 != n->p1_c)
            goto ret2;
        goto done;
    case 0x1fb:
    case 0x1fc:
    case 0x202: {
        int id, r;
        if (task_30 == 0x258)
            goto dflt;
        if (task_30 == 0x265) {
            id = f38;
            if (id == -1) {
                id = f5c;
                if (id == -1) {
                    id = n->p2_10;
                    if (id == -1)
                        goto done;
                }
            }
            r = V_BC(id);
            if (r != -1) {
                if (r == 0)
                    r = V_40(0, n->p3_14, 2, 0);
                else
                    r = V_40(r, n->p3_14, -1, 0);
            } else if (id == 0x31)
                r = V_3C(id, -1, -1, -1, 1, 0);
            else
                r = V_3C(id, -1, -1, -1, -1, 0);
            if (r == -1)
                goto none;
            if (slot_24(r, 1) == 1)
                return 3;
            goto drop;
        }
        if (task_30 == 0x278) {
            r = V_3C(0x3a, -1, 2, -1, -1, 0);
            if (r == -1)
                goto none;
            if (V_E4(r, 1) == 1)
                return 3;
            goto drop;
        }
        if (task_30 == 0x261) {
            id = f38;
            if (id == -1) {
                id = f5c;
                if (id == -1) {
                    id = n->p2_10;
                    if (id == -1) {
                    done:
                        F_416D20();
                        slot_21(1);
                        V_1C(n);
                    ret2:
                        return 2;
                    }
                }
            }
            r = V_BC(id);
            if (r != -1)
                r = V_40(r, n->p3_14, -1, 0);
            else if (n->p2_10 != 0x31)
                r = V_3C(id, -1, -1, -1, -1, 0);
            else
                r = V_3C(id, -1, -1, 0x32, 1, 0);
            if (r != -1) {
                if (V_64(r, 1) == 1)
                    return 3;
            drop:
                F_416D20();
                slot_21(1);
                V_1C(n);
            } else {
            none:
                if (U_585060->owner_c->F_48F970() == 1) {
                again:
                    F_416D20();
                    slot_21(1);
                    V_1C(n);
                }
            }
        tail:
            if (n->type_8 == 0x202)
                break;
            if (task_30 == 0x278)
                return 2;
            goto final;
        }
        if (task_30 == 0x25a) {
            int ids[5];
            int d[5];
            ids[0] = V_3C(3, 3, 0, -1, -1, &d[0]);
            ids[1] = V_3C(0x1b, 3, 0, -1, -1, &d[1]);
            ids[2] = V_3C(0x27, 3, 0, -1, -1, &d[2]);
            ids[3] = V_3C(0x34, 3, 0, -1, -1, &d[3]);
            ids[4] = V_3C(0x31, 3, 0, -1, -1, &d[4]);
            int best = -1;
            int bd = 9999;
            for (int k = 0; k < 5; k++) {
                if (ids[k] != -1 && d[k] < bd) {
                    best = ids[k];
                    bd = d[k];
                }
            }
            if (best != -1 && U_585060->V_1BC(best, 0.1f, 0, -1, -1, 0) == 1) {
                if (V_74(best, 1) == 1)
                    return 3;
            } else {
                T585060Obj* o = Lookup_419790(target_34);
                if (o && U_585060->Dist_52B460(o) > 4.0f)
                    V_8C(f3c, f40, f44, 1.0f, 1, 0);
            }
            if (U_585060->owner_c->F_48F970())
                U_585060->Notify_170(U_585060->id_4, U_585060->id_4, 0x1fa, 0x25a, 0, 0);
            goto tail;
        }
        if (task_30 == 0x25d) {
            int x, y;
            if (V_44(&x, &y, 1) == 1) {
                F_4156B0(x, y);
                if (V_7C(x, y, 1))
                    return 3;
            }
            goto again;
        }
        goto tail;
    final:
        F_416D20();
        slot_21(1);
        V_1C(n);
        break;
    }
    default:
        goto dflt;
    }
    return 2;
dflt:
    return Notify_417A40(n, t);
}
#undef U_585060
#endif

MATCH_FUNC(0x589AE0)
int C_vt62A0C0::M_589AE0(int unused)
{
    (void)unused;
    return 5;
}

void __cdecl sub_4BE980(int fd, char* buf, int n);

// 0x4C-byte record (ctor 0x589AF0, load 0x589B70).
class T589B70Rec {
public:
    short kind_00;                // +0x00
    short field_02;               // +0x02
    char field_04;                // +0x04
    char pad_05;
    short field_06;               // +0x06
    short field_08;               // +0x08
    short field_0a;               // +0x0A
    char field_0c;                // +0x0C
    char field_0d;                // +0x0D
    short field_0e;               // +0x0E
    char field_10;                // +0x10
    char field_11;                // +0x11
    char field_12;                // +0x12
    char pad_13;
    short field_14;               // +0x14
    short field_16;               // +0x16
    short field_18;               // +0x18
    short field_1a;               // +0x1A
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    char field_28;                // +0x28
    char pad_29[3];
    int field_2c;                 // +0x2C
    short field_30;               // +0x30
    short field_32;               // +0x32
    void* ref_34;                 // +0x34
    void* ref_38;                 // +0x38
    void* ref_3c;                 // +0x3C
    void* ref_40;                 // +0x40
    void* ref_44;                 // +0x44
    void* ref_48;                 // +0x48

    T589B70Rec* Init_589AF0(short id);
    void Load_589B70(int fd, void** tab_a, void** tab_b);
    void LoadText_589D90(void* f, void** tab_a, void** tab_b);
    void Save_589F20(int fd);
};

extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);

// 0x589AF0 — record constructor: kind 1, id, everything else cleared (-1 ids).
MATCH_FUNC(0x589AF0)
T589B70Rec* T589B70Rec::Init_589AF0(short id)
{
    field_02 = id;
    kind_00 = 1;
    field_04 = 0;
    field_06 = 0;
    field_08 = 0;
    field_0a = 0;
    field_0e = -1;
    field_14 = -1;
    field_16 = -1;
    field_18 = -1;
    field_1a = -1;
    field_1c = 0;
    field_20 = 0;
    field_24 = 0;
    field_28 = 0;
    field_2c = 0;
    field_0c = 0;
    field_0d = 0;
    field_30 = 0;
    field_32 = 0;
    field_10 = 0;
    field_11 = 0;
    field_12 = 0;
    ref_34 = 0;
    ref_38 = 0;
    ref_3c = 0;
    ref_40 = 0;
    ref_44 = 0;
    ref_48 = 0;
    return this;
}

// 0x589B70 — read the record from the cached file fd field by field (0x4BE980),
// then six short ids resolved through tab_a (+0x34..+0x40) and tab_b
// (+0x44, +0x48); id -1 gives null. The record has no vtable: it is the
// 0x4C-byte entry next to C_vt62A0C0 (ctor 0x589AF0), not that class.
MATCH_FUNC(0x589B70)
void T589B70Rec::Load_589B70(int fd, void** tab_a, void** tab_b)
{
    short id;
    sub_4BE980(fd, (char*)&field_02, 2);
    sub_4BE980(fd, (char*)&field_04, 1);
    sub_4BE980(fd, (char*)&field_06, 2);
    sub_4BE980(fd, (char*)&field_08, 2);
    sub_4BE980(fd, (char*)&field_0a, 2);
    sub_4BE980(fd, (char*)&field_0e, 2);
    sub_4BE980(fd, (char*)&field_14, 2);
    sub_4BE980(fd, (char*)&field_16, 2);
    sub_4BE980(fd, (char*)&field_18, 2);
    sub_4BE980(fd, (char*)&field_1a, 2);
    sub_4BE980(fd, (char*)&field_1c, 4);
    sub_4BE980(fd, (char*)&field_20, 4);
    sub_4BE980(fd, (char*)&field_24, 4);
    sub_4BE980(fd, (char*)&field_28, 1);
    sub_4BE980(fd, (char*)&field_2c, 4);
    sub_4BE980(fd, (char*)&field_0c, 1);
    sub_4BE980(fd, (char*)&field_0d, 1);
    sub_4BE980(fd, (char*)&field_30, 2);
    sub_4BE980(fd, (char*)&field_32, 2);
    sub_4BE980(fd, (char*)&field_10, 1);
    sub_4BE980(fd, (char*)&field_11, 1);
    sub_4BE980(fd, (char*)&field_12, 1);
    sub_4BE980(fd, (char*)&id, 2);
    ref_34 = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_38 = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_3c = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_40 = (id == -1) ? 0 : tab_a[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_44 = (id == -1) ? 0 : tab_b[id];
    sub_4BE980(fd, (char*)&id, 2);
    ref_48 = (id == -1) ? 0 : tab_b[id];
}

// 0x589D90 — text form of 0x589B70: one fscanf line ("%hd ... %f ...", 28
// fields; byte fields go through short temps), then the six ids resolved.
MATCH_FUNC(0x589D90)
void T589B70Rec::LoadText_589D90(void* f, void** tab_a, void** tab_b)
{
    short b04, b0c, b0d, b28, b10, b11, b12;
    short i0, i1, i2, i3, i4, i5;
    fscanf_5FE1FC(f, "%hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %f %f %f %hd %f %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd %hd",
        &field_02, &b04, &field_06, &field_08,
        &field_0a, &field_0e, &field_14, &field_16, &field_18, &field_1a,
        &field_1c, &field_20, &field_24, &b28, &field_2c, &b0c, &b0d,
        &field_30, &field_32, &b10, &b11, &b12,
        &i0, &i1, &i2, &i3, &i4, &i5);
    field_04 = (char)b04;
    field_0c = (char)b0c;
    field_0d = (char)b0d;
    field_28 = (char)b28;
    field_10 = (char)b10;
    field_11 = (char)b11;
    field_12 = (char)b12;
    ref_34 = (i0 == -1) ? 0 : tab_a[i0];
    ref_38 = (i1 == -1) ? 0 : tab_a[i1];
    ref_3c = (i2 == -1) ? 0 : tab_a[i2];
    ref_40 = (i3 == -1) ? 0 : tab_a[i3];
    ref_44 = (i4 == -1) ? 0 : tab_b[i4];
    ref_48 = (i5 == -1) ? 0 : tab_b[i5];
}

// 0x589F20 — write the record (0x4BEBD0) field by field in load order, then
// the six refs as ids (+0x72 on the first four, +0x0C on the last two; -1 = null).
MATCH_FUNC(0x589F20)
void T589B70Rec::Save_589F20(int fd)
{
    short id;
    sub_4BEBD0(fd, &kind_00, 2);
    sub_4BEBD0(fd, &field_02, 2);
    sub_4BEBD0(fd, &field_04, 1);
    sub_4BEBD0(fd, &field_06, 2);
    sub_4BEBD0(fd, &field_08, 2);
    sub_4BEBD0(fd, &field_0a, 2);
    sub_4BEBD0(fd, &field_0e, 2);
    sub_4BEBD0(fd, &field_14, 2);
    sub_4BEBD0(fd, &field_16, 2);
    sub_4BEBD0(fd, &field_18, 2);
    sub_4BEBD0(fd, &field_1a, 2);
    sub_4BEBD0(fd, &field_1c, 4);
    sub_4BEBD0(fd, &field_20, 4);
    sub_4BEBD0(fd, &field_24, 4);
    sub_4BEBD0(fd, &field_28, 1);
    sub_4BEBD0(fd, &field_2c, 4);
    sub_4BEBD0(fd, &field_0c, 1);
    sub_4BEBD0(fd, &field_0d, 1);
    sub_4BEBD0(fd, &field_30, 2);
    sub_4BEBD0(fd, &field_32, 2);
    sub_4BEBD0(fd, &field_10, 1);
    sub_4BEBD0(fd, &field_11, 1);
    sub_4BEBD0(fd, &field_12, 1);
    id = (ref_34 == 0) ? -1 : *(short*)((char*)ref_34 + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (ref_38 == 0) ? -1 : *(short*)((char*)ref_38 + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (ref_3c == 0) ? -1 : *(short*)((char*)ref_3c + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (ref_40 == 0) ? -1 : *(short*)((char*)ref_40 + 0x72);
    sub_4BEBD0(fd, &id, 2);
    id = (ref_44 == 0) ? -1 : *(short*)((char*)ref_44 + 0xc);
    sub_4BEBD0(fd, &id, 2);
    id = (ref_48 == 0) ? -1 : *(short*)((char*)ref_48 + 0xc);
    sub_4BEBD0(fd, &id, 2);
}

// 0x585BB0 — slot 57: take over object id (unless the 0x278 task is already
// set and a2 is 0): when the unit accepts it (0x537DE0), switch to task 0x278
// and record the object's class and position (or -1 / origin if it is gone).
MATCH_FUNC(0x585BB0)
int C_vt62A0C0::Take_585BB0(int id, int a2)
{
#ifndef MATCHED_NATIVE
    if ((a2 != 0 || task_30 != 0x278) && unit_04->M_537DE0(id, a2) == 1) {
        Obj584F20* o = unit_04->info_c->table_8c->Find_5EA420(id);
        SetTask_412BF0(0x278);
        if (!o)
            Note_416DA0(id, -1, 0.0f, 0.0f, 0.0f);
        else
            Note_416DA0(id, o->type_8->f16, o->x_38, o->y_3c, o->z_40);
        return 1;
    }
#endif
    return 0;
}

// 0x585C50 — slot 58: with no task yet (or a forced a), board the nearest
// transport within 10 (class 0x6D, then 0x34) that has room: unit +0x180 =
// 0x2D and order it in (+0x308); otherwise the base 0x416610.
#ifndef MATCHED_NATIVE
class T585C50Unit;
class T585C50Objs {
public:
    T585C50Unit* Find_49A920(int type, float x, float y, int a, int b, void* self);
    T585C50Unit* Find_49AAD0(int type, float x, float y, int a, int b, void* self);
};
struct T585C50Owner {
    char pad_00[0x78];
    T585C50Objs* objs_78;         // +0x78
    char pad_7c[0x9c - 0x7c];
    int id_9c;                    // +0x9C
    int M_48F970();
};
struct T585C50Type { char pad_00[0x30]; unsigned char cap_30; };
struct T585C50Load { int f0; int count_4; };
// local view kept: the expert's unit (+0x04) is only modelled as Unit584F20, which has no
// vptr; this call needs the +0x308 order slot and the transport fields.
class T585C50Unit {
public:
#define S585C50(n) virtual void s##n();
#define S585C50x8(n) S585C50(n##0) S585C50(n##1) S585C50(n##2) S585C50(n##3) S585C50(n##4) \
    S585C50(n##5) S585C50(n##6) S585C50(n##7)
    S585C50x8(a) S585C50x8(b) S585C50x8(c) S585C50x8(d) S585C50x8(e) S585C50x8(f) S585C50x8(g)
    S585C50x8(h) S585C50x8(i) S585C50x8(j) S585C50x8(k) S585C50x8(l) S585C50x8(m) S585C50x8(n)
    S585C50x8(o) S585C50x8(p) S585C50x8(q) S585C50x8(r) S585C50x8(s) S585C50x8(t) S585C50x8(u)
    S585C50x8(v) S585C50x8(w) S585C50x8(x) S585C50(y0) S585C50(y1)
#undef S585C50x8
#undef S585C50
    virtual void Order_308(void* t, float x, float y, float z, int a, int b);   // +0x308
    char pad_04[4];
    T585C50Type* type_8;          // +0x08
    T585C50Owner* owner_c;        // +0x0C
    char pad_10[0x24 - 0x10];
    T585C50Load* load_24;         // +0x24
    char pad_28[0x38 - 0x28];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[0x180 - 0x44];
    int f180;                     // +0x180
};
#endif
MATCH_FUNC(0x585C50)
int C_vt62A0C0::Board_585C50(int a)
{
#ifndef MATCHED_NATIVE
    if (((T585C50Unit*)unit_04)->owner_c->M_48F970()) {
        if ((f169 == 2 || f169 == 3) && ((T585C50Unit*)unit_04)->owner_c->id_9c != 0)
            return 0;
        if (a == 0 && task_30 != -1)
            return 0;
        float best = 10.0f;
        T585C50Unit* pick = 0;
        T585C50Unit* o = ((T585C50Unit*)unit_04)->owner_c->objs_78->Find_49A920(
            0x6d, ((T585C50Unit*)unit_04)->x_38, ((T585C50Unit*)unit_04)->y_3c, 1, 2, unit_04);
        if (o) {
            float dx = o->x_38 - ((T585C50Unit*)unit_04)->x_38;
            float dy = o->y_3c - ((T585C50Unit*)unit_04)->y_3c;
            float d = (float)sqrt(dy * dy + dx * dx);
            if (d < 10.0f) {
                best = d;
                pick = o;
            }
        }
        o = ((T585C50Unit*)unit_04)->owner_c->objs_78->Find_49AAD0(
            0x34, ((T585C50Unit*)unit_04)->x_38, ((T585C50Unit*)unit_04)->y_3c, 1, 2, unit_04);
        if (o) {
            float dx = o->x_38 - ((T585C50Unit*)unit_04)->x_38;
            float dy = o->y_3c - ((T585C50Unit*)unit_04)->y_3c;
            float d = (float)sqrt(dy * dy + dx * dx);
            if (d < best)
                pick = o;
        }
        int load = (pick && pick->load_24) ? pick->load_24->count_4 : 0;
        if (pick && pick->type_8->cap_30 > load) {
            ((T585C50Unit*)unit_04)->f180 = 0x2d;
            ((T585C50Unit*)unit_04)->Order_308(pick, pick->x_38, pick->y_3c, pick->z_40, 1, 3);
            return 1;
        }
    }
#endif
    return Base_416610(a, -1);
}

MATCH_FUNC(0x585DC0)
int C_vt62A0C0::M_585DC0()
{
    if (*(int*)((char*)this + 0x28) == 0x2bc &&
        *(int*)((char*)this + 0x34) == -1)
        slot_21(0);
    return 9;
}
