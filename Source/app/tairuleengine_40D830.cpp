// tairuleengine_40D830.cpp: TU022 of the original link order (0x40D830-0x40E8D0), low confidence; name: inferred: 11 of 22 functions are TAIRuleEngine; TU024 holds more of the class.
// Classes: vt:0x61D4E0 nv:0x40E1C0 nv:0x40E710
// Assembled by Scripts/tu_move.py from Source/app/C_cluster_40E1C0.cpp, Source/app/C_cluster_40F0C0.cpp, Source/app/C_vt61D4E0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61D4E0.cpp
// C_vt61D4E0 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_vt61D4E0.hpp"
#include "matched_mem.h"

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// --- C_vt61D4E0 proper: an AI rule table (ctor 0x40D830). Three capped arrays
// (strings, 24-byte entries, 12-byte entries) plus +0x1C groups of 400-byte
// items with per-group short link tables at +0x24.
#include <string.h>
extern "C" void* __cdecl sub_5F8F80(unsigned int n);

class E61D4E0_24 {
public:
    E61D4E0_24();                 // 0x410680
    ~E61D4E0_24();                // 0x4106A0
    void Init_4106B0(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void Refresh_4106F0();
    char pad_00[0x18];
};
class E61D4E0_12 {
public:
    E61D4E0_12();                 // 0x409E60
    ~E61D4E0_12();                // 0x409E80
    void Set_409E90(unsigned char a, int b, unsigned char c, unsigned char d,
                    unsigned char e, unsigned char f);
    char pad_00[0xc];
};
struct I61D4E0 {
    int field_00;                 // +0x00
    int field_04;                 // +0x04
    short field_08;               // +0x08
    short field_0a;               // +0x0A
    int rest_0c[0x61];            // +0x0C .. 0x190
};
struct G61D4E0 {
    int field_00;                 // +0x00
    int field_04;                 // +0x04
    short cap_08;                 // +0x08
    short count_0a;               // +0x0A
    I61D4E0* items_0c;            // +0x0C
};
struct L61D4E0 {
    short field_00;
    short field_02;
    short* links_04;              // +0x04
};

// 0x40DA00 — load ctor: the string table, both entry arrays (empty), the
// groups with their items and the link tables (unused tail slots -1).
#ifndef MATCHED_NATIVE
extern void __cdecl sub_4BE980(int fd, void* buf, int n);   // read
class R40DA00 {
public:
    R40DA00();                    // 0x411900
    ~R40DA00();                   // 0x4378C0 (empty, folded)
    char body_[0x190];
};
#endif

// 0x40DD20 — destructor body: free the strings, both entry arrays, every
// used group's items and link table, then the group tables.
#ifndef MATCHED_NATIVE
class R40DD20 {
public:
    ~R40DD20();                   // 0x4378C0 (empty, folded)
    char body_[0x190];
};
#endif

// 0x40DE50 — save: the string table (length-prefixed), the array caps, then
// every group record with its items and every link table of a used group.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);   // write

// ---- from Source/app/C_cluster_40E1C0.cpp
#include "C_cluster_40E1C0.hpp"
#include <string.h>

#ifndef MATCHED_NATIVE
struct T40E2E0Tbl {
    short cap;                    // +0
    short count;                  // +2
    short* ids;                   // +4
};
#endif

// 0x40E270 / 0x40E2A0 — called on the rule engine instance (ecx = [0x7409F0])
// by the 0x54Dxxx-0x54Fxxx AI glue; local views of this object.
// sub_40E270 (VA 0x40E270) - member: element index of the pointer array at
// +8, bounded by the signed word count at +6; out of range returns the global
// object 0x662BE4.
extern char g_662BE4;

// sub_40E2A0 (VA 0x40E2A0, 0xB bytes) - member getter: signed word at
// [+0x28]->+8, or -1 when the +0x28 pointer is null.

// 0x40E2E0 — claim the first free rule set: n rules (new[] of 0x190-byte
// rules, ctor 0x411900, empty dtor) and a 100-entry -1 short table at
// +0x24[i]. Returns its index, -1 when all sets are in use.
#ifndef MATCHED_NATIVE
class R40E2E0 {
public:
    R40E2E0();                    // 0x411900
    ~R40E2E0();                   // 0x4378C0 (empty, folded)
    char body_[0x190];
};
#endif

// sub_40E600 (VA 0x40E600, 0x15 bytes) - member: when the +0x28 object
// exists, clears its +4 dword and returns 1 (0 otherwise).
// T40E600: app/C_cluster_40E1C0.hpp

#ifndef MATCHED_NATIVE
// 0x40E620 / 0x40E680 — disable / enable the chain of rules (next index at
// +0xA) listed at entry idx of the current set's id table (+0x30).
// The SIB order [offset+rules] needs the rules pointer in a local re-read
// for each access.
struct R40E620 { int field_0; int active_4; short field_8; short next_0a; char rest_[0x190 - 0xc]; };
#endif

// ---- from Source/app/C_cluster_40F0C0.cpp
#include "C_cluster_40F0C0.hpp"

#ifndef MATCHED_NATIVE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

// Call a 12-byte action descriptor with its declared number of arguments.
typedef void (__cdecl* Op2Fn1)(int);
typedef void (__cdecl* Op2Fn2)(int, int);
typedef void (__cdecl* Op2Fn3)(int, int, int);
typedef void (__cdecl* Op2Fn4)(int, int, int, int);

// 0x40ED90 — add a rule context: claim a rule set (0x40E2E0) and give it a
// 0xD3-bucket name table (0x52C6B0) at +0x3C[index].
#ifndef MATCHED_NATIVE
#include "app/C_cluster_40E1C0.hpp"
class T40ED90Tab {
public:
    T40ED90Tab(int n);            // 0x52C6B0
    int field_0;
    int field_4;
};
#endif

// 0x40EE00 — reset rule context idx: reset its rule set (0x40E400) and
// replace its name table with a fresh 0xD3-bucket one.
#ifndef MATCHED_NATIVE
class T40EE00Tab {
public:
    T40EE00Tab(int n);            // 0x52C6B0
    ~T40EE00Tab();                // 0x52C6F0
    int field_0;
    int field_4;
};
#endif

// 0x410570 — fill the error record behind +0x3FC: file name, line (-1 for
// codes 1 and 18), message and code (unknown codes become 0x16).
struct E410570 {
    char file[0x104];             // +0x000
    int line_104;                 // +0x104
    char msg[0x80];               // +0x108
    int code_188;                 // +0x188
};

// 0x411940 — clear the rule at +0x44 (header + 16 parse nodes) and return
// the end pointer (the nodes follow the 0x10-byte header).
struct S411940Entry {
    short tag;                   // +0
    int field_04;                // +4
    int field_08;                // +8
    int field_0c;                // +0c
    int field_10;                // +10
};


MATCH_FUNC(0x40D830)
C_vt61D4E0* C_vt61D4E0::Init_40D830(short a1, short a2, short a3, short a4)
{
#ifndef MATCHED_NATIVE
    int i;
    this->groups_1c = a4;
    this->field_28 = 0;
    this->field_2c = 0;
    this->field_30 = 0;
    this->vtbl_00 = (void*)0x61d4e0;
    this->cap_04 = a1;
    this->count_06 = 0;
    this->strings_08 = (char**)operator new(a1 * 4);
    this->cap_0c = a2;
    this->count_0e = 0;
    this->entries_10 = new E61D4E0_24[a2];
    this->cap_14 = a3;
    this->count_16 = 0;
    this->entries_18 = new E61D4E0_12[a3];
    this->groups_20 = (G61D4E0*)operator new(this->groups_1c * 16);
    for (i = 0; i < this->groups_1c; i++)
    {
        this->groups_20[i].field_00 = 0;
        this->groups_20[i].field_04 = -1;
        this->groups_20[i].cap_08 = 0;
        this->groups_20[i].count_0a = 0;
        this->groups_20[i].items_0c = 0;
    }
    this->links_24 = (L61D4E0*)operator new(this->groups_1c * 8);
    for (i = 0; i < this->groups_1c; i++)
    {
        this->links_24[i].field_00 = 0;
        this->links_24[i].field_02 = 0;
        this->links_24[i].links_04 = 0;
    }
#endif
    return this;
}

MATCH_FUNC(0x40D9E0)
C_vt61D4E0* C_vt61D4E0::D_40D9E0(int flags)
{
    Dtor_40DD20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x40DA00)
C_vt61D4E0* C_vt61D4E0::Load_40DA00(int fd)
{
#ifndef MATCHED_NATIVE
    int i;
    this->vtbl_00 = (void*)0x61d4e0;
    sub_4BE980(fd, &this->cap_04, 8);
    this->strings_08 = (char**)operator new(this->cap_04 * 4);
    for (i = 0; i < this->count_06; i++) {
        int len;
        sub_4BE980(fd, &len, 4);
        this->strings_08[i] = (char*)sub_5F8F80(len + 1);
        sub_4BE980(fd, this->strings_08[i], len);
        this->strings_08[i][len] = 0;
    }
    sub_4BE980(fd, &this->cap_0c, 2);
    this->count_0e = 0;
    this->entries_10 = new E61D4E0_24[this->cap_0c];
    sub_4BE980(fd, &this->cap_14, 2);
    this->count_16 = 0;
    this->entries_18 = new E61D4E0_12[this->cap_14];
    sub_4BE980(fd, &this->groups_1c, 2);
    this->groups_20 = (G61D4E0*)operator new(this->groups_1c * 16);
    for (i = 0; i < this->groups_1c; i++) {
        G61D4E0* g = &this->groups_20[i];
        sub_4BE980(fd, g, 0x10);
        if (g->field_00 == 0)
            g->items_0c = 0;
        else {
            g->items_0c = (I61D4E0*)new R40DA00[g->cap_08];
            for (int j = 0; j < g->count_0a; j++)
                sub_4BE980(fd, &g->items_0c[j], 0x190);
        }
    }
    this->links_24 = (L61D4E0*)operator new(this->groups_1c * 8);
    for (i = 0; i < this->groups_1c; i++) {
        L61D4E0* l = &this->links_24[i];
        sub_4BE980(fd, l, 8);
        if (this->groups_20[i].field_00 == 0)
            l->links_04 = 0;
        else {
            l->links_04 = (short*)operator new(l->field_00 * 2);
            sub_4BE980(fd, l->links_04, l->field_02 * 2);
            for (int j = l->field_02; j < l->field_00; j++)
                l->links_04[j] = -1;
        }
    }
    this->field_28 = 0;
    this->field_2c = 0;
    this->field_30 = 0;
#endif
    return this;
}

MATCH_FUNC(0x40DD20)
void C_vt61D4E0::Dtor_40DD20()
{
#ifndef MATCHED_NATIVE
    int i;
    this->vtbl_00 = (void*)0x61d4e0;
    for (i = 0; i < this->count_06; i++)
        operator delete(this->strings_08[i]);
    if (this->strings_08)
        operator delete(this->strings_08);
    if (this->entries_10)
        delete[] this->entries_10;
    if (this->entries_18)
        delete[] this->entries_18;
    for (i = 0; i < this->groups_1c; i++) {
        G61D4E0* g = &this->groups_20[i];
        if (g->field_00 && g->items_0c)
            delete[] (R40DD20*)g->items_0c;
    }
    for (i = 0; i < this->groups_1c; i++) {
        if (this->groups_20[i].field_00 && this->links_24[i].links_04)
            operator delete(this->links_24[i].links_04);
    }
    if (this->links_24)
        operator delete(this->links_24);
    if (this->groups_20)
        operator delete(this->groups_20);
    this->field_28 = 0;
    this->field_2c = 0;
    this->field_30 = 0;
#endif
}

MATCH_FUNC(0x40DE50)
int C_vt61D4E0::Save_40DE50(int fd)
{
    int i;
    sub_4BEBD0(fd, &this->cap_04, 8);
    for (i = 0; i < this->count_06; i++) {
        int len = strlen(this->strings_08[i]);
        sub_4BEBD0(fd, &len, 4);
        sub_4BEBD0(fd, this->strings_08[i], len);
    }
    sub_4BEBD0(fd, &this->cap_0c, 2);
    sub_4BEBD0(fd, &this->cap_14, 2);
    sub_4BEBD0(fd, &this->groups_1c, 2);
    for (i = 0; i < this->groups_1c; i++) {
        G61D4E0* g = &this->groups_20[i];
        sub_4BEBD0(fd, g, 0x10);
        if (g->field_00 && g->items_0c)
            for (int j = 0; j < g->count_0a; j++)
                sub_4BEBD0(fd, &g->items_0c[j], 0x190);
    }
    for (i = 0; i < this->groups_1c; i++) {
        L61D4E0* l = &this->links_24[i];
        sub_4BEBD0(fd, l, 8);
        if (this->groups_20[i].field_00 && l->links_04)
            sub_4BEBD0(fd, l->links_04, l->field_02 * 2);
    }
    return 1;
}

MATCH_FUNC(0x40DFE0)
int C_vt61D4E0::AddString_40DFE0(char* s)
{
    if (this->count_06 >= this->cap_04)
        return -1;
    this->strings_08[this->count_06] = (char*)sub_5F8F80(strlen(s) + 1);
    strcpy(this->strings_08[this->count_06], s);
    return this->count_06++;
}

MATCH_FUNC(0x40E060)
int C_vt61D4E0::AddEntry_40E060(int a1, int a2, int a3)
{
    if (this->count_0e >= this->cap_0c)
        return -1;
    this->entries_10[this->count_0e].Init_4106B0(a1, a2, a3, 0, 0, 0, 0);
    return this->count_0e++;
}

MATCH_FUNC(0x40E0B0)
int C_vt61D4E0::AddEntry_40E0B0(unsigned char a1, int a2)
{
    if (this->count_16 >= this->cap_14)
        return -1;
    this->entries_18[this->count_16].Set_409E90(a1, a2, 0, 0, 0, 0);
    return this->count_16++;
}

MATCH_FUNC(0x40E100)
int C_vt61D4E0::AddItem_40E100(int g, int link, I61D4E0* src)
{
    G61D4E0* gr = &this->groups_20[g];
    if (gr->count_0a >= gr->cap_08)
        return -1;
    gr->items_0c[gr->count_0a] = *src;
    gr->items_0c[gr->count_0a].field_00 = 1;
    gr->items_0c[gr->count_0a].field_08 = gr->count_0a;
    if (link != -1)
    {
        short* p = &this->links_24[g].links_04[link];
        gr->items_0c[gr->count_0a].field_0a = *p;
        *p = gr->count_0a;
    }
    return gr->count_0a++;
}

#ifndef MATCHED_NATIVE
// 0x40E1C0 — append an id slot to set i's id table (grown by 100 up to 2000,
// new slots -1); returns the slot index, -1 when i is unused or full.
MATCH_FUNC(0x40E1C0)
int TAIRuleEngine::AddId_40E1C0(int i)
{
    if (!IsSetUsed_40E6E0(i))
        return -1;
    T40E2E0Tbl* t = &((T40E2E0Tbl*)idtabs_24)[i];
    if (t->count >= t->cap) {
        short* old = t->ids;
        t->cap += 100;
        if (t->cap > 2000)
            return -1;
        t->ids = (short*)operator new(t->cap * 2);
        memcpy(t->ids, old, t->count * 2);
        for (int j = t->count; j < t->cap; j++)
            t->ids[j] = -1;
        operator delete(old);
    }
    return t->count++;
}
#endif

MATCH_FUNC(0x40E270)
char* TAIRuleEngine::Item_40E270(int index)
{
    if (index < 0 || index >= count_6)
        return &g_662BE4;
    return items_8[index];
}

MATCH_FUNC(0x40E2A0)
int TAIRuleEngine::Get_40E2A0()
{
    char* p = ((char *)this->cur_28);
    if (p == 0)
        return -1;
    return (int)*(short*)(p + 8);
}

MATCH_FUNC(0x40E2B0)
void C_vt61D4E0::M_40E2B0()
{
    for (int i = 0; i < this->count_0e; i++)
        this->entries_10[i].Refresh_4106F0();
}

MATCH_FUNC(0x40E2E0)
int TAIRuleEngine::AddSet_40E2E0(short n)
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < nsets_1C; i++) {
        if (sets_20[i].used_0 == 0) {
            C_cluster_40E1C0_Set* s = &sets_20[i];
            s->capacity_8 = n;
            s->used_0 = 1;
            s->index_4 = i;
            s->count_0a = 0;
            s->rules_0c = (C_cluster_40F0C0_RuleNodes*)new R40E2E0[n];
            T40E2E0Tbl* t = &((T40E2E0Tbl*)idtabs_24)[i];
            t->cap = 100;
            t->count = 0;
            t->ids = (short*)operator new(200);
            for (int j = 0; j < 100; j++)
                t->ids[j] = -1;
            return s->index_4;
        }
    }
#endif
    return -1;
}

// 0x40E400 — reset set i: fresh rules (new[] of its +8 count) and a fresh
// 100-entry -1 id table.
MATCH_FUNC(0x40E400)
int TAIRuleEngine::Reset_40E400(int i)
{
#ifndef MATCHED_NATIVE
    if (!IsSetUsed_40E6E0(i))
        return 0;
    C_cluster_40E1C0_Set* s = &sets_20[i];
    if (s->rules_0c)
        delete[] (R40E2E0*)s->rules_0c;
    s->count_0a = 0;
    s->rules_0c = (C_cluster_40F0C0_RuleNodes*)new R40E2E0[s->capacity_8];
    T40E2E0Tbl* t = &((T40E2E0Tbl*)idtabs_24)[i];
    if (t->ids)
        operator delete(t->ids);
    t->cap = 100;
    t->count = 0;
    t->ids = (short*)operator new(200);
    for (int j = 0; j < 100; j++)
        t->ids[j] = -1;
#endif
    return 1;
}

// 0x40E530 — run rule set i: select it (+0x2C/+0x30), reset the memoized
// operators, fire every enabled rule (+0x28 = the rule being fired), report
// {rule count, fired count} through out, then clear the current pointers.
// The result is a 4-byte struct local (VC6 parks it in i's stack slot).
MATCH_FUNC(0x40E530)
int TAIRuleEngine::RunSet_40E530(int i, C_cluster_40E1C0_Result* out)
{
    if (!IsSetUsed_40E6E0(i))
        return 0;
    cur_2c = &sets_20[i];
    cur_30 = idtabs_24[i];
    for (int j = 0; j < nops_0e; j++)
        ops[j].Reset_410700();
    C_cluster_40E1C0_Result r;
    r.fired = 0;
    r.total = cur_2c->count_0a;
    for (int k = 0; k < cur_2c->count_0a; k++) {
        C_cluster_40F0C0_RuleNodes* rule = &cur_2c->rules_0c[k];
        if (rule->active_4) {
            cur_28 = rule;
            if (this->Fire_40E830(rule))
                r.fired++;
        }
    }
    if (out)
        *out = r;
    cur_28 = 0;
    cur_2c = 0;
    cur_30 = 0;
    return 1;
}

MATCH_FUNC(0x40E600)
int T40E600::Other_40E600()
{
    char* p = *(char**)((char*)this + 0x28);
    if (p == 0)
        return 0;
    *(int*)(p + 4) = 0;
    return 1;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x40E620)
int TAIRuleEngine::Disable_40E620(int idx)
{
    T40E2E0Tbl* t = (T40E2E0Tbl*)cur_30;
    if (!t || idx < 0 || idx >= t->count)
        return 0;
    int r = t->ids[idx];
    while (r != -1)
    {
        R40E620* p = (R40E620*)cur_2c->rules_0c;
        p[r].active_4 = 0;
        p = (R40E620*)cur_2c->rules_0c;
        r = p[r].next_0a;
    }
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x40E680)
int TAIRuleEngine::Enable_40E680(int idx)
{
    T40E2E0Tbl* t = (T40E2E0Tbl*)cur_30;
    if (!t || idx < 0 || idx >= t->count)
        return 0;
    int r = t->ids[idx];
    while (r != -1)
    {
        R40E620* p = (R40E620*)cur_2c->rules_0c;
        p[r].active_4 = 1;
        p = (R40E620*)cur_2c->rules_0c;
        r = p[r].next_0a;
    }
    return 1;
}
#endif

MATCH_FUNC(0x40E6E0)
int TAIRuleEngine::IsSetUsed_40E6E0(int i)
{
    if (i < 0 || i >= nsets_1C)
        return 0;
    int* e = (int*)((char*)sets_20 + (i << 4));
    return *e != 0;
}

// Recursive rule-condition evaluator: node kind 3 calls the operator, id 0
// is NOT of the next subtree, ids 1..6 are AND/XOR/OR/NOR/XNOR/NAND of two.
MATCH_FUNC(0x40E710)
int TAIRuleEngine::Eval_40E710(C_cluster_40F0C0_RuleNodes* r, int* idx)
{
    C_cluster_40F0C0_Node* n = &r->nodes[(*idx)++];
    if (n->kind == 3)
        return ops[n->id].Call_410710(n->arg[0], n->arg[1], n->arg[2], n->arg[3]);
    if (n->id == 0)
        return Eval_40E710(r, idx) == 0;
    int a = Eval_40E710(r, idx);
    int b = Eval_40E710(r, idx);
    switch (n->id) {
    case 1: return a && b;
    case 2: return (a && !b) || (!a && b);
    case 3: return a || b;
    case 4: return !a && !b;
    case 5: return (a && b) || (!a && !b);
    case 6: return !a || !b;
    }
    return 0;
}

// Evaluate every condition node of the rule (stop on the first false), then
// run its action nodes through the 12-byte action table at +0x18.
MATCH_FUNC(0x40E830)
int TAIRuleEngine::Fire_40E830(C_cluster_40F0C0_RuleNodes* r)
{
#ifndef MATCHED_NATIVE
    int i = 0;
    while (i < r->lhs_end) {
        if (!Eval_40E710(r, &i))
            return 0;
    }
    for (i = r->lhs_end; i < r->rhs_end; i++) {
        C_cluster_40F0C0_Node* n = &r->nodes[i];
        ops2[n->id].Call_409EC0(n->arg[0], n->arg[1], n->arg[2], n->arg[3]);
    }
    return 1;
#else
    return 0;
#endif
}
