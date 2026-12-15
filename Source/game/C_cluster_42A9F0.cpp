#include "C_cluster_42A9F0.hpp"

MATCH_FUNC(0x42D470)
int C_cluster_42A9F0::GetMe_42D470()
{
    if (multiplayer_10E4 != 0)
        return me_10E0;
    return 1;
}

MATCH_FUNC(0x433500)
int C_cluster_42A9F0::Set_433500(int index, int value)
{
    int result = index;
    int* slot = (int*)((char*)this + 0x46bc + index * 4);
    if (*slot == 5)
        *slot = value;
    return result;
}
