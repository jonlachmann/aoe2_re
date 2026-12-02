// C_cluster_53D4A0 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x53D4A0 — three-argument wrapper reading the field at +8.
class S53D4A0 {
public:
    char pad_00[8];
    int field_08;                 // +8
    int M_53D4A0(int a1);
    int M_53D4C0(int a1, int a2, int a3);   // thiscall callee (0x53D4C0 keeps ecx)
};
MATCH_FUNC(0x53D4A0)
int S53D4A0::M_53D4A0(int a1)
{
    return M_53D4C0(this->field_08, a1, 1);
}
