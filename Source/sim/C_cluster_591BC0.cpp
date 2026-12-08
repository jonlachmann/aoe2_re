#include "C_cluster_591BC0.hpp"

// 0x591BC0 — zero the +0..+0x28 state block (flags and dword fields), store a2
// at +0x20, set +0x24 = -1, then run the same-family init 592AF0(a1) when a1
// is non-negative; returns this.
// WIP: original stores a2 via ecx before xor eax and reloads a1 into ecx
// (`push ecx;mov ecx,[esp+0xc];xor eax;mov [0x20],ecx;mov ecx,[esp+8]`).
// A volatile a2 read forces the load after the push and in ecx, but VC6 still
// emits the +4 zero store before the a2 store (original puts it after the cmp).
// Tried source orders and int-zero locals.
WIP_FUNC(0x591BC0)
C_cluster_591BC0* C_cluster_591BC0::Init_591BC0(int a1, int a2)
{
    int z = 0;
    field_4 = z;
    field_20 = *(volatile int*)&a2;
    field_0c = z;
    field_14 = z;
    field_1c = z;
    flag_0 = (char)z;
    flag_8 = (char)z;
    flag_10 = (char)z;
    flag_18 = (char)z;
    field_24 = -1;
    field_28 = z;
    if (a1 >= z)
        ((T592AF0*)this)->Init_592AF0(a1);
    return this;
}
