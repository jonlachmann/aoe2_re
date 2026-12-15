// C_cluster_4B3220 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_4B3220.hpp"
#include "matched_mem.h"


// 0x4B32E0 — run the setup helper and return the dword at +0x100.
class T4B3220 {
public:
    void ReadWindowText_4B3220();
};
MATCH_FUNC(0x4B32E0)
int C_cluster_4B3220::M_4B32E0()
{
    ((T4B3220*)this)->ReadWindowText_4B3220();
    return field_100;
}
