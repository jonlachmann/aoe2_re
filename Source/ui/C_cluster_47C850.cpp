// C_cluster_47C850 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x47C850 — four-argument call built from the fields at +8 and +0xc.
class S47C850 {
public:
    char pad_00[8];
    int field_08;                 // +8
    int field_0c;                 // +0xc
    void M_47C850();
    void M_47C870(int a1, int a2, int a3, int a4);   // thiscall on the same object
};
MATCH_FUNC(0x47C850)
void S47C850::M_47C850()
{
    M_47C870(0, 0, this->field_08 - 1, this->field_0c - 1);
}
