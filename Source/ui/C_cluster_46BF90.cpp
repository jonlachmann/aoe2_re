#include "C_cluster_46BF90.hpp"


extern int g_66d650;
extern int g_66d654[];
MATCH_FUNC(0x472930)
void C_cluster_46BF90::SaveValues_472930()
{
    if (this->count > 0) {
        memcpy(g_66d654, *(int**)((char*)this + 0xd8), this->count * 4);
        g_66d650 = this->count;
    } else {
        g_66d650 = 0;
    }
}

// 0x472A70 — fill `count` consecutive float slots from values with +inf.
MATCH_FUNC(0x472A70)
int C_cluster_46BF90::FillPositiveInf_472A70()
{
    int result = 0;
    while (result < this->count)
        this->values[result++] = 3.402823466e+38F;
    return result;
}
