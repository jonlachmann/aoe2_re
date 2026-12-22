#include "C_cluster_438ED0.hpp"
#include "globals.hpp"
#include "matched_mem.h"

extern void __cdecl sub_4378C0_3(int, char*, int);

// 0x438EB0 — log one integer through the 0x6510D0 format; the caller enters
// this through the object's member ABI but the body ignores `this`.
MATCH_FUNC(0x438EB0)
void C_cluster_438ED0::M_438EB0(int a1)
{
    sub_4378C0_3(g_669558, g_str_speed_set_v1_d_6510D0, a1);
}

MATCH_FUNC(0x438ED0)
C_cluster_438ED0* C_cluster_438ED0::M_438ED0(T438ED0Obj* owner)
{
    owner_0 = owner;
    field_e54 = 0;
    field_e58 = 0;
    this->M_439950();
    return this;
}

MATCH_FUNC(0x439950)
void C_cluster_438ED0::M_439950()
{
    field_4 = owner_0->field_160c;
    this->Scan_439030();
    this->Default_439410(&field_0c);
}
