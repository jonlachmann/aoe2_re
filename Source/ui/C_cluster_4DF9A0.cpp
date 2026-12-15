// C_cluster_4DF9A0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_4DF9A0.hpp"
#include "matched_mem.h"


// 0x4E6C10 — call the two setup helpers on this and return the second's value.
class T4DF9A0 {
public:
    void ResetButtons_4DF9A0();
};
class T4DFA20 {
public:
    int ShowButtons_4DFA20();
};
MATCH_FUNC(0x4E6C10)
int C_cluster_4DF9A0::ResetButtons_4E6C10()
{
    ((T4DF9A0*)this)->ResetButtons_4DF9A0();
    return ((T4DFA20*)this)->ShowButtons_4DFA20();
}
