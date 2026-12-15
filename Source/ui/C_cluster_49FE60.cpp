// Panel system 0x66EA48 method 0x49FE60 (class: ui/C_cluster_49F630.hpp).
// This TU also carries the 6-byte global function-pointer thunk at 0x5ED9D6
// (no relation to the panel system). The target pointer lives in runtime data
// at 0x61C0A8.
#include "C_cluster_49FE60.hpp"
#include "C_cluster_49F630.hpp"


extern void (*g_pfn_61c0a8)();
extern int g_664528;
extern int __stdcall sub_5ED9D6(int a1, int a2);   // unresolved callee at 0x5ED9D6

MATCH_FUNC(0x49FE60)
void C_cluster_49F630::M_49FE60()
{
    if (field_ac4 != 0) {
        field_ac0 = sub_5ED9D6(g_664528, 0);
        field_ac4 = 0;
    }
}

// 0x49FE90 — give the +0xAC0 handle back through 0x5ED9D6 when held.
MATCH_FUNC(0x49FE90)
void C_cluster_49F630::ReleaseHandle_49FE90()
{
    if (field_ac0 != 0 && field_ac4 == 0) {
        sub_5ED9D6(g_664528, field_ac0);
        field_ac0 = 0;
        field_ac4 = 1;
    }
}

MATCH_FUNC(0x5ED9D6)
void C_cluster_49FE60::ImmAssociateContext_5ED9D6()
{
    g_pfn_61c0a8();
}
