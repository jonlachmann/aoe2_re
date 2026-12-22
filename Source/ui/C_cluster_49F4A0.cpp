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
    g_panel_system_66ea48.Init_49F4E0();
}

extern void __cdecl sub_5FD62D(void* fn);   // atexit
// 0x49F4C0 — register the thunk at 0x49F4D0 with the CRT callback helper.
extern void sub_49F4D0();
MATCH_FUNC(0x49F4C0)
void __cdecl sub_49F4C0()
{
    sub_5FD62D((void*)&sub_49F4D0);
}

// 0x49F4D0 — destroy the panel system at 0x66EA48 (atexit thunk).
MATCH_FUNC(0x49F4D0)
void __cdecl sub_49F4D0()
{
    g_panel_system_66ea48.Destroy_49F570();
}
