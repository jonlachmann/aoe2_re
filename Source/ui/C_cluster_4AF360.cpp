#include "C_cluster_4AF360.hpp"

MATCH_FUNC(0x4AF360)
void C_cluster_4AF360::M_4AF360(int a1, int a2, int a3, int a4, int a5, int a6)
{
    field_194 = a3;
    field_198 = a4;
    field_19c = a5;
    field_190 = a6;
    M_4AF4D0(0, a1, a2);
}

MATCH_FUNC(0x4AF4D0)
void C_cluster_4AF360::M_4AF4D0(short index, int value, short flag)
{
    if (array_158[index] != value || array_17c[index] != flag) {
        array_158[index] = value;
        array_17c[index] = flag;
        Vt_20(1);
    }
}
