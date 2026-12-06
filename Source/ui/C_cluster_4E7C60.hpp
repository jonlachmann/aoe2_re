// C_cluster_4E7C60 — ui-region object-identity cluster (no proven vtable root).
// The callers in the 4D72xx/4E7Axx regions pass the big object as ecx and a
// mode word on the stack; the body resets the two 250-dword tables it owns.
#pragma once

#include "Function.hpp"

class C_cluster_4E7C60 {
public:
    char pad_00[0x830 - 0x00];
    int arr_830[250];             // +0x830, first reset table (1000 bytes)
    int field_c18;                // +0xC18
    int arr_c1c[250];             // +0xC1C, second reset table (1000 bytes)
    int field_1004;               // +0x1004

    void M_4E7C60(int mode);
};
