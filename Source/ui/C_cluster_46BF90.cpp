#include "C_cluster_46BF90.hpp"


class S472930 {
public:
    char pad_00[0xd0];
    int field_d0;
    char pad_d4[4];
    int* field_d8;
    void Save_472930();
};
extern int g_66d650;
extern int g_66d654[];
MATCH_FUNC(0x472930)
void S472930::Save_472930()
{
    if (*(int*)((char*)this + 0xd0) > 0) {
        memcpy(g_66d654, *(int**)((char*)this + 0xd8), *(int*)((char*)this + 0xd0) * 4);
        g_66d650 = *(int*)((char*)this + 0xd0);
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
