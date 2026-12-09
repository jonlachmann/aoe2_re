#include "C_cluster_43EB70.hpp"

// 0x43EB30..0x43EB60 — static construction of the 0x665660 instance: 0x43EB30
// runs the ctor (0x43EB40 -> 0x43EB70) and registers the atexit thunk 0x43EB60.
int __cdecl sub_43EB40();
void __cdecl sub_43EB50();

// 0x43EB30 — call 0x43EB40 and tail-jump to 0x43EB50.
MATCH_FUNC(0x43EB30)
void __cdecl sub_43EB30()
{
    sub_43EB40();
    sub_43EB50();
}

// 0x43EB40 — forward through the global object at 0x665660.
extern char g_665660;
MATCH_FUNC(0x43EB40)
int __cdecl sub_43EB40()
{
    return ((T43EB70*)&g_665660)->Other_43EB70();
}

// 0x43EB50 — register the thunk at 0x43EB60 with the CRT callback helper.
extern void sub_43EB60();
extern void __cdecl sub_5FD62D(void* fn);
MATCH_FUNC(0x43EB50)
void __cdecl sub_43EB50()
{
    sub_5FD62D((void*)&sub_43EB60);
}

// 0x43EB70 — clear the object through its init helper and return itself.
MATCH_FUNC(0x43EB70)
int T43EB70::Other_43EB70()
{
    Other_43EB90();
    return (int)this;
}

MATCH_FUNC(0x43EB80)
void T43EB70::Other_43EB80()
{
    Other_43EB90();
}

MATCH_FUNC(0x43EB90)
void T43EB70::Other_43EB90()
{
    field_00 = -1;
    field_04 = 0;
    field_A8 = 0;
    field_1A4C = 0;
}

MATCH_FUNC(0x43EB60)
void sub_43EB60()
{
    ((T43EB70*)0x665660)->Other_43EB80();
}

// 0x43EBB0 — unit i of the list, -1 outside 0..count.
MATCH_FUNC(0x43EBB0)
int T43EB70::Unit_43EBB0(int i)
{
    if (i < 0 || i >= field_04)
        return -1;
    else
        return units_08[i];
}

// 0x43EBD0 — append a unit while the list has room (0x28); 1 on success.
MATCH_FUNC(0x43EBD0)
int T43EB70::Add_43EBD0(int v)
{
    if (field_04 >= 0x28)
        return 0;
    units_08[field_04] = v;
    field_04++;
    return 1;
}

// 0x43EC00 — size of group g, 0 outside 0..count.
MATCH_FUNC(0x43EC00)
int T43EB70::Count_43EC00(int g)
{
    if (g < 0 || g >= field_A8)
        return 0;
    else
        return counts_AC[g];
}

// 0x43EC20 — id row of group g, 0 outside 0..count.
MATCH_FUNC(0x43EC20)
int* T43EB70::Ids_43EC20(int g)
{
    if (g < 0 || g >= field_A8)
        return 0;
    else
        return ids_14C[g];
}

// 0x43EC50 — append a group row of n (<= 40) ids while there is room; 1 on
// success.
MATCH_FUNC(0x43EC50)
int T43EB70::AddGroup_43EC50(int* ids, int n)
{
    if (field_A8 >= 0x28 || n > 0x28)
        return 0;
    for (int i = 0; i < n; i++)
        ids_14C[field_A8][i] = *ids++;
    counts_AC[field_A8] = n;
    field_A8++;
    return 1;
}
