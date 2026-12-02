// C_cluster_49F4A0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x49F4A0 — call 0x49F4B0 and tail-jump to 0x49F4C0.
extern void sub_49F4B0();

// 0x49F4B0 — forward through the global object at 0x66EA48.
extern char g_66EA48;
class T49F4E0 {
public:
    void Other_49F4E0();
};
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
    ((T49F4E0*)&g_66EA48)->Other_49F4E0();
}
