// C_cluster_4A76D0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"

extern void sub_4A7710();

// 0x4A76D0 — call 0x4A76E0 and tail-jump to 0x4A7710.
extern void sub_4A76E0();
MATCH_FUNC(0x4A76D0)
void __cdecl sub_4A76D0()
{
    sub_4A76E0();
    sub_4A7710();
}
