// C_cluster_551480 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x554FC0 — cdecl table-slot query with a callback arm for the -100..-206
// negative id range. Returns int 0/1.
struct S554FC0Row {
    char pad_00[0xa2];
    unsigned char flag_a2;        // +0xA2
};
struct S554FC0Glob {
    char pad_00[0x48];
    short count_48;               // +0x48
    char pad_4a[2];
    S554FC0Row** rows_4c;         // +0x4C
};
extern char* g_741F70;
extern "C" int __cdecl sub_551480(int idx, void* cb);
// WIP plateau: only block placement differs (original merged return-0 block sits
// between the row-null test and the success arm; ours places it after success).
// Tried ==0/!r/if-else/ternary/combined-OR/goto-ok/succeeded-first; VC6 keeps ours
// layout. Also tried: split range returns (gives correct `jne success` polarity but
// no merge, 96 bytes), local ok/char/bool copies, nested positive-if, plain bool
// return. Remaining diff: `jge/jl -> 0x3b` + `jne 0x3e` (orig) vs `-> 0x4b` +
// `je 0x4b` with success first, zero tail last; only the shared zero block home.
WIP_FUNC(0x554FC0)
extern "C" int __cdecl sub_554FC0(int a1)
{
    if (a1 < -100 && a1 > -206)
        return sub_551480(a1, (void*)(unsigned long)(unsigned int)sub_554FC0);
    S554FC0Glob* g = (S554FC0Glob*)g_741F70;
    if (a1 >= g->count_48 || a1 < 0)
        return 0;
    S554FC0Row* r = g->rows_4c[a1];
    if (!r)
        return 0;
    return (int)(r->flag_a2 == 0);
}

// sub_555010 (VA 0x555010) - cdecl: whether the dword at [global 0x741F68 +
// 0x9c] equals the arg.
extern char* g_741F68;
MATCH_FUNC(0x555010)
extern "C" bool __cdecl sub_555010(int v)
{
    return *(int*)(g_741F68 + 0x9c) == v;
}
