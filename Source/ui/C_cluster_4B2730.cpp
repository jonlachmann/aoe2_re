// C_cluster_4B2730 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_4B2730.hpp"
#include "matched_mem.h"


// 0x4B2730 — thiscall forwarder to the class body at 0x4B2810.
class T4B2810 {
public:
    int SelectByValue_4B2810(int a1);
};
MATCH_FUNC(0x4B2730)
int C_cluster_4B2730::M_4B2730(int a1)
{
    return ((T4B2810*)this)->SelectByValue_4B2810(a1);
}
