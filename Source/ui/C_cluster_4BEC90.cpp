// C_cluster_4BEC90 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x4BECB0 — return the flag at +0x105, forwarding when set.
class T4BEE10 {
public:
    char Other_4BEE10();
};
class S4BECB0 {
public:
    void M_4BECB0();
};
MATCH_FUNC(0x4BECB0)
void S4BECB0::M_4BECB0()
{
    if (*(char*)((char*)this + 0x105))
        ((T4BEE10*)this)->Other_4BEE10();
}
