#include "C_cluster_5942E0.hpp"

// 0x595420 — scan the 0x7C-stride table at +0x14 (count byte +0x10) for the
// entry whose first dword equals a1; return that entry or 0.
// WIP (64 vs 66): loop/return shape matches, but the register assignment is
// rotated — original: n=esi, i=edx, key=ebx, base=edi, zero=ebp (set at entry);
// ours: n=edx, i=eax, key=edi, base=esi. Tried for/while, early `res=0`,
// array indexing and pointer-stride forms; all keep ours' rotation.
WIP_FUNC(0x595420)
S595420* C_cluster_5942E0::Find_595420(int a1)
{
    S595420* res = 0;
    int n = count_10;
    int i = 0;
    while (i < n)
    {
        if (arr_14[i].field_0 == a1)
            return &arr_14[i];
        i++;
    }
    return res;
}
