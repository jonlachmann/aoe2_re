// C_cluster_439840 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// 0x439C90 — free __cdecl forwarding call with two arguments.
class T439840 {
public:
    int Other_439840(void* dst, char* str);
};
class S439C90 {
public:
    int M_439C90(void* dst, char* str);
};
MATCH_FUNC(0x439C90)
int S439C90::M_439C90(void* dst, char* str)
{
    return ((T439840*)this)->Other_439840(dst, str);
}
