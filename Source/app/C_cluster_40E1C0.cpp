#include "C_cluster_40E1C0.hpp"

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
class T40E600 {
public:
    int Other_40E600();
};

MATCH_FUNC(0x40E600)
int T40E600::Other_40E600()
{
    char* p = *(char**)((char*)this + 0x28);
    if (p == 0)
        return 0;
    *(int*)(p + 4) = 0;
    return 1;
}

MATCH_FUNC(0x40E6E0)
int C_cluster_40E1C0::M_40E6E0(int i)
{
    if (i < 0 || i >= count_1C)
        return 0;
    int* e = (int*)((char*)arr_20 + (i << 4));
    return *e != 0;
}
