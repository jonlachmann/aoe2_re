// C_cluster_49F4A0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_49F630.hpp"


// 0x49F4A0 — call 0x49F4B0 and tail-jump to 0x49F4C0.
extern void sub_49F4B0();

// 0x49F4B0 — construct the panel system at 0x66EA48.
void __cdecl sub_49F4C0();
MATCH_FUNC(0x49F4A0)
void __cdecl sub_49F4A0()
{
    sub_49F4B0();
    sub_49F4C0();
}
MATCH_FUNC(0x49F4B0)
void __cdecl sub_49F4B0()
{
    g_66EA48.Init_49F4E0();
}
