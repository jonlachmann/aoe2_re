// C_cluster_580920 — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>


// 0x580AF0 — scan up to 50 records of stride 6 dwords for a match.
class S580AF0 {
public:
    char pad_00[345*4];
    int records[50 * 6];          // self[345...]

    int Contains_580AF0(int a2);
};

MATCH_FUNC(0x580AF0)
int S580AF0::Contains_580AF0(int a2)
{
    int result = 0;
    int* p = (int*)((char*)this + 0x564);
    while (result < 50) {
        if (*p == a2)
            return 1;
        ++result;
        p += 6;
    }
    return 0;
}
