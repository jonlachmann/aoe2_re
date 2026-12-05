#include "C_cluster_5942E0.hpp"

// 0x595380 — scan the 0x90-stride table at +0x04 (count byte +0x00) for the
// entry whose first dword equals a1; return that entry or 0.
// WIP: same register-rotation plateau as 595420 below.
WIP_FUNC(0x595380)
S595380Rec* C_cluster_5942E0::Find_595380(int a1)
{
    S595380Rec* res = 0;
    int n = count_0;
    int i = 0;
    if (n > 0)
    {
        S595380Rec* base = arr_4;
        for (; i < n; i++)
        {
            if (base[i].field_0 == a1)
                return &base[i];
        }
    }
    return res;
}

// 0x5953D0 — scan the 0x88-stride table at +0x0C (count byte +0x08) for the
// entry whose first dword equals a1; return that entry or 0.
// WIP: same register-rotation plateau as 595420 below.
WIP_FUNC(0x5953D0)
S5953D0Rec* C_cluster_5942E0::Find_5953D0(int a1)
{
    S5953D0Rec* res = 0;
    int n = count_8;
    int i = 0;
    if (n > 0)
    {
        S5953D0Rec* base = arr_c;
        for (; i < n; i++)
        {
            if (base[i].field_0 == a1)
                return &base[i];
        }
    }
    return res;
}

// 0x595420 — scan the 0x7C-stride table at +0x14 (count byte +0x10) for the
// entry whose first dword equals a1; return that entry or 0.
// WIP (64 vs 66): loop/return shape matches, but the register assignment is
// rotated — original: n=esi, i=edx, key=ebx, base=edi, zero=ebp (set at entry);
// ours: n=edx, i=eax, key=edi, base=esi. Tried for/while, early `res=0`,
// array indexing and pointer-stride forms; all keep ours' rotation.
// 0x595470 — scan the 0x84-stride table at +0x1C (count byte +0x18) for the
// entry whose first dword equals a1; return that entry or 0.
// WIP (64 vs 69): same register-rotation plateau as 595420/595380 — original
// n=esi,i=edx,key=ebx,base=edi,zero=ebp; ours n=edx,i=eax,key=edi,base=esi.
// Array/pointer-walk, early res and hoisted declarations all keep ours.
WIP_FUNC(0x595470)
S595470Rec* C_cluster_5942E0::Find_595470(int a1)
{
    S595470Rec* res = 0;
    int n = count_18;
    if (n > 0)
    {
        S595470Rec* p = arr_1c;
        for (int i = 0; i < n; i++)
        {
            if (p->field_0 == a1)
                return &arr_1c[i];
            p++;
        }
    }
    return res;
}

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
