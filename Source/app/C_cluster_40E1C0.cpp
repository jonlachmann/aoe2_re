#include "C_cluster_40E1C0.hpp"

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
