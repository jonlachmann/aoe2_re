#include "C_cluster_469D80.hpp"

#pragma intrinsic(memset)
MATCH_FUNC(0x469C60)
C_cluster_469D80* C_cluster_469D80::Init_469C60()
{
    field_8 = -1;
    count_C = 0;
    field_10 = 0;
    arr_14 = 0;
    field_18 = 0;
    field_1C = 0;
    field_20 = 0;
    field_24 = 0;
    self_0 = this;
    self_4 = this;
    memset(arr_28, 0, sizeof(arr_28));
    memset(arr_F0, 0, sizeof(arr_F0));
    return this;
}
#pragma function(memset)

MATCH_FUNC(0x469DE0)
int C_cluster_469D80::M_469DE0(int v)
{
    int n = count_C;
    int i = 0;
    while (i < n) {
        if (arr_14[i] == v)
            return i;
        i++;
    }
    return -1;
}
