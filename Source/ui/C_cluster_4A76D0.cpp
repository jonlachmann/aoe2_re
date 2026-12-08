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

// 0x4A7700 — register the thunk at 0x4A7710 with the CRT callback helper.
extern void __cdecl sub_5FD62D(void* fn);
extern void sub_4A7710();
MATCH_FUNC(0x4A7700)
void __cdecl sub_4A7700()
{
    sub_5FD62D((void*)&sub_4A7710);
}

// 0x4A7710 — forward through the global object at 0x66FA50.
extern char g_66FA50;
class T4A8310 {
public:
    void Other_4A8310();
};
MATCH_FUNC(0x4A7710)
void __cdecl sub_4A7710()
{
    ((T4A8310*)&g_66FA50)->Other_4A8310();
}
