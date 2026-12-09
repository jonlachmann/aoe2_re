#include "C_cluster_40E1C0.hpp"
#include <string.h>

#ifndef MATCHED_NATIVE
struct T40E2E0Tbl {
    short cap;                    // +0
    short count;                  // +2
    short* ids;                   // +4
};
// 0x40E1C0 — append an id slot to set i's id table (grown by 100 up to 2000,
// new slots -1); returns the slot index, -1 when i is unused or full.
MATCH_FUNC(0x40E1C0)
int C_cluster_40E1C0::AddId_40E1C0(int i)
{
    if (!M_40E6E0(i))
        return -1;
    T40E2E0Tbl* t = &((T40E2E0Tbl*)arr_24)[i];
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

// 0x40E270 / 0x40E2A0 — called on the rule engine instance (ecx = [0x7409F0])
// by the 0x54Dxxx-0x54Fxxx AI glue; local views of this object.
// sub_40E270 (VA 0x40E270) - member: element index of the pointer array at
// +8, bounded by the signed word count at +6; out of range returns the global
// object 0x662BE4.
extern char g_662BE4;
class S40E270 {
public:
    char pad_00[6];
    short count_6;
    char** items_8;
    char* M_40E270(int index);
};

MATCH_FUNC(0x40E270)
char* S40E270::M_40E270(int index)
{
    if (index < 0 || index >= count_6)
        return (char*)&g_662BE4;
    return items_8[index];
}

// sub_40E2A0 (VA 0x40E2A0, 0xB bytes) - member getter: signed word at
// [+0x28]->+8, or -1 when the +0x28 pointer is null.
class S40E2A0 {
public:
    int M_40E2A0();
};

MATCH_FUNC(0x40E2A0)
int S40E2A0::M_40E2A0()
{
    char* p = *(char**)((char*)this + 0x28);
    if (p == 0)
        return -1;
    return (int)*(short*)(p + 8);
}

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
MATCH_FUNC(0x40E2E0)
int C_cluster_40E1C0::AddSet_40E2E0(short n)
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < count_1C; i++) {
        if (arr_20[i].field_0 == 0) {
            C_cluster_40E1C0_Set* s = &arr_20[i];
            s->field_8 = n;
            s->field_0 = 1;
            s->field_4 = i;
            s->count_0a = 0;
            s->rules_0c = (C_cluster_40F0C0_RuleNodes*)new R40E2E0[n];
            T40E2E0Tbl* t = &((T40E2E0Tbl*)arr_24)[i];
            t->cap = 100;
            t->count = 0;
            t->ids = (short*)operator new(200);
            for (int j = 0; j < 100; j++)
                t->ids[j] = -1;
            return s->field_4;
        }
    }
#endif
    return -1;
}

// 0x40E400 — reset set i: fresh rules (new[] of its +8 count) and a fresh
// 100-entry -1 id table.
MATCH_FUNC(0x40E400)
int C_cluster_40E1C0::Reset_40E400(int i)
{
#ifndef MATCHED_NATIVE
    if (!M_40E6E0(i))
        return 0;
    C_cluster_40E1C0_Set* s = &arr_20[i];
    if (s->rules_0c)
        delete[] (R40E2E0*)s->rules_0c;
    s->count_0a = 0;
    s->rules_0c = (C_cluster_40F0C0_RuleNodes*)new R40E2E0[s->field_8];
    T40E2E0Tbl* t = &((T40E2E0Tbl*)arr_24)[i];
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
int C_cluster_40E1C0::M_40E530(int i, C_cluster_40E1C0_Result* out)
{
    if (!M_40E6E0(i))
        return 0;
    cur_2c = &arr_20[i];
    cur_30 = arr_24[i];
    for (int j = 0; j < nops_0e; j++)
        ops_10[j].Reset_410700();
    C_cluster_40E1C0_Result r;
    r.fired = 0;
    r.total = cur_2c->count_0a;
    for (int k = 0; k < cur_2c->count_0a; k++) {
        C_cluster_40F0C0_RuleNodes* rule = &cur_2c->rules_0c[k];
        if (rule->active_4) {
            cur_28 = rule;
            if (((C_cluster_40F0C0*)this)->Fire_40E830(rule))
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


// sub_40E600 (VA 0x40E600, 0x15 bytes) - member: when the +0x28 object
// exists, clears its +4 dword and returns 1 (0 otherwise).
// T40E600: app/C_cluster_40E1C0.hpp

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
// 0x40E620 / 0x40E680 — disable / enable the chain of rules (next index at
// +0xA) listed at entry idx of the current set's id table (+0x30).
// The SIB order [offset+rules] needs the rules pointer in a local re-read
// for each access.
struct R40E620 { int field_0; int active_4; short field_8; short next_0a; char rest_[0x190 - 0xc]; };
MATCH_FUNC(0x40E620)
int C_cluster_40E1C0::Disable_40E620(int idx)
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
MATCH_FUNC(0x40E680)
int C_cluster_40E1C0::Enable_40E680(int idx)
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
int C_cluster_40E1C0::M_40E6E0(int i)
{
    if (i < 0 || i >= count_1C)
        return 0;
    int* e = (int*)((char*)arr_20 + (i << 4));
    return *e != 0;
}
