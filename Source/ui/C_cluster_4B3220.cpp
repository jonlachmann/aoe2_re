// C_cluster_4B3220 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x4B32E0 — run the setup helper and return the dword at +0x100.
class T4B3220 {
public:
    void Other_4B3220();
};
class S4B32E0 {
public:
    char pad_00[0x100];
    int field_100;

    int M_4B32E0();
};
MATCH_FUNC(0x4B32E0)
int S4B32E0::M_4B32E0()
{
    ((T4B3220*)this)->Other_4B3220();
    return field_100;
}
