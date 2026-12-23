// Panel system 0x66EA48 method 0x49FE60 (class: ui/C_cluster_49F630.hpp).
// This TU also carries the 6-byte global function-pointer thunk at 0x5ED9D6
// (no relation to the panel system). The target pointer lives in runtime data
// at 0x61C0A8.
#include "ptrint.h"
#include "C_cluster_49FE60.hpp"
#include "C_cluster_49F630.hpp"

extern void (*g_pfn_61c0a8)();
extern int __stdcall sub_5ED9D6(PTRINT a1, int a2);   // unresolved callee at 0x5ED9D6

MATCH_FUNC(0x5ED9D6)
void C_cluster_49FE60::ImmAssociateContext_5ED9D6()
{
    g_pfn_61c0a8();
}
