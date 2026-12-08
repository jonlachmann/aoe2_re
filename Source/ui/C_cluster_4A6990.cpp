// C_cluster_4A6990 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4 (world list at +0x41C)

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
    char pad_0c[0x28 - 0x0c];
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
    void M_4A6AC0(S4A6Child* obj, int a2, int a3);
    void M_4A6B10(S4A6Child* obj);
    void M_4A6B90(int a, int b);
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
class S4A69F0 {
public:
    char pad_00[4];
    char* list_4;             // +0x04
    char pad_08[0x10 - 0x08];
    int field_10;             // +0x10
    int field_14;             // +0x14

    int M_4A69F0();
    int M_4A6A10();
};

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
class S4A6B70 {
public:
    char pad_00[0x1c];
    int field_1c;

    int M_4A6B70();
};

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


// sub_4A6A90 (VA 0x4A6A90) - member: walks the +4 list to its tail, then when
// the arg is 1 decrements field_2c.
class S4A6A90 {
public:
    char pad_00[4];
    char* list_4;
    char pad_08[0x2c - 0x08];
    int field_2c;
    int M_4A6A90(int v);
};

MATCH_FUNC(0x4A6A90)
int S4A6A90::M_4A6A90(int v)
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
int S4A6B70::M_4A6B70()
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
