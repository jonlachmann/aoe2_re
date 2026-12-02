// C_cluster_4DF1A0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x4E8560 — tail-call through the member pointer at +0x1164.
class T4B70F0 {
public:
    void Other_4B70F0();
};
class S4E8560 {
public:
    char pad_00[0x1164];
    T4B70F0* field_1164;

    void M_4E8560();
};
MATCH_FUNC(0x4E8560)
void S4E8560::M_4E8560()
{
    field_1164->Other_4B70F0();
}
