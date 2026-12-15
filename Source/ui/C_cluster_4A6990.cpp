// C_cluster_4A6990 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_4A6990.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4 (world list at +0x41C)
#include "engine-late/C_vt62D238.hpp"   // game world (path list)

extern void __cdecl sub_5F90B0(void* p);
extern void __cdecl sub_4A6990();
extern int g_6221bc[32];       // 0x6221BC bit-mask table indexed by category

// 0x4A6930 — constructor of the S4A6990 list holder below (same +0x14/+0x24
// = -1, +0x2C = 10 defaults as the 0x4A6990 reset), stamping a running id.
extern int g_66f63c;
// Both +0x30 stores survive in the original and the counter bump is
// load/inc/store rather than `inc [mem]`: a volatile field_30 reproduces both
// (dead-store elimination and the read-modify-write fold both stop at it).
class S4A6930 {
public:
    int id_0;
    int field_4[11];
    volatile int field_30;
    S4A6930* Init_4A6930();
};
MATCH_FUNC(0x4A6930)
S4A6930* S4A6930::Init_4A6930()
{
    id_0 = g_66f63c;
    field_4[0] = 0;
    field_4[1] = 0;
    field_4[2] = 0;
    field_4[3] = 0;
    field_4[4] = -1;
    field_4[5] = 0;
    field_4[6] = 0;
    field_4[7] = 0;
    field_4[8] = -1;
    field_4[9] = 0;
    field_4[10] = 10;
    field_30 = 0;
    field_30 = 0;
    g_66f63c++;
    return this;
}

// 0x4A6980 — tail-call forwarder to 0x4A6990 (moved from free_ui.cpp; the
// target's owner is S4A6990 in this TU).
MATCH_FUNC(0x4A6980)
void __cdecl sub_4A6980()
{
    sub_4A6990();
}

// Object at game+0x41C: a ref-counted list that owns entries with +0x28 count.
class T4A6World {
public:
    void M_5EAD90(void* entry);
};

// List entry owned by the +0x10 field: +0x08 id, +0x28 reference count.
class S4A6Child {
public:
    char pad_00[8];
    int field_08;                 // +0x08
    int field_0c;                 // +0x0C point count (0x4A6A50)
    char pad_10[0x28 - 0x10];
    int field_28;                 // +0x28
};

// 0x4A6990 — reset this list holder: release the +4 node, clear state,
// mark +0x14/+0x24 as -1 and +0x2C as 10.
class T4A6990 {
public:
    int Other_4A6990();
};
class S4A6990 {
public:
    char pad_00[4];
    S4A6990* field_04;            // +0x04 list node
    int field_08;                 // +0x08
    int field_0C;                 // +0x0C
    S4A6Child* field_10;          // +0x10 current entry
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1C;                 // +0x1C
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    int field_2C;                 // +0x2C
    int field_30;                 // +0x30

    void M_4A6990();
    int M_4A6A50();
    void M_4A6AC0(S4A6Child* obj, int a2, int a3);
    void M_4A6B10(S4A6Child* obj);
    void M_4A6B90(int a, int b);
    void Save_4A6BF0(int fd);
    void Load_4A6C90(int fd);
    void M_4A6DD0();
};

MATCH_FUNC(0x4A6990)
void S4A6990::M_4A6990()
{
    M_4A6DD0();
    S4A6990* node = field_04;
    if (node) {
        ((T4A6990*)node)->Other_4A6990();
        sub_5F90B0(node);
        field_04 = 0;
    }
    field_08 = 0;
    field_0C = 0;
    field_10 = 0;
    field_18 = 0;
    field_1C = 0;
    field_20 = 0;
    field_28 = 0;
    field_30 = 0;
    field_14 = -1;
    field_24 = -1;
    field_2C = 10;
}

// Family at 0x4A69F0/0x4A6A10: a linked list with its head at +4. Both walk the
// list; one reports the last node's +0x14 dword (default -1), the other the last
// node's +0x10 dword (default this+0x10).
#include "ui/C_cluster_4A6990.hpp"

MATCH_FUNC(0x4A69F0)
int S4A69F0::M_4A69F0()
{
    int r = -1;
    char* p = list_4;
    while (p != 0) {
        r = *(int*)(p + 0x14);
        p = *(char**)(p + 4);
    }
    return r;
}

MATCH_FUNC(0x4A6A10)
int S4A69F0::M_4A6A10()
{
    char* p = list_4;
    int r = field_10;
    while (p != 0) {
        r = *(int*)(p + 0x10);
        p = *(char**)(p + 4);
    }
    return r;
}

// sub_4A6A30 (VA 0x4A6A30) - member: last node of the +4 list (0 when empty).
// The object is itself the list's head node, so the walk starts at `this`.
class S4A6A30 {
public:
    char pad_00[4];
    S4A6A30* list_4;
    S4A6A30* M_4A6A30();
};

// sub_4A6B50 (VA 0x4A6B50, 0x11 bytes) - member: stores two args at +4/+8.
class S4A6B50 {
public:
    void M_4A6B50(int a, int b);
};

// 0x4A6B70 — call the reset helper and set the state field to 6.

MATCH_FUNC(0x4A6A30)
S4A6A30* S4A6A30::M_4A6A30()
{
    S4A6A30* p = this;
    if (!p->list_4)
        return 0;
    while (p->list_4)
        p = p->list_4;
    return p;
}

// 0x4A6A50 — at the tail of the +4 chain: 1 while the step index +0x18 is
// before the last point of the entry (+0x10, else looked up by the +0x14 id).
// e/id are read from each node on the way (the tail's win). Matched with a
// `while (1) { loads; if (!next) break; p = next; }` loop: VC6 keeps it
// top-tested (for/while(cond)/do/goto/tail-recursion all rotate it).
MATCH_FUNC(0x4A6A50)
int S4A6990::M_4A6A50()
{
    S4A6990* p = this;
    S4A6Child* e;
    int id;
    while (1) {
        e = p->field_10;
        id = p->field_14;
        if (!p->field_04)
            break;
        p = p->field_04;
    }
    if (e == 0) {
        e = (S4A6Child*)g_6645c4->field_41c->FindPath_5EACB0(id);
        if (e == 0)
            return 0;
    }
    return p->field_18 < e->field_0c - 1;
}

// sub_4A6A90 (VA 0x4A6A90) - member: walks the +4 list to its tail, then when
// the arg is 1 decrements field_2c.

MATCH_FUNC(0x4A6A90)
int C_cluster_4A6990::M_4A6A90(int v)
{
    char* p = list_4;
    while (p != 0)
        p = *(char**)(p + 4);
    int result = field_2c;
    if (v == 1)
        field_2c = result - 1;
    return result;
}

MATCH_FUNC(0x4A6AC0)
void S4A6990::M_4A6AC0(S4A6Child* obj, int a2, int a3)
{
    if (obj) {
        M_4A6DD0();
        obj->field_28++;
        field_10 = obj;
        field_14 = obj->field_08;
        field_18 = 1;
        field_1C = 2;
        field_20 = a2;
        field_24 = a3;
        field_2C = 10;
    }
}

MATCH_FUNC(0x4A6B10)
void S4A6990::M_4A6B10(S4A6Child* obj)
{
    if (obj) {
        M_4A6DD0();
        obj->field_28++;
        field_10 = obj;
        field_14 = obj->field_08;
        field_18 = 1;
        field_1C = 3;
    }
}

MATCH_FUNC(0x4A6B50)
void S4A6B50::M_4A6B50(int a, int b)
{
    int* f = (int*)this;
    f[4 / 4] = a;
    f[8 / 4] = b;
}
MATCH_FUNC(0x4A6B70)
int C_cluster_4A6990::M_4A6B70()
{
    int result = ((T4A6990*)this)->Other_4A6990();
    field_1c = 6;
    return result;
}

// 0x4A6B90 — set (b==1) or clear the +0x30 mask bit for category a through the
// 0x6221BC table when 0<=a<0x20; then walk the +4 node chain and keep setting
// the bit when a==2.
MATCH_FUNC(0x4A6B90)
void S4A6990::M_4A6B90(int a, int b)
{
    int mode = b;
    int cat = a;
    S4A6990* p = this;
    for (;;)
    {
        if (mode == 1)
        {
            if (cat >= 0 && cat < 0x20)
                p->field_30 |= g_6221bc[cat];
        }
        else
        {
            if (cat >= 0 && cat < 0x20)
                p->field_30 &= ~g_6221bc[cat];
        }
        p = p->field_04;
        if (!p || cat != 2)
            break;
        mode = 1;
    }
}

// 0x4A6BF0 — save: +0x00, +0x08..+0x0C, +0x14..+0x2C (dwords) and a copy of
// the +0x30 category mask.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
extern float g_6611fc;
MATCH_FUNC(0x4A6BF0)
void S4A6990::Save_4A6BF0(int fd)
{
    sub_4BEBD0(fd, this, 4);
    sub_4BEBD0(fd, &field_08, 4);
    sub_4BEBD0(fd, &field_0C, 4);
    sub_4BEBD0(fd, &field_14, 4);
    sub_4BEBD0(fd, &field_18, 4);
    sub_4BEBD0(fd, &field_1C, 4);
    sub_4BEBD0(fd, &field_20, 4);
    sub_4BEBD0(fd, &field_24, 4);
    sub_4BEBD0(fd, &field_28, 4);
    sub_4BEBD0(fd, &field_2C, 4);
    int v = field_30;
    sub_4BEBD0(fd, &v, 4);
}

// 0x4A6C90 — load counterpart of 0x4A6BF0, gated on the data version: +0x00
// from 9.44 (else -1); up to 10.24 the old category words go through 0x4A6B90;
// the +0x30 mask itself from 10.25.
MATCH_FUNC(0x4A6C90)
void S4A6990::Load_4A6C90(int fd)
{
    int v;
    if (g_6611fc >= 9.44f)
        sub_4BE980(fd, this, 4);
    else
        *(int*)this = -1;
    sub_4BE980(fd, &field_08, 4);
    sub_4BE980(fd, &field_0C, 4);
    sub_4BE980(fd, &field_14, 4);
    sub_4BE980(fd, &field_18, 4);
    if (g_6611fc <= 10.24f) {
        sub_4BE980(fd, &v, 4);
        M_4A6B90(0, v);
        if (g_6611fc >= 10.2f) {
            sub_4BE980(fd, &v, 4);
            M_4A6B90(1, v);
        }
        M_4A6B90(1, 0);
    }
    sub_4BE980(fd, &field_1C, 4);
    sub_4BE980(fd, &field_20, 4);
    sub_4BE980(fd, &field_24, 4);
    sub_4BE980(fd, &field_28, 4);
    sub_4BE980(fd, &field_2C, 4);
    if (g_6611fc >= 10.25f) {
        sub_4BE980(fd, &v, 4);
        field_30 = v;
    }
}

// 0x4A6DD0 — release the current entry at +0x10: skip when +0x14 is -1 or the
// entry is null, skip while the world list is locked (+0x29), decrement the
// entry's +0x28 refcount and hand it back to the world when it reaches 0.
MATCH_FUNC(0x4A6DD0)
void S4A6990::M_4A6DD0()
{
    if (field_14 == -1)
        return;
    if (!field_10)
        return;
    if (*(char*)((char*)*(T4A6World**)((char*)g_6645c4 + 0x41c) + 0x29))
        return;
    field_10->field_28--;
    if (field_10->field_28 > 0)
        return;
    (*(T4A6World**)((char*)g_6645c4 + 0x41c))->M_5EAD90(field_10);
    field_10 = 0;
    field_14 = -1;
}

// 0x4A6E30/0x4A6E40 — static initializer of the zero float triple at
// 0x66F630 (next to the 0x66F63C id counter used by 0x4A6930).
extern int g_66f630;
extern int g_66f634;
extern int g_66f638;
void sub_4A6E40();

// 0x4A6E30 — tail-call forwarder to the three-global init.
MATCH_FUNC(0x4A6E30)
void sub_4A6E30()
{
    sub_4A6E40();
}

MATCH_FUNC(0x4A6E40)
void Init_4A6E40()
{
    *(volatile float*)&g_66f630 = 0.0f;
    *(volatile float*)&g_66f634 = 0.0f;
    *(volatile float*)&g_66f638 = 0.0f;
}
